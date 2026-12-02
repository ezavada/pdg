// -----------------------------------------------
// animated.cpp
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
%#include "pdg/sys/animationrecorder.h"
%#include "../../common/animation/particle_trail_options.h"

namespace pdg {

// ========================================================================================
//MARK: Custom Easing Functions
// ========================================================================================

#define SETUP_CUSTOM_EASING(n) CR \
  float customEasing##n(double ut, float b, float c, double ud) {	CR \
	return CallScriptEasingFunc(n, ut, b, c, ud);					    CR \
  }

SETUP_CUSTOM_EASING(0)
SETUP_CUSTOM_EASING(1)
SETUP_CUSTOM_EASING(2)
SETUP_CUSTOM_EASING(3)
SETUP_CUSTOM_EASING(4)
SETUP_CUSTOM_EASING(5)
SETUP_CUSTOM_EASING(6)
SETUP_CUSTOM_EASING(7)
SETUP_CUSTOM_EASING(8)
SETUP_CUSTOM_EASING(9)

// EasingFunc gEasingFunctions[NUM_EASING_FUNCTIONS] = {
// 	EASING_FUNC_LIST
// };
//
// int gNumCustomEasings = 0;

// ========================================================================================
//MARK: IAnimationHelper
//MARK: AnimatedBase
// ========================================================================================


%#ifdef PDG_USING_JAVASCRIPT_CORE
static void AnimatedBase_finalize(JSObjectRef object) {
    auto* value=static_cast<AnimatedBase*>(JSObjectGetPrivate(object));
    if(value) { value->mAnimatedScriptObj=nullptr; value->release(); }
    JSObjectSetPrivate(object,nullptr);
}
%#endif
WRAPPER_INITIALIZER_IMPL_REFCOUNTED_CUSTOM(AnimatedBase,
  OBJECT_SAVE_WEAK(cppObj->mAnimatedScriptObj, obj); cppObj->addRef())
    EXPORT_FINALIZED_CLASS_SYMBOLS("Animated", AnimatedBase, AnimatedBase_finalize, , ,
		HAS_ANIMATED_METHODS(AnimatedBase)

%#ifndef PDG_NO_SOUND CR
        HAS_METHOD(AnimatedBase, "getDrawingSoundEmitter", GetDrawingSoundEmitter)
%#endif CR
    );
	END

ANIMATED_BASE_CLASS_IMPL(AnimatedBase)
%#ifndef PDG_NO_SOUND
METHOD_IMPL(AnimatedBase, GetDrawingSoundEmitter)
    METHOD_SIGNATURE("Retrieve an emitter from an explicit Drawing audio instance", [object SoundEmitter*], 1, (string name, [number uint] occurrence = 0));
    try {REQUIRE_STRING_ARG(1,name);OPTIONAL_UINT32_ARG(2,occurrence,0);RETURN_CPP_OBJECT(self->getDrawingSoundEmitter(name,occurrence),SoundEmitter);}
    catch(const std::exception& error){THROW_ERR(error.what());}
END
%#endif
// @pdg-member {"name":"Animated.getDrawingSoundEmitter","native_binding":{"allow_raw_pointers":true,"browser":{"wrapper":{"kind":"arguments"}}}}
// @pdg-contract {"name":"Animated.getDrawingSoundEmitter","value":{"returns":{"type":"object SoundEmitter","nullable":true}}}

CLEANUP_IMPL(AnimatedBase)

