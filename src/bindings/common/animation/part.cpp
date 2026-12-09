// -----------------------------------------------
// part.cpp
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
%#ifdef PDG_USING_JAVASCRIPT_CORE
%#define PROCEDURAL_PARAMETERS JSContextRef ctx, JSValueRef* exception
%#define PROCEDURAL_ARGUMENTS ctx, exception
%#else
%#define PROCEDURAL_PARAMETERS v8::Isolate* isolate
%#define PROCEDURAL_ARGUMENTS isolate
%#endif

static std::vector<double> proceduralBindingValues(PROCEDURAL_PARAMETERS, VALUE input) {
    std::vector<double> values;
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    if(!JSValueIsArray(ctx,input)) { throw std::invalid_argument("Expected procedural array"); }
    auto a=JSValueToObject(ctx,input,exception);auto key=JSStringCreateWithUTF8CString("length");
    double n=JSValueToNumber(ctx,JSObjectGetProperty(ctx,a,key,exception),exception);JSStringRelease(key);
    if(*exception||n>50000) { throw std::invalid_argument("Invalid procedural array"); }
    for(unsigned i=0;i<n;++i){auto item=JSObjectGetPropertyAtIndex(ctx,a,i,exception);if(*exception||!JSValueIsNumber(ctx,item)) { throw std::invalid_argument("Invalid procedural number"); }values.push_back(JSValueToNumber(ctx,item,exception));}
    %#else
    if(!input->IsArray()) { throw std::invalid_argument("Expected procedural array"); }auto a=input.As<v8::Array>();if(a->Length()>50000) { throw std::invalid_argument("Procedural array too long"); }
    for(unsigned i=0;i<a->Length();++i){v8::Local<v8::Value> item;if(!a->Get(isolate->GetCurrentContext(),i).ToLocal(&item)||!item->IsNumber()) { throw std::invalid_argument("Invalid procedural number"); }values.push_back(item.As<v8::Number>()->Value());}
    %#endif
    return values;
}


// Own the script callback independently of transient invocation handles.
struct PartScriptDrawingUpdater {
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    JSGlobalContextRef context;
    JSObjectRef function;
    PartScriptDrawingUpdater(JSContextRef ctx,JSObjectRef callback) : context(JSGlobalContextRetain(JSContextGetGlobalContext(ctx))),function(callback) { JSValueProtect(context,function); }
    ~PartScriptDrawingUpdater(){JSValueUnprotect(context,function);JSGlobalContextRelease(context);}
    %#else
    v8::Isolate* isolate;
    v8::Global<v8::Context> context;
    v8::Global<v8::Function> function;
    PartScriptDrawingUpdater(v8::Isolate* engine,v8::Local<v8::Function> callback) : isolate(engine),context(engine,engine->GetCurrentContext()),function(engine,callback) {}
    %#endif
    void invoke(const PartDrawingUpdate& update) {
        std::vector<double> numbers{update.initial?1.0:0.0,update.cameraFacing.yaw,update.cameraFacing.pitch,update.previousCameraFacing.yaw,update.previousCameraFacing.pitch};
        for(size_t i=0;i<update.bones.size();++i) {
            const auto& now=update.bones[i];const auto& before=update.previousBones[i];
            for(double value:{double(now.bone),now.twist,now.chainTwist,now.broken?1.0:0.0,before.twist,before.chainTwist,before.broken?1.0:0.0})numbers.push_back(value);
        }
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        JSContextRef ctx=context;JSValueRef error=nullptr;
        auto values=JSObjectMakeArray(ctx,0,nullptr,&error);
        for(unsigned i=0;i<numbers.size();++i)JSObjectSetPropertyAtIndex(ctx,values,i,JSValueMakeNumber(ctx,numbers[i]),&error);
        JSValueRef args[]={values};auto result=JSObjectCallAsFunction(ctx,function,nullptr,1,args,&error);
        if(error)throw std::runtime_error("Drawing updater script failed");
        if(JSValueIsString(ctx,result)) { auto value=JSValueToStringCopy(ctx,result,&error);std::string message(JSStringGetMaximumUTF8CStringSize(value),'\0');JSStringGetUTF8CString(value,message.data(),message.size());JSStringRelease(value);throw std::runtime_error(message.c_str()); }
        %#else
        v8::HandleScope handles(isolate);auto ctx=context.Get(isolate);v8::Context::Scope scope(ctx);v8::TryCatch catcher(isolate);
        auto values=v8::Array::New(isolate,numbers.size());
        for(unsigned i=0;i<numbers.size();++i)(void)values->Set(ctx,i,v8::Number::New(isolate,numbers[i])).ToChecked();
        v8::Local<v8::Value> args[]={values},result;
        if(!function.Get(isolate)->Call(ctx,v8::Undefined(isolate),1,args).ToLocal(&result)) {v8::String::Utf8Value message(isolate,catcher.Exception());throw std::runtime_error(*message?*message:"Drawing updater script failed");}
        if(result->IsString()){v8::String::Utf8Value message(isolate,result);throw std::runtime_error(*message?*message:"Drawing updater script failed");}
        %#endif
    }
};

