#include "pdg_project.h"
#if !defined(PDG_NO_SOUND) && defined(PDG_USE_OPENAL)
#include "sound-output.h"
#include <AL/al.h>
#include <AL/alc.h>
#include <AL/alext.h>
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <stdexcept>
namespace pdg {
namespace {
void check(const char* action) {if(alGetError()!=AL_NO_ERROR)throw std::runtime_error(action);}
struct Device {
    ALCdevice* device=nullptr;ALCcontext* context=nullptr;
    LPALCRENDERSAMPLESSOFT render=nullptr;
    Device(unsigned rate=0) {
        if(rate){auto open=reinterpret_cast<LPALCLOOPBACKOPENDEVICESOFT>(alcGetProcAddress(nullptr,"alcLoopbackOpenDeviceSOFT"));render=reinterpret_cast<LPALCRENDERSAMPLESSOFT>(alcGetProcAddress(nullptr,"alcRenderSamplesSOFT"));if(!open || !render)throw std::runtime_error("OpenAL Soft loopback is unavailable");device=open(nullptr);}
        else device=alcOpenDevice(nullptr);if(!device)throw std::runtime_error("OpenAL audio device unavailable");
        const ALCint attributes[]={ALC_FREQUENCY,ALCint(rate),ALC_FORMAT_CHANNELS_SOFT,ALC_STEREO_SOFT,ALC_FORMAT_TYPE_SOFT,ALC_FLOAT_SOFT,0};
        context=alcCreateContext(device,rate?attributes:nullptr);
        if(!context || !alcMakeContextCurrent(context)){if(context)alcDestroyContext(context);alcCloseDevice(device);throw std::runtime_error("OpenAL context unavailable");}
    }
    ~Device(){alcMakeContextCurrent(nullptr);alcDestroyContext(context);alcCloseDevice(device);}
};
std::shared_ptr<Device> getDevice(){static std::weak_ptr<Device> shared;auto device=shared.lock();if(!device){device=std::make_shared<Device>();shared=device;}return device;}
class OpenALOutput final:public SoundOutputQueue {
    std::shared_ptr<Device> device;
    ALuint source=0;
    std::array<ALuint,bufferCount> buffers{};
    mutable std::array<bool,bufferCount> free{};
    std::array<size_t,bufferCount> counts{};
    mutable uint64_t completed=0;
    unsigned rate;bool started=false,paused=false,ending=false;
    void current() const {if(!alcMakeContextCurrent(device->context))throw std::runtime_error("OpenAL context activation failed");}
    void reclaim() const {
        current();ALint processed=0;alGetSourcei(source,AL_BUFFERS_PROCESSED,&processed);check("OpenAL queue query failed");
        while(processed--){ALuint buffer=0;alSourceUnqueueBuffers(source,1,&buffer);check("OpenAL buffer recycle failed");
            for(size_t i=0;i<bufferCount;++i)if(buffers[i]==buffer){completed+=counts[i];free[i]=true;break;}}
    }
    void restartIfNeeded(){if(started && !paused){ALint state=0;alGetSourcei(source,AL_SOURCE_STATE,&state);if(state!=AL_PLAYING)alSourcePlay(source);check("OpenAL playback failed");}}
public:
    explicit OpenALOutput(unsigned sampleRate,bool loopback=false):device(loopback?std::make_shared<Device>(sampleRate):getDevice()),rate(sampleRate) {
        current();alGenSources(1,&source);check("OpenAL source allocation failed");
        alGenBuffers(bufferCount,buffers.data());if(alGetError()!=AL_NO_ERROR){alDeleteSources(1,&source);source=0;throw std::runtime_error("OpenAL buffer allocation failed");}
        free.fill(true);alSourcei(source,AL_SOURCE_RELATIVE,AL_TRUE);alSourcef(source,AL_ROLLOFF_FACTOR,0);alSourcef(source,AL_PITCH,1);
    }
    ~OpenALOutput() override {alcMakeContextCurrent(device->context);alSourceStop(source);alDeleteSources(1,&source);alDeleteBuffers(bufferCount,buffers.data());}
    void renderLoopback(float* output,size_t frames) override {if(!device->render || frames>INT32_MAX)throw std::logic_error("invalid loopback render");current();device->render(device->device,output,frames);}
    bool canEnqueue() const override {reclaim();return !ending && std::any_of(free.begin(),free.end(),[](bool value){return value;});}
    void enqueue(const float* pcm,size_t frames) override {
        if(!frames || frames>blockFrames || ending)throw std::invalid_argument("invalid OpenAL output block");
        reclaim();std::array<int16_t,blockFrames*2> converted{};
        for(size_t i=0;i<frames*2;++i){if(!std::isfinite(pcm[i]))throw std::invalid_argument("nonfinite PCM output");converted[i]=std::lrint(std::clamp(pcm[i],-1.f,1.f)*32767.f);}
        for(size_t i=0;i<bufferCount;++i)if(free[i]){
            alBufferData(buffers[i],AL_FORMAT_STEREO16,converted.data(),frames*2*sizeof(int16_t),rate);check("OpenAL PCM upload failed");
            alSourceQueueBuffers(source,1,&buffers[i]);check("OpenAL PCM enqueue failed");free[i]=false;counts[i]=frames;restartIfNeeded();return;
        }
        throw std::logic_error("OpenAL output queue is full");
    }
    void start() override {current();started=true;paused=false;restartIfNeeded();}
    void pause() override {current();paused=true;alSourcePause(source);check("OpenAL pause failed");}
    void resume() override {current();paused=false;restartIfNeeded();}
    void finish() override {ending=true;}
    bool drained() const override {reclaim();return ending && std::all_of(free.begin(),free.end(),[](bool value){return value;});}
    double consumedSeconds() const override {reclaim();ALint offset=0;alGetSourcei(source,AL_SAMPLE_OFFSET,&offset);check("OpenAL cursor query failed");return (completed+std::max(0,offset))/double(rate);}
};
}
std::unique_ptr<SoundOutputQueue> SoundOutputQueue::createLoopback(unsigned rate){return std::make_unique<OpenALOutput>(rate,true);}
std::unique_ptr<SoundOutputQueue> SoundOutputQueue::create(unsigned rate){return std::make_unique<OpenALOutput>(rate);}
}
#endif
