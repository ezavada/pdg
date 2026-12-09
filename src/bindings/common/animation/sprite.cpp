// -----------------------------------------------
// sprite.cpp
//
// Implementation file for Sprite bindings
//
// Written by Ed Zavada, 2013
// Copyright (c) 2013, Dream Rock Studios, LLC
// All Rights Reserved Worldwide
// -----------------------------------------------

#include "pdg_script_macros.h"
#include "../core/core_impl_macros.h"
#include "../data/data_impl_macros.h"
#include "animation_impl_macros.h"

%#include "pdg_project.h"

%#define PDG_COMPILING_SCRIPT_IMPL

%#include "pdg_script_interface.h"
%#include "pdg_script_impl.h"

%#include "internals.h"
%#include "pdg-lib.h"

%#include <cstdlib>
%#include <cmath>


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


// ========================================================================================
// ========================================================================================

%#ifndef PDG_NO_GUI
// ========================================================================================
//MARK: ISpriteDrawHelper
// ========================================================================================

BINDING_INITIALIZER_IMPL(ISpriteDrawHelper)
    EXPORT_CLASS_SYMBOLS("ISpriteDrawHelper", ISpriteDrawHelper, , , );
	END

CLEANUP_IMPL(ISpriteDrawHelper)

%#endif // !PDG_NO_GUI


// ========================================================================================
//MARK: Sprite
// ========================================================================================


%#ifdef PDG_USING_JAVASCRIPT_CORE
%#define PDG_POSE_SCRIPT_PARAMETERS JSContextRef ctx, JSValueRef* exception
%#define PDG_POSE_SCRIPT_ARGUMENTS ctx, exception
%#else
%#define PDG_POSE_SCRIPT_PARAMETERS v8::Isolate* isolate
%#define PDG_POSE_SCRIPT_ARGUMENTS isolate
%#endif
DECLARE_SYMBOL(x);
DECLARE_SYMBOL(y);
DECLARE_SYMBOL(rotation);
DECLARE_SYMBOL(scaleX);
DECLARE_SYMBOL(scaleY);
DECLARE_SYMBOL(alpha);
DECLARE_SYMBOL(name);
DECLARE_SYMBOL(parent);
DECLARE_SYMBOL(kind);
DECLARE_SYMBOL(bones);
DECLARE_SYMBOL(rigObjects);
DECLARE_SYMBOL(rigRevision);
DECLARE_SYMBOL(object);
DECLARE_SYMBOL(type);
DECLARE_SYMBOL(value);
DECLARE_SYMBOL(variables);
DECLARE_SYMBOL(tags);

static OBJECT_REF animationTransformValue(PDG_POSE_SCRIPT_PARAMETERS, const AnimationTransform& transform) {
    OBJECT_REF result = OBJECT_CREATE_EMPTY(0);
    OBJECT_SET_PROPERTY_VALUE(result, LITERAL_PROPERTY_KEY(x), NUM2VAL(transform.x));
    OBJECT_SET_PROPERTY_VALUE(result, LITERAL_PROPERTY_KEY(y), NUM2VAL(transform.y));
    OBJECT_SET_PROPERTY_VALUE(result, LITERAL_PROPERTY_KEY(rotation), NUM2VAL(transform.rotation));
    OBJECT_SET_PROPERTY_VALUE(result, LITERAL_PROPERTY_KEY(scaleX), NUM2VAL(transform.scaleX));
    OBJECT_SET_PROPERTY_VALUE(result, LITERAL_PROPERTY_KEY(scaleY), NUM2VAL(transform.scaleY));
    OBJECT_SET_PROPERTY_VALUE(result, LITERAL_PROPERTY_KEY(alpha), NUM2VAL(transform.alpha));
    return result;
}
static OBJECT_REF animationSnapshotValue(PDG_POSE_SCRIPT_PARAMETERS, const AnimationPose& pose) {
    OBJECT_REF result = OBJECT_CREATE_EMPTY(0);
    OBJECT_SET_PROPERTY_VALUE(result, LITERAL_PROPERTY_KEY(rigRevision), STR2VAL(std::to_string(pose.getRig()->getRevision()).c_str()));
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    auto bones = JSObjectMakeArray(ctx, 0, nullptr, exception);
    %#else
    auto bones = v8::Array::New(isolate);
    %#endif
    for (uint32_t id = 0; id < pose.getRig()->getBoneCount(); ++id) {
        const auto& definition = pose.getRig()->getBone(id);
        OBJECT_REF item = animationTransformValue(PDG_POSE_SCRIPT_ARGUMENTS, pose.getLocalTransform(id));
        OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(name), STR2VAL(definition.name.c_str()));
        VALUE parentValue = NUM2VAL(definition.parent);
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        if (definition.parent == animation_NoBone) parentValue = JSValueMakeNull(ctx);
        %#else
        if (definition.parent == animation_NoBone) parentValue = v8::Null(isolate);
        %#endif
        OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(parent), parentValue);
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        JSObjectSetPropertyAtIndex(ctx, bones, id, item, exception);
        %#else
        (void)bones->Set(isolate->GetCurrentContext(), id, item).ToChecked();
        %#endif
    }
    OBJECT_SET_PROPERTY_VALUE(result, LITERAL_PROPERTY_KEY(bones), bones);
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    auto bindings = JSObjectMakeArray(ctx, 0, nullptr, exception);
    %#else
    auto bindings = v8::Array::New(isolate);
    %#endif
    for (uint32_t id = 0; id < pose.getRig()->getRigObjectCount(); ++id) {
        const auto& definition = pose.getRig()->getRigObject(id);
        OBJECT_REF item = animationTransformValue(PDG_POSE_SCRIPT_ARGUMENTS, pose.getRigObjectLocalTransform(id));
        OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(name), STR2VAL(definition.name.c_str()));
        VALUE parentValue = NUM2VAL(definition.bone);
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        if (definition.bone == animation_NoBone) parentValue = JSValueMakeNull(ctx);
        %#else
        if (definition.bone == animation_NoBone) parentValue = v8::Null(isolate);
        %#endif
        OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(parent), parentValue);
        OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(kind), INT2VAL(static_cast<int>(definition.kind)));
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        JSObjectSetPropertyAtIndex(ctx, bindings, id, item, exception);
        %#else
        (void)bindings->Set(isolate->GetCurrentContext(), id, item).ToChecked();
        %#endif
    }
    OBJECT_SET_PROPERTY_VALUE(result, LITERAL_PROPERTY_KEY(rigObjects), bindings);
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    auto variables = JSObjectMakeArray(ctx, 0, nullptr, exception);
    %#else
    auto variables = v8::Array::New(isolate);
    %#endif
    for (size_t id = 0; id < pose.getMetadata().variables.size(); ++id) {
        const auto& definition = pose.getMetadata().variables[id];
        OBJECT_REF item = OBJECT_CREATE_EMPTY(0);
        OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(object), STR2VAL(definition.object.c_str()));
        OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(name), STR2VAL(definition.name.c_str()));
        if (const auto* number = std::get_if<double>(&definition.value)) {
            OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(type), INT2VAL(animationVariable_Float));
            OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(value), NUM2VAL(*number));
        } else if (const auto* integer = std::get_if<int>(&definition.value)) {
            OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(type), INT2VAL(animationVariable_Int));
            OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(value), INT2VAL(*integer));
        } else {
            OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(type), INT2VAL(animationVariable_String));
            OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(value), STR2VAL(std::get<std::string>(definition.value).c_str()));
        }
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        JSObjectSetPropertyAtIndex(ctx, variables, id, item, exception);
        %#else
        (void)variables->Set(isolate->GetCurrentContext(), id, item).ToChecked();
        %#endif
    }
    OBJECT_SET_PROPERTY_VALUE(result, LITERAL_PROPERTY_KEY(variables), variables);
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    auto tags = JSObjectMakeArray(ctx, 0, nullptr, exception);
    %#else
    auto tags = v8::Array::New(isolate);
    %#endif
    for (size_t id = 0; id < pose.getMetadata().tags.size(); ++id) {
        const auto& definition = pose.getMetadata().tags[id];
        OBJECT_REF item = OBJECT_CREATE_EMPTY(0);
        OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(object), STR2VAL(definition.object.c_str()));
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        auto names = JSObjectMakeArray(ctx, 0, nullptr, exception);
        for (size_t n = 0; n < definition.tags.size(); ++n) JSObjectSetPropertyAtIndex(ctx, names, n, STR2VAL(definition.tags[n].c_str()), exception);
        %#else
        auto names = v8::Array::New(isolate);
        for (size_t n = 0; n < definition.tags.size(); ++n) (void)names->Set(isolate->GetCurrentContext(), n, STR2VAL(definition.tags[n].c_str())).ToChecked();
        %#endif
        OBJECT_SET_PROPERTY_VALUE(item, LITERAL_PROPERTY_KEY(tags), names);
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        JSObjectSetPropertyAtIndex(ctx, tags, id, item, exception);
        %#else
        (void)tags->Set(isolate->GetCurrentContext(), id, item).ToChecked();
        %#endif
    }
    OBJECT_SET_PROPERTY_VALUE(result, LITERAL_PROPERTY_KEY(tags), tags);
    return result;
}

static std::vector<double> rigPhysicsValues(PDG_POSE_SCRIPT_PARAMETERS,VALUE input){
    std::vector<double> result;
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    if(!JSValueIsArray(ctx,input)) { throw std::invalid_argument("Expected physical rig array"); }
    auto array=JSValueToObject(ctx,input,exception);auto key=JSStringCreateWithUTF8CString("length");
    const auto length=JSValueToNumber(ctx,JSObjectGetProperty(ctx,array,key,exception),exception);JSStringRelease(key);
    if(*exception||length>1500000) { throw std::invalid_argument("Invalid physical rig array length"); }
    for(unsigned i=0;i<length;++i){auto value=JSObjectGetPropertyAtIndex(ctx,array,i,exception);if(*exception||!JSValueIsNumber(ctx,value)) { throw std::invalid_argument("Invalid physical rig number"); }result.push_back(JSValueToNumber(ctx,value,exception));}
    %#else
    if(!input->IsArray()) { throw std::invalid_argument("Expected physical rig array"); }
    auto array=input.As<v8::Array>();if(array->Length()>1500000) { throw std::invalid_argument("Invalid physical rig array length"); }
    for(unsigned i=0;i<array->Length();++i){v8::Local<v8::Value> value;if(!array->Get(isolate->GetCurrentContext(),i).ToLocal(&value)||!value->IsNumber()) { throw std::invalid_argument("Invalid physical rig number"); }result.push_back(value.As<v8::Number>()->Value());}
    %#endif
    return result;
}

DECLARE_SYMBOL(deltaSeconds);
DECLARE_SYMBOL(simulationDeltaSeconds);
DECLARE_SYMBOL(root);
DECLARE_SYMBOL(revision);
static OBJECT_REF animationModifierContextValue(PDG_POSE_SCRIPT_PARAMETERS, const AnimationModifierContext& context) {
    OBJECT_REF result = OBJECT_CREATE_EMPTY(0);
    OBJECT_SET_PROPERTY_VALUE(result, SYMBOL(deltaSeconds), NUM2VAL(context.deltaSeconds));
    OBJECT_SET_PROPERTY_VALUE(result, SYMBOL(simulationDeltaSeconds), NUM2VAL(context.simulationDeltaSeconds));
    OBJECT_SET_PROPERTY_VALUE(result, SYMBOL(root), animationTransformValue(PDG_POSE_SCRIPT_ARGUMENTS,context.root));
    OBJECT_SET_PROPERTY_VALUE(result, SYMBOL(revision), STR2VAL(std::to_string(context.revision).c_str()));
    return result;
}
static void applyAnimationScriptEdits(PDG_POSE_SCRIPT_PARAMETERS, AnimationPoseView view, VALUE edits) {
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    if (edits && JSValueIsString(ctx,edits)) {
        auto text=JSValueToStringCopy(ctx,edits,exception);std::vector<char> message(JSStringGetMaximumUTF8CStringSize(text));
        JSStringGetUTF8CString(text,message.data(),message.size());JSStringRelease(text);throw std::runtime_error(message.data());
    }
    %#else
    if (!edits.IsEmpty() && edits->IsString()) {v8::String::Utf8Value message(isolate,edits);throw std::runtime_error(*message ? *message : "Animation modifier failed");}
    %#endif
    const auto count = view.copy().getRig()->getBoneCount();
    const char* fields[] = {"x","y","rotation","scaleX","scaleY","alpha"};
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    if (!edits || !JSValueIsArray(ctx,edits)) { throw std::invalid_argument("Modifier bridge must return bone transforms"); }
    auto array = JSValueToObject(ctx,edits,exception);
    auto lengthKey = JSStringCreateWithUTF8CString("length");
    auto lengthValue = JSObjectGetProperty(ctx,array,lengthKey,exception); JSStringRelease(lengthKey);
    if (*exception || JSValueToNumber(ctx,lengthValue,exception) != count) { throw std::invalid_argument("Wrong modifier bone count"); }
    %#else
    if (edits.IsEmpty() || !edits->IsArray() || edits.As<v8::Array>()->Length() != count) { throw std::invalid_argument("Wrong modifier bone count"); }
    auto array = edits.As<v8::Array>();
    %#endif
    for (uint32_t id=0;id<count;++id) {
        AnimationTransform transform;
        double* values[] = {&transform.x,&transform.y,&transform.rotation,&transform.scaleX,&transform.scaleY,&transform.alpha};
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        auto item=JSObjectGetPropertyAtIndex(ctx,array,id,exception);
        if (*exception || !JSValueIsObject(ctx,item)) { throw std::invalid_argument("Invalid modifier transform"); }
        auto object=JSValueToObject(ctx,item,exception);
        %#else
        v8::Local<v8::Value> item;
        if (!array->Get(isolate->GetCurrentContext(),id).ToLocal(&item) || !item->IsObject()) { throw std::invalid_argument("Invalid modifier transform"); }
        auto object=item.As<v8::Object>();
        %#endif
        for (int field=0;field<6;++field) {
            %#ifdef PDG_USING_JAVASCRIPT_CORE
            auto key=JSStringCreateWithUTF8CString(fields[field]);
            auto value=JSObjectGetProperty(ctx,object,key,exception);JSStringRelease(key);
            if (*exception || !JSValueIsNumber(ctx,value)) { throw std::invalid_argument("Modifier transform fields must be numbers"); }
            *values[field]=JSValueToNumber(ctx,value,exception);
            %#else
            v8::Local<v8::Value> value;
            if (!object->Get(isolate->GetCurrentContext(),v8::String::NewFromUtf8(isolate,fields[field]).ToLocalChecked()).ToLocal(&value) || !value->IsNumber()) { throw std::invalid_argument("Modifier transform fields must be numbers"); }
            *values[field]=value.As<v8::Number>()->Value();
            %#endif
        }
        view.setLocalTransform(id,transform);
    }
}
struct AnimationScriptModifier {
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    JSGlobalContextRef context;
    JSObjectRef function;
    AnimationScriptModifier(JSContextRef ctx,JSObjectRef callback) : context(JSGlobalContextRetain(JSContextGetGlobalContext(ctx))), function(callback) { JSValueProtect(context,function); }
    ~AnimationScriptModifier() { JSValueUnprotect(context,function); JSGlobalContextRelease(context); }
    void invoke(AnimationPoseView view,const AnimationModifierContext& info) {
        JSContextRef ctx=context;JSValueRef error=nullptr;JSValueRef* exception=&error;
        JSValueRef argv[]={animationSnapshotValue(ctx,exception,view.copy()),animationModifierContextValue(ctx,exception,info)};
        auto result=JSObjectCallAsFunction(ctx,function,nullptr,2,argv,exception);
        if (error) throw std::runtime_error("Animation modifier script failed");
        applyAnimationScriptEdits(ctx,exception,view,result);
    }
    %#else
    v8::Isolate* isolate;
    v8::Global<v8::Context> context;
    v8::Global<v8::Function> function;
    AnimationScriptModifier(v8::Isolate* engine,v8::Local<v8::Function> callback) : isolate(engine),context(engine,engine->GetCurrentContext()),function(engine,callback) {}
    void invoke(AnimationPoseView view,const AnimationModifierContext& info) {
        v8::HandleScope handles(isolate);auto ctx=context.Get(isolate);v8::Context::Scope scope(ctx);v8::TryCatch catcher(isolate);
        v8::Local<v8::Value> argv[]={animationSnapshotValue(isolate,view.copy()),animationModifierContextValue(isolate,info)},result;
        if (!function.Get(isolate)->Call(ctx,v8::Undefined(isolate),2,argv).ToLocal(&result)) {
            v8::String::Utf8Value message(isolate,catcher.Exception());
            throw std::runtime_error(*message ? *message : "Animation modifier script failed");
        }
        applyAnimationScriptEdits(isolate,view,result);
    }
    %#endif
};

