#include "pdg_project.h"
#ifndef PDG_NO_SOUND
#include "pdg/sys/sound.h"
#include "pdg/sys/soundgroup.h"
#include "pdg/sys/events.h"
#include "sound-pcm.h"
#include "pdg-lib.h"
#include <emscripten.h>
#include <fstream>
namespace pdg {
MemStats gSoundStats;
EM_JS(void,webMetadataReply,(unsigned channels,double frames,unsigned rate),{Module.pdgSoundMetadata=channels?{channels,frames,rate}:null;});
extern "C" EMSCRIPTEN_KEEPALIVE void pdg_web_sound_metadata(const uint8_t* data,size_t length) {
    webMetadataReply(0,0,0);
    if(!data || !length || length>64*1024*1024)return;
    try {
        auto encoded=std::make_shared<const std::vector<uint8_t>>(data,data+length);
        auto decoder=SoundDecoder::openMemory(std::move(encoded));
        webMetadataReply(decoder->channels,decoder->frameCount,decoder->sampleRate);
    }catch(const std::exception&){}
}
EM_JS(void,webInstallMetadataProbe,(),{
    Module.pdgProbeSound=bytes=>{
        if(!bytes.length || bytes.length>64*1024*1024)return null;
        const address=_malloc(bytes.length);if(!address)throw Error('sound metadata allocation failed');
        try{HEAPU8.set(bytes,address);_pdg_web_sound_metadata(address,bytes.length);return Module.pdgSoundMetadata;}
        finally{_free(address);}
    };
});
EM_JS(int,webResource,(const uint8_t* data,int length,const char* mime,int channels,double frames,int rate),{try{return Module.pdgAudio.resource(HEAPU8.subarray(data,data+length),UTF8ToString(mime),channels,frames,rate);}catch(e){return 0;}});
EM_JS(void,webDeviceState,(char* data,int length),{stringToUTF8(Module.pdgAudio.deviceState(),data,length);});
EM_JS(void,webUnlock,(),{Module.pdgAudio.unlock();});
EM_JS(int,webPitchAvailable,(),{return Module.pdgAudio.pitchAvailable()?1:0;});
EM_JS(double,webLatency,(int id),{return Module.pdgAudio.latency(id);});
EM_JS(int,webResourceURL,(const char* url),{try{return Module.pdgAudio.resourceURL(UTF8ToString(url));}catch(e){return 0;}});
EM_JS(void,webReleaseResource,(int id),{Module.pdgAudio.releaseResource(id);});
EM_JS(int,webCreateVoice,(int id),{return Module.pdgAudio.create(id);});
EM_JS(void,webDestroyVoice,(int id),{Module.pdgAudio.destroy(id);});
EM_JS(void,webStart,(int id,double from,double length,int loop,double position),{Module.pdgAudio.start(id,from,length,loop,position);});
EM_JS(double,webLoops,(int id),{return Module.pdgAudio.loops(id);});
EM_JS(void,webPause,(int id,int paused),{Module.pdgAudio.pause(id,!!paused);});
EM_JS(void,webStop,(int id),{Module.pdgAudio.stop(id);});
EM_JS(int,webState,(int id),{return Module.pdgAudio.state(id);});
EM_JS(int,webChannels,(int id),{return Module.pdgAudio.channels(id);});
EM_JS(void,webError,(int id,char* data,int length),{stringToUTF8(Module.pdgAudio.error(id),data,length);});
EM_JS(double,webCursor,(int id),{return Module.pdgAudio.cursor(id);});
EM_JS(void,webVolume,(int id,double gain),{Module.pdgAudio.volume(id,gain);});
EM_JS(void,webPan,(int id,double pan),{Module.pdgAudio.pan(id,pan);});
EM_JS(void,webLooping,(int id,int enabled),{Module.pdgAudio.looping(id,!!enabled);});
EM_JS(void,webPitch,(int id,double pitch),{Module.pdgAudio.pitch(id,pitch);});
EM_JS(void,webPlaybackRate,(int id,double rate),{Module.pdgAudio.playbackRate(id,rate);});
EM_JS(void,webSpatial,(int id,double left,double right),{Module.pdgAudio.spatial(id,left,right);});
namespace {
struct WebResource {int id=0;~WebResource(){if(id)webReleaseResource(id);}};
std::string mimeForName(std::string name) {
    auto dot=name.find_last_of('.');name=dot==std::string::npos?"":name.substr(dot+1);
    std::transform(name.begin(),name.end(),name.begin(),[](unsigned char c){return std::tolower(c);});
    if(name=="mp3")return "audio/mpeg";if(name=="ogg" || name=="oga" || name=="opus")return "audio/ogg";
    if(name=="m4a" || name=="mp4")return "audio/mp4";if(name=="aac")return "audio/aac";if(name=="flac")return "audio/flac";return "audio/wav";
}
class WebSound final : public Sound {
    std::shared_ptr<WebResource> resource;
    int handle=0;double from=0,length=-1,seekPosition=0;bool independent=false;uint64_t notifiedLoops=0;
    void fail(const std::string& message){stop();mPlaybackState=soundState_Failed;mPlaybackError=message;notifySoundEvent(soundEvent_FailedToPlay);}
public:
    WebSound(SoundManager* manager,std::shared_ptr<WebResource> data,Sound* origin=nullptr):resource(std::move(data)) {
        bindSoundManager(manager);if(resource)handle=webCreateVoice(resource->id);mCurrentVolume=1;if(origin)copySoundConfiguration(*origin);
    }
    ~WebSound() override {if(handle)webDestroyVoice(handle);}
    unsigned getChannelCount() const override {return resource?webChannels(resource->id):0;}
    std::string getPitchProcessor() const override {return webPitchAvailable()?"signalsmith-stretch-worklet":"none";}
    double getPitchLatencySeconds() const override {return handle?webLatency(handle):-1;}
    bool supportsPitch(float pitch) const override {return std::isfinite(pitch) && std::abs(pitch)<=2 && (pitch==0 || webPitchAvailable());}
    Sound* createVoiceCopy() override {auto* copy=new WebSound(audioManager(),resource,this);copy->setVolume(mCurrentVolume).setPitch(mPitchOffset).setPan(mPan);return copy;}
    Sound* createSpatialVoiceCopy() override {if(getChannelCount()>1)throw std::invalid_argument("world emitters require a mono resource");return createVoiceCopy();}
    void setSpatialChannelGains(float left,float right) override {if(!std::isfinite(left)||!std::isfinite(right)||left<0||right<0||left>1||right>1)throw std::invalid_argument("invalid spatial gains");if(handle)webSpatial(handle,left,right);}
    Sound& play(float gain,int32 offset,float pitch,double position,double duration) override {
        validateSoundSeconds(position);validateSoundSeconds(duration,true);
        if(duration<0 && duration!=-1)throw std::invalid_argument("sound length must be nonnegative or -1");
        if(!supportsPitch(pitch))throw std::out_of_range("pitch outside [-2,2] octaves");if(duration==0)return *this;
        auto* copy=static_cast<WebSound*>(createVoiceCopy());copy->addRef();const std::shared_ptr<WebSound> owned(copy,[](WebSound* v){v->release();});
        copy->from=copy->seekPosition=position;copy->length=duration;copy->independent=true;copy->setVolume(gain).setOffsetX(offset).setPitch(pitch);copy->start();return *this;
    }
    Sound& setPlaybackRange(double position,double duration) override {
        validateSoundSeconds(position);validateSoundSeconds(duration,true);
        if(duration<0 && duration!=-1)throw std::invalid_argument("sound length must be nonnegative or -1");
        if(mVoiceActive)throw std::logic_error("stop playback before changing its range");
        from=position;length=duration;seekPosition=position;return *this;
    }
    Sound& start() override {
        if(!handle){mPlaybackState=soundState_Failed;mPlaybackError="sound resource is not loaded";return *this;}
        if(!beginVoice(!independent))return *this;mPaused=false;audioManager()->retainPortableVoice(this);
        notifiedLoops=0;mAppliedPlaybackRate=getEffectivePlaybackRate()>0?getEffectivePlaybackRate():mPlaybackRate;webPlaybackRate(handle,mAppliedPlaybackRate);webStart(handle,from,length,mLoopSound,seekPosition);refreshSoundOutput();reconcileVoicePause();if(!mPaused)mPlaybackState=soundState_Starting;return *this;
    }
    Sound& stop() override {if(handle)webStop(handle);cancelSoundControls();mPaused=false;endVoice();if(auto* m=audioManager())m->releasePortableVoice(this);return *this;}
    Sound& pause() override {if(!mUpdatingPause){if(!mVoiceActive)return *this;mCallerPaused=true;reconcileVoicePause();return *this;}mPaused=true;if(handle)webPause(handle,1);return *this;}
    Sound& resume() override {if(!mUpdatingPause){if(!mVoiceActive)return *this;mCallerPaused=false;reconcileVoicePause();return *this;}mPaused=false;if(handle)webPause(handle,0);return *this;}
    Sound& setLooping(bool looping) override {mLoopSound=looping;if(handle)webLooping(handle,looping);reconcileVoicePause();return *this;}
    Sound& setVolume(float gain) override {soundVolumeEdited(gain);refreshSoundOutput();return *this;}
    void applyOutputGain(float gain) override {if(handle)webVolume(handle,gain);}
    void applyPlaybackRate(float rate) override {if(handle)webPlaybackRate(handle,rate);}
    Sound& setPitch(float pitch) override {if(!supportsPitch(pitch))throw std::out_of_range("pitch outside [-2,2] octaves");soundPitchEdited(pitch);if(handle)webPitch(handle,pitch);return *this;}
    Sound& setPan(float pan) override {soundPanEdited(pan);if(handle)webPan(handle,mPan);return *this;}
    Sound& setOffsetX(int32 x) override {return setPan(offsetToPan(x));}
    Sound& changePitch(float pitch,double seconds,EasingFunc easing) override {return scheduleSoundPitch(pitch,seconds,easing);}
    Sound& changeOffsetX(int32 offset,double seconds,EasingFunc easing) override {return changePan(offsetToPan(offset),seconds,easing);}
    Sound& changeVolume(float volume,double seconds,EasingFunc easing) override {validateSoundSeconds(seconds);if(!std::isfinite(volume) || !easing)throw std::invalid_argument("invalid sound fade");if(!mVoiceActive)start();return scheduleSoundVolume(volume,seconds,easing);}
    Sound& fadeOut(double seconds,EasingFunc easing) override {return scheduleSoundVolume(0,seconds,easing,true);}
    Sound& fadeIn(double seconds,EasingFunc easing) override {validateSoundSeconds(seconds);if(!easing)throw std::invalid_argument("invalid easing");const auto target=1.0f;setVolume(0);mConfiguredVolume=target;if(!mVoiceActive)start();return scheduleSoundVolume(target,seconds,easing);}
    Sound& skip(double seconds) override {validateSoundSeconds(seconds,true);return skipTo(std::max(0.0,(handle?webCursor(handle):seekPosition)+seconds));}
    Sound& skipTo(double seconds) override {validateSoundSeconds(seconds,true);seekPosition=std::max(0.0,seconds);if(mVoiceActive){const bool paused=mCallerPaused;start();mCallerPaused=paused;reconcileVoicePause();}return *this;}
    void serviceVoice() override {
        if(!mVoiceActive || !handle)return;advanceSoundControls();if(!mVoiceActive)return;const auto state=webState(handle);
        if(state==4){char message[1024]{};webError(handle,message,sizeof(message));fail(message);}
        else if(state==5){const bool notify=!independent;stop();if(notify)notifySoundEvent(soundEvent_DonePlaying);}
        else if(state>=1 && state<=3){mPlaybackState=static_cast<SoundPlaybackState>(state);
            const auto generation=mPlaybackGeneration;const uint64_t loops=webLoops(handle);
            while(notifiedLoops<loops){++notifiedLoops;notifySoundEvent(soundEvent_Looping);if(!mVoiceActive || generation!=mPlaybackGeneration)return;}
        }
    }
};
class WebManager final : public SoundManager {
public:
    WebManager(){webInstallMetadataProbe();}
    std::string getDeviceState() const override {char state[64]{};webDeviceState(state,sizeof(state));return state;}
    void resumeAudioDevice() override {webUnlock();}
    void setVolume(float volume) override {getMasterGroup()->setVolume(volume);}
    void setMute(bool muted) override {getMasterGroup()->setMute(muted);}
    void idle() override {advanceAudio();}
    void stopAllSounds() override {stopGroup(getMasterGroup());}
    bool isShuttingDown() const override {return pdg_LibIsQuitting();}
};
}
SoundManager* SoundManager::createSingletonInstance(){return new WebManager();}
Sound* Sound::createSoundFromData(const char* name,char* data,long length) {
    if(!name || !data || length<=0 || length>256*1024*1024)return nullptr;const std::string filename(name);
    if(filename.ends_with(".ref")){std::string path(data,length);while(!path.empty() && path.back()==0)path.pop_back();return createSoundFromFile(path.c_str());}
    try {
        unsigned channels=0,rate=0;uint64_t frames=0;auto encoded=std::make_shared<const std::vector<uint8_t>>(data,data+length);
        try{auto decoder=SoundDecoder::openMemory(encoded);channels=decoder->channels;rate=decoder->sampleRate;frames=decoder->frameCount;}catch(const std::runtime_error&){}
        auto resource=std::make_shared<WebResource>();const auto mime=mimeForName(filename);
        resource->id=webResource(encoded->data(),encoded->size(),mime.c_str(),channels,frames,rate);if(!resource->id)return nullptr;
        auto* sound=new WebSound(SoundManager::getSingletonInstance(),std::move(resource));sound->setResourceKey(filename);return sound;
    }catch(const std::exception&){return nullptr;}
}
Sound* Sound::createSoundFromFile(const char* name) {
    if(!name)return nullptr;std::ifstream file(name,std::ios::binary|std::ios::ate);if(!file){
        auto resource=std::make_shared<WebResource>();resource->id=webResourceURL(name);if(!resource->id)return nullptr;
        auto* sound=new WebSound(SoundManager::getSingletonInstance(),std::move(resource));sound->setResourceKey(name);return sound;
    }
    const auto length=file.tellg();if(length<=0 || length>256*1024*1024)return nullptr;file.seekg(0);
    std::vector<char> bytes(size_t(length),0);if(!file.read(bytes.data(),bytes.size()))return nullptr;return createSoundFromData(name,bytes.data(),bytes.size());
}
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
Sound* Sound::createEmptySoundForIntrospection(){return new WebSound(SoundManager::getSingletonInstance(),{});}
#endif
}
#endif
