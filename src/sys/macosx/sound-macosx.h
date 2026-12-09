// -----------------------------------------------
// sound-macosx.h
// 
// simple sound functionality
//
// Written by Ed Zavada, 2004-2012
// Copyright (c) 2012, Dream Rock Studios, LLC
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


#ifndef PDG_SOUNDMAC_H_INCLUDED
#define PDG_SOUNDMAC_H_INCLUDED

#include "pdg_project.h"

#include "pdg/sys/sound.h"

#include <string>
#include <CoreFoundation/CFURL.h>

namespace pdg {

class SoundManagerMac;

// -----------------------------------------------------------------------------------
// Sound Wave
// A simple sound that can be played over your speakers
// -----------------------------------------------------------------------------------

class SoundMac : public Sound {
public:
    bool supportsPitch(float octaves) const override;
    Sound* createVoiceCopy() override;
    Sound* createSpatialVoiceCopy() override;
    unsigned getChannelCount() const override;
    const std::string& pcmSourcePath() const {return mFilename;}
    SoundMac(SoundManager* sndMgr, const char* extension);
	SoundMac(SoundMac* snd);
    virtual ~SoundMac();

    // plays sound immediately, fire and forget new instance of sound 
    virtual Sound& play(float vol, int32 offsetX, float pitch, double fromSeconds, double lengthSeconds) override;
	// play this sound
    std::string getPitchProcessor() const override {return supportsPitch(1)?"apple-spectral":"none";}
    virtual Sound& setPlaybackRange(double fromSeconds,double lengthSeconds) override;
    Sound& start() override;
    virtual Sound& stop() override;
	// pauses playback
	virtual Sound& pause() override;
	// resumes playback after pausing
	virtual Sound& resume() override;
    // set volume level for this sound only - 1.0 is max, 0.0 is silent
	// returns this sound for chaining calls
    virtual Sound&  setVolume(float level) override;

    // set pitch for this sound only
	// returns this sound for chaining calls
    virtual Sound&  setPitch(float pitchOffset) override;
    void applyPlaybackRate(float rate) override;
	// change the pitch level over time
	virtual Sound& changePitch(float targetOffset, double durationSeconds, EasingFunc easing) override;
    // set the X offset from the center of the screen for this sound only
	// returns this sound for chaining calls
    virtual Sound& setPan(float pan) override;
	virtual Sound&  setOffsetX(int32 offsetX) override;
	// change the X offset from the center of the screen over time
	virtual Sound& changeOffsetX(int32 targetOffset, double durationSeconds, EasingFunc easing) override;

    // Fade to zero volume and stop over the course of durationSeconds seconds
	virtual Sound& fadeOut(double durationSeconds, EasingFunc easing) override;
	// Fade in to full volume over durationSeconds seconds. If the sound was not already playing, start it.
	virtual Sound& fadeIn(double durationSeconds, EasingFunc easing) override;
	// Fade up or down to reach a new volume level over durationSeconds seconds. If the sound was not already playing, start it.
	virtual Sound& changeVolume(float level, double durationSeconds, EasingFunc easing) override;

	// skip forward (positive value) or backward (negative value) by deltaSeconds
	// returns this sound for chaining calls
	virtual Sound&  skip(double deltaSeconds) override;
    // skip to a specific point in the sound
	// returns this sound for chaining calls
	virtual Sound&  skipTo(double positionSeconds) override;

	virtual bool    createFromFile(const char* filename);
	virtual bool    createFromData(char* soundData, long soundDataLen);

    void            idle();

	bool			isPlaying() {return mPlaying;}
	void			setPlaying(bool playing) {mPlaying = playing;}
	
protected:
    void applyOutputGain(float gain) override;
    SoundManagerMac* mSndMgr;
    void* mMacDataRef;
    void* mDataPtr;
    std::string mFilename;
	std::string mExtension;
	char* mTempFilename;
	bool mPlaying;
	ms_time mStartedFadeMs;
	float mTargetVolume;
	float mStartingVolume;
	float mDeltaVolumePerMs;
	ms_time mSkipToMs;
	ms_time mStartedPlayingAtMs;
	ms_time mPausedAtMs;
	ms_time mDieAt;
    double mSeekSeconds=0;
    double mPlaybackStartSeconds=0;
    double mRangeStartSeconds=0;
    double mRangeLengthSeconds=-1;
	
	bool 			createFromFileUrl(CFURLRef fileRef);
	void			dieAt(ms_time msTime) { mDieAt = msTime; }

};

} // end namespace pdg

#endif // PDG_SOUNDMAC_H_INCLUDED
