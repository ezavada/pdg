// -----------------------------------------------
// This file automatically generated from:
//
//    $PDG_ROOT/src/bindings/common/audio/sound.cpp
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

#include "pdg_script_interface.h"
#include "pdg_script_impl.h"

#include "internals.h"
#include "pdg-lib.h"

#include <cstdlib>

namespace pdg
{

#ifndef PDG_NO_SOUND

    static bool s_SoundManager_InNewFromCpp = false;

    void SoundManagerWrap::New(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();

        if (args.IsConstructCall() && !s_SoundManager_InNewFromCpp)
        {
            v8::Local<v8::String> error_msg = v8::String::NewFromUtf8(isolate,
                "SoundManager" " cannot be instantiated with 'new'. Use the singleton instance: require('pdg')." "snd"
                ).ToLocalChecked();
            isolate->ThrowException(v8::Exception::TypeError(error_msg));
            return;
        }

        SoundManagerWrap* objWrapper = new SoundManagerWrap(args);
        objWrapper->Wrap(args.This());

        if (s_HaveSavedError)
        {
            s_HaveSavedError = false;
            v8::Local<v8::Value> s_err_ = v8::Local<v8::Value>::New(isolate, s_SavedError);
            isolate->ThrowException(s_err_);
        };
        { args.GetReturnValue().Set( args.This() ); return; };
    }

    v8::Persistent<v8::Object> SoundManagerWrap::instance_;
    bool SoundManagerWrap::instanced_ = false;

