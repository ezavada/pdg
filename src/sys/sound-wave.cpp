#include "sound-pcm.h"
#include <stdexcept>
#include <cstring>
#include <algorithm>
#include <limits>
namespace pdg {
namespace {
uint16_t u16(const uint8_t* p) { return uint16_t(p[0]) | uint16_t(p[1])<<8; }
uint32_t u32(const uint8_t* p) { return uint32_t(p[0]) | uint32_t(p[1])<<8 | uint32_t(p[2])<<16 | uint32_t(p[3])<<24; }
}
PcmSoundData decodePcmWave(const void* data,size_t length,size_t limit) {
    if (!data || length<12) throw std::invalid_argument("truncated WAV header");
    const auto* bytes=static_cast<const uint8_t*>(data);
    if (std::memcmp(bytes,"RIFF",4) || std::memcmp(bytes+8,"WAVE",4)) throw std::invalid_argument("expected little-endian RIFF/WAVE");
    const uint64_t extent=uint64_t(u32(bytes+4))+8;
    if (extent<12 || extent>length) throw std::invalid_argument("invalid WAV container bounds");
    const uint8_t* format=nullptr; size_t formatLength=0;
    const uint8_t* pcm=nullptr; size_t pcmLength=0;
    for (size_t cursor=12;cursor<extent;) {
        if (extent-cursor<8) throw std::invalid_argument("truncated WAV chunk header");
        const size_t size=u32(bytes+cursor+4),begin=cursor+8;
        if (size>extent-begin) throw std::invalid_argument("WAV chunk exceeds container");
        if (!std::memcmp(bytes+cursor,"fmt ",4)) { if (format) throw std::invalid_argument("duplicate WAV format"); format=bytes+begin;formatLength=size; }
        if (!std::memcmp(bytes+cursor,"data",4)) { if (pcm) throw std::invalid_argument("duplicate WAV data"); pcm=bytes+begin;pcmLength=size; }
        cursor=begin+size;
        if (size&1) { if (cursor>=extent) throw std::invalid_argument("missing WAV chunk padding"); ++cursor; }
    }
    if (!format || formatLength<16 || !pcm) throw std::invalid_argument("missing WAV format/data");
    const unsigned channels=u16(format+2),rate=u32(format+4),bits=u16(format+14),alignment=u16(format+12);
    if (u16(format)!=1 || (channels!=1 && channels!=2) || !rate || (bits!=8 && bits!=16)) throw std::invalid_argument("WAV fixture requires mono/stereo 8/16-bit PCM");
    if (alignment!=channels*(bits/8) || uint64_t(rate)*alignment!=u32(format+8) || pcmLength%alignment) throw std::invalid_argument("inconsistent or truncated WAV frames");
    const size_t count=pcmLength/(bits/8);
    if (count>limit/sizeof(float) || count>std::vector<float>().max_size()) throw std::length_error("decoded WAV exceeds byte limit");
    PcmSoundData result;result.channels=channels;result.sampleRate=rate;result.samples.resize(count);
    for (size_t i=0;i<count;++i) {
        if (bits==8) result.samples[i]=(int(pcm[i])-128)/128.0f;
        else { const unsigned value=u16(pcm+2*i);const int sample=value>=32768?int(value)-65536:int(value);result.samples[i]=sample/32768.0f; }
    }
    return result;
}
}
