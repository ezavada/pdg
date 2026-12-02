#include "sound-pcm.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace pdg {
SoundPcmStream::SoundPcmStream(std::unique_ptr<SoundDecoder> decoder):mDecoder(std::move(decoder)) {
    if (!mDecoder || !mDecoder->sampleRate || !mDecoder->channels) throw std::invalid_argument("invalid PCM decoder");
    mInput.resize(8192*channels());
    select(0,-1,false);
}
void SoundPcmStream::select(double from,double length,bool looping) {
    if (!std::isfinite(from) || from<0 || !std::isfinite(length) || (length<0 && length!=-1)) throw std::invalid_argument("invalid PCM media interval");
    const double duration=durationSeconds();
    mBegin=uint64_t(std::min(from,duration)*sampleRate());
    mEnd=length==-1?mDecoder->frameCount:uint64_t(std::min(duration,std::min(from,duration)+length)*sampleRate());
    mEnd=std::max(mBegin,mEnd);mLooping=looping && mEnd>mBegin;
    reset(mBegin);
}
void SoundPcmStream::reset(uint64_t frame) {
    if (!mDecoder->seek(frame)) throw std::runtime_error("PCM decoder seek failed");
    mInputFrame=frame;mOutputFrames=0;mMediaFrames=double(frame-mBegin);mInputFraction=0;
    if(mNativePitch)return;
    mPitch.prepare(channels(),sampleRate());mPitch.setPitch(mOctaves);
    const auto lookahead=mPitch.lookaheadFrames(mPlaybackRate);
    mLookahead.resize(lookahead*channels());
    input(mLookahead.data(),lookahead);
    mPitch.prime(mLookahead.data(),lookahead,mPlaybackRate);
}
void SoundPcmStream::useNativePitch(bool enabled) {if(enabled==mNativePitch)return;const auto frame=mBegin+uint64_t(mMediaFrames);mNativePitch=enabled;reset(std::min(frame,mEnd));}
void SoundPcmStream::setPitch(float octaves) {if(!std::isfinite(octaves) || std::abs(octaves)>2)throw std::out_of_range("pitch outside [-2,2] octaves");if(!mNativePitch)mPitch.setPitch(octaves);mOctaves=octaves;}
void SoundPcmStream::setPlaybackRate(float rate) {
    if(!std::isfinite(rate) || rate<1.f/16 || rate>16)throw std::out_of_range("playback rate outside [1/16,16]");
    if(mNativePitch && rate!=1)throw std::logic_error("variable playback rate requires shared PCM processing");
    mPlaybackRate=rate;
}
void SoundPcmStream::setLooping(bool looping){
    if(looping==mLooping || mEnd==mBegin)return;
    const auto position=positionSeconds();mLooping=looping;reset(std::min(mEnd,uint64_t(position*sampleRate())));
}
void SoundPcmStream::input(float* output,size_t frames) {
    std::fill_n(output,frames*channels(),0.0f);
    size_t count=0;
    while (count<frames) {
        if (mInputFrame>=mEnd) {
            if (!mLooping) break;
            if (!mDecoder->seek(mBegin)) throw std::runtime_error("PCM loop seek failed");
            mInputFrame=mBegin;
        }
        size_t requested=std::min<uint64_t>(frames-count,mEnd-mInputFrame);
        size_t received=mDecoder->read(output+count*channels(),requested);
        if(!received && mDecoder->permitsCodecTailPadding() && mDecoder->frameCount-mInputFrame<=sampleRate()){
            // Keep the container timeline when a decoder discards codec padding.
            // PCM is already zeroed. Larger discrepancies remain corrupt-input errors.
            count+=requested;mInputFrame+=requested;continue;
        }
        if (!received || received>requested) throw std::runtime_error("PCM resource ended before declared media extent");
        count+=received;mInputFrame+=received;
    }
}
size_t SoundPcmStream::read(float* output,size_t frames) {
    if (!output && frames) throw std::invalid_argument("null PCM output");
    if (!mLooping) frames=std::min<size_t>(frames,mMediaFrames>=mEnd-mBegin?0:size_t(std::ceil((mEnd-mBegin-mMediaFrames)/mPlaybackRate)));
    size_t count=0;
    while (count<frames) {
        const size_t block=std::min<size_t>(512,frames-count);
        const double requested=mInputFraction+block*double(mPlaybackRate);
        const size_t inputFrames=size_t(std::floor(requested));mInputFraction=requested-inputFrames;
        input(mInput.data(),inputFrames);
        if(mNativePitch)std::copy_n(mInput.data(),block*channels(),output+count*channels());
        else mPitch.process(mInput.data(),inputFrames,output+count*channels(),block);
        count+=block;mOutputFrames+=block;mMediaFrames+=block*double(mPlaybackRate);
        if(!mLooping)mMediaFrames=std::min(mMediaFrames,double(mEnd-mBegin));
    }
    return count;
}
bool SoundPcmStream::seek(double seconds) {
    if (!std::isfinite(seconds) || seconds<0) throw std::invalid_argument("invalid PCM seek");
    const uint64_t frame=uint64_t(std::min(seconds,durationSeconds())*sampleRate());
    if (frame<mBegin || frame>mEnd) return false;
    reset(frame);return true;
}
double SoundPcmStream::positionSeconds() const {
    const uint64_t length=mEnd-mBegin;
    return (mBegin+(mLooping && length?std::fmod(mMediaFrames,double(length)):mMediaFrames))/sampleRate();
}
}
