#ifndef PDG_DRAWING_AUDIO_INTERNAL_H_INCLUDED
#define PDG_DRAWING_AUDIO_INTERNAL_H_INCLUDED
#include "pdg/sys/sounddefinition.h"
#ifndef PDG_NO_SOUND
#include "pdg/sys/soundemitter.h"
#include <memory>
#include <unordered_set>
namespace pdg {
class Drawing;class Part;class Particle;
/** Engine-owned occurrence state; visual replay never calls this object. */
class DrawingAudioRuntime {
    struct Entry {std::vector<std::shared_ptr<void>> path;SoundEmitterDefinition definition;std::shared_ptr<SoundEmitter> emitter;bool activated=false;};
    std::weak_ptr<AnimatedBase*> owner;
    std::weak_ptr<Scene*> explicitScene;
    std::shared_ptr<Drawing> drawing;
    std::vector<Entry> entries;
    std::vector<std::shared_ptr<Sound>> resources;
    bool suspended=false,empty=false;
    uint64 emptyRevision=0;
    static std::vector<DrawingAudioRuntime*>& instances();
    static std::unordered_set<DrawingAudioRuntime*>& liveInstances();
    Scene* scene() const;
    void update();
public:
    DrawingAudioRuntime(AnimatedBase*,const Drawing&,Scene* scene=nullptr);
    ~DrawingAudioRuntime();
    SoundEmitter* find(const std::string& name,unsigned occurrence) const;
    void resume() {suspended=false;}
    void suspend() {suspended=true;}
    static void sync(Scene* scene,bool legacy=false);
};
}
#endif
#endif