static std::shared_ptr<Drawing> animationScriptDrawingValue(PDG_POSE_SCRIPT_PARAMETERS,VALUE input){
    if(VALUE_IS_STRING(input)){
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        auto value=JSValueToStringCopy(ctx,input,exception);std::string message(JSStringGetMaximumUTF8CStringSize(value),'\0');JSStringGetUTF8CString(value,&message[0],message.size());JSStringRelease(value);throw std::runtime_error(message.c_str());
        %#else
        v8::String::Utf8Value message(isolate,input);throw std::runtime_error(*message?*message:"Drawing callback failed");
        %#endif
    }
    if(VALUE_IS_NULL(input))return {};
    EXTRACT_CPP_OBJECT_OR_SUBCLASS_VALUE(input,result,Drawing);
    if(!result) { throw std::invalid_argument("Animation drawing callback must return a Drawing or null"); }
    return result->share();
}
struct AnimationScriptDrawing : AnimationScriptModifier {
    using AnimationScriptModifier::AnimationScriptModifier;
    std::shared_ptr<Drawing> draw(AnimationDrawingContext drawing){
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        JSValueRef exceptionValue=nullptr;JSValueRef* exception=&exceptionValue;JSContextRef ctx=context;
        JSValueRef args[]={animationSnapshotValue(ctx,exception,drawing.copyPose()),animationTransformValue(ctx,exception,drawing.getTransform(animationSpace_Local)),animationTransformValue(ctx,exception,drawing.getTransform(animationSpace_Rig)),animationTransformValue(ctx,exception,drawing.getTransform(animationSpace_World))};
        auto result=JSObjectCallAsFunction(ctx,function,nullptr,4,args,exception);
        if(exceptionValue)throw std::runtime_error("Animation drawing script failed");return animationScriptDrawingValue(ctx,exception,result);
        %#else
        v8::HandleScope handles(isolate);auto ctx=context.Get(isolate);v8::Context::Scope scope(ctx);v8::TryCatch catcher(isolate);
        v8::Local<v8::Value> args[]={animationSnapshotValue(isolate,drawing.copyPose()),animationTransformValue(isolate,drawing.getTransform(animationSpace_Local)),animationTransformValue(isolate,drawing.getTransform(animationSpace_Rig)),animationTransformValue(isolate,drawing.getTransform(animationSpace_World))},result;
        if(!function.Get(isolate)->Call(ctx,v8::Undefined(isolate),4,args).ToLocal(&result)){v8::String::Utf8Value message(isolate,catcher.Exception());throw std::runtime_error(*message?*message:"Animation drawing script failed");}
        return animationScriptDrawingValue(isolate,result);
        %#endif
    }
};
DECLARE_SYMBOL(left);
DECLARE_SYMBOL(top);
DECLARE_SYMBOL(right);
DECLARE_SYMBOL(bottom);
DECLARE_SYMBOL(uncullable);
static OBJECT_REF animationDrawingBoundsValue(PDG_POSE_SCRIPT_PARAMETERS,const AnimationDrawBounds& bounds){
    auto result=OBJECT_CREATE_EMPTY(0);
    OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(left),NUM2VAL(bounds.left));OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(top),NUM2VAL(bounds.top));
    OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(right),NUM2VAL(bounds.right));OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(bottom),NUM2VAL(bounds.bottom));
    OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(uncullable),BOOL2VAL(bounds.uncullable));return result;
}


// Each wrapper owns one native reference. Engine/layer/mount references are
// independent, and identity caches must not keep the wrapper alive indefinitely.
%#ifdef PDG_USING_JAVASCRIPT_CORE
static void Sprite_finalize(JSObjectRef object) {
    auto* sprite = static_cast<Sprite*>(JSObjectGetPrivate(object));
    if (!sprite) return;
    sprite->mSpriteScriptObj = sprite->mAnimatedScriptObj = nullptr;
    sprite->mEventEmitterScriptObj = sprite->mISerializableScriptObj = nullptr;
    JSObjectSetPrivate(object, nullptr);
    sprite->release();
}
%#define SPRITE_SAVE_WEAK(sprite, obj) sprite->mSpriteScriptObj=obj; sprite->mAnimatedScriptObj=obj; sprite->mEventEmitterScriptObj=obj; sprite->mISerializableScriptObj=obj
%#else
%#define SPRITE_SAVE_WEAK(sprite, obj) sprite->mSpriteScriptObj.Reset(isolate,obj); sprite->mSpriteScriptObj.SetWeak(); sprite->mAnimatedScriptObj.Reset(isolate,obj); sprite->mAnimatedScriptObj.SetWeak(); sprite->mEventEmitterScriptObj.Reset(isolate,obj); sprite->mEventEmitterScriptObj.SetWeak(); sprite->mISerializableScriptObj.Reset(isolate,obj); sprite->mISerializableScriptObj.SetWeak()
%#endif
/* @pdg-schema
{
  "name": "AnimationDrawableCallback",
  "value": {
    "kind": "callback",
    "synchronous": true,
    "description": "Choose artwork during rendering. Return Drawing or null; undefined and Promises are invalid.",
    "params": [
      {
        "name": "context",
        "type": "object",
        "schema": "AnimationDrawableContext"
      }
    ],
    "returns": {
      "type": "object Drawing",
      "nullable": true
    }
  }
}
*/
/* @pdg-schema
{
  "name": "AnimationDrawableContext",
  "value": {
    "kind": "context",
    "lifetime": "callback",
    "description": "Borrowed drawing context; expires when the synchronous callback returns.",
    "methods": {
      "getTransform": {
        "params": [
          {
            "name": "space",
            "type": "number int",
            "optional": true,
            "default_value": "animationSpace_World"
          }
        ],
        "returns": {
          "type": "object",
          "schema": "AnimationTransform",
          "ownership": "owned"
        },
        "description": "Copy the selected bone transform in local, rig, or owning-layer coordinates."
      },
      "copyPose": {
        "params": [],
        "returns": {
          "schema": "AnimationPose"
        },
        "description": "Copy the final animation pose. See Sprite.getAnimationPose for the snapshot format."
      }
    }
  }
}
*/
/* @pdg-schema
{
  "name": "AnimationDrawableOptions",
  "value": {
    "kind": "record",
    "description": "Options shared by both Sprite.addAnimationDrawable overloads.",
    "fields": {
      "bone": {
        "one_of": [
          {
            "type": "string"
          },
          {
            "type": "number int"
          },
          {
            "type": "object Bone"
          },
          {
            "type": "object Part"
          }
        ],
        "description": "Existing bone name or zero-based bone ID."
      },
      "placement": {
        "type": "number int",
        "optional": true,
        "default_value": "animationDraw_AfterAll",
        "description": "Use an animationDraw placement constant."
      },
      "slot": {
        "type": "string",
        "optional": true,
        "default_value": "\"\"",
        "description": "Required for slot placements; omit for BeforeAll and AfterAll."
      },
      "order": {
        "type": "number int",
        "optional": true,
        "default_value": "0",
        "description": "Lower values draw first within the same placement and slot; ties preserve registration order."
      },
      "strokeSpace": {
        "type": "number int",
        "optional": true,
        "default_value": "animationStroke_PortPixels",
        "description": "Use an animationStroke constant."
      },
      "bounds": {
        "type": "object",
        "schema": "AnimationDrawingBounds",
        "optional": true,
        "description": "Omit if safe bounds are unknown."
      },
      "uncullable": {
        "type": "boolean",
        "optional": true,
        "description": "Defaults to true without bounds and false with bounds."
      }
    }
  }
}
*/
/* @pdg-schema
{
  "name": "AnimationDrawingBounds",
  "value": {
    "kind": "record",
    "description": "Finite bone-local artwork bounds, including stroke extents.",
    "fields": {
      "left": {
        "type": "number",
        "description": "Minimum horizontal coordinate."
      },
      "top": {
        "type": "number",
        "description": "Minimum vertical coordinate."
      },
      "right": {
        "type": "number",
        "description": "Maximum horizontal coordinate; must be at least left."
      },
      "bottom": {
        "type": "number",
        "description": "Maximum vertical coordinate; must be at least top."
      }
    }
  }
}
*/
/* @pdg-schema
{
  "name": "AnimationTransform",
  "value": {
    "kind": "record",
    "description": "A plain transform record. All six fields must be finite numbers.",
    "fields": {
      "x": {
        "type": "number",
        "description": "Horizontal translation in the selected coordinate space."
      },
      "y": {
        "type": "number",
        "description": "Vertical translation in the selected coordinate space."
      },
      "rotation": {
        "type": "number",
        "description": "Clockwise radians."
      },
      "scaleX": {
        "type": "number",
        "description": "Horizontal scale; platform frames require a nonzero value."
      },
      "scaleY": {
        "type": "number",
        "description": "Vertical scale; platform frames require a nonzero value."
      },
      "alpha": {
        "type": "number",
        "description": "Opacity from zero to one."
      }
    }
  }
}
*/
/* @pdg-schema
{
  "name": "AnimationSpringState",
  "value": {
    "kind": "record",
    "description": "An independent spring position and velocity sample. All fields must be finite numbers.",
    "fields": {
      "x": {
        "type": "number",
        "description": "Horizontal position in the application coordinate frame."
      },
      "y": {
        "type": "number",
        "description": "Vertical position in the application coordinate frame."
      },
      "velocityX": {
        "type": "number",
        "description": "Horizontal distance units per second."
      },
      "velocityY": {
        "type": "number",
        "description": "Vertical distance units per second."
      }
    }
  }
}
*/
/* @pdg-schema
{
  "name": "AnimationEventHandler",
  "value": {
    "native_binding": {
      "type": "pdg::AnimationEventHandler",
      "browser": {
        "argument": "animation-event-handler"
      }
    },
    "kind": "callback",
    "synchronous": true,
    "description": "Receives a lifecycle notification after the scheduler publishes its state. Return value is ignored.",
    "params": [
      {
        "name": "event",
        "type": "object",
        "schema": "AnimationEvent"
      }
    ],
    "returns": {
      "type": "void"
    }
  }
}
*/
/* @pdg-schema
{
  "name": "AnimationEvent",
  "value": {
    "kind": "record",
    "fields": {
      "target": {
        "type": "object Animated",
        "ownership": "borrowed"
      },
      "type": {
        "type": "string"
      },
      "scriptName": {
        "type": "string"
      },
      "markName": {
        "type": "string"
      },
      "operationName": {
        "type": "string"
      },
      "elapsedSeconds": {
        "type": "number"
      },
      "iteration": {
        "type": "number"
      },
      "reverse": {
        "type": "boolean"
      }
    }
  }
}
*/
/* @pdg-schema
{
  "name": "AnimationEvaluator",
  "value": {
    "native_binding": {"type":"pdg::AnimationEvaluator","browser":{"argument":"animation-evaluator"}},
    "kind": "callback",
    "synchronous": true,
    "description": "Observe the playback target and return a boolean. Promises and nonboolean results are invalid.",
    "params": [
      {
        "name": "context",
        "type": "object",
        "schema": "AnimationEvaluationContext"
      }
    ],
    "returns": {
      "type": "boolean"
    }
  }
}
*/
/* @pdg-schema
{
  "name": "AnimationEvaluationContext",
  "value": {
    "kind": "record",
    "description": "Borrowed synchronous evaluator context. Do not retain it after the call.",
    "fields": {
      "target": {
        "type": "object Animated",
        "ownership": "borrowed",
        "description": "Current playback target; observe its state without editing the executing graph."
      },
      "elapsedSeconds": {
        "type": "number",
        "description": "Elapsed local time of the conditional or until wrapper."
      }
    }
  }
}
*/
WRAPPER_INITIALIZER_IMPL_REFCOUNTED_CUSTOM(Sprite,
    SPRITE_SAVE_WEAK(cppObj, obj); cppObj->addRef())
    EXPORT_FINALIZED_CLASS_SYMBOLS("Sprite", Sprite, Sprite_finalize, , ,
    	// method section
        HAS_METHOD(Sprite, "getAttachmentPart", GetAttachmentPart)
        HAS_METHOD(Sprite, "setCameraFacing", SetCameraFacing)
        HAS_METHOD(Sprite, "getCameraFacing", GetCameraFacing)
        HAS_METHOD(Sprite, "createPart", CreatePart)

        HAS_METHOD(Sprite, "transferPart", TransferPart)
        HAS_METHOD(Sprite, "setupFrameCollider", SetupFrameCollider)
        HAS_METHOD(Sprite, "setupAnimationCollider", SetupAnimationCollider)
        HAS_METHOD(Sprite, "setFrameCollisionMask", SetFrameCollisionMask)

        HAS_METHOD(Sprite, "getPart", GetPart)
        HAS_METHOD(Sprite, "findPart", FindPart)
        HAS_METHOD(Sprite, "getPartCount", GetPartCount)
        HAS_METHOD(Sprite, "_getIKControllerCount", IKControllerCount)
        HAS_METHOD(Sprite, "_getIKController", IKControllerAt)
        HAS_METHOD(Sprite, "getPartNames", GetPartNames)
        HAS_METHOD(Sprite, "removePart", RemovePart)
        HAS_METHOD(Sprite, "clearParts", ClearParts)
		HAS_EMITTER_METHODS(Sprite)
		HAS_ANIMATED_METHODS(Sprite)
        HAS_METHOD(Sprite, "_readCollider", ReadCollider)
        HAS_METHOD(Sprite, "setupCollider", SetupCollider)
        HAS_METHOD(Sprite, "removeCollider", RemoveCollider)
        HAS_METHOD(Sprite, "_readPhysics", ReadPhysics)
        HAS_METHOD(Sprite,"_readRig",ReadRig)
        HAS_METHOD(Sprite,"setupRig",SetupRig)
        HAS_METHOD(Sprite,"removeRig",RemoveRig)
        HAS_METHOD(Sprite, "createRig", CreateRig)
        HAS_METHOD(Sprite, "hasProceduralRig", HasProceduralRig)
        HAS_METHOD(Sprite, "_editProceduralBone", EditProceduralBone)
        HAS_METHOD(Sprite, "removeBone", RemoveBone)
        HAS_METHOD(Sprite, "createRigAsset", CreateRigAsset)
        HAS_METHOD(Sprite, "setupPhysicsBody", SetupPhysicsBody)
        HAS_METHOD(Sprite, "removePhysicsBody", RemovePhysicsBody)

		HAS_SERIALIZABLE_METHODS(Sprite)
		HAS_METHOD(Sprite, "getFrameRotatedBounds", GetFrameRotatedBounds)
		HAS_METHOD(Sprite, "setFrame", SetFrame)
		HAS_METHOD(Sprite, "getCurrentFrame", GetCurrentFrame)
		HAS_METHOD(Sprite, "getFrameCount", GetFrameCount)
		HAS_METHOD(Sprite, "startFrameAnimation", StartFrameAnimation)
		HAS_METHOD(Sprite, "stopFrameAnimation", StopFrameAnimation)
		HAS_PROPERTY(Sprite, WantsAnimLoopEvents)
		HAS_PROPERTY(Sprite, WantsAnimEndEvents)
		HAS_PROPERTY(Sprite, WantsCollideWallEvents)
		HAS_METHOD(Sprite, "addFramesImage", AddFramesImage)

HAS_METHOD(Sprite, "addAnimationDrawable", AddAnimationDrawable)
HAS_METHOD(Sprite, "addAnimationModifier", AddAnimationModifier)
HAS_METHOD(Sprite, "attachRigPhysicsPart", AttachRigPhysicsPart)
HAS_METHOD(Sprite, "clearAnimationBoneTransforms", ClearAnimationBoneTransforms)
HAS_METHOD(Sprite, "clearAnimationDrawables", ClearAnimationDrawables)
HAS_METHOD(Sprite, "clearAnimationModifiers", ClearAnimationModifiers)
HAS_METHOD(Sprite, "clearRigPhysicsRoot", ClearRigPhysicsRoot)
HAS_METHOD(Sprite, "_createIK", CreateIK)
HAS_METHOD(Sprite, "detachRigPhysicsPart", DetachRigPhysicsPart)
HAS_METHOD(Sprite, "disableAnimationPose", DisableAnimationPose)
HAS_METHOD(Sprite, "getAnimationBoneNames", GetAnimationBoneNames)
HAS_METHOD(Sprite, "getAnimationBoneTransform", GetAnimationBoneTransform)
HAS_METHOD(Sprite, "getAnimationDebugDraw", GetAnimationDebugDraw)
HAS_METHOD(Sprite, "getAnimationDrawBounds", GetAnimationDrawBounds)
HAS_METHOD(Sprite, "getAnimationDrawableError", GetAnimationDrawableError)
HAS_METHOD(Sprite, "getAnimationModifierError", GetAnimationModifierError)
HAS_METHOD(Sprite, "getAnimationPose", GetAnimationPose)
HAS_METHOD(Sprite, "getAnimationRigError", GetAnimationRigError)
HAS_METHOD(Sprite, "getAnimationSource", GetAnimationSource)
HAS_METHOD(Sprite, "getAnimationTransitionProgress", GetAnimationTransitionProgress)
HAS_METHOD(Sprite, "getBone", GetBone)
HAS_METHOD(Sprite, "getRigObjectNames", GetRigObjectNames)
HAS_METHOD(Sprite, "getRigObjectTransform", GetRigObjectTransform)
HAS_METHOD(Sprite, "getRigPhysicsDriveSettings", GetRigPhysicsDriveSettings)
HAS_METHOD(Sprite, "getRigPhysicsMode", GetRigPhysicsMode)
HAS_METHOD(Sprite, "getRigPhysicsRoot", GetRigPhysicsRoot)
HAS_METHOD(Sprite, "getRigPhysicsSetupWarnings", GetRigPhysicsSetupWarnings)
HAS_METHOD(Sprite, "hasRigPhysics", HasRigPhysics)
HAS_METHOD(Sprite, "isAnimationDrawingSupported", IsAnimationDrawingSupported)
HAS_METHOD(Sprite, "isAnimationPoseEnabled", IsAnimationPoseEnabled)
HAS_METHOD(Sprite, "isAnimationTransitioning", IsAnimationTransitioning)
HAS_METHOD(Sprite, "isRigPhysicsPartAttached", IsRigPhysicsPartAttached)
HAS_METHOD(Sprite, "removeAnimationDrawable", RemoveAnimationDrawable)
HAS_METHOD(Sprite, "removeAnimationModifier", RemoveAnimationModifier)
HAS_METHOD(Sprite, "removeRigPhysics", RemoveRigPhysics)
HAS_METHOD(Sprite, "setAnimationBoneTransform", SetAnimationBoneTransform)
HAS_METHOD(Sprite, "setAnimationDebugDraw", SetAnimationDebugDraw)
HAS_METHOD(Sprite, "setAnimationDrawableEnabled", SetAnimationDrawableEnabled)
HAS_METHOD(Sprite, "setAnimationSource", SetAnimationSource)
HAS_METHOD(Sprite, "setRigPhysicsDriveSettings", SetRigPhysicsDriveSettings)
HAS_METHOD(Sprite, "setRigPhysicsMode", SetRigPhysicsMode)
HAS_METHOD(Sprite, "setRigPhysicsRoot", SetRigPhysicsRoot)
HAS_METHOD(Sprite, "setupRigPhysics", SetupRigPhysics)
%#ifdef PDG_SPRITER_SUPPORT CR
        HAS_METHOD(Sprite, "seekAnimation", SeekAnimation)
        HAS_METHOD(Sprite, "transitionToAnimation", TransitionToAnimation)

        HAS_METHOD(Sprite,"setRigPhysicsRootMode",SetRigPhysicsRootMode)
        HAS_METHOD(Sprite,"getRigPhysicsRootMode",GetRigPhysicsRootMode)

		HAS_METHOD(Sprite, "enableAnimationPose", EnableAnimationPose)

		HAS_METHOD(Sprite, "sampleAnimationPose", SampleAnimationPose)
		HAS_METHOD(Sprite, "hasAnimation", HasAnimation)
		HAS_METHOD(Sprite, "startAnimation", StartAnimation)
		HAS_METHOD(Sprite, "applyCharacterMap", ApplyCharacterMap)
		HAS_METHOD(Sprite, "removeCharacterMap", RemoveCharacterMap)
		HAS_METHOD(Sprite, "removeAllCharacterMaps", RemoveAllCharacterMaps)
		HAS_METHOD(Sprite, "getAppliedCharacterMaps", GetAppliedCharacterMaps)
		HAS_METHOD(Sprite, "enableSpriterEvents", EnableSpriterEvents)
		HAS_METHOD(Sprite, "areSpriterEventsEnabled", AreSpriterEventsEnabled)
		HAS_METHOD(Sprite, "blendToAnimation", BlendToAnimation)
		HAS_METHOD(Sprite, "isBlending", IsBlending)
		HAS_METHOD(Sprite, "getBlendProgress", GetBlendProgress)
		HAS_METHOD(Sprite, "pauseAnimation", PauseAnimation)
		HAS_METHOD(Sprite, "resumeAnimation", ResumeAnimation)
		HAS_METHOD(Sprite, "stopAnimation", StopAnimation)
		HAS_METHOD(Sprite, "isAnimationPlaying", IsAnimationPlaying)
		HAS_METHOD(Sprite, "isAnimationPaused", IsAnimationPaused)
		HAS_METHOD(Sprite, "getAnimationProgress", GetAnimationProgress)
		HAS_METHOD(Sprite, "hasAttachPoint", HasAttachPoint)
		HAS_METHOD(Sprite, "getAttachPoint", GetAttachPoint)
		HAS_METHOD(Sprite, "attachSprite", AttachSprite)
		HAS_METHOD(Sprite, "activateSubEntity", ActivateSubEntity)
		HAS_METHOD(Sprite, "detachSprite", DetachSprite)
		HAS_METHOD(Sprite, "getAttachedSprite", GetAttachedSprite)
		HAS_METHOD(Sprite, "getSpriterCollisionBox", GetSpriterCollisionBox)
		HAS_METHOD(Sprite, "isSpriterCollisionActive", IsSpriterCollisionActive)
		HAS_METHOD(Sprite, "getSpriterCollisionBoxCount", GetSpriterCollisionBoxCount)
		HAS_METHOD(Sprite, "getSpriterCollisionBoxName", GetSpriterCollisionBoxName)
	%#endif CR
		HAS_METHOD(Sprite, "changeFramesImage", ChangeFramesImage)
		HAS_METHOD(Sprite, "offsetFrameCenters", OffsetFrameCenters)
		HAS_METHOD(Sprite, "getFrameCenterOffset", GetFrameCenterOffset)
		HAS_PROPERTY(Sprite, Opacity)
		HAS_METHOD(Sprite, "fadeTo", FadeTo)
		HAS_METHOD(Sprite, "fadeIn", FadeIn)
		HAS_METHOD(Sprite, "fadeOut", FadeOut)
		HAS_METHOD(Sprite, "isBehind", IsBehind)
		HAS_METHOD(Sprite, "getZOrder", GetZOrder)
		HAS_METHOD(Sprite, "moveBehind", MoveBehind)
		HAS_METHOD(Sprite, "moveInFrontOf", MoveInFrontOf)
		HAS_METHOD(Sprite, "moveToFront", MoveToFront)
		HAS_METHOD(Sprite, "moveToBack", MoveToBack)
		HAS_METHOD(Sprite, "getLayer", GetLayer)
	%#ifndef PDG_NO_GUI  CR
		HAS_METHOD(Sprite, "setDrawHelper", SetDrawHelper)
		HAS_METHOD(Sprite, "setPostDrawHelper", SetPostDrawHelper)
		HAS_PROPERTY(Sprite, WantsMouseOverEvents)
        HAS_METHOD(Sprite, "hitTestInCamera", HitTestInCamera)
		HAS_PROPERTY(Sprite, WantsClickEvents)
		HAS_PROPERTY(Sprite, MouseDetectMode)
		HAS_PROPERTY(Sprite, WantsOffscreenEvents)
	%#endif  CR // !PDG_NO_GUI

		HAS_METHOD(Sprite, "on", On)
		HAS_METHOD(Sprite, "onCollideSprite", OnCollideSprite)
		HAS_METHOD(Sprite, "onCollideWall", OnCollideWall)
		HAS_METHOD(Sprite, "onOffscreen", OnOffscreen)
		HAS_METHOD(Sprite, "onOnscreen", OnOnscreen)
		HAS_METHOD(Sprite, "onExitLayer", OnExitLayer)
		HAS_METHOD(Sprite, "onAnimationLoop", OnAnimationLoop)
		HAS_METHOD(Sprite, "onAnimationEnd", OnAnimationEnd)
		HAS_METHOD(Sprite, "onRigPhysicsRecoveryComplete", OnRigPhysicsRecoveryComplete)
        HAS_METHOD(Sprite,"onIKTargetReached",OnIKTargetReached)
        HAS_METHOD(Sprite,"onIKTargetObstructed",OnIKTargetObstructed)
        HAS_METHOD(Sprite, "onAnimationBlendComplete", OnAnimationBlendComplete)
		HAS_METHOD(Sprite, "onFadeComplete", OnFadeComplete)
		HAS_METHOD(Sprite, "onFadeInComplete", OnFadeInComplete)
		HAS_METHOD(Sprite, "onFadeOutComplete", OnFadeOutComplete)
		HAS_METHOD(Sprite, "onMouseEnter", OnMouseEnter)
        HAS_METHOD(Sprite, "onMouseMove", OnMouseMove)
		HAS_METHOD(Sprite, "onMouseLeave", OnMouseLeave)
		HAS_METHOD(Sprite, "onMouseDown", OnMouseDown)
		HAS_METHOD(Sprite, "onMouseUp", OnMouseUp)
		HAS_METHOD(Sprite, "onMouseClick", OnMouseClick)
    );
	END
