#include "pdg_project.h"
#ifndef PDG_NO_SOUND
#include "sound-output.h"
#include <stdexcept>
#include <array>
#include <atomic>
#include <cstring>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <deque>
#include <vector>
#ifdef __APPLE__
#include <AudioToolbox/AudioToolbox.h>
namespace pdg {
namespace {
void checked(OSStatus status,const char* action) {if(status)throw std::runtime_error(action);}
class AppleQueue {
    static constexpr size_t blockFrames=SoundOutputQueue::blockFrames,bufferCount=SoundOutputQueue::bufferCount;
    struct Buffer {AudioQueueBufferRef ref=nullptr;std::atomic<bool> free{true};};
    AudioQueueRef queue=nullptr;
    std::array<Buffer,bufferCount> buffers;
    std::atomic<bool> ending{false},done{false};
    bool started=false;
    bool nativePitch=false;
    unsigned rate;
    static void recycled(void* context,AudioQueueRef,AudioQueueBufferRef buffer) {
        auto& self=*static_cast<AppleQueue*>(context);
        for (auto& b:self.buffers) if (b.ref==buffer) {b.free.store(true,std::memory_order_release);break;}
    }
    static void runningChanged(void* context,AudioQueueRef queue,AudioQueuePropertyID) {
        auto& self=*static_cast<AppleQueue*>(context);UInt32 running=1,size=sizeof(running);
        if (self.ending.load() && !AudioQueueGetProperty(queue,kAudioQueueProperty_IsRunning,&running,&size) && !running) self.done.store(true);
    }
public:
    explicit AppleQueue(unsigned sampleRate):rate(sampleRate) {
        AudioStreamBasicDescription format{};format.mSampleRate=rate;format.mFormatID=kAudioFormatLinearPCM;
        format.mFormatFlags=kAudioFormatFlagIsFloat|kAudioFormatFlagIsPacked|kAudioFormatFlagsNativeEndian;
        format.mChannelsPerFrame=2;format.mBitsPerChannel=32;format.mFramesPerPacket=1;
        format.mBytesPerFrame=format.mBytesPerPacket=2*sizeof(float);
        checked(AudioQueueNewOutput(&format,recycled,this,nullptr,nullptr,0,&queue),"cannot create PCM audio queue");
        try {
            checked(AudioQueueAddPropertyListener(queue,kAudioQueueProperty_IsRunning,runningChanged,this),"cannot watch PCM queue drain");
            UInt32 enabled=1,bypass=0,algorithm=kAudioQueueTimePitchAlgorithm_Spectral;
            nativePitch=!AudioQueueSetProperty(queue,kAudioQueueProperty_EnableTimePitch,&enabled,sizeof(enabled));
            if(nativePitch)nativePitch=!AudioQueueSetProperty(queue,kAudioQueueProperty_TimePitchAlgorithm,&algorithm,sizeof(algorithm))
                && !AudioQueueSetProperty(queue,kAudioQueueProperty_TimePitchBypass,&bypass,sizeof(bypass));
            if(!nativePitch){enabled=0;AudioQueueSetProperty(queue,kAudioQueueProperty_EnableTimePitch,&enabled,sizeof(enabled));}
            for(auto& b:buffers) checked(AudioQueueAllocateBuffer(queue,blockFrames*2*sizeof(float),&b.ref),"cannot allocate PCM queue buffer");
        } catch (...) {AudioQueueDispose(queue,true);queue=nullptr;throw;}
    }
    ~AppleQueue() {if(queue)AudioQueueDispose(queue,true);}
    bool reusable() const {return done.load();}
    bool supportsNativePitch() const {return nativePitch;}
    void setNativePitch(float octaves){checked(AudioQueueSetParameter(queue,kAudioQueueParam_Pitch,octaves*1200),"native audio pitch failed");}
    void reset(){checked(AudioQueueReset(queue),"PCM queue reset failed");for(auto& buffer:buffers)buffer.free.store(true);ending.store(false);done.store(false);started=false;}
    bool canEnqueue() const {for (const auto& b:buffers)if(b.free.load(std::memory_order_acquire))return !ending.load();return false;}
    void enqueue(const float* pcm,size_t frames) {
        if (!frames || frames>blockFrames || ending.load())throw std::invalid_argument("invalid PCM output block");
        for(auto& b:buffers)if(b.free.load(std::memory_order_acquire)) {
            std::memcpy(b.ref->mAudioData,pcm,frames*2*sizeof(float));b.ref->mAudioDataByteSize=frames*2*sizeof(float);
            b.free.store(false,std::memory_order_release);
            const auto status=AudioQueueEnqueueBuffer(queue,b.ref,0,nullptr);
            if(status)b.free.store(true);checked(status,"PCM queue enqueue failed");
            if(started){UInt32 running=0,size=sizeof(running);checked(AudioQueueGetProperty(queue,kAudioQueueProperty_IsRunning,&running,&size),"PCM queue state failed");if(!running)checked(AudioQueueStart(queue,nullptr),"PCM underrun recovery failed");}
            return;
        }
        throw std::logic_error("PCM queue is full");
    }
    void start() {checked(AudioQueueStart(queue,nullptr),"PCM queue start failed");started=true;}
    void pause() {checked(AudioQueuePause(queue),"PCM queue pause failed");}
    void resume() {checked(AudioQueueStart(queue,nullptr),"PCM queue resume failed");}
    void finish() {ending.store(true);if(started)checked(AudioQueueStop(queue,false),"PCM queue drain failed");}
    bool drained() const {return done.load();}
    double consumedSeconds() const {AudioTimeStamp timestamp{};Boolean discontinuity=false;
        return !AudioQueueGetCurrentTime(queue,nullptr,&timestamp,&discontinuity) && (timestamp.mFlags&kAudioTimeStampSampleTimeValid)?timestamp.mSampleTime/rate:0;}
};
// AudioQueueDispose(true) can wait hundreds of milliseconds. Keep callback state
// alive on a bounded cleanup pool; reuse drained queues on the engine thread.
class QueuePool {
    struct Cached {unsigned rate;std::unique_ptr<AppleQueue> queue;};
    std::vector<Cached> cached;
    std::deque<std::unique_ptr<AppleQueue>> retiring;
    std::mutex mutex;std::condition_variable ready,room;
    std::array<std::thread,8> workers;
    bool closing=false;
public:
    QueuePool(){for(auto& worker:workers)worker=std::thread([this]{
        for(;;){std::unique_ptr<AppleQueue> queue;{
            std::unique_lock lock(mutex);ready.wait(lock,[this]{return closing || !retiring.empty();});
            if(retiring.empty())return;queue=std::move(retiring.front());retiring.pop_front();room.notify_one();
        }queue.reset();}
    });}
    ~QueuePool(){for(auto& entry:cached)retire(std::move(entry.queue));cached.clear();{
        std::lock_guard lock(mutex);closing=true;
    }ready.notify_all();for(auto& worker:workers)worker.join();}
    void retire(std::unique_ptr<AppleQueue> queue){std::unique_lock lock(mutex);room.wait(lock,[this]{return retiring.size()<64;});retiring.push_back(std::move(queue));ready.notify_one();}
    std::unique_ptr<AppleQueue> acquire(unsigned rate){
        for(auto i=cached.begin();i!=cached.end();++i)if(i->rate==rate){auto queue=std::move(i->queue);cached.erase(i);queue->reset();return queue;}
        return std::make_unique<AppleQueue>(rate);
    }
    void release(unsigned rate,std::unique_ptr<AppleQueue> queue){if(queue->reusable() && cached.size()<64)cached.push_back({rate,std::move(queue)});else retire(std::move(queue));}
};
QueuePool& queuePool(){static QueuePool pool;return pool;}
class AppleOutput final:public SoundOutputQueue {
    unsigned rate;std::unique_ptr<AppleQueue> queue;
public:
    explicit AppleOutput(unsigned sampleRate):rate(sampleRate),queue(queuePool().acquire(rate)){}
    ~AppleOutput() override {queuePool().release(rate,std::move(queue));}
    bool canEnqueue() const override {return queue->canEnqueue();}
    void enqueue(const float* pcm,size_t frames) override {queue->enqueue(pcm,frames);}
    void start() override {queue->start();}
    void pause() override {queue->pause();}
    void resume() override {queue->resume();}
    void finish() override {queue->finish();}
    bool drained() const override {return queue->drained();}
    double consumedSeconds() const override {return queue->consumedSeconds();}
    bool supportsNativePitch() const override {return queue->supportsNativePitch();}
    void setNativePitch(float octaves) override {queue->setNativePitch(octaves);}
};
}
std::unique_ptr<SoundOutputQueue> SoundOutputQueue::create(unsigned rate) {return std::make_unique<AppleOutput>(rate);}
}
#elif !defined(PDG_USE_OPENAL) && !defined(_WIN32)
namespace pdg {std::unique_ptr<SoundOutputQueue> SoundOutputQueue::create(unsigned) {throw std::runtime_error("PCM device output is unavailable on this build");}}
#endif
#endif
