#include "sound-pcm.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <numbers>
#include <stdexcept>
#include <vector>
namespace {
int checks=0;
void expect(bool condition,const char* message) { ++checks;if(!condition)throw std::runtime_error(message); }
void put16(std::vector<uint8_t>& out,uint16_t value) { out.push_back(value);out.push_back(value>>8); }
void put32(std::vector<uint8_t>& out,uint32_t value) { put16(out,value);put16(out,value>>16); }
void tag(std::vector<uint8_t>& out,const char* value) { out.insert(out.end(),value,value+4); }
std::vector<uint8_t> wav() {
    std::vector<uint8_t> out;tag(out,"RIFF");put32(out,40);tag(out,"WAVE");tag(out,"fmt ");put32(out,16);put16(out,1);put16(out,1);put32(out,8000);put32(out,16000);put16(out,2);put16(out,16);tag(out,"data");put32(out,4);put16(out,0x8000);put16(out,0x7fff);return out;
}
void wave() {
    auto bytes=wav();auto pcm=pdg::decodePcmWave(bytes.data(),bytes.size());
    expect(pcm.channels==1 && pcm.sampleRate==8000 && pcm.frames()==2,"WAV metadata and frame count");
    expect(pcm.samples[0]==-1 && pcm.samples[1]>0.9999f,"signed little-endian PCM normalization");
    auto reject=[&](std::vector<uint8_t> data,size_t limit=1024) { try {pdg::decodePcmWave(data.data(),data.size(),limit);}catch(const std::exception&){return true;}return false; };
    for(size_t length=0;length<bytes.size();++length)expect(reject({bytes.begin(),bytes.begin()+length}),"all truncations fail safely");
    auto broken=bytes;broken[22]=3;expect(reject(broken),"more than stereo rejects");
    broken=bytes;broken[32]=0;expect(reject(broken),"invalid block alignment rejects");
    broken=bytes;broken[20]=3;expect(reject(broken),"float/compressed fixture format rejects");
    broken=bytes;broken[40]=3;expect(reject(broken),"truncated PCM frame rejects");
    expect(reject(bytes,4),"decoded allocation cap is enforced");
    auto storage=std::make_shared<const std::vector<uint8_t>>(bytes);
    auto decoder=pdg::SoundDecoder::openMemory(storage);
    float decoded[4]{};
    expect(decoder->read(decoded,1)==1 && decoded[0]==-1,"incremental decoder reads one frame");
    expect(decoder->read(decoded,4)==1 && decoded[0]>0.9999f,"incremental decoder returns remaining frames");
    expect(decoder->read(decoded,1)==0,"incremental decoder reports EOF");
    expect(decoder->seek(0) && decoder->read(decoded,2)==2,"decoder seek restarts resource");
    expect(!decoder->seek(3),"out of bounds seek rejects");
    auto second=pdg::SoundDecoder::openMemory(storage);
    expect(second->read(decoded,1)==1 && decoded[0]==-1,"shared resource has independent decoder cursors");
}
double frequency(const std::vector<float>& pcm,unsigned rate,unsigned channel,unsigned channels) {
    const unsigned begin=rate/4,end=pcm.size()/channels-rate/4;unsigned crossings=0;
    for(unsigned i=begin+1;i<end;++i)if(pcm[(i-1)*channels+channel]<=0 && pcm[i*channels+channel]>0)++crossings;
    return double(crossings)*rate/(end-begin);
}
void pitch() {
    constexpr unsigned rate=48000,frames=rate*2,channels=2,block=512;
    std::vector<float> source(frames*channels);
    for(unsigned i=0;i<frames;++i) {source[i*2]=0.3f*std::sin(2*std::numbers::pi*440*i/rate);source[i*2+1]=0.3f*std::sin(2*std::numbers::pi*330*i/rate);}
    for(float octaves:{-2.f,-1.f,-.5f,0.f,.5f,1.f,2.f}) {
    pdg::SoundPitchProcessor processor;processor.prepare(channels,rate);processor.setPitch(octaves);
    const auto lookahead=processor.lookaheadFrames();std::vector<float> pre(lookahead*channels);
    std::copy_n(source.data(),pre.size(),pre.data());processor.prime(pre.data(),lookahead);
    std::vector<float> output(frames*channels),input(block*channels);
    unsigned cursor=lookahead;
    for(unsigned out=0;out<frames;out+=block) {
        unsigned count=std::min(block,frames-out);std::fill(input.begin(),input.end(),0);
        const unsigned available=cursor<frames?std::min(count,frames-cursor):0;
        if(available)std::copy_n(source.data()+cursor*channels,available*channels,input.data());
        processor.process(input.data(),output.data()+out*channels,count);cursor+=count;
    }
    expect(output.size()==source.size(),"pitch output preserves the exact two-second frame count");
    expect(std::abs(frequency(output,rate,0,channels)-440*std::exp2(octaves))<25,"pitch matrix preserves the expected left-channel frequency");
    expect(std::abs(frequency(output,rate,1,channels)-330*std::exp2(octaves))<25,"pitch matrix keeps distinct right-channel audio");
    for(float sample:output)if(!std::isfinite(sample))throw std::runtime_error("pitch produced nonfinite PCM");
    expect(processor.latencySeconds()>0 && processor.latencySeconds()<0.5,"processor reports finite bounded algorithmic latency");
    std::vector<float> tail(512*channels);processor.flush(tail.data(),512);
    bool rejected=false;try{processor.setPitch(std::numeric_limits<float>::quiet_NaN());}catch(const std::out_of_range&){rejected=true;}
    expect(rejected,"nonfinite pitch rejects");
    }
}
void playbackRates() {
    constexpr unsigned rate=48000,frames=rate*2;
    auto pcm=std::make_shared<pdg::PcmSoundData>();pcm->sampleRate=rate;pcm->channels=2;pcm->samples.resize(frames*2);
    for(unsigned f=0;f<frames;++f){pcm->samples[f*2]=.3f*std::sin(2*std::numbers::pi*440*f/rate);pcm->samples[f*2+1]=.3f*std::sin(2*std::numbers::pi*330*f/rate);}
    for(float speed:{.5f,.75f,1.f,1.5f,2.f})for(float pitch:{-.5f,0.f,.5f}) {
        pdg::SoundPcmStream stream(pdg::SoundDecoder::openPcm(pcm));stream.setPlaybackRate(speed);stream.select(0,-1,false);stream.setPitch(pitch);
        std::vector<float> result;float block[1024*2];
        while(auto count=stream.read(block,1024))result.insert(result.end(),block,block+count*2);
        expect(result.size()/2==size_t(std::ceil(frames/double(speed))),"rate changes exact output duration independently of source extent");
        expect(stream.finished() && std::abs(stream.positionSeconds()-2)<1e-9,"rate completion lands at original-media EOF");
        expect(std::abs(frequency(result,rate,0,2)-440*std::exp2(pitch))<25,"rate/pitch matrix preserves independent left-channel pitch");
        expect(std::abs(frequency(result,rate,1,2)-330*std::exp2(pitch))<25,"rate/pitch matrix preserves independent right-channel pitch");
    }
    pdg::SoundPcmStream stream(pdg::SoundDecoder::openPcm(pcm));float block[2048]{};
    for(int n=0;n<24;++n)expect(stream.read(block,1000)==1000,"neutral segment emits device frames");
    stream.setPlaybackRate(2);size_t remaining=0;while(auto count=stream.read(block,1024))remaining+=count;
    expect(remaining==36000,"live rate edit applies only to remaining original media");
    stream.setPlaybackRate(.5f);stream.select(.5,1,false);expect(stream.seek(.75),"rate seek uses original seconds");
    size_t count=0;while(auto n=stream.read(block,1024))count+=n;
    expect(count==72000 && std::abs(stream.positionSeconds()-1.5)<1e-9,"rate seek retains selected source interval and exact remaining duration");
    stream.select(.5,.25,true);stream.setPlaybackRate(2);stream.read(block,1000);
    expect(std::abs(stream.positionSeconds()-(.5+2000.0/rate))<1e-9,"loop media cursor advances at the configured rate");
    for(float speed:{1.f/16,16.f}){stream.setPlaybackRate(speed);stream.select(0,.01,false);size_t total=0;while(auto n=stream.read(block,1024))total+=n;expect(total==size_t(std::ceil(480/double(speed))),"portable rate endpoints retain bounded frame accounting");}
    for(float speed:{0.f,-1.f,17.f,std::numeric_limits<float>::infinity(),std::numeric_limits<float>::quiet_NaN()}) {
        bool rejected=false;try{stream.setPlaybackRate(speed);}catch(const std::out_of_range&){rejected=true;}expect(rejected,"invalid or unsupported playback rate rejects");
    }
}
void intervals() {
    auto storage=std::make_shared<const std::vector<uint8_t>>(wav());
    pdg::SoundPcmStream stream(pdg::SoundDecoder::openMemory(storage));
    float output[32]{};
    stream.select(0,1.0/8000,false);
    expect(stream.read(output,32)==1 && stream.finished(),"processed interval emits exactly one selected frame");
    expect(stream.read(output,32)==0,"processed EOF waits for device drain without extra media frames");
    stream.select(0,0,true);expect(stream.read(output,32)==0,"empty looping range is silent");
    stream.select(0,2.0/8000,true);stream.setPitch(1);
    expect(stream.read(output,31)==31 && !stream.finished(),"loop crosses short selected boundaries without ending");
    expect(std::abs(stream.positionSeconds()-1.0/8000)<1e-10,"loop output cursor follows source interval at neutral rate");
    expect(stream.seek(0) && stream.read(output,32)==32,"processed seek resets pitch lookahead and loop cursor");
    stream.useNativePitch(true);stream.select(0,2.0/8000,false);
    expect(stream.read(output,32)==2 && output[0]==-1 && output[1]>.9999f,"native pitch routing preserves exact source PCM without lookahead loss");
    expect(stream.latencySeconds()==0,"native processing adds no shared DSP latency");
    stream.useNativePitch(false);stream.select(0,2.0/8000,true);
    expect(stream.read(output,32)==32,"native routing can fall back to shared processing");
}
}
int main() { try {wave();pitch();playbackRates();intervals();std::cout<<"Sound PCM/pitch: "<<checks<<" checks passed\n";return 0;}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;} }
