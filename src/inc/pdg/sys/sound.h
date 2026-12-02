// -----------------------------------------------
// sound.h
//
// sound functionality
//
// Written by Ed Zavada, 2004-2014
// Copyright (c) 2014, Dream Rock Studios, LLC
//
// Permission is hereby granted, free of charge, to any person obtaining a
// copy of this software and associated documentation files (the
// "Software"), to deal in the Software without restriction, including
// without limitation the rights to use, copy, modify, merge, publish,
// distribute, sublicense, and/or sell copies of the Software, and to permit
// persons to whom the Software is furnished to do so, subject to the
// following conditions:
//
// The above copyright notice and this permission notice shall be included
// in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
// OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
// MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
// NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
// DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
// OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
// USE OR OTHER DEALINGS IN THE SOFTWARE.
//
// -----------------------------------------------


#ifndef SOUND_H_INCLUDED
#define SOUND_H_INCLUDED

#include "pdg_project.h"

#include "pdg/sys/global_types.h"
#include "pdg/sys/platform.h"
#include "pdg/sys/refcounted.h"
#include "pdg/sys/singleton.h"
#include "pdg/sys/eventemitter.h"
#include "pdg/sys/easing.h"
#include "pdg/sys/memstats.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <memory>
#include <string>
#include <vector>
#include <map>
#include <functional>

#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
#include "pdg_script_bindings.h"
#endif

namespace pdg {
class SoundControls;
class SoundGroup;
class SoundEmitter;
class Scene;
class SoundManager;
enum SoundPausePolicy { soundPause_Automatic, soundPause_ContinuePlayback, soundPause_WithScene };
enum SoundPlaybackState { soundState_Stopped, soundState_Starting, soundState_Playing, soundState_Paused, soundState_Failed };

// Public audio timing uses seconds. Legacy device adapters convert only here.
inline void validateSoundSeconds(double seconds, bool allowNegative = false) {
    if (!std::isfinite(seconds) || (!allowNegative && seconds < 0))
        throw std::invalid_argument("sound time must be finite seconds with a valid sign");
}
inline ms_delta soundSecondsToMilliseconds(double seconds, bool allowNegative = false) {
    validateSoundSeconds(seconds, allowNegative);
    const long double milliseconds = static_cast<long double>(seconds) * 1000;
    if (milliseconds >= std::ldexp(1.0L, 63) ||
        milliseconds < -std::ldexp(1.0L, 63))
        throw std::out_of_range("sound time exceeds backend range");
    return static_cast<ms_delta>(milliseconds);
}

//! \addtogroup Sound
//! Collection of classes, types and constants that are used for audio (sound and music)

// -----------------------------------------------------------------------------------
//! Sound
//! A simple sound that can be played over your speakers
//! \ingroup Sound
// -----------------------------------------------------------------------------------

class Sound : public EventEmitter, public RefCountedObj {
public:

    //! plays sound immediately
    virtual Sound& play(float vol = 1.0, int32 offsetX = 0, float pitch = 0.0,
                        double fromSeconds = 0, double lengthSeconds = -1) = 0;

	//! starts playing sound immediately
    virtual Sound& start() = 0;

	//! stops playing sound immediately
    virtual Sound& stop() = 0;

	//! pauses playback
	virtual Sound& pause() = 0;

	//! resumes playback after pausing
	virtual Sound& resume() = 0;

	//! tells if sound is paused
	virtual bool    isPaused() { return mPaused; }

	//! Turns on/off looping of sound
	//! returns this sound for chaining calls
	virtual Sound&  setLooping(bool loopingOn) { mLoopSound = loopingOn; reconcileVoicePause(); return *this; }

	//! tells if sound is looping
	virtual bool    isLooping() { return mLoopSound; }

    //! set volume level for this sound only
    //! 1.0 is max, 0.0 is silent
	//! returns this sound for chaining calls
    virtual Sound&  setVolume(float level) = 0;

	//! get current volume level for this sound only
	virtual float	getVolume() { return mCurrentVolume; }

    //! set pitch for this sound only
	//! returns this sound for chaining calls
    virtual Sound&  setPitch(float pitchOffset) = 0;

	//! change the pitch level over time
	virtual Sound& changePitch(float targetOffset, double durationSeconds,
                         EasingFunc easing = easeInOutQuad) = 0;

    //! Pitch-preserving media speed: 1 is normal, portable PCM/worklet range [1/16,16].
    //! Legacy platform-only codecs may reject rates unavailable to their processor.
    //! Seeking/ranges remain in original-resource seconds. Live changes are bounded by the device queue.
    Sound& setPlaybackRate(float rate);
    float getPlaybackRate() const {return mPlaybackRate;}
    //! Opt in to the owning animation clock, including nested speedUp/slowDown and Scene scale.
    //! Disabled by default. The explicit playback rate multiplies the owning clock rate.
    Sound& setFollowAnimClock(bool follow);
    bool getFollowAnimClock() const {return mFollowAnimClock;}
    //! Actual requested rate, or zero while its opted-in animation clock is paused.
    float getEffectivePlaybackRate() const;

