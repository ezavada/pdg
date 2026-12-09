#include "pdg_project.h"
#ifndef PDG_NO_SOUND
#include "pdg/sys/soundemitter.h"
#include "pdg/sys/soundgroup.h"
#include "pdg/sys/scene.h"
#include "pdg/sys/os.h"
#include "pdg/sys/events.h"
#include "pdg/sys/sprite.h"
#include "pdg/sys/part.h"
#include "pdg/sys/particle.h"
#include "pdg/sys/sounddefinition.h"
#include "snapshot-codec.h"
namespace pdg {
namespace {
float audioValue(float value,float minimum,float maximum) {
    if (!std::isfinite(value)) throw std::invalid_argument("audio value must be finite");
    return std::clamp(value,minimum,maximum);
}
}
SoundEmitter::SoundEmitter(Sound* sound,SoundManager* audioManager) : mLastRealTime(double(OS::getMilliseconds())/1000) {
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    INIT_SCRIPT_OBJECT(mSoundEmitterScriptObj);
#endif
    if (!audioManager) audioManager=SoundManager::getSingletonInstance();
    mManagerLife=audioManager->audioLifetime(); audioManager->mEmitters.push_back(this);
    setSound(sound);
}
SoundEmitter::~SoundEmitter() {
    if (mVoice) { mVoice->setVoiceEventCallback({}); if(!mDetachedTail)mVoice->stop(); mVoice->release(); }
    if (mSound) mSound->release();
    if (mGroup) mGroup->release();
    if (auto* owner=manager()) std::erase(owner->mEmitters,this);
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    CleanupSoundEmitterScriptObject(mSoundEmitterScriptObj);
#endif
}
SoundManager* SoundEmitter::manager() const { auto life=mManagerLife.lock(); return life?*life:nullptr; }
SoundEmitter& SoundEmitter::setSound(Sound* sound) {
    if (isRecordingOperation() && recordOperation("setSound",captureAnimationArguments(sound))) return *this;
    validateImmediateOperation();
    if (sound==mSound) return *this;
    if (sound) sound->addRef();
    if (mVoice) { mVoice->setVoiceEventCallback({}); mVoice->stop(); mVoice->release(); mVoice=nullptr; }
    if (mSound) mSound->release(); mSound=sound; return *this;
}
SoundEmitter& SoundEmitter::setGroup(SoundGroup* group) {
    if (isRecordingOperation() && recordOperation("setGroup",captureAnimationArguments(group))) return *this;
    if (group && (!group->isValid() || group->manager()!=manager())) throw std::invalid_argument("invalid emitter group");
    if (group) group->addRef(); if (mGroup) mGroup->release(); mGroup=group;
    if (mVoice) mVoice->setGroup(group); return *this;
}
SoundGroup* SoundEmitter::getGroup() const { return mGroup && mGroup->isValid()?mGroup:manager()?manager()->getMasterGroup():nullptr; }
SoundEmitter& SoundEmitter::setScene(Scene* scene) {
    if (isRecordingOperation() && recordOperation("setScene",captureAnimationArguments(scene))) return *this;
    if (scene && scene->isDisposed()) throw std::invalid_argument("emitter scene is disposed");
    if (!scene && mClock==soundClock_Scene) mClock=soundClock_Real;
    mScene=scene?scene->audioLifetime():std::weak_ptr<Scene*>{};
    resetMotionHistory();
    if (mVoice) {mVoice->setScene(scene);publish();} return *this;
}
Scene* SoundEmitter::getScene() const { auto life=mScene.lock(); return life?*life:nullptr; }
SoundEmitter& SoundEmitter::setClock(SoundClock clock) {
    if (isRecordingOperation() && recordOperation("setClock",captureAnimationArguments(clock))) return *this;
    if (clock<soundClock_Real || clock>soundClock_Manual || (clock==soundClock_Scene && (!getScene() || getScene()->isDisposed()))) throw std::invalid_argument("invalid emitter clock or scene");
    mClock=clock; mLastRealTime=double(OS::getMilliseconds())/1000; publish(); return *this;
}
SoundEmitter& SoundEmitter::setPausePolicy(SoundPausePolicy policy) {
    if (isRecordingOperation() && recordOperation("setPausePolicy",captureAnimationArguments(policy))) return *this;
    if (policy<soundPause_Automatic || policy>soundPause_WithScene) throw std::invalid_argument("invalid emitter pause policy");
    mPausePolicy=policy; if (mVoice) mVoice->setPausePolicy(policy); return *this;
}
SoundPausePolicy SoundEmitter::getPausePolicy() const { return mPausePolicy==soundPause_Automatic?(mSound && mSound->mPausePolicy!=soundPause_Automatic?mSound->mPausePolicy:soundPause_WithScene):mPausePolicy; }
SoundEmitter& SoundEmitter::setLooping(bool looping) {
    if (isRecordingOperation() && recordOperation("setLooping",captureAnimationArguments(looping))) return *this;
    mLooping=looping; if (mVoice) mVoice->setLooping(looping); return *this;
}
SoundPlaybackState SoundEmitter::getPlaybackState() const { return mVoice?mVoice->getPlaybackState():soundState_Stopped; }
bool SoundEmitter::isPaused() const { return mVoice && mVoice->isPaused(); }
bool SoundEmitter::isPlaying() const { const auto state=getPlaybackState(); return state==soundState_Playing || state==soundState_Starting; }
void SoundEmitter::performPlayback(int action) {
    if (action==1) {
        mDetachedTail=false;updateAttachment();
        if (!mSound) throw std::logic_error("emitter has no sound resource");
        if(mSpatialMode==soundSpatial_World && !getScene())throw std::logic_error("world playback requires a Scene");
        if (!manager() || mSound->audioManager()!=manager()) throw std::logic_error("emitter resource uses another or disposed audio manager");
        if (!mSound->supportsPitch(mPitch)) throw std::out_of_range("emitter pitch processing is unavailable");
        if (!mVoice) {
            mVoice=mSpatialMode==soundSpatial_World?mSound->createSpatialVoiceCopy():mSound->createVoiceCopy(); if (!mVoice) throw std::runtime_error("voice creation failed"); mVoice->addRef();
            const auto life=animationLifetime();
            mVoice->setVoiceEventCallback([life](long code) {
                const auto target=life.lock(); if (!target || !*target) return;
                auto* emitter=static_cast<SoundEmitter*>(*target); emitter->addRef();
                SoundEventInfo info{code,emitter->mSound}; emitter->postEvent(eventType_SoundEvent,&info); emitter->release();
            });
        }
        mVoice->configurePlaybackClock(getPlaybackRate(),getFollowAnimClock(),getFollowAnimClock()?observedAnimationClockRate():1,owningPlaybackClockScene()!=nullptr,owningPlaybackClockScene());
        mVoice->setGroup(getGroup()).setScene(getScene()).setLooping(mLooping).setPausePolicy(mPausePolicy);
        mVoice->stop();mVoice->setPlaybackRange(mRangeFrom,mRangeLength).skipTo(mSeekPosition);
        sampleSpatial(0);publish(); mVoice->start();
    } else if (mVoice) {
        if (action==2) mVoice->stop();
        else if (action==3) mVoice->pause();
        else if (action==4) mVoice->resume();
    }
}
SoundEmitter& SoundEmitter::playbackAction(int action) {
    if (mAppendAnimation || mDelaySeconds>0) {
        beginAnimationRequest(); scheduleAnimation(&mPlaybackAction,float(action),0,linearTween); finishAnimationRequest();
    } else performPlayback(action);
    return *this;
}
SoundEmitter& SoundEmitter::setPlaybackRange(double from,double length) {
    if(isRecordingOperation() && recordOperation("setPlaybackRange",captureAnimationArguments(from,length)))return *this;
    validateSoundSeconds(from);validateSoundSeconds(length,true);
    if(length<0 && length!=-1)throw std::invalid_argument("sound length must be nonnegative or -1");
    if(isPlaying() || isPaused())throw std::logic_error("stop emitter playback before changing its range");
    mRangeFrom=mSeekPosition=from;mRangeLength=length;return *this;
}
SoundEmitter& SoundEmitter::skip(double delta) {
    if(isRecordingOperation() && recordOperation("skip",captureAnimationArguments(delta)))return *this;
    validateSoundSeconds(delta,true);if(mVoice)mVoice->skip(delta);else mSeekPosition=std::max(mRangeFrom,mSeekPosition+delta);return *this;
}
SoundEmitter& SoundEmitter::skipTo(double position) {
    if(isRecordingOperation() && recordOperation("skipTo",captureAnimationArguments(position)))return *this;
    validateSoundSeconds(position,true);mSeekPosition=std::max(mRangeFrom,position);
    if(mRangeLength>=0)mSeekPosition=std::min(mSeekPosition,mRangeFrom+mRangeLength);
    if(mVoice)mVoice->skipTo(mSeekPosition);return *this;
}
SoundEmitter& SoundEmitter::start() { if (isRecordingOperation() && recordOperation("start",{})) return *this; return playbackAction(1); }
SoundEmitter& SoundEmitter::stop() { if (isRecordingOperation() && recordOperation("stop",{})) return *this; return playbackAction(2); }
SoundEmitter& SoundEmitter::pause() { if (isRecordingOperation() && recordOperation("pause",{})) return *this; return playbackAction(3); }
SoundEmitter& SoundEmitter::resume() { if (isRecordingOperation() && recordOperation("resume",{})) return *this; return playbackAction(4); }
void SoundEmitter::publish() {
    if (!mVoice) return;
    const float pitch=std::clamp(mPitch+(mSpatialMode==soundSpatial_World?mSpatialResult.dopplerOctaves:0),-2.0f,2.0f);
    mVoice->configurePlaybackClock(getPlaybackRate(),getFollowAnimClock(),getFollowAnimClock()?observedAnimationClockRate():1,owningPlaybackClockScene()!=nullptr,owningPlaybackClockScene());
    mVoice->setVolume(std::clamp(mVolume,0.0f,1.0f)).setPitch(pitch);
    if(mSpatialMode==soundSpatial_World)mVoice->setSpatialChannelGains(mSpatialResult.left,mSpatialResult.right);
    else mVoice->setPan(std::clamp(mPan,-1.0f,1.0f));
}
SoundEmitter& SoundEmitter::setSpatialMode(SoundSpatialMode mode) {
    if(isRecordingOperation() && recordOperation("setSpatialMode",captureAnimationArguments(mode)))return *this;
    if(mode<soundSpatial_Screen || mode>soundSpatial_World)throw std::invalid_argument("invalid sound spatial mode");
    if(mode==soundSpatial_World && (!mSound || mSound->getChannelCount()>1))throw std::invalid_argument("world sound requires a mono resource");
    if(mode!=mSpatialMode) {
        if(mVoice){if(isPlaying() || isPaused())throw std::logic_error("stop playback before changing spatial mode");mVoice->release();mVoice=nullptr;}
        mSpatialMode=mode;resetMotionHistory();
    }
    sampleSpatial(0);return *this;
}
SoundEmitter& SoundEmitter::setAutomaticSpatialEffects(bool gain,bool pan,bool doppler) {
    if(isRecordingOperation() && recordOperation("setAutomaticSpatialEffects",captureAnimationArguments(gain,pan,doppler)))return *this;
    mAutomaticGain=gain;mAutomaticPan=pan;mAutomaticDoppler=doppler;resetMotionHistory();sampleSpatial(0);return *this;
}
SoundEmitter& SoundEmitter::resetMotionHistory() {
    if(isRecordingOperation() && recordOperation("resetMotionHistory",{}))return *this;
    mMotionValid=false;mProfileRevision=0;mLastSpatialTime=double(OS::getMilliseconds())/1000;return *this;
}
void SoundEmitter::sampleSpatial(double elapsed) {
    if(mSpatialMode!=soundSpatial_World)return;
    auto* scene=getScene();if(!scene || scene->isDisposed())return;
    const auto& profile=scene->getAudioProfile();const auto point=getWorldPosition(),listener=profile.midpoint();
    Vector sv(0,0),lv(0,0);
    const bool continuous=mMotionValid && mProfileRevision==profile.revision;
    if(continuous && elapsed>1e-6) {
        sv=Vector((point.x-mPreviousPosition.x)/elapsed,(point.y-mPreviousPosition.y)/elapsed);
        lv=Vector((listener.x-mPreviousListener.x)/elapsed,(listener.y-mPreviousListener.y)/elapsed);
    }
    auto result=evaluateSoundSpatial(profile,point,sv,lv,mPan,mAutomaticGain,mAutomaticPan,mAutomaticDoppler);
    const float mix=continuous && elapsed>0 && profile.smoothingSeconds>0?float(-std::expm1(-elapsed/profile.smoothingSeconds)):1;
    result.left=mSpatialResult.left+(result.left-mSpatialResult.left)*mix;
    result.right=mSpatialResult.right+(result.right-mSpatialResult.right)*mix;
    result.dopplerOctaves=mSpatialResult.dopplerOctaves+(result.dopplerOctaves-mSpatialResult.dopplerOctaves)*mix;
    mSpatialResult=result;mPreviousPosition=point;mPreviousListener=listener;mProfileRevision=profile.revision;mMotionValid=true;publish();
}
bool SoundEmitter::isAttached() const {auto owner=mOwner.lock();return owner && *owner;}
Point SoundEmitter::getWorldPosition() const {
    auto owner=mOwner.lock();
    if(owner && *owner) {
        const Point local(mOwnerOffset.x+mLocation.x,mOwnerOffset.y+mLocation.y);
        if(auto* sprite=dynamic_cast<Sprite*>(*owner))return sprite->partRootTransform().transformPoint(local);
        if(auto* part=dynamic_cast<Part*>(*owner))return part->getTransform(partSpace_World).transformPoint(local);
        if(auto* particle=dynamic_cast<Particle*>(*owner))return particle->transform().transformPoint(local);
        const auto position=(*owner)->getLocation();const auto scale=(*owner)->getScale();const auto angle=(*owner)->getRotation();
        const double x=local.x*scale.x,y=local.y*scale.y;
        return Point(position.x+x*std::cos(angle)-y*std::sin(angle),position.y+x*std::sin(angle)+y*std::cos(angle));
    }
    return getLocation();
}
bool SoundEmitter::hasLayerOwner() const {
    auto owner=mOwner.lock();if(!owner || !*owner)return false;
    if(auto* sprite=dynamic_cast<Sprite*>(*owner))return sprite->getLayer()!=nullptr;
    if(auto* particle=dynamic_cast<Particle*>(*owner))return particle->getLayer()!=nullptr;
    if(auto* part=dynamic_cast<Part*>(*owner))return part->getSprite() && part->getSprite()->getLayer();
    return false;
}
void SoundEmitter::updateAttachment() {
    auto life=mOwner.lock();if(!life || !*life)return;
    SpriteLayer* layer=nullptr;
    if(auto* sprite=dynamic_cast<Sprite*>(*life))layer=sprite->getLayer();
    else if(auto* particle=dynamic_cast<Particle*>(*life))layer=particle->getLayer();
    else if(auto* part=dynamic_cast<Part*>(*life))layer=part->getSprite()?part->getSprite()->getLayer():nullptr;
    else {mLastWorldPosition=getWorldPosition();return;}
    auto* scene=layer?Scene::findSceneForLayer(layer):nullptr;
    if(scene!=getScene()) {setScene(scene);mClock=scene?soundClock_Scene:soundClock_Real;}
    mLastWorldPosition=getWorldPosition();
}
void SoundEmitter::attach(AnimatedBase* owner,const Point& offset,bool finish) {
    if(!owner || !std::isfinite(offset.x) || !std::isfinite(offset.y))throw std::invalid_argument("invalid audio attachment owner/offset");
    if(isAttached())throw std::logic_error("detach emitter before reattaching");
    mOwner=owner->animationLifetime();mOwnerOffset=offset;mFinishOneShot=finish;mDetachedTail=false;
    mClock=soundClock_Real;
    addRef();owner->mAttachedSounds.emplace_back(this,[](SoundEmitter* e){e->release();});
    updateAttachment();resetMotionHistory();
}
SoundEmitter& SoundEmitter::attachToSprite(Sprite* owner,const Point& offset,bool finish) {
    if(isRecordingOperation() && recordOperation("attachToSprite",captureAnimationArguments(owner,offset,finish)))return *this;
    attach(owner,offset,finish);return *this;
}
SoundEmitter& SoundEmitter::attachToPart(Part* owner,const Point& offset,bool finish) {
    if(isRecordingOperation() && recordOperation("attachToPart",captureAnimationArguments(owner,offset,finish)))return *this;
    if(!owner || !owner->getSprite())throw std::invalid_argument("cannot attach audio to a removed Part");
    attach(owner,offset,finish);return *this;
}
SoundEmitter& SoundEmitter::attachToParticle(Particle* owner,const Point& offset,bool finish) {
    if(isRecordingOperation() && recordOperation("attachToParticle",captureAnimationArguments(owner,offset,finish)))return *this;
    if(owner && !owner->isAlive())throw std::invalid_argument("cannot attach audio to expired particle");
    attach(owner,offset,finish);return *this;
}
SoundEmitter& SoundEmitter::detach(bool finish) {
    if(isRecordingOperation() && recordOperation("detach",captureAnimationArguments(finish)))return *this;
    addRef();const std::shared_ptr<SoundEmitter> retained(this,[](SoundEmitter* e){e->release();});
    const auto position=getWorldPosition();auto owner=mOwner.lock();mOwner.reset();
    mDetachedTail=finish && !mLooping;
    cancelSchedule();
    if(!mDetachedTail && mVoice)mVoice->stop();
    if(owner && *owner)std::erase_if((*owner)->mAttachedSounds,[this](const auto& e){return e.get()==this;});
    mLocation=position;mClock=soundClock_Real;resetMotionHistory();return *this;
}
void SoundEmitter::ownerDisposed() {detach(mFinishOneShot);}
SoundEmitter& SoundEmitter::setVolume(float volume) {
    if (isRecordingOperation() && recordOperation("setVolume",captureAnimationArguments(volume))) return *this;
    validateImmediateOperation(); cancelAnimation(&mVolume); mConfiguredVolume=mVolume=audioValue(volume,0,1); publish(); return *this;
}
SoundEmitter& SoundEmitter::setPitch(float octaves) {
    if (isRecordingOperation() && recordOperation("setPitch",captureAnimationArguments(octaves))) return *this;
    if (!std::isfinite(octaves) || (mSound && !mSound->supportsPitch(octaves))) throw std::out_of_range("emitter pitch processing is unavailable");
    validateImmediateOperation(); cancelAnimation(&mPitch); mPitch=octaves; publish(); return *this;
}
Scene* SoundEmitter::owningPlaybackClockScene() const {
    if(mClock==soundClock_Scene)return getScene();
    return mClock==soundClock_Manual?Scene::animationScene(*this):nullptr;
}
double SoundEmitter::observedAnimationClockRate() const {
    double rate=animationClockRate();
    if(auto life=mOwner.lock();life && *life)rate*=(*life)->animationClockRate();
    return rate;
}
bool SoundEmitter::getFollowAnimClock() const {return mFollowAnimClock<0?(mSound && mSound->getFollowAnimClock()):mFollowAnimClock!=0;}
float SoundEmitter::getEffectivePlaybackRate() const {
    double rate=getPlaybackRate();
    if(getFollowAnimClock()) {
        rate*=observedAnimationClockRate();
        if(auto* scene=owningPlaybackClockScene()) {
            if(scene->isPaused() || scene->getTimeScale()==0)return 0;
            rate*=scene->getTimeScale();
        }
    }
    if(rate!=0 && (!std::isfinite(rate) || rate<1.0/16 || rate>16))throw std::out_of_range("combined sound/animation playback rate outside [1/16,16]");
    return float(rate);
}
SoundEmitter& SoundEmitter::setPlaybackRate(float rate) {
    if(isRecordingOperation() && recordOperation("setPlaybackRate",captureAnimationArguments(rate)))return *this;
    if(!std::isfinite(rate) || rate<1.f/16 || rate>16)throw std::out_of_range("playback rate outside [1/16,16]");
    validateImmediateOperation();const float before=mPlaybackRate;mPlaybackRate=rate;
    try {publish();}catch(...){mPlaybackRate=before;throw;}return *this;
}
SoundEmitter& SoundEmitter::setFollowAnimClock(bool follow) {
    if(isRecordingOperation() && recordOperation("setFollowAnimClock",captureAnimationArguments(follow)))return *this;
    const int before=mFollowAnimClock;mFollowAnimClock=follow;
    try {publish();}catch(...){mFollowAnimClock=before;throw;}return *this;
}
SoundEmitter& SoundEmitter::setPan(float pan) {
    if (isRecordingOperation() && recordOperation("setPan",captureAnimationArguments(pan))) return *this;
    validateImmediateOperation(); cancelAnimation(&mPan); mPan=audioValue(pan,-1,1); publish(); return *this;
}
SoundEmitter& SoundEmitter::tween(float* field,float target,double seconds,EasingFunc easing,uint8 completion,bool relative) {
    validateScriptEdit();validateDuration(seconds); if (!easing) throw std::invalid_argument("audio easing must be valid");
    const bool immediate=!mAppendAnimation && mDelaySeconds==0 && seconds==0;
    const bool deferred=relative && (mAppendAnimation || mDelaySeconds>0);
    if (relative && !deferred) target=audioValue(*field+target,0,1);
    beginAnimationRequest(); scheduleAnimation(field,target,seconds,easing);
    if (!immediate) { auto& a=mAnimations.back(); a.completion=completion; if (deferred) a.targetMode=animationMode_Add; }
    finishAnimationRequest();
    if (immediate && field==&mVolume) { if (!completion) mConfiguredVolume=mVolume; if (completion==1 && mVoice) mVoice->stop(); }
    publish(); return *this;
}
SoundEmitter& SoundEmitter::fadeTo(float volume,double durationSeconds,EasingFunc easing) {
    if (isRecordingOperation() && recordOperation("fadeTo",captureAnimationArguments(volume,durationSeconds,easing))) return *this;
    return tween(&mVolume,audioValue(volume,0,1),durationSeconds,easing);
}
SoundEmitter& SoundEmitter::fadeBy(float delta,double durationSeconds,EasingFunc easing) {
    if (isRecordingOperation() && recordOperation("fadeBy",captureAnimationArguments(delta,durationSeconds,easing))) return *this;
    if (!std::isfinite(delta)) throw std::invalid_argument("audio gain delta must be finite");
    return tween(&mVolume,delta,durationSeconds,easing,0,true);
}
SoundEmitter& SoundEmitter::fadeIn(double durationSeconds,EasingFunc easing) {
    if (isRecordingOperation() && recordOperation("fadeIn",captureAnimationArguments(durationSeconds,easing))) return *this;
    validateScriptEdit();validateDuration(durationSeconds);
    if (!easing) throw std::invalid_argument("audio easing must be valid");
    if (!mAppendAnimation && mDelaySeconds==0) { if (!isPlaying() && !isPaused()) { mVolume=0; performPlayback(1); } }
    return tween(&mVolume,mConfiguredVolume,durationSeconds,easing,2);
}
SoundEmitter& SoundEmitter::fadeOut(double durationSeconds,EasingFunc easing) {
    if (isRecordingOperation() && recordOperation("fadeOut",captureAnimationArguments(durationSeconds,easing))) return *this;
    return tween(&mVolume,0,durationSeconds,easing,1);
}
SoundEmitter& SoundEmitter::changePitch(float octaves,double durationSeconds,EasingFunc easing) {
    if (isRecordingOperation() && recordOperation("changePitch",captureAnimationArguments(octaves,durationSeconds,easing))) return *this;
    if (!std::isfinite(octaves) || (mSound && !mSound->supportsPitch(octaves))) throw std::out_of_range("emitter pitch processing is unavailable");
    return tween(&mPitch,octaves,durationSeconds,easing);
}
SoundEmitter& SoundEmitter::changePan(float pan,double durationSeconds,EasingFunc easing) {
    if (isRecordingOperation() && recordOperation("changePan",captureAnimationArguments(pan,durationSeconds,easing))) return *this;
    return tween(&mPan,audioValue(pan,-1,1),durationSeconds,easing);
}
void SoundEmitter::animationStarting(Animation& a) {
    if (a.value==&mVolume) {
        a.targetVal=audioValue(a.targetVal,0,1);
        if (a.completion==2) {
            a.targetVal=mConfiguredVolume;
            if (!isPlaying() && !isPaused()) { mVolume=0; performPlayback(1); }
        } else if (!a.completion) mConfiguredVolume=a.targetVal;
    } else if (a.value==&mPlaybackAction) performPlayback(static_cast<int>(a.targetVal));
}
void SoundEmitter::easingCompleted(const Animation& a) { if (a.value==&mVolume && a.completion==1 && mVoice) { publish(); mVoice->stop(); } }
bool SoundEmitter::animate(double seconds) {
    if (mClock!=soundClock_Manual && !mManagedAdvance) throw std::logic_error("managed emitters advance on their selected clock");
    const bool changed=AnimatedBase::animate(seconds); publish();
    if (mStopCompleted) { mStopCompleted=false; if (mVoice) mVoice->stop(); } return changed;
}
void SoundEmitter::advanceManaged(double seconds) {
    updateAttachment();
    mManagedAdvance=true; try { animate(seconds); } catch (...) { mManagedAdvance=false; throw; } mManagedAdvance=false;
    const double now=double(OS::getMilliseconds())/1000;sampleSpatial(std::max(0.0,now-mLastSpatialTime));mLastSpatialTime=now;
}
void SoundEmitter::serviceReal() { const double now=double(OS::getMilliseconds())/1000; const double seconds=std::max(0.0,now-mLastRealTime); mLastRealTime=now; advanceManaged(seconds); }
std::vector<const float*> SoundEmitter::tweenFields() const {
    auto fields=AnimatedBase::tweenFields(); fields.push_back(&mVolume); fields.push_back(&mPitch); fields.push_back(&mPan); fields.push_back(&mPlaybackAction); return fields;
}
#include "animation-operations-soundemitter.inc"
std::string SoundEmitter::exportDefinition() const {
    if(hasScheduledAnimations())throw std::logic_error("live emitter schedules cannot be captured as an audio definition");
    if(!mSound || mSound->resourceKey().empty())throw std::logic_error("sound definition requires a stable resource key");
    SoundEmitterDefinition definition;definition.name="emitter";definition.resource=mSound->resourceKey();definition.group=getGroup()?getGroup()->getName():"Master";
    const auto position=getWorldPosition();definition.x=position.x;definition.y=position.y;
    definition.volume=mConfiguredVolume;definition.playbackRate=getPlaybackRate();definition.followAnimClock=getFollowAnimClock();definition.pitch=mPitch;definition.pan=mPan;definition.from=mRangeFrom;definition.length=mRangeLength;
    definition.pausePolicy=mPausePolicy;definition.spatialMode=mSpatialMode;definition.looping=mLooping;
    definition.distanceGain=mAutomaticGain;definition.automaticPan=mAutomaticPan;definition.doppler=mAutomaticDoppler;definition.finishOneShot=mFinishOneShot;
    return definition.exportDefinition();
}
SoundEmitter& SoundEmitter::importDefinition(const std::string& json) {
    const auto definition=SoundEmitterDefinition::importDefinition(json);
    auto* sound=Sound::resolveResource(definition.resource);sound->addRef();const auto held=std::shared_ptr<Sound>(sound,[](Sound* s){s->release();});
    auto* group=manager()?manager()->getGroup(definition.group):nullptr;
    if(!group || sound->audioManager()!=manager() || !sound->supportsPitch(definition.pitch) || (definition.spatialMode==1 && sound->getChannelCount()>1))throw std::invalid_argument("sound definition cannot resolve resource, processing, or group");
    if(!definition.script.empty() || definition.startOnActivation)throw std::invalid_argument("standalone emitter import does not activate Drawing scripts or playback");
    validateImmediateOperation();cancelSchedule();detach(false);stop();setSound(sound);setGroup(group);
    setPlaybackRate(definition.playbackRate).setFollowAnimClock(definition.followAnimClock).setVolume(definition.volume).setPitch(definition.pitch).setPan(definition.pan).setLooping(definition.looping).setPausePolicy(static_cast<SoundPausePolicy>(definition.pausePolicy));
    setPlaybackRange(definition.from,definition.length).setSpatialMode(static_cast<SoundSpatialMode>(definition.spatialMode)).setAutomaticSpatialEffects(definition.distanceGain,definition.automaticPan,definition.doppler);
    setLocation(Point(definition.x,definition.y));mFinishOneShot=definition.finishOneShot;return *this;
}
uint32 SoundEmitter::getSerializedSize(ISerializer* serializer) const {SnapshotWriter out(serializer,false);out.byte(1);out.text(exportDefinition());return out.size();}
void SoundEmitter::serialize(ISerializer* serializer) const {SnapshotWriter out(serializer,true);out.byte(1);out.text(exportDefinition());}
void SoundEmitter::deserialize(IDeserializer* deserializer) {SnapshotReader in(deserializer);if(in.byte()!=1)throw std::runtime_error("unsupported SoundEmitter snapshot version");importDefinition(in.text(1100000));}

}
#endif