// A wrapper owns one native reference, independently of the Sprite reference.
// Native caches are weak, so they neither pin wrappers nor keep removed Parts alive.
%#ifdef PDG_USING_JAVASCRIPT_CORE
Part* New_Part(SCRIPT_ARGS) { return nullptr; }
static void Part_finalize(JSObjectRef object) {
    auto* part = static_cast<Part*>(JSObjectGetPrivate(object));
    if (!part) return;
    part->mPartScriptObj = nullptr;
    part->mAnimatedScriptObj = nullptr;
    JSObjectSetPrivate(object, nullptr);
    part->release();
}
%#define PART_SAVE_WEAK(cppObj, obj) cppObj->mPartScriptObj = obj; cppObj->mAnimatedScriptObj = obj
%#else
%#define PART_SAVE_WEAK(cppObj, obj) cppObj->mPartScriptObj.Reset(isolate,obj); cppObj->mPartScriptObj.SetWeak(); cppObj->mAnimatedScriptObj.Reset(isolate,obj); cppObj->mAnimatedScriptObj.SetWeak()
PartWrap::PartWrap(SCRIPT_ARGS) : cppPtr_(nullptr) {}
PartWrap::~PartWrap() {
    if (cppPtr_) {
        cppPtr_->mPartScriptObj.Reset(); cppPtr_->mAnimatedScriptObj.Reset();
        cppPtr_->release(); cppPtr_ = nullptr;
    }
}
%#endif

