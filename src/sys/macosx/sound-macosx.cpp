// -----------------------------------------------
// sound-macosx.cpp
//
// implementation of simple sound functionality
// using Mac OS X /iPhone Core Audio APIs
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


#include "pdg_project.h"
#ifndef PDG_NO_SOUND
#include <format>

#include "pdg/msvcfix.h" // fixes GCC too

#include "sound-macosx.h"
#include "sound-mgr-macosx.h"
#include "audio_cleanup_manager.h"
#include "../sound-portable.h"
#include "pdg/sys/core.h"
#include "pdg/sys/events.h"
#include "pdg/sys/os.h"

#ifndef PDG_NO_GUI
  #include "pdg/sys/graphicsmanager.h"
  #include "pdg/sys/port.h"
#endif

#include "internals.h"

//#define PDG_DEBUG_SOUND
//#define PDG_USE_AUDIO_TOOLBOX_INTERNAL_THREAD   // do this if the RunLoop isn't available

#ifndef PDG_DEBUG_SOUND
  // if the sound layer is not being debugged, we ignore all
  #define SOUND_DEBUG_ONLY(_expression)
#else
  #define SOUND_DEBUG_ONLY DEBUG_ONLY
#endif

#define READ_PERMISSION 0x1 //fsRdPerm
#define _UINT32
#include <AudioToolbox/AudioToolbox.h>
#include <cstdio>
#include <cstdlib>


#define CheckError(error, message, error_action) \
do {																	\
    OSStatus __err = error;												\
    if (__err) {														\
        DEBUG_PRINT("Error %s Mac OS X Error %ld - %s", message, __err, os_getPlatformErrorMessage(__err));	\
        error_action;													\
	 }																	\
} while (0)

namespace pdg {

	// private from os module

	static const int kNumberSoundBuffers = 3;

	struct snd_MacAudioData {
		CFURLRef						mFileRef;
		AudioFileID						mAudioFile;
		AudioStreamBasicDescription		mDataFormat;
		AudioQueueRef					mQueue;
		AudioQueueBufferRef				mBuffers[kNumberSoundBuffers];
		SInt64							mCurrentPacket;
		UInt32							mNumPacketsToRead;
		AudioStreamPacketDescription *	mPacketDescs;
		bool							mDone;
        bool mInputEnded = false;
        bool mPitchReady = false;
        SInt64 mEndPacket = 0;
        SInt64 mTotalPackets = 0;
		pdg::SoundMac*					mSoundObj;
		UInt32							mBufferByteSize;
		OSStatus						mError;
		bool							mNeedsStart;		// Flag for async start
		ms_time							mStartTime;			// When start was requested
		snd_MacAudioData() {
			mFileRef = 0;
			mAudioFile = 0;
			mQueue = 0;
			mCurrentPacket = 0;
			mNumPacketsToRead = 0;
			mPacketDescs = 0;
			mSoundObj = 0;
					mBufferByteSize = 0;
		mError = 0;
        mDone = false;
		mNeedsStart = false;
		mStartTime = 0;
			for (int i = 0; i<kNumberSoundBuffers; i++) { mBuffers[i] = 0; }
		}
	};

	bool	snd_IsFormatVBR(const AudioStreamBasicDescription& au);
	void    snd_CalculateBytesForTime (AudioStreamBasicDescription& inDesc, UInt32 inMaxPacketSize, Float64 inSeconds, UInt32 *outBufferSize, UInt32 *outNumPackets);
	void    snd_CopyFilePropertyIntoQueue(AudioFileID inAudioFile, AudioQueueRef inAudioQueue, AudioFilePropertyID inFilePropertyID,  AudioQueuePropertyID inQueuePropertyID);


	static void snd_BufferCallback(void* inUserData, AudioQueueRef inAQ, AudioQueueBufferRef inCompleteAQBuffer);
	static void snd_AudioQueueRunningListenerCallback(void* inUserData, AudioQueueRef inAQ, AudioQueuePropertyID inID);


	static void snd_BufferCallback(void* inUserData, AudioQueueRef inAQ, AudioQueueBufferRef inCompleteAQBuffer) {
		snd_MacAudioData * myInfo = (snd_MacAudioData*)inUserData;
		if (myInfo->mDone || myInfo->mInputEnded) return;
		myInfo->mError = noErr;

		UInt32 numBytes = inCompleteAQBuffer->mAudioDataBytesCapacity;
		UInt32 nPackets = static_cast<UInt32>(std::min<SInt64>(myInfo->mNumPacketsToRead,std::max<SInt64>(0,myInfo->mEndPacket-myInfo->mCurrentPacket)));
        if(!nPackets) {
            myInfo->mInputEnded=true;
            if(!myInfo->mNeedsStart)AudioQueueStop(myInfo->mQueue,false);
            return;
        }
		OSStatus err = AudioFileReadPacketData(myInfo->mAudioFile, false, &numBytes, myInfo->mPacketDescs, myInfo->mCurrentPacket, &nPackets,
											inCompleteAQBuffer->mAudioData);
		if (err) { // if an error happens, stop trying to play the sound. the idle() method will detect this and post the error to the application layer
        	DEBUG_PRINT("AudioFileReadPacketData failed Mac OS X Error: %d - %s", err, os_getPlatformErrorMessage(err));
			myInfo->mDone = true;
			myInfo->mError = err;
			return;
		}

		if (nPackets > 0) {
			SOUND_DEBUG_ONLY( OS::_DOUT("snd_BufferCallback: %ld packets %ld bytes", nPackets, numBytes); )
			inCompleteAQBuffer->mAudioDataByteSize = numBytes;
            const auto enqueueError=AudioQueueEnqueueBuffer(inAQ, inCompleteAQBuffer, (myInfo->mPacketDescs ? nPackets : 0), myInfo->mPacketDescs);
            if(enqueueError){myInfo->mError=enqueueError;myInfo->mDone=true;return;}
			myInfo->mCurrentPacket += nPackets;
            if(myInfo->mCurrentPacket>=myInfo->mEndPacket) {
                myInfo->mInputEnded=true;
                if(!myInfo->mNeedsStart)AudioQueueStop(myInfo->mQueue,false);
            }
		} else {
			// reading nPackets == 0 is our EOF condition
			SOUND_DEBUG_ONLY( OS::_DOUT("snd_BufferCallback nPackets == 0"); )
			// Only stop the queue if it's actually running (not during initial buffering)
			if (!myInfo->mNeedsStart) {
				AudioQueueStop(myInfo->mQueue, false);
			}
			myInfo->mInputEnded = true;
		}
	}

