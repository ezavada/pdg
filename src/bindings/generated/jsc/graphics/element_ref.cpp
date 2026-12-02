// -----------------------------------------------
// This file automatically generated from:
//
//    $PDG_ROOT/src/bindings/common/graphics/element_ref.cpp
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

    JSObjectRef ElementRef_newFromCpp(JSContextRef ctx, ElementRef* cppObj)
    {
        JSObjectRef obj = JSObjectMake(ctx, ElementRef_class(), cppObj);
        JSC_SetObjectClassConstructor(ctx, obj, ElementRef_class());
        cppObj->mElementRefScriptObj = obj;
        return obj;
    }

    JSObjectRef ElementRef_new(JSContextRef ctx, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* cppObj = New_ElementRef(argumentCount, arguments, exception);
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
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( "throw 'failed to " "create" " C++ native " "ElementRef" "'"), NULL, 0, 1, exception);
            return 0;
        }
        JSObjectRef obj = JSObjectMake(ctx, ElementRef_class(), cppObj);
        JSC_SetObjectClassConstructor(ctx, obj, ElementRef_class());
        cppObj->mElementRefScriptObj = obj;
        return obj;
    }

    JSClassRef ElementRef_class()
    {

        static JSStaticValue ElementRef_staticValues[] =
        {
            { 0, 0, 0, 0 }
        };
        static JSStaticFunction ElementRef_staticFunctions[] =
        {
            { "getSoundEmitterDefinition", ElementRef_GetSoundEmitterDefinition, kJSPropertyAttributeDontDelete },
            { "setSoundEmitterDefinition", ElementRef_SetSoundEmitterDefinition, kJSPropertyAttributeDontDelete },
            { "getText", ElementRef_GetText, kJSPropertyAttributeDontDelete },
            { "setText", ElementRef_SetText, kJSPropertyAttributeDontDelete },
            { "getAnimator", ElementRef_GetAnimator, kJSPropertyAttributeDontDelete },
            { "type", ElementRef_Type, kJSPropertyAttributeDontDelete },
            { "getControlPoints", ElementRef_GetControlPoints, kJSPropertyAttributeDontDelete },
            { "getControlPoint", ElementRef_GetControlPoint, kJSPropertyAttributeDontDelete },
            { "changeControlPoint", ElementRef_ChangeControlPoint, kJSPropertyAttributeDontDelete },
            { "getAttributes", ElementRef_GetAttributes, kJSPropertyAttributeDontDelete },
            { "resetAttributes", ElementRef_ResetAttributes, kJSPropertyAttributeDontDelete },
            { "setLiveAttributes", ElementRef_SetLiveAttributes, kJSPropertyAttributeDontDelete },
            { "clearLiveAttributes", ElementRef_ClearLiveAttributes, kJSPropertyAttributeDontDelete },
            { "hasLiveAttributes", ElementRef_HasLiveAttributes, kJSPropertyAttributeDontDelete },
            { "moveForward", ElementRef_MoveForward, kJSPropertyAttributeDontDelete },
            { "moveBackward", ElementRef_MoveBackward, kJSPropertyAttributeDontDelete },
            { "moveToFront", ElementRef_MoveToFront, kJSPropertyAttributeDontDelete },
            { "moveToBack", ElementRef_MoveToBack, kJSPropertyAttributeDontDelete },
            { "remove", ElementRef_Remove, kJSPropertyAttributeDontDelete },
            { 0, 0, 0 }
        };
        static JSClassRef jsClass = 0;
        if (!jsClass)
        {
            JSClassDefinition definition = kJSClassDefinitionEmpty;
            definition.className = "ElementRef";
            definition.staticFunctions = JSC_PublicClassFunctions("ElementRef", ElementRef_staticFunctions);
            definition.staticValues = ElementRef_staticValues;
            definition.callAsConstructor = ElementRef_new;
            jsClass = JSClassCreate(&definition);
        }
        return jsClass;

    }

    ElementRef* New_ElementRef(size_t argumentCount, const JSValueRef arguments[], JSValueRef* constructorException)
    {
        JSContextRef ctx = gMainContext;
        JSValueRef _exception = 0;
        JSValueRef* exception = &_exception;

        return nullptr;
    }

    void CleanupElementRefScriptObject(JSObjectRef obj) { }

    JSValueRef ElementRef_GetText(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 0)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);
        try {return JSC_MakeValueFromCString(ctx, self->getText());}
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "Error" << "('" << "Error: " << error.what() << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx);
        }
    }
    JSValueRef ElementRef_SetText(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 1)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 1);if (!JSValueIsString(ctx, arguments[1 -1]))
            return JSC_ThrowArgTypeException(ctx, exception, 1, "a string (""text"")");
        JSStringRef text_Str = JSValueToStringCopy(ctx, arguments[1 -1], exception);
        MemBlock text_Mem(JSStringGetMaximumUTF8CStringSize(text_Str));
        JSStringGetUTF8CString(text_Str, text_Mem.ptr, text_Mem.bytes);
        const char* text = (const char*)text_Mem.ptr;
        JSStringRelease(text_Str);
        try {self->setText(text);}
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "Error" << "('" << "Error: " << error.what() << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx);
        }
        return JSValueMakeUndefined(ctx);
    }

    JSValueRef ElementRef_Type(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 0)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);
        ElementType type = self->type();
        return JSValueMakeNumber(ctx, static_cast<uint32_t>(type));
    }

    JSValueRef ElementRef_GetControlPoints(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 0)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);
        const std::vector<Point>& points = self->getControlPoints();

