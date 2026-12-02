#ifndef PDG_SOUND_GROUP_H_INCLUDED
#define PDG_SOUND_GROUP_H_INCLUDED
#include "pdg/sys/animated.h"
#include "pdg/sys/eventemitter.h"
#include "pdg/sys/refcounted.h"
#include <string>
#include "pdg/sys/soundtypes.h"

#ifndef PDG_NO_SOUND
namespace pdg {
class SoundManager;
class Scene;
/** Manager-owned hierarchical audio controls. Fades change local gain only.
 * Removing a group invalidates its wrapper and reparents descendants to its parent.
 */
class SoundGroup : public Animated<SoundGroup>, public EventEmitter {
public:
    ~SoundGroup() override;
    const std::string& getName() const { return mName; }
    bool isValid() const { return mManager!=nullptr; }
    SoundGroup* getParent() const { return mParent; }
    float getVolume() const { return mGain; }
    float getConfiguredVolume() const { return mConfiguredGain; }
    float getEffectiveVolume() const;
    bool isMuted() const { return mMuted; }
    bool isPaused() const { return mPaused; }
    bool isEffectivelyPaused() const;
    SoundGroup& setParent(SoundGroup* parent);
    SoundGroup& setVolume(float volume);
    SoundGroup& setMute(bool muted);
    SoundGroup& pause();
    SoundGroup& resume();
    SoundGroup& stop();
    SoundGroup& fadeTo(float volume, double durationSeconds, EasingFunc easing=linearTween);
    SoundGroup& fadeBy(float delta, double durationSeconds, EasingFunc easing=linearTween);
    SoundGroup& setClock(SoundClock clock,Scene* scene=nullptr);
    SoundClock getClock() const { return mClock; }
    Scene* getScene() const;
#ifndef PDG_INTERNAL_LIB
protected:
#endif
    /// @cond INTERNAL
    bool animate(double seconds) override;
    /// @endcond
public:
    /// @cond INTERNAL
    void advanceManaged(double seconds);
    void serviceReal();
    /// @endcond
    uint32 getMyClassTag() const override { return CLASSTAG_SOUND_GROUP; }
    uint32 getSerializedSize(ISerializer*) const override;
    void serialize(ISerializer*) const override;
    void deserialize(IDeserializer*) override;
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    SCRIPT_OBJECT_REF mSoundGroupScriptObj;
#endif
    /// @cond INTERNAL
    SoundManager* manager() const { return mManager; }
    /// @endcond
protected:
    friend class SoundManager;
    SoundGroup(SoundManager*,std::string name,SoundGroup* parent);
    void requireLive() const;
    void publish();
    uint32 scriptClassTag() const override { return CLASSTAG_SOUND_GROUP; }
    std::vector<const float*> tweenFields() const override;
    void animationStarting(Animation&) override;
    SoundManager* mManager;
    SoundGroup* mParent;
    std::string mName;
    float mGain=1,mConfiguredGain=1;
    bool mMuted=false,mPaused=false,mManagedAdvance=false;
    SoundClock mClock=soundClock_Real;
    std::weak_ptr<Scene*> mScene;
    double mLastRealTime=0;
};
}
#endif // PDG_NO_SOUND
#endif
