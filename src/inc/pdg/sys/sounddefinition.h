#ifndef PDG_SOUND_DEFINITION_H_INCLUDED
#define PDG_SOUND_DEFINITION_H_INCLUDED
#include "pdg/sys/coordinates.h"
#include <string>
#include <memory>
#include <vector>
namespace pdg {
/** Portable Drawing audio configuration. Times are seconds, pitch is octaves,
 * and placement uses Drawing coordinates. No live voice or cursor is stored.
 */
struct SoundEmitterDefinition {
    std::string name,resource,group="Master",script;
    double x=0,y=0,volume=1,pitch=0,pan=0,from=0,length=-1,playbackRate=1;
    int pausePolicy=0,spatialMode=0;
    bool followAnimClock=false,looping=false,startOnActivation=false,distanceGain=false,automaticPan=false,doppler=false,finishOneShot=false;
    void validate() const;
    std::string exportDefinition() const;
    static SoundEmitterDefinition importDefinition(const std::string& json);
    bool operator==(const SoundEmitterDefinition&) const=default;
};
/// @cond INTERNAL
struct DrawingSoundOccurrence {
    std::vector<std::shared_ptr<void>> path;
    SoundEmitterDefinition definition;
    Point position;
};
/// @endcond
}
#endif