#ifdef PDG_USING_JAVASCRIPT_CORE
        JSObjectRef result = JSObjectMakeArray(ctx, 0, nullptr, exception);
        for (size_t i = 0; i < points.size(); i++)
        {
            Point point = points[i];
            JSObjectSetPropertyAtIndex(ctx, result, (unsigned)i, JSC_PointToValue(ctx, point, exception), exception);
        }
#else
        v8::Local<v8::Array> result = v8::Array::New(isolate, points.size());
        v8::Local<v8::Context> context = isolate->GetCurrentContext();

        for (size_t i = 0; i < points.size(); i++)
        {
            Point point = points[i];
            result->Set(context, i, JSC_PointToValue(ctx, point, exception)).ToChecked();
        }
#endif

        return result;
    }

    JSValueRef ElementRef_GetControlPoint(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 1)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 1);
        if (!JSValueIsNumber(ctx, arguments[1 -1]))
            return JSC_ThrowArgTypeException(ctx, exception, 1, "a number (""controlPointIndex"")");
        uint32 controlPointIndex = pdg::JSC_NumberToUint32(JSValueToNumber(ctx, arguments[1 -1], exception));
        try
        {
            const Point& point = self->getControlPoint(controlPointIndex);
            Point pointCopy = point;
            return JSC_PointToValue(ctx, pointCopy, exception);
        }
        catch (const std::out_of_range& e)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "RangeError" << "('" << "Range Error: " << "ElementRef::getControlPoint: index out of range" << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx);
        }
    }

    JSValueRef ElementRef_ChangeControlPoint(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 2)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 2);
        if (!JSValueIsNumber(ctx, arguments[1 -1]))
            return JSC_ThrowArgTypeException(ctx, exception, 1, "a number (""controlPointIndex"")");
        uint32 controlPointIndex = pdg::JSC_NumberToUint32(JSValueToNumber(ctx, arguments[1 -1], exception));
        pdg::Point controlPoint;
        auto controlPoint_isPoint = JSC_ValueIsPoint(ctx, arguments[2 -1], controlPoint, exception);
        if (!controlPoint_isPoint.has_value()) { return JSValueMakeNull(ctx); }
        if (!*controlPoint_isPoint)
        {
            return JSC_ThrowArgTypeException(ctx, exception, 2, "Point", arguments[2 -1]);
        };
        try
        {
            self->changeControlPoint(controlPointIndex, controlPoint);
        }
        catch (const std::out_of_range& e)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "RangeError" << "('" << "Range Error: " << "ElementRef::changeControlPoint: index out of range" << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx);
        }
        return JSValueMakeUndefined(ctx);
    }

    JSValueRef ElementRef_GetAttributes(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 0)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);
        Attributes* attrsPtr = new Attributes();
        self->getAttributes(*attrsPtr);
        if (!attrsPtr) return JSValueMakeNull(ctx);
        if (!attrsPtr->mAttributesScriptObj)
        {
            return Attributes_newFromCpp(ctx, attrsPtr);
        }
        else
        {
            return attrsPtr->mAttributesScriptObj;
        };
    }

    JSValueRef ElementRef_ResetAttributes(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 1)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 1);

        Attributes* attrs = ExtractAttributes(arguments[1 -1]);
        if (!attrs)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "TypeError" << "('" << "Type Error: " << "Expected Attributes or AnimatedAttributes" << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx); return JSValueMakeNull(ctx);
        };
        self->resetAttributes(*attrs);
        return JSValueMakeUndefined(ctx);
    }

    JSValueRef ElementRef_SetLiveAttributes(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 1)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 1);

        Attributes* attrs = ExtractAttributes(arguments[1 -1]);
        if (!attrs)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "TypeError" << "('" << "Type Error: " << "Expected Attributes or AnimatedAttributes" << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx); return JSValueMakeNull(ctx);
        };
        try{self->setLiveAttributes(*attrs);}
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "Error" << "('" << "Error: " << error.what() << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx);
        }
        return JSValueMakeUndefined(ctx);
    }
    JSValueRef ElementRef_ClearLiveAttributes(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 0)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);
        try{self->clearLiveAttributes();}
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "Error" << "('" << "Error: " << error.what() << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx);
        }
        return JSValueMakeUndefined(ctx);
    }
    JSValueRef ElementRef_HasLiveAttributes(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 0)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);
        return JSValueMakeBoolean(ctx, self->hasLiveAttributes());
    }

    JSValueRef ElementRef_MoveForward(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 0)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);
        self->moveForward();
        return JSValueMakeUndefined(ctx);
    }

    JSValueRef ElementRef_MoveBackward(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 0)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);
        self->moveBackward();
        return JSValueMakeUndefined(ctx);
    }

    JSValueRef ElementRef_MoveToFront(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 0)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);
        self->moveToFront();
        return JSValueMakeUndefined(ctx);
    }

    JSValueRef ElementRef_MoveToBack(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 0)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);
        self->moveToBack();
        return JSValueMakeUndefined(ctx);
    }

    JSValueRef ElementRef_Remove(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        if (argumentCount != 0)
            return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);
        self->remove();
        return JSValueMakeUndefined(ctx);
    }

    JSValueRef ElementRef_SetSoundEmitterDefinition(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 1)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 1);
            if (!JSValueIsObject(ctx, arguments[1 -1]))
                return JSC_ThrowArgTypeException(ctx, exception, 1, "an object (""options"")");
            JSObjectRef options = JSValueToObject(ctx, arguments[1 -1], exception);
            SoundEmitterDefinition definition;
            auto getSoundOption=[&](const char* name)
            {
#ifdef PDG_USING_JAVASCRIPT_CORE
                auto key=JSStringCreateWithUTF8CString(name);auto result=JSObjectGetProperty(ctx,options,key,exception);JSStringRelease(key);if(exception && *exception)throw std::invalid_argument("Unable to read sound definition");return result;
#else
                v8::Local<v8::Value> result;if(!options->Get(isolate->GetCurrentContext(),v8::String::NewFromUtf8(isolate,name).ToLocalChecked()).ToLocal(&result))throw std::invalid_argument("Unable to read sound definition");return result;
#endif
            };
            {
                auto value=getSoundOption("name");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsString(ctx, value))throw std::invalid_argument("Expected string sound field: name");JSStringRef text_Str = JSValueToStringCopy(ctx, value, exception);
                    MemBlock text_Mem(JSStringGetMaximumUTF8CStringSize(text_Str));
                    JSStringGetUTF8CString(text_Str, text_Mem.ptr, text_Mem.bytes);
                    const char* text = (const char*)text_Mem.ptr;
                    JSStringRelease(text_Str);definition.name=text;
                }
            }
            {
                auto value=getSoundOption("resource");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsString(ctx, value))throw std::invalid_argument("Expected string sound field: resource");JSStringRef text_Str = JSValueToStringCopy(ctx, value, exception);
                    MemBlock text_Mem(JSStringGetMaximumUTF8CStringSize(text_Str));
                    JSStringGetUTF8CString(text_Str, text_Mem.ptr, text_Mem.bytes);
                    const char* text = (const char*)text_Mem.ptr;
                    JSStringRelease(text_Str);definition.resource=text;
                }
            }
            {
                auto value=getSoundOption("group");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsString(ctx, value))throw std::invalid_argument("Expected string sound field: group");JSStringRef text_Str = JSValueToStringCopy(ctx, value, exception);
                    MemBlock text_Mem(JSStringGetMaximumUTF8CStringSize(text_Str));
                    JSStringGetUTF8CString(text_Str, text_Mem.ptr, text_Mem.bytes);
                    const char* text = (const char*)text_Mem.ptr;
                    JSStringRelease(text_Str);definition.group=text;
                }
            }
            {
                auto value=getSoundOption("script");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsString(ctx, value))throw std::invalid_argument("Expected string sound field: script");JSStringRef text_Str = JSValueToStringCopy(ctx, value, exception);
                    MemBlock text_Mem(JSStringGetMaximumUTF8CStringSize(text_Str));
                    JSStringGetUTF8CString(text_Str, text_Mem.ptr, text_Mem.bytes);
                    const char* text = (const char*)text_Mem.ptr;
                    JSStringRelease(text_Str);definition.script=text;
                }
            }
            {
                auto value=getSoundOption("x");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsNumber(ctx, value))throw std::invalid_argument("Expected numeric sound field: x");const double number=JSValueToNumber(ctx, value, exception);definition.x=number;
                }
            }
            {
                auto value=getSoundOption("y");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsNumber(ctx, value))throw std::invalid_argument("Expected numeric sound field: y");const double number=JSValueToNumber(ctx, value, exception);definition.y=number;
                }
            }
            {
                auto value=getSoundOption("volume");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsNumber(ctx, value))throw std::invalid_argument("Expected numeric sound field: volume");const double number=JSValueToNumber(ctx, value, exception);definition.volume=number;
                }
            }
            {
                auto value=getSoundOption("pitch");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsNumber(ctx, value))throw std::invalid_argument("Expected numeric sound field: pitch");const double number=JSValueToNumber(ctx, value, exception);definition.pitch=number;
                }
            }
            {
                auto value=getSoundOption("pan");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsNumber(ctx, value))throw std::invalid_argument("Expected numeric sound field: pan");const double number=JSValueToNumber(ctx, value, exception);definition.pan=number;
                }
            }
            {
                auto value=getSoundOption("from");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsNumber(ctx, value))throw std::invalid_argument("Expected numeric sound field: from");const double number=JSValueToNumber(ctx, value, exception);definition.from=number;
                }
            }
            {
                auto value=getSoundOption("length");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsNumber(ctx, value))throw std::invalid_argument("Expected numeric sound field: length");const double number=JSValueToNumber(ctx, value, exception);definition.length=number;
                }
            }
            {
                auto value=getSoundOption("pausePolicy");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsNumber(ctx, value))throw std::invalid_argument("Expected numeric sound field: pausePolicy");const double number=JSValueToNumber(ctx, value, exception);if(!std::isfinite(number) || number!=std::floor(number) || number<0 || number>2)throw std::invalid_argument("Expected sound enum field: pausePolicy");definition.pausePolicy=number;
                }
            }
            {
                auto value=getSoundOption("spatialMode");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsNumber(ctx, value))throw std::invalid_argument("Expected numeric sound field: spatialMode");const double number=JSValueToNumber(ctx, value, exception);if(!std::isfinite(number) || number!=std::floor(number) || number<0 || number>2)throw std::invalid_argument("Expected sound enum field: spatialMode");definition.spatialMode=number;
                }
            }
            {
                auto value=getSoundOption("looping");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsBoolean(ctx, value))throw std::invalid_argument("Expected boolean sound field: looping");definition.looping=JSValueToBoolean(ctx, value);
                }
            }
            {
                auto value=getSoundOption("startOnActivation");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsBoolean(ctx, value))throw std::invalid_argument("Expected boolean sound field: startOnActivation");definition.startOnActivation=JSValueToBoolean(ctx, value);
                }
            }
            {
                auto value=getSoundOption("distanceGain");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsBoolean(ctx, value))throw std::invalid_argument("Expected boolean sound field: distanceGain");definition.distanceGain=JSValueToBoolean(ctx, value);
                }
            }
            {
                auto value=getSoundOption("automaticPan");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsBoolean(ctx, value))throw std::invalid_argument("Expected boolean sound field: automaticPan");definition.automaticPan=JSValueToBoolean(ctx, value);
                }
            }
            {
                auto value=getSoundOption("doppler");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsBoolean(ctx, value))throw std::invalid_argument("Expected boolean sound field: doppler");definition.doppler=JSValueToBoolean(ctx, value);
                }
            }
            {
                auto value=getSoundOption("finishOneShot");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsBoolean(ctx, value))throw std::invalid_argument("Expected boolean sound field: finishOneShot");definition.finishOneShot=JSValueToBoolean(ctx, value);
                }
            }
            {
                auto value=getSoundOption("playbackRate");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsNumber(ctx, value))throw std::invalid_argument("Expected numeric sound field: playbackRate");definition.playbackRate=JSValueToNumber(ctx, value, exception);
                }
            }
            {
                auto value=getSoundOption("followAnimClock");if(!JSValueIsUndefined(ctx, value))
                {
                    if(!JSValueIsBoolean(ctx, value))throw std::invalid_argument("Expected boolean sound field: followAnimClock");definition.followAnimClock=JSValueToBoolean(ctx, value);
                }
            }
            definition.validate();;self->setSoundEmitterDefinition(definition);return JSValueMakeUndefined(ctx);
        }
        catch(const std::exception& error)
        {
            std::ostringstream excpt_;
            excpt_ << "throw "<< "Error" << "('" << "Error: " << error.what() << "')";
            JSEvaluateScript(ctx, JSStringCreateWithUTF8CString( excpt_.str().c_str()), NULL, 0, 1, exception);
            return JSValueMakeNull(ctx);
        }
    }
    static JSStringRef symbol_name = 0;
    static JSStringRef symbol_resource = 0;
    static JSStringRef symbol_group = 0;
    static JSStringRef symbol_script = 0;
    static JSStringRef symbol_x = 0;
    static JSStringRef symbol_y = 0;
    static JSStringRef symbol_volume = 0;
    static JSStringRef symbol_pitch = 0;
    static JSStringRef symbol_pan = 0;
    static JSStringRef symbol_from = 0;
    static JSStringRef symbol_length = 0;
    static JSStringRef symbol_pausePolicy = 0;
    static JSStringRef symbol_spatialMode = 0;
    static JSStringRef symbol_looping = 0;
    static JSStringRef symbol_startOnActivation = 0;
    static JSStringRef symbol_distanceGain = 0;
    static JSStringRef symbol_automaticPan = 0;
    static JSStringRef symbol_doppler = 0;
    static JSStringRef symbol_finishOneShot = 0;
    static JSStringRef symbol_playbackRate = 0;
    static JSStringRef symbol_followAnimClock = 0;
    JSValueRef ElementRef_GetSoundEmitterDefinition(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 0)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);auto definition=self->getSoundEmitterDefinition();JSObjectRef result=JSC_ObjectCreateEmpty(ctx, 0);
            JSObjectSetProperty(ctx, result, ((symbol_name) ? symbol_name : symbol_name = JSStringCreateWithUTF8CString("name")), JSC_MakeValueFromCString(ctx, definition.name.c_str()), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_resource) ? symbol_resource : symbol_resource = JSStringCreateWithUTF8CString("resource")), JSC_MakeValueFromCString(ctx, definition.resource.c_str()), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_group) ? symbol_group : symbol_group = JSStringCreateWithUTF8CString("group")), JSC_MakeValueFromCString(ctx, definition.group.c_str()), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_script) ? symbol_script : symbol_script = JSStringCreateWithUTF8CString("script")), JSC_MakeValueFromCString(ctx, definition.script.c_str()), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_x) ? symbol_x : symbol_x = JSStringCreateWithUTF8CString("x")), JSValueMakeNumber(ctx, definition.x), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_y) ? symbol_y : symbol_y = JSStringCreateWithUTF8CString("y")), JSValueMakeNumber(ctx, definition.y), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_volume) ? symbol_volume : symbol_volume = JSStringCreateWithUTF8CString("volume")), JSValueMakeNumber(ctx, definition.volume), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_pitch) ? symbol_pitch : symbol_pitch = JSStringCreateWithUTF8CString("pitch")), JSValueMakeNumber(ctx, definition.pitch), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_pan) ? symbol_pan : symbol_pan = JSStringCreateWithUTF8CString("pan")), JSValueMakeNumber(ctx, definition.pan), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_from) ? symbol_from : symbol_from = JSStringCreateWithUTF8CString("from")), JSValueMakeNumber(ctx, definition.from), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_length) ? symbol_length : symbol_length = JSStringCreateWithUTF8CString("length")), JSValueMakeNumber(ctx, definition.length), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_pausePolicy) ? symbol_pausePolicy : symbol_pausePolicy = JSStringCreateWithUTF8CString("pausePolicy")), JSValueMakeNumber(ctx, definition.pausePolicy), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_spatialMode) ? symbol_spatialMode : symbol_spatialMode = JSStringCreateWithUTF8CString("spatialMode")), JSValueMakeNumber(ctx, definition.spatialMode), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_looping) ? symbol_looping : symbol_looping = JSStringCreateWithUTF8CString("looping")), JSValueMakeBoolean(ctx, definition.looping), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_startOnActivation) ? symbol_startOnActivation : symbol_startOnActivation = JSStringCreateWithUTF8CString("startOnActivation")), JSValueMakeBoolean(ctx, definition.startOnActivation), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_distanceGain) ? symbol_distanceGain : symbol_distanceGain = JSStringCreateWithUTF8CString("distanceGain")), JSValueMakeBoolean(ctx, definition.distanceGain), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_automaticPan) ? symbol_automaticPan : symbol_automaticPan = JSStringCreateWithUTF8CString("automaticPan")), JSValueMakeBoolean(ctx, definition.automaticPan), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_doppler) ? symbol_doppler : symbol_doppler = JSStringCreateWithUTF8CString("doppler")), JSValueMakeBoolean(ctx, definition.doppler), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_finishOneShot) ? symbol_finishOneShot : symbol_finishOneShot = JSStringCreateWithUTF8CString("finishOneShot")), JSValueMakeBoolean(ctx, definition.finishOneShot), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_playbackRate) ? symbol_playbackRate : symbol_playbackRate = JSStringCreateWithUTF8CString("playbackRate")), JSValueMakeNumber(ctx, definition.playbackRate), kJSPropertyAttributeNone, exception);
            JSObjectSetProperty(ctx, result, ((symbol_followAnimClock) ? symbol_followAnimClock : symbol_followAnimClock = JSStringCreateWithUTF8CString("followAnimClock")), JSValueMakeBoolean(ctx, definition.followAnimClock), kJSPropertyAttributeNone, exception);
            return result;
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
    JSValueRef ElementRef_GetAnimator(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ElementRef* self = static_cast<ElementRef*>(JSObjectGetPrivate(thisObject));
        ;
        try
        {
            if (argumentCount != 0)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 0);auto* controller=self->getAnimator();if (!controller) return JSValueMakeNull(ctx);
            if (!controller->mElementControllerScriptObj)
            {
                return ElementController_newFromCpp(ctx, controller);
            }
            else
            {
                return controller->mElementControllerScriptObj;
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
}


namespace pdg
{
    JSValueRef PrepareMorph(JSContextRef ctx, JSObjectRef function, JSObjectRef thisObject, size_t argumentCount, const JSValueRef arguments[], JSValueRef* exception)
    {
        ;
        try
        {
            if (argumentCount != 2)
                return JSC_ThrowArgCountException(ctx, exception, argumentCount, 2);
            auto get=[&](auto value,const char* key)
            {
#ifdef PDG_USING_JAVASCRIPT_CORE
                if(!JSValueIsObject(ctx,value))throw std::invalid_argument("Expected morph options object");
                auto name=JSStringCreateWithUTF8CString(key);auto result=JSObjectGetProperty(ctx,JSValueToObject(ctx,value,exception),name,exception);JSStringRelease(name);return result;
#else
                if(!value->IsObject())throw std::invalid_argument("Expected morph options object");
                return value.template As<v8::Object>()->Get(isolate->GetCurrentContext(),v8::String::NewFromUtf8(isolate,key).ToLocalChecked()).ToLocalChecked();
#endif
            };
            auto length=[&](auto value)->unsigned
            {
#ifdef PDG_USING_JAVASCRIPT_CORE
                if(!JSValueIsArray(ctx,value))throw std::invalid_argument("Expected array");
#else
                if(!value->IsArray())throw std::invalid_argument("Expected array");
#endif
                return unsigned(JSValueToNumber(ctx, get(value,"length"), exception));
            };
            auto at=[&](auto value,unsigned index)
            {
#ifdef PDG_USING_JAVASCRIPT_CORE
                return JSObjectGetPropertyAtIndex(ctx,JSValueToObject(ctx,value,exception),index,exception);
#else
                return value.template As<v8::Array>()->Get(isolate->GetCurrentContext(),index).ToLocalChecked();
#endif
            };
            auto index=[&](auto value)->unsigned
            {
                if(!JSValueIsNumber(ctx, value))throw std::invalid_argument("Expected unsigned integer");
                const auto number=JSValueToNumber(ctx, value, exception);
                if(!std::isfinite(number) || number<0 || number>1000000 || number!=std::floor(number))throw std::invalid_argument("Morph indices and budgets must be integers between 0 and 1000000");
                return unsigned(number);
            };
            std::vector<const Polygon*> polygons;const auto count=length(arguments[0]);
            if(count>10000)throw std::invalid_argument("Too many morph forms");
            for(unsigned i=0;i<count;++i)
            {
                auto value=at(arguments[0],i);if(!JSValueIsObjectOfClass(ctx, value, Polygon_class()))throw std::invalid_argument("Expected Polygon");Polygon* polygon = 0;
                if (JSValueIsObject(ctx, value))
                {
                    JSObjectRef polygon_obj_ = JSValueToObject(ctx, value, exception);
                    polygon = Polygon_getCppObject(polygon_obj_);
                    if (!polygon)
                    {
                        JSValueRef protoVal_ = JSObjectGetPrototype(ctx, polygon_obj_);
                        if (protoVal_ && JSValueIsObject(ctx, protoVal_))
                        {
                            JSObjectRef protoObj_ = JSValueToObject(ctx, protoVal_, exception);
                            polygon = Polygon_getCppObject(protoObj_);
                        }
                    }
                };
                if(!polygon)throw std::invalid_argument("Expected Polygon");polygons.push_back(polygon);
            }
            MorphPreparationOptions options;
            auto maxPoints=get(arguments[1],"maxPoints");if(!JSValueIsUndefined(ctx, maxPoints))options.maxPoints=index(maxPoints);
            auto landmarks=get(arguments[1],"landmarks");
            if(!JSValueIsUndefined(ctx, landmarks))
            {
                const auto rows=length(landmarks);if(rows!=count)throw std::invalid_argument("One landmark row is required per polygon");
                for(unsigned i=0;i<rows;++i){auto row=at(landmarks,i);const auto n=length(row);if(n>options.maxPoints)throw std::invalid_argument("Too many landmarks");std::vector<unsigned> indices;for(unsigned j=0;j<n;++j)indices.push_back(index(at(row,j)));options.landmarks.push_back(std::move(indices));}
            }
            auto prepared=prepareMorph(polygons,options);
#ifdef PDG_USING_JAVASCRIPT_CORE
            auto result=JSObjectMakeArray(ctx,0,nullptr,exception);
            for(unsigned i=0;i<prepared.size();++i){auto* polygon=new Polygon(std::move(prepared[i]));auto object=Polygon_newFromCpp(ctx,polygon);JSObjectSetPropertyAtIndex(ctx,result,i,object,exception);}
#else
            auto result=v8::Array::New(isolate,prepared.size());
            for(unsigned i=0;i<prepared.size();++i){auto* polygon=new Polygon(std::move(prepared[i]));auto object=PolygonWrap::NewFromCpp(isolate,polygon);result->Set(isolate->GetCurrentContext(),i,object).ToChecked();}
#endif
            return result;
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