WRAPPER_INITIALIZER_IMPL_REFCOUNTED_FACTORY(Part, "Sprite.createPart",
    PART_SAVE_WEAK(cppObj, obj); cppObj->addRef())
    EXPORT_DERIVED_CLASS_SYMBOLS("Part", Part, AnimatedBase, Part_finalize, , ,
        HAS_ANIMATED_METHODS(Part)
        HAS_METHOD(Part, "_readCollider", ReadCollider)
        HAS_METHOD(Part, "setupCollider", SetupCollider)
        HAS_METHOD(Part, "setupFrameCollider", SetupFrameCollider)
        HAS_METHOD(Part, "setupAnimationCollider", SetupAnimationCollider)
        HAS_METHOD(Part, "removeCollider", RemoveCollider)
        HAS_METHOD(Part, "_readIK", ReadIK)
        HAS_METHOD(Part, "_readPhysics", ReadPhysics)
        HAS_METHOD(Part, "setupPhysicsBody", SetupPhysicsBody)
        HAS_METHOD(Part, "removePhysicsBody", RemovePhysicsBody)

        HAS_METHOD(Part, "getId", GetId)
        HAS_METHOD(Part, "getName", GetName)
        HAS_METHOD(Part, "getJoint", GetJoint)
        HAS_METHOD(Part, "getSprite", GetSprite)
        HAS_METHOD(Part, "isAttached", IsAttached)
        HAS_METHOD(Part, "getBoneId", GetBoneId)
        HAS_METHOD(Part, "isBoundToBone", IsBoundToBone)
        HAS_METHOD(Part, "bindToBone", BindToBone)
        HAS_METHOD(Part, "unbindFromBone", UnbindFromBone)
        HAS_METHOD(Part, "getParentPart", GetParentPart)
        HAS_METHOD(Part, "setParentPart", SetParentPart)

        HAS_METHOD(Part, "attachSprite", AttachSprite)
        HAS_METHOD(Part, "getAttachedSprite", GetAttachedSprite)
        HAS_METHOD(Part, "detachSprite", DetachSprite)
        HAS_METHOD(Part, "getAttachmentError", GetAttachmentError)
        HAS_METHOD(Part, "getTransform", GetTransform)
        HAS_METHOD(Part, "bindToRigObject", BindToRigObject)
        HAS_METHOD(Part, "bindToSocket", BindToSocket)
        HAS_METHOD(Part, "getRigObjectName", GetRigObjectName)
        HAS_METHOD(Part, "getSocketName", GetSocketName)
        HAS_METHOD(Part, "setDrawingUpdater", SetDrawingUpdater)
        HAS_METHOD(Part, "clearDrawingUpdater", ClearDrawingUpdater)
        HAS_METHOD(Part, "hasDrawingUpdater", HasDrawingUpdater)
        HAS_METHOD(Part, "invalidateDrawing", InvalidateDrawing)
        HAS_METHOD(Part, "updateDrawing", UpdateDrawing)
        HAS_METHOD(Part, "getDrawingUpdateError", GetDrawingUpdateError)
        HAS_METHOD(Part, "clearContent", ClearContent)
        HAS_METHOD(Part, "hasContent", HasContent)
%#ifndef PDG_NO_SOUND CR
        HAS_METHOD(Part, "getDrawingSoundEmitter", GetDrawingSoundEmitter)
%#endif CR
        HAS_METHOD(Part, "getContentBounds", GetContentBounds)
%#ifndef PDG_NO_GUI CR
        HAS_METHOD(Part, "setDrawing", SetDrawing)
        HAS_METHOD(Part, "setImage", SetImage)
%#endif CR
    );
    END
%#undef PART_SAVE_WEAK

ANIMATED_BASE_CLASS_IMPL(Part)

METHOD_IMPL(Part, GetId)
    METHOD_SIGNATURE("stable per-Sprite Part ID", [number uint], 0, ()); REQUIRE_ARG_COUNT(0);
    RETURN_UINT32(self->getId());
    END
METHOD_IMPL(Part, GetJoint)
    METHOD_SIGNATURE("Read the shared connection to this element's parent.", [object Joint*], 0, ());
    try { REQUIRE_ARG_COUNT(0); auto* result=self->getJoint(); if(!result){RETURN_NULL;} RETURN_CPP_OBJECT(result,Joint); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END

METHOD_IMPL(Part, GetName)
    METHOD_SIGNATURE("", string, 0, ()); REQUIRE_ARG_COUNT(0); RETURN_STRING(self->getName().c_str());
    END
METHOD_IMPL(Part, GetSprite)
    METHOD_SIGNATURE("owning Sprite, or null after removal", [object Sprite*], 0, ()); REQUIRE_ARG_COUNT(0);
    auto* sprite = self->getSprite(); RETURN_CPP_OBJECT(sprite, Sprite);
    END
METHOD_IMPL(Part, IsAttached)
    METHOD_SIGNATURE("whether a Sprite still owns this Part", boolean, 0, ()); REQUIRE_ARG_COUNT(0);
    RETURN_BOOL(self->isAttached());
    END
METHOD_IMPL(Part, GetBoneId)
    METHOD_SIGNATURE("boneId_None when unbound, detached, or the rig has changed", [number uint], 0, ()); REQUIRE_ARG_COUNT(0);
    RETURN_UINT32(self->getBoneId());
    END
METHOD_IMPL(Part, IsBoundToBone)
    METHOD_SIGNATURE("", boolean, 0, ()); REQUIRE_ARG_COUNT(0); RETURN_BOOL(self->isBoundToBone());
    END
// @pdg-member {"name":"Part.bindToBone","native_binding":{"signature":"pdg::Part&(pdg::BoneId)"}}
METHOD_IMPL(Part, BindToBone)
    METHOD_SIGNATURE("Follow a bone while preserving local offsets.", [this], 1, ([number uint] boneId));
    REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1, boneId);
    if (!std::isfinite(boneId) || boneId < 0 || boneId > boneId_None || std::floor(boneId) != boneId) { THROW_RANGE_ERR("Expected a bone ID"); RETURN_NULL; }
    try { self->bindToBone(static_cast<BoneId>(boneId)); RETURN_THIS; }
    catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Part, UnbindFromBone)
    METHOD_SIGNATURE("Clear authored frame bindings.", [this], 0, ()); REQUIRE_ARG_COUNT(0);
    try { self->unbindFromBone(); RETURN_THIS; }
    catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Part, GetParentPart)
    METHOD_SIGNATURE("explicit parent Part, or null", [object Part*], 0, ()); REQUIRE_ARG_COUNT(0);
    auto* parent = self->getParentPart(); RETURN_CPP_OBJECT(parent, Part);
    END
