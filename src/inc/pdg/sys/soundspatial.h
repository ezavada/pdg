#ifndef PDG_SOUND_SPATIAL_H_INCLUDED
#define PDG_SOUND_SPATIAL_H_INCLUDED
#include "pdg/sys/coordinates.h"
#include <cstdint>
#include <string>
namespace pdg {
enum SoundSpatialMode { soundSpatial_Screen, soundSpatial_World };
/** One scene audience. Distances are meters; positions use scene world units. */
struct SoundSpatialProfile {
    Point listener{0,0},left{0,0},right{0,0};
    bool stereoPair=false;
    double unitsPerMeter=1,orientation=0;
    double referenceDistance=1,maximumDistance=100,panDistance=0;
    double dopplerStrength=1,propagationSpeed=343,maximumPitchRatio=2,smoothingSeconds=0.02;
    uint64_t revision=1;
    void validate() const;
    std::string exportDefinition() const;
    static SoundSpatialProfile importDefinition(const std::string&);
    Point midpoint() const;
};
struct SoundSpatialResult {float left=0.70710678f,right=0.70710678f,pan=0,dopplerOctaves=0;};
/** Pure, shared math. Velocities are world units per real second. */
SoundSpatialResult evaluateSoundSpatial(const SoundSpatialProfile&,const Point& source,
    const Vector& sourceVelocity,const Vector& listenerVelocity,float authoredPan,
    bool distanceGain,bool automaticPan,bool doppler);
}
#endif