	static void snd_AudioQueueRunningListenerCallback(void* inUserData, AudioQueueRef inAQ, AudioQueuePropertyID inID) {
		snd_MacAudioData * myInfo = (snd_MacAudioData*)inUserData;
		UInt32 isRunning = 0;
		UInt32 size = sizeof(isRunning);
		OSStatus err = AudioQueueGetProperty(inAQ, kAudioQueueProperty_IsRunning, &isRunning, &size);
		if (err) {
        	DEBUG_PRINT("AudioQueueGetProperty failed Mac OS X Error: %d - %s", err, os_getPlatformErrorMessage(err));
			myInfo->mError = err;
		}
		SOUND_DEBUG_ONLY( OS::_DOUT("snd_AudioQueueRunningListenerCallback %ld", isRunning); )
		SoundMac* theSound = myInfo->mSoundObj;
		if (!err && theSound && theSound->isPlaying() && !isRunning && !myInfo->mNeedsStart && myInfo->mInputEnded) {
			// Keep playback ownership until idle() handles completion and its event.
			SOUND_DEBUG_ONLY( OS::_DOUT("snd_AudioQueueRunningListenerCallback: sound [%p] stopped running, scheduling completion", theSound); )
			myInfo->mDone = true;
		}
	}

	// we only use time here as a guideline
	// we're really trying to get somewhere between 16K and 64K buffers, but not allocate too much if we don't need it
	void snd_CalculateBytesForTime (AudioStreamBasicDescription& inDesc, UInt32 inMaxPacketSize, Float64 inSeconds, UInt32 *outBufferSize, UInt32 *outNumPackets)
	{
		static const UInt32 maxBufferSize = 0x10000; // limit size to 64K
		static const UInt32 minBufferSize = 0x4000; // limit size to 16K

		if (inDesc.mFramesPerPacket) {
			Float64 numPacketsForTime = inDesc.mSampleRate / inDesc.mFramesPerPacket * inSeconds;
			*outBufferSize = numPacketsForTime * inMaxPacketSize;
		} else {
			// if frames per packet is zero, then the codec has no predictable packet == time
			// so we can't tailor this (we don't know how many Packets represent a time period
			// we'll just return a default buffer size
			*outBufferSize = maxBufferSize > inMaxPacketSize ? maxBufferSize : inMaxPacketSize;
		}

		// we're going to limit our size to our default
		if (*outBufferSize > maxBufferSize && *outBufferSize > inMaxPacketSize)
			*outBufferSize = maxBufferSize;
		else {
			// also make sure we're not too small - we don't want to go the disk for too small chunks
			if (*outBufferSize < minBufferSize)
				*outBufferSize = minBufferSize;
		}
		*outNumPackets = *outBufferSize / inMaxPacketSize;
	}

	void snd_CopyFilePropertyIntoQueue(AudioFileID inAudioFile, AudioQueueRef inAudioQueue, AudioFilePropertyID inFilePropertyID,  AudioQueuePropertyID inQueuePropertyID)
	{
		UInt32 size = sizeof(UInt32);
		OSStatus result = AudioFileGetPropertyInfo (inAudioFile, inFilePropertyID, &size, NULL);
		if (result == noErr && size > 0) {
			void* data = std::malloc(size);
			if ((result = AudioFileGetProperty(inAudioFile, inFilePropertyID, &size, data)) == noErr) {
				CheckError (AudioQueueSetProperty(inAudioQueue, inQueuePropertyID, data, size), "set property on queue", {});
			} else {
        		DEBUG_PRINT("AudioFileGetProperty failed Mac OS X Error: %d - %s", result, os_getPlatformErrorMessage(result));
			}
			std::free(data);
		}
    }

	// -----------------------------------------------------------------------------------
	// Sound Mac
	// A simple sound that can be played over your speakers
	// -----------------------------------------------------------------------------------

	SoundMac::SoundMac(SoundManager* sndMgr, const char* extension)
	  : mSndMgr(static_cast<SoundManagerMac*>(sndMgr)),
		mMacDataRef(0),
		mDataPtr(0),
		mFilename(),
		mExtension(extension),
		mTempFilename(0),
		mPlaying(false),
		mStartedFadeMs(0),
		mSkipToMs(0),
		mDieAt(0)
	{
		bindSoundManager(mSndMgr);
        gSoundStats.cxxObjsAllocated++;
		SOUND_DEBUG_ONLY( OS::_DOUT("Sound::ct [%p], sound extension [%s]", this, extension); )
	}

	SoundMac::SoundMac(SoundMac* snd)
	  : mSndMgr(snd->mSndMgr),
		mMacDataRef(0),
		mDataPtr(0),
		mFilename(snd->mFilename),
		mExtension(snd->mExtension),
		mTempFilename(0),
		mPlaying(false),
		mStartedFadeMs(0),
		mSkipToMs(0),
		mDieAt(0)
	{
		bindSoundManager(mSndMgr);
        gSoundStats.cxxObjsAllocated++;
		snd_MacAudioData* srcSndData = static_cast<snd_MacAudioData*>(snd->mMacDataRef);
		if (srcSndData) createFromFileUrl(srcSndData->mFileRef);
        copySoundConfiguration(*snd);
	}