METHOD_IMPL(Part, SetParentPart)
    METHOD_SIGNATURE("Select an explicit parent Part.", [this], 0, ({ | [object Part*] parent }));
    if (ARGC > 1) { THROW_TYPE_ERR("Expected at most one Part"); RETURN_NULL; }
    try {
        if (ARGC == 0) self->setParentPart(nullptr);
        else { REQUIRE_CPP_OBJECT_ARG(1, parent, Part); self->setParentPart(parent); }
        RETURN_THIS;
    } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
DECLARE_SYMBOL(a); DECLARE_SYMBOL(b); DECLARE_SYMBOL(c); DECLARE_SYMBOL(d);
DECLARE_SYMBOL(tx); DECLARE_SYMBOL(ty);
METHOD_IMPL(Part, GetTransform)
    METHOD_SIGNATURE("affine snapshot with a,b,c,d,tx,ty; world means owning-layer space", object, 0, ([number int] space = partSpace_Local));
    OPTIONAL_NUMBER_ARG(1, space, 0.0);
    if (!std::isfinite(space) || space < 0 || space > 2 || std::floor(space) != space) { THROW_RANGE_ERR("Expected a partSpace integer constant"); RETURN_NULL; }
    try {
        const auto transform = self->getTransform(static_cast<int>(space));
        OBJECT_REF result = OBJECT_CREATE_EMPTY(0);
        OBJECT_SET_PROPERTY_VALUE(result, SYMBOL(a), NUM2VAL(transform.a));
        OBJECT_SET_PROPERTY_VALUE(result, SYMBOL(b), NUM2VAL(transform.b));
        OBJECT_SET_PROPERTY_VALUE(result, SYMBOL(c), NUM2VAL(transform.c));
        OBJECT_SET_PROPERTY_VALUE(result, SYMBOL(d), NUM2VAL(transform.d));
        OBJECT_SET_PROPERTY_VALUE(result, SYMBOL(tx), NUM2VAL(transform.tx));
        OBJECT_SET_PROPERTY_VALUE(result, SYMBOL(ty), NUM2VAL(transform.ty));
        RETURN_OBJECT(result);
    } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END

METHOD_IMPL(Part, BindToRigObject)
    METHOD_SIGNATURE("Follow an authored binding.", [this], 1, (string name));
    try {
        REQUIRE_ARG_COUNT(1);
        REQUIRE_STRING_ARG(1, name); self->bindToRigObject(name); RETURN_THIS;
    } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Part, BindToSocket)
    METHOD_SIGNATURE("Follow an authored socket.", [this], 1, (string name));
    try {
        REQUIRE_ARG_COUNT(1);
        REQUIRE_STRING_ARG(1, name); self->bindToSocket(name); RETURN_THIS;
    } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Part, GetRigObjectName)
    METHOD_SIGNATURE("authored frame in the owning Sprite's enabled rig", string, 0, ());
    try {
        REQUIRE_ARG_COUNT(0);
        RETURN_STRING(self->getRigObjectName().c_str());
    } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Part, GetSocketName)
    METHOD_SIGNATURE("authored frame in the owning Sprite's enabled rig", string, 0, ());
    try {
        REQUIRE_ARG_COUNT(0);
        RETURN_STRING(self->getSocketName().c_str());
    } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Part, ClearContent)
    METHOD_SIGNATURE("Remove artwork from the Part.", [this], 0, ());
    REQUIRE_ARG_COUNT(0); self->clearContent(); RETURN_THIS;
    END
