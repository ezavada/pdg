#include "pdg/sys/sounddefinition.h"
#include <cmath>
#include <stdexcept>
#include <limits>
#include "nlohmann/json.hpp"
namespace pdg {
void SoundEmitterDefinition::validate() const {
    if(name.empty() || name.size()>1024 || resource.empty() || resource.size()>1000000 || group.empty() || group.size()>1024 || script.size()>1024 ||
        !std::isfinite(x) || !std::isfinite(y) || std::abs(x)>std::numeric_limits<float>::max() || std::abs(y)>std::numeric_limits<float>::max() || !std::isfinite(volume) || volume<0 || volume>1 ||
        !std::isfinite(pitch) || pitch<-2 || pitch>2 || !std::isfinite(pan) || pan<-1 || pan>1 ||
        !std::isfinite(playbackRate) || playbackRate<1.0/16 || playbackRate>16 || !std::isfinite(from) || from<0 || !std::isfinite(length) || (length<0 && length!=-1) ||
        name.find('\0')!=std::string::npos || resource.find('\0')!=std::string::npos || group.find('\0')!=std::string::npos || script.find('\0')!=std::string::npos ||
        pausePolicy<0 || pausePolicy>2 || spatialMode<0 || spatialMode>1)
        throw std::invalid_argument("invalid Drawing sound emitter definition");
}

std::string SoundEmitterDefinition::exportDefinition() const {
    validate();return nlohmann::json{{"version",1},{"name",name},{"resource",resource},{"group",group},{"script",script},{"x",x},{"y",y},{"volume",volume},{"pitch",pitch},{"playbackRate",playbackRate},{"followAnimClock",followAnimClock},{"pan",pan},{"from",from},{"length",length},{"pausePolicy",pausePolicy},{"spatialMode",spatialMode},{"looping",looping},{"startOnActivation",startOnActivation},{"distanceGain",distanceGain},{"automaticPan",automaticPan},{"doppler",doppler},{"finishOneShot",finishOneShot}}.dump();
}
SoundEmitterDefinition SoundEmitterDefinition::importDefinition(const std::string& json) {
    if(json.size()>1100000)throw std::length_error("sound definition exceeds its byte limit");
    const auto value=nlohmann::json::parse(json);
    if(!value.is_object() || !value.at("version").is_number_integer() || value.at("version").get<int>()!=1)throw std::invalid_argument("unsupported sound definition version");
    if(!value.at("pausePolicy").is_number_integer() || !value.at("spatialMode").is_number_integer())throw std::invalid_argument("sound definition enums must be integers");
    SoundEmitterDefinition definition;
    definition.name=value.at("name").get<std::string>();
    definition.resource=value.at("resource").get<std::string>();
    definition.group=value.at("group").get<std::string>();
    definition.script=value.at("script").get<std::string>();
    definition.x=value.at("x").get<double>();
    definition.y=value.at("y").get<double>();
    definition.volume=value.at("volume").get<double>();
    definition.pitch=value.at("pitch").get<double>();
    definition.playbackRate=value.value("playbackRate",1.0);
    definition.followAnimClock=value.value("followAnimClock",false);
    definition.pan=value.at("pan").get<double>();
    definition.from=value.at("from").get<double>();
    definition.length=value.at("length").get<double>();
    definition.pausePolicy=value.at("pausePolicy").get<int>();
    definition.spatialMode=value.at("spatialMode").get<int>();
    definition.looping=value.at("looping").get<bool>();
    definition.startOnActivation=value.at("startOnActivation").get<bool>();
    definition.distanceGain=value.at("distanceGain").get<bool>();
    definition.automaticPan=value.at("automaticPan").get<bool>();
    definition.doppler=value.at("doppler").get<bool>();
    definition.finishOneShot=value.at("finishOneShot").get<bool>();
    definition.validate();return definition;
}
}
