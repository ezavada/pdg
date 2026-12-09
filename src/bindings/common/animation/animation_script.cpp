// -----------------------------------------------
// animation_script.cpp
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
%#include "pdg/sys/animationrecorder.h"
%#include "../../common/animation/particle_trail_options.h"

namespace pdg {

// The native script library owns builders; wrappers borrow that stable identity.
%#ifdef PDG_USING_JAVASCRIPT_CORE
AnimationScript* New_AnimationScript(SCRIPT_ARGS) { return nullptr; }
static void AnimationScript_finalize(JSObjectRef object) {
    auto* builder=static_cast<AnimationScript*>(JSObjectGetPrivate(object));
    if (builder) { builder->mAnimatedScriptObj=nullptr; builder->mAnimationScriptScriptObj=nullptr; builder->release(); }
    JSObjectSetPrivate(object,nullptr);
}
%#define SCRIPT_BUILDER_SAVE(cppObj, obj) cppObj->mAnimatedScriptObj=obj; cppObj->mAnimationScriptScriptObj=obj
%#else
%#define SCRIPT_BUILDER_SAVE(cppObj, obj) cppObj->mAnimatedScriptObj.Reset(isolate,obj); cppObj->mAnimatedScriptObj.SetWeak(); cppObj->mAnimationScriptScriptObj.Reset(isolate,obj); cppObj->mAnimationScriptScriptObj.SetWeak()
AnimationScript* New_AnimationScript(SCRIPT_ARGS) { return nullptr; }
AnimationScriptWrap::AnimationScriptWrap(SCRIPT_ARGS) : cppPtr_(nullptr) {}
AnimationScriptWrap::~AnimationScriptWrap() {
    if (cppPtr_) { cppPtr_->mAnimatedScriptObj.Reset(); cppPtr_->mAnimationScriptScriptObj.Reset(); cppPtr_->release(); }
}
%#endif
WRAPPER_INITIALIZER_IMPL_REFCOUNTED_FACTORY(AnimationScript, "Animated.defineScript", SCRIPT_BUILDER_SAVE(cppObj,obj); cppObj->addRef())
    EXPORT_DERIVED_CLASS_SYMBOLS("AnimationScript", AnimationScript, AnimatedBase, AnimationScript_finalize, , ,
        HAS_ANIMATED_METHODS(AnimationScript)
        HAS_METHOD(AnimationScript, "_recordAnimationCommand", RecordCommand)
        HAS_METHOD(AnimationScript, "_recordPhysics", RecordPhysics)
        HAS_METHOD(AnimationScript, "getPart", GetPart)
        HAS_METHOD(AnimationScript, "_getIKSelector", GetIK)
        HAS_METHOD(AnimationScript, "endScript", EndScript)
        );
END
ANIMATED_BASE_CLASS_IMPL(AnimationScript)
METHOD_IMPL(AnimationScript, RecordCommand)
#include "animation_recorder_body.inc"
END
METHOD_IMPL(AnimationScript, GetPart)
    METHOD_SIGNATURE("Select a named Part relative to the Sprite playing this script.", [object AnimationScript&], 1, (string name));
    REQUIRE_ARG_COUNT(1);REQUIRE_STRING_ARG(1,name);try{auto* selected=&self->getPart(name);RETURN_CPP_OBJECT(selected,AnimationScript);}catch(const std::exception& error){THROW_ERR(error.what());}
    END
METHOD_IMPL(AnimationScript, GetIK)
    METHOD_SIGNATURE("Select the current Part's optional IK endpoint for recorded actions.", [object AnimationScript&], 0, ());
    REQUIRE_ARG_COUNT(0);try{auto* selected=&self->getIK();RETURN_CPP_OBJECT(selected,AnimationScript);}catch(const std::exception& error){THROW_ERR(error.what());}
    END
METHOD_IMPL(AnimationScript, EndScript)
    METHOD_SIGNATURE("Validate and seal this definition.", [this], 0, ());
    REQUIRE_ARG_COUNT(0);
    try { self->endScript(); RETURN_THIS; }
    catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
END
CLEANUP_IMPL(AnimationScript)
struct NativeScriptEvaluator {
%#ifdef PDG_USING_JAVASCRIPT_CORE
    JSGlobalContextRef context;
    JSObjectRef function;
    NativeScriptEvaluator(JSContextRef ctx, JSObjectRef callback)
        : context(JSGlobalContextRetain(JSContextGetGlobalContext(ctx))),function(callback) { JSValueProtect(context,function); }
    ~NativeScriptEvaluator() { JSValueUnprotect(context,function); JSGlobalContextRelease(context); }
%#else
    v8::Isolate* isolate;
    v8::Global<v8::Context> context;
    v8::Global<v8::Function> function;
    NativeScriptEvaluator(v8::Isolate* engine,v8::Local<v8::Function> callback)
        : isolate(engine),context(engine,engine->GetCurrentContext()),function(engine,callback) {}
    void clear() { context.Reset(); function.Reset(); }
%#endif
    float invokeValue(const float* value=nullptr) {
%#ifdef PDG_USING_JAVASCRIPT_CORE
        auto ctx=context; JSValueRef error=nullptr;
        JSValueRef argument=value?JSValueMakeNumber(ctx,*value):JSValueMakeUndefined(ctx);
        auto result=JSObjectCallAsFunction(ctx,function,nullptr,value?1:0,value?&argument:nullptr,&error);
        if(error) throw std::runtime_error("Animated property callback failed");
        if(value) {
            if(!JSValueIsUndefined(ctx,result) && !JSValueIsNull(ctx,result)) throw std::runtime_error("Animated property setter must return undefined");
            return 0;
        }
        if(!JSValueIsNumber(ctx,result)) throw std::runtime_error("Animated property getter must return a number");
        return JSValueToNumber(ctx,result,&error);
%#else
        if(function.IsEmpty()) throw std::runtime_error("Animated property environment is closed");
        v8::HandleScope handles(isolate); auto ctx=context.Get(isolate); v8::Context::Scope scope(ctx); v8::TryCatch catcher(isolate);
        v8::Local<v8::Value> argument=value?v8::Local<v8::Value>(v8::Number::New(isolate,*value)):v8::Local<v8::Value>(v8::Undefined(isolate)),result;
        if(!function.Get(isolate)->Call(ctx,v8::Undefined(isolate),value?1:0,value?&argument:nullptr).ToLocal(&result)) throw std::runtime_error("Animated property callback failed");
        if(value) {
            if(!result->IsUndefined() && !result->IsNull()) throw std::runtime_error("Animated property setter must return undefined");
            return 0;
        }
        if(!result->IsNumber()) throw std::runtime_error("Animated property getter must return a number");
        return result.As<v8::Number>()->Value();
%#endif
    }
%#ifndef PDG_NO_GUI
    void invokeGrid(const TileDrawContext& info){
%#ifdef PDG_USING_JAVASCRIPT_CORE
        auto ctx=context;JSValueRef error=nullptr;auto object=JSObjectMake(ctx,nullptr,nullptr);
        auto set=[&](const char* name,JSValueRef value){auto key=JSStringCreateWithUTF8CString(name);JSObjectSetProperty(ctx,object,key,value,kJSPropertyAttributeNone,&error);JSStringRelease(key);};
        set("word",JSValueMakeNumber(ctx,info.word));set("userData",JSValueMakeNumber(ctx,info.userData));set("q",JSValueMakeNumber(ctx,info.cell.q));set("r",JSValueMakeNumber(ctx,info.cell.r));
        set("port",info.port->mPortScriptObj?info.port->mPortScriptObj:Port_newFromCpp(ctx,info.port));
        auto corners=JSObjectMakeArray(ctx,0,nullptr,&error);
        for(unsigned i=0;i<info.cornerCount;++i){auto point=info.corners[i];JSObjectSetPropertyAtIndex(ctx,corners,i,JSC_PointToValue(ctx,point,&error),&error);}set("corners",corners);
        JSValueRef argument=object;auto result=JSObjectCallAsFunction(ctx,function,nullptr,1,&argument,&error);
        if(!error&&JSValueIsObject(ctx,result)){auto key=JSStringCreateWithUTF8CString("then");auto then=JSObjectGetProperty(ctx,JSValueToObject(ctx,result,&error),key,&error);JSStringRelease(key);if(!error&&JSValueIsObject(ctx,then)&&JSObjectIsFunction(ctx,JSValueToObject(ctx,then,&error))){SAVE_TYPE_ERR("Tile draw callbacks must complete synchronously");}}
        if(error){SAVE_ERR("Tile draw callback failed");}
%#else
        if(function.IsEmpty())return;v8::HandleScope handles(isolate);auto ctx=context.Get(isolate);v8::Context::Scope scope(ctx);v8::TryCatch catcher(isolate);
        auto object=v8::Object::New(isolate);auto set=[&](const char* name,v8::Local<v8::Value> value){object->Set(ctx,v8::String::NewFromUtf8(isolate,name).ToLocalChecked(),value).Check();};
        set("word",v8::Integer::NewFromUnsigned(isolate,info.word));set("userData",v8::Integer::NewFromUnsigned(isolate,info.userData));set("q",v8::Integer::New(isolate,info.cell.q));set("r",v8::Integer::New(isolate,info.cell.r));
        set("port",info.port->mPortScriptObj.IsEmpty()?PortWrap::NewFromCpp(isolate,info.port):v8::Local<v8::Object>::New(isolate,info.port->mPortScriptObj));
        auto corners=v8::Array::New(isolate,info.cornerCount);for(unsigned i=0;i<info.cornerCount;++i){auto point=info.corners[i];corners->Set(ctx,i,v8_MakeJavascriptPoint(isolate,point)).Check();}set("corners",corners);
        v8::Local<v8::Value> argument=object,result;if(!function.Get(isolate)->Call(ctx,v8::Undefined(isolate),1,&argument).ToLocal(&result)){s_SavedError.Reset(isolate,catcher.Exception());s_HaveSavedError=true;}
        else if(result->IsPromise()){SAVE_TYPE_ERR("Tile draw callbacks must complete synchronously");}
%#endif
    }
%#endif
    bool invoke(const AnimationEvaluationContext& info, const AnimationEvent* event=nullptr) {
%#ifdef PDG_USING_JAVASCRIPT_CORE
        JSContextRef ctx=context; JSValueRef error=nullptr; JSValueRef* exception=&error;
        JSObjectRef target=info.target.mAnimatedScriptObj;
        if (!target) throw std::runtime_error("Animation evaluator target has no script wrapper");
        auto object=JSObjectMake(ctx,nullptr,nullptr);
        JSStringRef targetKey=JSStringCreateWithUTF8CString("target"),timeKey=JSStringCreateWithUTF8CString("elapsedSeconds");
        JSObjectSetProperty(ctx,object,targetKey,target,kJSPropertyAttributeNone,exception);
        JSObjectSetProperty(ctx,object,timeKey,NUM2VAL(info.elapsedSeconds),kJSPropertyAttributeNone,exception);
        JSStringRelease(targetKey); JSStringRelease(timeKey);
        if(event) {
            const auto set=[&](const char* name,JSValueRef value) {
                auto key=JSStringCreateWithUTF8CString(name); JSObjectSetProperty(ctx,object,key,value,kJSPropertyAttributeNone,exception); JSStringRelease(key);
            };
            const auto text=[&](const std::string& value) { auto str=JSStringCreateWithUTF8CString(value.c_str()); auto result=JSValueMakeString(ctx,str); JSStringRelease(str); return result; };
            set("type",text(event->type)); set("scriptName",text(event->scriptName)); set("markName",text(event->markName)); set("operationName",text(event->operationName));
            set("iteration",NUM2VAL(event->iteration)); set("reverse",JSValueMakeBoolean(ctx,event->reverse));
        }
        JSValueRef argument=object;
        auto result=JSObjectCallAsFunction(ctx,function,nullptr,1,&argument,exception);
        if (error) throw std::runtime_error("Animation script evaluator failed");
        if(event) return false;
        if (!JSValueIsBoolean(ctx,result)) throw std::runtime_error("Animation evaluator must return a boolean synchronously");
        return JSValueToBoolean(ctx,result);
%#else
        if (function.IsEmpty()) throw std::runtime_error("Animation script evaluator environment is closed");
        v8::HandleScope handles(isolate); auto ctx=context.Get(isolate); v8::Context::Scope scope(ctx); v8::TryCatch catcher(isolate);
        if (info.target.mAnimatedScriptObj.IsEmpty()) throw std::runtime_error("Animation evaluator target has no script wrapper");
        auto object=v8::Object::New(isolate);
        object->Set(ctx,v8::String::NewFromUtf8Literal(isolate,"target"),v8::Local<v8::Object>::New(isolate,info.target.mAnimatedScriptObj)).Check();
        object->Set(ctx,v8::String::NewFromUtf8Literal(isolate,"elapsedSeconds"),v8::Number::New(isolate,info.elapsedSeconds)).Check();
        if(event) {
            const auto set=[&](const char* name,v8::Local<v8::Value> value) { object->Set(ctx,v8::String::NewFromUtf8(isolate,name).ToLocalChecked(),value).Check(); };
            const auto text=[&](const std::string& value) { return v8::String::NewFromUtf8(isolate,value.c_str()).ToLocalChecked(); };
            set("type",text(event->type)); set("scriptName",text(event->scriptName)); set("markName",text(event->markName)); set("operationName",text(event->operationName));
            set("iteration",v8::Integer::NewFromUnsigned(isolate,event->iteration)); set("reverse",v8::Boolean::New(isolate,event->reverse));
        }
        v8::Local<v8::Value> argument=object,result;
        if (!function.Get(isolate)->Call(ctx,v8::Undefined(isolate),1,&argument).ToLocal(&result)) {
            v8::String::Utf8Value message(isolate,catcher.Exception());
            throw std::runtime_error(*message ? *message : "Animation script evaluator failed");
        }
        if(event) return false;
        if (!result->IsBoolean()) throw std::runtime_error("Animation evaluator must return a boolean synchronously");
        return result->BooleanValue(isolate);
%#endif
    }
};
%#ifndef PDG_USING_JAVASCRIPT_CORE
static std::vector<std::weak_ptr<NativeScriptEvaluator>> scriptEvaluators;
void ClearAnimationEvaluatorCallbacks() {
    for (auto& reference : scriptEvaluators) if (auto callback=reference.lock()) callback->clear();
    scriptEvaluators.clear();
    AnimatedBase::clearScriptLibrary();
}
%#endif
void RegisterScriptAnimatedValue(AnimatedBase& owner,const std::string& name,FUNCTION_REF getter,FUNCTION_REF setter) {
%#ifdef PDG_USING_JAVASCRIPT_CORE
    auto read=std::make_shared<NativeScriptEvaluator>(gMainContext,getter),write=std::make_shared<NativeScriptEvaluator>(gMainContext,setter);
%#else
    auto read=std::make_shared<NativeScriptEvaluator>(v8::Isolate::GetCurrent(),getter),write=std::make_shared<NativeScriptEvaluator>(v8::Isolate::GetCurrent(),setter);
    scriptEvaluators.push_back(read); scriptEvaluators.push_back(write);
%#endif
    owner.registerAnimatedValue(name,[read]{return read->invokeValue();},[write](float value){write->invokeValue(&value);});
}
AnimationEvaluator MakeAnimationEvaluator(FUNCTION_REF function) {
%#ifdef PDG_USING_JAVASCRIPT_CORE
    auto callback=std::make_shared<NativeScriptEvaluator>(gMainContext,function);
%#else
    auto callback=std::make_shared<NativeScriptEvaluator>(v8::Isolate::GetCurrent(),function);
    std::erase_if(scriptEvaluators,[](const auto& reference){return reference.expired();});
    scriptEvaluators.push_back(callback);
%#endif
    return [callback](const AnimationEvaluationContext& info) { return callback->invoke(info); };
}
AnimationEventHandler MakeAnimationEventHandler(FUNCTION_REF function) {
%#ifdef PDG_USING_JAVASCRIPT_CORE
    auto callback=std::make_shared<NativeScriptEvaluator>(gMainContext,function);
%#else
    auto callback=std::make_shared<NativeScriptEvaluator>(v8::Isolate::GetCurrent(),function);
    std::erase_if(scriptEvaluators,[](const auto& reference){return reference.expired();});
    scriptEvaluators.push_back(callback);
%#endif
    return [callback](const AnimationEvent& event) { callback->invoke({event.target,event.elapsedSeconds},&event); };
}

TileDrawCallback MakeTileDrawCallback(FUNCTION_REF function){
%#ifdef PDG_USING_JAVASCRIPT_CORE
    auto callback=std::make_shared<NativeScriptEvaluator>(gMainContext,function);
%#else
    auto callback=std::make_shared<NativeScriptEvaluator>(v8::Isolate::GetCurrent(),function);scriptEvaluators.push_back(callback);
%#endif
    return [callback](const TileDrawContext& info){
%#ifndef PDG_NO_GUI
        callback->invokeGrid(info);
%#endif
    };
}
} // namespace pdg