METHOD_IMPL(Part, HasContent)
    METHOD_SIGNATURE("whether artwork is associated with the Part", boolean, 0, ());
    REQUIRE_ARG_COUNT(0); RETURN_BOOL(self->hasContent());
    END
METHOD_IMPL(Part, GetContentBounds)
    METHOD_SIGNATURE("current artwork bounds; local means artwork coordinates", [object Rect], 1, ([number int] space = partSpace_Local));
    OPTIONAL_NUMBER_ARG(1, space, 0);
    if (!std::isfinite(space) || space < 0 || space > 2 || std::floor(space) != space) { THROW_RANGE_ERR("Expected a partSpace integer constant"); RETURN_NULL; }
    try { auto bounds=self->getContentBounds(static_cast<int>(space)); RETURN(RECT2VAL(bounds)); }
    catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
%#ifndef PDG_NO_GUI
METHOD_IMPL(Part, SetDrawing)
    METHOD_SIGNATURE("Assign editable Drawing artwork.", [this], 1, ([object Drawing const&] drawing));
    REQUIRE_ARG_COUNT(1); REQUIRE_CPP_OBJECT_ARG(1, drawing, Drawing);
    try { self->setDrawing(*drawing); RETURN_THIS; }
    catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Part, SetImage)
    METHOD_SIGNATURE("Assign an image to a local rectangle.", [this], 2, ([object Image const&] image, [object Rect const&] localBounds));
    REQUIRE_ARG_COUNT(2); REQUIRE_CPP_OBJECT_ARG(1, image, Image); REQUIRE_RECT_ARG(2, bounds);
    try { self->setImage(*image,bounds); RETURN_THIS; }
    catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
%#endif


METHOD_IMPL(Part, AttachSprite)
    METHOD_SIGNATURE("return a new animated mounting Part retaining an independent child Sprite", [object Part*], 1, ({ [object Sprite*] child, [number int] placement = partPlacement_Snap | [object Sprite*] child, [number int] placement, [object Part*] childMount }));
    REQUIRE_ARG_MIN_COUNT(1); REQUIRE_CPP_OBJECT_ARG(1, child, Sprite); OPTIONAL_NUMBER_ARG(2, placement, 0);
    if (!std::isfinite(placement) || placement < 0 || placement > 1 || std::floor(placement)!=placement) { THROW_RANGE_ERR("Expected a partPlacement integer constant"); RETURN_NULL; }
    try {
        Part* childMount=nullptr;
        if (ARGC>2) { REQUIRE_CPP_OBJECT_ARG(3, mount, Part); childMount=mount; }
        auto* result=self->attachSprite(child,static_cast<int>(placement),childMount); RETURN_CPP_OBJECT(result,Part);
    } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Part, GetAttachedSprite)
    METHOD_SIGNATURE("retained child Sprite, or null on an ordinary or detached mounting Part", [object Sprite*], 0, ());
    REQUIRE_ARG_COUNT(0); auto* child=self->getAttachedSprite(); RETURN_CPP_OBJECT(child,Sprite);
    END
METHOD_IMPL(Part, DetachSprite)
    METHOD_SIGNATURE("Release a mounted Sprite.", [this], 0, ());
    REQUIRE_ARG_COUNT(0); self->detachSprite(); RETURN_THIS;
    END
METHOD_IMPL(Part, GetAttachmentError)
    METHOD_SIGNATURE("empty on success; diagnostic when follow placement cannot be represented", string, 0, ());
    REQUIRE_ARG_COUNT(0); RETURN_STRING(self->getAttachmentError().c_str());
    END