EMITTER_BASE_CLASS_IMPL(Sprite)
ANIMATED_BASE_CLASS_IMPL(Sprite)
SERIALIZABLE_BASE_CLASS_IMPL(Sprite)
GETTER_IMPL(Sprite, WantsAnimLoopEvents, BOOL)
GETTER_IMPL(Sprite, WantsAnimEndEvents, BOOL)
GETTER_IMPL(Sprite, WantsCollideWallEvents, BOOL)
%#ifndef PDG_NO_GUI  CR
  GETTER_IMPL(Sprite, WantsMouseOverEvents, BOOL)
  GETTER_IMPL(Sprite, WantsClickEvents, BOOL)
  GETTER_IMPL(Sprite, MouseDetectMode, INTEGER)
  GETTER_IMPL(Sprite, WantsOffscreenEvents, BOOL)
%#endif  CR // !PDG_NO_GUI
METHOD_IMPL(Sprite, GetFrameRotatedBounds)
	METHOD_SIGNATURE("", [object RotatedRect], 0, ([number int] frameNum = -1));
    OPTIONAL_INT32_ARG(1, frameNum, -1);
    pdg::RotatedRect r = self->getFrameRotatedBounds(frameNum);
	RETURN( RECT2VAL(r) );
	END
METHOD_IMPL(Sprite, SetFrame)
	METHOD_SIGNATURE("sets the current frame of the sprite to the specified frame number", [this], 1, ([number int] frame));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_INT32_ARG(1, frame);
	self->setFrame(frame);
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, GetCurrentFrame)
	METHOD_SIGNATURE("which frame of animation the sprite is currently showing",
		number, 0, ());
    REQUIRE_ARG_COUNT(0);
	int frame = self->getCurrentFrame();
	RETURN_INTEGER(frame);
	END
METHOD_IMPL(Sprite, GetFrameCount)
	METHOD_SIGNATURE("total number of frames of animation for this sprite",
		number, 0, ());
    REQUIRE_ARG_COUNT(0);
	int count = self->getFrameCount();
	RETURN_INTEGER(count);
	END
METHOD_IMPL(Sprite, StartFrameAnimation)
	METHOD_SIGNATURE("", undefined, 4, (number fps, [number int] startingFrame = start_FromFirstFrame, [number int] numFrames = all_Frames, [number int] animateFlags = animate_Looping));
    REQUIRE_ARG_MIN_COUNT(1);
    REQUIRE_NUMBER_ARG(1, fps);
    OPTIONAL_INT32_ARG(2, startingFrame, Sprite::start_FromFirstFrame);
    OPTIONAL_INT32_ARG(3, numFrames, Sprite::all_Frames);
    OPTIONAL_INT32_ARG(4, animateFlags, Sprite::animate_Looping);
	self->startFrameAnimation(fps, startingFrame, numFrames, animateFlags);
	NO_RETURN;
	END
METHOD_IMPL(Sprite, StopFrameAnimation)
	METHOD_SIGNATURE("", undefined, 0, ());
    REQUIRE_ARG_COUNT(0);
	self->stopFrameAnimation();
	NO_RETURN;
	END
METHOD_IMPL(Sprite, SetWantsAnimLoopEvents)
	METHOD_SIGNATURE("enables or disables animation loop event generation for this sprite", [this], 0, (boolean wantsThem = true));
    OPTIONAL_BOOL_ARG(1, wantsThem, true);
	self->setWantsAnimLoopEvents(wantsThem);
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, SetWantsAnimEndEvents)
	METHOD_SIGNATURE("enables or disables animation end event generation for this sprite", [this], 0, (boolean wantsThem = true));
    OPTIONAL_BOOL_ARG(1, wantsThem, true);
	self->setWantsAnimEndEvents(wantsThem);
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, SetWantsCollideWallEvents)
	METHOD_SIGNATURE("enables or disables wall collision event generation for this sprite", [this], 0, (boolean wantsThem = true));
    OPTIONAL_BOOL_ARG(1, wantsThem, true);
	self->setWantsCollideWallEvents(wantsThem);
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, AddFramesImage)
	METHOD_SIGNATURE("", undefined, 3, ([object Image*] image, [number int] startingFrame = start_FromFirstFrame, [number int] numFrames = all_Frames));
    REQUIRE_ARG_MIN_COUNT(1);
    REQUIRE_CPP_OBJECT_ARG(1, image, Image);
    OPTIONAL_INT32_ARG(2, startingFrame, Sprite::start_FromFirstFrame);
    OPTIONAL_INT32_ARG(3, numFrames, Sprite::all_Frames);
	self->addFramesImage(image, startingFrame, numFrames);
	NO_RETURN;
	END
%#ifdef PDG_SPRITER_SUPPORT
METHOD_IMPL(Sprite, HasAnimation)
	METHOD_SIGNATURE("", boolean, 1, ({ [number int] animationId | string animationName }) );
	REQUIRE_ARG_COUNT(1);
	bool hasIt = false;
	if (VALUE_IS_STRING(ARGV[0])) {
		REQUIRE_STRING_ARG(1, animationName);
		hasIt = self->hasAnimation(animationName);
	} else {
        REQUIRE_NUMBER_ARG(1, animationId);
        hasIt = std::isfinite(animationId) && animationId >= 0 && animationId <= 4294967295.0
            && animationId == std::floor(animationId) && self->hasAnimation(static_cast<uint32>(animationId));
	}
	RETURN_BOOL(hasIt);
	END
METHOD_IMPL(Sprite, StartAnimation)
	METHOD_SIGNATURE("", undefined, 1, ({ [number int] animationId | string animationName }) );
	REQUIRE_ARG_COUNT(1);
	if (VALUE_IS_STRING(ARGV[0])) {
		REQUIRE_STRING_ARG(1, animationName);
		self->startAnimation(animationName);
	} else {
		REQUIRE_UINT32_ARG(1, animationId);
		self->startAnimation(animationId);
	}
	NO_RETURN;
	END
METHOD_IMPL(Sprite, ApplyCharacterMap)
	METHOD_SIGNATURE("", undefined, 1, (string mapName));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_STRING_ARG(1, mapName);
	self->applyCharacterMap(mapName);
	NO_RETURN;
	END

METHOD_IMPL(Sprite, RemoveCharacterMap)
	METHOD_SIGNATURE("", undefined, 1, (string mapName));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_STRING_ARG(1, mapName);
	self->removeCharacterMap(mapName);
	NO_RETURN;
	END

METHOD_IMPL(Sprite, RemoveAllCharacterMaps)
	METHOD_SIGNATURE("", undefined, 0, ());
	REQUIRE_ARG_COUNT(0);
	self->removeAllCharacterMaps();
	NO_RETURN;
	END

METHOD_IMPL(Sprite, GetAppliedCharacterMaps)
	METHOD_SIGNATURE("", [object Array], 0, ());
	REQUIRE_ARG_COUNT(0);
	std::vector<std::string> maps = self->getAppliedCharacterMaps();
	// Convert std::vector<std::string> to JavaScript array
	%#ifdef PDG_USING_JAVASCRIPT_CORE
	JSObjectRef arr = JSObjectMakeArray(ctx, 0, nullptr, exception);
	for (size_t i = 0; i < maps.size(); i++) {
		JSObjectSetPropertyAtIndex(ctx, arr, (unsigned)i, STR2VAL(maps[i].c_str()), exception);
	}
	%#else
	v8::Local<v8::Array> arr = v8::Array::New(isolate);
	for (size_t i = 0; i < maps.size(); i++) {
		arr->Set(isolate->GetCurrentContext(), v8::Integer::New(isolate, i),
			v8::String::NewFromUtf8(isolate, maps[i].c_str()).ToLocalChecked()).ToChecked();
	}
	%#endif
	RETURN(arr);
	END

METHOD_IMPL(Sprite, EnableSpriterEvents)
	METHOD_SIGNATURE("", undefined, 1, (boolean enable = true));
	OPTIONAL_BOOL_ARG(1, enable, true);
	self->enableSpriterEvents(enable);
	NO_RETURN;
	END

METHOD_IMPL(Sprite, AreSpriterEventsEnabled)
	METHOD_SIGNATURE("", boolean, 0, ());
	REQUIRE_ARG_COUNT(0);
	bool enabled = self->areSpriterEventsEnabled();
	RETURN_BOOL(enabled);
	END

METHOD_IMPL(Sprite, BlendToAnimation)
	METHOD_SIGNATURE("", undefined, 2, ({ [number int] animationId | string animationName }, number blendTime));
	REQUIRE_ARG_COUNT(2);
	REQUIRE_NUMBER_ARG(2, blendTime);
	if (VALUE_IS_STRING(ARGV[0])) {
		REQUIRE_STRING_ARG(1, animationName);
		self->blendToAnimation(animationName, blendTime);
	} else {
		REQUIRE_UINT32_ARG(1, animationId);
		self->blendToAnimation(animationId, blendTime);
	}
	NO_RETURN;
	END

METHOD_IMPL(Sprite, IsBlending)
	METHOD_SIGNATURE("", boolean, 0, ());
	REQUIRE_ARG_COUNT(0);
	bool blending = self->isBlending();
	RETURN_BOOL(blending);
	END

METHOD_IMPL(Sprite, GetBlendProgress)
	METHOD_SIGNATURE("", number, 0, ());
	REQUIRE_ARG_COUNT(0);
	float progress = self->getBlendProgress();
	RETURN_NUMBER(progress);
	END

