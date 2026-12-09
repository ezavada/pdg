#ifndef PDG_EM_BONE_H
#define PDG_EM_BONE_H
#include "pdg/sys/bone.h"
#include "pdg/sys/sprite.h"
#include <emscripten/bind.h>
namespace emscripten::internal {
template<> inline void raw_destructor<pdg::Bone>(pdg::Bone* bone){bone->release();}
}
namespace pdg {
template<class F> auto browserBoneCall(F operation)->decltype(operation()){
    try{return operation();}catch(const std::exception& error){emscripten::val::global("Error").new_(std::string(error.what())).throw_();}
}
inline std::shared_ptr<Bone> browserSpriteGetBone(Sprite& sprite,const emscripten::val& selector){return browserBoneCall([&]{
    Bone* bone;
    if(selector.typeOf().as<std::string>()=="string")bone=sprite.getBone(selector.as<std::string>().c_str());
    else {if(selector.typeOf().as<std::string>()!="number")throw std::invalid_argument("Invalid bone selector");const double id=selector.as<double>();if(!std::isfinite(id)||id<0||id>UINT32_MAX||std::floor(id)!=id)throw std::invalid_argument("Invalid bone selector");bone=sprite.getBone(static_cast<AnimationBoneId>(id));}
    bone->addRef();return std::shared_ptr<Bone>(bone,[](Bone* value){value->release();});
});}
inline Bone& browserBoneSetIKLimits(Bone& bone,const emscripten::val& first,const emscripten::val& second){return browserBoneCall([&]() -> Bone& {
    if(second.isUndefined())return bone.setIKLimits(*first.as<PhysicsConstraint*>(emscripten::allow_raw_pointers()));
    return bone.setIKLimits(first.as<double>(),second.as<double>());
});}

inline std::shared_ptr<Bone> browserSpriteEditProceduralBone(Sprite& sprite,const std::string& name,const std::string& parent,double x,double y,double rotation,double sx,double sy,double alpha,double length,bool replace){return browserBoneCall([&]{
    auto* parentBone=parent.empty()?nullptr:sprite.getBone(parent.c_str());
    AnimationTransform reference{x,y,rotation,sx,sy,alpha};
    if(replace)sprite.setBoneDefinition(name,parentBone,reference,length);
    auto* bone=replace?sprite.getBone(name.c_str()):sprite.createBone(name,parentBone,reference,length);
    bone->addRef();return std::shared_ptr<Bone>(bone,[](Bone* b){b->release();});
});}
inline std::shared_ptr<Sprite> browserSpriteCreateRigAsset(Sprite& sprite){return browserBoneCall([&]{
    return std::shared_ptr<Sprite>(sprite.createRigAsset(),[](Sprite* s){s->release();});
});}

inline std::shared_ptr<AnimationRig> browserSpriteReadRig(Sprite& sprite){return browserRetain(&sprite.getRig());}
inline std::shared_ptr<AnimationRig> browserSpriteSetupRig(Sprite& sprite,const emscripten::val& source){return browserBoneCall([&]{if(source.isUndefined())return browserRetain(&sprite.setupRig());if(source.isNull())throw std::invalid_argument("Expected AnimationRig or NoRig");auto* rig=source.as<AnimationRig*>(emscripten::allow_raw_pointers());if(!rig)throw std::invalid_argument("Expected AnimationRig or NoRig");return browserRetain(&sprite.setupRig(*rig));});}
inline std::shared_ptr<AnimationRig> browserRigClone(const AnimationRig& rig){return std::shared_ptr<AnimationRig>(rig.clone(),[](AnimationRig* p){p->release();});}
inline AnimationRig& browserRigEditBone(AnimationRig& rig,const std::string& name,const std::string& parent,double x,double y,double angle,double sx,double sy,double alpha,double length,bool replace){return browserBoneCall([&]() -> AnimationRig& {AnimationTransform t{x,y,angle,sx,sy,alpha};return replace?rig.setBoneDefinition(name,parent,t,length):rig.createBone(name,parent,t,length);});}
inline emscripten::val browserRigBoneDefinition(const AnimationRig& rig,const std::string& name){return browserBoneCall([&]{const auto b=rig.getBoneDefinition(name);const auto names=rig.getBoneNames();auto result=emscripten::val::object();result.set("parent",b.parent==animation_NoBone?"":names.at(b.parent));result.set("x",b.reference.x);result.set("y",b.reference.y);result.set("rotation",b.reference.rotation);result.set("scaleX",b.reference.scaleX);result.set("scaleY",b.reference.scaleY);result.set("alpha",b.reference.alpha);result.set("length",b.length);return result;});}

inline void browserRigSerialize(const AnimationRig& rig,Serializer* writer){browserBoneCall([&]{if(!writer)throw std::invalid_argument("Expected Serializer");rig.serialize(writer);});}
inline uint32 browserRigSize(const AnimationRig& rig,Serializer* writer){return browserBoneCall([&]{if(!writer)throw std::invalid_argument("Expected Serializer");return rig.getSerializedSize(writer);});}
inline void browserRigDeserialize(AnimationRig& rig,Deserializer* reader){browserBoneCall([&]{if(!reader)throw std::invalid_argument("Expected Deserializer");rig.deserialize(reader);});}

inline emscripten::val browserRigNames(const AnimationRig& rig){auto result=emscripten::val::array();for(const auto& name:rig.getBoneNames())result.call<void>("push",name);return result;}

}
// @pdg-adapter {"name":"Sprite.getBone","value":{"symbol":"pdg::browserSpriteGetBone","header":"src/bindings/emscripten/pdg_em_bone.h"}}
// @pdg-adapter {"name":"Bone.setIKLimits","value":{"symbol":"pdg::browserBoneSetIKLimits","header":"src/bindings/emscripten/pdg_em_bone.h","allow_raw_pointers":true}}
// @pdg-adapter {"name":"Sprite.createRigAsset","value":{"symbol":"pdg::browserSpriteCreateRigAsset","header":"src/bindings/emscripten/pdg_em_bone.h"}}
// @pdg-adapter {"name":"AnimationRig.clone","value":{"symbol":"pdg::browserRigClone","header":"src/bindings/emscripten/pdg_em_bone.h"}}
// @pdg-adapter {"name":"Sprite.setupRig","value":{"symbol":"pdg::browserSpriteSetupRig","header":"src/bindings/emscripten/pdg_em_bone.h"}}
// @pdg-adapter {"name":"AnimationRig.getBoneDefinition","value":{"symbol":"pdg::browserRigBoneDefinition","header":"src/bindings/emscripten/pdg_em_bone.h"}}
// @pdg-adapter {"name":"AnimationRig.serialize","value":{"symbol":"pdg::browserRigSerialize","header":"src/bindings/emscripten/pdg_em_bone.h","allow_raw_pointers":true}}
// @pdg-adapter {"name":"AnimationRig.deserialize","value":{"symbol":"pdg::browserRigDeserialize","header":"src/bindings/emscripten/pdg_em_bone.h","allow_raw_pointers":true}}
// @pdg-adapter {"name":"AnimationRig.getSerializedSize","value":{"symbol":"pdg::browserRigSize","header":"src/bindings/emscripten/pdg_em_bone.h","allow_raw_pointers":true}}
// @pdg-adapter {"name":"AnimationRig.getBoneNames","value":{"symbol":"pdg::browserRigNames","header":"src/bindings/emscripten/pdg_em_bone.h"}}
#endif
