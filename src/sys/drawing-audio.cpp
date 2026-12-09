#include "pdg_project.h"
#ifndef PDG_NO_SOUND
#include "drawing-audio.h"
#include "pdg/sys/drawing.h"
#include "pdg/sys/part.h"
#include "pdg/sys/particle.h"
#include "pdg/sys/sprite.h"
#include "pdg/sys/scene.h"
#include "pdg/sys/soundgroup.h"
#include <algorithm>
namespace pdg {
std::vector<DrawingAudioRuntime*>& DrawingAudioRuntime::instances(){static std::vector<DrawingAudioRuntime*> live;return live;}
std::unordered_set<DrawingAudioRuntime*>& DrawingAudioRuntime::liveInstances(){static std::unordered_set<DrawingAudioRuntime*> live;return live;}
DrawingAudioRuntime::DrawingAudioRuntime(AnimatedBase* body,const Drawing& content,Scene* selected):owner(body->animationLifetime()),drawing(content.share()) {
    if(selected){if(selected->isDisposed())throw std::invalid_argument("Drawing audio scene is disposed");explicitScene=selected->audioLifetime();}
    // Resolve the entire graph before allocating or activating any occurrence.
    std::vector<DrawingSoundOccurrence> definitions;drawing->collectSoundEmitters(definitions);

    for(const auto& occurrence:definitions){
        const auto& definition=occurrence.definition;if(!definition.script.empty() && !AnimatedBase::hasScriptDefinition(definition.script))throw std::runtime_error("unresolved Drawing audio script: "+definition.script);auto* resource=Sound::resolveResource(definition.resource);resource->addRef();resources.emplace_back(resource,[](Sound* sound){sound->release();});
        if(!SoundManager::instance().getGroup(definition.group))throw std::runtime_error("unresolved Drawing sound group: "+definition.group);
        if(!resource->supportsPitch(definition.pitch) || (definition.spatialMode==1 && resource->getChannelCount()>1))throw std::runtime_error("Drawing sound processing is unavailable for resource: "+definition.resource);
    }
    empty=definitions.empty();emptyRevision=Drawing::soundDefinitionRevision();
    instances().push_back(this);liveInstances().insert(this);
    // Occurrences are created by the engine update after owner content commits.
}
DrawingAudioRuntime::~DrawingAudioRuntime(){std::erase(instances(),this);liveInstances().erase(this);for(auto& entry:entries)entry.emitter->detach(false);}
Scene* DrawingAudioRuntime::scene() const {
    auto body=owner.lock();if(!body || !*body)return nullptr;
    if(auto* part=dynamic_cast<Part*>(*body))return part->getSprite()?Scene::findSceneForLayer(part->getSprite()->getLayer()):nullptr;
    if(auto* particle=dynamic_cast<Particle*>(*body))return Scene::findSceneForLayer(particle->getLayer());
    auto selected=explicitScene.lock();return selected?*selected:nullptr;
}
void DrawingAudioRuntime::update(){
    auto body=owner.lock();if(!body || !*body || suspended)return;
    if(empty && emptyRevision==Drawing::soundDefinitionRevision())return;
    std::vector<DrawingSoundOccurrence> definitions;drawing->collectSoundEmitters(definitions);
    empty=definitions.empty();emptyRevision=Drawing::soundDefinitionRevision();
    struct Resolved {std::shared_ptr<Sound> sound;SoundGroup* group;};std::vector<Resolved> resolved;
    // Edits are also resolved atomically before any existing voice is changed.
    for(const auto& occurrence:definitions){if(!occurrence.definition.script.empty() && !AnimatedBase::hasScriptDefinition(occurrence.definition.script))throw std::runtime_error("unresolved Drawing audio script: "+occurrence.definition.script);auto* sound=Sound::resolveResource(occurrence.definition.resource);sound->addRef();auto retained=std::shared_ptr<Sound>(sound,[](Sound* p){p->release();});auto* group=SoundManager::instance().getGroup(occurrence.definition.group);
        if(!group || !sound->supportsPitch(occurrence.definition.pitch) || (occurrence.definition.spatialMode==1 && sound->getChannelCount()>1))throw std::runtime_error("Drawing audio definition cannot resolve its requested processing or group");resolved.push_back({std::move(retained),group});}
    std::vector<Entry> current;current.reserve(definitions.size());
    for(size_t n=0;n<definitions.size();++n){auto& occurrence=definitions[n];const auto& definition=occurrence.definition;
        auto found=std::find_if(entries.begin(),entries.end(),[&](const Entry& entry){return entry.path==occurrence.path;});
        Entry entry;
        if(found!=entries.end()){entry=std::move(*found);found->path.clear();}
        else {entry.path=occurrence.path;auto* emitter=new SoundEmitter(resolved[n].sound.get());emitter->addRef();entry.emitter=std::shared_ptr<SoundEmitter>(emitter,[](SoundEmitter* p){p->release();});}
        auto& emitter=*entry.emitter;Point offset=occurrence.position;
        if(auto* particle=dynamic_cast<Particle*>(*body)){const auto bounds=drawing->getBounds();const auto size=particle->getSize();const double sx=bounds.width()?size.x/bounds.width():1,sy=bounds.height()?size.y/bounds.height():1;
            offset=Point((offset.x-(bounds.left+bounds.right)*.5)*sx,(offset.y-(bounds.top+bounds.bottom)*.5)*sy);
            if(particle->isFlippedX())offset.x=-offset.x;if(particle->isFlippedY())offset.y=-offset.y;
        }
        const bool changedSource=entry.activated && (entry.definition.resource!=definition.resource || entry.definition.spatialMode!=definition.spatialMode || entry.definition.from!=definition.from || entry.definition.length!=definition.length);
        if(changedSource){emitter.stop();entry.activated=false;}
        if(emitter.getSound()!=resolved[n].sound.get())emitter.setSound(resolved[n].sound.get());
        if(!emitter.isAttached()){
            if(auto* part=dynamic_cast<Part*>(*body))emitter.attachToPart(part,offset,definition.finishOneShot);
            else if(auto* particle=dynamic_cast<Particle*>(*body))emitter.attachToParticle(particle,offset,definition.finishOneShot);
            else {emitter.setScene(scene());emitter.attach(*body,offset,definition.finishOneShot);if(scene())emitter.setClock(soundClock_Scene);}
        }else emitter.mOwnerOffset=offset;
        emitter.updateAttachment();
        if(entry.definition!=definition || !entry.activated){
            emitter.setGroup(resolved[n].group).setPlaybackRate(definition.playbackRate).setFollowAnimClock(definition.followAnimClock).setVolume(definition.volume).setPitch(definition.pitch).setPan(definition.pan)
                .setLooping(definition.looping).setPausePolicy(static_cast<SoundPausePolicy>(definition.pausePolicy))
                .setSpatialMode(static_cast<SoundSpatialMode>(definition.spatialMode)).setAutomaticSpatialEffects(definition.distanceGain,definition.automaticPan,definition.doppler);
        }
        if(!entry.activated)emitter.setPlaybackRange(definition.from,definition.length);
        if(!entry.activated && (definition.spatialMode==0 || emitter.getScene())){
            if(!definition.script.empty())emitter.playScript(definition.script);
            if(definition.startOnActivation)emitter.start();entry.activated=true;
        }
        entry.definition=definition;current.push_back(std::move(entry));
    }
    for(auto& old:entries)if(old.emitter)old.emitter->detach(false);
    entries=std::move(current);resources.clear();for(auto& resource:resolved)resources.push_back(std::move(resource.sound));
}
void DrawingAudioRuntime::sync(Scene* selected,bool legacy){
    const auto snapshot=instances();
    for(auto* runtime:snapshot){if(!liveInstances().contains(runtime))continue;
        if(selected){if(runtime->scene()==selected)runtime->update();}
        else if(legacy){if(!runtime->scene())runtime->update();}
        else if(!runtime->scene() || runtime->scene()->isPaused() || runtime->scene()->getTimeScale()==0)runtime->update();
    }
}
SoundEmitter* DrawingAudioRuntime::find(const std::string& name,unsigned occurrence) const {for(const auto& entry:entries)if(entry.definition.name==name){if(!occurrence--)return entry.emitter.get();}return nullptr;}
void AnimatedBase::resumeDrawingAudio(){if(mDrawingAudio)mDrawingAudio->resume();}
void AnimatedBase::setDrawingAudio(const Drawing* content){std::unique_ptr<DrawingAudioRuntime> staged;if(content)staged=std::make_unique<DrawingAudioRuntime>(this,*content);mDrawingAudio=std::move(staged);}
SoundEmitter* AnimatedBase::getDrawingSoundEmitter(const std::string& name,unsigned occurrence) const {return mDrawingAudio?mDrawingAudio->find(name,occurrence):nullptr;}
AnimatedBase* Drawing::createSoundInstance(Scene* selected) const {
    class SoundInstance final:public AnimatedBase {
        uint32 getSerializedSize(ISerializer*) const override {throw std::logic_error("persist the Drawing definition, not its runtime sound instance");}
        void serialize(ISerializer*) const override {throw std::logic_error("persist the Drawing definition, not its runtime sound instance");}
    };
    auto instance=std::make_unique<SoundInstance>();
    instance->mDrawingAudio=std::make_unique<DrawingAudioRuntime>(instance.get(),*this,selected);
    return instance.release();
}
}
#endif