METHOD_IMPL(Sprite, PauseAnimation)
	METHOD_SIGNATURE("", undefined, 0, ());
	REQUIRE_ARG_COUNT(0);
	self->pauseAnimation();
	NO_RETURN;
	END

METHOD_IMPL(Sprite, ResumeAnimation)
	METHOD_SIGNATURE("", undefined, 0, ());
	REQUIRE_ARG_COUNT(0);
	self->resumeAnimation();
	NO_RETURN;
	END

METHOD_IMPL(Sprite, StopAnimation)
	METHOD_SIGNATURE("", undefined, 0, ());
	REQUIRE_ARG_COUNT(0);
	self->stopAnimation();
	NO_RETURN;
	END

METHOD_IMPL(Sprite, IsAnimationPlaying)
	METHOD_SIGNATURE("", boolean, 0, ());
	REQUIRE_ARG_COUNT(0);
	bool playing = self->isAnimationPlaying();
	RETURN_BOOL(playing);
	END

METHOD_IMPL(Sprite, IsAnimationPaused)
	METHOD_SIGNATURE("", boolean, 0, ());
	REQUIRE_ARG_COUNT(0);
	bool paused = self->isAnimationPaused();
	RETURN_BOOL(paused);
	END

METHOD_IMPL(Sprite, GetAnimationProgress)
	METHOD_SIGNATURE("", number, 0, ());
	REQUIRE_ARG_COUNT(0);
	float progress = self->getAnimationProgress();
	RETURN_NUMBER(progress);
	END

METHOD_IMPL(Sprite, HasAttachPoint)
	METHOD_SIGNATURE("", boolean, 1, (string attachPointName));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_STRING_ARG(1, attachPointName);
	bool hasPoint = self->hasAttachPoint(attachPointName);
	RETURN_BOOL(hasPoint);
	END

METHOD_IMPL(Sprite, GetAttachPoint)
	METHOD_SIGNATURE("", [object Offset], 1, (string attachPointName));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_STRING_ARG(1, attachPointName);
	pdg::Offset offset = self->getAttachPoint(attachPointName);
	RETURN_OFFSET(offset);
	END

METHOD_IMPL(Sprite, AttachSprite)
	METHOD_SIGNATURE("", undefined, 2, ([object Sprite*] sprite, string attachPointName));
	REQUIRE_ARG_COUNT(2);
	REQUIRE_CPP_OBJECT_ARG(1, sprite, Sprite);
	REQUIRE_STRING_ARG(2, attachPointName);
	self->attachSprite(sprite, attachPointName);
	NO_RETURN;
	END

METHOD_IMPL(Sprite, DetachSprite)
	METHOD_SIGNATURE("", undefined, 1, ([object Sprite*] sprite));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_CPP_OBJECT_ARG(1, sprite, Sprite);
	self->detachSprite(sprite);
	NO_RETURN;
	END

METHOD_IMPL(Sprite, GetAttachedSprite)
	METHOD_SIGNATURE("", [object Sprite*], 1, (string attachPointName));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_STRING_ARG(1, attachPointName);
	pdg::Sprite* attached = self->getAttachedSprite(attachPointName);
	if (attached) {
		RETURN_NEW_CPP_OBJECT(attached, Sprite);
	} else {
		RETURN_NULL;
	}
	END

METHOD_IMPL(Sprite, ActivateSubEntity)
	METHOD_SIGNATURE("", undefined, 2, (string entityName, string animationName = "idle"));
	REQUIRE_ARG_MIN_COUNT(1);
	REQUIRE_STRING_ARG(1, entityName);
	OPTIONAL_STRING_ARG(2, animationName, "idle");
	self->activateSubEntity(entityName, animationName);
	NO_RETURN;
	END

%#endif
%#ifndef PDG_NO_GUI
METHOD_IMPL(Sprite, SetWantsOffscreenEvents)
	METHOD_SIGNATURE("enables or disables offscreen event generation for this sprite", [this], 0, (boolean wantsThem = true));
    OPTIONAL_BOOL_ARG(1, wantsThem, true);
	self->setWantsOffscreenEvents(wantsThem);
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, SetDrawHelper)
	METHOD_SIGNATURE("", undefined, 1, ([object ISpriteDrawHelper*] helper));
	OBJECT_SAVE(self->mSpriteScriptObj, THIS);
    REQUIRE_ARG_COUNT(1);
    REQUIRE_CPP_OBJECT_OR_SUBCLASS_OR_NULL_ARG(1, helper, ISpriteDrawHelper);
	DEBUG_DUMP_SCRIPT_OBJECT(ARGV[0], ISpriteDrawHelper)
    self->setDrawHelper(helper);
	NO_RETURN;
	END
METHOD_IMPL(Sprite, SetPostDrawHelper)
	METHOD_SIGNATURE("", undefined, 1, ([object ISpriteDrawHelper*] helper));
	OBJECT_SAVE(self->mSpriteScriptObj, THIS);
    REQUIRE_ARG_COUNT(1);
    REQUIRE_CPP_OBJECT_OR_SUBCLASS_OR_NULL_ARG(1, helper, ISpriteDrawHelper);
	DEBUG_DUMP_SCRIPT_OBJECT(ARGV[0], ISpriteDrawHelper)
    self->setPostDrawHelper(helper);
	NO_RETURN;
	END
%#endif // !PDG_NO_GUI
METHOD_IMPL(Sprite, ChangeFramesImage)
	METHOD_SIGNATURE("", undefined, 2, ([object Image*] oldImage, [object Image*] newImage));
    REQUIRE_ARG_COUNT(2);
    REQUIRE_CPP_OBJECT_ARG(1, oldImage, Image);
    REQUIRE_CPP_OBJECT_ARG(2, newImage, Image);
	self->changeFramesImage(oldImage, newImage);
	NO_RETURN;
	END
METHOD_IMPL(Sprite, OffsetFrameCenters)
	METHOD_SIGNATURE("", undefined, 5, ([number int] offsetX, [number int] offsetY, [object Image*] image = null, [number int] startingFrame = start_FromFirstFrame, [number int] numFrames = all_Frames));
    REQUIRE_ARG_MIN_COUNT(2);
    REQUIRE_INT32_ARG(1, offsetX);
    REQUIRE_INT32_ARG(2, offsetY);
    OPTIONAL_CPP_OBJECT_ARG(3, image, Image, 0);
    OPTIONAL_INT32_ARG(4, startingFrame, Sprite::start_FromFirstFrame);
    OPTIONAL_INT32_ARG(5, numFrames, Sprite::all_Frames);
	self->offsetFrameCenters(offsetX, offsetY, image, startingFrame, numFrames);
	NO_RETURN;
	END
METHOD_IMPL(Sprite, GetFrameCenterOffset)
	METHOD_SIGNATURE("", [object Offset], 2, ([object Image*] image = null, [number int] frameNum = 0));
    OPTIONAL_CPP_OBJECT_ARG(1, image, Image, 0);
    OPTIONAL_INT32_ARG(2, frameNum, 0);
	pdg::Offset offset = self->getFrameCenterOffset(image, frameNum);
	RETURN_OFFSET(offset);
	END
DECLARE_SYMBOL(yaw); DECLARE_SYMBOL(pitch);
METHOD_IMPL(Sprite, SetCameraFacing)
    METHOD_SIGNATURE("Set the apparent artwork viewpoint in radians.", [this], 1, ([object CameraFacing] facing));
    REQUIRE_ARG_COUNT(2); REQUIRE_NUMBER_ARG(1, yaw); REQUIRE_NUMBER_ARG(2, pitch);
    try { self->setCameraFacing(yaw, pitch); RETURN_THIS; }
    catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Sprite, GetCameraFacing)
    METHOD_SIGNATURE("Return the apparent artwork viewpoint in radians.", [object CameraFacing], 0, ());
    REQUIRE_ARG_COUNT(0);
    const auto facing = self->getCameraFacing();
    OBJECT_REF result = OBJECT_CREATE_EMPTY(0);
    OBJECT_SET_PROPERTY_VALUE(result, SYMBOL(yaw), NUM2VAL(facing.yaw));
    OBJECT_SET_PROPERTY_VALUE(result, SYMBOL(pitch), NUM2VAL(facing.pitch));
    RETURN_OBJECT(result);
    END

METHOD_IMPL(Sprite, SetOpacity)
	METHOD_SIGNATURE("sets the opacity level for this sprite (0.0 to 1.0)", [this], 1, (number opacity));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_NUMBER_ARG(1, opacity);
	self->setOpacity(opacity);
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, GetOpacity)
	METHOD_SIGNATURE("", number, 0, ());
    REQUIRE_ARG_COUNT(0);
	float opacity = self->getOpacity();
	RETURN_NUMBER(opacity);
	END
METHOD_IMPL(Sprite, FadeTo)
	METHOD_SIGNATURE("", [this], 3, (number targetOpacity, number durationSeconds, [number int] easing = linearTween));
    REQUIRE_ARG_MIN_COUNT(1);
	REQUIRE_NUMBER_ARG(1, targetOpacity);
	REQUIRE_NUMBER_ARG(2, durationSeconds);
	OPTIONAL_INT32_ARG(3, easing, EasingFuncRef::linearTween);
   	if (easing >= 0 && easing < NUM_EASING_FUNCTIONS) {
    	self->fadeTo(targetOpacity, durationSeconds, gEasingFunctions[easing]);
    } else {
		self->fadeTo(targetOpacity, durationSeconds);
	}
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, FadeIn)
	METHOD_SIGNATURE("", [this], 2, (number durationSeconds, [number int] easing = linearTween));
    REQUIRE_ARG_MIN_COUNT(1);
	REQUIRE_NUMBER_ARG(1, durationSeconds);
	OPTIONAL_INT32_ARG(2, easing, EasingFuncRef::linearTween);
   	if (easing >= 0 && easing < NUM_EASING_FUNCTIONS) {
    	self->fadeIn(durationSeconds, gEasingFunctions[easing]);
    } else {
		self->fadeIn(durationSeconds);
	}
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, FadeOut)
	METHOD_SIGNATURE("", [this], 2, (number durationSeconds, [number int] easing = linearTween));
    REQUIRE_ARG_MIN_COUNT(1);
	REQUIRE_NUMBER_ARG(1, durationSeconds);
	OPTIONAL_INT32_ARG(2, easing, EasingFuncRef::linearTween);
   	if (easing >= 0 && easing < NUM_EASING_FUNCTIONS) {
    	self->fadeOut(durationSeconds, gEasingFunctions[easing]);
    } else {
		self->fadeOut(durationSeconds);
	}
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, IsBehind)
	METHOD_SIGNATURE("", boolean, 1, ([object Sprite*] sprite));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_CPP_OBJECT_ARG(1, sprite, Sprite);
	bool behind = self->isBehind(sprite);
	RETURN_BOOL(behind);
	END
METHOD_IMPL(Sprite, GetZOrder)
	METHOD_SIGNATURE("", [number int], 0, ());
    REQUIRE_ARG_COUNT(0);
	int zorder = self->getZOrder();
	RETURN_INTEGER(zorder);
	END
METHOD_IMPL(Sprite, MoveBehind)
	METHOD_SIGNATURE("make this sprite be drawn before another sprite (visually behind)", [this], 1, ([object Sprite*] sprite));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_CPP_OBJECT_ARG(1, sprite, Sprite);
	self->moveBehind(sprite);
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, MoveInFrontOf)
	METHOD_SIGNATURE("make this sprite be drawn just after another sprite (visually in front of)", [this], 1, ([object Sprite*] sprite));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_CPP_OBJECT_ARG(1, sprite, Sprite);
	self->moveInFrontOf(sprite);
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, MoveToFront)
	METHOD_SIGNATURE("put this sprite in front of all others in its layer", [this], 0, ());
    REQUIRE_ARG_COUNT(0);
	self->moveToFront();
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, MoveToBack)
	METHOD_SIGNATURE("put this sprite behind all others in its layer", [this], 0, ());
    REQUIRE_ARG_COUNT(0);
	self->moveToBack();
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, SetupFrameCollider)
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
METHOD_IMPL(Sprite, SetupAnimationCollider)
    METHOD_SIGNATURE("Follow authored animation collision boxes", [object Collider&], 0, ());
    try { REQUIRE_ARG_COUNT(0); auto* result=&self->setupAnimationCollider(); RETURN_CPP_OBJECT(result,Collider); }
    catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(Sprite, SetFrameCollisionMask)
    METHOD_SIGNATURE("Assign a mask to frames using an image.", [this], 2, ([object Image*] frameImage, [object Image*] maskImage));
    try { REQUIRE_ARG_COUNT(2); REQUIRE_CPP_OBJECT_ARG(1,image,Image); Image* mask=nullptr; if(!VALUE_IS_NULL(ARGV[1])) { REQUIRE_CPP_OBJECT_ARG(2,value,Image); mask=value; }
        self->setFrameCollisionMask(image,mask); RETURN_THIS;
    } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
%#ifndef PDG_NO_GUI
METHOD_IMPL(Sprite, SetWantsMouseOverEvents)
	METHOD_SIGNATURE("enables or disables mouse over event generation for this sprite", [this], 1, (boolean wantsThem = true));
    OPTIONAL_BOOL_ARG(1, wantsThem, true);
	self->setWantsMouseOverEvents(wantsThem);
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, SetWantsClickEvents)
	METHOD_SIGNATURE("enables or disables click event generation for this sprite", [this], 1, (boolean wantsThem = true));
    OPTIONAL_BOOL_ARG(1, wantsThem, true);
	self->setWantsClickEvents(wantsThem);
	RETURN_THIS;
	END
METHOD_IMPL(Sprite, SetMouseDetectMode)
	METHOD_SIGNATURE("sets the mouse detection mode for this sprite", [this], 1, ([number int] collisionType = collide_BoundingBox));
    OPTIONAL_INT32_ARG(1, collisionType, Sprite::collide_BoundingBox);
	self->setMouseDetectMode(collisionType);
	RETURN_THIS;
	END
%#endif // !PDG_NO_GUI
METHOD_IMPL(Sprite, GetLayer)
	METHOD_SIGNATURE("get the layer that contains this sprite", [object SpriteLayer*], 0, ());
    REQUIRE_ARG_COUNT(0);
	SpriteLayer* layer = self->getLayer();
	RETURN_CPP_OBJECT(layer, SpriteLayer);
	END
METHOD_IMPL(Sprite, On)
	METHOD_SIGNATURE("Register a numeric Sprite event or a string animation lifecycle event.", [object IEventHandler*], 2, ({ [number int] eventCode, function func | string event, [function AnimationEventHandler] handler }));
	REQUIRE_ARG_COUNT(2);
    if(VALUE_IS_STRING(ARGV[0])) {
        OBJECT_SAVE_WEAK(self->mAnimatedScriptObj, THIS);
        REQUIRE_STRING_ARG(1, event);
        REQUIRE_FUNCTION_ARG(2, handler);
        try { self->on(event,MakeAnimationEventHandler(handler)); RETURN_THIS; }
        catch(const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    }
	REQUIRE_INT32_ARG(1, eventCode);
	REQUIRE_FUNCTION_ARG(2, func);
	ScriptEventHandler* handler = new ScriptEventHandler(func);
	if (!handler) RETURN_NULL;
	long evtCode;
	if (eventCode <= pdg::Sprite::action_CollideWall) {
		evtCode = pdg::eventType_SpriteCollide;
	} else if (eventCode <= pdg::Sprite::action_FadeOutComplete) {
		evtCode = pdg::eventType_SpriteAnimate;
	} else {
		evtCode = pdg::eventType_SpriteTouch;
	}
	self->addHandler(handler, evtCode);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

// Sprite convenience event methods
METHOD_IMPL(Sprite, OnCollideSprite)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptEventHandler* handler = new ScriptEventHandler(func);
	if (!handler) {
		DEBUG_ONLY( OS::_DOUT("OnCollideSprite: failed to create handler"); )
		RETURN_NULL;
	}
	self->addHandler(handler, pdg::eventType_SpriteCollide);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

METHOD_IMPL(Sprite, OnCollideWall)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptEventHandler* handler = new ScriptEventHandler(func);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteCollide);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

METHOD_IMPL(Sprite, OnOffscreen)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptAnimationEventHandler* handler = new ScriptAnimationEventHandler(func, pdg::Sprite::action_Offscreen);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteAnimate);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

METHOD_IMPL(Sprite, OnOnscreen)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptAnimationEventHandler* handler = new ScriptAnimationEventHandler(func, pdg::Sprite::action_Onscreen);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteAnimate);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

METHOD_IMPL(Sprite, OnExitLayer)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptAnimationEventHandler* handler = new ScriptAnimationEventHandler(func, pdg::Sprite::action_ExitLayer);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteAnimate);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

METHOD_IMPL(Sprite, OnAnimationLoop)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptEventHandler* handler = new ScriptEventHandler(func);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteAnimate);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

METHOD_IMPL(Sprite, OnAnimationEnd)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptAnimationEventHandler* handler = new ScriptAnimationEventHandler(func, pdg::Sprite::action_AnimationEnd);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteAnimate);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

METHOD_IMPL(Sprite, OnAnimationBlendComplete)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptAnimationEventHandler* handler = new ScriptAnimationEventHandler(func, pdg::Sprite::action_AnimationBlendComplete);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteAnimate);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END
METHOD_IMPL(Sprite, OnRigPhysicsRecoveryComplete)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptAnimationEventHandler* handler = new ScriptAnimationEventHandler(func, pdg::Sprite::action_RigPhysicsRecoveryComplete);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteAnimate);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

