// -----------------------------------------------
// This file automatically generated from:
//
//    $PDG_ROOT/src/bindings/common/physics/joint.cpp
//    $PDG_ROOT/src/bindings/javascript/v8/pdg_script_macros.h
//
// Permission is hereby granted, free of charge, to any person obtaining a
// copy of this software and associated documentation files (the
// "Software"), to deal in the Software without restriction, including
// without limitation the rights to use, copy, modify, merge, publish,
// distribute, sublicense, and/or sell copies of the Software, and to permit
// persons to whom the Software is furnished to do so, subject to the
// following conditions:
//
// The above copyright notice and this permission notice shall be included
// in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
// OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
// MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
// NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
// DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
// OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
// USE OR OTHER DEALINGS IN THE SOFTWARE.
//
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
    Joint* New_Joint(const v8::FunctionCallbackInfo<v8::Value>& args) { return nullptr; }
    static void Joint_finalize(JSObjectRef object)
    {
        auto* joint=static_cast<Joint*>(JSObjectGetPrivate(object));
        if(joint){joint->mJointScriptObj=nullptr;JSObjectSetPrivate(object,nullptr);joint->release();}
    }
#define JOINT_SAVE_WEAK(cppObj,obj) cppObj->mJointScriptObj=obj
#else
#define JOINT_SAVE_WEAK(cppObj,obj) cppObj->mJointScriptObj.Reset(isolate,obj);cppObj->mJointScriptObj.SetWeak()
    JointWrap::JointWrap(const v8::FunctionCallbackInfo<v8::Value>& args):cppPtr_(nullptr){}
    JointWrap::~JointWrap()
    {
        if(cppPtr_)
        {
            cppPtr_->mJointScriptObj.Reset();cppPtr_->release();cppPtr_=nullptr;
        }
    }
