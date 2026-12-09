#include "pdg_project.h"
#ifndef PDG_NO_SOUND
#include "pdg/sys/sound.h"
#include "pdg/sys/soundgroup.h"
#include "pdg/sys/resource.h"
#include "drawing-audio.h"
#include "pdg/sys/soundemitter.h"
#include "pdg/sys/scene.h"
#include "pdg/sys/os.h"
#include "pdg/sys/events.h"
#include <utility>
namespace pdg {
namespace {
float gainValue(float value) {
    if (!std::isfinite(value)) throw std::invalid_argument("audio gain must be finite");
    return std::clamp(value,0.0f,1.0f);
}
std::vector<SoundManager*>& managers() { static std::vector<SoundManager*> list; return list; }
std::vector<std::shared_ptr<Sound>> retainVoices(const std::vector<Sound*>& voices) {
    std::vector<std::shared_ptr<Sound>> result;
    for (auto* voice:voices) { voice->addRef(); result.emplace_back(voice,[](Sound* v){v->release();}); }
    return result;
}
bool descendant(const SoundGroup* group,const SoundGroup* parent) {
    for (auto* current=group;current;current=current->getParent()) if (current==parent) return true;
    return false;
}
}
SoundManager::SoundManager() : mLife(std::make_shared<SoundManager*>(this)) {
    auto* master=new SoundGroup(this,"Master",nullptr); master->addRef();
    mGroups.emplace("Master",std::shared_ptr<SoundGroup>(master,[](SoundGroup* g){g->release();}));
    managers().push_back(this);
}
SoundManager::~SoundManager() {
    const auto portable=mPortableVoices;
    for(const auto& voice:portable)voice->stop();
    std::erase(managers(),this); *mLife=nullptr;
    for (auto& [name,group]:mGroups) { group->mManager=nullptr; group->mParent=nullptr; }
}
SoundGroup* SoundManager::getMasterGroup() const { return getGroup("Master"); }
SoundGroup* SoundManager::getGroup(const std::string& name) const {
    auto found=mGroups.find(name); return found==mGroups.end()?nullptr:found->second.get();
}
SoundGroup* SoundManager::createGroup(const std::string& name,SoundGroup* parent) {
    if (name.empty() || mGroups.contains(name)) throw std::invalid_argument("audio group name must be nonempty and unique");
    if (!parent) parent=getMasterGroup();
    if (!parent->isValid() || parent->manager()!=this) throw std::invalid_argument("audio group parent belongs to another manager");
    auto* group=new SoundGroup(this,name,parent); group->addRef();
    mGroups.emplace(name,std::shared_ptr<SoundGroup>(group,[](SoundGroup* g){g->release();})); return group;
}
void SoundManager::removeGroup(SoundGroup* group) {
    if (!group || group->manager()!=this || group==getMasterGroup()) throw std::invalid_argument("cannot remove this audio group");
    auto* parent=group->mParent;
    const auto voices=retainVoices(mResources);
    for (const auto& voice:voices) if (voice->getGroup()==group) voice->setGroup(parent);
    for(auto* emitter:mEmitters)if(emitter->getGroup()==group)emitter->setGroup(parent);
    for (auto& [name,child]:mGroups) if (child->mParent==group) child->mParent=parent;
    const std::string name=group->mName;
    group->cancelSchedule(); group->mManager=nullptr; group->mParent=nullptr;
    mGroups.erase(name); refreshVoices();
}
void SoundManager::setVoiceLimit(size_t limit) {
    if (!limit || limit<mVoices.size()) throw std::invalid_argument("voice limit must be positive and cover live voices");
    mVoiceLimit=limit;
}
bool SoundManager::registerVoice(Sound* voice) {
    if (std::find(mVoices.begin(),mVoices.end(),voice)!=mVoices.end()) return true;
    if (mVoices.size()>=mVoiceLimit) return false;
    mVoices.push_back(voice); return true;
}
void SoundManager::unregisterVoice(Sound* voice) { std::erase(mVoices,voice); }
void SoundManager::retainPortableVoice(Sound* voice) {
    if (std::any_of(mPortableVoices.begin(),mPortableVoices.end(),[voice](const auto& v){return v.get()==voice;}))return;
    voice->addRef();mPortableVoices.emplace_back(voice,[](Sound* v){v->release();});
}
void SoundManager::releasePortableVoice(Sound* voice) {
    auto found=std::find_if(mPortableVoices.begin(),mPortableVoices.end(),[voice](const auto& v){return v.get()==voice;});
    if(found!=mPortableVoices.end()){auto retained=std::move(*found);mPortableVoices.erase(found);}
}
float SoundManager::getVolume() const { return getMasterGroup()->getVolume(); }
bool SoundManager::isMuted() const { return getMasterGroup()->isMuted(); }
void SoundManager::refreshVoices() {
    const auto voices=retainVoices(mVoices);
    for (const auto& voice:voices) { voice->refreshSoundOutput(); voice->refreshPlaybackRate(); voice->reconcileVoicePause(); }
}
void SoundManager::advanceAudio() {
    DrawingAudioRuntime::sync(nullptr);
    const double now=double(OS::getMilliseconds())/1000;
    std::vector<std::shared_ptr<SoundGroup>> groups;
    for (const auto& [name,group]:mGroups) groups.push_back(group);
    for (const auto& group:groups) if (group->isValid() && group->getClock()==soundClock_Real) group->serviceReal();
    std::vector<std::shared_ptr<SoundEmitter>> emitters;
    for (auto* emitter:mEmitters) { emitter->addRef(); emitters.emplace_back(emitter,[](SoundEmitter* e){e->release();}); }
    for (const auto& emitter:emitters) {
        emitter->updateAttachment();
        if (emitter->getClock()==soundClock_Real && !emitter->hasLayerOwner()) emitter->serviceReal();
        else if(auto* scene=emitter->getScene();scene && (scene->isPaused() || scene->getTimeScale()==0)) {
            emitter->sampleSpatial(std::max(0.0,now-emitter->mLastSpatialTime));emitter->mLastSpatialTime=now;
        }
    }
    refreshVoices();
    const auto portable=mPortableVoices;
    for (const auto& voice:portable) if(voice->mVoiceActive)voice->serviceVoice();
}
void SoundManager::stopGroup(SoundGroup* group) {
    const auto voices=retainVoices(mVoices);
    for (const auto& voice:voices) if (descendant(voice->getGroup(),group)) voice->stop();
}
void SoundManager::sceneChanged(Scene* scene) {
    const auto liveManagers=managers();
    for (auto* manager:liveManagers) {
        if(scene->isDisposed()) {
            std::vector<std::shared_ptr<SoundEmitter>> emitters;
            for(auto* emitter:manager->mEmitters){emitter->addRef();emitters.emplace_back(emitter,[](SoundEmitter* e){e->release();});}
            for(const auto& emitter:emitters)if(emitter->getScene()==scene || emitter->owningPlaybackClockScene()==scene || (emitter->mVoice && emitter->mVoice->playbackClockScene()==scene)) {
                emitter->cancelSchedule();emitter->performPlayback(2);emitter->resetMotionHistory();
            }
            for(auto& [name,group]:manager->mGroups)if(group->getScene()==scene)group->cancelSchedule();
        }
        if(!scene->isDisposed())for(auto* emitter:manager->mEmitters)
            if(emitter->getScene()==scene || emitter->owningPlaybackClockScene()==scene || (emitter->mVoice && emitter->mVoice->playbackClockScene()==scene))emitter->publish();
        const auto voices=retainVoices(manager->mVoices);
        for (const auto& voice:voices) if (voice->getScene()==scene || voice->playbackClockScene()==scene) {
            if (scene->isDisposed()) voice->stop(); else {voice->refreshPlaybackRate();voice->reconcileVoicePause();}
        }
    }
}
void SoundManager::advanceSceneAudio(Scene* scene,double seconds) {
    DrawingAudioRuntime::sync(scene);
    const auto liveManagers=managers();
    for (auto* manager:liveManagers) {
        std::vector<std::shared_ptr<SoundGroup>> groups;
        for (const auto& [name,group]:manager->mGroups) groups.push_back(group);
        for (const auto& group:groups) if (group->isValid() && group->getClock()==soundClock_Scene && group->getScene()==scene) group->advanceManaged(seconds);
        std::vector<std::shared_ptr<SoundEmitter>> emitters;
        for (auto* emitter:manager->mEmitters) { emitter->addRef(); emitters.emplace_back(emitter,[](SoundEmitter* e){e->release();}); }
        for (const auto& emitter:emitters) if (emitter->getClock()==soundClock_Scene && emitter->getScene()==scene) emitter->advanceManaged(seconds);
    }
}
void SoundManager::advanceOwnerAudio(double seconds) {
    DrawingAudioRuntime::sync(nullptr,true);
    for(auto* manager:managers()) {
        std::vector<std::shared_ptr<SoundEmitter>> emitters;
        for(auto* e:manager->mEmitters){e->addRef();emitters.emplace_back(e,[](SoundEmitter* e){e->release();});}
        for(const auto& emitter:emitters){emitter->updateAttachment();if(emitter->hasLayerOwner() && !emitter->getScene())emitter->advanceManaged(seconds);}
    }
}
SoundGroup::SoundGroup(SoundManager* manager,std::string name,SoundGroup* parent) : mManager(manager),mParent(parent),mName(std::move(name)),mLastRealTime(double(OS::getMilliseconds())/1000) {
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    INIT_SCRIPT_OBJECT(mSoundGroupScriptObj);
#endif
}
SoundGroup::~SoundGroup() {
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    CleanupSoundGroupScriptObject(mSoundGroupScriptObj);
#endif
}
void SoundGroup::requireLive() const { if (!mManager) throw std::logic_error("audio group is removed"); }
void SoundGroup::publish() { if (mManager) mManager->refreshVoices(); }
float SoundGroup::getEffectiveVolume() const {
    float gain=1;
    for (auto* current=this;current;current=current->mParent) { if (current->mMuted) return 0; gain*=current->mGain; }
    return gain;
}
bool SoundGroup::isEffectivelyPaused() const {
    for (auto* current=this;current;current=current->mParent) if (current->mPaused) return true;
    return false;
}
SoundGroup& SoundGroup::setParent(SoundGroup* parent) {
    if (isRecordingOperation() && recordOperation("setParent",captureAnimationArguments(parent))) return *this;
    requireLive();
    if (!mParent || !parent || parent->manager()!=mManager || descendant(parent,this)) throw std::invalid_argument("invalid audio group parent or cycle");
    mParent=parent; publish(); return *this;
}
SoundGroup& SoundGroup::setVolume(float volume) {
    if (isRecordingOperation() && recordOperation("setVolume",captureAnimationArguments(volume))) return *this;
    requireLive(); validateImmediateOperation(); cancelAnimation(&mGain); mConfiguredGain=mGain=gainValue(volume); publish(); return *this;
}
SoundGroup& SoundGroup::setMute(bool muted) {
    if (isRecordingOperation() && recordOperation("setMute",captureAnimationArguments(muted))) return *this;
    requireLive(); mMuted=muted; publish(); return *this;
}
SoundGroup& SoundGroup::pause() {
    if (isRecordingOperation() && recordOperation("pause",{})) return *this;
    requireLive(); mPaused=true; publish(); return *this;
}
SoundGroup& SoundGroup::resume() {
    if (isRecordingOperation() && recordOperation("resume",{})) return *this;
    requireLive(); mPaused=false; publish(); return *this;
}
SoundGroup& SoundGroup::stop() {
    if (isRecordingOperation() && recordOperation("stop",{})) return *this;
    requireLive(); mManager->stopGroup(this); return *this;
}
SoundGroup& SoundGroup::fadeTo(float volume,double durationSeconds,EasingFunc easing) {
    if (isRecordingOperation() && recordOperation("fadeTo",captureAnimationArguments(volume,durationSeconds,easing))) return *this;
    requireLive(); volume=gainValue(volume); validateScriptEdit();validateDuration(durationSeconds);
    if (!easing) throw std::invalid_argument("audio easing must be valid");
    const bool immediate=durationSeconds==0 && !mAppendAnimation && mDelaySeconds==0;
    beginAnimationRequest(); scheduleAnimation(&mGain,volume,durationSeconds,easing); finishAnimationRequest();
    if (immediate) mConfiguredGain=volume;
    publish(); return *this;
}
SoundGroup& SoundGroup::fadeBy(float delta,double durationSeconds,EasingFunc easing) {
    if (isRecordingOperation() && recordOperation("fadeBy",captureAnimationArguments(delta,durationSeconds,easing))) return *this;
    requireLive(); if (!std::isfinite(delta)) throw std::invalid_argument("audio gain delta must be finite");
    const bool deferred=mAppendAnimation || mDelaySeconds>0;
    fadeTo(deferred?0:gainValue(mGain+delta),durationSeconds,easing);
    if (deferred) { mAnimations.back().targetVal=delta; mAnimations.back().targetMode=animationMode_Add; }
    return *this;
}
void SoundGroup::animationStarting(Animation& animation) {
    if (animation.value==&mGain) mConfiguredGain=animation.targetVal=gainValue(animation.targetVal);
}
SoundGroup& SoundGroup::setClock(SoundClock clock,Scene* scene) {
    if (isRecordingOperation() && recordOperation("setClock",captureAnimationArguments(clock,scene))) return *this;
    requireLive();
    if (clock<soundClock_Real || clock>soundClock_Manual || (clock==soundClock_Scene && (!scene || scene->isDisposed()))) throw std::invalid_argument("invalid audio clock or scene");
    mClock=clock; mScene=scene?scene->audioLifetime():std::weak_ptr<Scene*>{}; mLastRealTime=double(OS::getMilliseconds())/1000; return *this;
}
Scene* SoundGroup::getScene() const { auto life=mScene.lock(); return life?*life:nullptr; }
void SoundGroup::advanceManaged(double seconds) {
    mManagedAdvance=true; try { animate(seconds); } catch (...) { mManagedAdvance=false; throw; } mManagedAdvance=false;
}
void SoundGroup::serviceReal() { const double now=double(OS::getMilliseconds())/1000; const double seconds=std::max(0.0,now-mLastRealTime); mLastRealTime=now; advanceManaged(seconds); }
bool SoundGroup::animate(double seconds) {
    requireLive(); if (mClock!=soundClock_Manual && !mManagedAdvance) throw std::logic_error("managed audio groups advance on their selected clock");
    const bool changed=AnimatedBase::animate(seconds); publish(); return changed;
}
std::vector<const float*> SoundGroup::tweenFields() const { auto fields=AnimatedBase::tweenFields(); fields.push_back(&mGain); return fields; }

void Sound::bindSoundManager(SoundManager* manager) { mAudioManager=manager; mAudioManagerLife=manager->audioLifetime(); manager->mResources.push_back(this); }
SoundManager* Sound::audioManager() const { const auto life=mAudioManagerLife.lock(); return life?*life:nullptr; }
SoundGroup* Sound::getGroup() const {
    if (mGroup && mGroup->isValid()) return mGroup;
    const auto* manager=audioManager(); return manager?manager->getMasterGroup():nullptr;
}
Sound& Sound::setGroup(SoundGroup* group) {
    if (group && (!group->isValid() || group->manager()!=audioManager())) throw std::invalid_argument("audio group belongs to another manager or is removed");
    if (group) group->addRef();
    if (mGroup) mGroup->release();
    mGroup=group; refreshSoundOutput(); reconcileVoicePause(); return *this;
}
Scene* Sound::getScene() const { auto life=mAudioScene.lock(); return life?*life:nullptr; }
Sound& Sound::setScene(Scene* scene) {
    if (scene && scene->isDisposed()) throw std::invalid_argument("audio scene is disposed");
    mAudioScene=scene?scene->audioLifetime():std::weak_ptr<Scene*>{}; refreshPlaybackRate(); reconcileVoicePause(); return *this;
}
SoundPausePolicy Sound::getPausePolicy() const {
    if (mPausePolicy!=soundPause_Automatic) return mPausePolicy;
    if (mOrigin && mOrigin->mPausePolicy!=soundPause_Automatic) return mOrigin->mPausePolicy;
    return mAnimationPlayback || mLoopSound?soundPause_WithScene:soundPause_ContinuePlayback;
}
Sound& Sound::setPausePolicy(SoundPausePolicy policy) {
    if (policy<soundPause_Automatic || policy>soundPause_WithScene) throw std::invalid_argument("invalid sound pause policy");
    mPausePolicy=policy; reconcileVoicePause();
    if (auto* manager=audioManager()) { const auto voices=retainVoices(manager->mVoices); for (const auto& voice:voices) if (voice->mOrigin.get()==this) voice->reconcileVoicePause(); }
    return *this;
}
float Sound::getEffectiveVolume() const { auto* group=getGroup(); return mCurrentVolume*(group?group->getEffectiveVolume():1); }
void Sound::refreshSoundOutput() { applyOutputGain(getEffectiveVolume()); }
bool Sound::beginVoice(bool animationPlayback) {
    mAnimationPlayback=animationPlayback;
    auto* manager=audioManager();
    if (!manager || (getScene() && getScene()->isDisposed()) || !manager->registerVoice(this)) {
        mPlaybackState=soundState_Failed; mPlaybackError=getScene() && getScene()->isDisposed()?"audio scene is disposed":"audio voice budget exhausted or manager unavailable";
        notifySoundEvent(soundEvent_FailedToPlay); return false;
    }
    ++mPlaybackGeneration; mVoiceActive=true; mAnimationPlayback=animationPlayback;
    mPlaybackState=soundState_Starting; mPlaybackError.clear(); return true;
}
void Sound::endVoice() {
    if (auto* manager=audioManager()) manager->unregisterVoice(this);
    mVoiceActive=false; mCallerPaused=false; mPlaybackState=soundState_Stopped;
}
void Sound::reconcileVoicePause() {
    if (!mVoiceActive || mUpdatingPause) return;
    const auto* scene=getScene(); const auto* group=getGroup();
    const bool paused=mCallerPaused || (mFollowAnimClock && getEffectivePlaybackRate()==0) || (group && group->isEffectivelyPaused()) ||
        (scene && getPausePolicy()==soundPause_WithScene && (scene->isPaused() || scene->getTimeScale()==0));
    mUpdatingPause=true;
    try { if (paused && !mPaused) pause(); else if (!paused && mPaused) resume(); }
    catch (...) { mUpdatingPause=false; throw; }
    mUpdatingPause=false;
    mPlaybackState=paused?soundState_Paused:soundState_Playing;
}
Sound* Sound::resolveResource(const std::string& key) {
    if(key.empty() || key.size()>1000000)throw std::runtime_error("sound resource reference is missing or too long");
    auto& manager=SoundManager::instance();
    for(auto* resource:manager.mResources)if(!resource->mOrigin && resource->resourceKey()==key)return resource;
    if(auto* resource=Sound::createSoundFromFile(key.c_str()))return resource;
    auto& resources=ResourceManager::instance();
    if(!resources.getResourcePaths().empty())if(auto* resource=resources.getSound(key.c_str()))return resource;
    throw std::runtime_error("unresolved sound resource: "+key);
}
void Sound::copySoundConfiguration(const Sound& source) {
    mResourceKey=source.mResourceKey; mConfiguredVolume=source.mConfiguredVolume; mLoopSound=source.mLoopSound; mPanSpanPixels=source.mPanSpanPixels;
    auto* origin=const_cast<Sound*>(&source); origin->addRef(); mOrigin=std::shared_ptr<Sound>(origin,[](Sound* s){s->release();});
    mPlaybackRate=source.mPlaybackRate;mFollowAnimClock=source.mFollowAnimClock;
    mAnimationClockRate=source.mAnimationClockRate;mSceneClockRate=source.mSceneClockRate;mPlaybackClockScene=source.mPlaybackClockScene;
    mAudioScene=source.mAudioScene; setGroup(source.getGroup());
}
void Sound::notifySoundEvent(long code) {
    const auto callback=mVoiceEventCallback;
    if(callback){callback(code);return;}
    auto* source=!mAnimationPlayback && mOrigin?mOrigin.get():this;
    SoundEventInfo info{code,source};source->postEvent(eventType_SoundEvent,&info);
}
uint32 SoundGroup::getSerializedSize(ISerializer*) const {throw std::logic_error("persist named groups with SoundManager.exportSettings(), not a live group snapshot");}
void SoundGroup::serialize(ISerializer*) const {throw std::logic_error("persist named groups with SoundManager.exportSettings(), not a live group snapshot");}
void SoundGroup::deserialize(IDeserializer*) {throw std::logic_error("restore named groups with SoundManager.importSettings()");}
#include "animation-operations-soundgroup.inc"
} // namespace pdg
#endif
