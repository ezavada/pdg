#include "pdg_project.h"
#if !defined(PDG_NO_SOUND) && defined(_WIN32)
#include "sound-output.h"
#include <windows.h>
#include <xaudio2.h>
#include <wrl/client.h>
#include <array>
#include <atomic>
#include <cstring>
#include <stdexcept>
namespace pdg {
namespace {
void check(HRESULT status,const char* action){if(FAILED(status))throw std::runtime_error(action);}
struct Device {
    Microsoft::WRL::ComPtr<IXAudio2> engine;IXAudio2MasteringVoice* master=nullptr;
    Device(){check(XAudio2Create(engine.GetAddressOf()),"XAudio2 device creation failed");check(engine->CreateMasteringVoice(&master),"XAudio2 mastering voice creation failed");}
    ~Device(){if(master)master->DestroyVoice();}
};
std::shared_ptr<Device> getDevice(){static std::weak_ptr<Device> shared;auto device=shared.lock();if(!device){device=std::make_shared<Device>();shared=device;}return device;}
class XAudioOutput final:public SoundOutputQueue,private IXAudio2VoiceCallback {
    struct Buffer {std::array<float,blockFrames*2> pcm{};std::atomic<bool> free{true};};
    std::shared_ptr<Device> device;
    IXAudio2SourceVoice* voice=nullptr;
    std::array<Buffer,bufferCount> buffers;
    std::atomic<HRESULT> failure{S_OK};
    unsigned rate;bool ending=false;
    void checkVoice() const {check(failure.load(),"XAudio2 playback failed");}
    void STDMETHODCALLTYPE OnVoiceProcessingPassStart(UINT32) override {}
    void STDMETHODCALLTYPE OnVoiceProcessingPassEnd() override {}
    void STDMETHODCALLTYPE OnStreamEnd() override {}
    void STDMETHODCALLTYPE OnBufferStart(void*) override {}
    void STDMETHODCALLTYPE OnBufferEnd(void* context) override {static_cast<Buffer*>(context)->free.store(true,std::memory_order_release);}
    void STDMETHODCALLTYPE OnLoopEnd(void*) override {}
    void STDMETHODCALLTYPE OnVoiceError(void*,HRESULT error) override {failure.store(error);}
public:
    explicit XAudioOutput(unsigned sampleRate):device(getDevice()),rate(sampleRate){
        WAVEFORMATEX format{};format.wFormatTag=WAVE_FORMAT_IEEE_FLOAT;format.nChannels=2;format.nSamplesPerSec=rate;
        format.wBitsPerSample=32;format.nBlockAlign=2*sizeof(float);format.nAvgBytesPerSec=rate*format.nBlockAlign;
        check(device->engine->CreateSourceVoice(&voice,&format,0,1,this),"XAudio2 PCM voice creation failed");
    }
    ~XAudioOutput() override {if(voice)voice->DestroyVoice();}
    bool canEnqueue() const override {checkVoice();if(ending)return false;for(const auto& buffer:buffers)if(buffer.free.load(std::memory_order_acquire))return true;return false;}
    void enqueue(const float* pcm,size_t frames) override {
        checkVoice();if(!frames || frames>blockFrames || ending)throw std::invalid_argument("invalid XAudio2 PCM block");
        for(auto& buffer:buffers)if(buffer.free.load(std::memory_order_acquire)){
            std::memcpy(buffer.pcm.data(),pcm,frames*2*sizeof(float));
            XAUDIO2_BUFFER queued{};queued.AudioBytes=frames*2*sizeof(float);queued.pAudioData=reinterpret_cast<const BYTE*>(buffer.pcm.data());queued.pContext=&buffer;
            buffer.free.store(false,std::memory_order_release);const auto status=voice->SubmitSourceBuffer(&queued);
            if(FAILED(status))buffer.free.store(true);check(status,"XAudio2 PCM enqueue failed");return;
        }
        throw std::logic_error("XAudio2 output queue is full");
    }
    void start() override {check(voice->Start(),"XAudio2 start failed");}
    void pause() override {check(voice->Stop(),"XAudio2 pause failed");}
    void resume() override {start();}
    void finish() override {ending=true;}
    bool drained() const override {checkVoice();XAUDIO2_VOICE_STATE state{};voice->GetState(&state,XAUDIO2_VOICE_NOSAMPLESPLAYED);return ending && state.BuffersQueued==0;}
    double consumedSeconds() const override {checkVoice();XAUDIO2_VOICE_STATE state{};voice->GetState(&state);return state.SamplesPlayed/double(rate);}
};
}
std::unique_ptr<SoundOutputQueue> SoundOutputQueue::create(unsigned rate){return std::make_unique<XAudioOutput>(rate);}
}
#endif
