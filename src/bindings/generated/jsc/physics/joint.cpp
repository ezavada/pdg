// -----------------------------------------------
// This file automatically generated from:
//
//    $PDG_ROOT/src/bindings/common/physics/joint.cpp
//    $PDG_ROOT/src/bindings/javascript/jsc/pdg_script_macros.h
//
// Copyright (c) 2013, Dream Rock Studios, LLC
// All Rights Reserved Worldwide
//
// This is the Proprietary and Confidential intellectual
// property of Dream Rock Studios, LLC and its authors
// 
// Copying, Redistribution, or Use of this file without
// license from Dream Rock Studios, LLC is prohibited
// -----------------------------------------------



#include "pdg_project.h"

#define PDG_COMPILING_SCRIPT_IMPL

#include "pdg_script_impl.h"
#include "pdg_script_interface.h"

#include "internals.h"
#include "pdg-lib.h"

#include <cstdlib>
#include <cmath>
#include <limits>

namespace pdg
{
#ifdef PDG_USING_JAVASCRIPT_CORE
    Joint* New_Joint(size_t argumentCount, const JSValueRef arguments[], JSValueRef* constructorException) { return nullptr; }
    static void Joint_finalize(JSObjectRef object)
    {
        auto* joint=static_cast<Joint*>(JSObjectGetPrivate(object));
        if(joint){joint->mJointScriptObj=nullptr;JSObjectSetPrivate(object,nullptr);joint->release();}
    }
#define JOINT_SAVE_WEAK(cppObj,obj) cppObj->mJointScriptObj=obj
#else
#define JOINT_SAVE_WEAK(cppObj,obj) cppObj->mJointScriptObj.Reset(isolate,obj);cppObj->mJointScriptObj.SetWeak()
    JointWrap::JointWrap(size_t argumentCount, const JSValueRef arguments[], JSValueRef* constructorException):cppPtr_(nullptr){}
    JointWrap::~JointWrap()
    {
        if(cppPtr_)
        {
            cppPtr_->mJointScriptObj.Reset();cppPtr_->release();cppPtr_=nullptr;
        }
    }
#endif
    static bool s_Joint_InNewFromCpp = false;

    JSObjectRef Joint_newFromCpp(JSContextRef ctx, Joint* cppObj)
    {
        JSObjectRef obj = JSObjectMake(ctx, Joint_class(), cppObj);
        JSC_SetObjectClassConstructor(ctx, obj, Joint_class());
        JOINT_SAVE_WEAK(cppObj,obj);cppObj->addRef();
        return obj;
    }

    JSObjectRef Joint_new(JSContextRef ctx, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {

        if (!s_Joint_InNewFromCpp)
        {
            std::ostringstream excpt_;
            excpt_ << "throw TypeError('" "Joint" " cannot be instantiated with \\'new\\'. Use the factory function: pdg." "PhysicsBody.createJoint" "()')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return 0;
        }

        Joint* cppObj = New_Joint(argumentCount, arguments, exception);
        if (exception && *exception) return nullptr;
        if (s_HaveSavedError)
        {
            s_HaveSavedError = false;
            std::ostringstream excpt_;
            excpt_ << "throw '" << s_SavedError.str().c_str() << "'";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return 0;
        };
        if (!cppObj)
        {
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( "throw 'failed to create C++ native " "Joint" "'"), NULL, 0, 1, exception);
            return 0;
        }
        JSObjectRef obj = JSObjectMake(ctx, Joint_class(), cppObj);
        JSC_SetObjectClassConstructor(ctx, obj, Joint_class());
        return obj;
    }

