#include "pdg_project.h"
#ifndef PDG_NO_SOUND
#include "pdg/sys/sound.h"
#include "pdg/sys/soundgroup.h"
#include "nlohmann/json.hpp"
#include <set>
namespace pdg {
using AudioJson=nlohmann::json;
std::string Sound::getPitchCapabilities() const {
    const auto latency=getPitchLatencySeconds();return AudioJson{{"processor",getPitchProcessor()},
        {"minimumOctaves",supportsPitch(-2)?-2:0},{"maximumOctaves",supportsPitch(2)?2:0},
        {"durationPreserving",true},{"channels",getChannelCount()},
        {"quantizationOctaves",0},
        {"latencySeconds",latency<0?AudioJson(nullptr):AudioJson(latency)}}.dump();
}
std::string SoundManager::exportSettings() const {
    AudioJson settings={{"version",1},{"groups",AudioJson::array()}};
    for(const auto& [name,group]:mGroups)settings["groups"].push_back({{"name",name},{"parent",group->getParent()?AudioJson(group->getParent()->getName()):AudioJson(nullptr)},
        {"volume",group->getConfiguredVolume()},{"muted",group->isMuted()}});
    return settings.dump();
}
void SoundManager::importSettings(const std::string& encoded) {
    if(encoded.size()>1024*1024)throw std::length_error("audio settings exceed 1 MiB");
    const auto settings=AudioJson::parse(encoded);
    if(!settings.is_object() || !settings.count("version") || !settings["version"].is_number_integer() || settings["version"]!=1 ||
        !settings.count("groups") || !settings["groups"].is_array())throw std::invalid_argument("invalid audio settings version/schema");
    struct Change {SoundGroup* group;SoundGroup* parent;float gain;bool muted;};
    std::vector<Change> changes;std::set<std::string> names;std::map<SoundGroup*,SoundGroup*> parents;
    for(const auto& [name,group]:mGroups)parents[group.get()]=group->getParent();
    for(const auto& entry:settings["groups"]) {
        if(!entry.is_object() || !entry.count("name") || !entry["name"].is_string() || !entry.count("parent") ||
            (!entry["parent"].is_null() && !entry["parent"].is_string()) || !entry.count("volume") || !entry["volume"].is_number() ||
            !entry.count("muted") || !entry["muted"].is_boolean())throw std::invalid_argument("invalid audio group settings");
        const auto name=entry["name"].get<std::string>();const double gain=entry["volume"].get<double>();
        if(name.empty() || !names.insert(name).second || !std::isfinite(gain) || gain<0 || gain>1)throw std::invalid_argument("invalid duplicate name or audio gain");
        auto* group=getGroup(name);if(!group)continue; // imports never create groups implicitly
        auto* parent=entry["parent"].is_null()?nullptr:getGroup(entry["parent"].get<std::string>());
        if((group==getMasterGroup() && !entry["parent"].is_null()) || (group!=getMasterGroup() && !parent))throw std::invalid_argument("unresolved audio group parent");
        parents[group]=parent;changes.push_back({group,parent,float(gain),entry["muted"].get<bool>()});
    }
    for(const auto& [group,parent]:parents) {
        std::set<SoundGroup*> ancestors;
        for(auto* node=group;node;node=parents.at(node))if(!ancestors.insert(node).second)throw std::invalid_argument("audio settings contain a group cycle");
    }
    // No mutation or callback occurs before the complete graph validates.
    for(const auto& change:changes){auto* group=change.group;group->cancelSchedule();group->mParent=change.parent;
        group->mGain=group->mConfiguredGain=change.gain;group->mMuted=change.muted;}
    refreshVoices();
}
}
#endif