%#ifdef PDG_USING_JAVASCRIPT_CORE
CPP_UNMANAGED_CONSTRUCTOR_IMPL(AnimatedBase, )
%#else
AnimatedBaseWrap::AnimatedBaseWrap(SCRIPT_ARGS) : cppPtr_(New_AnimatedBase(args)) {}
AnimatedBaseWrap::~AnimatedBaseWrap() { if(cppPtr_) { cppPtr_->mAnimatedScriptObj.Reset(); cppPtr_->release(); cppPtr_=nullptr; } }
AnimatedBase* New_AnimatedBase(SCRIPT_ARGS) {
    if(s_AnimatedBase_InNewFromCpp) return nullptr;
    auto* isolate=args.GetIsolate();
%#endif
    auto* value=new AnimatedBase();
    %#ifdef PDG_USING_V8
    value->addRef(); OBJECT_SAVE_WEAK(value->mAnimatedScriptObj,THIS);
    %#endif
    return value;
	END

%#ifdef PDG_USING_JAVASCRIPT_CORE
static void Troupe_finalize(JSObjectRef object) {
    auto* value=static_cast<Troupe*>(JSObjectGetPrivate(object));
    if(value) { value->mAnimatedScriptObj=nullptr; value->release(); }
    JSObjectSetPrivate(object,nullptr);
}
%#endif
WRAPPER_INITIALIZER_IMPL_REFCOUNTED_FACTORY(Troupe, "SpriteLayer.createTroupe", OBJECT_SAVE_WEAK(cppObj->mAnimatedScriptObj,obj); cppObj->addRef())
    EXPORT_DERIVED_CLASS_SYMBOLS("Troupe", Troupe, AnimatedBase, Troupe_finalize, , ,
        HAS_ANIMATED_METHODS(Troupe)
        HAS_METHOD(Troupe, "_recordAnimationCommand", RecordCommand)

        HAS_METHOD(Troupe,"setLayer",SetLayer)
        HAS_METHOD(Troupe,"getLayer",GetLayer)
        HAS_METHOD(Troupe, "add", Add)
        HAS_METHOD(Troupe, "remove", Remove)
        HAS_METHOD(Troupe, "clear", Clear)
        HAS_METHOD(Troupe, "contains", Contains)
        HAS_METHOD(Troupe, "getMemberCount", GetMemberCount)
        HAS_METHOD(Troupe,"getNthMember",GetNthMember)
    );
    END
%#ifdef PDG_USING_JAVASCRIPT_CORE
CPP_UNMANAGED_CONSTRUCTOR_IMPL(Troupe, )
%#else
TroupeWrap::TroupeWrap(SCRIPT_ARGS) : cppPtr_(New_Troupe(args)) {}
TroupeWrap::~TroupeWrap() { if(cppPtr_) { cppPtr_->mAnimatedScriptObj.Reset(); cppPtr_->release(); cppPtr_=nullptr; } }
Troupe* New_Troupe(SCRIPT_ARGS) {
    if(s_Troupe_InNewFromCpp) return nullptr;
%#endif
    SETUP_NON_SCRIPT_CALL;
    SAVE_TYPE_ERR("Use SpriteLayer.createTroupe()"); return nullptr;
    END
ANIMATED_BASE_CLASS_IMPL(Troupe)
METHOD_IMPL(Troupe, RecordCommand)
#include "animation_recorder_body.inc"
END

METHOD_IMPL(Troupe,SetLayer)
    METHOD_SIGNATURE("Transfer this Troupe and its members to a Scene-owned layer.", [this], 1, ([object SpriteLayer*] layer));
    REQUIRE_CPP_OBJECT_ARG(1,layer,SpriteLayer);
    try {self->setLayer(layer);RETURN_THIS;}catch(const std::exception& error){THROW_ERR(error.what());}
END
METHOD_IMPL(Troupe,GetLayer)
    METHOD_SIGNATURE("Return this Troupe's owning layer.", [object SpriteLayer*], 0, ());
    RETURN_CPP_OBJECT(self->getLayer(),SpriteLayer);
END
METHOD_IMPL(Troupe, Add)
    METHOD_SIGNATURE("Add a borrowed animation target or nested Troupe.", [this], 1, ([object Animated&] member));
    REQUIRE_ARG_COUNT(1);
%#ifdef PDG_USING_V8
    auto* member=V8_GetAnimationTarget(isolate,ARGV[0]);
%#else
    auto* member=JSC_GetAnimationTarget(ctx,ARGV[0]);
%#endif
    if(!member) { THROW_TYPE_ERR("Expected an Animated target"); RETURN_NULL; }
    try { self->add(*member); RETURN_THIS; }
    catch(const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(Troupe, Remove)
    METHOD_SIGNATURE("Remove a direct member from the collection.", [this], 1, ([object Animated&] member));
    REQUIRE_ARG_COUNT(1);
%#ifdef PDG_USING_V8
    auto* member=V8_GetAnimationTarget(isolate,ARGV[0]);
%#else
    auto* member=JSC_GetAnimationTarget(ctx,ARGV[0]);
%#endif
    if(!member) { THROW_TYPE_ERR("Expected an Animated target"); RETURN_NULL; }
    try { self->remove(*member); RETURN_THIS; }
    catch(const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(Troupe, Clear)
    METHOD_SIGNATURE("Remove every direct member.", [this], 0, ());
    REQUIRE_ARG_COUNT(0);
    try { self->clear(); RETURN_THIS; }
    catch(const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(Troupe, Contains)
    METHOD_SIGNATURE("Test direct or nested membership.", boolean, 1, ([object Animated const&] member));
    REQUIRE_ARG_COUNT(1);
%#ifdef PDG_USING_V8
    auto* member=V8_GetAnimationTarget(isolate,ARGV[0]);
%#else
    auto* member=JSC_GetAnimationTarget(ctx,ARGV[0]);
%#endif
    if(!member) { THROW_TYPE_ERR("Expected an Animated target"); RETURN_NULL; }
    RETURN_BOOL(self->contains(*member));
    END
METHOD_IMPL(Troupe,GetNthMember)
    METHOD_SIGNATURE("Get a live direct member by insertion order; null outside the collection.", [object Animated*], 1, ([number int] index));
    REQUIRE_INT32_ARG(1,index);auto* member=self->getNthMember(index);
    if(!member){RETURN_NULL;}
%#ifdef PDG_USING_V8
    if(!member->mAnimatedScriptObj.IsEmpty()){RETURN_OBJECT(v8::Local<v8::Object>::New(isolate,member->mAnimatedScriptObj));}
%#else
    if(member->mAnimatedScriptObj){RETURN_OBJECT(member->mAnimatedScriptObj);}
%#endif
    if(auto* value=dynamic_cast<Troupe*>(member)){RETURN_NEW_CPP_OBJECT(value,Troupe);}
    if(auto* value=dynamic_cast<Sprite*>(member)){RETURN_NEW_CPP_OBJECT(value,Sprite);}
    if(auto* value=dynamic_cast<Part*>(member)){RETURN_NEW_CPP_OBJECT(value,Part);}
    if(auto* value=dynamic_cast<Particle*>(member)){RETURN_NEW_CPP_OBJECT(value,Particle);}
    if(auto* value=dynamic_cast<ParticleEmitter*>(member)){RETURN_NEW_CPP_OBJECT(value,ParticleEmitter);}
    if(auto* value=dynamic_cast<Camera*>(member)){RETURN_NEW_CPP_OBJECT(value,Camera);}
    if(auto* value=dynamic_cast<IKTarget*>(member)){RETURN_NEW_CPP_OBJECT(value,IKTarget);}
    if(auto* value=dynamic_cast<AnimatedAttributesBase*>(member)){RETURN_NEW_CPP_OBJECT(value,AnimatedAttributesBase);}
    if(auto* value=dynamic_cast<Bone*>(member)){RETURN_NEW_CPP_OBJECT(value,Bone);}
%#ifndef PDG_NO_SOUND
    if(auto* value=dynamic_cast<SoundGroup*>(member)){RETURN_NEW_CPP_OBJECT(value,SoundGroup);}
%#endif
%#ifndef PDG_NO_SOUND
    if(auto* value=dynamic_cast<SoundEmitter*>(member)){RETURN_NEW_CPP_OBJECT(value,SoundEmitter);}
%#endif
    RETURN_NEW_CPP_OBJECT(member,AnimatedBase);
END
METHOD_IMPL(Troupe, GetMemberCount)
    METHOD_SIGNATURE("Return the number of live direct members.", [number int], 0, ());
    REQUIRE_ARG_COUNT(0); RETURN_UINT32(self->getMemberCount());
    END
CLEANUP_IMPL(Troupe)

} // namespace pdg

/* @pdg-schema
{
  "name": "AnimationContactState",
  "value": {
    "kind": "record",
    "description": "An independent contact position and influence sample.",
    "fields": {
      "x": {
        "type": "number",
        "description": "Horizontal position in owning-layer coordinates."
      },
      "y": {
        "type": "number",
        "description": "Vertical position in owning-layer coordinates."
      },
      "influence": {
        "type": "number",
        "description": "Remaining influence, from zero to one."
      },
      "locked": {
        "type": "boolean",
        "description": "Whether the target currently holds a contact lock."
      }
    }
  }
}
*/

/* @pdg-member
{
  "name": "Animated.Animated",
  "type": "constructor",
  "params": [],
  "returns": "object Animated",
  "brief": "Create a Animated instance."
}
*/

// @pdg-class {"name":"Animated","native_binding":{"ownership":"retained","browser":{"base":null,"generate":true,"constructors":[{"types":[]}],"support_bindings":[{"name":"_addBrowserAnimationHelper","symbol":"pdg::browserAddHelper"},{"name":"_removeBrowserAnimationHelper","symbol":"pdg::browserRemoveHelper"},{"name":"getMyClassTag","symbol":"pdg::AnimatedBase::getMyClassTag"},{"name":"_animationIdentity","symbol":"pdg::browserAnimationIdentity"},{"name":"_moveToTimed","symbol":"pdg::AnimatedBase::moveTo","signature":"pdg::AnimatedBase&(const pdg::Point&, double, pdg::EasingFunc)","returns":"this","browser":{"exceptions":"javascript"}},{"name":"_moveByTimed","symbol":"pdg::AnimatedBase::moveBy","signature":"pdg::AnimatedBase&(const pdg::Offset&, double, pdg::EasingFunc)","returns":"this","browser":{"exceptions":"javascript"}},{"name":"_growTimed","symbol":"pdg::AnimatedBase::grow","signature":"pdg::AnimatedBase&(float, double, pdg::EasingFunc)","returns":"this","browser":{"exceptions":"javascript"}},{"name":"_rotateToTimed","symbol":"pdg::AnimatedBase::rotateTo","signature":"pdg::AnimatedBase&(float, double, pdg::EasingFunc, int)","returns":"this","browser":{"exceptions":"javascript"}},{"name":"_rotateByTimed","symbol":"pdg::AnimatedBase::rotateBy","signature":"pdg::AnimatedBase&(float, double, pdg::EasingFunc, int)","returns":"this","browser":{"exceptions":"javascript"}},{"name":"_stretchTimed","symbol":"pdg::AnimatedBase::stretch","signature":"pdg::AnimatedBase&(float, float, double, pdg::EasingFunc)","returns":"this","browser":{"exceptions":"javascript"}},{"name":"_resizeByTimed","symbol":"pdg::AnimatedBase::resizeBy","signature":"pdg::AnimatedBase&(float, float, double, pdg::EasingFunc)","returns":"this","browser":{"exceptions":"javascript"}}],"defaults":{"exceptions":"javascript"}}}}

// @pdg-member {"name":"Animated.setLocation","native_binding":{"signature":"pdg::AnimatedBase&(const pdg::Point&)"}}

// @pdg-member {"name":"Animated.setSize","native_binding":{"signature":"pdg::AnimatedBase&(float, float)"}}

// @pdg-member {"name":"Animated.setMovement","native_binding":{"signature":"pdg::AnimatedBase&(const pdg::Vector&)"}}

// @pdg-member {"name":"Animated.setScale","native_binding":{"signature":"pdg::AnimatedBase&(float, float)"}}

// @pdg-member {"name":"Animated.moveTo","native_binding":{"signature":"pdg::AnimatedBase&(const pdg::Point&)"}}

// @pdg-member {"name":"Animated.moveBy","native_binding":{"signature":"pdg::AnimatedBase&(const pdg::Offset&)"}}

// @pdg-member {"name":"Animated.resizeBy","native_binding":{"signature":"pdg::AnimatedBase&(float, float)"}}

// @pdg-member {"name":"Animated.grow","native_binding":{"signature":"pdg::AnimatedBase&(float)"}}

// @pdg-member {"name":"Animated.stretch","native_binding":{"signature":"pdg::AnimatedBase&(float, float)"}}

// @pdg-member {"name":"Animated.rotateTo","native_binding":{"signature":"pdg::AnimatedBase&(float)"}}

// @pdg-member {"name":"Animated.rotateBy","native_binding":{"signature":"pdg::AnimatedBase&(float)"}}

// @pdg-member {"name":"Animated.addAnimationHelper","native_binding":{"browser":{"generate":false}}}

// @pdg-member {"name":"Animated.removeAnimationHelper","native_binding":{"browser":{"generate":false}}}

// @pdg-schema {"name":"EasingFunction","value":{"kind":"alias","value":{"type":"number int"},"description":"A PDG easing constant identifying a built-in easing function.","native_binding":{"type":"pdg::EasingFunc","browser":{"argument":"native"}}}}

// @pdg-class {"name":"Troupe","iterable":{"element_type":"object Animated"},"construction":{"kind":"factory","access":"SpriteLayer.createTroupe"},"native_binding":{"ownership":"retained","browser":{"base":"pdg::AnimatedBase","generate":true,"constructors":[],"defaults":{"exceptions":"javascript"}}}}

namespace pdg {
%#ifdef PDG_USING_JAVASCRIPT_CORE
Gear* New_Gear(SCRIPT_ARGS) { return nullptr; }
static void Gear_finalize(JSObjectRef object) {
    auto* gear=static_cast<Gear*>(JSObjectGetPrivate(object));
    if(gear){gear->mGearScriptObj=nullptr;JSObjectSetPrivate(object,nullptr);gear->release();}
}
%#define GEAR_SAVE_WEAK(cppObj,obj) cppObj->mGearScriptObj=obj
%#else
%#define GEAR_SAVE_WEAK(cppObj,obj) cppObj->mGearScriptObj.Reset(isolate,obj);cppObj->mGearScriptObj.SetWeak()
GearWrap::GearWrap(SCRIPT_ARGS):cppPtr_(nullptr){}
GearWrap::~GearWrap(){if(cppPtr_){cppPtr_->mGearScriptObj.Reset();cppPtr_->release();cppPtr_=nullptr;}}
%#endif
WRAPPER_INITIALIZER_IMPL_REFCOUNTED_FACTORY(Gear,"pdg.gear", GEAR_SAVE_WEAK(cppObj,obj);cppObj->addRef())
    EXPORT_FINALIZED_CLASS_SYMBOLS("Gear", Gear, Gear_finalize, , ,
        HAS_METHOD(Gear,"_control",Control)
        HAS_METHOD(Gear,"isActive",IsActive)
        HAS_METHOD(Gear,"getError",GetError)
        HAS_METHOD(Gear,"dispose",Dispose)
    );
    END
%#undef GEAR_SAVE_WEAK
METHOD_IMPL(Gear, Control)
    METHOD_SIGNATURE("Internal gear attribute transport.", array, 2, ([number int] operation, array values));
    try{
        REQUIRE_ARG_COUNT(2);REQUIRE_NUMBER_ARG(1,operation);
        std::vector<double> input;
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        if(!JSValueIsArray(ctx,ARGV[1]))throw std::invalid_argument("Expected joint values");
        auto array=JSValueToObject(ctx,ARGV[1],exception);auto key=JSStringCreateWithUTF8CString("length");double size=JSValueToNumber(ctx,JSObjectGetProperty(ctx,array,key,exception),exception);JSStringRelease(key);
        if(*exception||size>50000)throw std::invalid_argument("Invalid joint array");
        for(unsigned i=0;i<size;++i){auto v=JSObjectGetPropertyAtIndex(ctx,array,i,exception);if(*exception||!JSValueIsNumber(ctx,v))throw std::invalid_argument("Invalid joint number");input.push_back(JSValueToNumber(ctx,v,exception));}
        %#else
        if(!ARGV[1]->IsArray())throw std::invalid_argument("Expected joint values");auto array=ARGV[1].As<v8::Array>();if(array->Length()>50000)throw std::invalid_argument("Joint array too large");
        for(unsigned i=0;i<array->Length();++i){v8::Local<v8::Value> v;if(!array->Get(isolate->GetCurrentContext(),i).ToLocal(&v)||!v->IsNumber())throw std::invalid_argument("Invalid joint number");input.push_back(v.As<v8::Number>()->Value());}
        %#endif
        if(!std::isfinite(operation)||operation!=std::floor(operation)||operation<0||operation>100)throw std::invalid_argument("Invalid joint operation");
        auto output=self->scriptControl(int(operation),input);
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        auto result=JSObjectMakeArray(ctx,0,nullptr,exception);for(unsigned i=0;i<output.size();++i)JSObjectSetPropertyAtIndex(ctx,result,i,JSValueMakeNumber(ctx,output[i]),exception);RETURN_OBJECT(result);
        %#else
        auto result=v8::Array::New(isolate,output.size());for(unsigned i=0;i<output.size();++i)(void)result->Set(isolate->GetCurrentContext(),i,v8::Number::New(isolate,output[i])).ToChecked();RETURN_OBJECT(result);
        %#endif
    }catch(const std::exception& error){THROW_ERR(error.what());}
    END

METHOD_IMPL(Gear, IsActive)
    METHOD_SIGNATURE("Whether the rotation coupling is active.", boolean, 0, ());
    REQUIRE_ARG_COUNT(0);RETURN_BOOL(self->isActive());
    END
METHOD_IMPL(Gear, GetError)
    METHOD_SIGNATURE("Read the last coupling error.", string, 0, ());
    REQUIRE_ARG_COUNT(0);RETURN_STRING(self->getError().c_str());
    END
METHOD_IMPL(Gear, Dispose)
    METHOD_SIGNATURE("Release the rotation coupling and its endpoints.", undefined, 0, ());
    REQUIRE_ARG_COUNT(0);self->dispose();NO_RETURN;
    END
FUNCTION_IMPL(CreateGear)
    METHOD_SIGNATURE("Internal gear factory.", [object Gear*], 7, ([object Animated*] source, [object Animated*] target, number ratio, number phase, number maxTorque, [number int] mode, boolean capturePhase));
    try {
        REQUIRE_ARG_COUNT(7);REQUIRE_NUMBER_ARG(3,ratio);REQUIRE_NUMBER_ARG(4,phase);REQUIRE_NUMBER_ARG(5,maxTorque);REQUIRE_INT32_ARG(6,mode);REQUIRE_BOOL_ARG(7,capturePhase);
%#ifdef PDG_USING_V8
        auto* source=V8_GetAnimationTarget(isolate,ARGV[0]);auto* target=V8_GetAnimationTarget(isolate,ARGV[1]);
%#else
        auto* source=JSC_GetAnimationTarget(ctx,ARGV[0]);auto* target=JSC_GetAnimationTarget(ctx,ARGV[1]);
%#endif
        auto* result=gearFromParameters(source,target,ratio,phase,maxTorque,mode,capturePhase);RETURN_CPP_OBJECT(result,Gear);
    }catch(const std::exception& error){THROW_ERR(error.what());}
    END
}
// @pdg-class {"name":"Gear","construction":{"kind":"factory","access":"pdg.gear"},"native_binding":{"type":"pdg::Gear","ownership":"retained","browser":{"generate":true,"base":null,"constructors":[]}}}
// @pdg-member {"name":"pdg._createGear","type":"function","native":true,"params":[{"name":"source","type":"object Animated","native_qualifiers":{"indirection":"pointer","const":false}},{"name":"target","type":"object Animated","native_qualifiers":{"indirection":"pointer","const":false}},{"name":"ratio","type":"number"},{"name":"phase","type":"number"},{"name":"maxTorque","type":"number"},{"name":"mode","type":"number int"},{"name":"capturePhase","type":"boolean"}],"returns":"object Gear","native_return_qualifiers":{"indirection":"pointer","const":false},"native_binding":{"symbol":"pdg::browserGearFactory","allow_raw_pointers":true,"browser":{"generate":true}},"internal":true}

namespace pdg {
%#ifdef PDG_USING_JAVASCRIPT_CORE
IKController* New_IKController(SCRIPT_ARGS) { return nullptr; }
static void IKController_finalize(JSObjectRef object) {
    auto* controller=static_cast<IKController*>(JSObjectGetPrivate(object));
    if(controller){controller->mIKControllerScriptObj=nullptr;JSObjectSetPrivate(object,nullptr);controller->release();}
}
%#define IK_SAVE_WEAK(cppObj,obj) cppObj->mIKControllerScriptObj=obj
%#else
%#define IK_SAVE_WEAK(cppObj,obj) cppObj->mIKControllerScriptObj.Reset(isolate,obj);cppObj->mIKControllerScriptObj.SetWeak()
IKControllerWrap::IKControllerWrap(SCRIPT_ARGS):cppPtr_(nullptr){}
IKControllerWrap::~IKControllerWrap(){if(cppPtr_){cppPtr_->mIKControllerScriptObj.Reset();cppPtr_->release();cppPtr_=nullptr;}}
%#endif
WRAPPER_INITIALIZER_IMPL_REFCOUNTED_FACTORY(IKController,"Sprite.createIK", IK_SAVE_WEAK(cppObj,obj);cppObj->addRef())
    EXPORT_FINALIZED_CLASS_SYMBOLS("IKController", IKController, IKController_finalize, , ,
        HAS_METHOD(IKController,"_control",Control)
        HAS_METHOD(IKController,"isPresent",IsPresent)
        HAS_METHOD(IKController,"getError",GetError)
        HAS_METHOD(IKController,"dispose",Dispose)
    );
    END
%#undef IK_SAVE_WEAK
METHOD_IMPL(IKController, Control)
    METHOD_SIGNATURE("Internal controller attribute transport.", array, 2, ([number int] operation, array values));
    try{
        REQUIRE_ARG_COUNT(2);REQUIRE_NUMBER_ARG(1,operation);
        std::vector<double> input;
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        if(!JSValueIsArray(ctx,ARGV[1]))throw std::invalid_argument("Expected joint values");
        auto array=JSValueToObject(ctx,ARGV[1],exception);auto key=JSStringCreateWithUTF8CString("length");double size=JSValueToNumber(ctx,JSObjectGetProperty(ctx,array,key,exception),exception);JSStringRelease(key);
        if(*exception||size>50000)throw std::invalid_argument("Invalid joint array");
        for(unsigned i=0;i<size;++i){auto v=JSObjectGetPropertyAtIndex(ctx,array,i,exception);if(*exception||!JSValueIsNumber(ctx,v))throw std::invalid_argument("Invalid joint number");input.push_back(JSValueToNumber(ctx,v,exception));}
        %#else
        if(!ARGV[1]->IsArray())throw std::invalid_argument("Expected joint values");auto array=ARGV[1].As<v8::Array>();if(array->Length()>50000)throw std::invalid_argument("Joint array too large");
        for(unsigned i=0;i<array->Length();++i){v8::Local<v8::Value> v;if(!array->Get(isolate->GetCurrentContext(),i).ToLocal(&v)||!v->IsNumber())throw std::invalid_argument("Invalid joint number");input.push_back(v.As<v8::Number>()->Value());}
        %#endif
        if(!std::isfinite(operation)||operation!=std::floor(operation)||operation<0||operation>100)throw std::invalid_argument("Invalid joint operation");
        auto output=self->scriptControl(int(operation),input);
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        auto result=JSObjectMakeArray(ctx,0,nullptr,exception);for(unsigned i=0;i<output.size();++i)JSObjectSetPropertyAtIndex(ctx,result,i,JSValueMakeNumber(ctx,output[i]),exception);RETURN_OBJECT(result);
        %#else
        auto result=v8::Array::New(isolate,output.size());for(unsigned i=0;i<output.size();++i)(void)result->Set(isolate->GetCurrentContext(),i,v8::Number::New(isolate,output[i])).ToChecked();RETURN_OBJECT(result);
        %#endif
    }catch(const std::exception& error){THROW_ERR(error.what());}
    END

METHOD_IMPL(IKController, IsPresent)
    METHOD_SIGNATURE("Whether the IK chain is registered.", boolean, 0, ());
    REQUIRE_ARG_COUNT(0);RETURN_BOOL(self->isPresent());
    END
METHOD_IMPL(IKController, GetError)
    METHOD_SIGNATURE("Read the last IK solve error.", string, 0, ());
    REQUIRE_ARG_COUNT(0);RETURN_STRING(self->getError().c_str());
    END
METHOD_IMPL(IKController, Dispose)
    METHOD_SIGNATURE("Unregister the IK chain and release its Parts.", undefined, 0, ());
    REQUIRE_ARG_COUNT(0);try{self->dispose();NO_RETURN;}catch(const std::exception& error){THROW_ERR(error.what());}
    END
}

// @pdg-class {"name":"IKController","construction":{"kind":"factory","access":"Sprite.createIK"},"native_binding":{"type":"pdg::IKController","ownership":"retained","browser":{"generate":true,"base":null,"constructors":[]}}}

namespace pdg {
%#ifdef PDG_USING_JAVASCRIPT_CORE
IKTarget* New_IKTarget(SCRIPT_ARGS) { return nullptr; }
static void IKTarget_finalize(JSObjectRef object) {
    auto* target = static_cast<IKTarget*>(JSObjectGetPrivate(object));
    if (!target) return;
    target->mIKTargetScriptObj = nullptr;
    target->mAnimatedScriptObj = nullptr;
    JSObjectSetPrivate(object, nullptr);
    target->release();
}
%#define IKTARGET_SAVE_WEAK(cppObj, obj) cppObj->mIKTargetScriptObj = obj; cppObj->mAnimatedScriptObj = obj
%#else
%#define IKTARGET_SAVE_WEAK(cppObj, obj) cppObj->mIKTargetScriptObj.Reset(isolate,obj); cppObj->mIKTargetScriptObj.SetWeak(); cppObj->mAnimatedScriptObj.Reset(isolate,obj); cppObj->mAnimatedScriptObj.SetWeak()
IKTargetWrap::IKTargetWrap(SCRIPT_ARGS) : cppPtr_(nullptr) {}
IKTargetWrap::~IKTargetWrap() {
    if (cppPtr_) {
        cppPtr_->mIKTargetScriptObj.Reset(); cppPtr_->mAnimatedScriptObj.Reset();
        cppPtr_->release(); cppPtr_ = nullptr;
    }
}
%#endif

WRAPPER_INITIALIZER_IMPL_REFCOUNTED_FACTORY(IKTarget, "Part.ik",
    IKTARGET_SAVE_WEAK(cppObj, obj); cppObj->addRef())
    EXPORT_DERIVED_CLASS_SYMBOLS("IKTarget", IKTarget, AnimatedBase, IKTarget_finalize, , ,
        HAS_ANIMATED_METHODS(IKTarget)
        HAS_METHOD(IKTarget,"_activate",Activate)

        HAS_METHOD(IKTarget,"isPresent",IsPresent)
        HAS_METHOD(IKTarget,"hasTarget",HasTarget)
        HAS_METHOD(IKTarget,"getError",GetError)
        HAS_METHOD(IKTarget,"isTargetReached",IsTargetReached)
        HAS_METHOD(IKTarget,"getSpace",GetSpace)
        HAS_METHOD(IKTarget,"setSpace",SetSpace)
        HAS_METHOD(IKTarget,"setPhysicsMode",SetPhysicsMode)
        HAS_METHOD(IKTarget,"clearTarget",ClearTarget)
    );
    END
%#undef IKTARGET_SAVE_WEAK
ANIMATED_BASE_CLASS_IMPL(IKTarget)

METHOD_IMPL(IKTarget, IsPresent)
    METHOD_SIGNATURE("Query endpoint control.", boolean, 0, ());
    REQUIRE_ARG_COUNT(0);RETURN_BOOL(self->isPresent());
    END
METHOD_IMPL(IKTarget, HasTarget)
    METHOD_SIGNATURE("Query endpoint control.", boolean, 0, ());
    REQUIRE_ARG_COUNT(0);RETURN_BOOL(self->hasTarget());
    END
METHOD_IMPL(IKTarget, GetError)
    METHOD_SIGNATURE("Read the endpoint's last solve error, or an empty string.", string, 0, ());
    REQUIRE_ARG_COUNT(0);RETURN_STRING(self->getError().c_str());
    END
METHOD_IMPL(IKTarget, IsTargetReached)
    METHOD_SIGNATURE("Query endpoint control.", boolean, 0, ());
    REQUIRE_ARG_COUNT(0);RETURN_BOOL(self->isTargetReached());
    END
METHOD_IMPL(IKTarget, GetSpace)
    METHOD_SIGNATURE("Read the endpoint coordinate space.", [number int], 0, ());
    REQUIRE_ARG_COUNT(0);RETURN_NUMBER(self->getSpace());
    END
METHOD_IMPL(IKTarget, SetSpace)
    METHOD_SIGNATURE("Select endpoint coordinates before scheduling motion.", [this], 1, ([number int] space));
    REQUIRE_INT32_ARG(1,space);try{self->setSpace(space);RETURN_THIS;}catch(const std::exception& error){THROW_ERR(error.what());}
    END
METHOD_IMPL(IKTarget, ClearTarget)
    METHOD_SIGNATURE("Cancel endpoint motion and restore prior rig control.", [this], 0, (number recoverySeconds = 0.5));
    OPTIONAL_NUMBER_ARG(1,recoverySeconds,.5);try{self->clearTarget(recoverySeconds);RETURN_THIS;}catch(const std::exception& error){THROW_ERR(error.what());}
    END
}
// @pdg-class {"name":"IKTarget","construction":{"kind":"factory","factory":"Part.ik"},"native_binding":{"type":"pdg::IKTarget","ownership":"retained","browser":{"generate":true,"base":"AnimatedBase","constructors":[],"defaults":{"exceptions":"javascript","arguments":"idl"}}}}

namespace pdg {
METHOD_IMPL(IKTarget, Activate)
    METHOD_SIGNATURE("Internal endpoint activation after a target request.", undefined, 1, (boolean orientation));
    REQUIRE_BOOL_ARG(1,orientation);try{self->activate(orientation);NO_RETURN;}catch(const std::exception& error){THROW_ERR(error.what());}
    END
}
// @pdg-member {"name":"IKTarget._activate","type":"function","native":true,"params":[{"name":"orientation","type":"boolean"}],"returns":"undefined","native_binding":{"symbol":"pdg::IKTarget::activate","browser":{"generate":true}},"internal":true}

namespace pdg {
METHOD_IMPL(IKTarget, SetPhysicsMode)
    METHOD_SIGNATURE("Temporarily control this IK prefix using the rig's existing physics settings.", [this], 1, ([number int] mode, number recoverySeconds = 0));
    REQUIRE_INT32_ARG(1,mode);OPTIONAL_NUMBER_ARG(2,seconds,0);try{self->setPhysicsMode(mode,seconds);RETURN_THIS;}catch(const std::exception& error){THROW_ERR(error.what());}
    END
}

// @pdg-member {"name":"Troupe.getLayer","native_binding":{"return_policy":"reference","allow_raw_pointers":true}}
// @pdg-member {"name":"Troupe.setLayer","native_binding":{"return_policy":"reference","allow_raw_pointers":true}}

// @pdg-member {"name":"Troupe.getNthMember","native_binding":{"adapter":"Troupe.getNthMember","browser":{"generate":true}}}
// @pdg-contract {"name":"Troupe.getNthMember","value":{"returns":{"type":"object Animated","nullable":true}}}

// @pdg-member {"name":"Animated._staggerOptions","type":"function","native":true,"params":[{"name":"seconds","type":"number"},{"name":"rows","type":"number uint"},{"name":"columns","type":"number uint"},{"name":"origin","type":"number int"},{"name":"index","type":"number uint"},{"name":"easing","type":"number int"}],"returns":"this","internal":true,"native_binding":{"symbol":"pdg::AnimatedBase::staggerOptions","signature":"pdg::AnimatedBase&(double, unsigned, unsigned, int, unsigned, pdg::EasingFunc)","browser":{"generate":true}}}
// @pdg-member {"name":"Animated.registerAnimatedValue","native_binding":{"adapter":"browser.animatedValueRegister"}}
// @pdg-member {"name":"Animated.animateValueTo","native_binding":{"symbol":"pdg::AnimatedBase::animateValueTo","signature":"pdg::AnimatedBase&(const std::string&, float, double, pdg::EasingFunc)"}}
// @pdg-member {"name":"Animated.animateValueBy","native_binding":{"symbol":"pdg::AnimatedBase::animateValueBy","signature":"pdg::AnimatedBase&(const std::string&, float, double, pdg::EasingFunc)"}}

// @pdg-contract {"name":"Animated.stagger","value":{"params":{"options":{"schema":"StaggerOptions"}}}}

// @pdg-contract {"name":"Animated.registerAnimatedValue","value":{"params":{"getter":{"schema":"AnimatedValueGetter"},"setter":{"schema":"AnimatedValueSetter"},"object":{"builtin":"object"}}}}