METHOD_IMPL(Part, ReadPhysics)
    METHOD_SIGNATURE("optional body or shared NoPhysics; this never creates a body", [object PhysicsBody], 0, ());
    try {
        REQUIRE_ARG_COUNT(0); auto* body=&static_cast<PhysicsBody&>(self->physics); RETURN_CPP_OBJECT(body,PhysicsBody);
    } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Part, SetupPhysicsBody)
    METHOD_SIGNATURE("set up the body, applying mass and inertia on every call", [object PhysicsBody&], 0, (number mass = 1, number momentOfInertia = 1));
    try {
        OPTIONAL_NUMBER_ARG(1,mass,1.0); OPTIONAL_NUMBER_ARG(2,inertia,1.0); auto* body=&self->setupPhysicsBody(mass,inertia); RETURN_CPP_OBJECT(body,PhysicsBody);
    } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Part, RemovePhysicsBody)
    METHOD_SIGNATURE("detach the body; retained references keep their state", undefined, 0, ());
    try {
        REQUIRE_ARG_COUNT(0); self->removePhysicsBody(); NO_RETURN;
    } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Part, ReadCollider)
    METHOD_SIGNATURE("", [object Collider&], 0, ());
    try { REQUIRE_ARG_COUNT(0); auto* result=&static_cast<Collider&>(self->collider); RETURN_CPP_OBJECT(result,Collider); } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Part, SetupCollider)
    METHOD_SIGNATURE("set up the collision geometry association", [object Collider&], 0, ());
    try { REQUIRE_ARG_COUNT(0); auto* result=&self->setupCollider(); RETURN_CPP_OBJECT(result,Collider); } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Part, SetupFrameCollider)
    METHOD_SIGNATURE("Follow current frame collision geometry", [object Collider&], 0, ([number int] mode = frameCollider_AlphaMask, [number int] alphaThreshold = 128));
    try {
        OPTIONAL_NUMBER_ARG(1,modeValue,static_cast<double>(frameCollider_AlphaMask));
        OPTIONAL_NUMBER_ARG(2,threshold,128);
        if(!std::isfinite(modeValue) || modeValue<0 || modeValue>std::numeric_limits<int>::max() || std::floor(modeValue)!=modeValue) {
            THROW_RANGE_ERR("Expected an integer frameCollider mode"); RETURN_NULL;
        }
        const int mode=static_cast<int>(modeValue);
        if((mode!=frameCollider_Bounds && mode!=frameCollider_AlphaMask) || !std::isfinite(threshold) || threshold<1 || threshold>255 || std::floor(threshold)!=threshold) {
            THROW_RANGE_ERR("Expected a frameCollider mode and an integer alpha threshold from 1 to 255"); RETURN_NULL;
        }
        auto* result=&self->setupFrameCollider(mode,threshold); RETURN_CPP_OBJECT(result,Collider);
    } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(Part, SetupAnimationCollider)
    METHOD_SIGNATURE("Follow a named authored collision box", [object Collider&], 1, (string boxName));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_STRING_ARG(1,name); auto* result=&self->setupAnimationCollider(name); RETURN_CPP_OBJECT(result,Collider); }
    catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(Part, RemoveCollider)
    METHOD_SIGNATURE("", undefined, 0, ());
    try { REQUIRE_ARG_COUNT(0); self->removeCollider(); NO_RETURN; } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END

} // namespace pdg

/* @pdg-schema
{
  "name": "AffineTransform",
  "value": {
    "kind": "record",
    "fields": {
      "a": {
        "type": "number"
      },
      "b": {
        "type": "number"
      },
      "c": {
        "type": "number"
      },
      "d": {
        "type": "number"
      },
      "tx": {
        "type": "number"
      },
      "ty": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Part.getTransform",
  "value": {
    "returns": {
      "schema": "AffineTransform",
      "ownership": "owned",
      "copy": true
    }
  }
}
*/

