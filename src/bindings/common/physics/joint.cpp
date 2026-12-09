// -----------------------------------------------
// joint.cpp
//
// Class-specific JavaScript bindings.
//
// Written by Ed Zavada, 2013
// Copyright (c) 2013, Dream Rock Studios, LLC
// All Rights Reserved Worldwide
// -----------------------------------------------

#include "pdg_script_macros.h"

%#include "pdg_project.h"

%#define PDG_COMPILING_SCRIPT_IMPL

%#include "pdg_script_impl.h"
%#include "pdg_script_interface.h"

%#include "internals.h"
%#include "pdg-lib.h"

%#include <cstdlib>
%#include <cmath>
%#include <limits>

// Retainable mechanical handles use numeric value transport, with public typed
// attributes installed by pdg.js. This transport is shared by V8 and JSC.
namespace pdg {
%#ifdef PDG_USING_JAVASCRIPT_CORE
Joint* New_Joint(SCRIPT_ARGS) { return nullptr; }
static void Joint_finalize(JSObjectRef object) {
    auto* joint=static_cast<Joint*>(JSObjectGetPrivate(object));
    if(joint){joint->mJointScriptObj=nullptr;JSObjectSetPrivate(object,nullptr);joint->release();}
}
%#define JOINT_SAVE_WEAK(cppObj,obj) cppObj->mJointScriptObj=obj
%#else
%#define JOINT_SAVE_WEAK(cppObj,obj) cppObj->mJointScriptObj.Reset(isolate,obj);cppObj->mJointScriptObj.SetWeak()
JointWrap::JointWrap(SCRIPT_ARGS):cppPtr_(nullptr){}
JointWrap::~JointWrap(){if(cppPtr_){cppPtr_->mJointScriptObj.Reset();cppPtr_->release();cppPtr_=nullptr;}}
%#endif
WRAPPER_INITIALIZER_IMPL_REFCOUNTED_FACTORY(Joint,"PhysicsBody.createJoint",
    JOINT_SAVE_WEAK(cppObj,obj);cppObj->addRef())
    EXPORT_FINALIZED_CLASS_SYMBOLS("Joint", Joint, Joint_finalize, , ,
        HAS_METHOD(Joint,"_getChipmunkConstraint",GetChipmunkConstraint)
        HAS_METHOD(Joint,"_command",Command)
        HAS_METHOD(Joint,"_response",Response)
        HAS_METHOD(Joint,"_break",BreakHandler)
        HAS_METHOD(Joint,"attachBodies",AttachBodies)
        HAS_METHOD(Joint,"detachBodies",DetachBodies)
        HAS_METHOD(Joint,"getBodyA",GetBodyA)
        HAS_METHOD(Joint,"getBodyB",GetBodyB)
    );
    END
%#undef JOINT_SAVE_WEAK
METHOD_IMPL(Joint, AttachBodies)
    METHOD_SIGNATURE("Activate physical solving on a pose connection.", [this], 2, ([object PhysicsBody&] a, [object PhysicsBody&] b));
    try { REQUIRE_ARG_COUNT(2); REQUIRE_CPP_OBJECT_ARG(1,a,PhysicsBody); REQUIRE_CPP_OBJECT_ARG(2,b,PhysicsBody);self->attachBodies(*a,*b);RETURN_THIS; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Joint, DetachBodies)
    METHOD_SIGNATURE("Release physical endpoints while retaining a pose connection.", undefined, 0, ());
    try { REQUIRE_ARG_COUNT(0);self->detachBodies();NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Joint, GetBodyA)
    METHOD_SIGNATURE("First endpoint or NoPhysics after disconnect.", [object PhysicsBody&], 0, ());
    try{REQUIRE_ARG_COUNT(0);auto* result=&self->getBodyA();RETURN_CPP_OBJECT(result,PhysicsBody);}catch(const std::exception& error){THROW_ERR(error.what());}
    END
METHOD_IMPL(Joint, GetBodyB)
    METHOD_SIGNATURE("Second endpoint or NoPhysics after disconnect.", [object PhysicsBody&], 0, ());
    try{REQUIRE_ARG_COUNT(0);auto* result=&self->getBodyB();RETURN_CPP_OBJECT(result,PhysicsBody);}catch(const std::exception& error){THROW_ERR(error.what());}
    END
METHOD_IMPL(Joint, Command)
    METHOD_SIGNATURE("Internal mechanical joint transport.", array, 2, ([number int] operation, array values));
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
        auto output=self->scriptCommand(int(operation),input);
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        auto result=JSObjectMakeArray(ctx,0,nullptr,exception);for(unsigned i=0;i<output.size();++i)JSObjectSetPropertyAtIndex(ctx,result,i,JSValueMakeNumber(ctx,output[i]),exception);RETURN_OBJECT(result);
        %#else
        auto result=v8::Array::New(isolate,output.size());for(unsigned i=0;i<output.size();++i)(void)result->Set(isolate->GetCurrentContext(),i,v8::Number::New(isolate,output[i])).ToChecked();RETURN_OBJECT(result);
        %#endif
    }catch(const std::exception& error){THROW_ERR(error.what());}
    END
}