	SoundMac::~SoundMac()
	{
		gSoundStats.cxxObjsFreed++;
		SOUND_DEBUG_ONLY( OS::_DOUT("%s", std::format("SoundMac::dt [{}] @ {}", static_cast<const void*>(this), OS::getMilliseconds()).c_str()); )
		snd_MacAudioData* sndData = static_cast<snd_MacAudioData*>(mMacDataRef);
		if (sndData) {
			stop();
			SOUND_DEBUG_ONLY( OS::_DOUT("  SoundMac::dt [%p] cleaning up data ref", this); )

			// Clean up audio resources immediately but non-blocking
			// AudioQueueDispose will automatically free all associated buffers
			if (sndData->mQueue) {
				CheckError(AudioQueueDispose(sndData->mQueue, false), "AudioQueueDispose(false) failed", {});
				gSoundStats.osEntitiesFreed++;
			}
			if (sndData->mAudioFile) {
				CheckError(AudioFileClose(sndData->mAudioFile), "AudioFileClose() failed", {});
				gSoundStats.filesClosed++;
			}
			if (sndData->mFileRef) {
				CFRelease(sndData->mFileRef);
				gSoundStats.osEntitiesFreed++;
			}

			// Clean up non-audio resources immediately
			if (sndData->mPacketDescs) {
				delete [] sndData->mPacketDescs;
				gSoundStats.blocksFreed++;
			}

			// Clear the data reference and delete the structure
			mMacDataRef = 0;
			delete sndData;
			gSoundStats.blocksFreed++;
		}
		if (mDataPtr) {
			SOUND_DEBUG_ONLY( OS::_DOUT("  Sound::dt [%p] cleaning up sound data", this); )
			delete[] (char*)mDataPtr;
			gSoundStats.blocksFreed++;
		}
		// Clean up temporary file if one was created
		if (mTempFilename) {
			SOUND_DEBUG_ONLY( OS::_DOUT("  Sound::dt [%p] deleting temporary file [%s]", this, mTempFilename); )
			if(!OS::deleteFile(mTempFilename))
			{
				DEBUG_ONLY( OS::_DOUT("SOUND Error: Failed to delete temporary file [%s]", mTempFilename); )
			}
			std::free(mTempFilename);
			mTempFilename = 0;
		}
	}

	Sound& SoundMac::play(float vol, int32 offsetX, float pitch, double fromSeconds, double lengthSeconds)
	{
        soundSecondsToMilliseconds(fromSeconds, false);
        validateSoundSeconds(lengthSeconds, true);
        if (lengthSeconds >= 0) soundSecondsToMilliseconds(lengthSeconds, false);

		DEBUG_ONLY(
			ms_time start = OS::getMilliseconds();
			SOUND_DEBUG_ONLY( OS::_DOUT("%s", std::format("Sound::play [{}] @ {} fromMs={} lenMs={}", static_cast<const void*>(this), start, fromSeconds, lengthSeconds).c_str()); )
		)
		if (lengthSeconds == 0) return *this;
        if (!audioManager()) throw std::logic_error("audio manager is disposed");
        SoundMac* snd = new SoundMac(this);
        snd->addRef();
        std::shared_ptr<SoundMac> owned(snd,[](SoundMac* s){s->release();});
        snd->setLooping(mLoopSound);
		snd->setVolume(vol).setOffsetX(offsetX).setPitch(pitch).skipTo(fromSeconds);
		snd->mRangeStartSeconds=fromSeconds;
        snd->mRangeLengthSeconds=lengthSeconds;
        const ms_time dieTime = -1;
		SOUND_DEBUG_ONLY( OS::_DOUT("%s", std::format("Sound::play [{}] setting dieAt to {} (now={})", static_cast<const void*>(snd), dieTime, OS::getMilliseconds()).c_str()); )
		snd->dieAt(dieTime);
		snd->start();
		DEBUG_ONLY(
			ms_time end = OS::getMilliseconds();
			ms_delta duration = end - start;
			if (duration > 10) {
				OS::_DOUT("%s", std::format("Sound::play() took {} ms", duration).c_str());
			} else {
				SOUND_DEBUG_ONLY( OS::_DOUT("%s", std::format("Sound::play() took {} ms", duration).c_str()); )
			}
		)

        return *this;
}

