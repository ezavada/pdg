// -----------------------------------------------
// This file automatically generated from:
//
//    $PDG_ROOT/src/bindings/common/audio/sound.cpp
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

#include "pdg_script_interface.h"
#include "pdg_script_impl.h"

#include "internals.h"
#include "pdg-lib.h"

#include <cstdlib>

namespace pdg
{

#ifndef PDG_NO_SOUND

    static bool s_SoundManager_InNewFromCpp = false;

    JSObjectRef SoundManager_new(JSContextRef ctx, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {

        if (!s_SoundManager_InNewFromCpp)
        {
            std::ostringstream excpt_;
            excpt_ << "throw TypeError('" "SoundManager" " cannot be instantiated with \\'new\\'. Use the singleton instance: require(\\'pdg\\')." "snd" "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return 0;
        }

        SoundManager* cppObj = New_SoundManager(argumentCount, arguments, exception);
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
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( "throw 'failed to get singleton C++ native " "SoundManager" "'"), NULL, 0, 1, exception);
            return 0;
        }
        JSObjectRef obj = JSObjectMake(ctx, SoundManager_class(), cppObj);
        JSC_SetObjectClassConstructor(ctx, obj, SoundManager_class());
        return obj;
    }

    JSObjectRef SoundManager_getScriptSingletonInstance()
    {
        static JSObjectRef instance = 0;
        if (!instance)
        {

            s_SoundManager_InNewFromCpp = true;
            instance = SoundManager_new(gMainContext, 0, 0, NULL, NULL);
            s_SoundManager_InNewFromCpp = false;
            JSValueProtect(gMainContext, instance);
        }
        return instance;
    }

    SoundManager* SoundManager_getSingletonInstance()
    {
        JSObjectRef obj = SoundManager_getScriptSingletonInstance();
        return static_cast<SoundManager*>(JSObjectGetPrivate(obj));
    }

    JSClassRef SoundManager_class()
    {
        static JSStaticValue SoundManager_staticValues[] =
        {
            { 0, 0, 0, 0 }
        };
        static JSStaticFunction SoundManager_staticFunctions[] =
        {
            { "getDeviceState", SoundManager_GetDeviceState, kJSPropertyAttributeDontDelete },
            { "resumeAudioDevice", SoundManager_ResumeAudioDevice, kJSPropertyAttributeDontDelete },
            { "setVolume", SoundManager_SetVolume, kJSPropertyAttributeDontDelete },
            { "getMasterGroup", SoundManager_GetMasterGroup, kJSPropertyAttributeDontDelete },
            { "createGroup", SoundManager_CreateGroup, kJSPropertyAttributeDontDelete },
            { "getGroup", SoundManager_GetGroup, kJSPropertyAttributeDontDelete },
            { "removeGroup", SoundManager_RemoveGroup, kJSPropertyAttributeDontDelete },
            { "setVoiceLimit", SoundManager_SetVoiceLimit, kJSPropertyAttributeDontDelete },
            { "getVoiceLimit", SoundManager_GetVoiceLimit, kJSPropertyAttributeDontDelete },
            { "getLiveVoiceCount", SoundManager_GetLiveVoiceCount, kJSPropertyAttributeDontDelete },
            { "getVolume", SoundManager_GetVolume, kJSPropertyAttributeDontDelete },
            { "exportSettings", SoundManager_ExportSettings, kJSPropertyAttributeDontDelete },
            { "importSettings", SoundManager_ImportSettings, kJSPropertyAttributeDontDelete },
            { "isMuted", SoundManager_IsMuted, kJSPropertyAttributeDontDelete },
            { "stopAllSounds", SoundManager_StopAllSounds, kJSPropertyAttributeDontDelete },
            { "setMute", SoundManager_SetMute, kJSPropertyAttributeDontDelete },
            { 0, 0, 0 }
        };
        static JSClassRef jsClass = 0;
        if (!jsClass)
        {
            JSClassDefinition definition = kJSClassDefinitionEmpty;
            definition.className = "SoundManager";
            definition.staticFunctions = JSC_PublicClassFunctions("SoundManager", SoundManager_staticFunctions);
            definition.staticValues = SoundManager_staticValues;
            definition.callAsConstructor = SoundManager_new;
            jsClass = JSClassCreate(&definition);
        }
        return jsClass;

    }
    JSValueRef SoundManager_GetDeviceState(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 0)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);const auto state=self->getDeviceState();return JSC_MakeValueFromCString(ctx, state.c_str());
    }
    JSValueRef SoundManager_ResumeAudioDevice(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 0)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);self->resumeAudioDevice();return JSValueMakeUndefined(ctx);
    }
    JSValueRef SoundManager_SetVolume(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 1)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 1);
        if (argumentCount < 1 || !JSValueIsNumber(ctx, arguments[1 -1]))
            return JSC_ThrowArgTypeException(ctx, exception, 1, "a number (""level"")");
        double level = JSValueToNumber(ctx, arguments[1 -1], exception);
        try { self->setVolume(level); }
        catch(const std::exception& error)
        {
            {
                JSStringRef errorMessage = JSStringCreateWithUTF8CString(error.what());
                JSValueRef errorValue = JSValueMakeString(ctx, errorMessage);
                JSStringRelease(errorMessage);
                *exception = JSObjectMakeError(ctx, 1, &errorValue, nullptr);
                return JSValueMakeNull(ctx);
            };
        }
        return JSValueMakeUndefined(ctx);
    }
    JSValueRef SoundManager_SetMute(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 1)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 1);
        if (!JSValueIsBoolean(ctx, arguments[1 -1]))
            return JSC_ThrowArgTypeException(ctx, exception, 1, "a boolean (""muted"")");
        bool muted = JSValueToBoolean(ctx, arguments[1 -1]);
        self->setMute(muted);
        return JSValueMakeUndefined(ctx);
    }

    JSValueRef SoundManager_GetMasterGroup(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 0)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0); if (!self->getMasterGroup()) return JSValueMakeNull(ctx);
            if (!self->getMasterGroup()->mSoundGroupScriptObj)
            {
                return SoundGroup_newFromCpp(ctx, self->getMasterGroup());
            }
            else
            {
                return self->getMasterGroup()->mSoundGroupScriptObj;
            };
        }
        catch (const std::exception& error)
        {
            {
                JSStringRef errorMessage = JSStringCreateWithUTF8CString(error.what());
                JSValueRef errorValue = JSValueMakeString(ctx, errorMessage);
                JSStringRelease(errorMessage);
                *exception = JSObjectMakeError(ctx, 1, &errorValue, nullptr);
                return JSValueMakeNull(ctx);
            };
        }
    }
    JSValueRef SoundManager_GetGroup(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 1)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 1); if (!JSValueIsString(ctx, arguments[1 -1]))
                return JSC_ThrowArgTypeException(ctx, exception, 1, "a string (""name"")");
            JSStringRef name_Str = JSValueToStringCopy(ctx, arguments[1 -1], exception);
            MemBlock name_Mem(JSStringGetMaximumUTF8CStringSize(name_Str));
            JSStringGetUTF8CString(name_Str, name_Mem.ptr, name_Mem.bytes);
            const char* name = (const char*)name_Mem.ptr;
            JSStringRelease(name_Str); if (!self->getGroup(name)) return JSValueMakeNull(ctx);
            if (!self->getGroup(name)->mSoundGroupScriptObj)
            {
                return SoundGroup_newFromCpp(ctx, self->getGroup(name));
            }
            else
            {
                return self->getGroup(name)->mSoundGroupScriptObj;
            };
        }
        catch (const std::exception& error)
        {
            {
                JSStringRef errorMessage = JSStringCreateWithUTF8CString(error.what());
                JSValueRef errorValue = JSValueMakeString(ctx, errorMessage);
                JSStringRelease(errorMessage);
                *exception = JSObjectMakeError(ctx, 1, &errorValue, nullptr);
                return JSValueMakeNull(ctx);
            };
        }
    }
    JSValueRef SoundManager_CreateGroup(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount < 1)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 1, true); if (!JSValueIsString(ctx, arguments[1 -1]))
                return JSC_ThrowArgTypeException(ctx, exception, 1, "a string (""name"")");
            JSStringRef name_Str = JSValueToStringCopy(ctx, arguments[1 -1], exception);
            MemBlock name_Mem(JSStringGetMaximumUTF8CStringSize(name_Str));
            JSStringGetUTF8CString(name_Str, name_Mem.ptr, name_Mem.bytes);
            const char* name = (const char*)name_Mem.ptr;
            JSStringRelease(name_Str); SoundGroup* parent=nullptr; if (argumentCount>1 && !JSValueIsNull(ctx, arguments[1]))
            {
                SoundGroup* object = 0;
                if (JSValueIsObject(ctx, arguments[2 -1]))
                {
                    JSObjectRef object_ = JSValueToObject(ctx, arguments[2 -1], exception);
                    object = SoundGroup_getCppObject(object_);
                }
                if (!object)
                    return JSC_ThrowArgTypeException(ctx, exception, 2, "an object of type ""SoundGroup"" (""object"")"); parent=object;
            } auto* result=self->createGroup(name,parent); if (!result) return JSValueMakeNull(ctx);
            if (!result->mSoundGroupScriptObj)
            {
                return SoundGroup_newFromCpp(ctx, result);
            }
            else
            {
                return result->mSoundGroupScriptObj;
            };
        }
        catch (const std::exception& error)
        {
            {
                JSStringRef errorMessage = JSStringCreateWithUTF8CString(error.what());
                JSValueRef errorValue = JSValueMakeString(ctx, errorMessage);
                JSStringRelease(errorMessage);
                *exception = JSObjectMakeError(ctx, 1, &errorValue, nullptr);
                return JSValueMakeNull(ctx);
            };
        }
    }
    JSValueRef SoundManager_RemoveGroup(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 1)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 1); SoundGroup* group = 0;
            if (JSValueIsObject(ctx, arguments[1 -1]))
            {
                JSObjectRef group_ = JSValueToObject(ctx, arguments[1 -1], exception);
                group = SoundGroup_getCppObject(group_);
            }
            if (!group)
                return JSC_ThrowArgTypeException(ctx, exception, 1, "an object of type ""SoundGroup"" (""group"")"); self->removeGroup(group); return JSValueMakeUndefined(ctx);
        }
        catch (const std::exception& error)
        {
            {
                JSStringRef errorMessage = JSStringCreateWithUTF8CString(error.what());
                JSValueRef errorValue = JSValueMakeString(ctx, errorMessage);
                JSStringRelease(errorMessage);
                *exception = JSObjectMakeError(ctx, 1, &errorValue, nullptr);
                return JSValueMakeNull(ctx);
            };
        }
    }
    JSValueRef SoundManager_SetVoiceLimit(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 1)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 1); if (!JSValueIsNumber(ctx, arguments[1 -1]))
                return JSC_ThrowArgTypeException(ctx, exception, 1, "a number (""limit"")");
            uint32 limit = pdg::JSC_NumberToUint32(JSValueToNumber(ctx, arguments[1 -1], exception)); self->setVoiceLimit(limit); return JSValueMakeUndefined(ctx);
        }
        catch (const std::exception& error)
        {
            {
                JSStringRef errorMessage = JSStringCreateWithUTF8CString(error.what());
                JSValueRef errorValue = JSValueMakeString(ctx, errorMessage);
                JSStringRelease(errorMessage);
                *exception = JSObjectMakeError(ctx, 1, &errorValue, nullptr);
                return JSValueMakeNull(ctx);
            };
        }
    }
    JSValueRef SoundManager_GetVoiceLimit(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 0)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0); return JSValueMakeNumber(ctx, self->getVoiceLimit());
        }
        catch (const std::exception& error)
        {
            {
                JSStringRef errorMessage = JSStringCreateWithUTF8CString(error.what());
                JSValueRef errorValue = JSValueMakeString(ctx, errorMessage);
                JSStringRelease(errorMessage);
                *exception = JSObjectMakeError(ctx, 1, &errorValue, nullptr);
                return JSValueMakeNull(ctx);
            };
        }
    }
    JSValueRef SoundManager_GetLiveVoiceCount(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 0)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0); return JSValueMakeNumber(ctx, self->getLiveVoiceCount());
        }
        catch (const std::exception& error)
        {
            {
                JSStringRef errorMessage = JSStringCreateWithUTF8CString(error.what());
                JSValueRef errorValue = JSValueMakeString(ctx, errorMessage);
                JSStringRelease(errorMessage);
                *exception = JSObjectMakeError(ctx, 1, &errorValue, nullptr);
                return JSValueMakeNull(ctx);
            };
        }
    }
    JSValueRef SoundManager_GetVolume(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 0)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0); return JSValueMakeNumber(ctx, self->getVolume());
        }
        catch (const std::exception& error)
        {
            {
                JSStringRef errorMessage = JSStringCreateWithUTF8CString(error.what());
                JSValueRef errorValue = JSValueMakeString(ctx, errorMessage);
                JSStringRelease(errorMessage);
                *exception = JSObjectMakeError(ctx, 1, &errorValue, nullptr);
                return JSValueMakeNull(ctx);
            };
        }
    }
    JSValueRef SoundManager_IsMuted(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 0)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0); return JSValueMakeBoolean(ctx, self->isMuted());
        }
        catch (const std::exception& error)
        {
            {
                JSStringRef errorMessage = JSStringCreateWithUTF8CString(error.what());
                JSValueRef errorValue = JSValueMakeString(ctx, errorMessage);
                JSStringRelease(errorMessage);
                *exception = JSObjectMakeError(ctx, 1, &errorValue, nullptr);
                return JSValueMakeNull(ctx);
            };
        }
    }
    JSValueRef SoundManager_StopAllSounds(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 0)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0); self->stopAllSounds(); return JSValueMakeUndefined(ctx);
        }
        catch (const std::exception& error)
        {
            {
                JSStringRef errorMessage = JSStringCreateWithUTF8CString(error.what());
                JSValueRef errorValue = JSValueMakeString(ctx, errorMessage);
                JSStringRelease(errorMessage);
                *exception = JSObjectMakeError(ctx, 1, &errorValue, nullptr);
                return JSValueMakeNull(ctx);
            };
        }
    }

    SoundManager* New_SoundManager(size_t argumentCount, const JSValueRef arguments[], JSValueRef* constructorException) { return SoundManager::getSingletonInstance(); }

    JSValueRef SoundManager_ExportSettings(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 0)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0); const auto value=self->exportSettings(); return JSC_MakeValueFromCString(ctx, value.c_str());
        }
        catch(const std::exception& e)
        {
            {
                JSStringRef errorMessage = JSStringCreateWithUTF8CString(e.what());
                JSValueRef errorValue = JSValueMakeString(ctx, errorMessage);
                JSStringRelease(errorMessage);
                *exception = JSObjectMakeError(ctx, 1, &errorValue, nullptr);
                return JSValueMakeNull(ctx);
            };
        }
    }
    JSValueRef SoundManager_ImportSettings(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        SoundManager* self = static_cast<SoundManager*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 1)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 1); if (!JSValueIsString(ctx, arguments[1 -1]))
                return JSC_ThrowArgTypeException(ctx, exception, 1, "a string (""json"")");
            JSStringRef json_Str = JSValueToStringCopy(ctx, arguments[1 -1], exception);
            MemBlock json_Mem(JSStringGetMaximumUTF8CStringSize(json_Str));
            JSStringGetUTF8CString(json_Str, json_Mem.ptr, json_Mem.bytes);
            const char* json = (const char*)json_Mem.ptr;
            JSStringRelease(json_Str); self->importSettings(json); return JSValueMakeUndefined(ctx);
        }
        catch(const std::exception& e)
        {
            {
                JSStringRef errorMessage = JSStringCreateWithUTF8CString(e.what());
                JSValueRef errorValue = JSValueMakeString(ctx, errorMessage);
                JSStringRelease(errorMessage);
                *exception = JSObjectMakeError(ctx, 1, &errorValue, nullptr);
                return JSValueMakeNull(ctx);
            };
        }
    }
#endif

}