#endif
    static bool s_Joint_InNewFromCpp = false;

    void JointWrap::New(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();

        if (args.IsConstructCall() && !s_Joint_InNewFromCpp)
        {
            v8::Local<v8::String> error_msg = v8::String::NewFromUtf8(isolate,
                "Joint" " cannot be instantiated with 'new'. Use the factory function: pdg." "PhysicsBody.createJoint" "()"
                ).ToLocalChecked();
            isolate->ThrowException(v8::Exception::TypeError(error_msg));
            return;
        }

        JointWrap* objWrapper = new JointWrap(args);
        objWrapper->Wrap(args.This());

        if (s_HaveSavedError)
        {
            s_HaveSavedError = false;
            v8::Local<v8::Value> s_err_ = v8::Local<v8::Value>::New(isolate, s_SavedError);
            isolate->ThrowException(s_err_);
        };
        { args.GetReturnValue().Set( args.This() ); return; };
    }

    v8::Local<v8::Object> JointWrap::NewFromCpp(v8::Isolate* isolate, Joint* cppObj)
    {
        s_Joint_InNewFromCpp = true;
        v8::EscapableHandleScope scope(isolate);
        v8::Local<v8::FunctionTemplate> constructor = v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_);
        v8::MaybeLocal<v8::Function> maybeFunc = constructor->GetFunction(isolate->GetCurrentContext());
        if (maybeFunc.IsEmpty())
        {
            s_Joint_InNewFromCpp = false;
            return v8::Local<v8::Object>();
        }
        v8::Local<v8::Function> func = maybeFunc.ToLocalChecked();
        v8::MaybeLocal<v8::Object> maybeInstance = func->NewInstance(isolate->GetCurrentContext());
        if (maybeInstance.IsEmpty())
        {
            s_Joint_InNewFromCpp = false;
            return v8::Local<v8::Object>();
        }
        v8::Local<v8::Object> instance = maybeInstance.ToLocalChecked();
        JointWrap* objWrapper = jswrap::ObjectWrap::Unwrap<JointWrap>(instance);
        {
            [[maybe_unused]] v8::Local<v8::Object> obj = instance;
            JOINT_SAVE_WEAK(cppObj,obj);cppObj->addRef();
        }
        DEBUG_ASSERT(objWrapper->cppPtr_ == 0, "NewFromCpp() already have C++ object!");
        if (objWrapper->cppPtr_) objWrapper->cppPtr_->release();
        objWrapper->cppPtr_ = cppObj;
        s_Joint_InNewFromCpp = false;
        return scope.Escape(instance);
    }

    v8::Persistent<v8::FunctionTemplate> JointWrap::constructorTpl_;

    void JointWrap::Init(v8::Isolate* isolate, v8::Local<v8::Object> target)
    {

        static bool initialized = false;
        if (initialized)
        {
            return;
        }
        initialized = true;
        v8::Local<v8::FunctionTemplate> t = v8::FunctionTemplate::New(isolate, New);
        t->InstanceTemplate()->SetInternalFieldCount(1);
        v8::Local<v8::String> name_str = v8::String::NewFromUtf8(isolate, "Joint").ToLocalChecked();
        t->SetClassName(name_str);
        constructorTpl_.Reset(isolate, t);
        v8::Local<v8::Signature> GetChipmunkConstraint_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetChipmunkConstraint_Tpl =
            v8::FunctionTemplate::New(isolate, GetChipmunkConstraint, v8::Local<v8::Value>(), GetChipmunkConstraint_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "_getChipmunkConstraint").ToLocalChecked(), GetChipmunkConstraint_Tpl);
        v8::Local<v8::Signature> Command_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Command_Tpl =
            v8::FunctionTemplate::New(isolate, Command, v8::Local<v8::Value>(), Command_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "_command").ToLocalChecked(), Command_Tpl);
        v8::Local<v8::Signature> Response_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Response_Tpl =
            v8::FunctionTemplate::New(isolate, Response, v8::Local<v8::Value>(), Response_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "_response").ToLocalChecked(), Response_Tpl);
        v8::Local<v8::Signature> BreakHandler_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> BreakHandler_Tpl =
            v8::FunctionTemplate::New(isolate, BreakHandler, v8::Local<v8::Value>(), BreakHandler_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "_break").ToLocalChecked(), BreakHandler_Tpl);
        v8::Local<v8::Signature> AttachBodies_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AttachBodies_Tpl =
            v8::FunctionTemplate::New(isolate, AttachBodies, v8::Local<v8::Value>(), AttachBodies_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "attachBodies").ToLocalChecked(), AttachBodies_Tpl);
        v8::Local<v8::Signature> DetachBodies_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> DetachBodies_Tpl =
            v8::FunctionTemplate::New(isolate, DetachBodies, v8::Local<v8::Value>(), DetachBodies_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "detachBodies").ToLocalChecked(), DetachBodies_Tpl);
        v8::Local<v8::Signature> GetBodyA_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetBodyA_Tpl =
            v8::FunctionTemplate::New(isolate, GetBodyA, v8::Local<v8::Value>(), GetBodyA_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getBodyA").ToLocalChecked(), GetBodyA_Tpl);
        v8::Local<v8::Signature> GetBodyB_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetBodyB_Tpl =
            v8::FunctionTemplate::New(isolate, GetBodyB, v8::Local<v8::Value>(), GetBodyB_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getBodyB").ToLocalChecked(), GetBodyB_Tpl);
        v8::Local<v8::Function> func = t->GetFunction(isolate->GetCurrentContext()).ToLocalChecked();
        target->Set(isolate->GetCurrentContext(), name_str, func).ToChecked();

    }
#undef JOINT_SAVE_WEAK

    void JointWrap::AttachBodies(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        JointWrap* objWrapper = jswrap::ObjectWrap::Unwrap<JointWrap>(args.This());
        Joint* self = dynamic_cast<Joint*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2);
                return;
            };
            REQUIRE_CPP_OBJECT_ARG(1,a,PhysicsBody); REQUIRE_CPP_OBJECT_ARG(2,b,PhysicsBody);self->attachBodies(*a,*b);
            {
                args.GetReturnValue().Set( args.This() ); return;
            };
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << error.what();
            isolate->ThrowException( v8::Exception::Error( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
        }
    }

    void JointWrap::DetachBodies(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        JointWrap* objWrapper = jswrap::ObjectWrap::Unwrap<JointWrap>(args.This());
        Joint* self = dynamic_cast<Joint*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->detachBodies();args.GetReturnValue().SetUndefined();
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << error.what();
            isolate->ThrowException( v8::Exception::Error( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
        }
    }

    void JointWrap::GetBodyA(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        JointWrap* objWrapper = jswrap::ObjectWrap::Unwrap<JointWrap>(args.This());
        Joint* self = dynamic_cast<Joint*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            auto* result=&self->getBodyA();if (!result)
            {
                args.GetReturnValue().SetNull(); return;
            };
            if (result->mPhysicsBodyScriptObj.IsEmpty())
            {
                { args.GetReturnValue().Set( PhysicsBodyWrap::NewFromCpp(isolate, result) ); return; };
            }
            else
            {
                v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mPhysicsBodyScriptObj );
                { args.GetReturnValue().Set( obj__ ); return; };
            };
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << error.what();
            isolate->ThrowException( v8::Exception::Error( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
        }
    }

    void JointWrap::GetBodyB(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        JointWrap* objWrapper = jswrap::ObjectWrap::Unwrap<JointWrap>(args.This());
        Joint* self = dynamic_cast<Joint*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            auto* result=&self->getBodyB();if (!result)
            {
                args.GetReturnValue().SetNull(); return;
            };
            if (result->mPhysicsBodyScriptObj.IsEmpty())
            {
                { args.GetReturnValue().Set( PhysicsBodyWrap::NewFromCpp(isolate, result) ); return; };
            }
            else
            {
                v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mPhysicsBodyScriptObj );
                { args.GetReturnValue().Set( obj__ ); return; };
            };
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << error.what();
            isolate->ThrowException( v8::Exception::Error( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
        }
    }

    void JointWrap::Command(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        JointWrap* objWrapper = jswrap::ObjectWrap::Unwrap<JointWrap>(args.This());
        Joint* self = dynamic_cast<Joint*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""operation"")");
                return;
            }
            double operation = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            std::vector<double> input;