    Sound& SoundMac::setPlaybackRange(double from,double length) {
        validateSoundSeconds(from);validateSoundSeconds(length,true);
        if(length<0 && length!=-1)throw std::invalid_argument("sound length must be nonnegative or -1");
        if(mVoiceActive)throw std::logic_error("stop playback before changing its range");
        mRangeStartSeconds=mSeekSeconds=from;mRangeLengthSeconds=length;return *this;
    }
	Sound& SoundMac::start()
	{
        if (!beginVoice(mDieAt==0)) { if (mDieAt!=0 && mOrigin) mOrigin->notifySoundEvent(soundEvent_FailedToPlay); return *this; }
        mPaused=false;
		SOUND_DEBUG_ONLY( OS::_DOUT("Sound::start [%p]", this); )
		snd_MacAudioData* sndData = static_cast<snd_MacAudioData*>(mMacDataRef);
		if (!mPlaying) {
			mPlaying = true;
			mSndMgr->soundPlaying(this);  // make sure the sound manager knows we are active so it can idle us
		} else if (sndData) {
			SOUND_DEBUG_ONLY( OS::_DOUT("Sound::play [%p] already playing, not registering with Sound Mgr", this); )
			CheckError(AudioQueueStop(sndData->mQueue, true), "AudioQueueStop failed", {});
		}
		if (sndData) {
            AudioQueueStop(sndData->mQueue,true);
            AudioQueueReset(sndData->mQueue);
			ms_time start = OS::getMilliseconds();
			mStartedPlayingAtMs = start - mSkipToMs;

			// prime the queue with some data before starting
            sndData->mNeedsStart = true;
			sndData->mDone = false;
            sndData->mInputEnded=false;
            const double packetsPerSecond=sndData->mDataFormat.mSampleRate/sndData->mDataFormat.mFramesPerPacket;
            const double resourceSeconds=sndData->mTotalPackets/packetsPerSecond;
            const double begin=std::clamp(mSeekSeconds,std::min(mRangeStartSeconds,resourceSeconds),resourceSeconds);
            const double end=mRangeLengthSeconds<0?resourceSeconds:std::min(resourceSeconds,mRangeStartSeconds+mRangeLengthSeconds);
            sndData->mCurrentPacket=static_cast<SInt64>(begin*packetsPerSecond);
            sndData->mEndPacket=static_cast<SInt64>(end*packetsPerSecond);
            mPlaybackStartSeconds=begin;
            if (sndData->mEndPacket<=sndData->mCurrentPacket) { sndData->mNeedsStart=false; sndData->mDone=true; return *this; }

            // Allocate buffers (this is fast and safe to do synchronously)
			for (int i = 0; i < kNumberSoundBuffers; ++i) {
				if (sndData->mBuffers[i] == NULL) {
					CheckError(AudioQueueAllocateBuffer(sndData->mQueue, sndData->mBufferByteSize, &sndData->mBuffers[i]),
							   "AudioQueueAllocateBuffer failed", sndData->mError = __err; return *this);
					gSoundStats.osEntitiesAllocated++;
				}
				snd_BufferCallback (sndData, sndData->mQueue, sndData->mBuffers[i]);

				if (sndData->mDone || sndData->mInputEnded) break;
			}

			SOUND_DEBUG_ONLY(
				ms_delta bufferTime = OS::getMilliseconds() - start;
				OS::_DOUT("%s", std::format("Sound buffer allocation took {} ms", bufferTime).c_str());
			)

            if (sndData->mPitchReady) {setPitch(mPitchOffset);applyPlaybackRate(getEffectivePlaybackRate()>0?getEffectivePlaybackRate():mPlaybackRate);}
            // Schedule the actual AudioQueueStart for the idle loop (non-blocking)
			sndData->mNeedsStart = true;
			sndData->mStartTime = OS::getMilliseconds();
			SOUND_DEBUG_ONLY(OS::_DOUT("Sound::start [%p] scheduled for async start", this));
		}

        reconcileVoicePause();
        refreshSoundOutput();
        return *this;
}

	// this does not send a soundEvent_DonePlaying
	Sound& SoundMac::stop()
	{
        cancelSoundControls();
		DEBUG_ONLY(
			ms_time start = OS::getMilliseconds();
			SOUND_DEBUG_ONLY( OS::_DOUT("%s", std::format("Sound::stop [{}] @ {} mPlaying={} mDone={}", static_cast<const void*>(this), start, mPlaying, (mMacDataRef ? static_cast<snd_MacAudioData*>(mMacDataRef)->mDone : -1)).c_str()); )
		)
		snd_MacAudioData* sndData = static_cast<snd_MacAudioData*>(mMacDataRef);
		if (mPlaying || mPaused) {
			mPlaying = false;
			if (sndData && !sndData->mDone) {

				// Check if we're shutting down - if so, do a clean flush+stop to prevent pops/clicks
				// During normal runtime, use async stop to avoid hitches
				SoundManagerMac* sndMgr = static_cast<SoundManagerMac*>(mSndMgr);
				if (audioManager() && sndMgr->isShuttingDown()) {
					// Shutdown mode: Flush buffers and stop immediately to prevent audio artifacts
					CheckError(AudioQueueFlush(sndData->mQueue), "AudioQueueFlush failed", {});
					CheckError(AudioQueueStop(sndData->mQueue, true), "AudioQueueStop failed", {});
				} else {
					// Normal runtime: Async stop to avoid hitches during gameplay
					CheckError(AudioQueueStop(sndData->mQueue, true), "AudioQueueStop failed", {});
				}
			}
		}
		mPaused=false;
        if (sndData) { sndData->mNeedsStart=false; sndData->mDone=false; }
        endVoice();
        if (audioManager()) mSndMgr->soundStopped(this);
		DEBUG_ONLY(
			ms_time end = OS::getMilliseconds();
			ms_delta duration = end - start;
			if (duration > 10) {
				OS::_DOUT("%s", std::format("Sound::stop() took {} ms", duration).c_str());
			} else {
				SOUND_DEBUG_ONLY( OS::_DOUT("%s", std::format("Sound::stop() took {} ms", duration).c_str()); )
			}
		)

        return *this;
}

	Sound& SoundMac::pause()
	{
        if (!mUpdatingPause) { if (!mVoiceActive) return *this; mCallerPaused=true; reconcileVoicePause(); return *this; }
		SOUND_DEBUG_ONLY( OS::_DOUT("Sound::pause [%p]", this); )
		snd_MacAudioData* sndData = static_cast<snd_MacAudioData*>(mMacDataRef);
		if (mPlaying) {
			mPlaying = false;
			mPaused = true;
			if (sndData) {
				CheckError (AudioQueuePause(sndData->mQueue), "AudioQueuePause", sndData->mError = __err);
			}
		}
		mPausedAtMs = OS::getMilliseconds();

        return *this;
}