    JSClassRef Joint_class()
    {

        static JSStaticValue Joint_staticValues[] =
        {
            { 0, 0, 0, 0 }
        };
        static JSStaticFunction Joint_staticFunctions[] =
        {
            { "_getChipmunkConstraint", Joint_GetChipmunkConstraint, kJSPropertyAttributeDontDelete },
            { "_command", Joint_Command, kJSPropertyAttributeDontDelete },
            { "_response", Joint_Response, kJSPropertyAttributeDontDelete },
            { "_break", Joint_BreakHandler, kJSPropertyAttributeDontDelete },
            { "attachBodies", Joint_AttachBodies, kJSPropertyAttributeDontDelete },
            { "detachBodies", Joint_DetachBodies, kJSPropertyAttributeDontDelete },
            { "getBodyA", Joint_GetBodyA, kJSPropertyAttributeDontDelete },
            { "getBodyB", Joint_GetBodyB, kJSPropertyAttributeDontDelete },
            { 0, 0, 0 }
        };
        static JSClassRef jsClass = 0;
        if (!jsClass)
        {
            JSClassDefinition definition = kJSClassDefinitionEmpty;
            definition.finalize = Joint_finalize;
            definition.className = "Joint";
            definition.staticFunctions = JSC_PublicClassFunctions("Joint", Joint_staticFunctions);
            definition.staticValues = Joint_staticValues;
            definition.callAsConstructor = Joint_new;
            jsClass = JSClassCreate(&definition);
        }
        return jsClass;

    }
#undef JOINT_SAVE_WEAK
    JSValueRef Joint_AttachBodies(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        Joint* self = static_cast<Joint*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 2)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 2); PhysicsBody* a = 0;
            if (JSValueIsObject(ctx, arguments[1 -1]))
            {
                JSObjectRef a_ = JSValueToObject(ctx, arguments[1 -1], exception);
                a = PhysicsBody_getCppObject(a_);
            }
            if (!a)
                return JSC_ThrowArgTypeException(ctx, exception, 1, "an object of type ""PhysicsBody"" (""a"")"); PhysicsBody* b = 0;
            if (JSValueIsObject(ctx, arguments[2 -1]))
            {
                JSObjectRef b_ = JSValueToObject(ctx, arguments[2 -1], exception);
                b = PhysicsBody_getCppObject(b_);
            }
            if (!b)
                return JSC_ThrowArgTypeException(ctx, exception, 2, "an object of type ""PhysicsBody"" (""b"")");self->attachBodies(*a,*b);return thisObject;
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "Error" << "('" << "Error: " << error.what() << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx);
        }
    }
    JSValueRef Joint_DetachBodies(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        Joint* self = static_cast<Joint*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 0)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);self->detachBodies();return JSValueMakeUndefined(ctx);
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "Error" << "('" << "Error: " << error.what() << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx);
        }
    }
    JSValueRef Joint_GetBodyA(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        Joint* self = static_cast<Joint*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 0)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);auto* result=&self->getBodyA();if (!result) return JSValueMakeNull(ctx);
            if (!result->mPhysicsBodyScriptObj)
            {
                return PhysicsBody_newFromCpp(ctx, result);
            }
            else
            {
                return result->mPhysicsBodyScriptObj;
            };
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "Error" << "('" << "Error: " << error.what() << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx);
        }
    }
    JSValueRef Joint_GetBodyB(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        Joint* self = static_cast<Joint*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 0)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);auto* result=&self->getBodyB();if (!result) return JSValueMakeNull(ctx);
            if (!result->mPhysicsBodyScriptObj)
            {
                return PhysicsBody_newFromCpp(ctx, result);
            }
            else
            {
                return result->mPhysicsBodyScriptObj;
            };
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "Error" << "('" << "Error: " << error.what() << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx);
        }
    }
    JSValueRef Joint_Command(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        Joint* self = static_cast<Joint*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 2)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 2);if (argumentCount < 1 || !JSValueIsNumber(ctx, arguments[1 -1]))
                return JSC_ThrowArgTypeException(ctx, exception, 1, "a number (""operation"")");
            double operation = JSValueToNumber(ctx, arguments[1 -1], exception);
            std::vector<double> input;