METHOD_IMPL(Sprite, OnFadeComplete)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptAnimationEventHandler* handler = new ScriptAnimationEventHandler(func, pdg::Sprite::action_FadeComplete);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteAnimate);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

METHOD_IMPL(Sprite, OnFadeInComplete)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptAnimationEventHandler* handler = new ScriptAnimationEventHandler(func, pdg::Sprite::action_FadeInComplete);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteAnimate);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

METHOD_IMPL(Sprite, OnFadeOutComplete)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptAnimationEventHandler* handler = new ScriptAnimationEventHandler(func, pdg::Sprite::action_FadeOutComplete);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteAnimate);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

%#ifndef PDG_NO_GUI
METHOD_IMPL(Sprite, HitTestInCamera)
    METHOD_SIGNATURE("Test a port point through this Sprite's effective camera.", boolean, 2, ([object Point const&] point, [object Camera*] camera));
    try { REQUIRE_ARG_COUNT(2); REQUIRE_POINT_ARG(1,point); REQUIRE_CPP_OBJECT_ARG(2,camera,Camera); RETURN_BOOL(self->hitTestInCamera(point,camera)); }
    catch(const std::exception& error){THROW_ERR(error.what());}
    END
%#endif
METHOD_IMPL(Sprite, OnMouseMove)
    METHOD_SIGNATURE("Observe Sprite hover movement; return true to consume pointer delivery.", [object IEventHandler*], 1, (function func));
    REQUIRE_ARG_COUNT(1); REQUIRE_FUNCTION_ARG(1,func);
    auto* handler=new ScriptTouchEventHandler(func,pdg::Sprite::touch_MouseMove);
    self->addHandler(handler,pdg::eventType_SpriteTouch);RETURN_CPP_OBJECT(handler,IEventHandler);
    END

METHOD_IMPL(Sprite, OnMouseEnter)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptTouchEventHandler* handler = new ScriptTouchEventHandler(func, pdg::Sprite::touch_MouseEnter);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteTouch);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

METHOD_IMPL(Sprite, OnMouseLeave)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptTouchEventHandler* handler = new ScriptTouchEventHandler(func, pdg::Sprite::touch_MouseLeave);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteTouch);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

METHOD_IMPL(Sprite, OnMouseDown)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptTouchEventHandler* handler = new ScriptTouchEventHandler(func, pdg::Sprite::touch_MouseDown);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteTouch);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

METHOD_IMPL(Sprite, OnMouseUp)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptTouchEventHandler* handler = new ScriptTouchEventHandler(func, pdg::Sprite::touch_MouseUp);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteTouch);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

METHOD_IMPL(Sprite, OnMouseClick)
	METHOD_SIGNATURE("", [object IEventHandler*], 1, (function func));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, func);
	ScriptTouchEventHandler* handler = new ScriptTouchEventHandler(func, pdg::Sprite::touch_MouseClick);
	if (!handler) RETURN_NULL;
	self->addHandler(handler, pdg::eventType_SpriteTouch);
	RETURN_CPP_OBJECT(handler, IEventHandler);
	END

%#ifdef PDG_SPRITER_SUPPORT
METHOD_IMPL(Sprite, GetSpriterCollisionBox)
	METHOD_SIGNATURE("get a Spriter collision box by name", [object RotatedRect], 1, (string boxName));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_STRING_ARG(1, boxName);
	pdg::RotatedRect rect = self->getSpriterCollisionBox(boxName);
	RETURN( RECT2VAL(rect) );
	END

METHOD_IMPL(Sprite, IsSpriterCollisionActive)
	METHOD_SIGNATURE("check if a Spriter collision box is active", boolean, 1, (string boxName));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_STRING_ARG(1, boxName);
	bool active = self->isSpriterCollisionActive(boxName);
	RETURN_BOOL(active);
	END

METHOD_IMPL(Sprite, GetSpriterCollisionBoxCount)
	METHOD_SIGNATURE("get the number of active Spriter collision boxes", number, 0, ());
	REQUIRE_ARG_COUNT(0);
	int count = self->getSpriterCollisionBoxCount();
	RETURN_INTEGER(count);
	END

METHOD_IMPL(Sprite, GetSpriterCollisionBoxName)
	METHOD_SIGNATURE("get the name of a Spriter collision box by index", string, 1, (number index));
	REQUIRE_ARG_COUNT(1);
	REQUIRE_INT32_ARG(1, index);
	const char* name = self->getSpriterCollisionBoxName(index);
	if (name) {
		RETURN_STRING(name);
	} else {
		RETURN_NULL;
	}
	END


%#endif // PDG_SPRITER_SUPPORT


%#ifdef PDG_SPRITER_SUPPORT

METHOD_IMPL(Sprite, SeekAnimation)
    METHOD_SIGNATURE("select an independent clip time in floating-point seconds", undefined, 2, (string clip, number timeSeconds));
    REQUIRE_ARG_COUNT(2); REQUIRE_STRING_ARG(1,clip); REQUIRE_NUMBER_ARG(2,timeSeconds);
    try {self->seekAnimation(clip,timeSeconds);} catch(const std::exception& error) {THROW_ERR(error.what());RETURN_NULL;}
    NO_RETURN;
    END
METHOD_IMPL(Sprite, TransitionToAnimation)
    METHOD_SIGNATURE("select an independent clip time in floating-point seconds", undefined, 3, (string clip, number timeSeconds, number durationSeconds));
    REQUIRE_ARG_COUNT(3); REQUIRE_STRING_ARG(1,clip); REQUIRE_NUMBER_ARG(2,timeSeconds);
    REQUIRE_NUMBER_ARG(3,durationSeconds);
    try {self->transitionToAnimation(clip,timeSeconds,durationSeconds);} catch(const std::exception& error) {THROW_ERR(error.what());RETURN_NULL;}
    NO_RETURN;
    END


METHOD_IMPL(Sprite, EnableAnimationPose)
    METHOD_SIGNATURE("enable fixed-hierarchy poses using a reference clip at time zero", boolean, 1, (string referenceAnimation));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_STRING_ARG(1, referenceAnimation);
    RETURN_BOOL(self->enableAnimationPose(referenceAnimation));
    END


METHOD_IMPL(Sprite, SampleAnimationPose)
    METHOD_SIGNATURE("sample an independent pose at a floating-point seconds timestamp", object, 2, (string clip, number timeSeconds));
    REQUIRE_ARG_COUNT(2);
    REQUIRE_STRING_ARG(1, clip);
    REQUIRE_NUMBER_ARG(2, timeSeconds);
    try { RETURN_OBJECT(animationSnapshotValue(PDG_POSE_SCRIPT_ARGUMENTS, self->sampleAnimationPose(clip, timeSeconds))); }
    catch (const std::exception&) { THROW_ERR("Invalid animation pose sample, clip or time"); RETURN_NULL; }
    END
%#undef PDG_POSE_SCRIPT_PARAMETERS
%#endif


METHOD_IMPL(Sprite, GetAttachmentPart)
    METHOD_SIGNATURE("mounting Part controlling this Sprite root, or null", [object Part*], 0, ());
    REQUIRE_ARG_COUNT(0); auto* mount=self->getAttachmentPart(); RETURN_CPP_OBJECT(mount,Part);
    END
METHOD_IMPL(Sprite, CreatePart)
    METHOD_SIGNATURE("create an independently animated Part owned by this Sprite", [object Part*], 1, (string name));
    REQUIRE_ARG_COUNT(1); REQUIRE_STRING_ARG(1, name);
    try { auto* part = self->createPart(name); RETURN_CPP_OBJECT(part, Part); }
    catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Sprite, TransferPart)
    METHOD_SIGNATURE("move a Part and optional subtree into this Sprite", [object Part*], 1, ([object Part*] part, boolean includeDescendants = true));
    REQUIRE_ARG_MIN_COUNT(1); REQUIRE_CPP_OBJECT_ARG(1, part, Part); OPTIONAL_BOOL_ARG(2, descendants, true);
    try { auto* result=self->transferPart(part,descendants); RETURN_CPP_OBJECT(result,Part); }
    catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Sprite, GetPart)
    METHOD_SIGNATURE("get a Part by its per-Sprite ID, or null", [object Part*], 1, ([number uint] id));
    REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1, id);
    if (!std::isfinite(id) || id < 0 || id > partId_None || std::floor(id) != id) { THROW_RANGE_ERR("Expected a Part ID"); RETURN_NULL; }
    auto* part = self->getPart(static_cast<PartId>(id)); RETURN_CPP_OBJECT(part, Part);
    END
// @pdg-contract {"name":"Sprite.findPart","value":{"returns":{"type":"object Part","nullable":true},"params":{"name":{"one_of":[{"type":"string"},{"type":"object Bone"},{"type":"object Part"}]}}}}
METHOD_IMPL(Sprite, FindPart)
    METHOD_SIGNATURE("find a Part by its unique name, or null", [object Part*], 1, (string name));
    REQUIRE_ARG_COUNT(1); REQUIRE_STRING_ARG(1, name);
    auto* part = self->findPart(name); RETURN_CPP_OBJECT(part, Part);
    END
METHOD_IMPL(Sprite, GetPartCount)
    METHOD_SIGNATURE("", [number uint], 0, ()); REQUIRE_ARG_COUNT(0);
    RETURN_UINT32(self->getPartCount());
    END
METHOD_IMPL(Sprite, GetPartNames)
    METHOD_SIGNATURE("owned names in creation order", [object Array], 0, ()); REQUIRE_ARG_COUNT(0);
    const auto names = self->getPartNames();
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    auto result = JSObjectMakeArray(ctx, 0, nullptr, exception);
    for (size_t i = 0; i < names.size(); ++i) JSObjectSetPropertyAtIndex(ctx, result, i, STR2VAL(names[i].c_str()), exception);
    %#else
    auto result = v8::Array::New(isolate);
    for (size_t i = 0; i < names.size(); ++i) result->Set(isolate->GetCurrentContext(), i, STR2VAL(names[i].c_str())).ToChecked();
    %#endif
    RETURN_OBJECT(result);
    END
METHOD_IMPL(Sprite, RemovePart)
    METHOD_SIGNATURE("detach a Part; retained references keep their local state", boolean, 1, ([number uint] id));
    REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1, id);
    if (!std::isfinite(id) || id < 0 || id > partId_None || std::floor(id) != id) { THROW_RANGE_ERR("Expected a Part ID"); RETURN_NULL; }
    try { RETURN_BOOL(self->removePart(static_cast<PartId>(id))); }
    catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Sprite, ClearParts)
    METHOD_SIGNATURE("detach all Parts", undefined, 0, ()); REQUIRE_ARG_COUNT(0);
    try { self->clearParts(); NO_RETURN; }
    catch (const std::exception& error) { THROW_ERR(error.what()); }
    END

CLEANUP_IMPL(Sprite)

%#ifdef PDG_USING_JAVASCRIPT_CORE
Sprite* New_Sprite(SCRIPT_ARGS) { return new Sprite(); }
%#else
SpriteWrap::SpriteWrap(SCRIPT_ARGS) : cppPtr_(New_Sprite(args)) {}
SpriteWrap::~SpriteWrap() {
    if (cppPtr_) {
        cppPtr_->mSpriteScriptObj.Reset(); cppPtr_->mAnimatedScriptObj.Reset();
        cppPtr_->mEventEmitterScriptObj.Reset(); cppPtr_->mISerializableScriptObj.Reset();
        cppPtr_->release(); cppPtr_ = nullptr;
    }
}
Sprite* New_Sprite(SCRIPT_ARGS) {
    if (s_Sprite_InNewFromCpp) return nullptr;
    auto* isolate = args.GetIsolate();
    auto* sprite = new Sprite();
    sprite->addRef();
    SPRITE_SAVE_WEAK(sprite, args.This());
    return sprite;
}
%#endif


METHOD_IMPL(Sprite, ReadPhysics)
    METHOD_SIGNATURE("optional body or shared NoPhysics; this never creates a body", [object PhysicsBody], 0, ());
    try {
        REQUIRE_ARG_COUNT(0); auto* body=&static_cast<PhysicsBody&>(self->physics); RETURN_CPP_OBJECT(body,PhysicsBody);
    } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Sprite, SetupPhysicsBody)
    METHOD_SIGNATURE("set up the body, applying mass and inertia on every call", [object PhysicsBody&], 0, (number mass = 1, number momentOfInertia = 1));
    try {
        OPTIONAL_NUMBER_ARG(1,mass,1.0); OPTIONAL_NUMBER_ARG(2,inertia,1.0); auto* body=&self->setupPhysicsBody(mass,inertia); RETURN_CPP_OBJECT(body,PhysicsBody);
    } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Sprite, RemovePhysicsBody)
    METHOD_SIGNATURE("detach the body; retained references keep their state", undefined, 0, ());
    try {
        REQUIRE_ARG_COUNT(0); self->removePhysicsBody(); NO_RETURN;
    } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Sprite, ReadCollider)
    METHOD_SIGNATURE("", [object Collider&], 0, ());
    try { REQUIRE_ARG_COUNT(0); auto* result=&static_cast<Collider&>(self->collider); RETURN_CPP_OBJECT(result,Collider); } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Sprite, SetupCollider)
    METHOD_SIGNATURE("set up the collision geometry association", [object Collider&], 0, ());
    try { REQUIRE_ARG_COUNT(0); auto* result=&self->setupCollider(); RETURN_CPP_OBJECT(result,Collider); } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Sprite, RemoveCollider)
    METHOD_SIGNATURE("", undefined, 0, ());
    try { REQUIRE_ARG_COUNT(0); self->removeCollider(); NO_RETURN; } catch (const std::exception& error) { THROW_ERR(error.what()); }
    END

} // pdg namespace

/* @pdg-member
{
  "name": "Sprite.Sprite",
  "type": "constructor",
  "params": [],
  "returns": "object Sprite",
  "brief": "Create a Sprite instance."
}
*/

/* @pdg-schema
{
  "name": "AnimationBonePose",
  "value": {
    "kind": "record",
    "fields": {
      "name": {
        "type": "string"
      },
      "parent": {
        "type": "number",
        "nullable": true
      }
    },
    "extends": [
      "AnimationTransform"
    ]
  }
}
*/

/* @pdg-schema
{
  "name": "RigObjectPose",
  "value": {
    "kind": "record",
    "fields": {
      "name": {
        "type": "string"
      },
      "parent": {
        "type": "number",
        "nullable": true
      },
      "kind": {
        "type": "number"
      }
    },
    "extends": [
      "AnimationTransform"
    ]
  }
}
*/

/* @pdg-schema
{
  "name": "AnimationVariable",
  "value": {
    "kind": "record",
    "fields": {
      "object": {
        "type": "string"
      },
      "name": {
        "type": "string"
      },
      "type": {
        "type": "number"
      },
      "value": {
        "one_of": [
          {
            "type": "string"
          },
          {
            "type": "number"
          }
        ]
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "AnimationTags",
  "value": {
    "kind": "record",
    "fields": {
      "object": {
        "type": "string"
      },
      "tags": {
        "items": {
          "type": "string"
        }
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "AnimationPose",
  "value": {
    "kind": "record",
    "fields": {
      "rigRevision": {
        "type": "string"
      },
      "bones": {
        "items": {
          "schema": "AnimationBonePose"
        }
      },
      "rigObjects": {
        "items": {
          "schema": "RigObjectPose"
        }
      },
      "variables": {
        "items": {
          "schema": "AnimationVariable"
        }
      },
      "tags": {
        "items": {
          "schema": "AnimationTags"
        }
      }
    },
    "description": "Independent pose snapshot; bone and binding transforms are local to their parent."
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.getAnimationPose",
  "value": {
    "returns": {
      "schema": "AnimationPose",
      "ownership": "owned"
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.sampleAnimationPose",
  "value": {
    "returns": {
      "schema": "AnimationPose",
      "ownership": "owned"
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.getAnimationBoneTransform",
  "value": {
    "returns": {
      "schema": "AnimationTransform",
      "ownership": "owned"
    },
    "params": {
      "name": {
        "one_of": [
          {
            "type": "string"
          },
          {
            "type": "number uint"
          },
          {
            "type": "object Bone"
          },
          {
            "type": "object Part"
          }
        ]
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.getRigObjectTransform",
  "value": {
    "returns": {
      "schema": "AnimationTransform",
      "ownership": "owned"
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.getAnimationBoneNames",
  "value": {
    "returns": {
      "items": {
        "type": "string"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.getRigObjectNames",
  "value": {
    "returns": {
      "items": {
        "type": "string"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.getAppliedCharacterMaps",
  "value": {
    "returns": {
      "items": {
        "type": "string"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.getPartNames",
  "value": {
    "returns": {
      "items": {
        "type": "string"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.getRigPhysicsSetupWarnings",
  "value": {
    "returns": {
      "items": {
        "type": "string"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "AnimationDrawBounds",
  "value": {
    "kind": "record",
    "fields": {
      "left": {
        "type": "number"
      },
      "top": {
        "type": "number"
      },
      "right": {
        "type": "number"
      },
      "bottom": {
        "type": "number"
      },
      "uncullable": {
        "type": "boolean"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.getAnimationDrawBounds",
  "value": {
    "returns": {
      "schema": "AnimationDrawBounds"
    }
  }
}
*/