    //! set the X offset from the center of the screen for this sound only
	//! returns this sound for chaining calls
    virtual Sound&  setOffsetX(int32 offsetX) = 0;

	//! change the X offset from the center of the screen over time	//! returns this sound for chaining calls
	virtual Sound& changeOffsetX(int32 targetOffset, double durationSeconds,
                         EasingFunc easing = linearTween) = 0;

    //! Fade to zero volume and stop over the course of durationSeconds seconds
	virtual Sound& fadeOut(double durationSeconds, EasingFunc easing = linearTween) = 0;

	//! Fade in to full volume over durationSeconds seconds. If the sound was not already playing, start it.
	virtual Sound& fadeIn(double durationSeconds, EasingFunc easing = linearTween) = 0;

	//! Fade up or down to reach a new volume level over durationSeconds seconds. If the sound was not already playing, start it.
	virtual Sound& changeVolume(float level, double durationSeconds, EasingFunc easing = linearTween) = 0;

    //! Change local volume without implicitly starting playback.
    Sound& fadeTo(float level, double durationSeconds, EasingFunc easing = linearTween);
    //! Change local volume by a signed delta; clamp the resulting target to [0, 1].
    Sound& fadeBy(float delta, double durationSeconds, EasingFunc easing = linearTween);
    //! Portable stereo balance: -1 left, 0 center, +1 right.
    virtual Sound& setPan(float pan) = 0;
    float getPan() const { return mPan; }
    float getPitch() const { return mPitchOffset; }
    virtual unsigned getChannelCount() const {return 0;}
    virtual bool supportsPitch(float octaves) const { return octaves==0; }
    virtual std::string getPitchProcessor() const {return "none";}
    virtual double getPitchLatencySeconds() const {return -1;}
    std::string getPitchCapabilities() const;
    Sound& changePan(float pan, double durationSeconds, EasingFunc easing = linearTween);
    //! Explicit positive center-to-edge pixel distance for legacy offsetX calls.
    Sound& setPanSpanPixels(float pixels);
    float offsetToPan(int32 pixels) const;

	//! skip forward (positive value) or backward (negative value) by deltaSeconds
	//! returns this sound for chaining calls
	virtual Sound&  skip(double deltaSeconds) = 0;

    //! Configure the retained voice interval in seconds; active playback must be stopped first.
    virtual Sound& setPlaybackRange(double fromSeconds=0,double lengthSeconds=-1);

    //! skip to a specific point in the sound
	//! returns this sound for chaining calls
	virtual Sound&  skipTo(double positionSeconds) = 0;

    Sound& setGroup(SoundGroup* group);
    SoundGroup* getGroup() const;
    Sound& setScene(Scene* scene);
    Scene* getScene() const;
    Sound& setPausePolicy(SoundPausePolicy policy);
    SoundPausePolicy getPausePolicy() const;
    SoundPlaybackState getPlaybackState() const { return mPlaybackState; }
    const std::string& getPlaybackError() const { return mPlaybackError; }
    float getEffectiveVolume() const;
    float getConfiguredVolume() const {return mConfiguredVolume;}

    static Sound* createSoundFromData(const char* soundName, char* soundData, long soundDataLen);
    static Sound* createSoundFromFile(const char* soundFileName);

#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
	static Sound* createEmptySoundForIntrospection();

	SCRIPT_OBJECT_REF mSoundScriptObj;
#endif

#ifndef PDG_INTERNAL_LIB
protected:
#endif
/// @cond INTERNAL
    Sound() : mLoopSound(false), mPaused(false), mCurrentVolume(0.0f) {
    	#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    		INIT_SCRIPT_OBJECT(mSoundScriptObj);
    	#endif
    }
    virtual ~Sound();

