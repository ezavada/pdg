#include "pdg_project.h"
#ifndef PDG_NO_SOUND
#include "sound-portable.h"
#include "sound-output.h"
#include "sound-pcm.h"
#include "pdg/sys/events.h"
#include <numbers>
#include <array>
#include <deque>
namespace pdg {
namespace {
class PcmSound final : public Sound {
    std::string path;
    std::shared_ptr<const std::vector<uint8_t>> encoded;
    std::shared_ptr<const PcmSoundData> cachedPcm;
    std::unique_ptr<SoundPcmStream> stream;
    std::unique_ptr<SoundOutputQueue> output;
    std::array<float,SoundOutputQueue::blockFrames*2> input{},stereo{};
    double from=0,length=-1,seekPosition=0,durationSeconds=0;
    float gain=1,left=0.70710678f,right=0.70710678f,lastLeft=0,lastRight=0;
    // Each queued PCM block retains its own source/output mapping. A live rate
    // edit must never retroactively multiply device frames queued at the old rate.
    struct CursorSpan {double outputBegin,outputEnd,mediaBegin,mediaEnd;};
    mutable std::deque<CursorSpan> cursorSpans;
    double queuedOutput=0;
    double consumedMedia() const {
        if(!output)return std::max(0.0,seekPosition-from);
        const double cursor=output->consumedSeconds();
        while(cursorSpans.size()>1 && cursor>=cursorSpans.front().outputEnd)cursorSpans.pop_front();
        if(cursorSpans.empty())return std::max(0.0,seekPosition-from);
        const auto& span=cursorSpans.front();
        const double t=std::clamp((cursor-span.outputBegin)/(span.outputEnd-span.outputBegin),0.0,1.0);
        return span.mediaBegin+t*(span.mediaEnd-span.mediaBegin);
    }
    size_t readBlock() {
        const double begin=stream->elapsedMediaSeconds();
        const size_t count=stream->read(input.data(),SoundOutputQueue::blockFrames);
        if(count){const double end=queuedOutput+double(count)/sampleRate;cursorSpans.push_back({queuedOutput,end,begin,stream->elapsedMediaSeconds()});queuedOutput=end;}
        return count;
    }
    bool spatial=false,independent=false,ending=false;
    unsigned sampleRate=0,channelCount=0;uint64_t notifiedLoops=0;
    std::unique_ptr<SoundDecoder> decoder() const {if(cachedPcm)return SoundDecoder::openPcm(cachedPcm);return encoded?SoundDecoder::openMemory(encoded):SoundDecoder::openFile(path);}
    void fill() {
        if(output)consumedMedia(); // bound cursor metadata for nonlooping streams too
        while(output && output->canEnqueue() && !stream->finished()) {
            const size_t count=readBlock();
            if (!count) break;
            const float targetLeft=gain*left,targetRight=gain*right;
            for (size_t f=0;f<count;++f) {
                const float blend=float(f+1)/count;
                const float l=lastLeft+(targetLeft-lastLeft)*blend,r=lastRight+(targetRight-lastRight)*blend;
                const float sourceLeft=input[f*channelCount],sourceRight=channelCount==1?sourceLeft:input[f*2+1];
                stereo[f*2]=sourceLeft*l;stereo[f*2+1]=sourceRight*r;
            }
            lastLeft=targetLeft;lastRight=targetRight;output->enqueue(stereo.data(),count);
        }
        if(output && stream->finished() && !ending) {ending=true;output->finish();}
    }
    void fail(const std::string& message) {
        // Preserve failure after releasing device/voice ownership; callbacks may replay.
        stop();mPlaybackState=soundState_Failed;mPlaybackError=message;notifySoundEvent(soundEvent_FailedToPlay);
    }
public:
    PcmSound(SoundManager* manager,std::string file,std::shared_ptr<const std::vector<uint8_t>> bytes,Sound* origin):path(std::move(file)),encoded(std::move(bytes)) {
        bindSoundManager(manager);
        if(auto* pcmOrigin=dynamic_cast<PcmSound*>(origin))cachedPcm=pcmOrigin->cachedPcm;
        if(!path.empty() || encoded){auto decoded=decoder();channelCount=decoded->channels;sampleRate=decoded->sampleRate;durationSeconds=double(decoded->frameCount)/decoded->sampleRate;
            // Short effects share immutable decoded samples across all their voices.
            // Long resources keep independent incremental decoders and bounded queues.
            if(!origin && decoded->frameCount<=1024*1024/(channelCount*sizeof(float))){
                auto pcm=std::make_shared<PcmSoundData>();pcm->sampleRate=sampleRate;pcm->channels=channelCount;pcm->samples.resize(decoded->frameCount*channelCount);
                size_t frames=0;while(frames<decoded->frameCount){auto count=decoded->read(pcm->samples.data()+frames*channelCount,decoded->frameCount-frames);if(!count){if(decoded->permitsCodecTailPadding() && decoded->frameCount-frames<=sampleRate)break;throw std::runtime_error("short PCM cache ended before its declared extent");}frames+=count;}
                cachedPcm=std::move(pcm);
            }
        }
        mCurrentVolume=1;if(origin)copySoundConfiguration(*origin);
    }
    ~PcmSound() override {output.reset();}
    unsigned getChannelCount() const override {return channelCount;}
    std::string getPitchProcessor() const override {
        return "signalsmith-stretch";
    }
    double getPitchLatencySeconds() const override {if(stream)return stream->latencySeconds();if(!sampleRate || !channelCount)return -1;SoundPitchProcessor processor;processor.prepare(channelCount,sampleRate);return processor.latencySeconds();}
    bool supportsPitch(float octaves) const override {return std::isfinite(octaves) && std::abs(octaves)<=2;}
    Sound* createVoiceCopy() override {auto* copy=new PcmSound(audioManager(),path,encoded,this);copy->setVolume(mCurrentVolume).setPitch(mPitchOffset).setPan(mPan);return copy;}
    Sound* createSpatialVoiceCopy() override {if(channelCount!=1)throw std::invalid_argument("world sound emitters require mono sources");return createVoiceCopy();}
    void setSpatialChannelGains(float l,float r) override {
        if (!std::isfinite(l) || !std::isfinite(r) || l<0 || r<0 || l>1 || r>1)throw std::invalid_argument("invalid spatial channel gains");
        spatial=true;left=l;right=r;
    }
    Sound& play(float volume,int32 offset,float pitch,double startSeconds,double duration) override {
        validateSoundSeconds(startSeconds);validateSoundSeconds(duration,true);
        if(duration<0 && duration!=-1)throw std::invalid_argument("sound length must be nonnegative or -1");
        if(!supportsPitch(pitch))throw std::out_of_range("pitch outside [-2,2] octaves");
        if(duration==0)return *this;
        auto* copy=static_cast<PcmSound*>(createVoiceCopy());copy->addRef();
        const std::shared_ptr<PcmSound> retained(copy,[](PcmSound* p){p->release();});
        copy->from=startSeconds;copy->length=duration;copy->seekPosition=startSeconds;copy->independent=true;
        copy->setVolume(volume).setOffsetX(offset).setPitch(pitch);copy->start();
        if(copy->getPlaybackState()==soundState_Failed){mPlaybackState=soundState_Failed;mPlaybackError=copy->mPlaybackError;}
        return *this;
    }
    Sound& setPlaybackRange(double position,double duration) override {
        validateSoundSeconds(position);validateSoundSeconds(duration,true);
        if(duration<0 && duration!=-1)throw std::invalid_argument("sound length must be nonnegative or -1");
        if(mVoiceActive)throw std::logic_error("stop playback before changing its range");
        from=position;length=duration;seekPosition=position;return *this;
    }
    Sound& start() override {
        addRef();const std::shared_ptr<PcmSound> retained(this,[](PcmSound* p){p->release();});
        output.reset();stream.reset();cursorSpans.clear();queuedOutput=0;ending=false;notifiedLoops=0;
        if(!beginVoice(!independent))return *this;
        try {
            stream=std::make_unique<SoundPcmStream>(decoder());
            try{output=SoundOutputQueue::create(stream->sampleRate());}catch(...){audioManager()->reportDeviceState("failed");throw;}
            // A single variable-rate DSP route avoids a discontinuity when a live
            // rate edit crosses a platform's narrower native processing range.
            const auto initialRate=getEffectivePlaybackRate()>0?getEffectivePlaybackRate():mPlaybackRate;
            stream->setPlaybackRate(initialRate);mAppliedPlaybackRate=initialRate;
            stream->select(from,length,mLoopSound);stream->setPitch(mPitchOffset);
            seekPosition=std::clamp(seekPosition,std::min(from,durationSeconds),length<0?durationSeconds:std::min(durationSeconds,from+length));
            if(seekPosition>from && !stream->seek(seekPosition))throw std::runtime_error("selected PCM interval seek failed");
            if(stream->finished()){endVoice();return *this;}
            audioManager()->reportDeviceState("ready");
            audioManager()->retainPortableVoice(this);
            // Queue priming can hit EOF, but draining starts only after the device starts.
            const auto count=readBlock();
            const float targetLeft=gain*left,targetRight=gain*right;
            for(size_t f=0;f<count;++f){stereo[f*2]=input[f*channelCount]*targetLeft;stereo[f*2+1]=input[f*channelCount+(channelCount==1?0:1)]*targetRight;}
            lastLeft=targetLeft;lastRight=targetRight;output->enqueue(stereo.data(),count);output->start();
            fill();mPaused=false;reconcileVoicePause();
        } catch(const std::exception& e){fail(e.what());}
        return *this;
    }
    Sound& stop() override {
        output.reset();stream.reset();ending=false;cancelSoundControls();mPaused=false;endVoice();
        if(auto* manager=audioManager())manager->releasePortableVoice(this);return *this;
    }
    Sound& pause() override {if(!mUpdatingPause){if(!mVoiceActive)return *this;mCallerPaused=true;reconcileVoicePause();return *this;}if(output)output->pause();mPaused=true;return *this;}
    Sound& resume() override {if(!mUpdatingPause){if(!mVoiceActive)return *this;mCallerPaused=false;reconcileVoicePause();return *this;}if(output)output->resume();mPaused=false;return *this;}
    Sound& setLooping(bool looping) override {
        if(looping==mLoopSound)return *this;
        mLoopSound=looping;if(stream){if(ending && looping){seekPosition=from;start();}else stream->setLooping(looping);}
        reconcileVoicePause();return *this;
    }
    Sound& setVolume(float volume) override {soundVolumeEdited(volume);refreshSoundOutput();return *this;}
    void applyOutputGain(float volume) override {gain=volume;}
    void applyPlaybackRate(float rate) override {if(stream)stream->setPlaybackRate(rate);}
    Sound& setPitch(float pitch) override {if(!supportsPitch(pitch))throw std::out_of_range("pitch outside [-2,2] octaves");soundPitchEdited(pitch);if(stream)stream->setPitch(pitch);return *this;}
    Sound& setPan(float pan) override {soundPanEdited(pan);if(!spatial){const double a=(mPan+1)*std::numbers::pi/4;left=std::cos(a);right=std::sin(a);}return *this;}
    Sound& setOffsetX(int32 x) override {return setPan(offsetToPan(x));}
    Sound& changeVolume(float target,double seconds,EasingFunc easing) override {validateSoundSeconds(seconds);if(!std::isfinite(target) || !easing)throw std::invalid_argument("invalid sound fade");if(!mVoiceActive)start();return scheduleSoundVolume(target,seconds,easing);}
    Sound& changePitch(float target,double seconds,EasingFunc easing) override {return scheduleSoundPitch(target,seconds,easing);}
    Sound& changeOffsetX(int32 target,double seconds,EasingFunc easing) override {return changePan(offsetToPan(target),seconds,easing);}
    Sound& fadeIn(double seconds,EasingFunc easing) override {validateSoundSeconds(seconds);if(!easing)throw std::invalid_argument("invalid sound easing");setVolume(0);mConfiguredVolume=1;if(!mVoiceActive)start();return scheduleSoundVolume(1,seconds,easing);}
    Sound& fadeOut(double seconds,EasingFunc easing) override {return scheduleSoundVolume(0,seconds,easing,true);}
    Sound& skip(double seconds) override {
        validateSoundSeconds(seconds,true);double position=from+consumedMedia();
        const double end=length<0?durationSeconds:std::min(durationSeconds,from+length),span=end-std::min(from,durationSeconds);
        if(mLoopSound && span>0)position=std::min(from,durationSeconds)+std::fmod(position-std::min(from,durationSeconds),span);
        return skipTo(position+seconds);
    }
    Sound& skipTo(double seconds) override {validateSoundSeconds(seconds,true);seekPosition=std::clamp(seconds,std::min(from,durationSeconds),length<0?durationSeconds:std::min(durationSeconds,from+length));if(mVoiceActive){const bool caller=mCallerPaused;start();mCallerPaused=caller;reconcileVoicePause();}return *this;}
    void serviceVoice() override {
        if(!mVoiceActive || !output)return;
        try {
            advanceSoundControls();if(!mVoiceActive || mPaused)return;
            fill();
            if(mLoopSound && stream->selectedDurationSeconds()>0){
                const uint64_t loops=std::max(0.0,std::floor(consumedMedia()/stream->selectedDurationSeconds()));
                const auto generation=mPlaybackGeneration;
                while(notifiedLoops<loops){++notifiedLoops;notifySoundEvent(soundEvent_Looping);if(!mVoiceActive || generation!=mPlaybackGeneration)return;}
            }
            if(output && output->drained()){const bool fireAndForget=independent;stop();if(!fireAndForget)notifySoundEvent(soundEvent_DonePlaying);}
        }catch(const std::exception& e){fail(e.what());}
    }
};
}
Sound* createPcmSoundFromFile(SoundManager* manager,const std::string& path,Sound* origin) {auto* sound=new PcmSound(manager,path,{},origin);if(!origin)sound->setResourceKey(path);return sound;}
Sound* createPcmSoundFromData(SoundManager* manager,std::shared_ptr<const std::vector<uint8_t>> bytes,Sound* origin) {return new PcmSound(manager,{},std::move(bytes),origin);}
}
#endif