/* @pdg-schema
{
  "name": "AnimationIKResult",
  "value": {
    "kind": "record",
    "fields": {
      "reachError": {
        "type": "number"
      },
      "reachable": {
        "type": "boolean"
      },
      "clamped": {
        "type": "boolean"
      },
      "limited": {
        "type": "boolean"
      },
      "stretched": {
        "type": "boolean"
      }
    }
  }
}
*/



// @pdg-member {"name":"Sprite.addFramesImage","native_binding":{"allow_raw_pointers":true,"binding_name":"_addFramesImage"}}

// @pdg-member {"name":"Sprite.startFrameAnimation","native_binding":{"binding_name":"_startFrameAnimation"}}

/* @pdg-class
{
  "name": "Sprite",
  "native_binding": {
    "browser": {
      "generate": true,
      "base": "pdg::AnimatedBase",
      "support_bindings": [
        {
          "name": "_addNativeEventBridge",
          "symbol": "pdg::emscriptenSpriteAddEventBridge"
        }
      ],
      "defaults": {
        "exceptions": "javascript",
        "arguments": "idl"
      },
      "events": {
        "families": [
          {
            "event": "eventType_SpriteCollide",
            "field": "action",
            "methods": {
              "onCollideSprite": 0,
              "onCollideWall": 1
            }
          },
          {
            "event": "eventType_SpriteAnimate",
            "field": "action",
            "methods": {
              "onOffscreen": 2,
              "onOnscreen": 3,
              "onExitLayer": 4,
              "onAnimationLoop": 8,
              "onAnimationEnd": 9,
              "onFadeComplete": 10,
              "onFadeInComplete": 11,
              "onFadeOutComplete": 12,
              "onAnimationBlendComplete": 15,
              "onRigPhysicsRecoveryComplete": 17,
              "onIKTargetReached": 18,
              "onIKTargetObstructed": 19
            }
          },
          {
            "event": "eventType_SpriteTouch",
            "field": "touchType",
            "methods": {
              "onMouseEnter": 20,
              "onMouseLeave": 21,
              "onMouseDown": 22,
              "onMouseUp": 23,
              "onMouseClick": 24,
              "onMouseMove": 25
            }
          }
        ],
        "selector": "on"
      }
    }
  }
}
*/

// @pdg-member {"name":"Sprite.hasAnimation","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteHasAnimation"}}

// @pdg-member {"name":"Sprite.seekAnimation","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteSeekAnimation"}}

// @pdg-member {"name":"Sprite.transitionToAnimation","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteTransitionToAnimation"}}

// @pdg-member {"name":"Sprite.isAnimationTransitioning","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.getAnimationTransitionProgress","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.hasRigPhysics","native_binding":{"browser":{}}}


// @pdg-member {"name":"Sprite.setupRigPhysics","native_binding":{"browser":{},"signature":"pdg::Sprite&(double,double)"}}

// @pdg-member {"name":"Sprite.attachRigPhysicsPart","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.detachRigPhysicsPart","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.isRigPhysicsPartAttached","native_binding":{"browser":{},"allow_raw_pointers":true}}

// @pdg-member {"name":"Sprite.setRigPhysicsRoot","native_binding":{"browser":{},"signature":"pdg::Sprite&(pdg::AnimationBoneId)"}}

// @pdg-member {"name":"Sprite.getRigPhysicsRoot","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.clearRigPhysicsRoot","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.getRigPhysicsSetupWarnings","native_binding":{"browser":{},"adapter":"browser.emscriptenSpriteGetRigPhysicsSetupWarnings"}}

// @pdg-member {"name":"Sprite.setRigPhysicsMode","native_binding":{"browser":{},"adapter":"browser.emscriptenSpriteSetRigPhysicsMode"}}

// @pdg-member {"name":"Sprite.getRigPhysicsMode","native_binding":{"browser":{},"adapter":"browser.emscriptenSpriteGetRigPhysicsMode"}}

// @pdg-member {"name":"Sprite.setRigPhysicsDriveSettings","native_binding":{"browser":{},"adapter":"browser.emscriptenSpriteSetRigPhysicsDriveSettings"}}

// @pdg-member {"name":"Sprite.getRigPhysicsDriveSettings","native_binding":{"browser":{},"adapter":"browser.emscriptenSpriteGetRigPhysicsDriveSettings"}}

// @pdg-member {"name":"Sprite.removeRigPhysics","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.addAnimationDrawable","native_binding":{"browser":{},"adapter":"browser.emscriptenSpriteAddAnimationDrawable"}}

// @pdg-member {"name":"Sprite.removeAnimationDrawable","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.clearAnimationDrawables","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.setAnimationDrawableEnabled","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.getAnimationDrawableError","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.getAnimationDrawBounds","native_binding":{"browser":{},"adapter":"browser.emscriptenSpriteGetAnimationDrawBounds"}}




// @pdg-member {"name":"Sprite.addAnimationModifier","native_binding":{"browser":{},"adapter":"browser.emscriptenSpriteAddAnimationModifier"}}

// @pdg-member {"name":"Sprite.removeAnimationModifier","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.clearAnimationModifiers","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.getAnimationModifierError","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.setAnimationSource","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.getAnimationSource","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.isAnimationDrawingSupported","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.setAnimationDebugDraw","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.getAnimationDebugDraw","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.enableAnimationPose","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteEnableAnimationPose"}}

// @pdg-member {"name":"Sprite.disableAnimationPose","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.isAnimationPoseEnabled","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.getAnimationRigError","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.getAnimationPose","native_binding":{"browser":{},"adapter":"browser.emscriptenSpriteGetAnimationPose"}}

// @pdg-member {"name":"Sprite.sampleAnimationPose","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteSampleAnimationPose"}}

// @pdg-member {"name":"Sprite.getAnimationBoneNames","native_binding":{"browser":{},"adapter":"browser.emscriptenSpriteGetAnimationBoneNames"}}
// @pdg-member {"name":"Sprite.getBone","native_binding":{"browser":{},"adapter":"Sprite.getBone"}}

// @pdg-member {"name":"Sprite.getRigObjectNames","native_binding":{"browser":{},"adapter":"browser.emscriptenSpriteGetRigObjectNames"}}

// @pdg-member {"name":"Sprite.getAnimationBoneTransform","native_binding":{"browser":{},"adapter":"browser.emscriptenSpriteGetAnimationBoneTransform","binding_name":"_getAnimationBoneTransform"}}

// @pdg-member {"name":"Sprite.getRigObjectTransform","native_binding":{"browser":{},"adapter":"browser.emscriptenSpriteGetRigObjectTransform","binding_name":"_getRigObjectTransform"}}

// @pdg-member {"name":"Sprite.setAnimationBoneTransform","native_binding":{"browser":{},"adapter":"browser.emscriptenSpriteSetAnimationBoneTransform"}}

// @pdg-member {"name":"Sprite.clearAnimationBoneTransforms","native_binding":{"browser":{}}}

// @pdg-member {"name":"Sprite.startAnimation","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteStartAnimation"}}

// @pdg-member {"name":"Sprite.applyCharacterMap","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteApplyCharacterMap"}}

// @pdg-member {"name":"Sprite.removeCharacterMap","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteRemoveCharacterMap"}}

// @pdg-member {"name":"Sprite.removeAllCharacterMaps","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"}}}

// @pdg-member {"name":"Sprite.getAppliedCharacterMaps","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteGetAppliedCharacterMaps"}}

// @pdg-member {"name":"Sprite.enableSpriterEvents","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"}}}

// @pdg-member {"name":"Sprite.areSpriterEventsEnabled","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"}}}

// @pdg-member {"name":"Sprite.blendToAnimation","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteBlendToAnimation"}}

// @pdg-member {"name":"Sprite.isBlending","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"}}}

// @pdg-member {"name":"Sprite.getBlendProgress","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"}}}

// @pdg-member {"name":"Sprite.pauseAnimation","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"}}}

// @pdg-member {"name":"Sprite.resumeAnimation","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"}}}

// @pdg-member {"name":"Sprite.stopAnimation","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"}}}

// @pdg-member {"name":"Sprite.isAnimationPlaying","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"}}}

// @pdg-member {"name":"Sprite.isAnimationPaused","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"}}}

// @pdg-member {"name":"Sprite.getAnimationProgress","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"}}}

// @pdg-member {"name":"Sprite.hasAttachPoint","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteHasAttachPoint"}}

// @pdg-member {"name":"Sprite.getAttachPoint","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteGetAttachPoint"}}

// @pdg-member {"name":"Sprite.attachSprite","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteAttachSprite","allow_raw_pointers":true}}

// @pdg-member {"name":"Sprite.detachSprite","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"allow_raw_pointers":true}}

// @pdg-member {"name":"Sprite.activateSubEntity","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteActivateSubEntity"}}

// @pdg-member {"name":"Sprite.getSpriterCollisionBox","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteGetCollisionBox"}}

// @pdg-member {"name":"Sprite.isSpriterCollisionActive","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteIsCollisionActive"}}

// @pdg-member {"name":"Sprite.getSpriterCollisionBoxCount","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"}}}

// @pdg-member {"name":"Sprite.getSpriterCollisionBoxName","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"},"adapter":"browser.emscriptenSpriteGetCollisionBoxName"}}

// Remaining custom calls adapt component references, loading, serialization,
// draw-helper callbacks, or static functions exposed as instance methods.

// @pdg-member {"name":"Sprite.deserialize","native_binding":{"browser":{"generate":false}}}
// @pdg-member {"name":"Sprite.getAttachedSprite","native_binding":{"browser":{"generate":false}}}
// @pdg-member {"name":"Sprite.getPartNames","native_binding":{"browser":{"generate":false}}}
// @pdg-member {"name":"Sprite.getSerializedSize","native_binding":{"browser":{"generate":false}}}
// @pdg-member {"name":"Sprite.serialize","native_binding":{"browser":{"generate":false}}}
// @pdg-member {"name":"Sprite.setDrawHelper","native_binding":{"browser":{"generate":false}}}
// @pdg-member {"name":"Sprite.setPostDrawHelper","native_binding":{"browser":{"generate":false}}}
// @pdg-member {"name":"Sprite.setupAnimationCollider","native_binding":{"browser":{"guard":"PDG_SPRITER_SUPPORT"}}}


// @pdg-contract {"name":"Sprite.onMouseMove","value":{"params":{"func":{"schema":"SpriteTouchNotificationCallback"}}}}

namespace pdg {
static OBJECT_REF ikNumericValue(PROCEDURAL_PARAMETERS,const std::vector<double>& values){
%#ifdef PDG_USING_JAVASCRIPT_CORE
    auto result=JSObjectMakeArray(ctx,0,nullptr,exception);for(unsigned i=0;i<values.size();++i)JSObjectSetPropertyAtIndex(ctx,result,i,JSValueMakeNumber(ctx,values[i]),exception);return result;
%#else
    auto result=v8::Array::New(isolate,values.size());for(unsigned i=0;i<values.size();++i)(void)result->Set(isolate->GetCurrentContext(),i,v8::Number::New(isolate,values[i])).ToChecked();return result;
%#endif
}
struct ScriptIKSolver {
%#ifdef PDG_USING_JAVASCRIPT_CORE
    JSGlobalContextRef context;JSObjectRef function;
    ScriptIKSolver(JSContextRef ctx,JSObjectRef callback):context(JSGlobalContextRetain(JSContextGetGlobalContext(ctx))),function(callback){JSValueProtect(context,function);}
    ~ScriptIKSolver(){JSValueUnprotect(context,function);JSGlobalContextRelease(context);}
    IKOutput invoke(const IKInput& input){JSContextRef ctx=context;JSValueRef error=nullptr;JSValueRef* exception=&error;JSValueRef argv[]={ikNumericValue(ctx,exception,encodeIKInput(input))};auto result=JSObjectCallAsFunction(ctx,function,nullptr,1,argv,exception);if(error)throw std::runtime_error("IK solver callback failed");return decodeIKOutput(proceduralBindingValues(ctx,exception,result));}
%#else
    v8::Isolate* isolate;v8::Global<v8::Context> context;v8::Global<v8::Function> function;
    ScriptIKSolver(v8::Isolate* engine,v8::Local<v8::Function> callback):isolate(engine),context(engine,engine->GetCurrentContext()),function(engine,callback){}
    IKOutput invoke(const IKInput& input){v8::HandleScope handles(isolate);auto ctx=context.Get(isolate);v8::Context::Scope scope(ctx);v8::TryCatch catcher(isolate);v8::Local<v8::Value> argv[]={ikNumericValue(isolate,encodeIKInput(input))},result;if(!function.Get(isolate)->Call(ctx,v8::Undefined(isolate),1,argv).ToLocal(&result)){v8::String::Utf8Value message(isolate,catcher.Exception());throw std::runtime_error(*message?*message:"IK solver callback failed");}return decodeIKOutput(proceduralBindingValues(isolate,result));}
%#endif
};

FUNCTION_IMPL(SolveIKBuiltin)
    METHOD_SIGNATURE("Internal FABRIK value solver.", object, 1, (object values));
    REQUIRE_ARG_COUNT(1);try{auto input=decodeIKInput(proceduralBindingValues(PROCEDURAL_ARGUMENTS,ARGV[0]));RETURN_OBJECT(ikNumericValue(PROCEDURAL_ARGUMENTS,encodeIKOutput(solverFABRIK(input))));}catch(const std::exception& error){THROW_ERR(error.what());}
    END
}
namespace pdg {
FUNCTION_IMPL(SolveCCDIKBuiltin)
    METHOD_SIGNATURE("Internal CCD value solver.", object, 1, (object values));
    REQUIRE_ARG_COUNT(1);try{auto input=decodeIKInput(proceduralBindingValues(PROCEDURAL_ARGUMENTS,ARGV[0]));RETURN_OBJECT(ikNumericValue(PROCEDURAL_ARGUMENTS,encodeIKOutput(solverCCDIK(input))));}catch(const std::exception& error){THROW_ERR(error.what());}
    END
}

namespace pdg {
METHOD_IMPL(Sprite, IKControllerCount)
    METHOD_SIGNATURE("Internal IK registration count.", [number uint], 0, ());REQUIRE_ARG_COUNT(0);RETURN_NUMBER(self->getIKControllers().size());
    END
METHOD_IMPL(Sprite, IKControllerAt)
    METHOD_SIGNATURE("Internal IK registration lookup.", [object IKController*], 1, ([number uint] index));REQUIRE_ARG_COUNT(1);REQUIRE_UINT32_ARG(1,index);try{auto controllers=self->getIKControllers();if(index>=controllers.size())throw std::out_of_range("IK controller index");RETURN_CPP_OBJECT(controllers[index],IKController);}catch(const std::exception& error){THROW_ERR(error.what());}
    END
}
// @pdg-member {"name":"pdg._solverFABRIK","type":"function","native":true,"params":[{"name":"values","type":"object","contract":{"items":{"type":"number"}}}],"returns":"object","native_binding":{"symbol":"pdg::browserIKBuiltin","signature":"emscripten::val(const emscripten::val&)","browser":{"generate":true}},"returns_contract":{"items":{"type":"number"}},"internal":true}
// @pdg-member {"name":"pdg._solverCCDIK","type":"function","native":true,"params":[{"name":"values","type":"object","contract":{"items":{"type":"number"}}}],"returns":"object","native_binding":{"symbol":"pdg::browserCCDIKBuiltin","signature":"emscripten::val(const emscripten::val&)","browser":{"generate":true}},"returns_contract":{"items":{"type":"number"}},"internal":true}

namespace pdg {
METHOD_IMPL(Sprite, OnIKTargetReached)
    METHOD_SIGNATURE("Receive an IK endpoint transition on the Sprite.", [object IEventHandler*], 1, (function func));
    REQUIRE_FUNCTION_ARG(1,func);auto* handler=new ScriptAnimationEventHandler(func,pdg::Sprite::action_IKTargetReached);
    self->addHandler(handler,pdg::eventType_SpriteAnimate);RETURN_CPP_OBJECT(handler,IEventHandler);
    END
}

namespace pdg {
METHOD_IMPL(Sprite, OnIKTargetObstructed)
    METHOD_SIGNATURE("Receive an IK endpoint transition on the Sprite.", [object IEventHandler*], 1, (function func));
    REQUIRE_FUNCTION_ARG(1,func);auto* handler=new ScriptAnimationEventHandler(func,pdg::Sprite::action_IKTargetObstructed);
    self->addHandler(handler,pdg::eventType_SpriteAnimate);RETURN_CPP_OBJECT(handler,IEventHandler);
    END
}

%#ifdef PDG_SPRITER_SUPPORT
namespace pdg {

}
%#endif
// @pdg-member {"name":"Sprite.setRigPhysicsRootMode","native_binding":{"browser":{"generate":true}}}
// @pdg-member {"name":"Sprite.getRigPhysicsRootMode","native_binding":{"browser":{"generate":true}}}

