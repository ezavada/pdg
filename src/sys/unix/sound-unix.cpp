#include "pdg_project.h"
#ifndef PDG_NO_SOUND
#include "pdg/sys/sound.h"
#include "pdg/sys/soundgroup.h"
#include "sound-portable.h"
#include "pdg-lib.h"
namespace pdg {
MemStats gSoundStats;
namespace {
class UnixSoundManager final:public SoundManager {
public:
    void setVolume(float volume) override {getMasterGroup()->setVolume(volume);}
    void setMute(bool mute) override {getMasterGroup()->setMute(mute);}
    void stopAllSounds() override {stopGroup(getMasterGroup());}
    void idle() override {advanceAudio();}
    bool isShuttingDown() const override {return pdg_LibIsQuitting();}
};
}
SoundManager* SoundManager::createSingletonInstance(){return new UnixSoundManager();}
Sound* Sound::createSoundFromFile(const char* path){if(!path)return nullptr;try{return createPcmSoundFromFile(SoundManager::getSingletonInstance(),path);}catch(const std::exception&){return nullptr;}}
Sound* Sound::createSoundFromData(const char* name,char* data,long size){
    if(!name || !data || size<=0 || size>256*1024*1024)return nullptr;
    const std::string filename(name);if(filename.ends_with(".ref")){std::string path(data,size);while(!path.empty() && !path.back())path.pop_back();return createSoundFromFile(path.c_str());}
    try{auto* sound=createPcmSoundFromData(SoundManager::getSingletonInstance(),std::make_shared<const std::vector<uint8_t>>(data,data+size));sound->setResourceKey(filename);return sound;}catch(const std::exception&){return nullptr;}
}
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
Sound* Sound::createEmptySoundForIntrospection(){return createPcmSoundFromFile(SoundManager::getSingletonInstance(),"");}
#endif

}
#endif
