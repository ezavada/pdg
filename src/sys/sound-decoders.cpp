#include "sound-pcm.h"
#define DR_WAV_IMPLEMENTATION
#define DR_MP3_IMPLEMENTATION
#define DR_FLAC_IMPLEMENTATION
#include "dr-libs/dr_wav.h"
#include "dr-libs/dr_mp3.h"
#include "dr-libs/dr_flac.h"
#include <stdexcept>
#include <algorithm>
#include <cstring>
#ifdef __APPLE__
#include <AudioToolbox/AudioToolbox.h>
#include <CoreFoundation/CoreFoundation.h>
#endif

namespace pdg {
#ifdef _WIN32
std::unique_ptr<SoundDecoder> openWindowsSound(const std::string*,std::shared_ptr<const std::vector<uint8_t>>);
#endif
#ifdef PDG_USE_FFMPEG
std::unique_ptr<SoundDecoder> openFFmpegSound(const std::string*,std::shared_ptr<const std::vector<uint8_t>>);
#endif
namespace {
class CachedDecoder final:public SoundDecoder {
    std::shared_ptr<const PcmSoundData> data;uint64_t cursor=0;
public:
    explicit CachedDecoder(std::shared_ptr<const PcmSoundData> pcm):data(std::move(pcm)) {
        sampleRate=data->sampleRate;channels=data->channels;frameCount=data->frames();
    }
    size_t read(float* output,size_t frames) override {frames=std::min<uint64_t>(frames,frameCount-cursor);std::copy_n(data->samples.data()+cursor*channels,frames*channels,output);cursor+=frames;return frames;}
    bool seek(uint64_t frame) override {if(frame>frameCount)return false;cursor=frame;return true;}
};
#ifdef __APPLE__
class AppleDecoder final : public SoundDecoder {
    ExtAudioFileRef decoder=nullptr;AudioFileID memoryFile=nullptr;
    std::shared_ptr<const std::vector<uint8_t>> storage;
    static OSStatus readMemory(void* context,SInt64 position,UInt32 requested,void* output,UInt32* received) {
        auto& data=*static_cast<AppleDecoder*>(context)->storage;
        if(position<0 || uint64_t(position)>data.size()){*received=0;return kAudioFilePositionError;}
        *received=std::min<size_t>(requested,data.size()-position);
        std::memcpy(output,data.data()+position,*received);return noErr;
    }
    static SInt64 memorySize(void* context){return static_cast<AppleDecoder*>(context)->storage->size();}
    void close(){if(decoder)ExtAudioFileDispose(decoder);decoder=nullptr;if(memoryFile)AudioFileClose(memoryFile);memoryFile=nullptr;}
    void configure() {
        try {
            AudioStreamBasicDescription format{};UInt32 size=sizeof(format);
            if(ExtAudioFileGetProperty(decoder,kExtAudioFileProperty_FileDataFormat,&size,&format))throw std::runtime_error("cannot read Core Audio format");
            sampleRate=format.mSampleRate;channels=format.mChannelsPerFrame;
            if(channels<1 || channels>2 || sampleRate<8000 || sampleRate>192000)throw std::runtime_error("unsupported Core Audio channel/rate");
            SInt64 count=0;size=sizeof(count);
            if(ExtAudioFileGetProperty(decoder,kExtAudioFileProperty_FileLengthFrames,&size,&count) || count<0)throw std::runtime_error("cannot read Core Audio frame count");
            frameCount=count;format={};format.mSampleRate=sampleRate;format.mFormatID=kAudioFormatLinearPCM;
            format.mFormatFlags=kAudioFormatFlagIsFloat|kAudioFormatFlagIsPacked|kAudioFormatFlagsNativeEndian;
            format.mChannelsPerFrame=channels;format.mBitsPerChannel=32;format.mFramesPerPacket=1;
            format.mBytesPerFrame=format.mBytesPerPacket=channels*sizeof(float);
            if(ExtAudioFileSetProperty(decoder,kExtAudioFileProperty_ClientDataFormat,sizeof(format),&format))throw std::runtime_error("cannot configure Core Audio PCM output");
        }catch(...){close();throw;}
    }
public:
    explicit AppleDecoder(const std::string& file) {
        auto* url=CFURLCreateFromFileSystemRepresentation(nullptr,reinterpret_cast<const UInt8*>(file.data()),file.size(),false);
        if(!url)throw std::runtime_error("cannot create sound URL");
        const auto status=ExtAudioFileOpenURL(url,&decoder);CFRelease(url);
        if(status)throw std::runtime_error("Core Audio cannot decode resource");configure();
    }
    explicit AppleDecoder(std::shared_ptr<const std::vector<uint8_t>> bytes):storage(std::move(bytes)) {
        if(AudioFileOpenWithCallbacks(this,readMemory,nullptr,memorySize,nullptr,0,&memoryFile))throw std::runtime_error("Core Audio cannot decode memory resource");
        if(ExtAudioFileWrapAudioFileID(memoryFile,false,&decoder)){close();throw std::runtime_error("Core Audio cannot wrap memory resource");}configure();
    }
    ~AppleDecoder() override {close();}
    size_t read(float* output,size_t frames) override {
        UInt32 count=std::min<size_t>(frames,UINT32_MAX/channels/sizeof(float));
        AudioBufferList buffers{1,{{channels,UInt32(count*channels*sizeof(float)),output}}};
        if(ExtAudioFileRead(decoder,&count,&buffers))throw std::runtime_error("Core Audio PCM decoding failed");return count;
    }
    bool seek(uint64_t frame) override {return frame<=frameCount && ExtAudioFileSeek(decoder,frame)==0;}
};
#endif
class WaveDecoder final : public SoundDecoder {
    drwav decoder{};
    std::shared_ptr<const std::vector<uint8_t>> storage;
public:
    WaveDecoder(const std::string* file,std::shared_ptr<const std::vector<uint8_t>> bytes):storage(std::move(bytes)) {
        const bool opened=file?drwav_init_file(&decoder,file->c_str(),nullptr):drwav_init_memory(&decoder,storage->data(),storage->size(),nullptr);
        if (!opened) throw std::runtime_error("WAV decoder could not open resource");
        sampleRate=decoder.sampleRate;channels=decoder.channels;frameCount=decoder.totalPCMFrameCount;
    }
    ~WaveDecoder() override {drwav_uninit(&decoder);}
    size_t read(float* output,size_t frames) override {return drwav_read_pcm_frames_f32(&decoder,frames,output);}
    bool seek(uint64_t frame) override {return frame<=frameCount && drwav_seek_to_pcm_frame(&decoder,frame);}
};
class Mp3Decoder final : public SoundDecoder {
    drmp3 decoder{};
    std::shared_ptr<const std::vector<uint8_t>> storage;
public:
    Mp3Decoder(const std::string* file,std::shared_ptr<const std::vector<uint8_t>> bytes):storage(std::move(bytes)) {
        const bool opened=file?drmp3_init_file(&decoder,file->c_str(),nullptr):drmp3_init_memory(&decoder,storage->data(),storage->size(),nullptr);
        if (!opened) throw std::runtime_error("MP3 decoder could not open resource");
        sampleRate=decoder.sampleRate;channels=decoder.channels;frameCount=drmp3_get_pcm_frame_count(&decoder);
        drmp3_seek_to_pcm_frame(&decoder,0);
    }
    ~Mp3Decoder() override {drmp3_uninit(&decoder);}
    size_t read(float* output,size_t frames) override {return drmp3_read_pcm_frames_f32(&decoder,frames,output);}
    bool seek(uint64_t frame) override {return frame<=frameCount && drmp3_seek_to_pcm_frame(&decoder,frame);}
};
class FlacDecoder final : public SoundDecoder {
    drflac* decoder=nullptr;
    std::shared_ptr<const std::vector<uint8_t>> storage;
public:
    FlacDecoder(const std::string* file,std::shared_ptr<const std::vector<uint8_t>> bytes):storage(std::move(bytes)) {
        decoder=file?drflac_open_file(file->c_str(),nullptr):drflac_open_memory(storage->data(),storage->size(),nullptr);
        if (!decoder) throw std::runtime_error("FLAC decoder could not open resource");
        sampleRate=decoder->sampleRate;channels=decoder->channels;frameCount=decoder->totalPCMFrameCount;
    }
    ~FlacDecoder() override {drflac_close(decoder);}
    size_t read(float* output,size_t frames) override {return drflac_read_pcm_frames_f32(decoder,frames,output);}
    bool seek(uint64_t frame) override {return frame<=frameCount && drflac_seek_to_pcm_frame(decoder,frame);}
};
std::unique_ptr<SoundDecoder> open(const std::string* file,std::shared_ptr<const std::vector<uint8_t>> bytes) {
    if ((!file && (!bytes || bytes->empty())) || (file && file->empty())) throw std::invalid_argument("empty sound resource");
    // Each probe owns and closes its file. No resource is decoded in full at open.
    std::unique_ptr<SoundDecoder> result;
    try {result=std::make_unique<WaveDecoder>(file,bytes);} catch (const std::runtime_error&) {}
    if (!result) try {result=std::make_unique<FlacDecoder>(file,bytes);} catch (const std::runtime_error&) {}
    if (!result) try {result=std::make_unique<Mp3Decoder>(file,bytes);} catch (const std::runtime_error&) {}
#ifdef __APPLE__
    if (!result) try {result=file?std::make_unique<AppleDecoder>(*file):std::make_unique<AppleDecoder>(bytes);} catch (const std::runtime_error&) {}
#endif
#ifdef PDG_USE_FFMPEG
    if(!result)result=openFFmpegSound(file,bytes);
#endif
#ifdef _WIN32
    if(!result)result=openWindowsSound(file,bytes);
#endif
    if (!result) throw std::runtime_error("unsupported or corrupt sound resource (WAV, MP3, FLAC or configured platform codecs)");
    if (result->channels<1 || result->channels>2 || result->sampleRate<8000 || result->sampleRate>192000)
        throw std::runtime_error("sound requires mono/stereo PCM at 8–192 kHz");
    return result;
}
}
std::unique_ptr<SoundDecoder> SoundDecoder::openFile(const std::string& path) {return open(&path,{});}
std::unique_ptr<SoundDecoder> SoundDecoder::openMemory(std::shared_ptr<const std::vector<uint8_t>> data) {return open(nullptr,std::move(data));}
std::unique_ptr<SoundDecoder> SoundDecoder::openPcm(std::shared_ptr<const PcmSoundData> data) {
    if(!data || !data->channels || !data->sampleRate || data->samples.size()%data->channels)throw std::invalid_argument("invalid cached PCM");
    return std::make_unique<CachedDecoder>(std::move(data));
}
}