namespace pdg {
METHOD_IMPL(Sprite, AddAnimationDrawable)
    METHOD_SIGNATURE("attach artwork to an animation bone", [number uint], 2, ({ [object Drawing const&] drawing | [function AnimationDrawableCallback] callback }, [object AnimationDrawableOptions] options));
    REQUIRE_ARG_MIN_COUNT(3);REQUIRE_STRING_ARG(3,slot);
    if(!VALUE_IS_FUNCTION(ARGV[0])){
        EXTRACT_CPP_OBJECT_OR_SUBCLASS_VALUE(ARGV[0],drawing,Drawing);
        if(!drawing){THROW_TYPE_ERR("Expected a Drawing or callback");RETURN_NULL;}
        try{auto options=decodeAnimationDrawableOptions(rigPhysicsValues(PDG_POSE_SCRIPT_ARGUMENTS,ARGV[1]),slot);RETURN_NUMBER(self->addAnimationDrawable(options,*drawing));}
        catch(const std::exception& error){THROW_ERR(error.what());RETURN_NULL;}
    }
    REQUIRE_FUNCTION_ARG(1,callback);
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    auto saved=std::make_shared<AnimationScriptDrawing>(ctx,callback);
    %#else
    auto saved=std::make_shared<AnimationScriptDrawing>(isolate,callback);
    %#endif
    try{auto options=decodeAnimationDrawableOptions(rigPhysicsValues(PDG_POSE_SCRIPT_ARGUMENTS,ARGV[1]),slot);RETURN_NUMBER(self->addAnimationDrawable(options,[saved](auto context){return saved->draw(context);}));}
    catch(const std::exception& error){THROW_ERR(error.what());RETURN_NULL;}
    END
METHOD_IMPL(Sprite, AddAnimationModifier)
    METHOD_SIGNATURE("register a synchronous borrowed-pose callback", [number uint], 1, (function callback, [number int] stage = animationStage_PreConstraint, [number int] order = 0));
    REQUIRE_ARG_MIN_COUNT(1); REQUIRE_FUNCTION_ARG(1,callback);
    OPTIONAL_NUMBER_ARG(2,stage,0); OPTIONAL_NUMBER_ARG(3,order,0);
    if (!std::isfinite(stage) || stage != std::floor(stage) || stage < 0 || stage > 2 ||
        !std::isfinite(order) || order != std::floor(order) || order < -2147483648.0 || order > 2147483647.0) {
        THROW_RANGE_ERR("Expected integer animation stage and order"); RETURN_NULL;
    }
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    auto saved=std::make_shared<AnimationScriptModifier>(ctx,callback);
    %#else
    auto saved=std::make_shared<AnimationScriptModifier>(isolate,callback);
    %#endif
    try { RETURN_NUMBER(self->addAnimationModifier([saved](auto view,const auto& context){saved->invoke(view,context);},static_cast<int>(stage),static_cast<int>(order))); }
    catch(const std::exception& error) { THROW_ERR(error.what()); RETURN_NULL; }
    END
METHOD_IMPL(Sprite, AttachRigPhysicsPart)
    METHOD_SIGNATURE("Register a physical Part in a physical rig's mass assembly.", [this], 1, ([object Part*] part, [object Part*] parent = null));
    REQUIRE_ARG_MIN_COUNT(1);REQUIRE_CPP_OBJECT_ARG(1,part,Part);
    Part* parent=nullptr;
    if(ARGC>1 && !VALUE_IS_NULL(ARGV[1])) { REQUIRE_CPP_OBJECT_ARG(2,value,Part);parent=value; }
    try { self->attachRigPhysicsPart(part,parent); } catch(const std::exception& error) { THROW_ERR(error.what()); RETURN_NULL; }
    RETURN_THIS;
    END
METHOD_IMPL(Sprite, ClearAnimationBoneTransforms)
    METHOD_SIGNATURE("", undefined, 0, ());
    REQUIRE_ARG_COUNT(0);
    self->clearAnimationBoneTransforms();
    NO_RETURN;
    END

METHOD_IMPL(Sprite, ClearAnimationDrawables)
    METHOD_SIGNATURE("release all drawing callbacks", undefined, 0, ());
    REQUIRE_ARG_COUNT(0);self->clearAnimationDrawables();NO_RETURN;
    END
METHOD_IMPL(Sprite, ClearAnimationModifiers)
    METHOD_SIGNATURE("remove all pose callbacks at the next evaluation boundary", undefined, 0, ());
    REQUIRE_ARG_COUNT(0); self->clearAnimationModifiers(); NO_RETURN;
    END
METHOD_IMPL(Sprite, ClearRigPhysicsRoot)
    METHOD_SIGNATURE("Restore automatic physical root selection.", [this], 0, ());
    REQUIRE_ARG_COUNT(0);
    try { self->clearRigPhysicsRoot(); } catch(const std::exception& error) { THROW_ERR(error.what()); RETURN_NULL; }
    RETURN_THIS;
    END
METHOD_IMPL(Sprite, CreateIK)
    METHOD_SIGNATURE("Internal registered IK chain factory.", [object IKController*], 3, (object values, function solver, number builtin));
    REQUIRE_ARG_COUNT(3);REQUIRE_FUNCTION_ARG(2,callback);REQUIRE_INT32_ARG(3,builtin);
    try {auto values=proceduralBindingValues(PROCEDURAL_ARGUMENTS,ARGV[0]);if(values.size()<5)throw std::invalid_argument("IK requires solver options and two Parts");IKOptions options;options.tolerance=values[0];if(!std::isfinite(values[1])||values[1]!=std::floor(values[1])||values[1]<1||values[1]>256)throw std::invalid_argument("Invalid IK iteration count");options.maxIterations=int(values[1]);if(!std::isfinite(values[2])||values[2]!=std::floor(values[2])||std::abs(values[2])>1)throw std::invalid_argument("Invalid IK bend direction");options.bendDirection=int(values[2]);std::vector<Part*> chain;for(size_t i=3;i<values.size();++i){if(!std::isfinite(values[i])||values[i]!=std::floor(values[i])||values[i]<0||values[i]>4294967295.0)throw std::invalid_argument("Invalid IK Part ID");auto* p=self->getPart(PartId(values[i]));if(!p)throw std::invalid_argument("Unknown IK Part");chain.push_back(p);}if(builtin<0||builtin>2)throw std::invalid_argument("Invalid IK solver identity");IKSolver solver=builtin==2?solverCCDIK:solverFABRIK;
    if(!builtin){
%#ifdef PDG_USING_JAVASCRIPT_CORE
    auto saved=std::make_shared<ScriptIKSolver>(ctx,callback);
%#else
    auto saved=std::make_shared<ScriptIKSolver>(isolate,callback);
%#endif
    solver=[saved](const IKInput& input){return saved->invoke(input);};}
    auto* result=self->createIK(chain,std::move(solver),options);RETURN_CPP_OBJECT(result,IKController);
    }catch(const std::exception& error){THROW_ERR(error.what());}
    END
METHOD_IMPL(Sprite, DetachRigPhysicsPart)
    METHOD_SIGNATURE("Release a Part or subtree from the physics assembly.", [this], 1, ([object Part*] part, boolean includeDescendants = true));
    REQUIRE_ARG_MIN_COUNT(1);REQUIRE_CPP_OBJECT_ARG(1,part,Part);OPTIONAL_BOOL_ARG(2,descendants,true);
    try { self->detachRigPhysicsPart(part,descendants); } catch(const std::exception& error) { THROW_ERR(error.what()); RETURN_NULL; }
    RETURN_THIS;
    END
METHOD_IMPL(Sprite, DisableAnimationPose)
    METHOD_SIGNATURE("", undefined, 0, ());
    REQUIRE_ARG_COUNT(0);
    self->disableAnimationPose();
    NO_RETURN;
    END

METHOD_IMPL(Sprite, GetAnimationBoneNames)
    METHOD_SIGNATURE("", [object Array], 0, ());
    REQUIRE_ARG_COUNT(0);
    auto names = self->getAnimationBoneNames();
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    auto result = JSObjectMakeArray(ctx, 0, nullptr, exception);
    for (size_t i = 0; i < names.size(); ++i) JSObjectSetPropertyAtIndex(ctx, result, i, STR2VAL(names[i].c_str()), exception);
    %#else
    auto result = v8::Array::New(isolate);
    for (size_t i = 0; i < names.size(); ++i) (void)result->Set(isolate->GetCurrentContext(), i, STR2VAL(names[i].c_str())).ToChecked();
    %#endif
    RETURN_OBJECT(result);
    END
METHOD_IMPL(Sprite, GetAnimationBoneTransform)
    METHOD_SIGNATURE("read an owned transform in local, rig or world coordinates", object, 1, (string name, [number int] space = animationSpace_Local));
    REQUIRE_ARG_MIN_COUNT(1);
    REQUIRE_STRING_ARG(1, name);
    OPTIONAL_NUMBER_ARG(2, space, static_cast<int>(animationSpace_Local));
    if (space != static_cast<int>(animationSpace_Local) && space != static_cast<int>(animationSpace_Rig) && space != static_cast<int>(animationSpace_World)) {
        THROW_RANGE_ERR("Expected an animationSpace integer constant"); RETURN_NULL;
    }
    const int coordinateSpace = static_cast<int>(space);
    try { RETURN_OBJECT(animationTransformValue(PDG_POSE_SCRIPT_ARGUMENTS, self->getAnimationBoneTransform(name, coordinateSpace))); }
    catch (const std::exception& error) { THROW_ERR(error.what()); RETURN_NULL; }
    END
METHOD_IMPL(Sprite, GetAnimationDebugDraw)
    METHOD_SIGNATURE("read per-instance animationDebug flag bits", [number int], 0, ());
    REQUIRE_ARG_COUNT(0);
    RETURN_INTEGER(self->getAnimationDebugDraw());
    END
METHOD_IMPL(Sprite, GetAnimationDrawBounds)
    METHOD_SIGNATURE("read conservative visual bounds in owning-layer coordinates", object, 0, ());
    REQUIRE_ARG_COUNT(0);
    try{RETURN_OBJECT(animationDrawingBoundsValue(PDG_POSE_SCRIPT_ARGUMENTS,self->getAnimationDrawBounds()));}catch(const std::exception& error){THROW_ERR(error.what());RETURN_NULL;}
    END



METHOD_IMPL(Sprite, GetAnimationDrawableError)
    METHOD_SIGNATURE("read a disabled drawable failure", string, 1, ([number uint] id));
    REQUIRE_ARG_COUNT(1);REQUIRE_NUMBER_ARG(1,id);
    if(!std::isfinite(id)||id<1||id>4294967295.0||id!=std::floor(id)){THROW_RANGE_ERR("Invalid drawable ID");RETURN_NULL;}
    try{const auto error=self->getAnimationDrawableError(static_cast<uint32_t>(id));RETURN_STRING(error.c_str());}catch(const std::exception& error){THROW_ERR(error.what());RETURN_NULL;}
    END

METHOD_IMPL(Sprite, GetAnimationModifierError)
    METHOD_SIGNATURE("read a disabled callback's diagnostic", string, 1, ([number uint] id));
    REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,id);
    if (!std::isfinite(id) || id != std::floor(id) || id < 1 || id > 4294967295.0) { THROW_RANGE_ERR("Invalid modifier ID"); RETURN_NULL; }
    try { RETURN_STRING(self->getAnimationModifierError(static_cast<uint32_t>(id)).c_str()); }
    catch(const std::exception& error) { THROW_ERR(error.what()); RETURN_NULL; }
    END
METHOD_IMPL(Sprite, GetAnimationPose)
    METHOD_SIGNATURE("copy the final local pose into an owned snapshot", object, 0, ());
    REQUIRE_ARG_COUNT(0);
    try { RETURN_OBJECT(animationSnapshotValue(PDG_POSE_SCRIPT_ARGUMENTS, self->getAnimationPose())); }
    catch (const std::exception&) { THROW_ERR("Animation pose is not available"); RETURN_NULL; }
    END
METHOD_IMPL(Sprite, GetAnimationRigError)
    METHOD_SIGNATURE("", string, 0, ());
    REQUIRE_ARG_COUNT(0);
    RETURN_STRING(self->getAnimationRigError().c_str());
    END
METHOD_IMPL(Sprite, GetAnimationSource)
    METHOD_SIGNATURE("read the animation source integer constant", [number int], 0, ());
    REQUIRE_ARG_COUNT(0); RETURN_INTEGER(self->getAnimationSource());
    END

METHOD_IMPL(Sprite, GetAnimationTransitionProgress)
    METHOD_SIGNATURE("read normalized independently timed crossfade progress", number, 0, ());
    REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getAnimationTransitionProgress());
    END

METHOD_IMPL(Sprite, GetBone)
    METHOD_SIGNATURE("Get animated controls for a bone in the current rig.", [object Bone*], 1, ({ string name | [number uint] id }));
    REQUIRE_ARG_COUNT(1);
    try {
        Bone* bone;
        if(VALUE_IS_STRING(ARGV[0])) { REQUIRE_STRING_ARG(1,name);bone=self->getBone(name); }
        else { REQUIRE_UINT32_ARG(1,id);bone=self->getBone(id); }
        RETURN_CPP_OBJECT(bone,Bone);
    } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END


METHOD_IMPL(Sprite, GetRigObjectNames)
    METHOD_SIGNATURE("", [object Array], 0, ());
    REQUIRE_ARG_COUNT(0);
    auto names = self->getRigObjectNames();
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    auto result = JSObjectMakeArray(ctx, 0, nullptr, exception);
    for (size_t i = 0; i < names.size(); ++i) JSObjectSetPropertyAtIndex(ctx, result, i, STR2VAL(names[i].c_str()), exception);
    %#else
    auto result = v8::Array::New(isolate);
    for (size_t i = 0; i < names.size(); ++i) (void)result->Set(isolate->GetCurrentContext(), i, STR2VAL(names[i].c_str())).ToChecked();
    %#endif
    RETURN_OBJECT(result);
    END
METHOD_IMPL(Sprite, GetRigObjectTransform)
    METHOD_SIGNATURE("read an owned transform in local, rig or world coordinates", object, 1, (string name, [number int] space = animationSpace_Local));
    REQUIRE_ARG_MIN_COUNT(1);
    REQUIRE_STRING_ARG(1, name);
    OPTIONAL_NUMBER_ARG(2, space, static_cast<int>(animationSpace_Local));
    if (space != static_cast<int>(animationSpace_Local) && space != static_cast<int>(animationSpace_Rig) && space != static_cast<int>(animationSpace_World)) {
        THROW_RANGE_ERR("Expected an animationSpace integer constant"); RETURN_NULL;
    }
    const int coordinateSpace = static_cast<int>(space);
    try { RETURN_OBJECT(animationTransformValue(PDG_POSE_SCRIPT_ARGUMENTS, self->getRigObjectTransform(name, coordinateSpace))); }
    catch (const std::exception& error) { THROW_ERR(error.what()); RETURN_NULL; }
    END
METHOD_IMPL(Sprite, GetRigPhysicsDriveSettings)
    METHOD_SIGNATURE("copy a bone's configured drive settings or return null", object, 1, ({string bone | [number uint] bone}));
    REQUIRE_ARG_COUNT(1); REQUIRE_UINT32_ARG(1,bone);
    try {
        const auto settings=self->getRigPhysicsDriveSettings(bone);
        if(!settings) RETURN_NULL;
        const double values[]={settings->maxForce,settings->maxTorque,settings->frequency,settings->dampingRatio,double(settings->direction)};
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        auto result=JSObjectMakeArray(ctx,0,nullptr,exception);
        for(unsigned i=0;i<5;++i)JSObjectSetPropertyAtIndex(ctx,result,i,NUM2VAL(values[i]),exception);
        %#else
        auto result=v8::Array::New(isolate);
        for(unsigned i=0;i<5;++i)(void)result->Set(isolate->GetCurrentContext(),i,NUM2VAL(values[i])).ToChecked();
        %#endif
        RETURN_OBJECT(result);
    } catch(const std::exception& error){THROW_ERR(error.what());RETURN_NULL;}
    END

METHOD_IMPL(Sprite, GetRigPhysicsMode)
    METHOD_SIGNATURE("query actual whole-rig or selected bone control", [number int], 0, ({string bone = undefined | [number uint] bone = undefined}, boolean includeDescendants = false));
    REQUIRE_ARG_COUNT(2); REQUIRE_NUMBER_ARG(1,bone); REQUIRE_BOOL_ARG(2,descendants);
    try { RETURN_NUMBER(bone<0?self->getRigPhysicsMode():self->getRigPhysicsMode(AnimationBoneId(bone),descendants)); }
    catch(const std::exception& error){THROW_ERR(error.what());RETURN_NULL;}
    END
METHOD_IMPL(Sprite, GetRigPhysicsRoot)
    METHOD_SIGNATURE("get the selected physical root bone ID", [number uint], 0, ());
    REQUIRE_ARG_COUNT(0);
    try { RETURN_NUMBER(self->getRigPhysicsRoot()); } catch(const std::exception& error) { THROW_ERR(error.what()); RETURN_NULL; }
    END

METHOD_IMPL(Sprite, GetRigPhysicsRootMode)
    METHOD_SIGNATURE("Read Fixed or Follow frame ownership.", [number int], 0, ());
    REQUIRE_ARG_COUNT(0);try{RETURN_NUMBER(self->getRigPhysicsRootMode());}catch(const std::exception& error){THROW_ERR(error.what());}
    END
