#include "sound-pcm.h"
#ifdef PDG_USE_FFMPEG
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libswresample/swresample.h>
}
#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <limits>
namespace pdg {
namespace {
void check(int result,const char* action){if(result<0){char message[AV_ERROR_MAX_STRING_SIZE]{};av_strerror(result,message,sizeof(message));throw std::runtime_error(std::string(action)+": "+message);}}
class FFmpegDecoder final:public SoundDecoder {
    AVFormatContext* format=nullptr;AVCodecContext* codec=nullptr;SwrContext* converter=nullptr;
    AVFrame* frame=nullptr;AVPacket* packet=nullptr;AVIOContext* io=nullptr;
    std::shared_ptr<const std::vector<uint8_t>> storage;
    size_t memoryPosition=0,offset=0,count=0;
    std::vector<float> pcm;
    int stream=-1;bool exhausted=false;uint64_t wantedFrame=0;bool seeking=false;
    static int readMemory(void* context,uint8_t* output,int size){auto& self=*static_cast<FFmpegDecoder*>(context);const auto count=std::min<size_t>(size,self.storage->size()-self.memoryPosition);if(!count)return AVERROR_EOF;std::memcpy(output,self.storage->data()+self.memoryPosition,count);self.memoryPosition+=count;return count;}
    static int64_t seekMemory(void* context,int64_t position,int origin){auto& self=*static_cast<FFmpegDecoder*>(context);if(origin&AVSEEK_SIZE)return self.storage->size();origin&=~AVSEEK_FORCE;
        const int64_t base=origin==SEEK_SET?0:origin==SEEK_CUR?self.memoryPosition:origin==SEEK_END?self.storage->size():-1;
        if(base<0 || position < -base || position>int64_t(self.storage->size())-base)return AVERROR(EINVAL);self.memoryPosition=base+position;return self.memoryPosition;
    }
    void close(){swr_free(&converter);av_frame_free(&frame);av_packet_free(&packet);avcodec_free_context(&codec);avformat_close_input(&format);if(io){av_freep(&io->buffer);avio_context_free(&io);}}
    bool decode(){
        for(;;){
            const int received=avcodec_receive_frame(codec,frame);
            if(received==AVERROR_EOF)return false;
            if(received>=0){
                if(frame->nb_samples<0 || frame->nb_samples>65536 || frame->sample_rate!=int(sampleRate) || frame->ch_layout.nb_channels!=int(channels))throw std::runtime_error("unsupported changing or oversized audio frame");
                uint8_t* destination=reinterpret_cast<uint8_t*>(pcm.data());
                const auto samples=swr_convert(converter,&destination,65536,const_cast<const uint8_t**>(frame->extended_data),frame->nb_samples);check(samples,"FFmpeg PCM conversion failed");
                offset=0;count=samples;
                if(seeking){
                    const auto timestamp=frame->best_effort_timestamp;
                    if(timestamp==AV_NOPTS_VALUE)throw std::runtime_error("audio seek requires sample timestamps");
                    auto* track=format->streams[stream];const auto start=track->start_time==AV_NOPTS_VALUE?0:track->start_time;
                    const auto first=av_rescale_q(timestamp-start,track->time_base,AVRational{1,int(sampleRate)});
                    const int64_t skip=int64_t(wantedFrame)-first;offset=std::min<int64_t>(count,std::max<int64_t>(0,skip));
                    if(offset<count)seeking=false;
                }
                av_frame_unref(frame);if(offset<count)return true;continue;
            }
            if(received!=AVERROR(EAGAIN))check(received,"FFmpeg audio decode failed");
            if(exhausted)throw std::runtime_error("FFmpeg decoder stalled after exhaustion");
            for(;;){const int status=av_read_frame(format,packet);if(status==AVERROR_EOF){exhausted=true;check(avcodec_send_packet(codec,nullptr),"FFmpeg decoder flush failed");break;}
                check(status,"FFmpeg audio read failed");if(packet->stream_index!=stream){av_packet_unref(packet);continue;}
                const auto sent=avcodec_send_packet(codec,packet);av_packet_unref(packet);check(sent,"FFmpeg packet decode failed");break;
            }
        }
    }
public:
    FFmpegDecoder(const std::string* path,std::shared_ptr<const std::vector<uint8_t>> bytes):storage(std::move(bytes)) {
        try{
            format=avformat_alloc_context();if(!format)throw std::bad_alloc();
            // Restrict probes to local/container bytes; network streaming is outside PDG audio.
            AVDictionary* options=nullptr;av_dict_set(&options,"protocol_whitelist","file,pipe",0);
            if(storage){auto* buffer=static_cast<uint8_t*>(av_malloc(32768));if(!buffer)throw std::bad_alloc();io=avio_alloc_context(buffer,32768,0,this,readMemory,nullptr,seekMemory);if(!io){av_free(buffer);throw std::bad_alloc();}format->pb=io;format->flags|=AVFMT_FLAG_CUSTOM_IO;}
            const auto opened=avformat_open_input(&format,path?path->c_str():nullptr,nullptr,&options);av_dict_free(&options);check(opened,"FFmpeg sound open failed");
            check(avformat_find_stream_info(format,nullptr),"FFmpeg sound metadata failed");
            const AVCodec* decoder=nullptr;stream=av_find_best_stream(format,AVMEDIA_TYPE_AUDIO,-1,-1,&decoder,0);check(stream,"FFmpeg audio stream unavailable");
            codec=avcodec_alloc_context3(decoder);if(!codec)throw std::bad_alloc();check(avcodec_parameters_to_context(codec,format->streams[stream]->codecpar),"FFmpeg audio format failed");codec->thread_count=1;
            check(avcodec_open2(codec,decoder,nullptr),"FFmpeg audio codec unavailable");channels=codec->ch_layout.nb_channels;sampleRate=codec->sample_rate;
            if(channels<1 || channels>2 || sampleRate<8000 || sampleRate>192000)throw std::runtime_error("sound requires mono/stereo PCM at 8–192 kHz");
            const auto* track=format->streams[stream];int64_t samples=track->duration==AV_NOPTS_VALUE?0:av_rescale_q(track->duration,track->time_base,AVRational{1,int(sampleRate)});
            if(samples<=0 && format->duration!=AV_NOPTS_VALUE)samples=av_rescale_q(format->duration,AVRational{1,AV_TIME_BASE},AVRational{1,int(sampleRate)});
            if(samples<=0)throw std::runtime_error("sound stream requires a finite sample duration");frameCount=samples;
            check(swr_alloc_set_opts2(&converter,&codec->ch_layout,AV_SAMPLE_FMT_FLT,sampleRate,&codec->ch_layout,codec->sample_fmt,sampleRate,0,nullptr),"FFmpeg PCM converter allocation failed");check(swr_init(converter),"FFmpeg PCM converter setup failed");
            frame=av_frame_alloc();packet=av_packet_alloc();if(!frame || !packet)throw std::bad_alloc();pcm.resize(65536*channels);
        }catch(...){close();throw;}
    }
    ~FFmpegDecoder() override {close();}
    bool permitsCodecTailPadding() const override {return true;}
    size_t read(float* output,size_t frames) override {size_t delivered=0;while(delivered<frames){if(offset==count && !decode())break;const auto n=std::min(frames-delivered,count-offset);std::memcpy(output+delivered*channels,pcm.data()+offset*channels,n*channels*sizeof(float));offset+=n;delivered+=n;}return delivered;}
    bool seek(uint64_t target) override {
        if(target>frameCount)return false;
        auto* track=format->streams[stream];const auto start=track->start_time==AV_NOPTS_VALUE?0:track->start_time;
        const auto timestamp=start+av_rescale_q(target,AVRational{1,int(sampleRate)},track->time_base);
        if(avformat_seek_file(format,stream,INT64_MIN,timestamp,timestamp,0)<0)return false;
        avcodec_flush_buffers(codec);swr_close(converter);check(swr_init(converter),"FFmpeg seek reset failed");av_packet_unref(packet);av_frame_unref(frame);
        offset=count=0;exhausted=false;wantedFrame=target;seeking=true;return true;
    }
};
}
std::unique_ptr<SoundDecoder> openFFmpegSound(const std::string* file,std::shared_ptr<const std::vector<uint8_t>> bytes){return std::make_unique<FFmpegDecoder>(file,std::move(bytes));}
}
#endif