    v8::Local<v8::Object> SoundManagerWrap::GetScriptSingletonInstance(v8::Isolate* isolate)
    {
        v8::EscapableHandleScope scope(isolate);
        if (!instanced_)
        {

            s_SoundManager_InNewFromCpp = true;
            v8::Local<v8::FunctionTemplate> constructor = v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_);
            v8::MaybeLocal<v8::Function> maybeFunc = constructor->GetFunction(isolate->GetCurrentContext());
            if (maybeFunc.IsEmpty())
            {
                s_SoundManager_InNewFromCpp = false;
                return v8::Local<v8::Object>();
            }
            v8::Local<v8::Function> func = maybeFunc.ToLocalChecked();
            v8::MaybeLocal<v8::Object> maybeInstance = func->NewInstance(isolate->GetCurrentContext());
            if (maybeInstance.IsEmpty())
            {
                s_SoundManager_InNewFromCpp = false;
                return v8::Local<v8::Object>();
            }
            v8::Local<v8::Object> instance = maybeInstance.ToLocalChecked();
            s_SoundManager_InNewFromCpp = false;
            instance_.Reset(isolate, instance);
            instanced_ = true;
        }
        v8::Local<v8::Object> inst_ = v8::Local<v8::Object>::New(isolate, instance_);
        return scope.Escape(inst_);
    }

    SoundManager* SoundManagerWrap::getSingletonInstance()
    {
        [[maybe_unused]] v8::Isolate* isolate = v8::Isolate::GetCurrent();
        v8::Local<v8::Object> val = GetScriptSingletonInstance(isolate)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(val);
        return dynamic_cast<SoundManager*>(objWrapper->cppPtr_);
    }

    v8::Persistent<v8::FunctionTemplate> SoundManagerWrap::constructorTpl_;

    void SoundManagerWrap::Init(v8::Isolate* isolate, v8::Local<v8::Object> target)
    {

        static bool initialized = false;
        if (initialized)
        {
            return;
        }
        initialized = true;
        v8::Local<v8::FunctionTemplate> t = v8::FunctionTemplate::New(isolate, New);
        t->InstanceTemplate()->SetInternalFieldCount(1);
        v8::Local<v8::String> name_str = v8::String::NewFromUtf8(isolate, "SoundManager").ToLocalChecked();
        t->SetClassName(name_str);
        constructorTpl_.Reset(isolate, t);
        v8::Local<v8::Signature> GetDeviceState_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetDeviceState_Tpl =
            v8::FunctionTemplate::New(isolate, GetDeviceState, v8::Local<v8::Value>(), GetDeviceState_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getDeviceState").ToLocalChecked(), GetDeviceState_Tpl);
        v8::Local<v8::Signature> ResumeAudioDevice_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ResumeAudioDevice_Tpl =
            v8::FunctionTemplate::New(isolate, ResumeAudioDevice, v8::Local<v8::Value>(), ResumeAudioDevice_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "resumeAudioDevice").ToLocalChecked(), ResumeAudioDevice_Tpl);
        v8::Local<v8::Signature> SetVolume_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetVolume_Tpl =
            v8::FunctionTemplate::New(isolate, SetVolume, v8::Local<v8::Value>(), SetVolume_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setVolume").ToLocalChecked(), SetVolume_Tpl);
        v8::Local<v8::Signature> GetMasterGroup_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetMasterGroup_Tpl =
            v8::FunctionTemplate::New(isolate, GetMasterGroup, v8::Local<v8::Value>(), GetMasterGroup_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getMasterGroup").ToLocalChecked(), GetMasterGroup_Tpl);
        v8::Local<v8::Signature> CreateGroup_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> CreateGroup_Tpl =
            v8::FunctionTemplate::New(isolate, CreateGroup, v8::Local<v8::Value>(), CreateGroup_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "createGroup").ToLocalChecked(), CreateGroup_Tpl);
        v8::Local<v8::Signature> GetGroup_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetGroup_Tpl =
            v8::FunctionTemplate::New(isolate, GetGroup, v8::Local<v8::Value>(), GetGroup_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getGroup").ToLocalChecked(), GetGroup_Tpl);
        v8::Local<v8::Signature> RemoveGroup_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> RemoveGroup_Tpl =
            v8::FunctionTemplate::New(isolate, RemoveGroup, v8::Local<v8::Value>(), RemoveGroup_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "removeGroup").ToLocalChecked(), RemoveGroup_Tpl);
        v8::Local<v8::Signature> SetVoiceLimit_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetVoiceLimit_Tpl =
            v8::FunctionTemplate::New(isolate, SetVoiceLimit, v8::Local<v8::Value>(), SetVoiceLimit_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setVoiceLimit").ToLocalChecked(), SetVoiceLimit_Tpl);
        v8::Local<v8::Signature> GetVoiceLimit_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetVoiceLimit_Tpl =
            v8::FunctionTemplate::New(isolate, GetVoiceLimit, v8::Local<v8::Value>(), GetVoiceLimit_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getVoiceLimit").ToLocalChecked(), GetVoiceLimit_Tpl);
        v8::Local<v8::Signature> GetLiveVoiceCount_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetLiveVoiceCount_Tpl =
            v8::FunctionTemplate::New(isolate, GetLiveVoiceCount, v8::Local<v8::Value>(), GetLiveVoiceCount_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getLiveVoiceCount").ToLocalChecked(), GetLiveVoiceCount_Tpl);
        v8::Local<v8::Signature> GetVolume_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetVolume_Tpl =
            v8::FunctionTemplate::New(isolate, GetVolume, v8::Local<v8::Value>(), GetVolume_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getVolume").ToLocalChecked(), GetVolume_Tpl);
        v8::Local<v8::Signature> ExportSettings_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ExportSettings_Tpl =
            v8::FunctionTemplate::New(isolate, ExportSettings, v8::Local<v8::Value>(), ExportSettings_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "exportSettings").ToLocalChecked(), ExportSettings_Tpl);
        v8::Local<v8::Signature> ImportSettings_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ImportSettings_Tpl =
            v8::FunctionTemplate::New(isolate, ImportSettings, v8::Local<v8::Value>(), ImportSettings_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "importSettings").ToLocalChecked(), ImportSettings_Tpl);
        v8::Local<v8::Signature> IsMuted_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> IsMuted_Tpl =
            v8::FunctionTemplate::New(isolate, IsMuted, v8::Local<v8::Value>(), IsMuted_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "isMuted").ToLocalChecked(), IsMuted_Tpl);
        v8::Local<v8::Signature> StopAllSounds_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> StopAllSounds_Tpl =
            v8::FunctionTemplate::New(isolate, StopAllSounds, v8::Local<v8::Value>(), StopAllSounds_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopAllSounds").ToLocalChecked(), StopAllSounds_Tpl);
        v8::Local<v8::Signature> SetMute_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetMute_Tpl =
            v8::FunctionTemplate::New(isolate, SetMute, v8::Local<v8::Value>(), SetMute_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setMute").ToLocalChecked(), SetMute_Tpl);
        v8::Local<v8::Function> func = t->GetFunction(isolate->GetCurrentContext()).ToLocalChecked();
        target->Set(isolate->GetCurrentContext(), name_str, func).ToChecked();

    }

    void SoundManagerWrap::GetDeviceState(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 0)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 0);
            return;
        };
        const auto state=self->getDeviceState();
        {
            args.GetReturnValue().Set( v8::String::NewFromUtf8(isolate, state.c_str()).ToLocalChecked() ); return;
        };
    }

    void SoundManagerWrap::ResumeAudioDevice(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 0)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 0);
            return;
        };self->resumeAudioDevice();args.GetReturnValue().SetUndefined();
    }

    void SoundManagerWrap::SetVolume(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 1)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 1);
            return;
        };
        if (!args[1 -1]->IsNumber())
        {
            v8_ThrowArgTypeException(isolate, 1, "a number (""level"")");
            return;
        }
        double level = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
        try { self->setVolume(level); }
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
        args.GetReturnValue().SetUndefined();
    }

    void SoundManagerWrap::SetMute(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 1)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 1);
            return;
        };
        if (!args[1 -1]->IsBoolean())
        {
            v8_ThrowArgTypeException(isolate, 1, "a boolean (""muted"")");
            return;
        }
        bool muted = args[1 -1]->BooleanValue(isolate);
        self->setMute(muted);
        args.GetReturnValue().SetUndefined();
    }

    void SoundManagerWrap::GetMasterGroup(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            if (!self->getMasterGroup())
            {
                args.GetReturnValue().SetNull(); return;
            };
            if (self->getMasterGroup()->mSoundGroupScriptObj.IsEmpty())
            {
                { args.GetReturnValue().Set( SoundGroupWrap::NewFromCpp(isolate, self->getMasterGroup()) ); return; };
            }
            else
            {
                v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, self->getMasterGroup()->mSoundGroupScriptObj );
                { args.GetReturnValue().Set( obj__ ); return; };
            };
        }
        catch (const std::exception& error)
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

    void SoundManagerWrap::GetGroup(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsString())
            {
                v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                return;
            }
            v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
            const char* name = *name_Str;; if (!self->getGroup(name)) { args.GetReturnValue().SetNull(); return; };
            if (self->getGroup(name)->mSoundGroupScriptObj.IsEmpty())
            {
                { args.GetReturnValue().Set( SoundGroupWrap::NewFromCpp(isolate, self->getGroup(name)) ); return; };
            }
            else
            {
                v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, self->getGroup(name)->mSoundGroupScriptObj );
                { args.GetReturnValue().Set( obj__ ); return; };
            };
        }
        catch (const std::exception& error)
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

    void SoundManagerWrap::CreateGroup(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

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
                v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                return;
            }
            v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
            const char* name = *name_Str;; SoundGroup* parent=nullptr; if (args.Length()>1 && !args[1]->IsNull())
            {
                REQUIRE_CPP_OBJECT_ARG(2,object,SoundGroup); parent=object;
            }
            auto* result=self->createGroup(name,parent); if (!result)
            {
                args.GetReturnValue().SetNull(); return;
            };
            if (result->mSoundGroupScriptObj.IsEmpty())
            {
                { args.GetReturnValue().Set( SoundGroupWrap::NewFromCpp(isolate, result) ); return; };
            }
            else
            {
                v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mSoundGroupScriptObj );
                { args.GetReturnValue().Set( obj__ ); return; };
            };
        }
        catch (const std::exception& error)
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

    void SoundManagerWrap::RemoveGroup(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            REQUIRE_CPP_OBJECT_ARG(1,group,SoundGroup); self->removeGroup(group); args.GetReturnValue().SetUndefined();
        }
        catch (const std::exception& error)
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

    void SoundManagerWrap::SetVoiceLimit(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""limit"")");
                return;
            }
            unsigned long limit = args[1 -1]->Uint32Value(isolate->GetCurrentContext()).ToChecked(); self->setVoiceLimit(limit); args.GetReturnValue().SetUndefined();
        }
        catch (const std::exception& error)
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

    void SoundManagerWrap::GetVoiceLimit(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            {
                args.GetReturnValue().Set( v8::Number::New(isolate, self->getVoiceLimit()) ); return;
            };
        }
        catch (const std::exception& error)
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

    void SoundManagerWrap::GetLiveVoiceCount(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            {
                args.GetReturnValue().Set( v8::Number::New(isolate, self->getLiveVoiceCount()) ); return;
            };
        }
        catch (const std::exception& error)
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

    void SoundManagerWrap::GetVolume(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            {
                args.GetReturnValue().Set( v8::Number::New(isolate, self->getVolume()) ); return;
            };
        }
        catch (const std::exception& error)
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

    void SoundManagerWrap::IsMuted(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            {
                args.GetReturnValue().Set( v8::Boolean::New(isolate, self->isMuted()) ); return;
            };
        }
        catch (const std::exception& error)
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

    void SoundManagerWrap::StopAllSounds(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->stopAllSounds(); args.GetReturnValue().SetUndefined();
        }
        catch (const std::exception& error)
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

    SoundManagerWrap::SoundManagerWrap(const v8::FunctionCallbackInfo<v8::Value>& args) : cppPtr_(NULL)
    {
        {
            v8::TryCatch caught(args.GetIsolate());
            cppPtr_ = New_SoundManager(args);
            if (caught.HasCaught()) { caught.ReThrow(); return; }
        }
        if (!cppPtr_ && !s_SoundManager_InNewFromCpp)
        {
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                isolate->ThrowException(v8::Exception::Error(v8::String::NewFromUtf8Literal(isolate, "Failed to create " "SoundManager" " instance")));
            };
        }
    }

    SoundManagerWrap::~SoundManagerWrap()
    {
        if (cppPtr_)
        {
            delete cppPtr_;
            cppPtr_ = NULL;
        }
    }

    SoundManager* New_SoundManager(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        if (s_SoundManager_InNewFromCpp)
        {
            return SoundManager::getSingletonInstance();
        }
        else
        {
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                isolate->ThrowException(v8::Exception::Error(v8::String::NewFromUtf8Literal(isolate, "Cannot construct " "SoundManager" " directly - use get" "SoundManager" "() instead")));
            };
            return nullptr;
        }
    }

    void SoundManagerWrap::ExportSettings(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            const auto value=self->exportSettings();
            {
                args.GetReturnValue().Set( v8::String::NewFromUtf8(isolate, value.c_str()).ToLocalChecked() ); return;
            };
        }
        catch(const std::exception& e)
        {
            std::ostringstream excpt_;
            excpt_ << e.what();
            isolate->ThrowException( v8::Exception::Error( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
        }
    }

    void SoundManagerWrap::ImportSettings(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        SoundManagerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<SoundManagerWrap>(args.This());
        SoundManager* self = dynamic_cast<SoundManager*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsString())
            {
                v8_ThrowArgTypeException(isolate, 1, "a string  (""json"")");
                return;
            }
            v8::String::Utf8Value json_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
            const char* json = *json_Str;; self->importSettings(json); args.GetReturnValue().SetUndefined();
        }
        catch(const std::exception& e)
        {
            std::ostringstream excpt_;
            excpt_ << e.what();
            isolate->ThrowException( v8::Exception::Error( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
        }
    }
#endif

}