	Sound& SoundMac::resume()
	{
        if (!mUpdatingPause) { if (!mVoiceActive) return *this; mCallerPaused=false; reconcileVoicePause(); return *this; }
		SOUND_DEBUG_ONLY( OS::_DOUT("Sound::resume [%p]", this); )
		snd_MacAudioData* sndData = static_cast<snd_MacAudioData*>(mMacDataRef);
		if (mPaused) {
			mPlaying = true;
			mPaused = false;
			if (sndData) {
				if (!sndData->mNeedsStart) { CheckError (AudioQueueStart(sndData->mQueue, NULL), "AudioQueueStart", sndData->mDone = true; sndData->mError = __err);
                if (sndData->mInputEnded) AudioQueueStop(sndData->mQueue,false); }
			}
		}
		mStartedPlayingAtMs += (OS::getMilliseconds() - mPausedAtMs);  // offset for time we have been paused

        return *this;
}

    unsigned SoundMac::getChannelCount() const {const auto* data=static_cast<snd_MacAudioData*>(mMacDataRef);return data?data->mDataFormat.mChannelsPerFrame:0;}
    Sound* SoundMac::createSpatialVoiceCopy() {
        if(getChannelCount()!=1)throw std::invalid_argument("world sound emitters require mono sources");
        return createPcmSoundFromFile(audioManager(),mFilename,this);
    }
    Sound* SoundMac::createVoiceCopy() {
        const auto* data=static_cast<snd_MacAudioData*>(mMacDataRef);
        if(data && !data->mPitchReady)return createPcmSoundFromFile(audioManager(),mFilename,this);
        return new SoundMac(this);
    }
    bool SoundMac::supportsPitch(float octaves) const {
        const auto* data=static_cast<snd_MacAudioData*>(mMacDataRef);
        return std::isfinite(octaves) && std::abs(octaves)<=2 && (octaves==0 || !data || data->mPitchReady);
    }
	// set pitch for this sound only
	// returns this sound for chaining calls
	// +1.0 = one octave higher, -1.0 = one octave lower
    void SoundMac::applyPlaybackRate(float rate) {
        auto* data=static_cast<snd_MacAudioData*>(mMacDataRef);
        if(!data || !data->mQueue)return;
        if(!data->mPitchReady || rate<.5f || rate>2)throw std::out_of_range("legacy Apple queue rate is limited to [0.5,2]; use portable PCM Sound resources");
        if(AudioQueueSetParameter(data->mQueue,kAudioQueueParam_PlayRate,rate))throw std::runtime_error("AudioQueue playback-rate processing failed");
    }
	Sound& SoundMac::setPitch(float pitchOffset) {
        if (!supportsPitch(pitchOffset)) throw std::out_of_range("Apple native pitch range is [-2, 2] octaves");
        auto* data=static_cast<snd_MacAudioData*>(mMacDataRef);
        if (data && data->mQueue && data->mPitchReady) {
            OSStatus err=AudioQueueSetParameter(data->mQueue,kAudioQueueParam_Pitch,pitchOffset*1200);
            if (err) throw std::runtime_error("AudioQueue pitch processing failed");
        }
        soundPitchEdited(pitchOffset);
        return *this;
	}

	// change the pitch level over time
	// +1.0 = one octave higher, -1.0 = one octave lower
	Sound& SoundMac::changePitch(float targetOffset, double durationSeconds, EasingFunc easing) {
        return scheduleSoundPitch(targetOffset, durationSeconds, easing);
	}

	// set the X offset from the center of the screen for this sound only
	// returns this sound for chaining calls
	Sound& SoundMac::setOffsetX(int32 offsetX) {
        return setPan(offsetToPan(offsetX));
	}

    Sound& SoundMac::setPan(float pan) {
        soundPanEdited(pan);
        auto* data=static_cast<snd_MacAudioData*>(mMacDataRef);
        if (data && data->mQueue) AudioQueueSetParameter(data->mQueue,kAudioQueueParam_Pan,mPan);
        return *this;
    }

	// change the X offset from the center of the screen over time
	Sound& SoundMac::changeOffsetX(int32 targetOffset, double durationSeconds, EasingFunc easing) {
        return changePan(offsetToPan(targetOffset), durationSeconds, easing);
	}

    // Fade to zero volume and stop over durationSeconds seconds
	Sound& SoundMac::fadeOut(double durationSeconds, EasingFunc easing) {
        validateSoundSeconds(durationSeconds);
        return scheduleSoundVolume(0, durationSeconds, easing, true);
	}

	// Fade in to full volume over fadeMs milliseconds. If the sound was not already playing, start it.
	Sound& SoundMac::fadeIn(double durationSeconds, EasingFunc easing) {
        validateSoundSeconds(durationSeconds);
        if(!easing)throw std::invalid_argument("invalid sound easing");
        const float target=1.0f;
        setVolume(0);mConfiguredVolume=target;
        return changeVolume(target, durationSeconds, easing);
	}

	// Fade up or down to reach a new volume level over fadeMs milliseconds. If the sound was not already playing, start it.
	Sound& SoundMac::changeVolume(float level, double durationSeconds, EasingFunc easing) {
        validateSoundSeconds(durationSeconds);
        if (!std::isfinite(level) || !easing) throw std::invalid_argument("invalid sound fade");
        if (!mPlaying && !mPaused) start();
        return scheduleSoundVolume(level, durationSeconds, easing);
	}

