#include "sound-pcm.h"
#include <array>
#include <cmath>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#ifdef _WIN32
#include <objbase.h>
struct ComRuntime {
    ComRuntime(){if(FAILED(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED)))throw std::runtime_error("COM initialization failed");}
    ~ComRuntime(){CoUninitialize();}
};
#endif
using namespace pdg;
void verify(std::unique_ptr<SoundDecoder> decoder) {
    if(decoder->channels!=1 || decoder->sampleRate!=48000 || decoder->frameCount<4800)throw std::runtime_error("codec metadata mismatch");
    std::array<float,1024> samples{};size_t total=0;double energy=0;
    while(auto count=decoder->read(samples.data(),samples.size())){total+=count;for(size_t n=0;n<count;++n){if(!std::isfinite(samples[n]))throw std::runtime_error("nonfinite decoded sample");energy+=samples[n]*samples[n];}}
    if(total<4800 || energy<1)throw std::runtime_error("codec did not decode audible PCM");
    if(!decoder->seek(2400) || decoder->read(samples.data(),samples.size())!=samples.size())throw std::runtime_error("compressed seek failed");
    SoundPcmStream selected(std::move(decoder));selected.select(.05,.05,true);selected.setPitch(.5);
    if(selected.read(samples.data(),samples.size())!=samples.size())throw std::runtime_error("compressed selected loop failed");
}
int main(int argc,char** argv){try{
#ifdef _WIN32
    ComRuntime com;
#endif
    if(argc<2)throw std::runtime_error("codec test requires fixture paths");
    for(int n=1;n<argc;++n){
        verify(SoundDecoder::openFile(argv[n]));
        SoundPcmStream complete(SoundDecoder::openFile(argv[n]));std::array<float,1024> block{};size_t total=0;
        while(auto count=complete.read(block.data(),block.size()))total+=count;
        if(total!=uint64_t(std::llround(complete.durationSeconds()*complete.sampleRate())))throw std::runtime_error("compressed full playback duration mismatch");
        std::ifstream input(argv[n],std::ios::binary);auto bytes=std::make_shared<const std::vector<uint8_t>>(std::istreambuf_iterator<char>(input),std::istreambuf_iterator<char>());
        verify(SoundDecoder::openMemory(bytes));std::cout<<"Decoded/seek/loop file and memory: "<<argv[n]<<'\n';
    }return 0;
}catch(const std::exception& error){std::cerr<<error.what()<<'\n';return 1;}}
