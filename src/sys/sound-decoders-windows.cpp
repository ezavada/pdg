#include "sound-pcm.h"
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <wrl/client.h>
#include <propvarutil.h>
#include <algorithm>
#include <cstring>
#include <cmath>
#include <limits>
#include <stdexcept>
namespace pdg {
namespace {
using Microsoft::WRL::ComPtr;
void check(HRESULT result,const char* operation){if(FAILED(result))throw std::runtime_error(operation);}
struct MediaRuntime {MediaRuntime(){check(MFStartup(MF_VERSION,MFSTARTUP_LITE),"Media Foundation startup failed");}~MediaRuntime(){MFShutdown();}};
class MediaDecoder final:public SoundDecoder {
    std::shared_ptr<MediaRuntime> runtime;
    ComPtr<IMFSourceReader> reader;ComPtr<IStream> memory;ComPtr<IMFByteStream> bytes;
    std::vector<float> pcm;size_t offset=0,count=0;bool exhausted=false,seeking=false;uint64_t wanted=0;
    bool decode(){
        while(!exhausted){DWORD flags=0;LONGLONG timestamp=0;ComPtr<IMFSample> sample;
            check(reader->ReadSample(MF_SOURCE_READER_FIRST_AUDIO_STREAM,0,nullptr,&flags,&timestamp,&sample),"Media Foundation audio decode failed");
            if(flags&MF_SOURCE_READERF_ERROR)throw std::runtime_error("Media Foundation audio stream failed");
            exhausted=flags&MF_SOURCE_READERF_ENDOFSTREAM;
            if(flags&MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED)throw std::runtime_error("changing sound formats are unsupported");
            if(!sample)continue;ComPtr<IMFMediaBuffer> buffer;check(sample->ConvertToContiguousBuffer(&buffer),"Media Foundation PCM buffer failed");
            DWORD length=0;check(buffer->GetCurrentLength(&length),"Media Foundation PCM length failed");
            if(length>4*1024*1024 || length%(channels*sizeof(float)))throw std::runtime_error("invalid or oversized native PCM block");
            pcm.resize(length/sizeof(float));BYTE* data=nullptr;check(buffer->Lock(&data,nullptr,nullptr),"Media Foundation PCM lock failed");
            std::memcpy(pcm.data(),data,length);buffer->Unlock();offset=0;count=pcm.size()/channels;
            if(seeking){const auto first=std::max<LONGLONG>(0,timestamp)*double(sampleRate)/10000000;
                offset=std::min<uint64_t>(count,wanted>first?wanted-uint64_t(first):0);if(offset<count)seeking=false;}
            if(offset<count)return true;
        }return false;
    }
public:
    MediaDecoder(const std::string* path,std::shared_ptr<const std::vector<uint8_t>> encoded){
        static std::weak_ptr<MediaRuntime> sharedRuntime;runtime=sharedRuntime.lock();if(!runtime){runtime=std::make_shared<MediaRuntime>();sharedRuntime=runtime;}
        // The engine/platform initializes COM on its servicing thread.
        if(path){if(path->empty() || path->size()>std::numeric_limits<int>::max())throw std::runtime_error("invalid sound path length");
            const int length=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,path->data(),static_cast<int>(path->size()),nullptr,0);
            if(!length)throw std::runtime_error("sound path is not valid UTF-8");std::wstring wide(length,L'\0');MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,path->data(),path->size(),wide.data(),length);
            check(MFCreateSourceReaderFromURL(wide.c_str(),nullptr,&reader),"native sound decoder cannot open file");
        }else{
            if(!encoded || encoded->empty() || encoded->size()>256*1024*1024)throw std::runtime_error("invalid native sound memory size");
            check(CreateStreamOnHGlobal(nullptr,TRUE,&memory),"native sound memory stream failed");ULONG written=0;
            check(memory->Write(encoded->data(),encoded->size(),&written),"native sound memory copy failed");if(written!=encoded->size())throw std::runtime_error("native sound memory copy was incomplete");
            LARGE_INTEGER zero{};check(memory->Seek(zero,STREAM_SEEK_SET,nullptr),"native sound memory seek failed");
            check(MFCreateMFByteStreamOnStream(memory.Get(),&bytes),"native sound byte stream failed");
            check(MFCreateSourceReaderFromByteStream(bytes.Get(),nullptr,&reader),"native sound decoder cannot open memory");
        }
        check(reader->SetStreamSelection(MF_SOURCE_READER_ALL_STREAMS,FALSE),"native sound selection failed");
        check(reader->SetStreamSelection(MF_SOURCE_READER_FIRST_AUDIO_STREAM,TRUE),"native audio track is unavailable");
        ComPtr<IMFMediaType> type;check(MFCreateMediaType(&type),"native PCM type failed");
        check(type->SetGUID(MF_MT_MAJOR_TYPE,MFMediaType_Audio),"native audio type failed");check(type->SetGUID(MF_MT_SUBTYPE,MFAudioFormat_Float),"native float type failed");
        check(reader->SetCurrentMediaType(MF_SOURCE_READER_FIRST_AUDIO_STREAM,nullptr,type.Get()),"native float PCM conversion is unavailable");
        check(reader->GetCurrentMediaType(MF_SOURCE_READER_FIRST_AUDIO_STREAM,&type),"native PCM metadata failed");
        channels=MFGetAttributeUINT32(type.Get(),MF_MT_AUDIO_NUM_CHANNELS,0);sampleRate=MFGetAttributeUINT32(type.Get(),MF_MT_AUDIO_SAMPLES_PER_SECOND,0);
        if(channels<1 || channels>2 || sampleRate<8000 || sampleRate>192000)throw std::runtime_error("native sound requires mono/stereo PCM at 8–192 kHz");
        PROPVARIANT duration;PropVariantInit(&duration);const auto status=reader->GetPresentationAttribute(MF_SOURCE_READER_MEDIASOURCE,MF_PD_DURATION,&duration);
        ULONGLONG units=0;const auto converted=PropVariantToUInt64(duration,&units);PropVariantClear(&duration);check(status,"native sound duration unavailable");check(converted,"native sound duration is invalid");
        const double frames=units*double(sampleRate)/10000000;
        if(!units || units>std::numeric_limits<LONGLONG>::max() || !std::isfinite(frames) || frames>=double(std::numeric_limits<int64_t>::max()))throw std::runtime_error("native sound requires finite representable duration");
        frameCount=std::llround(frames);
    }
    size_t read(float* output,size_t frames) override {size_t received=0;while(received<frames){if(offset==count && !decode())break;const auto n=std::min(frames-received,count-offset);std::copy_n(pcm.data()+offset*channels,n*channels,output+received*channels);offset+=n;received+=n;}return received;}
    bool permitsCodecTailPadding() const override {return true;}
    bool seek(uint64_t frame) override {if(frame>frameCount)return false;PROPVARIANT position;PropVariantInit(&position);position.vt=VT_I8;position.hVal.QuadPart=std::llround(frame*10000000./sampleRate);
        if(FAILED(reader->SetCurrentPosition(GUID_NULL,position)))return false;offset=count=0;exhausted=false;seeking=true;wanted=frame;return true;}
};
}
std::unique_ptr<SoundDecoder> openWindowsSound(const std::string* file,std::shared_ptr<const std::vector<uint8_t>> bytes){return std::make_unique<MediaDecoder>(file,std::move(bytes));}
}
#endif