	// skip forward (positive value) or backward (negative value) by skipMilliseconds
	Sound&   SoundMac::skip(double deltaSeconds) {
        validateSoundSeconds(deltaSeconds,true);
        double position=mSeekSeconds;
        auto* data=static_cast<snd_MacAudioData*>(mMacDataRef);
        if (data && (mPlaying || mPaused)) {
            AudioTimeStamp stamp{};
            if (AudioQueueGetCurrentTime(data->mQueue,nullptr,&stamp,nullptr)==noErr)
                position=mPlaybackStartSeconds+stamp.mSampleTime/data->mDataFormat.mSampleRate;
        }
        return skipTo(position+deltaSeconds);
	}

    Sound& SoundMac::skipTo(double positionSeconds) {
        validateSoundSeconds(positionSeconds,true);
        mSeekSeconds=std::max(0.0,positionSeconds);
        auto* data=static_cast<snd_MacAudioData*>(mMacDataRef);
        if (data) {
            const double end=data->mTotalPackets*double(data->mDataFormat.mFramesPerPacket)/data->mDataFormat.mSampleRate;
            mSeekSeconds=std::clamp(mSeekSeconds,std::min(mRangeStartSeconds,end),mRangeLengthSeconds<0?end:std::min(end,mRangeStartSeconds+mRangeLengthSeconds));
        }
        mSkipToMs=soundSecondsToMilliseconds(mSeekSeconds);
        if (mPlaying || mPaused) {
            const bool paused=mPaused;
            mPaused=false;
            start();
            if (paused) pause();
        }
        return *this;
    }

	bool SoundMac::createFromData(char* soundData, long soundDataLen)
	{
		SOUND_DEBUG_ONLY( OS::_DOUT("Sound::createFromData [%p] data [%p] len [%d]", this, soundData, soundDataLen); )

		if (mExtension == "ref") {
			// Handle .ref files - they contain a relative path to an external sound
			snd_MacAudioData* sndData = new snd_MacAudioData();
			mMacDataRef = sndData;
			sndData->mSoundObj = this;
			sndData->mError = noErr;

			std::string realFilename(soundData, soundDataLen -1);
#ifdef PLATFORM_IOS
			// for iOS, we can't have sounds stored in subdirectories, so just extract the filename
			unsigned long pos = realFilename.rfind('/');
			if (pos != std::string::npos) {
				realFilename.replace(0, pos + 1, "");
			}
#endif
			std::string inputFile = OS::getApplicationDataDirectory() + realFilename;

			return createFromFile(inputFile.c_str());
		} else {
			// Handle actual sound data (wav, mp3, etc.) from zip resources
			// Create a temporary file and write the data to it
			FILE* fp;
			SOUND_DEBUG_ONLY( OS::_DOUT("Sound::createFromData [%p] creating temp file for extension [%s]", this, mExtension.c_str()); )

			// Create a temporary filename using mkstemp
			char tempTemplate[256];
			snprintf(tempTemplate, sizeof(tempTemplate), "%s/pdgSndXXXXXX", P_tmpdir);

			int fd = mkstemp(tempTemplate);
			if (fd == -1) {
				DEBUG_ONLY( OS::_DOUT("SOUND Error: Cannot create temporary file"); )
				return false;
			}
			close(fd);  // Close the file descriptor, we'll use fopen

			// Add the extension to the filename
			int bufferSize = strlen(tempTemplate) + mExtension.length() + 2;
			mTempFilename = (char*) std::malloc(bufferSize);
			if(!mTempFilename)
			{
				DEBUG_ONLY( OS::_DOUT("SOUND Error: Cannot allocate memory for unique filename"); )
				unlink(tempTemplate);  // Clean up the temp file
				return false;
			}

			snprintf(mTempFilename, bufferSize, "%s.%s", tempTemplate, mExtension.c_str());

			// Rename the temp file to include the extension
			if (rename(tempTemplate, mTempFilename) != 0) {
				DEBUG_ONLY( OS::_DOUT("SOUND Error: Cannot rename temporary file"); )
				std::free(mTempFilename);
				mTempFilename = 0;
				unlink(tempTemplate);
				return false;
			}

			if(!(fp = fopen(mTempFilename, "wb")))
			{
				DEBUG_ONLY( OS::_DOUT("SOUND Error: Could not write SOUND file: [%s]", mTempFilename); )
				std::free(mTempFilename);
				mTempFilename = 0;
				return false;
			}
			DEBUG_ASSERT(soundData != 0, "Sound data is NULL!");
			DEBUG_ASSERT(soundDataLen > 0, "Sound data length is 0!");
			fwrite(soundData, soundDataLen, 1, fp);
			fclose(fp);
			SOUND_DEBUG_ONLY( OS::_DOUT("SOUND: Successfully wrote file: [%s]", mTempFilename); )

			return createFromFile(mTempFilename);
		}
	}

	bool SoundMac::createFromFile(const char* filename)
	{
		SOUND_DEBUG_ONLY( OS::_DOUT("Sound::createFromFile [%p] file [%s]", this, filename); )

		std::string realPath = OS::makeCanonicalPath(filename);  // assumes relative to application if relative path
		mFilename = realPath;
		CFURLRef fileRef = CFURLCreateFromFileSystemRepresentation (NULL, (const UInt8 *)realPath.c_str(), realPath.length(), false);
		const bool loaded=createFromFileUrl(fileRef);
        if (fileRef) CFRelease(fileRef);
        return loaded;
	}