#ifdef PDG_USING_JAVASCRIPT_CORE
            if(!JSValueIsArray(ctx,arguments[1]))throw std::invalid_argument("Expected joint values");
            auto array=JSValueToObject(ctx,arguments[1],exception);auto key=JSStringCreateWithUTF8CString("length");double size=JSValueToNumber(ctx,JSObjectGetProperty(ctx,array,key,exception),exception);JSStringRelease(key);
            if(*exception||size>50000)throw std::invalid_argument("Invalid joint array");
            for(unsigned i=0;i<size;++i){auto v=JSObjectGetPropertyAtIndex(ctx,array,i,exception);if(*exception||!JSValueIsNumber(ctx,v))throw std::invalid_argument("Invalid joint number");input.push_back(JSValueToNumber(ctx,v,exception));}
#else
            if(!arguments[1]->IsArray())throw std::invalid_argument("Expected joint values");auto array=arguments[1].As<v8::Array>();if(array->Length()>50000)throw std::invalid_argument("Joint array too large");
            for(unsigned i=0;i<array->Length();++i){v8::Local<v8::Value> v;if(!array->Get(isolate->GetCurrentContext(),i).ToLocal(&v)||!v->IsNumber())throw std::invalid_argument("Invalid joint number");input.push_back(v.As<v8::Number>()->Value());}
#endif
            if(!std::isfinite(operation)||operation!=std::floor(operation)||operation<0||operation>100)throw std::invalid_argument("Invalid joint operation");
            auto output=self->scriptCommand(int(operation),input);
#ifdef PDG_USING_JAVASCRIPT_CORE
            auto result=JSObjectMakeArray(ctx,0,nullptr,exception);for(unsigned i=0;i<output.size();++i)JSObjectSetPropertyAtIndex(ctx,result,i,JSValueMakeNumber(ctx,output[i]),exception);return result;
#else
            auto result=v8::Array::New(isolate,output.size());for(unsigned i=0;i<output.size();++i)(void)result->Set(isolate->GetCurrentContext(),i,v8::Number::New(isolate,output[i])).ToChecked();return result;
#endif
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "Error" << "('" << "Error: " << error.what() << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx);
        }
    }
}


namespace pdg
{
    struct ScriptJointResponse : JointResponseSolver
    {
#ifdef PDG_USING_JAVASCRIPT_CORE
        JSGlobalContextRef context;JSObjectRef callback;
        ScriptJointResponse(JSContextRef ctx,JSObjectRef f):context(JSGlobalContextRetain(JSContextGetGlobalContext(ctx))),callback(f){JSValueProtect(context,callback);}
        ~ScriptJointResponse(){JSValueUnprotect(context,callback);JSGlobalContextRelease(context);}
        double effort(const JointCoordinateSample& s)override
        {
            JSValueRef error=nullptr;JSValueRef args[]=
            {
                JSValueMakeNumber(context,s.position),JSValueMakeNumber(context,s.velocity),JSValueMakeNumber(context,s.seconds)
            };
            auto v=JSObjectCallAsFunction(context,callback,nullptr,3,args,&error);if(error||!JSValueIsNumber(context,v))throw std::runtime_error("Joint response must return a synchronous number");return JSValueToNumber(context,v,&error);
        }
#else
        v8::Isolate* isolate;v8::Global<v8::Context> context;v8::Global<v8::Function> callback;
        ScriptJointResponse(v8::Isolate* engine,v8::Local<v8::Function> f):isolate(engine),context(engine,engine->GetCurrentContext()),callback(engine,f){}
        double effort(const JointCoordinateSample& s)override
        {
            v8::HandleScope handles(isolate);auto ctx=context.Get(isolate);v8::Context::Scope scope(ctx);v8::TryCatch catcher(isolate);v8::Local<v8::Value> args[]=
            {
                v8::Number::New(isolate,s.position),v8::Number::New(isolate,s.velocity),v8::Number::New(isolate,s.seconds)
            }
            ,value;if(!callback.Get(isolate)->Call(ctx,v8::Undefined(isolate),3,args).ToLocal(&value))throw std::runtime_error("Joint response callback failed");if(!value->IsNumber())throw std::runtime_error("Joint response must return a synchronous number");return value.As<v8::Number>()->Value();
        }
#endif
    };
    JSValueRef Joint_Response(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        Joint* self = static_cast<Joint*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount < 1)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 1, true);if (!JSValueIsString(ctx, arguments[1 -1]))
                return JSC_ThrowArgTypeException(ctx, exception, 1, "a string (""coordinate"")");
            JSStringRef coordinate_Str = JSValueToStringCopy(ctx, arguments[1 -1], exception);
            MemBlock coordinate_Mem(JSStringGetMaximumUTF8CStringSize(coordinate_Str));
            JSStringGetUTF8CString(coordinate_Str, coordinate_Mem.ptr, coordinate_Mem.bytes);
            const char* coordinate = (const char*)coordinate_Mem.ptr;
            JSStringRelease(coordinate_Str);
            if(argumentCount==1 || (argumentCount==2 && JSValueIsUndefined(ctx, arguments[1]))){self->solvers.reset(coordinate);return thisObject;}
            if (argumentCount != 2)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 2);JSObjectRef callback = JSValueToObject(ctx, arguments[2 -1], exception);
            if (!callback || !JSObjectIsFunction(ctx, callback) )
                return JSC_ThrowArgTypeException(ctx, exception, 2, "a function (""callback"")");
