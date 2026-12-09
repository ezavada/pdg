#include "sound-pcm.h"
#include "signalsmith-stretch/signalsmith-stretch.h"
#include <array>
#include <cmath>
#include <stdexcept>
#include <algorithm>
namespace pdg {
struct SoundPitchProcessor::Impl {
    signalsmith::stretch::SignalsmithStretch<float> stretch{0};
    unsigned channels=0,rate=0;
    std::array<std::vector<float>,2> input,output;
    std::array<float*,2> inputPointers{},outputPointers{};
    size_t capacity=0;
    void resize(size_t frames) {
        if (frames>capacity) throw std::length_error("pitch processing block exceeds prepared capacity");
    }
    void deinterleave(const float* pcm,size_t frames) {
        resize(frames);
        for (unsigned c=0;c<channels;++c) for (size_t f=0;f<frames;++f) input[c][f]=pcm[f*channels+c];
    }
    void interleave(float* pcm,size_t frames) {
        for (unsigned c=0;c<channels;++c) for (size_t f=0;f<frames;++f) pcm[f*channels+c]=output[c][f];
    }
};
SoundPitchProcessor::SoundPitchProcessor() : mImpl(std::make_unique<Impl>()) {}
SoundPitchProcessor::~SoundPitchProcessor()=default;
void SoundPitchProcessor::prepare(unsigned channels,unsigned rate) {
    if ((channels!=1 && channels!=2) || rate<8000 || rate>192000) throw std::invalid_argument("unsupported pitch channel count/sample rate");
    auto& s=*mImpl;s.channels=channels;s.rate=rate;s.stretch.presetDefault(channels,rate);
    s.capacity=std::max<size_t>(8192,s.stretch.outputSeekLength(16));
    for (unsigned c=0;c<channels;++c) {s.input[c].resize(s.capacity);s.output[c].resize(s.capacity);s.inputPointers[c]=s.input[c].data();s.outputPointers[c]=s.output[c].data();}
}
void SoundPitchProcessor::setPitch(float octaves) {
    if (!std::isfinite(octaves) || std::abs(octaves)>2) throw std::out_of_range("supported pitch range is [-2, 2] octaves");
    mImpl->stretch.setTransposeFactor(std::exp2(octaves));
}
unsigned SoundPitchProcessor::lookaheadFrames(float rate) const { return mImpl->stretch.outputSeekLength(rate); }
double SoundPitchProcessor::latencySeconds() const { return mImpl->rate?double(mImpl->stretch.inputLatency()+mImpl->stretch.outputLatency())/mImpl->rate:0; }
void SoundPitchProcessor::prime(const float* pcm,size_t frames,float rate) { auto& s=*mImpl;if (!s.channels || frames!=lookaheadFrames(rate)) throw std::invalid_argument("pitch seek requires configured lookahead frames");s.deinterleave(pcm,frames);s.stretch.outputSeek(s.inputPointers.data(),static_cast<int>(frames)); }
void SoundPitchProcessor::process(const float* in,float* out,size_t frames) {process(in,frames,out,frames);}
void SoundPitchProcessor::process(const float* in,size_t inputFrames,float* out,size_t outputFrames) {
    auto& s=*mImpl;if (!s.channels) throw std::logic_error("pitch processor is unprepared");
    s.resize(outputFrames);s.deinterleave(in,inputFrames);
    s.stretch.process(s.inputPointers.data(),static_cast<int>(inputFrames),s.outputPointers.data(),static_cast<int>(outputFrames));
    s.interleave(out,outputFrames);
}
void SoundPitchProcessor::flush(float* out,size_t frames) { auto& s=*mImpl;s.resize(frames);s.stretch.flush(s.outputPointers.data(),static_cast<int>(frames));s.interleave(out,frames); }
}