	bool SoundMac::createFromFileUrl(CFURLRef fileRef)
	{
		DEBUG_ONLY(
			ms_time start = OS::getMilliseconds();
			SOUND_DEBUG_ONLY( OS::_DOUT("%s", std::format("Sound::createFromFileUrl(CFURLRef) [{}] file [{}] @ {}", static_cast<const void*>(this), mFilename.c_str(), start).c_str()); )
		)
		snd_MacAudioData* sndData = new snd_MacAudioData();
		mMacDataRef = sndData;
		sndData->mSoundObj = this;
		sndData->mError = noErr;
		sndData->mFileRef = fileRef;
		CheckError (!sndData->mFileRef, "CFURLCreateFromFileSystemRepresentation can't parse file path", sndData->mError = -1; return false);
		CFRetain(sndData->mFileRef);

        do {
            OSStatus __err = AudioFileOpenURL (sndData->mFileRef, kAudioFileReadPermission, 0, &sndData->mAudioFile);
            if (__err) {
                DEBUG_ONLY( pdg::OS::_DOUT("Error %s Mac OS X Error %ld - %s", "AudioFileOpen", __err, os_getPlatformErrorMessage(__err)); )
                sndData->mError = __err;
                DEBUG_ONLY( OS::_DOUT("Failed to open file [%s]", mFilename.c_str()); )
                return false;
            }
        } while (0);


		UInt32 size = sizeof(sndData->mDataFormat);
		CheckError(AudioFileGetProperty(sndData->mAudioFile, kAudioFilePropertyDataFormat, &size,
										&sndData->mDataFormat), "couldn't get file's data format", sndData->mError = __err; return false);
        if (!sndData->mDataFormat.mFramesPerPacket || !(sndData->mDataFormat.mSampleRate>0)) return false;
        size=sizeof(sndData->mTotalPackets);
        CheckError(AudioFileGetProperty(sndData->mAudioFile,kAudioFilePropertyAudioDataPacketCount,&size,&sndData->mTotalPackets),"get media packet count",sndData->mError=__err; return false);
        sndData->mEndPacket=sndData->mTotalPackets;

#ifdef PDG_USE_AUDIO_TOOLBOX_INTERNAL_THREAD
		CheckError(AudioQueueNewOutput(&sndData->mDataFormat, snd_BufferCallback, sndData, NULL,
									   0, 0, &sndData->mQueue), "AudioQueueNew failed", sndData->mError = __err; return false);
#else
		CheckError(AudioQueueNewOutput(&sndData->mDataFormat, snd_BufferCallback, sndData, CFRunLoopGetCurrent(),
									   kCFRunLoopCommonModes, 0, &sndData->mQueue), "AudioQueueNew failed", sndData->mError = __err; return false);
#endif
		// we need to calculate how many packets we read at a time, and how big a buffer we need
		// we base this on the size of the packets in the file and an approximate duration for each buffer
		bool isFormatVBR = snd_IsFormatVBR(sndData->mDataFormat);
		// first check to see what the max size of a packet is - if it is bigger
		// than our allocation default size, that needs to become larger
		UInt32 maxPacketSize;
		size = sizeof(maxPacketSize);
		CheckError(AudioFileGetProperty(sndData->mAudioFile, kAudioFilePropertyPacketSizeUpperBound,
										&size, &maxPacketSize), "AudioFileGetProperty couldn't get file's max packet size", sndData->mError = __err; return false);
		// adjust buffer size to represent about a half second of audio based on this format
		snd_CalculateBytesForTime(sndData->mDataFormat, maxPacketSize, 0.5/*seconds*/, &sndData->mBufferByteSize, &sndData->mNumPacketsToRead);
		 // we don't provide packet descriptions for constant bit rate formats (like linear PCM)
		sndData->mPacketDescs = (isFormatVBR) ? new AudioStreamPacketDescription [sndData->mNumPacketsToRead] : NULL;

		// If the file has a cookie and/or channel layout, we should get them and set them on the AQ
		snd_CopyFilePropertyIntoQueue(sndData->mAudioFile, sndData->mQueue, kAudioFilePropertyMagicCookieData, kAudioQueueProperty_MagicCookie);
		snd_CopyFilePropertyIntoQueue(sndData->mAudioFile, sndData->mQueue, kAudioFilePropertyChannelLayout, kAudioQueueProperty_ChannelLayout);

        UInt32 enabled=1,algorithm=kAudioQueueTimePitchAlgorithm_Spectral,bypass=0;
        const OSStatus enableError=AudioQueueSetProperty(sndData->mQueue,kAudioQueueProperty_EnableTimePitch,&enabled,sizeof(enabled));
        const OSStatus algorithmError=AudioQueueSetProperty(sndData->mQueue,kAudioQueueProperty_TimePitchAlgorithm,&algorithm,sizeof(algorithm));
        const OSStatus bypassError=AudioQueueSetProperty(sndData->mQueue,kAudioQueueProperty_TimePitchBypass,&bypass,sizeof(bypass));
        sndData->mPitchReady=!enableError && !algorithmError && !bypassError;
        if (!sndData->mPitchReady) { enabled=0; AudioQueueSetProperty(sndData->mQueue,kAudioQueueProperty_EnableTimePitch,&enabled,sizeof(enabled)); }
		// set the volume of the queue
		CheckError (AudioQueueSetParameter(sndData->mQueue, kAudioQueueParam_Volume, 1.0f), "set queue volume", {});
		// add the listener that watches for the sound to complete
		CheckError (AudioQueueAddPropertyListener (sndData->mQueue, kAudioQueueProperty_IsRunning, snd_AudioQueueRunningListenerCallback, sndData), "add listener", {});
		mCurrentVolume = 1.0f;
		DEBUG_ONLY(
			ms_time end = OS::getMilliseconds();
			ms_delta duration = end - start;
			if (duration > 10) {
				OS::_DOUT("%s", std::format("Sound::createFromFileUrl() took {} ms", duration).c_str());
			} else {
				SOUND_DEBUG_ONLY( OS::_DOUT("%s", std::format("Sound::createFromFileUrl() took {} ms", duration).c_str()); )
			}
		)
		return true;
	}

