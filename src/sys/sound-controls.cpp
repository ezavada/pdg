#include "pdg_project.h"
#ifndef PDG_NO_SOUND
#include "pdg/sys/sound.h"
#include "pdg/sys/animated.h"
#include "pdg/sys/soundgroup.h"
#include "pdg/sys/os.h"
#include "pdg/sys/scene.h"
#ifndef PDG_NO_GUI
#include "pdg/sys/graphicsmanager.h"
#include "pdg/sys/port.h"
#endif

namespace pdg {
namespace {
float finiteValue(float value) {
    if (!std::isfinite(value)) throw std::invalid_argument("sound value must be finite");
    return value;
}
}
// The facade is intentionally not Animated. Its real-time controls use the same
// scheduler as public emitters, including easing and replacement cancellation.
class SoundControls : public Animated<SoundControls> {
public:
    explicit SoundControls(Sound& value) : owner(value), volume(value.getVolume()), pitch(value.getPitch()), pan(value.getPan()) {}
    Sound& owner;
    float volume, pitch, pan;
    ms_time last = OS::getMilliseconds();
    bool stopAtEnd = false;
    void tween(float* field, float target, double seconds, EasingFunc easing, bool stop=false) {
        validateAnimationDuration(seconds);
        last=OS::getMilliseconds();
        if (!easing) throw std::invalid_argument("sound easing must be valid");
        if (field == &volume) stopAtEnd = stop;
        beginAnimationRequest();
        scheduleAnimation(field, target, seconds, easing);
        if (seconds > 0 && field == &volume) mAnimations.back().completion = stop ? 1 : 0;
        finishAnimationRequest();
        publish();
        if (seconds == 0 && stop) { stopAtEnd = false; owner.stop(); }
    }
    void edit(float* field, float value) {
        cancelAnimation(field);
        *field = value;
        if (field == &volume) stopAtEnd = false;
    }
    void publish() {
        owner.mApplyingControls = true;
        try {
            if (owner.getVolume() != volume) owner.setVolume(volume);
            if (owner.getPitch() != pitch) owner.setPitch(pitch);
            if (owner.getPan() != pan) owner.setPan(pan);
        } catch (...) { owner.mApplyingControls = false; throw; }
        owner.mApplyingControls = false;
    }
    bool animate(double seconds) override {
        const bool changed = AnimatedBase::animate(seconds);
        publish();
        if (completedStop) { completedStop = false; owner.stop(); }
        return changed;
    }
protected:
    bool completedStop = false;
    void easingCompleted(const Animation& a) override {
        if (a.value == &volume && a.completion && stopAtEnd) {
            stopAtEnd = false; completedStop = true;
        }
    }
    std::vector<const float*> tweenFields() const override {
        auto fields = AnimatedBase::tweenFields();
        fields.push_back(&volume); fields.push_back(&pitch); fields.push_back(&pan);
        return fields;
    }
};
Sound::~Sound() {
    endVoice();
    if (auto* manager=audioManager()) std::erase(manager->mResources,this);
    if (mGroup) mGroup->release();
    delete mControls;
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    CleanupSoundScriptObject(mSoundScriptObj);
#endif
}
SoundControls& Sound::controls() {
    if (!mControls) mControls = new SoundControls(*this);
    return *mControls;
}
Sound& Sound::scheduleSoundVolume(float target,double seconds,EasingFunc easing,bool stop) {
    target = std::clamp(finiteValue(target),0.0f,1.0f);
    auto& c=controls(); c.tween(&c.volume,target,seconds,easing,stop); if(!stop)mConfiguredVolume=target;return *this;
}
Sound& Sound::scheduleSoundPitch(float target,double seconds,EasingFunc easing) {
    finiteValue(target);
    if (!supportsPitch(target)) throw std::out_of_range("requested duration-preserving pitch is unavailable");
    auto& c=controls(); c.tween(&c.pitch,target,seconds,easing); return *this;
}
Sound& Sound::fadeTo(float target,double seconds,EasingFunc easing) { return scheduleSoundVolume(target,seconds,easing); }
Sound& Sound::fadeBy(float delta,double seconds,EasingFunc easing) { return fadeTo(getVolume()+finiteValue(delta),seconds,easing); }
Sound& Sound::changePan(float target,double seconds,EasingFunc easing) {
    target=std::clamp(finiteValue(target),-1.0f,1.0f);
    auto& c=controls(); c.tween(&c.pan,target,seconds,easing); return *this;
}
void Sound::soundVolumeEdited(float level) {
    mCurrentVolume=std::clamp(finiteValue(level),0.0f,1.0f);
    if(!mApplyingControls)mConfiguredVolume=mCurrentVolume;
    if (mControls && !mApplyingControls) mControls->edit(&mControls->volume,mCurrentVolume);
}
void Sound::soundPitchEdited(float offset) {
    mPitchOffset=finiteValue(offset);
    if (mControls && !mApplyingControls) mControls->edit(&mControls->pitch,mPitchOffset);
}
void Sound::soundPanEdited(float pan) {
    mPan=std::clamp(finiteValue(pan),-1.0f,1.0f);
    if (mControls && !mApplyingControls) mControls->edit(&mControls->pan,mPan);
}
void Sound::cancelSoundControls() { if (mControls) mControls->cancelSchedule(); }
void Sound::advanceSoundControls(double seconds) {
    validateSoundSeconds(seconds);
    if (mControls && !mPaused) mControls->animate(seconds);
}
void Sound::advanceSoundControls() {
    if (!mControls) return;
    const auto now=OS::getMilliseconds();
    const auto elapsed=std::max<ms_delta>(0,now-mControls->last);
    mControls->last=now;
    advanceSoundControls(double(elapsed)/1000);
}
void Sound::applyPlaybackRate(float rate) {
    if(rate!=1)throw std::logic_error("playback-rate processing is unavailable for this sound backend");
}
float Sound::getEffectivePlaybackRate() const {
    double rate=mPlaybackRate;
    if(mFollowAnimClock) {
        rate*=mAnimationClockRate;
        if(auto* scene=playbackClockScene()) {
            if(scene->isPaused() || scene->getTimeScale()==0)return 0;
            rate*=scene->getTimeScale();
        }
    }
    if(rate==0)return 0;
    if(!std::isfinite(rate) || rate<1.0/16 || rate>16)throw std::out_of_range("combined sound/animation playback rate outside [1/16,16]");
    return float(rate);
}
void Sound::refreshPlaybackRate() {
    const float rate=getEffectivePlaybackRate();
    if(rate>0 && rate!=mAppliedPlaybackRate){applyPlaybackRate(rate);mAppliedPlaybackRate=rate;}
}
Sound& Sound::setPlaybackRate(float rate) {
    if(!std::isfinite(rate) || rate<1.f/16 || rate>16)throw std::out_of_range("playback rate outside [1/16,16]");
    const float before=mPlaybackRate;mPlaybackRate=rate;
    try {refreshPlaybackRate();}catch(...){mPlaybackRate=before;throw;}
    return *this;
}
Sound& Sound::setFollowAnimClock(bool follow) {
    const bool before=mFollowAnimClock;mFollowAnimClock=follow;
    try {refreshPlaybackRate();reconcileVoicePause();}catch(...){mFollowAnimClock=before;throw;}
    return *this;
}
Scene* Sound::playbackClockScene() const {
    if(!mSceneClockRate)return nullptr;
    if(auto life=mPlaybackClockScene.lock();life && *life)return *life;
    return getScene();
}
void Sound::configurePlaybackClock(float rate,bool follow,double animationRate,bool sceneClock,Scene* clockScene) {
    if(!std::isfinite(rate) || rate<1.f/16 || rate>16 || !std::isfinite(animationRate) || animationRate<0)throw std::out_of_range("invalid playback clock rate");
    const float before=mPlaybackRate;const double clock=mAnimationClockRate;
    const bool previous=mSceneClockRate,flag=mFollowAnimClock;const auto previousScene=mPlaybackClockScene;
    mPlaybackRate=rate;mFollowAnimClock=follow;mAnimationClockRate=animationRate;mSceneClockRate=sceneClock;
    mPlaybackClockScene=clockScene?clockScene->audioLifetime():std::weak_ptr<Scene*>{};
    try {refreshPlaybackRate();reconcileVoicePause();}catch(...){mPlaybackRate=before;mAnimationClockRate=clock;mSceneClockRate=previous;mFollowAnimClock=flag;mPlaybackClockScene=previousScene;throw;}
}
void Sound::setAnimationClockRate(double rate,bool sceneClock) {configurePlaybackClock(mPlaybackRate,mFollowAnimClock,rate,sceneClock);}
Sound& Sound::setPlaybackRange(double from,double length) {
    validateSoundSeconds(from);validateSoundSeconds(length,true);
    if(length<0 && length!=-1)throw std::invalid_argument("sound length must be nonnegative or -1");
    if(mVoiceActive)throw std::logic_error("stop playback before changing its range");
    if(from!=0 || length!=-1)throw std::logic_error("this backend cannot configure retained playback ranges");
    return *this;
}
Sound& Sound::setPanSpanPixels(float pixels) {
    if (!(finiteValue(pixels)>0)) throw std::invalid_argument("pan span must be positive pixels");
    mPanSpanPixels=pixels; return *this;
}
float Sound::offsetToPan(int32 pixels) const {
    if (pixels==0) return 0;
    float span=mPanSpanPixels;
#ifndef PDG_NO_GUI
    if (!span) {
        auto* port=GraphicsManager::instance().getMainPort();
        if (port) span=port->getDrawingArea().width()*0.5f;
    }
#endif
    if (!(span>0)) throw std::logic_error("offsetX requires a positive viewport width or setPanSpanPixels()");
    return std::clamp(float(pixels)/span,-1.0f,1.0f);
}
} // namespace pdg
#endif
