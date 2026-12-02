#ifndef PDG_SOUND_OUTPUT_INTERNAL_H_INCLUDED
#define PDG_SOUND_OUTPUT_INTERNAL_H_INCLUDED
#include <memory>
#include <cstddef>
#include <stdexcept>
namespace pdg {
/** Bounded stereo PCM device queue. Device callbacks recycle buffers only;
 * decode, pitch processing and notifications run on the engine thread.
 */
class SoundOutputQueue {
public:
    virtual ~SoundOutputQueue()=default;
    virtual bool canEnqueue() const=0;
    virtual void enqueue(const float* stereo,size_t frames)=0;
    virtual void start()=0;
    virtual void pause()=0;
    virtual void resume()=0;
    virtual void finish()=0;
    virtual bool drained() const=0;
    virtual double consumedSeconds() const=0;
    virtual bool supportsNativePitch() const {return false;}
    virtual void setNativePitch(float) {throw std::logic_error("native output pitch is unavailable");}
    static std::unique_ptr<SoundOutputQueue> create(unsigned sampleRate);
#ifdef PDG_USE_OPENAL
    static std::unique_ptr<SoundOutputQueue> createLoopback(unsigned sampleRate);
    virtual void renderLoopback(float*,size_t) {throw std::logic_error("output is not a loopback device");}
#endif
    static constexpr size_t blockFrames=1024,bufferCount=4;
};
}
#endif