namespace pdg {
METHOD_IMPL(Part, SetDrawingUpdater)
    METHOD_SIGNATURE("install a cached drawing updater", [this], 2, ([function PartDrawingUpdateCallback] callback, [object PartDrawingUpdateOptions] options));
    REQUIRE_ARG_COUNT(3);REQUIRE_FUNCTION_ARG(1,callback);REQUIRE_RECT_ARG(3,bounds);
    try {
        const auto values=proceduralBindingValues(PROCEDURAL_ARGUMENTS,ARGV[1]);std::vector<BoneId> bones;
        for(double value:values){if(!std::isfinite(value)||value<0||value>=4294967295.0||value!=std::floor(value))throw std::invalid_argument("Invalid drawing bone ID");bones.push_back(static_cast<BoneId>(value));}
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        auto saved=std::make_shared<PartScriptDrawingUpdater>(ctx,callback);
        %#else
        auto saved=std::make_shared<PartScriptDrawingUpdater>(isolate,callback);
        %#endif
        self->setDrawingUpdater([saved](const auto& update){saved->invoke(update);},bones,bounds);RETURN_THIS;
    }catch(const std::exception& error){THROW_ERR(error.what());}
    END
METHOD_IMPL(Part, ClearDrawingUpdater)
    METHOD_SIGNATURE("remove the cached artwork updater", [this], 0, ());REQUIRE_ARG_COUNT(0);
    try{self->clearDrawingUpdater();RETURN_THIS;}catch(const std::exception& error){THROW_ERR(error.what());}
    END
METHOD_IMPL(Part, HasDrawingUpdater)
    METHOD_SIGNATURE("whether a drawing updater is installed", boolean, 0, ());REQUIRE_ARG_COUNT(0);RETURN_BOOL(self->hasDrawingUpdater());
    END
METHOD_IMPL(Part, InvalidateDrawing)
    METHOD_SIGNATURE("request an artwork update and retry a failed updater", [this], 0, ());REQUIRE_ARG_COUNT(0);self->invalidateDrawing();RETURN_THIS;
    END
METHOD_IMPL(Part, UpdateDrawing)
    METHOD_SIGNATURE("explicitly prepare artwork without drawing or advancing time", boolean, 0, ());REQUIRE_ARG_COUNT(0);
    try{RETURN_BOOL(self->updateDrawing());}catch(const std::exception& error){THROW_ERR(error.what());}
    END
METHOD_IMPL(Part, GetDrawingUpdateError)
    METHOD_SIGNATURE("last updater error, empty on success", string, 0, ());REQUIRE_ARG_COUNT(0);RETURN_STRING(self->getDrawingUpdateError().c_str());
    END

// @pdg-member {"name":"Part.clearDrawingUpdater","native_binding":{"browser":{"generate":true}}}
// @pdg-member {"name":"Part.hasDrawingUpdater","native_binding":{"browser":{"generate":true}}}
// @pdg-member {"name":"Part.invalidateDrawing","native_binding":{"browser":{"generate":true}}}
// @pdg-member {"name":"Part.updateDrawing","native_binding":{"browser":{"generate":true}}}
// @pdg-member {"name":"Part.getDrawingUpdateError","native_binding":{"browser":{"generate":true}}}

} // namespace pdg

%#ifndef PDG_NO_SOUND
namespace pdg {
// @pdg-contract {"name":"Part.getDrawingSoundEmitter","value":{"returns":{"type":"object SoundEmitter","nullable":true}}}
METHOD_IMPL(Part, GetDrawingSoundEmitter)
    METHOD_SIGNATURE("Look up this owner's independent Drawing occurrence.", [object SoundEmitter*], 1, (string name, [number uint] occurrence = 0));
    try {REQUIRE_STRING_ARG(1,name);OPTIONAL_UINT32_ARG(2,occurrence,0);RETURN_CPP_OBJECT(self->getDrawingSoundEmitter(name,occurrence),SoundEmitter);}
    catch(const std::exception& error){THROW_ERR(error.what());}
END
}
%#endif

namespace pdg {
}

namespace pdg {
}

namespace pdg {
METHOD_IMPL(Part, ReadIK)
    METHOD_SIGNATURE("Read optional Animated endpoint control without registering a chain.", [object IKTarget*], 0, ());
    REQUIRE_ARG_COUNT(0);try{auto* target=&static_cast<pdg::IKTarget&>(self->ik);RETURN_CPP_OBJECT(target,IKTarget);}catch(const std::exception& error){THROW_ERR(error.what());}
    END
}