METHOD_IMPL(Sprite, GetRigPhysicsSetupWarnings)
    METHOD_SIGNATURE("copy setup geometry diagnostics", [object Array], 0, ());
    REQUIRE_ARG_COUNT(0);
    auto names = self->getRigPhysicsSetupWarnings();
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    auto result = JSObjectMakeArray(ctx, 0, nullptr, exception);
    for (size_t i = 0; i < names.size(); ++i) JSObjectSetPropertyAtIndex(ctx, result, i, STR2VAL(names[i].c_str()), exception);
    %#else
    auto result = v8::Array::New(isolate);
    for (size_t i = 0; i < names.size(); ++i) (void)result->Set(isolate->GetCurrentContext(), i, STR2VAL(names[i].c_str())).ToChecked();
    %#endif
    RETURN_OBJECT(result);
    END
METHOD_IMPL(Sprite, HasRigPhysics)
    METHOD_SIGNATURE("test physical animation state", boolean, 0, ());
    REQUIRE_ARG_COUNT(0);RETURN_BOOL(self->hasRigPhysics());
    END
METHOD_IMPL(Sprite, IsAnimationDrawingSupported)
    METHOD_SIGNATURE("test GUI drawing capability without changing pose state", boolean, 0, ());
    REQUIRE_ARG_COUNT(0);
    RETURN_BOOL(self->isAnimationDrawingSupported());
    END
METHOD_IMPL(Sprite, IsAnimationPoseEnabled)
    METHOD_SIGNATURE("", boolean, 0, ());
    REQUIRE_ARG_COUNT(0);
    RETURN_BOOL(self->isAnimationPoseEnabled());
    END




METHOD_IMPL(Sprite, IsAnimationTransitioning)
    METHOD_SIGNATURE("test independently timed crossfade state", boolean, 0, ());
    REQUIRE_ARG_COUNT(0); RETURN_BOOL(self->isAnimationTransitioning());
    END


METHOD_IMPL(Sprite, IsRigPhysicsPartAttached)
    METHOD_SIGNATURE("test whether a Part contributes to this generated rig assembly", boolean, 1, ([object Part const*] part));
    REQUIRE_ARG_COUNT(1);REQUIRE_CPP_OBJECT_ARG(1,part,Part);RETURN_BOOL(self->isRigPhysicsPartAttached(part));
    END
METHOD_IMPL(Sprite, RemoveAnimationDrawable)
    METHOD_SIGNATURE("remove a drawing registration at a safe frame boundary", undefined, 1, ([number uint] id));
    REQUIRE_ARG_COUNT(1);REQUIRE_NUMBER_ARG(1,id);
    if(!std::isfinite(id)||id<1||id>4294967295.0||id!=std::floor(id)){THROW_RANGE_ERR("Invalid drawable ID");RETURN_NULL;}
    self->removeAnimationDrawable(static_cast<uint32_t>(id));NO_RETURN;
    END

METHOD_IMPL(Sprite, RemoveAnimationModifier)
    METHOD_SIGNATURE("remove a modifier at the next evaluation boundary", undefined, 1, ([number uint] id));
    REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,id);
    if (!std::isfinite(id) || id != std::floor(id) || id < 1 || id > 4294967295.0) { THROW_RANGE_ERR("Invalid modifier ID"); RETURN_NULL; }
    self->removeAnimationModifier(static_cast<uint32_t>(id)); NO_RETURN;
    END


METHOD_IMPL(Sprite, RemoveRigPhysics)
    METHOD_SIGNATURE("recover animation control and remove the physical rig", undefined, 0, (number recoveryTime = 0.5, [number int] direction = rotationDirection_AsSpecified));
    REQUIRE_ARG_MIN_COUNT(0);OPTIONAL_NUMBER_ARG(1,seconds,0.5); OPTIONAL_INT32_ARG(2,direction,rotationDirection_AsSpecified);
    try{self->removeRigPhysics(seconds,direction);}catch(const std::exception& error){THROW_ERR(error.what());RETURN_NULL;}
    NO_RETURN;
    END



METHOD_IMPL(Sprite, SetAnimationBoneTransform)
    METHOD_SIGNATURE("set a persistent absolute local bone override", undefined, 2, (string name, object transform));
    REQUIRE_ARG_COUNT(2);
    REQUIRE_STRING_ARG(1, name);
    if (!VALUE_IS_OBJECT(ARGV[1])) { THROW_TYPE_ERR("Expected an animation transform object"); RETURN_NULL; }
    OBJECT_REF object = VAL2OBJ(ARGV[1]);
    AnimationTransform transform;
    {
        VALUE value = OBJECT_GET_PROPERTY(object, SYMBOL(x));
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        if (!value || (exception && *exception)) { RETURN_NULL; }
        %#else
        if (value.IsEmpty()) { RETURN_NULL; }
        %#endif
        if (!VALUE_IS_NUMBER(value)) { THROW_TYPE_ERR("Animation transform fields must all be numbers"); RETURN_NULL; }
        transform.x = VAL2NUM(value);
    }
    {
        VALUE value = OBJECT_GET_PROPERTY(object, SYMBOL(y));
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        if (!value || (exception && *exception)) { RETURN_NULL; }
        %#else
        if (value.IsEmpty()) { RETURN_NULL; }
        %#endif
        if (!VALUE_IS_NUMBER(value)) { THROW_TYPE_ERR("Animation transform fields must all be numbers"); RETURN_NULL; }
        transform.y = VAL2NUM(value);
    }
    {
        VALUE value = OBJECT_GET_PROPERTY(object, SYMBOL(rotation));
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        if (!value || (exception && *exception)) { RETURN_NULL; }
        %#else
        if (value.IsEmpty()) { RETURN_NULL; }
        %#endif
        if (!VALUE_IS_NUMBER(value)) { THROW_TYPE_ERR("Animation transform fields must all be numbers"); RETURN_NULL; }
        transform.rotation = VAL2NUM(value);
    }
    {
        VALUE value = OBJECT_GET_PROPERTY(object, SYMBOL(scaleX));
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        if (!value || (exception && *exception)) { RETURN_NULL; }
        %#else
        if (value.IsEmpty()) { RETURN_NULL; }
        %#endif
        if (!VALUE_IS_NUMBER(value)) { THROW_TYPE_ERR("Animation transform fields must all be numbers"); RETURN_NULL; }
        transform.scaleX = VAL2NUM(value);
    }
    {
        VALUE value = OBJECT_GET_PROPERTY(object, SYMBOL(scaleY));
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        if (!value || (exception && *exception)) { RETURN_NULL; }
        %#else
        if (value.IsEmpty()) { RETURN_NULL; }
        %#endif
        if (!VALUE_IS_NUMBER(value)) { THROW_TYPE_ERR("Animation transform fields must all be numbers"); RETURN_NULL; }
        transform.scaleY = VAL2NUM(value);
    }
    {
        VALUE value = OBJECT_GET_PROPERTY(object, SYMBOL(alpha));
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        if (!value || (exception && *exception)) { RETURN_NULL; }
        %#else
        if (value.IsEmpty()) { RETURN_NULL; }
        %#endif
        if (!VALUE_IS_NUMBER(value)) { THROW_TYPE_ERR("Animation transform fields must all be numbers"); RETURN_NULL; }
        transform.alpha = VAL2NUM(value);
    }
    try { self->setAnimationBoneTransform(name, transform); }
    catch (const std::exception&) { THROW_ERR("Invalid animation bone transform or disabled pose"); RETURN_NULL; }
    NO_RETURN;
    END

METHOD_IMPL(Sprite, SetAnimationDebugDraw)
    METHOD_SIGNATURE("select per-instance animationDebug flag bits", undefined, 1, ([number int] flags));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_NUMBER_ARG(1, flags);
    if (!std::isfinite(flags) || flags < 0 || flags > static_cast<int>(animationDebug_All) || flags != std::floor(flags)) {
        THROW_RANGE_ERR("Expected animationDebug integer flag bits"); RETURN_NULL;
    }
    try { self->setAnimationDebugDraw(static_cast<int>(flags)); }
    catch (const std::exception&) { THROW_ERR("Animation debug drawing requires GUI support and an enabled pose"); RETURN_NULL; }
    NO_RETURN;
    END

METHOD_IMPL(Sprite, SetAnimationDrawableEnabled)
    METHOD_SIGNATURE("enable or disable a drawing registration", undefined, 2, ([number uint] id, boolean enabled));
    REQUIRE_ARG_COUNT(2);REQUIRE_NUMBER_ARG(1,id);REQUIRE_BOOL_ARG(2,enabled);
    if(!std::isfinite(id)||id<1||id>4294967295.0||id!=std::floor(id)){THROW_RANGE_ERR("Invalid drawable ID");RETURN_NULL;}
    try{self->setAnimationDrawableEnabled(static_cast<uint32_t>(id),enabled);}catch(const std::exception& error){THROW_ERR(error.what());RETURN_NULL;}NO_RETURN;
    END


METHOD_IMPL(Sprite, SetAnimationSource)
    METHOD_SIGNATURE("select a clip, reference, or procedural base", undefined, 1, ([number int] source));
    REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,source);
    if (!std::isfinite(source) || source != std::floor(source) || source < 0 || source > 2) { THROW_RANGE_ERR("Invalid animation source"); RETURN_NULL; }
    try { self->setAnimationSource(static_cast<int>(source)); }
    catch(const std::exception& error) { THROW_ERR(error.what()); RETURN_NULL; }
    NO_RETURN;
    END



METHOD_IMPL(Sprite, SetRigPhysicsDriveSettings)
    METHOD_SIGNATURE("Replace drive settings for a skeleton selection.", [this], 1, (object settings, {string bone = undefined | [number uint] bone = undefined}, boolean includeDescendants = false));
    REQUIRE_ARG_COUNT(7); REQUIRE_NUMBER_ARG(1,force); REQUIRE_NUMBER_ARG(2,torque); REQUIRE_NUMBER_ARG(3,frequency); REQUIRE_NUMBER_ARG(4,damping); REQUIRE_INT32_ARG(5,direction); REQUIRE_NUMBER_ARG(6,bone); REQUIRE_BOOL_ARG(7,descendants);
    try { RigPhysicsDriveSettings settings{force,torque,frequency,damping,int(direction)}; if(bone<0)self->setRigPhysicsDriveSettings(settings);else self->setRigPhysicsDriveSettings(settings,AnimationBoneId(bone),descendants); }
    catch(const std::exception& error){THROW_ERR(error.what());RETURN_NULL;} RETURN_THIS;
    END




METHOD_IMPL(Sprite, SetRigPhysicsMode)
    METHOD_SIGNATURE("Select animation control for a physical rig or its bones.", [this], 1, ([number int] mode, {string bone = undefined | [number uint] bone = undefined}, boolean includeDescendants = false, number recoveryTime = 0.5, [number int] direction = rotationDirection_AsSpecified));
    REQUIRE_ARG_COUNT(5); REQUIRE_INT32_ARG(1,mode); REQUIRE_NUMBER_ARG(2,bone); REQUIRE_BOOL_ARG(3,descendants); REQUIRE_NUMBER_ARG(4,seconds); REQUIRE_INT32_ARG(5,direction);
    try { if(bone<0)self->setRigPhysicsMode(mode,seconds,direction);else self->setRigPhysicsMode(mode,AnimationBoneId(bone),descendants,seconds,direction); }
    catch(const std::exception& error){THROW_ERR(error.what());RETURN_NULL;} RETURN_THIS;
    END


METHOD_IMPL(Sprite, SetRigPhysicsRoot)
    METHOD_SIGNATURE("Select the bone receiving whole-Sprite impulses and root follow.", [this], 1, ({number bone | string bone}));
    REQUIRE_ARG_COUNT(1); REQUIRE_UINT32_ARG(1,bone);
    try { self->setRigPhysicsRoot(bone); } catch(const std::exception& error) { THROW_ERR(error.what()); RETURN_NULL; }
    RETURN_THIS;
    END



METHOD_IMPL(Sprite, SetRigPhysicsRootMode)
    METHOD_SIGNATURE("Select Fixed or Follow frame ownership without rebuilding rig physics.", [this], 1, ([number int] mode));
    REQUIRE_INT32_ARG(1,mode);try{self->setRigPhysicsRootMode(mode);RETURN_THIS;}catch(const std::exception& error){THROW_ERR(error.what());}
    END

METHOD_IMPL(Sprite, SetupRigPhysics)
    METHOD_SIGNATURE("Generate a dynamic physical rig from the reference skeleton.", [this], 1, (number totalMass, number unitsPerMeter = 1));
    REQUIRE_ARG_MIN_COUNT(1); REQUIRE_NUMBER_ARG(1,mass); OPTIONAL_NUMBER_ARG(2,units,1);
    try { self->setupRigPhysics(mass,units); } catch(const std::exception& error) { THROW_ERR(error.what()); RETURN_NULL; }
    RETURN_THIS;
    END




}

namespace pdg {
METHOD_IMPL(Sprite, CreateRig)
    METHOD_SIGNATURE("Create an empty procedural skeleton without Spriter.", [this], 0, ());
    REQUIRE_ARG_COUNT(0);try{self->createRig();RETURN_THIS;}catch(const std::exception& error){THROW_ERR(error.what());}
    END
METHOD_IMPL(Sprite, HasProceduralRig)
    METHOD_SIGNATURE("Whether this Sprite has a native procedural rig.", boolean, 0, ());
    REQUIRE_ARG_COUNT(0);RETURN_BOOL(self->hasProceduralRig());
    END
METHOD_IMPL(Sprite, EditProceduralBone)
    METHOD_SIGNATURE("Internal procedural bone definition transport.", [object Bone*], 10, (string name, string parent, number x, number y, number rotation, number scaleX, number scaleY, number alpha, number length, boolean replace));
    REQUIRE_ARG_COUNT(10);REQUIRE_STRING_ARG(1,name);REQUIRE_STRING_ARG(2,parent);
    REQUIRE_NUMBER_ARG(3,x);REQUIRE_NUMBER_ARG(4,y);REQUIRE_NUMBER_ARG(5,rotation);
    REQUIRE_NUMBER_ARG(6,scaleX);REQUIRE_NUMBER_ARG(7,scaleY);REQUIRE_NUMBER_ARG(8,alpha);
    REQUIRE_NUMBER_ARG(9,length);REQUIRE_BOOL_ARG(10,replace);
    try{
        auto* parentBone=*parent?self->getBone(parent):nullptr;
        AnimationTransform reference{x,y,rotation,scaleX,scaleY,alpha};
        if(replace)self->setBoneDefinition(name,parentBone,reference,length);
        auto* bone=replace?self->getBone(name):self->createBone(name,parentBone,reference,length);
        RETURN_CPP_OBJECT(bone,Bone);
    }catch(const std::exception& error){THROW_ERR(error.what());}
    END
METHOD_IMPL(Sprite, RemoveBone)
    METHOD_SIGNATURE("Remove a procedural bone, optionally including descendants.", undefined, 2, (string name, boolean includeDescendants = false));
    REQUIRE_ARG_MIN_COUNT(1);REQUIRE_STRING_ARG(1,name);OPTIONAL_BOOL_ARG(2,descendants,false);
    try{self->removeBone(name,descendants);}catch(const std::exception& error){THROW_ERR(error.what());}
    END
METHOD_IMPL(Sprite, CreateRigAsset)
    METHOD_SIGNATURE("Create a reference-pose Sprite asset with artwork and Joint definitions.", [object Sprite*], 0, ());
    REQUIRE_ARG_COUNT(0);
    try{
        std::unique_ptr<Sprite,void(*)(Sprite*)> asset(self->createRigAsset(),[](Sprite* sprite){sprite->release();});
        auto* result=asset.get();RETURN_CPP_OBJECT(result,Sprite);
    }catch(const std::exception& error){THROW_ERR(error.what());}
    END
}

// @pdg-member {"name":"Sprite.createRigAsset","native_binding":{"adapter":"Sprite.createRigAsset"}}

%#undef PDG_POSE_SCRIPT_ARGUMENTS

namespace pdg {
METHOD_IMPL(Sprite,ReadRig)
    METHOD_SIGNATURE("Current rig or NoRig; does not create a skeleton.",[object AnimationRig*],0,());REQUIRE_ARG_COUNT(0);auto* result=&self->getRig();RETURN_CPP_OBJECT(result,AnimationRig);
END
METHOD_IMPL(Sprite,SetupRig)
    METHOD_SIGNATURE("Create or copy an independently editable skeleton.",[object AnimationRig*],1,([object AnimationRig*] rig = undefined));
    if(ARGC>1){THROW_TYPE_ERR("Expected zero or one rig argument");RETURN_NULL;}try{AnimationRig* result;if(ARGC==0||VALUE_IS_UNDEFINED(ARGV[0]))result=&self->setupRig();else{REQUIRE_CPP_OBJECT_ARG(1,source,AnimationRig);if(!source){THROW_TYPE_ERR("Expected AnimationRig or NoRig");RETURN_NULL;}result=&self->setupRig(*source);}RETURN_CPP_OBJECT(result,AnimationRig);}catch(const std::exception& error){THROW_ERR(error.what());}
END
METHOD_IMPL(Sprite,RemoveRig)
    METHOD_SIGNATURE("Remove the pose rig and detach its controls.",undefined,0,());REQUIRE_ARG_COUNT(0);try{self->removeRig();}catch(const std::exception& error){THROW_ERR(error.what());}
END
}

// @pdg-member {"name":"Sprite.setupRig","native_binding":{"adapter":"Sprite.setupRig"}}