    Sound& SoundMac::setVolume(float level) {
        soundVolumeEdited(level); refreshSoundOutput(); return *this;
    }
    void SoundMac::applyOutputGain(float gain) {
        auto* data=static_cast<snd_MacAudioData*>(mMacDataRef);
        if (data && data->mQueue) AudioQueueSetParameter(data->mQueue,kAudioQueueParam_Volume,gain);
    }

	void SoundMac::idle()
	{
        advanceSoundControls();
		snd_MacAudioData* sndData = static_cast<snd_MacAudioData*>(mMacDataRef);
		if (mPlaying) {
			// Handle asynchronous sound starting
			if (sndData && sndData->mNeedsStart) {
				SOUND_DEBUG_ONLY(ms_time startTime = OS::getMilliseconds();)
				SOUND_DEBUG_ONLY(OS::_DOUT("Sound::idle [%p] starting audio queue asynchronously", this));

				// Start the audio queue (this is the blocking operation moved to idle)
                sndData->mNeedsStart = false;
				OSStatus err = AudioQueueStart(sndData->mQueue, NULL);
				if (err == noErr) {
                    if(audioManager())audioManager()->reportDeviceState("ready");
                    if (sndData->mInputEnded) AudioQueueStop(sndData->mQueue,false);
					SOUND_DEBUG_ONLY(
						ms_delta duration = OS::getMilliseconds() - startTime;
						OS::_DOUT("%s", std::format("Sound::idle [{}] audio queue started in {} ms", static_cast<const void*>(this), duration).c_str());
					)
				} else {
					SOUND_DEBUG_ONLY(OS::_DOUT("Sound::idle [%p] AudioQueueStart failed with error %d", this, err));
					sndData->mError = err;
					sndData->mDone = true;
				}
			}

			// do volume fading if needed
			ms_time t = OS::getMilliseconds();
			if (mDieAt > 0 && t > mDieAt) {
				SOUND_DEBUG_ONLY( OS::_DOUT("%s", std::format("Sound::idle [{}] mDieAt triggered: now={} mDieAt={}", static_cast<const void*>(this), t, mDieAt).c_str()); )
				stop();
                return;
			}
			// Only process mDone if the audio queue has actually started
			// (mNeedsStart is false). This prevents a race condition where
			// short sounds reach EOF during initial buffering before AudioQueueStart
			// is called, causing them to stop before they ever play.
            if (sndData && !sndData->mNeedsStart && sndData->mDone) {
                SoundEventInfo soundInfo;
                soundInfo.sound = this;
                if (sndData->mError != noErr) {
                    stop();
                    soundInfo.eventCode = soundEvent_FailedToPlay;
                } else if (mLoopSound) {
                    mSeekSeconds=mRangeStartSeconds;
                    start();
                    soundInfo.eventCode = soundEvent_Looping;
                } else {
                    const bool notify = mDieAt == 0;
                    stop();
                    // Fire-and-forget play() copies also release their registration.
                    if (!notify) return;
                    soundInfo.eventCode = soundEvent_DonePlaying;
                }
                // SoundManagerMac's idle snapshot retains us through event delivery.
                if (mDieAt!=0 && soundInfo.eventCode==soundEvent_FailedToPlay && mOrigin) mOrigin->notifySoundEvent(soundInfo.eventCode);
                else if (mDieAt==0) notifySoundEvent(soundInfo.eventCode);
            }
		}
	}


	bool snd_IsFormatVBR(const AudioStreamBasicDescription& au) // variable bit rate
	{
	    return (au.mBytesPerPacket == 0 || au.mFramesPerPacket == 0);
	}

    Sound*
    Sound::createSoundFromData(const char* soundName, char* soundData, long soundDataLen) {
        if(!soundName || !soundData || soundDataLen<=0 || soundDataLen>256*1024*1024)return nullptr;
		// Find extension of filename
		std::string filename(soundName);
		// first convert filename to all lowercase
		 for (unsigned int i = 0; i < filename.size(); i++) {
			 if (isupper(filename[i])) {
				 filename[i] = tolower(filename[i]);
			 }
		 }

		std::string::size_type pos = filename.rfind(".");
		if(pos == std::string::npos)
		{
			DEBUG_ONLY( OS::_DOUT("ERROR: Couldn't find extension to sound filename."); )
			return 0;
		}
		std::string extension = filename.substr(pos+1, filename.length());

        if(extension!="ref") {
            try {auto* sound=createPcmSoundFromData(SoundManager::getSingletonInstance(),std::make_shared<const std::vector<uint8_t>>(soundData,soundData+soundDataLen));sound->setResourceKey(soundName);return sound;}
            catch(...){return nullptr;}
        }
		// Mac sound player handles all sound formats through Core Audio
		// For .ref files, the data contains a path to the actual sound file
		// For other formats (wav, mp3, etc.), we write data to a temp file and load it
		SoundMac* sndMac = new SoundMac(SoundManager::getSingletonInstance(), extension.c_str());
		if (sndMac && !sndMac->createFromData(soundData, soundDataLen)) {
		    delete sndMac;
		    sndMac = 0;
		}
        if(sndMac)sndMac->setResourceKey(soundName);
        if(sndMac) {
            try {return createPcmSoundFromFile(SoundManager::getSingletonInstance(),sndMac->pcmSourcePath(),sndMac);}
            catch (...) {delete sndMac;return nullptr;}
        }
		return sndMac;
    }

    Sound*
    Sound::createSoundFromFile(const char* soundFileName) {

        try{return createPcmSoundFromFile(SoundManager::getSingletonInstance(),soundFileName);}
        catch(...){return nullptr;}

    }

#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
	Sound* Sound::createEmptySoundForIntrospection() {
		return new SoundMac(SoundManager::getSingletonInstance(), "ref");
	}
#endif

} // end namespace pdg

#endif // PDG_NO_SOUND