    Sound& scheduleSoundVolume(float target, double seconds, EasingFunc easing, bool stopWhenDone = false);
    Sound& scheduleSoundPitch(float target, double seconds, EasingFunc easing);
    void advanceSoundControls();
    void advanceSoundControls(double seconds);
    void cancelSoundControls();
    void soundVolumeEdited(float level);
    void soundPitchEdited(float offset);
    void soundPanEdited(float pan);
    SoundControls& controls();
    void bindSoundManager(SoundManager*);
    SoundManager* audioManager() const;
    bool beginVoice(bool animationPlayback);
    void endVoice();
    void reconcileVoicePause();
    void refreshSoundOutput();
    virtual void applyOutputGain(float gain) = 0;
    virtual void applyPlaybackRate(float rate);
    void refreshPlaybackRate();
    void setAnimationClockRate(double rate,bool sceneClock);
    void configurePlaybackClock(float rate,bool follow,double animationRate,bool sceneClock,Scene* clockScene=nullptr);
    Scene* playbackClockScene() const;
public:
    virtual Sound* createVoiceCopy() = 0;
    virtual Sound* createSpatialVoiceCopy() {throw std::runtime_error("spatial stereo processing is unavailable");}
    virtual void setSpatialChannelGains(float,float) {throw std::runtime_error("spatial channel gains are unavailable");}
    virtual void serviceVoice() {}
    void notifySoundEvent(long code);
    void setVoiceEventCallback(std::function<void(long)> callback) { mVoiceEventCallback=std::move(callback); }
protected:
    void copySoundConfiguration(const Sound& source);
public:
    const std::string& resourceKey() const {return mResourceKey;}
    void setResourceKey(std::string key) {mResourceKey=std::move(key);}
    static Sound* resolveResource(const std::string& key);
protected:
    std::string mResourceKey;
    std::function<void(long)> mVoiceEventCallback;
    friend class SoundManager;
    friend class SoundEmitter;
    SoundManager* mAudioManager=nullptr;
    std::weak_ptr<SoundManager*> mAudioManagerLife;
    SoundGroup* mGroup=nullptr;
    std::weak_ptr<Scene*> mAudioScene,mPlaybackClockScene;
    std::shared_ptr<Sound> mOrigin;
    SoundPausePolicy mPausePolicy=soundPause_Automatic;
    bool mAnimationPlayback=false,mCallerPaused=false,mUpdatingPause=false,mVoiceActive=false;
    SoundPlaybackState mPlaybackState=soundState_Stopped;
    std::string mPlaybackError;
    uint64 mPlaybackGeneration=0;
    friend class SoundControls;
    SoundControls* mControls = nullptr;
    bool mApplyingControls = false;
    float mPlaybackRate=1,mAppliedPlaybackRate=1;
    double mAnimationClockRate=1;
    bool mFollowAnimClock=false,mSceneClockRate=true;
    float mPitchOffset = 0;
    float mPan = 0;
    float mPanSpanPixels = 0;
    float mConfiguredVolume = 1;

	bool mLoopSound;
	bool mPaused;
	float mCurrentVolume;
/// @endcond
};


// -----------------------------------------------------------------------------------
//! SoundManager
//! used for application wide sound settings and options
//! \ingroup Managers
//! \ingroup Sound
// -----------------------------------------------------------------------------------

class SoundManager : public Singleton<SoundManager> {
friend class Singleton<SoundManager>;
friend class Sound;
friend class SoundEmitter;
public:

    // Load sound from the SoundFactory. Returns true if sound loaded ok.
/*    virtual bool    loadSound(int internalID, int resourceID) = 0;

    // Gets a pointer to a sound specified by the internal ID.
    virtual Sound*  getSound(int internalID) = 0;
*/
	// set volume for all sounds. Individual sounds may have separate volumes, but they are
    // treated as a relative volume with this being max
    // 1.0 is max, 0.0 is silent
    virtual void    setVolume(float level) = 0;

    // turn on and off the playing of sounds altogether. setMute(false) restores all sounds
    // to previous levels
    virtual void    setMute(bool muted) = 0;

    // give time to the sound layer to do anything it may need to do, such as refilling buffers
    virtual void    idle() = 0;

    // stop all currently playing sounds
    virtual void    stopAllSounds() = 0;

    // check if we're in shutdown mode (used internally to prevent hitches during normal operation)
    virtual bool    isShuttingDown() const = 0;

// lifecycle
/// @cond CXX
    virtual ~SoundManager();
    SoundGroup* getMasterGroup() const;
    SoundGroup* createGroup(const std::string& name,SoundGroup* parent=nullptr);
    SoundGroup* getGroup(const std::string& name) const;
    void removeGroup(SoundGroup* group);
    size_t getVoiceLimit() const { return mVoiceLimit; }
    size_t getLiveVoiceCount() const { return mVoices.size(); }
    void setVoiceLimit(size_t limit);
    float getVolume() const;
    bool isMuted() const;
    virtual std::string getDeviceState() const {return mDeviceState;}
    virtual void resumeAudioDevice() {}
    std::string exportSettings() const;
    void importSettings(const std::string& json);
    /// @cond INTERNAL
    void reportDeviceState(const std::string& state){mDeviceState=state;}
    bool registerVoice(Sound*);
    void unregisterVoice(Sound*);
    void retainPortableVoice(Sound*);
    void releasePortableVoice(Sound*);
    void refreshVoices();
    void advanceAudio();
    void stopGroup(SoundGroup*);
    static void sceneChanged(Scene*);
    static void advanceSceneAudio(Scene*,double seconds);
    static void advanceOwnerAudio(double seconds);
    std::weak_ptr<SoundManager*> audioLifetime() const { return mLife; }
    /// @endcond
/// @endcond

protected:
/// @cond INTERNAL
	static SoundManager* createSingletonInstance();
    SoundManager();
    std::shared_ptr<SoundManager*> mLife;
    std::map<std::string,std::shared_ptr<SoundGroup>> mGroups;
    std::vector<Sound*> mVoices;
    std::vector<std::shared_ptr<Sound>> mPortableVoices;
    std::vector<Sound*> mResources;
    std::vector<SoundEmitter*> mEmitters;
    std::string mDeviceState="uninitialized";
    size_t mVoiceLimit=64;
/// @endcond
};

extern MemStats gSoundStats;

} // end namespace pdg

#endif // SOUND_H_INCLUDED
