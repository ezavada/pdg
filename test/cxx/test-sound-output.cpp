#include "sound-output.h"
#include <array>
#include <cmath>
#include <iostream>
#include <stdexcept>
using namespace pdg;
void expect(bool condition,const char* message){if(!condition)throw std::runtime_error(message);}
int main(){try{
    auto queue=SoundOutputQueue::createLoopback(48000);
    std::array<float,1024*2> pcm{},rendered{};
    for(size_t f=0;f<1024;++f){pcm[f*2]=.5*std::sin(2*3.141592653589793*440*f/48000);pcm[f*2+1]=0;}
    for(unsigned n=0;n<4;++n){expect(queue->canEnqueue(),"initial queue capacity");queue->enqueue(pcm.data(),1024);}
    expect(!queue->canEnqueue(),"bounded output queue rejects extra blocks");queue->start();
    queue->renderLoopback(rendered.data(),1024);expect(queue->canEnqueue(),"consumed buffer can be recycled");
    double left=0,right=0;for(size_t f=0;f<1024;++f){left+=rendered[f*2]*rendered[f*2];right+=rendered[f*2+1]*rendered[f*2+1];}
    expect(left>10 && right<.00001,"software stereo separation survives device output");
    const auto before=queue->consumedSeconds();queue->pause();queue->renderLoopback(rendered.data(),1024);
    expect(std::abs(queue->consumedSeconds()-before)<1e-6,"device pause freezes the cursor");
    queue->resume();queue->finish();for(unsigned n=0;n<5;++n)queue->renderLoopback(rendered.data(),1024);
    expect(queue->drained(),"completion waits for all queued output");expect(std::abs(queue->consumedSeconds()-4096./48000)<1e-6,"cursor counts rendered source frames");
    // Destroying one queue must leave a second context usable.
    auto another=SoundOutputQueue::createLoopback(48000);another->enqueue(pcm.data(),1024);queue.reset();another->start();another->finish();another->renderLoopback(rendered.data(),2048/2);expect(another->drained(),"independent output ownership");
    std::cout<<"OpenAL loopback checks passed\n";return 0;
}catch(const std::exception& error){std::cerr<<error.what()<<'\n';return 1;}}
