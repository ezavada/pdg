// -----------------------------------------------
// bone.cpp
//
// Class-specific JavaScript bindings.
//
// Written by Ed Zavada, 2013
// Copyright (c) 2013, Dream Rock Studios, LLC
// All Rights Reserved Worldwide
// -----------------------------------------------

#include "pdg_script_macros.h"
#include "animation_impl_macros.h"
#include "../core/core_impl_macros.h"

%#include "pdg_project.h"

%#define PDG_COMPILING_SCRIPT_IMPL

%#include "pdg_script_impl.h"
%#include "pdg_script_interface.h"

%#include "internals.h"
%#include "pdg-lib.h"

%#include <cstdlib>
%#include <cmath>
%#include <limits>

namespace pdg {

// A wrapper owns one native reference, independently of the Sprite reference.
// Native caches are weak, so they neither pin wrappers nor keep inactive Bones alive.

%#ifdef PDG_USING_JAVASCRIPT_CORE
Bone* New_Bone(SCRIPT_ARGS) { return nullptr; }
static void Bone_finalize(JSObjectRef object) {
    auto* bone = static_cast<Bone*>(JSObjectGetPrivate(object));
    if (!bone) return;
    bone->mBoneScriptObj = nullptr;
    bone->mAnimatedScriptObj = nullptr;
    JSObjectSetPrivate(object, nullptr);
    bone->release();
}
%#define BONE_SAVE_WEAK(cppObj, obj) cppObj->mBoneScriptObj = obj; cppObj->mAnimatedScriptObj = obj
%#else
%#define BONE_SAVE_WEAK(cppObj, obj) cppObj->mBoneScriptObj.Reset(isolate,obj); cppObj->mBoneScriptObj.SetWeak(); cppObj->mAnimatedScriptObj.Reset(isolate,obj); cppObj->mAnimatedScriptObj.SetWeak()
BoneWrap::BoneWrap(SCRIPT_ARGS) : cppPtr_(nullptr) {}
BoneWrap::~BoneWrap() {
    if (cppPtr_) {
        cppPtr_->mBoneScriptObj.Reset(); cppPtr_->mAnimatedScriptObj.Reset();
        cppPtr_->release(); cppPtr_ = nullptr;
    }
}
%#endif

WRAPPER_INITIALIZER_IMPL_REFCOUNTED_FACTORY(Bone, "Sprite.getBone",
    BONE_SAVE_WEAK(cppObj, obj); cppObj->addRef())
    EXPORT_DERIVED_CLASS_SYMBOLS("Bone", Bone, AnimatedBase, Bone_finalize, , ,
        HAS_ANIMATED_METHODS(Bone)
        HAS_METHOD(Bone, "diminish", DiminishInfluence)

        HAS_METHOD(Bone, "getId", GetId)
        HAS_METHOD(Bone, "getName", GetName)
        HAS_METHOD(Bone, "getJoint", GetJoint)
        HAS_METHOD(Bone, "getSprite", GetSprite)
        HAS_METHOD(Bone, "isAttached", IsAttached)
        HAS_METHOD(Bone, "getInfluence", GetInfluence)
        HAS_METHOD(Bone, "getTwist", GetTwist)
        HAS_METHOD(Bone, "setTwistChain", SetTwistChain)
        HAS_METHOD(Bone, "clearTwistChain", ClearTwistChain)
        HAS_METHOD(Bone, "hasTwistChain", HasTwistChain)
        HAS_METHOD(Bone, "getTwistWeight", GetTwistWeight)
        HAS_METHOD(Bone, "getTwistStiffness", GetTwistStiffness)
        HAS_METHOD(Bone, "getChainTwist", GetChainTwist)
        HAS_METHOD(Bone, "twistTo", TwistTo)
        HAS_METHOD(Bone, "twistBy", TwistBy)
        HAS_METHOD(Bone, "setTwistLimits", SetTwistLimits)
        HAS_METHOD(Bone, "clearTwistLimits", ClearTwistLimits)
        HAS_METHOD(Bone, "hasTwistLimits", HasTwistLimits)
        HAS_METHOD(Bone, "getTwistMinAngle", GetTwistMinAngle)
        HAS_METHOD(Bone, "getTwistMaxAngle", GetTwistMaxAngle)
        HAS_METHOD(Bone, "setTwistBreakTorque", SetTwistBreakTorque)
        HAS_METHOD(Bone, "getTwistBreakTorque", GetTwistBreakTorque)
        HAS_METHOD(Bone, "applyTwistTorque", ApplyTwistTorque)
        HAS_METHOD(Bone, "getTwistTorque", GetTwistTorque)
        HAS_METHOD(Bone, "isTwistBroken", IsTwistBroken)
        HAS_METHOD(Bone, "resetTwistBreak", ResetTwistBreak)
    );
    END
%#undef BONE_SAVE_WEAK

ANIMATED_BASE_CLASS_IMPL(Bone)

METHOD_IMPL(Bone, DiminishInfluence)
    METHOD_SIGNATURE("Ease scripted bone influence back toward the running animation.", [this], 2, (number influence, number seconds, [number int] easing = linearTween));
    REQUIRE_NUMBER_ARG(1,influence);REQUIRE_NUMBER_ARG(2,seconds);OPTIONAL_INT32_ARG(3,easing,static_cast<int>(EasingFuncRef::linearTween));
    if(easing<0 || easing>=NUM_EASING_FUNCTIONS || !gEasingFunctions[easing]) { THROW_RANGE_ERR("Unknown easing constant"); RETURN_NULL; }
    try { self->diminish(influence,seconds,gEasingFunctions[easing]);RETURN_THIS; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, GetId)
    METHOD_SIGNATURE("", [number uint], 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_UINT32(self->getId()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, GetJoint)
    METHOD_SIGNATURE("Read the shared connection to this element's parent.", [object Joint*], 0, ());
    try { REQUIRE_ARG_COUNT(0); auto* result=self->getJoint(); if(!result){RETURN_NULL;} RETURN_CPP_OBJECT(result,Joint); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END

METHOD_IMPL(Bone, GetName)
    METHOD_SIGNATURE("", string, 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_STRING(self->getName().c_str()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, GetSprite)
    METHOD_SIGNATURE("Read the owning Sprite.", [object Sprite*], 0, ()); REQUIRE_ARG_COUNT(0);
    try { auto* sprite=self->getSprite();RETURN_CPP_OBJECT(sprite,Sprite); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, IsAttached)
    METHOD_SIGNATURE("", boolean, 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_BOOL(self->isAttached()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, GetInfluence)
    METHOD_SIGNATURE("", number, 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_NUMBER(self->getInfluence()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, SetTwistChain)
    METHOD_SIGNATURE("Assign a twist chain joint with IK weight and torsional stiffness (torque per radian).", [this], 0, (number weight = 1, number stiffness = 1));
    OPTIONAL_NUMBER_ARG(1,weight,1);OPTIONAL_NUMBER_ARG(2,stiffness,1);
    try { self->setTwistChain(weight,stiffness);RETURN_THIS; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, ClearTwistChain)
    METHOD_SIGNATURE("", [this], 0, ()); REQUIRE_ARG_COUNT(0);
    try { self->clearTwistChain();RETURN_THIS; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, HasTwistChain)
    METHOD_SIGNATURE("", boolean, 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_BOOL(self->hasTwistChain()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, GetTwistWeight)
    METHOD_SIGNATURE("", number, 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_NUMBER(self->getTwistWeight()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, GetTwistStiffness)
    METHOD_SIGNATURE("", number, 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_NUMBER(self->getTwistStiffness()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, GetChainTwist)
    METHOD_SIGNATURE("", number, 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_NUMBER(self->getChainTwist()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, TwistTo)
    METHOD_SIGNATURE("Animate axial bone twist in radians, visible only in bone debug drawing.", [this], 1, (number radians, number seconds = 0, [number int] easing = easeInOutQuad));
    REQUIRE_NUMBER_ARG(1,radians);OPTIONAL_NUMBER_ARG(2,seconds,0);OPTIONAL_INT32_ARG(3,easing,static_cast<int>(EasingFuncRef::easeInOutQuad));
    if(easing<0 || easing>=NUM_EASING_FUNCTIONS || !gEasingFunctions[easing]) { THROW_RANGE_ERR("Unknown easing constant"); RETURN_NULL; }
    try { self->twistTo(radians,seconds,gEasingFunctions[easing]);RETURN_THIS; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, TwistBy)
    METHOD_SIGNATURE("Animate axial bone twist in radians, visible only in bone debug drawing.", [this], 1, (number radians, number seconds = 0, [number int] easing = easeInOutQuad));
    REQUIRE_NUMBER_ARG(1,radians);OPTIONAL_NUMBER_ARG(2,seconds,0);OPTIONAL_INT32_ARG(3,easing,static_cast<int>(EasingFuncRef::easeInOutQuad));
    if(easing<0 || easing>=NUM_EASING_FUNCTIONS || !gEasingFunctions[easing]) { THROW_RANGE_ERR("Unknown easing constant"); RETURN_NULL; }
    try { self->twistBy(radians,seconds,gEasingFunctions[easing]);RETURN_THIS; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, GetTwist)
    METHOD_SIGNATURE("", number, 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_NUMBER(self->getTwist()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, HasTwistLimits)
    METHOD_SIGNATURE("", boolean, 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_BOOL(self->hasTwistLimits()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, GetTwistMinAngle)
    METHOD_SIGNATURE("", number, 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_NUMBER(self->getTwistMinAngle()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, GetTwistMaxAngle)
    METHOD_SIGNATURE("", number, 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_NUMBER(self->getTwistMaxAngle()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, GetTwistBreakTorque)
    METHOD_SIGNATURE("", number, 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_NUMBER(self->getTwistBreakTorque()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, IsTwistBroken)
    METHOD_SIGNATURE("", boolean, 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_BOOL(self->isTwistBroken()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, ClearTwistLimits)
    METHOD_SIGNATURE("", [this], 0, ()); REQUIRE_ARG_COUNT(0);
    try { self->clearTwistLimits();RETURN_THIS; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, ResetTwistBreak)
    METHOD_SIGNATURE("", [this], 0, ()); REQUIRE_ARG_COUNT(0);
    try { self->resetTwistBreak();RETURN_THIS; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, SetTwistLimits)
    METHOD_SIGNATURE("Set finite ordered twist limits in radians, without wrapping full turns.", [this], 2, (number minimum, number maximum));
    REQUIRE_ARG_COUNT(2);REQUIRE_NUMBER_ARG(1,minimum);REQUIRE_NUMBER_ARG(2,maximum);
    try { self->setTwistLimits(minimum,maximum);RETURN_THIS; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, ApplyTwistTorque)
    METHOD_SIGNATURE("Supply axial torque; assigned chains deform by stiffness and transmit the load through their parents.", [this], 1, (number torque));
    REQUIRE_ARG_COUNT(1);REQUIRE_NUMBER_ARG(1,torque);
    try { self->applyTwistTorque(torque);RETURN_THIS; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, GetTwistTorque)
    METHOD_SIGNATURE("Read signed torque transmitted through this joint.", number, 0, ()); REQUIRE_ARG_COUNT(0);
    try { RETURN_NUMBER(self->getTwistTorque()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Bone, SetTwistBreakTorque)
    METHOD_SIGNATURE("Set torque magnitude that breaks the twist limit; zero disables breaking.", [this], 1, (number torque));
    REQUIRE_ARG_COUNT(1);REQUIRE_NUMBER_ARG(1,torque);
    try { self->setTwistBreakTorque(torque);RETURN_THIS; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
}
// @pdg-class {"name":"Bone","construction":{"kind":"factory","factory":"Sprite.getBone"},"native_binding":{"ownership":"retained","browser":{"generate":true,"base":"AnimatedBase","defaults":{"exceptions":"javascript","arguments":"idl"}}}}


namespace pdg {
}

namespace pdg {
}

#include "../data/data_impl_macros.h"
namespace pdg {
%#ifdef PDG_USING_JAVASCRIPT_CORE
AnimationRig* New_AnimationRig(SCRIPT_ARGS){return new AnimationRig();}
static void AnimationRig_finalize(JSObjectRef object){auto* value=static_cast<AnimationRig*>(JSObjectGetPrivate(object));if(value){value->mAnimationRigScriptObj=nullptr;JSObjectSetPrivate(object,nullptr);value->release();}}
%#define RIG_SAVE(cppObj,obj) cppObj->mAnimationRigScriptObj=obj
%#else
AnimationRigWrap::AnimationRigWrap(SCRIPT_ARGS):cppPtr_(New_AnimationRig(args)){}
AnimationRigWrap::~AnimationRigWrap(){if(cppPtr_){cppPtr_->mAnimationRigScriptObj.Reset();cppPtr_->release();}}
AnimationRig* New_AnimationRig(SCRIPT_ARGS);
%#define RIG_SAVE(cppObj,obj) cppObj->mAnimationRigScriptObj.Reset(isolate,obj);cppObj->mAnimationRigScriptObj.SetWeak()
%#endif
WRAPPER_INITIALIZER_IMPL_REFCOUNTED_CUSTOM(AnimationRig,RIG_SAVE(cppObj,obj);cppObj->addRef())
    EXPORT_FINALIZED_CLASS_SYMBOLS("AnimationRig",AnimationRig,AnimationRig_finalize, , ,
        HAS_SERIALIZABLE_METHODS(AnimationRig)
        HAS_METHOD(AnimationRig,"isPresent",IsPresent)
        HAS_METHOD(AnimationRig,"isAttached",IsAttached)
        HAS_METHOD(AnimationRig,"isEditable",IsEditable)
        HAS_METHOD(AnimationRig,"isProcedural",IsProcedural)
        HAS_METHOD(AnimationRig,"getBoneCount",GetBoneCount)
        HAS_METHOD(AnimationRig,"getBoneNames",GetBoneNames)
        HAS_METHOD(AnimationRig,"getBoneDefinition",GetBoneDefinition)
        HAS_METHOD(AnimationRig,"_editBone",EditBone)
        HAS_METHOD(AnimationRig,"removeBone",RemoveBone)
        HAS_METHOD(AnimationRig,"clone",Clone)
    );
END
%#ifndef PDG_USING_JAVASCRIPT_CORE
AnimationRig* New_AnimationRig(SCRIPT_ARGS){if(s_AnimationRig_InNewFromCpp)return nullptr;auto* isolate=args.GetIsolate();auto* value=new AnimationRig();value->addRef();value->mAnimationRigScriptObj.Reset(isolate,args.This());value->mAnimationRigScriptObj.SetWeak();return value;}
%#endif
%#undef RIG_SAVE
SERIALIZABLE_BASE_CLASS_IMPL(AnimationRig)
METHOD_IMPL(AnimationRig,IsPresent)
    METHOD_SIGNATURE("",boolean,0,());REQUIRE_ARG_COUNT(0);RETURN_BOOL(self->isPresent());
END
METHOD_IMPL(AnimationRig,IsAttached)
    METHOD_SIGNATURE("",boolean,0,());REQUIRE_ARG_COUNT(0);RETURN_BOOL(self->isAttached());
END
METHOD_IMPL(AnimationRig,IsEditable)
    METHOD_SIGNATURE("",boolean,0,());REQUIRE_ARG_COUNT(0);RETURN_BOOL(self->isEditable());
END
METHOD_IMPL(AnimationRig,IsProcedural)
    METHOD_SIGNATURE("",boolean,0,());REQUIRE_ARG_COUNT(0);RETURN_BOOL(self->isProcedural());
END
METHOD_IMPL(AnimationRig,GetBoneCount)
    METHOD_SIGNATURE("Number of reference Bones.",[number uint],0,());REQUIRE_ARG_COUNT(0);RETURN_UINT32(self->getBoneCount());
END
METHOD_IMPL(AnimationRig,GetBoneNames)
    METHOD_SIGNATURE("Reference Bone names.",[object Array],0,());REQUIRE_ARG_COUNT(0);
    auto names=self->getBoneNames();
%#ifdef PDG_USING_JAVASCRIPT_CORE
    auto result=JSObjectMakeArray(ctx,0,nullptr,exception);for(size_t i=0;i<names.size();++i)JSObjectSetPropertyAtIndex(ctx,result,i,STR2VAL(names[i].c_str()),exception);
%#else
    auto result=v8::Array::New(isolate);for(size_t i=0;i<names.size();++i)(void)result->Set(isolate->GetCurrentContext(),i,STR2VAL(names[i].c_str())).ToChecked();
%#endif
    RETURN_OBJECT(result);
END
DECLARE_SYMBOL(x);
DECLARE_SYMBOL(y);
DECLARE_SYMBOL(rotation);
DECLARE_SYMBOL(scaleX);
DECLARE_SYMBOL(scaleY);
DECLARE_SYMBOL(alpha);
DECLARE_SYMBOL(length);
DECLARE_SYMBOL(parent);
METHOD_IMPL(AnimationRig,GetBoneDefinition)
    METHOD_SIGNATURE("Copy a Bone reference definition.",object,1,(string name));REQUIRE_ARG_COUNT(1);REQUIRE_STRING_ARG(1,name);
    try{const auto b=self->getBoneDefinition(name);OBJECT_REF result=OBJECT_CREATE_EMPTY(0);
    OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(x),NUM2VAL(b.reference.x));
    OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(y),NUM2VAL(b.reference.y));
    OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(rotation),NUM2VAL(b.reference.rotation));
    OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(scaleX),NUM2VAL(b.reference.scaleX));
    OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(scaleY),NUM2VAL(b.reference.scaleY));
    OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(alpha),NUM2VAL(b.reference.alpha));
    OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(length),NUM2VAL(b.length));
    const auto names=self->getBoneNames();OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(parent),STR2VAL(b.parent==animation_NoBone?"":names.at(b.parent).c_str()));RETURN_OBJECT(result);
    }catch(const std::exception& error){THROW_ERR(error.what());}
END
METHOD_IMPL(AnimationRig,EditBone)
    METHOD_SIGNATURE("Internal definition transport.",[this],10,(string name,string parent,number x,number y,number rotation,number scaleX,number scaleY,number alpha,number length,boolean replace));
    REQUIRE_ARG_COUNT(10);REQUIRE_STRING_ARG(1,name);REQUIRE_STRING_ARG(2,parent);REQUIRE_NUMBER_ARG(3,x);REQUIRE_NUMBER_ARG(4,y);REQUIRE_NUMBER_ARG(5,rotation);REQUIRE_NUMBER_ARG(6,sx);REQUIRE_NUMBER_ARG(7,sy);REQUIRE_NUMBER_ARG(8,alpha);REQUIRE_NUMBER_ARG(9,length);REQUIRE_BOOL_ARG(10,replace);
    try{AnimationTransform t{x,y,rotation,sx,sy,alpha};if(replace)self->setBoneDefinition(name,parent,t,length);else self->createBone(name,parent,t,length);RETURN_THIS;}catch(const std::exception& error){THROW_ERR(error.what());}
END
METHOD_IMPL(AnimationRig,RemoveBone)
    METHOD_SIGNATURE("Remove a reference Bone and optionally its descendants.",[this],2,(string name,boolean includeDescendants = false));REQUIRE_ARG_MIN_COUNT(1);REQUIRE_STRING_ARG(1,name);OPTIONAL_BOOL_ARG(2,descendants,false);
    try{self->removeBone(name,descendants);RETURN_THIS;}catch(const std::exception& error){THROW_ERR(error.what());}
END
METHOD_IMPL(AnimationRig,Clone)
    METHOD_SIGNATURE("Create a detached, independently editable definition copy.",[object AnimationRig*],0,());REQUIRE_ARG_COUNT(0);
    try{std::unique_ptr<AnimationRig,void(*)(AnimationRig*)> owned(self->clone(),[](AnimationRig* p){p->release();});auto* result=owned.get();RETURN_CPP_OBJECT(result,AnimationRig);}catch(const std::exception& error){THROW_ERR(error.what());}
END
}
// @pdg-class {"name":"AnimationRig","mixins":["ISerializable"],"construction":{"kind":"public"},"native_binding":{"ownership":"retained","browser":{"generate":true,"constructors":[{"types":[],"public":true}],"defaults":{"exceptions":"javascript","arguments":"idl"}}}}
// @pdg-member {"name":"AnimationRig.AnimationRig","type":"constructor","native":true,"brief":"Create an empty editable skeleton definition.","returns":"object AnimationRig","params":[]}
// @pdg-member {"name":"AnimationRig.clone","native_binding":{"adapter":"AnimationRig.clone"}}

// @pdg-member {"name":"AnimationRig.getBoneDefinition","native_binding":{"adapter":"AnimationRig.getBoneDefinition"}}

// @pdg-member {"name":"AnimationRig.serialize","native_binding":{"adapter":"AnimationRig.serialize"}}

// @pdg-member {"name":"AnimationRig.deserialize","native_binding":{"adapter":"AnimationRig.deserialize"}}

// @pdg-member {"name":"AnimationRig.getSerializedSize","native_binding":{"adapter":"AnimationRig.getSerializedSize"}}

// @pdg-member {"name":"AnimationRig.getBoneNames","native_binding":{"adapter":"AnimationRig.getBoneNames"}}