#ifdef PDG_USING_JAVASCRIPT_CORE
            if(!JSValueIsArray(ctx,args[1]))throw std::invalid_argument("Expected joint values");
            auto array=JSValueToObject(ctx,args[1],exception);auto key=JSStringCreateWithUTF8CString("length");double size=JSValueToNumber(ctx,JSObjectGetProperty(ctx,array,key,exception),exception);JSStringRelease(key);
            if(*exception||size>50000)throw std::invalid_argument("Invalid joint array");
            for(unsigned i=0;i<size;++i){auto v=JSObjectGetPropertyAtIndex(ctx,array,i,exception);if(*exception||!JSValueIsNumber(ctx,v))throw std::invalid_argument("Invalid joint number");input.push_back(JSValueToNumber(ctx,v,exception));}
#else
            if(!args[1]->IsArray())throw std::invalid_argument("Expected joint values");auto array=args[1].As<v8::Array>();if(array->Length()>50000)throw std::invalid_argument("Joint array too large");
            for(unsigned i=0;i<array->Length();++i){v8::Local<v8::Value> v;if(!array->Get(isolate->GetCurrentContext(),i).ToLocal(&v)||!v->IsNumber())throw std::invalid_argument("Invalid joint number");input.push_back(v.As<v8::Number>()->Value());}
#endif
            if(!std::isfinite(operation)||operation!=std::floor(operation)||operation<0||operation>100)throw std::invalid_argument("Invalid joint operation");
            auto output=self->scriptCommand(int(operation),input);
#ifdef PDG_USING_JAVASCRIPT_CORE
            auto result=JSObjectMakeArray(ctx,0,nullptr,exception);for(unsigned i=0;i<output.size();++i)JSObjectSetPropertyAtIndex(ctx,result,i,JSValueMakeNumber(ctx,output[i]),exception);{ args.GetReturnValue().Set( result ); return; };