namespace pdg {
struct ScriptJointResponse : JointResponseSolver {
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    JSGlobalContextRef context;JSObjectRef callback;
    ScriptJointResponse(JSContextRef ctx,JSObjectRef f):context(JSGlobalContextRetain(JSContextGetGlobalContext(ctx))),callback(f){JSValueProtect(context,callback);}
    ~ScriptJointResponse(){JSValueUnprotect(context,callback);JSGlobalContextRelease(context);}
    double effort(const JointCoordinateSample& s)override{JSValueRef error=nullptr;JSValueRef args[]={JSValueMakeNumber(context,s.position),JSValueMakeNumber(context,s.velocity),JSValueMakeNumber(context,s.seconds)};auto v=JSObjectCallAsFunction(context,callback,nullptr,3,args,&error);if(error||!JSValueIsNumber(context,v))throw std::runtime_error("Joint response must return a synchronous number");return JSValueToNumber(context,v,&error);}
    %#else
    v8::Isolate* isolate;v8::Global<v8::Context> context;v8::Global<v8::Function> callback;
    ScriptJointResponse(v8::Isolate* engine,v8::Local<v8::Function> f):isolate(engine),context(engine,engine->GetCurrentContext()),callback(engine,f){}
    double effort(const JointCoordinateSample& s)override{v8::HandleScope handles(isolate);auto ctx=context.Get(isolate);v8::Context::Scope scope(ctx);v8::TryCatch catcher(isolate);v8::Local<v8::Value> args[]={v8::Number::New(isolate,s.position),v8::Number::New(isolate,s.velocity),v8::Number::New(isolate,s.seconds)},value;if(!callback.Get(isolate)->Call(ctx,v8::Undefined(isolate),3,args).ToLocal(&value))throw std::runtime_error("Joint response callback failed");if(!value->IsNumber())throw std::runtime_error("Joint response must return a synchronous number");return value.As<v8::Number>()->Value();}
    %#endif
};
METHOD_IMPL(Joint, Response)
    METHOD_SIGNATURE("Internal runtime response adapter.", [this], 1, (string coordinate, [function JointResponseCallback] callback));
    try{REQUIRE_ARG_MIN_COUNT(1);REQUIRE_STRING_ARG(1,coordinate);
        if(ARGC==1 || (ARGC==2 && VALUE_IS_UNDEFINED(ARGV[1]))){self->solvers.reset(coordinate);RETURN_THIS;}
        REQUIRE_ARG_COUNT(2);REQUIRE_FUNCTION_ARG(2,callback);
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        self->solvers.setResponse(coordinate,std::make_unique<ScriptJointResponse>(ctx,callback));
        %#else
        self->solvers.setResponse(coordinate,std::make_unique<ScriptJointResponse>(isolate,callback));
        %#endif
        RETURN_THIS;
    }catch(const std::exception& error){THROW_ERR(error.what());}
    END
}

namespace pdg {
METHOD_IMPL(Joint, BreakHandler)
    METHOD_SIGNATURE("Internal joint break notification adapter.", [this], 0, ([function JointBreakCallback] callback));
    try{if(ARGC==0 || (ARGC==1&&VALUE_IS_UNDEFINED(ARGV[0]))){self->onBreak({});RETURN_THIS;}
        REQUIRE_ARG_COUNT(1);REQUIRE_FUNCTION_ARG(1,callback);
        %#ifdef PDG_USING_JAVASCRIPT_CORE
        auto saved=std::make_shared<ScriptJointResponse>(ctx,callback);
        %#else
        auto saved=std::make_shared<ScriptJointResponse>(isolate,callback);
        %#endif
        self->onBreak([saved](const JointBreakInfo& info){double result=saved->effort({double(info.reason),info.force,info.torque});if(!std::isfinite(result))throw std::runtime_error("Joint break callback failed");});RETURN_THIS;
    }catch(const std::exception& error){THROW_ERR(error.what());}
    END
}

namespace pdg {
METHOD_IMPL(Joint, GetChipmunkConstraint)
    METHOD_SIGNATURE("Internal borrowed constraint access.", [object CpConstraint*], 0, (uint index = 0));
    OPTIONAL_UINT32_ARG(1,index,0);
%#ifdef PDG_USE_CHIPMUNK_PHYSICS
    auto* constraint=static_cast<cpConstraint*>(self->nativeChipmunkConstraint(index));
    if(!constraint){RETURN_NULL;}
    RETURN_NEW_CPP_OBJECT(constraint,cpConstraint);
%#else
    RETURN_NULL;
%#endif
    END
}
