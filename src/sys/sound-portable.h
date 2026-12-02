#ifndef PDG_SOUND_PORTABLE_INTERNAL_H_INCLUDED
#define PDG_SOUND_PORTABLE_INTERNAL_H_INCLUDED
#include "pdg/sys/sound.h"
#ifndef PDG_NO_SOUND
namespace pdg {
Sound* createPcmSoundFromFile(SoundManager*,const std::string& path,Sound* origin=nullptr);
Sound* createPcmSoundFromData(SoundManager*,std::shared_ptr<const std::vector<uint8_t>>,Sound* origin=nullptr);
}
#endif
#endif