#else
            auto result=v8::Array::New(isolate,output.size());for(unsigned i=0;i<output.size();++i)(void)result->Set(isolate->GetCurrentContext(),i,v8::Number::New(isolate,output[i])).ToChecked();{ args.GetReturnValue().Set( result ); return; };
#endif
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << error.what();
            isolate->ThrowException( v8::Exception::Error( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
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

    void JointWrap::Response(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        JointWrap* objWrapper = jswrap::ObjectWrap::Unwrap<JointWrap>(args.This());
        Joint* self = dynamic_cast<Joint*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsString())
            {
                v8_ThrowArgTypeException(isolate, 1, "a string  (""coordinate"")");
                return;
            }
            v8::String::Utf8Value coordinate_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
            const char* coordinate = *coordinate_Str;;
            if(args.Length()==1 || (args.Length()==2 && args[1]->IsUndefined()))
            {
                self->solvers.reset(coordinate);
                {
                    args.GetReturnValue().Set( args.This() ); return;
                };
            }
            if (args.Length() != 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2);
                return;
            };
            if (!args[2 -1]->IsFunction())
            {
                v8_ThrowArgTypeException(isolate, 2, "a function (""callback"")");
                return;
            }
            v8::Local<v8::Function> callback = v8::Local<v8::Function>::Cast(args[2 -1]);;
#ifdef PDG_USING_JAVASCRIPT_CORE
            self->solvers.setResponse(coordinate,std::make_unique<ScriptJointResponse>(ctx,callback));
#else
            self->solvers.setResponse(coordinate,std::make_unique<ScriptJointResponse>(isolate,callback));
#endif
            { args.GetReturnValue().Set( args.This() ); return; };
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << error.what();
            isolate->ThrowException( v8::Exception::Error( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
        }
    }
}


namespace pdg
{

    void JointWrap::BreakHandler(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        JointWrap* objWrapper = jswrap::ObjectWrap::Unwrap<JointWrap>(args.This());
        Joint* self = dynamic_cast<Joint*>(objWrapper->cppPtr_);

        ;
        try
        {
            if(args.Length()==0 || (args.Length()==1&&args[0]->IsUndefined()))
            {
                self->onBreak(
                {
                }
                );
                {
                    args.GetReturnValue().Set( args.This() ); return;
                };
            }
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsFunction())
            {
                v8_ThrowArgTypeException(isolate, 1, "a function (""callback"")");
                return;
            }
            v8::Local<v8::Function> callback = v8::Local<v8::Function>::Cast(args[1 -1]);;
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
            }
            );
            {
                args.GetReturnValue().Set( args.This() ); return;
            };
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << error.what();
            isolate->ThrowException( v8::Exception::Error( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
        }
    }
}


namespace pdg
{

    void JointWrap::GetChipmunkConstraint(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        JointWrap* objWrapper = jswrap::ObjectWrap::Unwrap<JointWrap>(args.This());
        Joint* self = dynamic_cast<Joint*>(objWrapper->cppPtr_);

        ;
        if (args.Length() >= 1 && !args[1 -1]->IsNumber())
        {
            v8_ThrowArgTypeException(isolate, 1, "a number (""index"")");
            return;
        }
        unsigned long index = (args.Length()<1) ? 0 : args[1 -1]->Uint32Value(isolate->GetCurrentContext()).ToChecked();;
#ifdef PDG_USE_CHIPMUNK_PHYSICS
        auto* constraint=static_cast<cpConstraint*>(self->nativeChipmunkConstraint(index));
        if(!constraint)
        {
            {
                args.GetReturnValue().SetNull(); return;
            };
        }
        if (!constraint) { args.GetReturnValue().SetNull(); return; };
        { args.GetReturnValue().Set( cpConstraintWrap::NewFromCpp(isolate, constraint) ); return; };
        ;
#else
        { args.GetReturnValue().SetNull(); return; };
#endif
    }
}