#ifdef PDG_USING_JAVASCRIPT_CORE
            self->solvers.setResponse(coordinate,std::make_unique<ScriptJointResponse>(ctx,callback));
#else
            self->solvers.setResponse(coordinate,std::make_unique<ScriptJointResponse>(isolate,callback));
#endif
            return thisObject;
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "Error" << "('" << "Error: " << error.what() << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx);
        }
    }
}


namespace pdg
{
    JSValueRef Joint_BreakHandler(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        Joint* self = static_cast<Joint*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if(argumentCount==0 || (argumentCount==1&&JSValueIsUndefined(ctx, arguments[0])))
            {
                self->onBreak(
                {
                }
                );return thisObject;
            }
            if (argumentCount != 1)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 1);JSObjectRef callback = JSValueToObject(ctx, arguments[1 -1], exception);
            if (!callback || !JSObjectIsFunction(ctx, callback) )
                return JSC_ThrowArgTypeException(ctx, exception, 1, "a function (""callback"")");
#ifdef PDG_USING_JAVASCRIPT_CORE
            auto saved=std::make_shared<ScriptJointResponse>(ctx,callback);
#else
            auto saved=std::make_shared<ScriptJointResponse>(isolate,callback);
#endif
            self->onBreak([saved](const JointBreakInfo& info)
            {
                double result=saved->effort(
                {
                    double(info.reason),info.force,info.torque
                }
                );if(!std::isfinite(result))throw std::runtime_error("Joint break callback failed");
            });return thisObject;
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "Error" << "('" << "Error: " << error.what() << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx);
        }
    }
}


namespace pdg
{
    JSValueRef Joint_GetChipmunkConstraint(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        Joint* self = static_cast<Joint*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount >= 1 && !JSValueIsNumber(ctx, arguments[1 -1]))
            return JSC_ThrowArgTypeException(ctx, exception, 1, "a number (""index"")");
        unsigned long index = (argumentCount<1) ? 0 : pdg::JSC_NumberToUint32(JSValueToNumber(ctx, arguments[1 -1], exception));
#ifdef PDG_USE_CHIPMUNK_PHYSICS
        auto* constraint=static_cast<cpConstraint*>(self->nativeChipmunkConstraint(index));
        if(!constraint){return JSValueMakeNull(ctx);}
        if (!constraint) return JSValueMakeNull(ctx);
        return cpConstraint_newFromCpp(ctx, constraint);;
#else
        return JSValueMakeNull(ctx);
#endif
    }
}
