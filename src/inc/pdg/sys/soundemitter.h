#ifndef PDG_SOUND_EMITTER_H_INCLUDED
#define PDG_SOUND_EMITTER_H_INCLUDED
#include "pdg/sys/animated.h"
#include "pdg/sys/eventemitter.h"
#include "pdg/sys/sound.h"
#include "pdg/sys/soundtypes.h"
#include "pdg/sys/spatialtransform.h"
#include "pdg/sys/soundspatial.h"
#ifndef PDG_NO_SOUND
namespace pdg {
class Sprite;
class Particle;
class Part;
/** Independent animated playback of a reusable Sound resource.
 * Live and recorded chains share volume, octave pitch, normalized pan and
 * playback actions. Managed emitters advance once on their selected clock.
 */
class SoundEmitter : public Animated<SoundEmitter>, public EventEmitter {
public:
    explicit SoundEmitter(Sound* sound=nullptr,SoundManager* manager=nullptr);
    ~SoundEmitter() override;
    SoundEmitter& setSound(Sound* sound);
    Sound* getSound() const { return mSound; }
    SoundEmitter& setGroup(SoundGroup* group);
    SoundGroup* getGroup() const;
    SoundEmitter& setScene(Scene* scene);
    Scene* getScene() const;
    SoundEmitter& setClock(SoundClock clock);
    SoundClock getClock() const { return mClock; }
    SoundEmitter& setPausePolicy(SoundPausePolicy policy);
    SoundPausePolicy getPausePolicy() const;
    SoundEmitter& setLooping(bool looping);
    bool isLooping() const { return mLooping; }
    SoundEmitter& setPlaybackRange(double fromSeconds=0,double lengthSeconds=-1);
    SoundEmitter& skip(double deltaSeconds);
    SoundEmitter& skipTo(double positionSeconds);
    SoundEmitter& start();
    SoundEmitter& stop();
    SoundEmitter& pause();
    SoundEmitter& resume();
    bool isPaused() const;
    bool isPlaying() const;
    SoundPlaybackState getPlaybackState() const;
    std::string getPlaybackError() const {return mVoice?mVoice->getPlaybackError():std::string();}
    SoundEmitter& setVolume(float volume);
    float getVolume() const { return mVolume; }
    float getConfiguredVolume() const { return mConfiguredVolume; }
    SoundEmitter& fadeTo(float volume,double durationSeconds,EasingFunc easing=linearTween);
    SoundEmitter& fadeBy(float delta,double durationSeconds,EasingFunc easing=linearTween);
    SoundEmitter& fadeIn(double durationSeconds,EasingFunc easing=linearTween);
    SoundEmitter& fadeOut(double durationSeconds,EasingFunc easing=linearTween);
    SoundEmitter& setPitch(float octaves);
    float getPitch() const { return mPitch; }
    SoundEmitter& changePitch(float octaves,double durationSeconds,EasingFunc easing=easeInOutQuad);
    SoundEmitter& setPlaybackRate(float rate);
    float getPlaybackRate() const {return mPlaybackRate>0?mPlaybackRate:mSound?mSound->getPlaybackRate():1;}
    SoundEmitter& setFollowAnimClock(bool follow);
    bool getFollowAnimClock() const;
    float getEffectivePlaybackRate() const;
    SoundEmitter& setPan(float pan);
    float getPan() const { return mPan; }
    SoundEmitter& changePan(float pan,double durationSeconds,EasingFunc easing=linearTween);
    SoundEmitter& setSpatialMode(SoundSpatialMode mode);
    SoundSpatialMode getSpatialMode() const {return mSpatialMode;}
    SoundEmitter& setAutomaticSpatialEffects(bool distanceGain=true,bool pan=true,bool doppler=true);
    SoundEmitter& resetMotionHistory();
    SoundEmitter& attachToSprite(Sprite* owner,const Point& offset=Point(0,0),bool finishOneShot=false);
    SoundEmitter& attachToPart(Part* owner,const Point& offset=Point(0,0),bool finishOneShot=false);
    SoundEmitter& attachToParticle(Particle* owner,const Point& offset=Point(0,0),bool finishOneShot=false);
    SoundEmitter& detach(bool finishOneShot=false);
    bool isAttached() const;
    Point getWorldPosition() const;
    SoundSpatialResult getSpatialResult() const {return mSpatialResult;}
#ifndef PDG_INTERNAL_LIB
protected:
#endif
    /// @cond INTERNAL
    bool animate(double seconds) override;
    /// @endcond
public:
    uint32 getSerializedSize(ISerializer*) const override;
    void serialize(ISerializer*) const override;
    void deserialize(IDeserializer*) override;
    std::string exportDefinition() const;
    SoundEmitter& importDefinition(const std::string& json);
    uint32 getMyClassTag() const override { return CLASSTAG_SOUND_EMITTER; }
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    SCRIPT_OBJECT_REF mSoundEmitterScriptObj;
#endif
    /// @cond INTERNAL
    void advanceManaged(double seconds);
    void serviceReal();
    void sampleSpatial(double realSeconds);
    void ownerDisposed();
    void updateAttachment();
    bool hasLayerOwner() const;
    /// @endcond
protected:
    friend class SoundManager;
    friend class DrawingAudioRuntime;
    double mRangeFrom=0,mRangeLength=-1,mSeekPosition=0;
    SoundManager* manager() const;
    void publish();
    void performPlayback(int action);
    SoundEmitter& playbackAction(int action);
    SoundEmitter& tween(float* field,float target,double seconds,EasingFunc easing,uint8 completion=0,bool relative=false);
    uint32 scriptClassTag() const override { return CLASSTAG_SOUND_EMITTER; }
    std::vector<const float*> tweenFields() const override;
    void animationStarting(Animation&) override;
    void easingCompleted(const Animation&) override;
    std::weak_ptr<SoundManager*> mManagerLife;
    Sound* mSound=nullptr;
    Sound* mVoice=nullptr;
    SoundGroup* mGroup=nullptr;
    std::weak_ptr<Scene*> mScene;
    SoundClock mClock=soundClock_Real;
    SoundPausePolicy mPausePolicy=soundPause_Automatic;
    bool mLooping=false,mManagedAdvance=false;
    float mVolume=1,mConfiguredVolume=1,mPitch=0,mPan=0,mPlaybackAction=0,mPlaybackRate=0;
    int mFollowAnimClock=-1; // inherit the source Sound unless explicitly overridden
    double observedAnimationClockRate() const;
    Scene* owningPlaybackClockScene() const;
    bool mStopCompleted=false;
    double mLastRealTime=0;
    SoundSpatialMode mSpatialMode=soundSpatial_Screen;
    bool mAutomaticGain=false,mAutomaticPan=false,mAutomaticDoppler=false,mMotionValid=false;
    Point mPreviousPosition,mPreviousListener;
    uint64_t mProfileRevision=0;
    double mLastSpatialTime=0;
    SoundSpatialResult mSpatialResult;
    std::weak_ptr<AnimatedBase*> mOwner;
    Point mOwnerOffset{0,0},mLastWorldPosition{0,0};
    bool mFinishOneShot=false,mDetachedTail=false;
    void attach(AnimatedBase*,const Point&,bool);
};
}
#endif
#endif
