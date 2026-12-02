#ifndef PDG_SOUND_PCM_INTERNAL_H_INCLUDED
#define PDG_SOUND_PCM_INTERNAL_H_INCLUDED
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include <cstddef>
namespace pdg {
struct PcmSoundData {
    unsigned sampleRate=0,channels=0;
    std::vector<float> samples; // interleaved source frames
    uint64_t frames() const { return channels?samples.size()/channels:0; }
};
PcmSoundData decodePcmWave(const void* data,size_t length,size_t byteLimit=64*1024*1024);
/** Incremental PCM input. Each voice has an independent decoder/cursor.
 * Implementations allocate only at open/seek, never in a device callback.
 */
class SoundDecoder {
public:
    virtual ~SoundDecoder()=default;
    unsigned sampleRate=0,channels=0;
    uint64_t frameCount=0;
    virtual size_t read(float* interleaved,size_t frames)=0;
    virtual bool seek(uint64_t frame)=0;
    // Container duration may include codec discard/priming samples at the tail.
    virtual bool permitsCodecTailPadding() const {return false;}
    static std::unique_ptr<SoundDecoder> openFile(const std::string& filename);
    static std::unique_ptr<SoundDecoder> openMemory(std::shared_ptr<const std::vector<uint8_t>> encoded);
    static std::unique_ptr<SoundDecoder> openPcm(std::shared_ptr<const PcmSoundData> pcm);
};
/** Fixed-rate pitch processing. The media cursor and output duration are unchanged. */
class SoundPitchProcessor {
public:
    SoundPitchProcessor();
    ~SoundPitchProcessor();
    SoundPitchProcessor(const SoundPitchProcessor&)=delete;
    void prepare(unsigned channels,unsigned sampleRate);
    void setPitch(float octaves);
    unsigned lookaheadFrames(float playbackRate=1) const;
    double latencySeconds() const;
    // Supply lookaheadFrames() of PCM before process() after reset/seek.
    void prime(const float* input,size_t frames,float playbackRate=1);
    void process(const float* input,float* output,size_t frames);
    void process(const float* input,size_t inputFrames,float* output,size_t outputFrames);
    void flush(float* output,size_t frames);
private:
    struct Impl;
    std::unique_ptr<Impl> mImpl;
};
/** Bounded decode/process pipeline; device queues own the returned frames.
 * One decoder/cursor/processor per voice. Ranges and loops use source frames,
 * while output cursors count device frames. Playback rate changes source-frame
 * consumption independently of octave pitch; media positions remain source seconds.
 */
class SoundPcmStream {
public:
    explicit SoundPcmStream(std::unique_ptr<SoundDecoder> decoder);
    void select(double fromSeconds,double lengthSeconds,bool looping);
    void useNativePitch(bool enabled);
    void setPitch(float octaves);
    void setPlaybackRate(float rate);
    float playbackRate() const {return mPlaybackRate;}
    double elapsedMediaSeconds() const {return mMediaFrames/sampleRate();}
    void setLooping(bool looping);
    double selectedDurationSeconds() const {return double(mEnd-mBegin)/sampleRate();}
    size_t read(float* interleaved,size_t frames);
    bool seek(double seconds);
    unsigned channels() const {return mDecoder->channels;}
    unsigned sampleRate() const {return mDecoder->sampleRate;}
    double durationSeconds() const {return double(mDecoder->frameCount)/sampleRate();}
    double positionSeconds() const;
    double latencySeconds() const {return mNativePitch?0:mPitch.latencySeconds();}
    bool finished() const {return !mLooping && mMediaFrames>=mEnd-mBegin;}
private:
    void reset(uint64_t frame);
    void input(float* output,size_t frames);
    std::unique_ptr<SoundDecoder> mDecoder;
    SoundPitchProcessor mPitch;
    std::vector<float> mInput,mLookahead;
    uint64_t mBegin=0,mEnd=0,mInputFrame=0,mOutputFrames=0;
    bool mLooping=false;
    bool mNativePitch=false;
    float mOctaves=0,mPlaybackRate=1;
    double mMediaFrames=0,mInputFraction=0;
};
}
#endif