// @pdg-member {"name":"AnimationScript._getIKSelector","type":"function","native":true,"params":[],"returns":"object AnimationScript","internal":true,"native_binding":{"symbol":"pdg::AnimationScript::getIK","browser":{"generate":true}}}

namespace pdg {
METHOD_IMPL(AnimationScript, RecordPhysics)
    METHOD_SIGNATURE("Internal physics command recorder.", [this], 2, (number operation, array values));
    try{
        REQUIRE_ARG_COUNT(2);REQUIRE_NUMBER_ARG(1,operation);
        std::vector<double> input;
%#ifdef PDG_USING_JAVASCRIPT_CORE
        if(!JSValueIsArray(ctx,ARGV[1]))throw std::invalid_argument("Expected physics values");
        auto array=JSValueToObject(ctx,ARGV[1],exception);auto key=JSStringCreateWithUTF8CString("length");double size=JSValueToNumber(ctx,JSObjectGetProperty(ctx,array,key,exception),exception);JSStringRelease(key);
        if(*exception||size>8)throw std::invalid_argument("Invalid physics array");
        for(unsigned i=0;i<size;++i){auto v=JSObjectGetPropertyAtIndex(ctx,array,i,exception);if(*exception||!JSValueIsNumber(ctx,v))throw std::invalid_argument("Invalid physics number");input.push_back(JSValueToNumber(ctx,v,exception));}
%#else
        if(!ARGV[1]->IsArray())throw std::invalid_argument("Expected physics values");auto array=ARGV[1].As<v8::Array>();if(array->Length()>8)throw std::invalid_argument("Physics array too large");
        for(unsigned i=0;i<array->Length();++i){v8::Local<v8::Value> v;if(!array->Get(isolate->GetCurrentContext(),i).ToLocal(&v)||!v->IsNumber())throw std::invalid_argument("Invalid physics number");input.push_back(v.As<v8::Number>()->Value());}
%#endif
        if(!std::isfinite(operation)||operation!=std::floor(operation)||operation<0||operation>100)throw std::invalid_argument("Invalid physics operation");
        self->recordPhysicsCommand(int(operation),input);RETURN_THIS;
    }catch(const std::exception& error){THROW_ERR(error.what());}
    END
}
