// -----------------------------------------------
// pdg_js_classes.cpp 
//
// wrapper definitions for all the classes 
// the are exposed to Javascript, and some
// utility functions
//
// This file is parsed by "make generate-interfaces"
// to generate the interface file:
//       src/sys/js/pdg_interfaces.cpp
//
// This should only be done when the wrappers need 
// to change.
//
// Written by Ed Zavada, 2012
// Copyright (c) 2012, Dream Rock Studios, LLC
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

#include "pdg_js_macros.h"

%#include "pdg_project.h"

%#include "pdg_script_interface.h"

%#include "internals.h"
%#include "pdg-lib.h"

%#include "node.h"  // for FatalException()

%#include <sstream>
%#include <cmath>
%#include <cstdlib>

%#include "libplatform/libplatform.h"  // for v8::platform::RunIdleTasks

//%#define PDG_DEBUG_SCRIPTING
//%#define PDG_DEBUG_SPRITE_EVENTS

%#ifndef PDG_DEBUG_SCRIPTING
  // if the javascript bindings are not being debugged, we ignore whatever
  // is inside these blocks
  %#define SCRIPT_DEBUG_ONLY(_expression)
%#else
  %#define SCRIPT_DEBUG_ONLY DEBUG_ONLY
%#endif

%#ifndef PDG_DEBUG_SPRITE_EVENTS
  // if the sprite events are not being debugged, we ignore whatever
  %#define SPRITE_EVENTS_DEBUG_ONLY(_expression)
%#else
  %#define SPRITE_EVENTS_DEBUG_ONLY DEBUG_ONLY
%#endif

namespace pdg {

extern bool s_IEventHandler_InNewFromCpp;
extern bool s_ISerializable_InNewFromCpp;
extern bool s_IAnimationHelper_InNewFromCpp;
extern bool s_ISpriteDrawHelper_InNewFromCpp;

// ========================================================================================
//MARK: Shared Global Declarations
// ========================================================================================

v8::Persistent<v8::Value> s_SavedError;

// ========================================================================================
//MARK: Local Declarations
// ========================================================================================

static v8::Persistent<v8::Object> s_BindingTarget;

// ========================================================================================
//MARK: Config Manager
// ========================================================================================

FUNCTION_IMPL(GetConfigManager)
	METHOD_SIGNATURE("", [object ConfigManager*], 0, ());
    RETURN( ConfigManagerWrap::GetScriptSingletonInstance(isolate) );
    END

// ========================================================================================
//MARK: Log Manager
// ========================================================================================

FUNCTION_IMPL(GetLogManager)
	METHOD_SIGNATURE("", [object LogManager*], 0, ());
    RETURN( LogManagerWrap::GetScriptSingletonInstance(isolate) );
END

// ========================================================================================
//MARK: IEventHandler
// ========================================================================================

CPP_MANAGED_CONSTRUCTOR_IMPL(IEventHandler)
	if (HAVE_ONLY_ONE_NULL_ARG) { // for introspection
		ScriptEventHandler* handler = new ScriptEventHandler();
		handler->addRef();
		return handler;
	} else if (args.Length() != 1 || !args[0]->IsFunction()) {
		SAVE_SYNTAX_ERR("EventHandler must be created with a function argument (handlerFunc)");
	}	
	v8::Local<v8::Function> callback = v8::Local<v8::Function>::Cast(args[0]);
	ScriptEventHandler* handler = new ScriptEventHandler(callback);
	handler->addRef();
	return handler;
	END


// ========================================================================================
//MARK: Event Manager
// ========================================================================================

STATIC_METHOD_IMPL(EventManager, IsKeyDown)
	METHOD_SIGNATURE("", boolean, 1, ({string unicodeChar|[number uint] utf16CharCode}));
    REQUIRE_ARG_COUNT(1);
	if (args[0]->IsString()) {
		v8::Local<v8::String> keyCode_String = args[0]->ToString(isolate->GetCurrentContext()).ToLocalChecked();
		uint16 utf16Char = 0;
		keyCode_String->WriteV2(isolate, 0, 1, &utf16Char);
		RETURN_BOOL( OS::isKeyDown(utf16Char) );
	} else {
    	REQUIRE_UINT32_ARG(1, utf16CharCode);
		RETURN_BOOL( OS::isKeyDown(utf16CharCode) );
	}
	END
STATIC_METHOD_IMPL(EventManager, GetDeviceOrientation)
	METHOD_SIGNATURE("NOT IMPLEMENTED", object, 0, (boolean absolute = false));
    OPTIONAL_BOOL_ARG(1, absolute, false);
    float roll, pitch, yaw;
	OS::getDeviceOrientation(roll, pitch, yaw, absolute); // not yet implemented in C++
  	v8::Local<v8::Object> jsOrientation = v8::Object::New(isolate);
	(void)jsOrientation->Set(isolate->GetCurrentContext(), STR2VAL("roll"), NUM2VAL(roll));
	(void)jsOrientation->Set(isolate->GetCurrentContext(), STR2VAL("pitch"), NUM2VAL(pitch));
	(void)jsOrientation->Set(isolate->GetCurrentContext(), STR2VAL("yaw"), NUM2VAL(yaw));
	RETURN(jsOrientation);
	END
FUNCTION_IMPL(GetEventManager)
	METHOD_SIGNATURE("", [object EventManager*], 0, ());
    v8::Local<v8::Object> jsInstance = EventManagerWrap::GetScriptSingletonInstance(isolate);
    EventManager* evtMgr = EventManager::getSingletonInstance();
    evtMgr->mEventEmitterScriptObj.Reset(isolate, jsInstance);
    RETURN(jsInstance);
	END

// ========================================================================================
//MARK: Resource Manager
// ========================================================================================

METHOD_IMPL(ResourceManager, GetImage)
	METHOD_SIGNATURE("", [object Image*], 1, (string imageName));
    REQUIRE_ARG_COUNT(1);
	REQUIRE_STRING_ARG(1, imageName);
	Image* img = self->getImage(imageName);
	if (img == NULL) {
		RETURN_NULL;
	}
    v8::Local<v8::Object> obj = ImageWrap::NewFromCpp(isolate, img);
	// add a name to the object so it's easier to keep track of
	(void)obj->Set(isolate->GetCurrentContext(), STR2VAL("name"), STR2VAL(imageName));
	RETURN(obj);
	END
METHOD_IMPL(ResourceManager, GetImageStrip)
	METHOD_SIGNATURE("", [object ImageStrip*], 1, (string imageName));
    REQUIRE_ARG_COUNT(1);
	REQUIRE_STRING_ARG(1, imageName);
	ImageStrip* img = self->getImageStrip(imageName);
	if (img == NULL) {
		RETURN_NULL;
	}
    v8::Local<v8::Object> obj = ImageStripWrap::NewFromCpp(isolate, img);
	// add a name to the object so it's easier to keep track of
	// TODO: make read only property
	(void)obj->Set(isolate->GetCurrentContext(), STR2VAL("name"), STR2VAL(imageName));
	RETURN(obj);
	END
%#ifndef PDG_NO_SOUND
METHOD_IMPL(ResourceManager, GetSound)
	METHOD_SIGNATURE("", [object Sound*], 1, (string soundName));
    REQUIRE_ARG_COUNT(1);
	REQUIRE_STRING_ARG(1, soundName);
	Sound* snd = self->getSound(soundName);
	if (snd == NULL) {
		RETURN_NULL;
	}
    v8::Local<v8::Object> obj = snd->mSoundScriptObj.IsEmpty()
        ? SoundWrap::NewFromCpp(isolate, snd)
        : v8::Local<v8::Object>::New(isolate, snd->mSoundScriptObj);
	// add a name to the sound so it's easier to keep track of
	// TODO: make read only property
	(void)obj->Set(isolate->GetCurrentContext(), STR2VAL("name"), STR2VAL(soundName) );
	RETURN(obj);
	END
%#endif // !PDG_NO_SOUND


FUNCTION_IMPL(GetResourceManager)
	METHOD_SIGNATURE("", [object ResourceManager*], 0, ());
    RETURN( ResourceManagerWrap::GetScriptSingletonInstance(isolate) );
    END

// ========================================================================================
//MARK: ISerializable
// ========================================================================================

CPP_MANAGED_CONSTRUCTOR_IMPL(ISerializable)
	if (HAVE_ONLY_ONE_NULL_ARG) { // for introspection
		ScriptSerializable* serializable = new ScriptSerializable();
		serializable->addRef();
		return serializable;
	} else {
		if (args.Length() != 4 || !args[0]->IsFunction() || !args[1]->IsFunction()
			|| !args[2]->IsFunction() || !args[3]->IsFunction()) {
			SAVE_SYNTAX_ERR("Serializable must be created with 4 function arguments "
				"(getSerializedSizeFunc, serializeFunc, deserializeFunc, getMyClassTagFunc)");
		}
		v8::Local<v8::Function> getSerializedSizeFunc = v8::Local<v8::Function>::Cast(args[0]);
		v8::Local<v8::Function> serializeFunc = v8::Local<v8::Function>::Cast(args[1]);
		v8::Local<v8::Function> deserializeFunc = v8::Local<v8::Function>::Cast(args[2]);
		v8::Local<v8::Function> getMyClassTagFunc = v8::Local<v8::Function>::Cast(args[3]);
		ScriptSerializable* serializable = 
			new ScriptSerializable(getSerializedSizeFunc, serializeFunc, 
										deserializeFunc, getMyClassTagFunc);
		serializable->addRef();
		return serializable;
	}
	END

// ========================================================================================
//MARK: Serializer
// ========================================================================================

// Convert each native wrapper before selecting its ISerializable base. Sprite
// and Layer use multiple inheritance, so casting an unrelated wrapper is invalid.
AnimatedBase* V8_GetAnimationTarget(v8::Isolate* isolate, v8::Local<v8::Value> value) {
    auto* wrapper=v8script::safe_unwrap_object_wrap_or_prototype(isolate,value);
    if(auto* target=dynamic_cast<TroupeWrap*>(wrapper)) return target->getCppObject();
    if(auto* target=dynamic_cast<BoneWrap*>(wrapper)) return target->getCppObject();
    if(auto* target=dynamic_cast<IKTargetWrap*>(wrapper)) return target->getCppObject();
    if(auto* target=dynamic_cast<PartWrap*>(wrapper)) return target->getCppObject();
    if(auto* target=dynamic_cast<SpriteWrap*>(wrapper)) return target->getCppObject();
    if(auto* target=dynamic_cast<ElementControllerWrap*>(wrapper)) return target->getCppObject();
    if(auto* target=dynamic_cast<AnimatedAttributesBaseWrap*>(wrapper)) return target->getCppObject();
    if(auto* target=dynamic_cast<CameraWrap*>(wrapper)) return target->getCppObject();
    if(auto* target=dynamic_cast<ParticleWrap*>(wrapper)) return target->getCppObject();
    if(auto* target=dynamic_cast<ParticleEmitterWrap*>(wrapper)) return target->getCppObject();
%#ifndef PDG_NO_SOUND
    if(auto* target=dynamic_cast<SoundEmitterWrap*>(wrapper))return target->getCppObject();
    if(auto* target=dynamic_cast<SoundGroupWrap*>(wrapper))return target->getCppObject();
%#endif
    if(auto* target=dynamic_cast<AnimatedBaseWrap*>(wrapper)) return target->getCppObject();
    return nullptr;
}

ISerializable* V8_GetSerializable(v8::Isolate* isolate, v8::Local<v8::Value> value) {
    auto* wrapper = v8script::safe_unwrap_object_wrap_or_prototype(isolate, value);
    if(auto* rig=dynamic_cast<AnimationRigWrap*>(wrapper))return rig->getCppObject();
    // Image data and snapshots are available without a rendering backend.
    if (auto* image = dynamic_cast<ImageStripWrap*>(wrapper)) return image->getCppObject();
    if (auto* image = dynamic_cast<ImageWrap*>(wrapper)) return image->getCppObject();
    if (auto* camera = dynamic_cast<CameraWrap*>(wrapper)) return camera->getCppObject();
    if (auto* troupe = dynamic_cast<TroupeWrap*>(wrapper)) return troupe->getCppObject();
%#ifndef PDG_NO_SOUND
    if(auto* emitter=dynamic_cast<SoundEmitterWrap*>(wrapper))return emitter->getCppObject();
%#endif
    if (auto* element = dynamic_cast<ElementControllerWrap*>(wrapper)) return element->getCppObject();
    if (auto* animated = dynamic_cast<AnimatedBaseWrap*>(wrapper)) return animated->getCppObject();
    if (auto* sprite = dynamic_cast<SpriteWrap*>(wrapper)) return sprite->getCppObject();
    if (auto* layer = dynamic_cast<TileLayerWrap*>(wrapper)) return static_cast<Serializable<SpriteLayer>*>(layer->getCppObject());
    if (auto* layer = dynamic_cast<SpriteLayerWrap*>(wrapper)) return static_cast<Serializable<SpriteLayer>*>(layer->getCppObject());
    if (auto* serializable = dynamic_cast<ISerializableWrap*>(wrapper)) {
        auto* object = serializable->getCppObject();
        object->mISerializableScriptObj.Reset(isolate, value.As<v8::Object>());
        return object;
    }
    return nullptr;
}

// @pdg-member {"name":"Serializer.serialize_obj","native_binding":{"allow_raw_pointers":true}}
METHOD_IMPL(Serializer, Serialize_obj)
    METHOD_SIGNATURE("Serializes an ISerializable object", undefined, 1, ([object ISerializable const*] obj));
	self->mSerializerScriptObj.Reset(isolate, args.This());  // correct for callbacks
    REQUIRE_ARG_COUNT(1);
	ISerializable* obj = V8_GetSerializable(isolate, ARGV[0]);
    if (!obj && !VALUE_IS_NULL(ARGV[0])) { THROW_TYPE_ERR("Expected a serializable object or null"); }
	DEBUG_DUMP_SCRIPT_OBJECT(ARGV[0], ISerializable);
    try { self->serialize_obj(obj); }
    catch (const std::exception& error) { THROW_ERR(error.what()); }
	NO_RETURN;
	END
METHOD_IMPL(Serializer, SerializedSize)
	METHOD_SIGNATURE("", number, 1, ({string|boolean|[number uint]|[object Color]|[object Offset]|[object Point]|[object Vector]|[object Rect]|[object RotatedRect]|[object Quad]|[object MemBlock]|[object ISerializable]} arg));
    REQUIRE_ARG_COUNT(1);
 	uint32 dataSize = 0;
    Offset offset;
    Rect rect;
    RotatedRect rotatedRect;
    Quad quad;
    Color color;
    if (VALUE_IS_STRING(ARGV[0])) {
    	VALUE_TO_CSTRING(str, ARGV[0]);
		dataSize = self->sizeof_str(str);
    } else if (VALUE_IS_BOOL(ARGV[0])) {
    	bool val = VAL2BOOL(ARGV[0]);
    	dataSize = self->sizeof_bool(val);
    } else if (VALUE_IS_NUMBER(ARGV[0])) {
    	uint32 val = VAL2UINT(ARGV[0]);
    	dataSize = self->sizeof_uint(val);
    } else if (auto isColor = VALUE_IS_COLOR(ARGV[0], color); !isColor.has_value()) {
        RETURN_NULL;
    } else if (*isColor) {
        dataSize = self->sizeof_color(color);
    } else if (auto isOffset = VALUE_IS_OFFSET(ARGV[0], offset); !isOffset.has_value()) {
        RETURN_NULL;
    } else if (*isOffset) {
        dataSize = self->sizeof_offset(offset);
    } else if (auto isRect = VALUE_IS_RECT(ARGV[0], rect); !isRect.has_value()) {
        RETURN_NULL;
    } else if (*isRect) {
        dataSize = self->sizeof_rect(rect);
    } else if (auto isRotatedRect = VALUE_IS_ROTRECT(ARGV[0], rotatedRect); !isRotatedRect.has_value()) {
        RETURN_NULL;
    } else if (*isRotatedRect) {
        dataSize = self->sizeof_rotr(rotatedRect);
    } else if (auto isQuad = VALUE_IS_QUAD(ARGV[0], quad); !isQuad.has_value()) {
        RETURN_NULL;
    } else if (*isQuad) {
        dataSize = self->sizeof_quad(quad);
    } else if (args[0]->IsObject()) {
		v8::Local<v8::Object> obj = args[0]->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
		MemBlockWrap* memBlock__ = dynamic_cast<MemBlockWrap*>(v8script::safe_unwrap_object_wrap(obj));
    	if (memBlock__) {
    		MemBlock* memBlock = memBlock__->getCppObject();
    		dataSize = self->sizeof_mem(memBlock->ptr, memBlock->bytes);
    	} else {
    		// perhaps it's an ISerializable?
			ISerializable* serializable = V8_GetSerializable(isolate, ARGV[0]);
			if (serializable) {
				DEBUG_DUMP_SCRIPT_OBJECT(self->mSerializerScriptObj, Serializer)
				DEBUG_DUMP_SCRIPT_OBJECT(serializable->mISerializableScriptObj, ISerializable)
    			dataSize = self->sizeof_obj(serializable);
			} else {
				THROW_TYPE_ERR("argument 1 must be either an unsigned integer, "
					"a string, a MemBlock object, an ISerializable object");
			}
    	}
    }
	RETURN_UINT32(dataSize);
	END

// ========================================================================================
//MARK: Deserializer
// ========================================================================================

FUNCTION_IMPL(RegisterSerializableObject)
	METHOD_SIGNATURE("", undefined, 2, (object obj, [number uint] uniqueId));
	REQUIRE_ARG_COUNT(2);
	REQUIRE_OBJECT_ARG(1, obj); (void)obj;
	REQUIRE_UINT32_ARG(2, uniqueId); (void)uniqueId;
	
	// We need to keep a reference to the object, but we need to do it
	// in a way that ensures that the JS engine knows it is still around
	// In V8, that means a persistent reference of some kind
	
	// FIXME: not at all sure this is what we want to do.
//	void* objPtr = static_cast<void*>(obj);
	
//	Deserializer::registerObject(objPtr, uniqueId);
    NO_RETURN;
    END


%#ifndef PDG_NO_GUI

// ========================================================================================
//MARK: Graphics Manager
// ========================================================================================

METHOD_IMPL(GraphicsManager, GetCurrentScreenMode);
	METHOD_SIGNATURE("returns object with width, height, depth and maxWindowRect for specified screen", 
		object, 0, ([number int] screenNum = PRIMARY_SCREEN));
	OPTIONAL_INT32_ARG(1, screenNum, screenNum_PrimaryScreen);
	pdg::Rect maxWindowRect;
	pdg::GraphicsManager::ScreenMode mode;
	mode = self->getCurrentScreenMode(screenNum, &maxWindowRect);
	// make native object with these properties
  	v8::Local<v8::Object> jsScreenMode = v8::Object::New(isolate);
	(void)jsScreenMode->Set(isolate->GetCurrentContext(), STR2VAL("width"),INT2VAL(mode.width));
	(void)jsScreenMode->Set(isolate->GetCurrentContext(), STR2VAL("height"),INT2VAL(mode.height));
	(void)jsScreenMode->Set(isolate->GetCurrentContext(), STR2VAL("depth"),INT2VAL(mode.bpp));
	(void)jsScreenMode->Set(isolate->GetCurrentContext(), STR2VAL("maxWindowRect"), RECT2VAL(maxWindowRect));
	RETURN(jsScreenMode);
	END

METHOD_IMPL(GraphicsManager, GetNthSupportedScreenMode);
	METHOD_SIGNATURE("returns object with width, height, depth and maxWindowRect for specified screen", 
		object, 1, ([number int] n, [number int] screenNum = PRIMARY_SCREEN));
    REQUIRE_ARG_MIN_COUNT(1);
	REQUIRE_INT32_ARG(1, n);
	OPTIONAL_INT32_ARG(2, screenNum, screenNum_PrimaryScreen);
	pdg::GraphicsManager::ScreenMode mode;
	mode = self->getNthSupportedScreenMode(n, screenNum);
	// make native object with these properties
  	v8::Local<v8::Object> jsScreenMode = v8::Object::New(isolate);
	(void)jsScreenMode->Set(isolate->GetCurrentContext(), STR2VAL("width"),INT2VAL(mode.width));
	(void)jsScreenMode->Set(isolate->GetCurrentContext(), STR2VAL("height"),INT2VAL(mode.height));
	(void)jsScreenMode->Set(isolate->GetCurrentContext(), STR2VAL("depth"),INT2VAL(mode.bpp));
	RETURN(jsScreenMode);
	END

FUNCTION_IMPL(GetGraphicsManager)
	METHOD_SIGNATURE("", [object GraphicsManager*], 0, ());
    RETURN( GraphicsManagerWrap::GetScriptSingletonInstance(isolate) );
    END


%#endif //!PDG_NO_GUI


%#ifndef PDG_NO_SOUND

// ========================================================================================
//MARK: Sound Manager
// ========================================================================================

FUNCTION_IMPL(GetSoundManager)
	METHOD_SIGNATURE("", [object SoundManager*], 0, ());
    RETURN( SoundManagerWrap::GetScriptSingletonInstance(isolate) );
    END


%#endif //! PDG_NO_SOUND

// ========================================================================================
//MARK: FileManager
// ========================================================================================

FUNCTION_IMPL(GetFileManager)
	METHOD_SIGNATURE("", [object FileManager*], 0, ());
    RETURN( FileManagerWrap::GetScriptSingletonInstance(isolate) );
    END


// ========================================================================================
//MARK: TimerManager
// ========================================================================================

FUNCTION_IMPL(GetTimerManager)
	METHOD_SIGNATURE("", [object TimerManager*], 0, ());
    v8::Local<v8::Object> jsInstance = TimerManagerWrap::GetScriptSingletonInstance(isolate);
    TimerManager* timMgr = TimerManager::getSingletonInstance();
    timMgr->mEventEmitterScriptObj.Reset(isolate, jsInstance);
    RETURN(jsInstance);
    END

// ========================================================================================
//MARK: IAnimationHelper
// ========================================================================================

IAnimationHelper* New_IAnimationHelper(SCRIPT_ARGS) {
    if (s_IAnimationHelper_InNewFromCpp) return nullptr;

	if (HAVE_ONLY_ONE_NULL_ARG) { // for introspection
		ScriptAnimationHelper* helper = new ScriptAnimationHelper();
		return helper;
	} else if (args.Length() != 1 || !args[0]->IsFunction()) {
		SAVE_SYNTAX_ERR("AnimationHelper must be created with a function argument (handlerFunc)");
		return 0;
	}
	v8::Local<v8::Function> callback = v8::Local<v8::Function>::Cast(args[0]);
	ScriptAnimationHelper* helper = new ScriptAnimationHelper(callback);
	return helper;
	END

// ========================================================================================
//MARK: Easing Functions
// ========================================================================================

static v8::Persistent<v8::Function> s_CustomScriptEasing[MAX_CUSTOM_EASINGS];


// ========================================================================================
// ========================================================================================


%#ifndef PDG_NO_GUI
// ========================================================================================
//MARK: ISpriteDrawHelper
// ========================================================================================

CPP_MANAGED_CONSTRUCTOR_IMPL(ISpriteDrawHelper)
	if (HAVE_ONLY_ONE_NULL_ARG) { // for introspection
		ScriptSpriteDrawHelper* helper = new ScriptSpriteDrawHelper();
		return helper;
	} else if (args.Length() != 1 || !args[0]->IsFunction()) {
		SAVE_SYNTAX_ERR("SpriteDrawHelper must be created with a function argument (drawFunc)");
		return 0;
	}	
	v8::Local<v8::Function> callback = v8::Local<v8::Function>::Cast(args[0]);
	ScriptSpriteDrawHelper* helper = new ScriptSpriteDrawHelper(callback);
	return helper;
	END

%#endif // !PDG_NO_GUI


// ========================================================================================
//MARK: Script Serializable
// ========================================================================================

ScriptSerializable::ScriptSerializable(
		v8::Local<v8::Function> javascriptGetSerializedSizeFunc,
		v8::Local<v8::Function> javascriptSerializeFunc,
		v8::Local<v8::Function> javascriptDeserializeFunc,
		v8::Local<v8::Function> javascriptGetMyClassTagFunc) 
{
    v8::Isolate* isolate = v8::Isolate::GetCurrent();
	mScriptGetSerializedSizeFunc.Reset(isolate, javascriptGetSerializedSizeFunc);
	mScriptSerializeFunc.Reset(isolate, javascriptSerializeFunc);
	mScriptDeserializeFunc.Reset(isolate, javascriptDeserializeFunc);
	mScriptGetMyClassTagFunc.Reset(isolate, javascriptGetMyClassTagFunc);
	
	// Add the functions as properties to the JavaScript object when it's created
	// This will be called from the NewFromCpp method after the object is created
}

uint32 	
ScriptSerializable::getSerializedSize(ISerializer* serializer) const {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();

    v8::Local<v8::Value> argv[1];
    Serializer* ser = dynamic_cast<Serializer*>(serializer);
    if (!ser) {
	  DEBUG_ONLY(
		std::cerr << "Internal Error: getSerializedSize Function called with invalid Serializer\n";
		exit(1);
	  )
    }

    argv[0] = v8::Local<v8::Object>::New(isolate, ser->mSerializerScriptObj);
    v8::Local<v8::Value> resVal;
    v8::Local<v8::Function> func;
    v8::Local<v8::Object> obj_ = v8::Local<v8::Object>::New(isolate, mISerializableScriptObj);
    if (!mScriptGetSerializedSizeFunc.IsEmpty()) {
		func = v8::Local<v8::Function>::New(isolate, mScriptGetSerializedSizeFunc);
    } else if (OBJECT_HAS_PROPERTY(obj_, STR2VAL("getSerializedSize"))) {
    	func = v8::Local<v8::Function>::Cast(OBJECT_GET_PROPERTY(obj_, STR2VAL("getSerializedSize")));
	} else {
	  DEBUG_ONLY(
		v8::String::Utf8Value objectNameStr(isolate, obj_->ToString(isolate->GetCurrentContext()).ToLocalChecked());
		std::cerr << "fatal: ISerializable object " << *objectNameStr << " missing getSerializedSize() Function!!";
		exit(1);
	  )
		return 0;
	}
    resVal = CALL_SCRIPT(func, obj_, 1, argv);

    // If the function call failed (returned empty value), let the exception propagate
    if (resVal.IsEmpty()) {
        return 0;
    }
	if (!resVal->IsUint32()) {
	  DEBUG_ONLY(
		std::cerr << "result mismatch: return value from getSerializedSize Function must be an unsigned integer ("
                << FUNCTION_GET_NAME(func) << " at " << FUNCTION_GET_FILE_AND_LINE(func) << ")\n";
		exit(1);
	 )
		return 0;
	}
	return VAL2UINT(resVal);
}

void 	
ScriptSerializable::serialize(ISerializer* serializer) const {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();

    v8::Local<v8::Value> argv[1];
    Serializer* ser = dynamic_cast<Serializer*>(serializer);
    if (!ser) {
	  DEBUG_ONLY(
		std::cerr << "Internal Error: getSerializedSize Function called with invalid Serializer\n";
		exit(1);
	  )
    }

    argv[0] = v8::Local<v8::Object>::New(isolate, ser->mSerializerScriptObj);
    v8::Local<v8::Value> resVal;
    v8::Local<v8::Function> func;
    v8::Local<v8::Object> obj_ = v8::Local<v8::Object>::New(isolate, mISerializableScriptObj);
    if (!mScriptSerializeFunc.IsEmpty()) {
		func = v8::Local<v8::Function>::New(isolate, mScriptSerializeFunc);
    } else if (OBJECT_HAS_PROPERTY(obj_, STR2VAL("serialize"))) {
    	func = v8::Local<v8::Function>::Cast(OBJECT_GET_PROPERTY(obj_, STR2VAL("serialize")));
	} else {
	  DEBUG_ONLY(
		v8::String::Utf8Value objectNameStr(isolate, obj_->ToString(isolate->GetCurrentContext()).ToLocalChecked());
		std::cerr << "fatal: ISerializable object " << *objectNameStr << " missing serialize() Function!!";
		exit(1);
	  )
		return;
	}
    resVal = CALL_SCRIPT(func, obj_, 1, argv);

    // If the function call failed (returned empty value), let the exception propagate
    if (resVal.IsEmpty()) {
        return;
    }
}

void 	
ScriptSerializable::deserialize(IDeserializer* deserializer) {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();

    v8::Local<v8::Value> argv[1];
    Deserializer* deser = dynamic_cast<Deserializer*>(deserializer);
    if (!deser) {
	  DEBUG_ONLY(
		std::cerr << "Internal Error: deserialize Function called with invalid Deserializer\n";
		exit(1);
	  )
    }
    argv[0] = v8::Local<v8::Object>::New(isolate, deser->mDeserializerScriptObj);
    v8::Local<v8::Value> resVal;
    v8::Local<v8::Function> func;
    v8::Local<v8::Object> obj_ = v8::Local<v8::Object>::New(isolate, mISerializableScriptObj);
    if (!mScriptDeserializeFunc.IsEmpty()) {
		func = v8::Local<v8::Function>::New(isolate, mScriptDeserializeFunc);
    } else if (OBJECT_HAS_PROPERTY(obj_, STR2VAL("deserialize"))) {
    	func = v8::Local<v8::Function>::Cast(OBJECT_GET_PROPERTY(obj_, STR2VAL("deserialize")));
	} else {
	  DEBUG_ONLY(
		v8::String::Utf8Value objectNameStr(isolate, obj_->ToString(isolate->GetCurrentContext()).ToLocalChecked());
		std::cerr << "fatal: ISerializable object " << *objectNameStr << " missing deserialize() Function!!";
		exit(1);
	  )
		return;
	}
    resVal = CALL_SCRIPT(func, obj_, 1, argv);

    // If the function call failed (returned empty value), let the exception propagate
    if (resVal.IsEmpty()) {
        return;
    }
}

uint32 	
ScriptSerializable::getMyClassTag() const {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();

    v8::Local<v8::Value> resVal;
    v8::Local<v8::Function> func;
    v8::Local<v8::Object> obj_ = v8::Local<v8::Object>::New(isolate, mISerializableScriptObj);
    if (!mScriptGetMyClassTagFunc.IsEmpty()) {
		func = v8::Local<v8::Function>::New(isolate, mScriptGetMyClassTagFunc);
    } else if (OBJECT_HAS_PROPERTY(obj_, STR2VAL("getMyClassTag"))) {
    	func = v8::Local<v8::Function>::Cast(OBJECT_GET_PROPERTY(obj_, STR2VAL("getMyClassTag")));
	} else {
	  DEBUG_ONLY(
		v8::String::Utf8Value objectNameStr(isolate, obj_->ToString(isolate->GetCurrentContext()).ToLocalChecked());
		std::cerr << "fatal: ISerializable object " << *objectNameStr << " missing getMyClassTag() Function!!";
		exit(1);
	  )
		return 0;
	}
    resVal = CALL_SCRIPT(func, obj_, 0, 0);

    // If the function call failed (returned empty value), let the exception propagate
    if (resVal.IsEmpty()) {
        return 0;
    }
	if (!resVal->IsUint32()) {
	  DEBUG_ONLY(
		std::cerr << "result mismatch: return value from getMyClassTag Function must be an unsigned integer ("
                << FUNCTION_GET_NAME(func) << " at " << FUNCTION_GET_FILE_AND_LINE(func) << ")\n";
		exit(1);
	  )
	    return 0;
	}
	return VAL2UINT(resVal);
}

// ========================================================================================
//MARK: Script Event Handler
// ========================================================================================

ScriptEventHandler::ScriptEventHandler(FUNCTION_REF func) {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();
	mScriptHandlerFunc.Reset(isolate, func);
}

bool ScriptEventHandler::handleEvent(EventEmitter* emitter, long inEventType, void* inEventData) noexcept {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();
  	v8::Local<v8::Object> jsEvent = v8::Object::New(isolate);
    if (emitter->mEventEmitterScriptObj.IsEmpty()) {
        if (auto* particle = dynamic_cast<Particle*>(emitter)) ParticleWrap::NewFromCpp(isolate, particle);
        else if (auto* scene = dynamic_cast<Scene*>(emitter)) SceneWrap::NewFromCpp(isolate, scene);
        else if (auto* camera = dynamic_cast<Camera*>(emitter)) CameraWrap::NewFromCpp(isolate, camera);
    }
    v8::Local<v8::Object> emitter_ = v8::Local<v8::Object>::New(isolate, emitter->mEventEmitterScriptObj);
    v8::Local<v8::Object> obj1_;
    v8::Local<v8::Object> obj2_;
	SpriteAnimateInfo* sai = static_cast<SpriteAnimateInfo*>(inEventData);
	SpriteLayerInfo* sli = static_cast<SpriteLayerInfo*>(inEventData);
	OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("emitter"), emitter_);
	OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("eventType"), INT2VAL(inEventType));
    %#ifndef PDG_NO_GUI
    if (inEventData && (inEventType==eventType_MouseDown || inEventType==eventType_MouseUp || inEventType==eventType_MouseMove || inEventType==eventType_SpriteTouch || inEventType==eventType_MouseEnter || inEventType==eventType_MouseLeave)) {
        auto* info=static_cast<MouseInfo*>(inEventData);
        auto* port=info->port;
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("port"), (port ? (port->mPortScriptObj.IsEmpty() ? PortWrap::NewFromCpp(isolate,port) : v8::Local<v8::Object>::New(isolate,port->mPortScriptObj)).As<v8::Value>() : v8::Null(isolate).As<v8::Value>()));
        auto* camera=info->camera;
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("camera"), (camera ? (camera->mCameraScriptObj.IsEmpty() ? CameraWrap::NewFromCpp(isolate,camera) : v8::Local<v8::Object>::New(isolate,camera->mCameraScriptObj)).As<v8::Value>() : v8::Null(isolate).As<v8::Value>()));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("cameraPos"), POINT2VAL(info->cameraPos));
    }
    %#endif
	switch (inEventType) {
		case pdg::eventType_Startup:
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("startupReason"), INT2VAL(static_cast<StartupInfo*>(inEventData)->startupReason));
// TODO: startup params converted to an array
//			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("startupParams"), INT2VAL(static_cast<StartupInfo*>(inEventData)->startupParam));
			break;
		case pdg::eventType_QuitRequest:
			// No payload; the eventType and emitter identify this user request.
			break;
		case pdg::eventType_Shutdown:
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("exitReason"), INT2VAL(static_cast<ShutdownInfo*>(inEventData)->exitReason));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("exitCode"), INT2VAL(static_cast<ShutdownInfo*>(inEventData)->exitCode));
			break;
		case pdg::eventType_Timer:
			if (static_cast<TimerInfo*>(inEventData)->id <= 0) {
				// do not send internal timer events to javascript
				return false;
			}
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("id"), INT2VAL(static_cast<TimerInfo*>(inEventData)->id));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("millisec"), UINT2VAL(static_cast<TimerInfo*>(inEventData)->millisec));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("msElapsed"), UINT2VAL(static_cast<TimerInfo*>(inEventData)->msElapsed));
// TODO: user data as an object
//			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("userData"), INT2VAL(static_cast<TimerInfo*>(inEventData)->userData));
			break;
%#ifndef PDG_NO_GUI
		case pdg::eventType_KeyDown:
		case pdg::eventType_KeyUp:
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("keyCode"), INT2VAL(static_cast<KeyInfo*>(inEventData)->keyCode));
            OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("physicalCode"), STR2VAL(static_cast<KeyInfo*>(inEventData)->physicalCode ? static_cast<KeyInfo*>(inEventData)->physicalCode : ""));
            OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("displayLabel"), STR2VAL(static_cast<KeyInfo*>(inEventData)->displayLabel ? static_cast<KeyInfo*>(inEventData)->displayLabel : ""));
            OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("modifiers"), UINT2VAL(static_cast<KeyInfo*>(inEventData)->modifiers));
			break;
		case pdg::eventType_KeyPress:
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("shift"), BOOL2VAL(static_cast<KeyPressInfo*>(inEventData)->shift));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("ctrl"), BOOL2VAL(static_cast<KeyPressInfo*>(inEventData)->ctrl));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("alt"), BOOL2VAL(static_cast<KeyPressInfo*>(inEventData)->alt));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("meta"), BOOL2VAL(static_cast<KeyPressInfo*>(inEventData)->meta));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("unicode"), INT2VAL(static_cast<KeyPressInfo*>(inEventData)->unicode));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("isRepeating"), BOOL2VAL(static_cast<KeyPressInfo*>(inEventData)->isRepeating));
			break;
		case pdg::eventType_SpriteTouch:
            OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("layerPos"), POINT2VAL(static_cast<SpriteTouchInfo*>(inEventData)->layerPos));
            obj1_ = v8::Local<v8::Object>::New(isolate, static_cast<SpriteTouchInfo*>(inEventData)->touchedSprite->mSpriteScriptObj);
            obj2_ = v8::Local<v8::Object>::New(isolate, static_cast<SpriteTouchInfo*>(inEventData)->inLayer->mSpriteLayerScriptObj);
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("touchType"), INT2VAL(static_cast<SpriteTouchInfo*>(inEventData)->touchType));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("touchedSprite"), obj1_);
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("inLayer"), obj2_);
			// break; fall through
		case pdg::eventType_MouseDown:
		case pdg::eventType_MouseUp:
		case pdg::eventType_MouseMove:
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("shift"), BOOL2VAL(static_cast<MouseInfo*>(inEventData)->shift));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("ctrl"), BOOL2VAL(static_cast<MouseInfo*>(inEventData)->ctrl));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("alt"), BOOL2VAL(static_cast<MouseInfo*>(inEventData)->alt));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("meta"), BOOL2VAL(static_cast<MouseInfo*>(inEventData)->meta));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("mousePos"), POINT2VAL(static_cast<MouseInfo*>(inEventData)->mousePos));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("leftButton"), BOOL2VAL(static_cast<MouseInfo*>(inEventData)->leftButton));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("rightButton"), BOOL2VAL(static_cast<MouseInfo*>(inEventData)->rightButton));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("buttonNumber"), UINT2VAL(static_cast<MouseInfo*>(inEventData)->buttonNumber));
            OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("deviceKind"), UINT2VAL(static_cast<MouseInfo*>(inEventData)->deviceKind));
            OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("contactId"), NUM2VAL(static_cast<double>(static_cast<MouseInfo*>(inEventData)->contactId)));
            OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("cancelled"), BOOL2VAL(static_cast<MouseInfo*>(inEventData)->cancelled));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("lastClickPos"), POINT2VAL(static_cast<MouseInfo*>(inEventData)->lastClickPos));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("lastClickElapsed"), UINT2VAL(static_cast<MouseInfo*>(inEventData)->lastClickElapsed));
			break;
		case pdg::eventType_ScrollWheel:
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("shift"), BOOL2VAL(static_cast<ScrollWheelInfo*>(inEventData)->shift));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("ctrl"), BOOL2VAL(static_cast<ScrollWheelInfo*>(inEventData)->ctrl));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("alt"), BOOL2VAL(static_cast<ScrollWheelInfo*>(inEventData)->alt));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("meta"), BOOL2VAL(static_cast<ScrollWheelInfo*>(inEventData)->meta));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("horizDelta"), INT2VAL(static_cast<ScrollWheelInfo*>(inEventData)->horizDelta));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("vertDelta"), INT2VAL(static_cast<ScrollWheelInfo*>(inEventData)->vertDelta));
			break;
%#endif // PDG_NO_GUI
%#ifndef PDG_NO_NETWORK
		// not implemented at the moment, since Node.js will provide communications
		case pdg::eventType_NetConnect:
			return false;
			break;
		case pdg::eventType_NetDisconnect:
			return false;
			break;
		case pdg::eventType_NetData:
			return false;
			break;
		case pdg::eventType_NetError:
			return false;
			break;
%#endif // PDG_NO_NETWORK
%#ifndef PDG_NO_SOUND
		case pdg::eventType_SoundEvent: {
            auto* sound = static_cast<SoundEventInfo*>(inEventData)->sound;
            obj1_ = sound->mSoundScriptObj.IsEmpty()
                ? SoundWrap::NewFromCpp(isolate, sound)
                : v8::Local<v8::Object>::New(isolate, sound->mSoundScriptObj);
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("eventCode"), INT2VAL(static_cast<SoundEventInfo*>(inEventData)->eventCode));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("sound"), obj1_);
			break;
        }
%#endif // PDG_NO_SOUND
%#ifndef PDG_NO_GUI
		case pdg::eventType_PortResized:
            obj1_ = v8::Local<v8::Object>::New(isolate, static_cast<PortResizeInfo*>(inEventData)->port->mPortScriptObj);
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("port"), obj1_);
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("screenPos"), INT2VAL(static_cast<PortResizeInfo*>(inEventData)->screenPos));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("oldScreenPos"), INT2VAL(static_cast<PortResizeInfo*>(inEventData)->oldScreenPos));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("oldWidth"), INT2VAL(static_cast<PortResizeInfo*>(inEventData)->oldWidth));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("oldHeight"), INT2VAL(static_cast<PortResizeInfo*>(inEventData)->oldHeight));
			break;
		case pdg::eventType_PortDraw:
            obj1_ = v8::Local<v8::Object>::New(isolate, static_cast<PortDrawInfo*>(inEventData)->port->mPortScriptObj);
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("port"), obj1_);
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("frameNum"), INT2VAL(static_cast<PortDrawInfo*>(inEventData)->frameNum));
			break;
%#endif // PDG_NO_GUI
        case pdg::eventType_ParticleBreak: {
            const auto* info=static_cast<PhysicsBodyBreakInfo*>(inEventData);
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("angularSpeed"),NUM2VAL(info->angularSpeed));
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("breakAngularSpeed"),NUM2VAL(info->breakAngularSpeed));
            OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("body"), (info->body ? (info->body->mPhysicsBodyScriptObj.IsEmpty() ? PhysicsBodyWrap::NewFromCpp(isolate, info->body) : v8::Local<v8::Object>::New(isolate, info->body->mPhysicsBodyScriptObj)).As<v8::Value>() : v8::Null(isolate).As<v8::Value>()));
            OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("referenceBody"), (info->referenceBody ? (info->referenceBody->mPhysicsBodyScriptObj.IsEmpty() ? PhysicsBodyWrap::NewFromCpp(isolate, info->referenceBody) : v8::Local<v8::Object>::New(isolate, info->referenceBody->mPhysicsBodyScriptObj)).As<v8::Value>() : v8::Null(isolate).As<v8::Value>()));
            break;
        }
        case pdg::eventType_ZoomComplete: {
            const auto* info = static_cast<CameraZoomInfo*>(inEventData);
            OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("camera"), emitter_);
            OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("zoom"), NUM2VAL(info->zoom));
            break;
        }
        case pdg::eventType_ColliderContact: {
            auto* contact=static_cast<ColliderContact*>(inEventData);
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("collider"),(contact->collider->mColliderScriptObj.IsEmpty() ? ColliderWrap::NewFromCpp(isolate, contact->collider) : v8::Local<v8::Object>::New(isolate,contact->collider->mColliderScriptObj)));
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("other"),(contact->other->mColliderScriptObj.IsEmpty() ? ColliderWrap::NewFromCpp(isolate, contact->other) : v8::Local<v8::Object>::New(isolate,contact->other->mColliderScriptObj)));
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("shape"),NUM2VAL(contact->shape));
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("otherShape"),NUM2VAL(contact->otherShape));
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("phase"),NUM2VAL(contact->phase));
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("penetration"),NUM2VAL(contact->penetration));
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("point"),POINT2VAL(contact->point));
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("normal"),VECTOR2VAL(contact->normal));
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("impulse"),VECTOR2VAL(contact->impulse));
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("sensor"),BOOL2VAL(contact->sensor));
            break;
        }
		case pdg::eventType_SpriteCollide:
		case pdg::eventType_SpriteBreak:
			if (inEventType == pdg::eventType_SpriteCollide) {
				SpriteCollideInfo* sci = static_cast<SpriteCollideInfo*>(inEventData);
				if (sci->targetSprite) {
					SPRITE_EVENTS_DEBUG_ONLY(OS::_DOUT("SpriteCollideInfo* sci->targetSprite: %p", sci->targetSprite));
                    obj1_ = v8::Local<v8::Object>::New(isolate, sci->targetSprite->mSpriteScriptObj);
					OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("targetSprite"), obj1_);
				}
				OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("normal"), VECTOR2VAL(sci->normal));
				OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("impulse"), VECTOR2VAL(sci->impulse));
				OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("force"), NUM2VAL(sci->force));
				OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("kineticEnergy"), NUM2VAL(sci->kineticEnergy));
			  %#ifdef PDG_USE_CHIPMUNK_PHYSICS
			    if (sci->arbiter) {
					SPRITE_EVENTS_DEBUG_ONLY(OS::_DOUT("SpriteCollideInfo* sci->arbiter: %p", sci->arbiter));
					OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("arbiter"), cpArbiterWrap::NewFromCpp(isolate, sci->arbiter));
				}
			  %#endif
			  %#ifdef PDG_SPRITER_SUPPORT
			    if (sci->collisionName) {
					SPRITE_EVENTS_DEBUG_ONLY(OS::_DOUT("SpriteCollideInfo* sci->collisionName: %s", sci->collisionName));
					OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("collisionName"), STR2VAL(sci->collisionName));
				} else {
					SPRITE_EVENTS_DEBUG_ONLY(OS::_DOUT("SpriteCollideInfo* sci->collisionName is null"));
					OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("collisionName"), v8::Null(isolate));
				}
			    if (sci->withCollisionName) {
					SPRITE_EVENTS_DEBUG_ONLY(OS::_DOUT("SpriteCollideInfo* sci->withCollisionName: %s", sci->withCollisionName));
					OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("withCollisionName"), STR2VAL(sci->withCollisionName));
				} else {	
					SPRITE_EVENTS_DEBUG_ONLY(OS::_DOUT("SpriteCollideInfo* sci->withCollisionName is null"));
					OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("withCollisionName"), v8::Null(isolate));
				}
				OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("isFirstContact"), v8::Boolean::New(isolate, sci->isFirstContact));
			  %#endif
 			} else {
                auto* sjb = static_cast<SpriteJointBreakInfo*>(inEventData);
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("targetSprite"), (sjb->targetSprite ? v8::Local<v8::Value>(v8::Local<v8::Object>::New(isolate, sjb->targetSprite->mSpriteScriptObj)) : v8::Local<v8::Value>(v8::Null(isolate))));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("impulse"), NUM2VAL(sjb->impulse));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("force"), NUM2VAL(sjb->force));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("breakForce"), NUM2VAL(sjb->breakForce));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("reason"), NUM2VAL(sjb->reason));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("angularSpeed"), NUM2VAL(sjb->angularSpeed));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("breakAngularSpeed"), NUM2VAL(sjb->breakAngularSpeed));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("body"), (sjb->body ? (sjb->body->mPhysicsBodyScriptObj.IsEmpty() ? PhysicsBodyWrap::NewFromCpp(isolate, sjb->body) : v8::Local<v8::Object>::New(isolate, sjb->body->mPhysicsBodyScriptObj)).As<v8::Value>() : v8::Null(isolate).As<v8::Value>()));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("referenceBody"), (sjb->referenceBody ? (sjb->referenceBody->mPhysicsBodyScriptObj.IsEmpty() ? PhysicsBodyWrap::NewFromCpp(isolate, sjb->referenceBody) : v8::Local<v8::Object>::New(isolate, sjb->referenceBody->mPhysicsBodyScriptObj)).As<v8::Value>() : v8::Null(isolate).As<v8::Value>()));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("part"), (sjb->part ? (sjb->part->mPartScriptObj.IsEmpty() ? PartWrap::NewFromCpp(isolate, sjb->part) : v8::Local<v8::Object>::New(isolate, sjb->part->mPartScriptObj)).As<v8::Value>() : v8::Null(isolate).As<v8::Value>()));
%#ifdef PDG_USE_CHIPMUNK_PHYSICS
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("joint"), (sjb->joint ? cpConstraintWrap::NewFromCpp(isolate, sjb->joint).As<v8::Value>() : v8::Null(isolate).As<v8::Value>()));
%#else
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("joint"), v8::Null(isolate));
%#endif
 			}
			// break; fall through, collide events are a subtype of animate events
        %#ifdef PDG_SPRITER_SUPPORT
        case pdg::eventType_SpriteTriggerEvent: {
            // Collision/break events also fall through to the common animation fields.
            if (inEventType == pdg::eventType_SpriteTriggerEvent) {
            auto* trigger=static_cast<SpriteTriggerEventInfo*>(inEventData);
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("triggerName"),STR2VAL(trigger->triggerName));
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("clipName"),STR2VAL(trigger->clipName));
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("entityName"),STR2VAL(trigger->entityName));
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("timeSeconds"),NUM2VAL(trigger->timeSeconds));
            OBJECT_SET_PROPERTY_VALUE(jsEvent,STR2VAL("offsetSeconds"),NUM2VAL(trigger->offsetSeconds));
        }
        }
        // Trigger events share SpriteAnimateInfo ownership fields.
        %#endif
		case pdg::eventType_SpriteAnimate:
			SPRITE_EVENTS_DEBUG_ONLY(OS::_DOUT("SpriteAnimateInfo* sai->id: %d", sai->id));
			if (sai->actingSprite) {
				SPRITE_EVENTS_DEBUG_ONLY(OS::_DOUT("SpriteAnimateInfo* sai->actingSprite: %p", sai->actingSprite));
            	obj1_ = v8::Local<v8::Object>::New(isolate, sai->actingSprite->mSpriteScriptObj);
				OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("actingSprite"), obj1_);
			} else {
				SPRITE_EVENTS_DEBUG_ONLY(OS::_DOUT("SpriteAnimateInfo* sai->actingSprite is null"));
				OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("actingSprite"), v8::Null(isolate));
			}
			if (sai->inLayer) {
				SPRITE_EVENTS_DEBUG_ONLY(OS::_DOUT("SpriteAnimateInfo* sai->inLayer: %p", sai->inLayer));
            	obj2_ = v8::Local<v8::Object>::New(isolate, sai->inLayer->mSpriteLayerScriptObj);
				OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("inLayer"), obj2_);
			} else {
				SPRITE_EVENTS_DEBUG_ONLY(OS::_DOUT("SpriteAnimateInfo* sai->inLayer is null"));
				OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("inLayer"), v8::Null(isolate));
			}
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("action"), INT2VAL(sai->action));

            if(static_cast<SpriteAnimateInfo*>(inEventData)->action==Sprite::action_IKTargetReached || static_cast<SpriteAnimateInfo*>(inEventData)->action==Sprite::action_IKTargetObstructed) {
        const auto* ik=static_cast<SpriteIKTargetInfo*>(inEventData);
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("partId"), UINT2VAL(ik->partId));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("targetX"), NUM2VAL(ik->targetX));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("targetY"), NUM2VAL(ik->targetY));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("positionError"), NUM2VAL(ik->positionError));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("reason"), INT2VAL(ik->reason));
    }
    if (inEventType==pdg::eventType_SpriteAnimate && static_cast<SpriteAnimateInfo*>(inEventData)->action==Sprite::action_RigPhysicsRecoveryComplete) {
                const auto* recovery=static_cast<SpriteRigPhysicsRecoveryInfo*>(inEventData);
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("id"), NUM2VAL(recovery->id));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("bone"), UINT2VAL(recovery->bone));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("wholeRig"), BOOL2VAL(recovery->wholeRig));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("includeDescendants"), BOOL2VAL(recovery->includeDescendants));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("mode"), INT2VAL(recovery->mode));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("bodyCount"), UINT2VAL(recovery->bodyCount));
                OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("disabled"), BOOL2VAL(recovery->disabled));
            }
			SPRITE_EVENTS_DEBUG_ONLY(OS::_DOUT("SpriteAnimateInfo* done setting properties "));
			break;
		case pdg::eventType_SpriteLayer:
			if (sli->actingLayer) {
				SPRITE_EVENTS_DEBUG_ONLY(OS::_DOUT("SpriteLayerInfo* sli->actingLayer: %p", sli->actingLayer));
				obj1_ = v8::Local<v8::Object>::New(isolate, sli->actingLayer->mSpriteLayerScriptObj);
				OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("actingLayer"), obj1_);
			} else {
				SPRITE_EVENTS_DEBUG_ONLY(OS::_DOUT("SpriteLayerInfo* sli->actingLayer is null"));
				OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("actingLayer"), v8::Null(isolate));
			}
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("action"), INT2VAL(sli->action));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("actingLayer"), obj1_);
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("millisec"), UINT2VAL(sli->millisec));
			break;
		default: {
			std::ostringstream msg;
			msg << "unknown event (" << inEventType << ")";
			SAVE_TYPE_ERR(msg.str().c_str());
			return false; // can't handle event we don't know about
			}
			break;
	
	}

    v8::TryCatch try_catch(isolate);

    v8::Local<v8::Value> argv[1];
    argv[0] = v8::Local<v8::Value>::New(isolate, jsEvent);

    DEBUG_DUMP_SCRIPT_OBJECT(this->mIEventHandlerScriptObj, IEventHandler);

    v8::Local<v8::Value> resVal;
    v8::Local<v8::Function> func;
    v8::Local<v8::Object> obj_ = v8::Local<v8::Object>::New(isolate, mIEventHandlerScriptObj);
    if (!mScriptHandlerFunc.IsEmpty()) {
		func = v8::Local<v8::Function>::New(isolate, mScriptHandlerFunc);
    } else if (OBJECT_HAS_PROPERTY(obj_, STR2VAL("handleEvent"))) {
    	func = v8::Local<v8::Function>::Cast(obj_->Get(isolate->GetCurrentContext(), STR2VAL("handleEvent")).ToLocalChecked());
	} else {
	  DEBUG_ONLY(
		v8::String::Utf8Value objectNameStr(isolate, obj_->ToString(isolate->GetCurrentContext()).ToLocalChecked());
		std::cerr << "fatal: IEventHandler object " << *objectNameStr << " missing handleEvent() Function!!\n";
		exit(1);
	  )
		return false;
	}
    resVal = CALL_SCRIPT(func, obj_, 1, argv);

    if (try_catch.HasCaught()) {
		DEBUG_ONLY( OS::_DOUT( "Script Fatal Exception calling event Handler!!" ); )
		FatalException(try_catch);
		return false;
    }
	if (!resVal->IsBoolean()) {
	  %#ifdef DEBUG
		std::cerr << "result mismatch: return value from event handler Function must be a boolean ("
                << FUNCTION_GET_NAME(func) << " at " << FUNCTION_GET_FILE_AND_LINE(func) << ")\n";
		exit(1);
	  %#else
	    return false;
	  %#endif
	}
	return resVal->BooleanValue(isolate);
}

// ========================================================================================
//MARK: Script Animation Event Handler
// ========================================================================================

ScriptAnimationEventHandler::ScriptAnimationEventHandler() {
    mExpectedAction = 0;
}

ScriptAnimationEventHandler::ScriptAnimationEventHandler(FUNCTION_REF func, long expectedAction) {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();
	mScriptHandlerFunc.Reset(isolate, func);
	mExpectedAction = expectedAction;
}

bool ScriptAnimationEventHandler::handleEvent(EventEmitter* emitter, long inEventType, void* inEventData) noexcept {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();

    // Only handle SpriteAnimate events
    if (inEventType != pdg::eventType_SpriteAnimate) {
        return false;
    }

    // Check if this is the specific action we're looking for
    SpriteAnimateInfo* animateInfo = static_cast<SpriteAnimateInfo*>(inEventData);
    if (animateInfo->action != mExpectedAction) {
        return false;
    }

    // Add null pointer checks to prevent segmentation faults
    if (!animateInfo->actingSprite || !animateInfo->inLayer) {
		DEBUG_ONLY(
			std::cerr << "ScriptAnimationEventHandler: null sprite or layer" << std::endl;
		)
        return false;
    }

    v8::TryCatch try_catch(isolate);

    v8::Local<v8::Object> jsEvent = v8::Object::New(isolate);
    v8::Local<v8::Object> obj1_, obj2_;

    // Set up the event object with the same properties as ScriptEventHandler
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("emitter"), v8::Local<v8::Object>::New(isolate, emitter->mEventEmitterScriptObj));
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("eventType"), INT2VAL(inEventType));
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("action"), INT2VAL(animateInfo->action));
    if(animateInfo->action==Sprite::action_IKTargetReached || animateInfo->action==Sprite::action_IKTargetObstructed) {
        const auto* ik=static_cast<SpriteIKTargetInfo*>(inEventData);
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("partId"), UINT2VAL(ik->partId));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("targetX"), NUM2VAL(ik->targetX));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("targetY"), NUM2VAL(ik->targetY));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("positionError"), NUM2VAL(ik->positionError));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("reason"), INT2VAL(ik->reason));
    }
    if(animateInfo->action==Sprite::action_RigPhysicsRecoveryComplete) {
        const auto* recovery=static_cast<SpriteRigPhysicsRecoveryInfo*>(inEventData);
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("id"), NUM2VAL(recovery->id));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("bone"), UINT2VAL(recovery->bone));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("wholeRig"), BOOL2VAL(recovery->wholeRig));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("includeDescendants"), BOOL2VAL(recovery->includeDescendants));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("mode"), INT2VAL(recovery->mode));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("bodyCount"), UINT2VAL(recovery->bodyCount));
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("disabled"), BOOL2VAL(recovery->disabled));
    }

    
    // Add additional null checks for script objects
    if (animateInfo->actingSprite->mSpriteScriptObj.IsEmpty()) {
		DEBUG_ONLY(
			std::cerr << "ScriptAnimationEventHandler: null sprite script object" << std::endl;
		)
        return false;
    }
    if (animateInfo->inLayer->mSpriteLayerScriptObj.IsEmpty()) {
		DEBUG_ONLY(
			std::cerr << "ScriptAnimationEventHandler: null layer script object" << std::endl;
		)
        return false;
    }
    
    obj1_ = v8::Local<v8::Object>::New(isolate, animateInfo->actingSprite->mSpriteScriptObj);
    obj2_ = v8::Local<v8::Object>::New(isolate, animateInfo->inLayer->mSpriteLayerScriptObj);
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("actingSprite"), obj1_);
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("inLayer"), obj2_);

    v8::Local<v8::Value> argv[1];
    argv[0] = v8::Local<v8::Value>::New(isolate, jsEvent);

    DEBUG_DUMP_SCRIPT_OBJECT(this->mIEventHandlerScriptObj, IEventHandler);

    v8::Local<v8::Value> resVal;
    v8::Local<v8::Function> func;
    v8::Local<v8::Object> obj_ = v8::Local<v8::Object>::New(isolate, mIEventHandlerScriptObj);
    if (!mScriptHandlerFunc.IsEmpty()) {
		func = v8::Local<v8::Function>::New(isolate, mScriptHandlerFunc);
    } else if (OBJECT_HAS_PROPERTY(obj_, STR2VAL("handleEvent"))) {
    	func = v8::Local<v8::Function>::Cast(obj_->Get(isolate->GetCurrentContext(), STR2VAL("handleEvent")).ToLocalChecked());
	} else {
	  DEBUG_ONLY(
		v8::String::Utf8Value objectNameStr(isolate, obj_->ToString(isolate->GetCurrentContext()).ToLocalChecked());
		std::cerr << "fatal: IEventHandler object " << *objectNameStr << " missing handleEvent() Function!!\n";
		exit(1);
	  )
		return false;
	}
    resVal = CALL_SCRIPT(func, obj_, 1, argv);

    if (try_catch.HasCaught()) {
		DEBUG_ONLY( OS::_DOUT( "Script Fatal Exception calling event Handler!!" ); )
		FatalException(try_catch);
		return false;
    }
	if (!resVal->IsBoolean()) {
	  %#ifdef DEBUG
		std::cerr << "result mismatch: return value from event handler Function must be a boolean ("
                << FUNCTION_GET_NAME(func) << " at " << FUNCTION_GET_FILE_AND_LINE(func) << ")\n";
		exit(1);
	  %#else
	    return false;
	  %#endif
	}
	return resVal->BooleanValue(isolate);
}

// ========================================================================================
//MARK: Script Touch Event Handler
// ========================================================================================

ScriptTouchEventHandler::ScriptTouchEventHandler() {
    mExpectedAction = 0;
}

ScriptTouchEventHandler::ScriptTouchEventHandler(FUNCTION_REF func, long expectedAction) {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();
	mScriptHandlerFunc.Reset(isolate, func);
	mExpectedAction = expectedAction;
}

bool ScriptTouchEventHandler::handleEvent(EventEmitter* emitter, long inEventType, void* inEventData) noexcept {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();

    // Only handle SpriteTouch events
    if (inEventType != pdg::eventType_SpriteTouch) {
        return false;
    }

    // Check if this is the specific touch type we're looking for
    SpriteTouchInfo* touchInfo = static_cast<SpriteTouchInfo*>(inEventData);
    if (touchInfo->touchType != mExpectedAction) {
        return false;
    }

    v8::TryCatch try_catch(isolate);

    v8::Local<v8::Object> jsEvent = v8::Object::New(isolate);
    v8::Local<v8::Object> obj1_, obj2_;

    // Set up the event object with the same properties as ScriptEventHandler
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("emitter"), v8::Local<v8::Object>::New(isolate, emitter->mEventEmitterScriptObj));
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("eventType"), INT2VAL(inEventType));
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("touchType"), INT2VAL(touchInfo->touchType));
    
    obj1_ = v8::Local<v8::Object>::New(isolate, touchInfo->touchedSprite->mSpriteScriptObj);
    obj2_ = v8::Local<v8::Object>::New(isolate, touchInfo->inLayer->mSpriteLayerScriptObj);
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("touchedSprite"), obj1_);
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("inLayer"), obj2_);

    %#ifndef PDG_NO_GUI
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("shift"), BOOL2VAL(touchInfo->shift));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("ctrl"), BOOL2VAL(touchInfo->ctrl));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("alt"), BOOL2VAL(touchInfo->alt));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("meta"), BOOL2VAL(touchInfo->meta));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("mousePos"), POINT2VAL(touchInfo->mousePos));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("leftButton"), BOOL2VAL(touchInfo->leftButton));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("rightButton"), BOOL2VAL(touchInfo->rightButton));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("buttonNumber"), UINT2VAL(touchInfo->buttonNumber));
            OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("deviceKind"), UINT2VAL(touchInfo->deviceKind));
            OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("contactId"), NUM2VAL(static_cast<double>(touchInfo->contactId)));
            OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("cancelled"), BOOL2VAL(touchInfo->cancelled));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("lastClickPos"), POINT2VAL(touchInfo->lastClickPos));
			OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("lastClickElapsed"), UINT2VAL(touchInfo->lastClickElapsed));
        auto* port=touchInfo->port;
        OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("port"), (port ? (port->mPortScriptObj.IsEmpty() ? PortWrap::NewFromCpp(isolate,port) : v8::Local<v8::Object>::New(isolate,port->mPortScriptObj)).As<v8::Value>() : v8::Null(isolate).As<v8::Value>()));
    auto* camera=touchInfo->camera;
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("camera"), (camera ? (camera->mCameraScriptObj.IsEmpty() ? CameraWrap::NewFromCpp(isolate,camera) : v8::Local<v8::Object>::New(isolate,camera->mCameraScriptObj)).As<v8::Value>() : v8::Null(isolate).As<v8::Value>()));
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("cameraPos"), POINT2VAL(touchInfo->cameraPos));
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("layerPos"), POINT2VAL(touchInfo->layerPos));
    %#endif

    v8::Local<v8::Value> argv[1];
    argv[0] = v8::Local<v8::Value>::New(isolate, jsEvent);

    DEBUG_DUMP_SCRIPT_OBJECT(this->mIEventHandlerScriptObj, IEventHandler);

    v8::Local<v8::Value> resVal;
    v8::Local<v8::Function> func;
    v8::Local<v8::Object> obj_ = v8::Local<v8::Object>::New(isolate, mIEventHandlerScriptObj);
    if (!mScriptHandlerFunc.IsEmpty()) {
		func = v8::Local<v8::Function>::New(isolate, mScriptHandlerFunc);
    } else if (OBJECT_HAS_PROPERTY(obj_, STR2VAL("handleEvent"))) {
    	func = v8::Local<v8::Function>::Cast(obj_->Get(isolate->GetCurrentContext(), STR2VAL("handleEvent")).ToLocalChecked());
	} else {
	  DEBUG_ONLY(
		v8::String::Utf8Value objectNameStr(isolate, obj_->ToString(isolate->GetCurrentContext()).ToLocalChecked());
		std::cerr << "fatal: IEventHandler object " << *objectNameStr << " missing handleEvent() Function!!\n";
		exit(1);
	  )
		return false;
	}
    resVal = CALL_SCRIPT(func, obj_, 1, argv);

    if (try_catch.HasCaught()) {
		DEBUG_ONLY( OS::_DOUT( "Script Fatal Exception calling event Handler!!" ); )
		FatalException(try_catch);
		return false;
    }
	if (!resVal->IsBoolean()) {
	  %#ifdef DEBUG
		std::cerr << "result mismatch: return value from event handler Function must be a boolean ("
                << FUNCTION_GET_NAME(func) << " at " << FUNCTION_GET_FILE_AND_LINE(func) << ")\n";
		exit(1);
	  %#else
	    return false;
	  %#endif
	}
	return resVal->BooleanValue(isolate);
}

// ========================================================================================
//MARK: Script Layer Event Handler
// ========================================================================================

ScriptLayerEventHandler::ScriptLayerEventHandler() {
    mExpectedAction = 0;
}

ScriptLayerEventHandler::ScriptLayerEventHandler(FUNCTION_REF func, long expectedAction) {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();
	mScriptHandlerFunc.Reset(isolate, func);
	mExpectedAction = expectedAction;
}

bool ScriptLayerEventHandler::handleEvent(EventEmitter* emitter, long inEventType, void* inEventData) noexcept {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();

    // Only handle SpriteLayer events
    if (inEventType != pdg::eventType_SpriteLayer) {
        return false;
    }

    // Check if this is the specific action we're looking for
    SpriteLayerInfo* layerInfo = static_cast<SpriteLayerInfo*>(inEventData);
    if (layerInfo->action != mExpectedAction) {
        return false;
    }

    v8::TryCatch try_catch(isolate);

    v8::Local<v8::Object> jsEvent = v8::Object::New(isolate);
    v8::Local<v8::Object> obj1_;

    // Set up the event object with the same properties as ScriptEventHandler
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("emitter"), v8::Local<v8::Object>::New(isolate, emitter->mEventEmitterScriptObj));
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("eventType"), INT2VAL(inEventType));
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("action"), INT2VAL(layerInfo->action));
    
    obj1_ = v8::Local<v8::Object>::New(isolate, layerInfo->actingLayer->mSpriteLayerScriptObj);
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("actingLayer"), obj1_);
    OBJECT_SET_PROPERTY_VALUE(jsEvent, STR2VAL("millisec"), UINT2VAL(layerInfo->millisec));

    v8::Local<v8::Value> argv[1];
    argv[0] = v8::Local<v8::Value>::New(isolate, jsEvent);

    DEBUG_DUMP_SCRIPT_OBJECT(this->mIEventHandlerScriptObj, IEventHandler);

    v8::Local<v8::Value> resVal;
    v8::Local<v8::Function> func;
    v8::Local<v8::Object> obj_ = v8::Local<v8::Object>::New(isolate, mIEventHandlerScriptObj);
    if (!mScriptHandlerFunc.IsEmpty()) {
		func = v8::Local<v8::Function>::New(isolate, mScriptHandlerFunc);
    } else if (OBJECT_HAS_PROPERTY(obj_, STR2VAL("handleEvent"))) {
    	func = v8::Local<v8::Function>::Cast(obj_->Get(isolate->GetCurrentContext(), STR2VAL("handleEvent")).ToLocalChecked());
	} else {
	  DEBUG_ONLY(
		v8::String::Utf8Value objectNameStr(isolate, obj_->ToString(isolate->GetCurrentContext()).ToLocalChecked());
		std::cerr << "fatal: IEventHandler object " << *objectNameStr << " missing handleEvent() Function!!\n";
		exit(1);
	  )
		return false;
	}
    resVal = CALL_SCRIPT(func, obj_, 1, argv);

    if (try_catch.HasCaught()) {
		DEBUG_ONLY( OS::_DOUT( "Script Fatal Exception calling event Handler!!" ); )
		FatalException(try_catch);
		return false;
    }
	if (!resVal->IsBoolean()) {
	  %#ifdef DEBUG
		std::cerr << "result mismatch: return value from event handler Function must be a boolean ("
                << FUNCTION_GET_NAME(func) << " at " << FUNCTION_GET_FILE_AND_LINE(func) << ")\n";
		exit(1);
	  %#else
	    return false;
	  %#endif
	}
	return resVal->BooleanValue(isolate);
}

// ========================================================================================
//MARK: Script Animation Helper
// ========================================================================================

ScriptAnimationHelper::ScriptAnimationHelper(FUNCTION_REF func) {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();
	mScriptAnimateFunc.Reset(isolate, func);
}

ScriptAnimationHelper::~ScriptAnimationHelper() { mScriptAnimateFunc.Reset(); }

void ScriptAnimationHelper::initializeScriptObject() {
    if (mScriptAnimateFunc.IsEmpty()) return;
    auto* isolate = v8::Isolate::GetCurrent();
    const auto wrapper = v8::Local<v8::Object>::New(isolate, mIAnimationHelperScriptObj);
    wrapper->DefineOwnProperty(isolate->GetCurrentContext(), STR2VAL("_pdgAnimationCallback"),
        v8::Local<v8::Function>::New(isolate, mScriptAnimateFunc),
        static_cast<v8::PropertyAttribute>(v8::ReadOnly | v8::DontEnum | v8::DontDelete)).Check();
    mScriptAnimateFunc.Reset();
}
void ScriptAnimationHelper::retainForAnimation() {
    addRef();
    if (mAnimationRetains++ == 0 && !mIAnimationHelperScriptObj.IsEmpty())
        mIAnimationHelperScriptObj.ClearWeak();
}
void ScriptAnimationHelper::releaseForAnimation() {
    if (--mAnimationRetains == 0 && !mIAnimationHelperScriptObj.IsEmpty())
        mIAnimationHelperScriptObj.SetWeak();
    release();
}

bool ScriptAnimationHelper::animate(AnimatedBase* what, double deltaSeconds) noexcept {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();

    v8::TryCatch try_catch(isolate);

    v8::Local<v8::Value> argv[2];
    if (what->mAnimatedScriptObj.IsEmpty()) {
        if (auto* particle = dynamic_cast<Particle*>(what)) ParticleWrap::NewFromCpp(isolate, particle);
        else if (auto* emission = dynamic_cast<ParticleEmitter*>(what)) ParticleEmitterWrap::NewFromCpp(isolate, emission);
        else if (auto* part = dynamic_cast<Part*>(what)) PartWrap::NewFromCpp(isolate, part);
        else if (auto* sprite = dynamic_cast<Sprite*>(what)) SpriteWrap::NewFromCpp(isolate, sprite);
        else if (auto* camera = dynamic_cast<Camera*>(what)) CameraWrap::NewFromCpp(isolate, camera);
        else AnimatedBaseWrap::NewFromCpp(isolate, what);
    }
    argv[0] = v8::Local<v8::Object>::New(isolate, what->mAnimatedScriptObj);
    argv[1] = v8::Local<v8::Value>::New(isolate, NUM2VAL(deltaSeconds));

    DEBUG_DUMP_SCRIPT_OBJECT(what->mAnimatedScriptObj, AnimatedBase);
    DEBUG_DUMP_SCRIPT_OBJECT(this->mIAnimationHelperScriptObj, IAnimationHelper);

    v8::Local<v8::Value> resVal;
    v8::Local<v8::Function> func;
    v8::Local<v8::Object> obj_ = v8::Local<v8::Object>::New(isolate, this->mIAnimationHelperScriptObj);
    if (OBJECT_HAS_PROPERTY(obj_, STR2VAL("_pdgAnimationCallback"))) {
        func = v8::Local<v8::Function>::Cast(obj_->Get(isolate->GetCurrentContext(), STR2VAL("_pdgAnimationCallback")).ToLocalChecked());
    } else if (OBJECT_HAS_PROPERTY(obj_, STR2VAL("animate"))) {
    	func = v8::Local<v8::Function>::Cast(obj_->Get(isolate->GetCurrentContext(), STR2VAL("animate")).ToLocalChecked());
	} else {
	  DEBUG_ONLY(
		v8::String::Utf8Value objectNameStr(isolate, obj_->ToString(isolate->GetCurrentContext()).ToLocalChecked());
		std::cerr << "fatal: IAnimationHelper object " << *objectNameStr << " missing animate() Function!!";
		exit(1);
	  )
		return false;
	}
    resVal = CALL_SCRIPT(func, obj_, 2, argv);

    if (try_catch.HasCaught()) {
		DEBUG_ONLY( OS::_DOUT( "Script Fatal Exception calling Animation Helper!!" ); )
		FatalException(try_catch);
		return false;
    }
	if (!resVal->IsBoolean()) {
	  %#ifdef DEBUG
		std::cerr << "result mismatch: return value from animate helper Function must be a boolean ("
                << FUNCTION_GET_NAME(func) << " at " << FUNCTION_GET_FILE_AND_LINE(func) << ")\n";
		exit(1);
	  %#else
	    return false;
	  %#endif
	}
	return resVal->BooleanValue(isolate);
}

// ========================================================================================
//MARK: Script Sprite Collide Helper
// ========================================================================================

%#ifndef PDG_NO_GUI
// ========================================================================================
//MARK: Script Sprite Draw Helper
// ========================================================================================

ScriptSpriteDrawHelper::ScriptSpriteDrawHelper(FUNCTION_REF func) {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();
	mScriptDrawFunc.Reset(isolate, func);
}

bool ScriptSpriteDrawHelper::draw(Sprite* sprite, Port* port) noexcept {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();
    v8::TryCatch try_catch(isolate);

    v8::Local<v8::Value> argv[2];
    argv[0] = v8::Local<v8::Object>::New(isolate, sprite->mSpriteScriptObj);
    argv[1] = v8::Local<v8::Object>::New(isolate, port->mPortScriptObj);

    DEBUG_DUMP_SCRIPT_OBJECT(sprite->mSpriteScriptObj, Sprite);
    DEBUG_DUMP_SCRIPT_OBJECT(port->mPortScriptObj, Port);
    DEBUG_DUMP_SCRIPT_OBJECT(this->mISpriteDrawHelperScriptObj, ISpriteDrawHelper);

    v8::Local<v8::Value> resVal;
    v8::Local<v8::Function> func;
    v8::Local<v8::Object> obj_ = v8::Local<v8::Object>::New(isolate, this->mISpriteDrawHelperScriptObj);
    if (!mScriptDrawFunc.IsEmpty()) {
		func = v8::Local<v8::Function>::New(isolate, mScriptDrawFunc);
    } else if (OBJECT_HAS_PROPERTY(obj_, STR2VAL("draw"))) {
    	func = v8::Local<v8::Function>::Cast(obj_->Get(isolate->GetCurrentContext(), STR2VAL("draw")).ToLocalChecked());
	} else {
	  DEBUG_ONLY(
		v8::String::Utf8Value objectNameStr(isolate, obj_->ToString(isolate->GetCurrentContext()).ToLocalChecked());
		std::cerr << "fatal: IDrawSpriteHelper object " << *objectNameStr << " missing draw() Function!!";
		exit(1);
	  )
		return false;
	}
    resVal = CALL_SCRIPT(func, obj_, 2, argv);

    if (try_catch.HasCaught()) {
		DEBUG_ONLY( OS::_DOUT( "Script Fatal Exception calling Sprite Draw Helper!!" ); )
		FatalException(try_catch);
		return false;
    }
// 	if (!resVal->IsBoolean()) {
// 	  %#ifdef DEBUG
// 		std::cerr << "result mismatch: return value from sprite draw helper Function must be a boolean ("
//                << FUNCTION_GET_NAME(func) << " at " << FUNCTION_GET_FILE_AND_LINE(func) << ")\n";
// 		exit(1);
// 	  %#else
// 	    return false;
// 	  %#endif
// 	}
	return resVal->BooleanValue(isolate);
}
%#endif // !PDG_NO_GUI

// ========================================================================================
//MARK: Utility Functions
// ========================================================================================


v8::Local<v8::Value> MakeUint8Array(const void* data, size_t size) {
    auto* isolate = v8::Isolate::GetCurrent();
    auto buffer = v8::ArrayBuffer::New(isolate, size);
    if (size) std::memcpy(buffer->Data(), data, size);
    return v8::Uint8Array::New(buffer, 0, size);
}

bool IsUint8Array(v8::Local<v8::Value> value) { return value->IsUint8Array(); }

// Borrow only for the synchronous native call; never retain this pointer.
bool GetUint8ArrayData(v8::Local<v8::Value> value, const uint8*& data, size_t& size) {
    if (!value->IsUint8Array()) return false;
    auto array = value.As<v8::Uint8Array>();
    auto buffer = array->Buffer();
    if (buffer->IsSharedArrayBuffer() || buffer->WasDetached()) return false;
    size = array->ByteLength();
    data = size ? static_cast<const uint8*>(buffer->Data()) + array->ByteOffset() : nullptr;
    return true;
}

// =========================  easing functions =============================

// Native easing slots include all ten script bridges; script registrations
// have their own count and must not treat those bridges as occupied callbacks.
static int sNumScriptEasings = 0;

float CallScriptEasingFunc(int which, double ut, float b, float c, double ud) {
	if (which < 0 || which >= sNumScriptEasings) {
	  %#ifdef DEBUG
		std::cerr << "logic error: attempting to call an unregistered easing function #"
		    << which << "(only "<< sNumScriptEasings <<" custom easings have been"
		    " registered via registerEasingFunction())\n";
		exit(1);
	  %#else
	  	return 0.0f; // don't do anything in release builds
	  %#endif
	}
    v8::Isolate* isolate = v8::Isolate::GetCurrent();
    v8::TryCatch try_catch(isolate);

    v8::Local<v8::Value> argv[4];
    argv[0] = v8::Local<v8::Value>::New(isolate, NUM2VAL(ut));
    argv[1] = v8::Local<v8::Value>::New(isolate, NUM2VAL(b));
    argv[2] = v8::Local<v8::Value>::New(isolate, NUM2VAL(c));
    argv[3] = v8::Local<v8::Value>::New(isolate, NUM2VAL(ud));
    v8::Local<v8::Function> easingfunc_ = v8::Local<v8::Function>::New(isolate, s_CustomScriptEasing[which]);

    v8::Local<v8::Value> resVal = CALL_SCRIPT(easingfunc_, isolate->GetCurrentContext()->Global(), 4, argv);

    if (try_catch.HasCaught()) {
		DEBUG_ONLY( OS::_DOUT( "Script Fatal Exception calling Easing Function!!" ); )
		FatalException(try_catch);
		return 0.0f;
    }
	if (!resVal->IsNumber()) {
		// TODO: call FatalError
	  %#ifdef DEBUG
		std::cerr << "result mismatch: return value from easing Function must be a Number ("
                << FUNCTION_GET_NAME(easingfunc_) << " at " 
                << FUNCTION_GET_FILE_AND_LINE(easingfunc_) << ")\n";
		exit(1);
	  %#else
	    return 0.0f;
	  %#endif
	}
	return resVal->NumberValue(isolate->GetCurrentContext()).FromMaybe(0.0);	
}

FUNCTION_IMPL(RegisterEasingFunction)
	METHOD_SIGNATURE("", [number int], 1, (function easingFunc)); 
    REQUIRE_ARG_COUNT(1);
	REQUIRE_FUNCTION_ARG(1, easingFunc);
    v8::Local<v8::Function> jsEasingFunc = v8::Local<v8::Function>::New(isolate, easingFunc);
    if (sNumScriptEasings >= MAX_CUSTOM_EASINGS) {
    	THROW_ERR("Can't register any more custom easing functions!!");
    } else {
    	s_CustomScriptEasing[sNumScriptEasings].Reset(isolate, jsEasingFunc);
		v8::String::Utf8Value funcNameStr(isolate, easingFunc->GetName()->ToString(isolate->GetCurrentContext()).ToLocalChecked());
		int funcId = NUM_BUILTIN_EASINGS + sNumScriptEasings;
		CallScriptEasingFunc(sNumScriptEasings++, 0, 0.0f, 0.0f, 1); // validate the registered callback
     	
     	v8::Local<v8::Object> bind_ = v8::Local<v8::Object>::New(isolate, s_BindingTarget);
     	OBJECT_SET_PROPERTY_VALUE(bind_, SYMBOL(*funcNameStr), INT2VAL(funcId));
		DEBUG_ONLY( OS::_DOUT( "Registered custom easing Function %d as constant name %s [%d]",
				sNumScriptEasings, *funcNameStr, funcId); )
        RETURN_INT32(funcId);
    }
	NO_RETURN;
END


FUNCTION_IMPL(DeleteAnimationScript)
    REQUIRE_ARG_COUNT(1);
    REQUIRE_STRING_ARG(1, name);
    try { const bool removed=AnimatedBase::deleteScript(name); RETURN_BOOL(removed); }
    catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
END

FUNCTION_IMPL(DefineAnimationScript)
    REQUIRE_ARG_COUNT(1);
    REQUIRE_STRING_ARG(1, name);
    try { auto* builder=&AnimatedBase::defineScript(name); RETURN_CPP_OBJECT(builder, AnimationScript); }
    catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
END

FUNCTION_IMPL(FinishedScriptSetup)
	scriptSetupCompleted();  // let the application do anything further it needs to
	NO_RETURN;
END


SCRIPT_DEBUG_ONLY(
static size_t sLastHeapUsed = 0;
static ms_time sIdleLastHeapReport = OS::getMilliseconds();
)

void initBindings(v8::Local<v8::Object> target);

void initBindings(v8::Local<v8::Object> target) {
    v8::Isolate* isolate = v8::Isolate::GetCurrent();
%#if defined(NDEBUG) && !defined(DEBUG)
    const char* buildConfiguration = "Release";
%#else
    const char* buildConfiguration = "Debug";
%#endif
    target->DefineOwnProperty(isolate->GetCurrentContext(),
        v8::String::NewFromUtf8Literal(isolate, "_buildConfiguration"),
        v8::String::NewFromUtf8(isolate, buildConfiguration).ToLocalChecked(),
        static_cast<v8::PropertyAttribute>(v8::ReadOnly | v8::DontDelete)).Check();

    
	// register all our customEasing functions with pdg C++
	easingFuncToId(customEasing0);
	easingFuncToId(customEasing1);
	easingFuncToId(customEasing2);
	easingFuncToId(customEasing3);
	easingFuncToId(customEasing4);
	easingFuncToId(customEasing5);
	easingFuncToId(customEasing6);
	easingFuncToId(customEasing7);
	easingFuncToId(customEasing8);
	easingFuncToId(customEasing9);

    // save our binding target for runtime bindings, such as easing functions
    s_BindingTarget.Reset(isolate, target);

	INIT_CLASS(MemBlock);
	INIT_CLASS(FileManager);
	INIT_CLASS(LogManager);
	INIT_CLASS(ConfigManager);
	INIT_CLASS(ResourceManager);
	INIT_CLASS(Serializer);
	INIT_CLASS(Deserializer);
	INIT_CLASS(ISerializable);
	INIT_CLASS(IEventHandler);
	INIT_CLASS(EventEmitter);
	INIT_CLASS(EventManager);
	INIT_CLASS(TimerManager);
	INIT_CLASS(IAnimationHelper);
	INIT_CLASS(AnimatedBase);
    INIT_CLASS(AnimationScript);
    INIT_CLASS(Troupe);
	INIT_CLASS(Part);
    INIT_CLASS(AnimationRig);
    INIT_CLASS(Bone);
    INIT_CLASS(CollisionQueryBuffer);
    INIT_CLASS(Scene);
    INIT_CLASS(LayerGroup);
    INIT_CLASS(Camera);
    INIT_CLASS(Particle);
    INIT_CLASS(ParticleEmitter);
    INIT_CLASS(PhysicsBody);
    INIT_CLASS(Collider);
    INIT_CLASS(Joint);
    INIT_CLASS(Gear);
    INIT_CLASS(IKController);
    INIT_CLASS(IKTarget);
  %#ifdef PDG_USE_CHIPMUNK_PHYSICS
	INIT_CLASS(cpArbiter);
	INIT_CLASS(cpConstraint);
	INIT_CLASS(cpSpace);
  %#endif // PDG_USE_CHIPMUNK_PHYSICS
  %#ifndef PDG_NO_GUI
	INIT_CLASS(ISpriteDrawHelper);
  %#endif // !PDG_NO_GUI
	INIT_CLASS(Sprite);
	INIT_CLASS(SpriteLayer);
	INIT_CLASS(TileLayer);
	INIT_CLASS(Image);
	INIT_CLASS(ImageStrip);
	INIT_CLASS(Spline);
	INIT_CLASS(Polygon);
	INIT_CLASS(Attributes);
    INIT_CLASS(AnimatedAttributesBase);
    INIT_CLASS(ElementController);
	INIT_CLASS(ElementRef);
	INIT_CLASS(Drawing);
    INIT_FUNCTION("_prepareMorph", PrepareMorph);
  %#ifndef PDG_NO_GUI
	INIT_CLASS(Font);
	INIT_CLASS(Port);
	INIT_CLASS(GraphicsManager);
  %#endif
  %#ifndef PDG_NO_SOUND
	INIT_CLASS(Sound);
    INIT_CLASS(SoundGroup);
    INIT_CLASS(SoundEmitter);
	INIT_CLASS(SoundManager);
  %#endif

	// methods of this module
	INIT_FUNCTION("_idle", Idle);
	INIT_FUNCTION("_run", Run);
	INIT_FUNCTION("_quit", Quit);
	INIT_FUNCTION("_isQuitting", IsQuitting);
	INIT_FUNCTION("_finishedScriptSetup", FinishedScriptSetup);

//    INIT_FUNCTION("rand", Rand);
//    INIT_FUNCTION("gameCriticalRandom", GameCriticalRandom);
    INIT_FUNCTION("rand", GameCriticalRandom);
    INIT_FUNCTION("srand", Srand);
    
	INIT_FUNCTION("setSerializationDebugMode", SetSerializationDebugMode);

    INIT_FUNCTION("registerEasingFunction", RegisterEasingFunction);
    INIT_FUNCTION("_defineAnimationScript", DefineAnimationScript);
    INIT_FUNCTION("_deleteAnimationScript", DeleteAnimationScript);
    
    INIT_FUNCTION("getFileManager", GetFileManager);
    INIT_FUNCTION("getLogManager", GetLogManager);
    INIT_FUNCTION("getConfigManager", GetConfigManager);
    INIT_FUNCTION("getResourceManager", GetResourceManager);
    INIT_FUNCTION("getEventManager", GetEventManager);
    INIT_FUNCTION("getTimerManager", GetTimerManager);
    INIT_FUNCTION("registerSerializableClass", RegisterSerializableClass);
    
  %#ifndef PDG_NO_GUI
	INIT_FUNCTION("getGraphicsManager", GetGraphicsManager);
  %#endif
  %#ifndef PDG_NO_SOUND
    INIT_FUNCTION("getSoundManager", GetSoundManager);
  %#endif

	INIT_FUNCTION("createSpriteLayer", CreateSpriteLayer);
  %#ifdef PDG_SPRITER_SUPPORT
	INIT_FUNCTION("createSpriteLayerFromSpriterFile", CreateSpriteLayerFromSpriterFile);
  %#endif
	INIT_FUNCTION("cleanupLayer", CleanupLayer);
	INIT_FUNCTION("createTileLayer", CreateTileLayer);
    INIT_FUNCTION("createHexLayer", CreateHexLayer);
	INIT_FUNCTION("createDrawing", CreateDrawing);
    INIT_FUNCTION("_createGear", CreateGear);
    INIT_FUNCTION("_solverFABRIK", SolveIKBuiltin);
    INIT_FUNCTION("_solverCCDIK", SolveCCDIKBuiltin);

	// Constants
    INIT_CONSTANT("all_events", all_events);
//	INIT_CONSTANT("eventType_Startup", eventType_Startup);
	INIT_CONSTANT("eventType_Shutdown", eventType_Shutdown);
	INIT_CONSTANT("eventType_QuitRequest", eventType_QuitRequest);
	INIT_CONSTANT("eventType_Timer", eventType_Timer);
	INIT_CONSTANT("eventType_KeyDown", eventType_KeyDown);
	INIT_CONSTANT("eventType_KeyUp", eventType_KeyUp);
	INIT_CONSTANT("eventType_KeyPress", eventType_KeyPress);
	INIT_CONSTANT("eventType_MouseDown", eventType_MouseDown);
	INIT_CONSTANT("eventType_MouseUp", eventType_MouseUp);
	INIT_CONSTANT("eventType_MouseMove", eventType_MouseMove);
	INIT_CONSTANT("eventType_MouseEnter", eventType_MouseEnter);
	INIT_CONSTANT("eventType_MouseLeave", eventType_MouseLeave);
	INIT_CONSTANT("eventType_PortResized", eventType_PortResized);
	INIT_CONSTANT("eventType_ScrollWheel", eventType_ScrollWheel);
	INIT_CONSTANT("eventType_SpriteTouch", eventType_SpriteTouch);
	INIT_CONSTANT("eventType_SpriteAnimate", eventType_SpriteAnimate);
	INIT_CONSTANT("eventType_SpriteTriggerEvent", eventType_SpriteTriggerEvent);
	INIT_CONSTANT("eventType_SpriteLayer", eventType_SpriteLayer);
	INIT_CONSTANT("eventType_SpriteCollide", eventType_SpriteCollide);
    INIT_CONSTANT("collisionShape_Polygon", collisionShape_Polygon);
    INIT_CONSTANT("collisionShape_ImageMask", collisionShape_ImageMask);
    INIT_CONSTANT("collisionShape_Capsule", collisionShape_Capsule);
    INIT_CONSTANT("colliderSource_Explicit", colliderSource_Explicit);
    INIT_CONSTANT("colliderSource_Frame", colliderSource_Frame);
    INIT_CONSTANT("colliderSource_Animation", colliderSource_Animation);
    INIT_CONSTANT("frameCollider_Bounds", frameCollider_Bounds);
    INIT_CONSTANT("frameCollider_AlphaMask", frameCollider_AlphaMask);
    INIT_CONSTANT("eventType_ZoomComplete", eventType_ZoomComplete);
    INIT_CONSTANT("camera_Crossfade", camera_Crossfade);
    INIT_CONSTANT("camera_WipeLeft", camera_WipeLeft);
    INIT_CONSTANT("camera_WipeRight", camera_WipeRight);
    INIT_CONSTANT("camera_WipeUp", camera_WipeUp);
    INIT_CONSTANT("camera_WipeDown", camera_WipeDown);
    INIT_CONSTANT("camera_LumaFade", camera_LumaFade);
    INIT_CONSTANT("camera_WhipLeft", camera_WhipLeft);
    INIT_CONSTANT("camera_WhipRight", camera_WhipRight);
    INIT_CONSTANT("camera_WhipUp", camera_WhipUp);
    INIT_CONSTANT("camera_WhipDown", camera_WhipDown);
    INIT_CONSTANT("matchSource", matchSource);
    INIT_CONSTANT("matchSourceAndSize", matchSourceAndSize);
    INIT_CONSTANT("matchTarget", matchTarget);
    INIT_CONSTANT("matchTargetAndSize", matchTargetAndSize);
    INIT_CONSTANT("eventType_ColliderContact", eventType_ColliderContact);
    INIT_CONSTANT("eventType_ParticleBreak", eventType_ParticleBreak);
	INIT_CONSTANT("eventType_SpriteBreak", eventType_SpriteBreak);
	INIT_CONSTANT("eventType_SoundEvent", eventType_SoundEvent);
	INIT_CONSTANT("eventType_PortDraw", eventType_PortDraw);

	INIT_CONSTANT("soundEvent_DonePlaying", soundEvent_DonePlaying);
  %#ifndef PDG_NO_SOUND
    INIT_CONSTANT("soundPause_Automatic",soundPause_Automatic);
    INIT_CONSTANT("soundPause_ContinuePlayback",soundPause_ContinuePlayback);
    INIT_CONSTANT("soundPause_WithScene",soundPause_WithScene);
    INIT_CONSTANT("soundState_Stopped",soundState_Stopped);
    INIT_CONSTANT("soundState_Starting",soundState_Starting);
    INIT_CONSTANT("soundState_Playing",soundState_Playing);
    INIT_CONSTANT("soundState_Paused",soundState_Paused);
    INIT_CONSTANT("soundState_Failed",soundState_Failed);
    INIT_CONSTANT("soundSpatial_Screen",soundSpatial_Screen);
    INIT_CONSTANT("soundSpatial_World",soundSpatial_World);
    INIT_CONSTANT("soundClock_Real",soundClock_Real);
    INIT_CONSTANT("soundClock_Scene",soundClock_Scene);
    INIT_CONSTANT("soundClock_Manual",soundClock_Manual);
  %#endif // !PDG_NO_SOUND
	INIT_CONSTANT("soundEvent_Looping", soundEvent_Looping);
	INIT_CONSTANT("soundEvent_FailedToPlay", soundEvent_FailedToPlay);

    INIT_CONSTANT("key_Break", key_Break); 
	INIT_CONSTANT("key_Home", key_Home);
	INIT_CONSTANT("key_End", key_End);
    INIT_CONSTANT("key_Clear", key_Clear);
    INIT_CONSTANT("key_Help", key_Help);
    INIT_CONSTANT("key_Pause", key_Pause);
    INIT_CONSTANT("key_Mute", key_Mute);
    INIT_CONSTANT("key_Backspace", key_Backspace);
    INIT_CONSTANT("key_Delete", key_Delete);
    INIT_CONSTANT("key_Tab", key_Tab);
    INIT_CONSTANT("key_PageUp", key_PageUp);
    INIT_CONSTANT("key_PageDown", key_PageDown);
    INIT_CONSTANT("key_Return", key_Return);
    INIT_CONSTANT("key_Enter", key_Enter);
    INIT_CONSTANT("key_F1", key_F1);
    INIT_CONSTANT("key_F2", key_F2);
    INIT_CONSTANT("key_F3", key_F3);
    INIT_CONSTANT("key_F4", key_F4);
    INIT_CONSTANT("key_F5", key_F5);
    INIT_CONSTANT("key_F6", key_F6);
    INIT_CONSTANT("key_F7", key_F7);
    INIT_CONSTANT("key_F8", key_F8);
    INIT_CONSTANT("key_F9", key_F9);
    INIT_CONSTANT("key_F10", key_F10);
    INIT_CONSTANT("key_F11", key_F11);
    INIT_CONSTANT("key_F12", key_F12);
    INIT_CONSTANT("key_FirstF", key_FirstF);
    INIT_CONSTANT("key_LastF", key_LastF);
    INIT_CONSTANT("key_Insert", key_Insert);
    INIT_CONSTANT("key_Escape", key_Escape);
    INIT_CONSTANT("key_LeftArrow", key_LeftArrow);
    INIT_CONSTANT("key_RightArrow", key_RightArrow);
    INIT_CONSTANT("key_UpArrow", key_UpArrow);
    INIT_CONSTANT("key_DownArrow", key_DownArrow);
    INIT_CONSTANT("key_FirstPrintable", key_FirstPrintable);
    
    // Platform-specific raw keycodes for modifier keys
    INIT_CONSTANT("keyCode_LeftShift", keyCode_LeftShift);
    INIT_CONSTANT("keyCode_RightShift", keyCode_RightShift);
    INIT_CONSTANT("keyCode_LeftControl", keyCode_LeftControl);
    INIT_CONSTANT("keyCode_RightControl", keyCode_RightControl);
    INIT_CONSTANT("keyCode_LeftAlt", keyCode_LeftAlt);
    INIT_CONSTANT("keyCode_RightAlt", keyCode_RightAlt);
    INIT_CONSTANT("keyCode_LeftMeta", keyCode_LeftMeta);
    INIT_CONSTANT("keyCode_RightMeta", keyCode_RightMeta);
    INIT_CONSTANT("keyCode_Shift", keyCode_Shift);
    INIT_CONSTANT("keyCode_Control", keyCode_Control);
    INIT_CONSTANT("keyCode_Alt", keyCode_Alt);
    INIT_CONSTANT("keyCode_Meta", keyCode_Meta);
    
    INIT_CONSTANT("screenPos_Normal", screenPos_Normal);
    INIT_CONSTANT("screenPos_Rotated180", screenPos_Rotated180);
    INIT_CONSTANT("screenPos_Rotated90Clockwise", screenPos_Rotated90Clockwise);
    INIT_CONSTANT("screenPos_Rotated90CounterClockwise", screenPos_Rotated90CounterClockwise);
    INIT_CONSTANT("screenPos_FaceUp", screenPos_FaceUp);
    INIT_CONSTANT("screenPos_FaceDown", screenPos_FaceDown);
    
    // Attributes stores text styles even in headless builds.
    INIT_CONSTANT("textStyle_Plain", textStyle_Plain);
	INIT_CONSTANT("textStyle_Bold", textStyle_Bold);
	INIT_CONSTANT("textStyle_Italic", textStyle_Italic);
	INIT_CONSTANT("textStyle_Underline", textStyle_Underline);
	INIT_CONSTANT("textStyle_Centered", textStyle_Centered);
	INIT_CONSTANT("textStyle_LeftJustified", textStyle_LeftJustified);
	INIT_CONSTANT("textStyle_RightJustified", textStyle_RightJustified);

	INIT_CONSTANT("lineStyle_Auto", lineStyle_Auto);
	INIT_CONSTANT("lineStyle_None", lineStyle_None);
	INIT_CONSTANT("lineStyle_Solid", lineStyle_Solid);
	INIT_CONSTANT("lineStyle_Dashed", lineStyle_Dashed);
	INIT_CONSTANT("lineStyle_Dotted", lineStyle_Dotted);
	INIT_CONSTANT("lineStyle_DashDot", lineStyle_DashDot);
	INIT_CONSTANT("lineStyle_DashDotDot", lineStyle_DashDotDot);

	INIT_CONSTANT("blendMode_Normal", blendMode_Normal);
	INIT_CONSTANT("blendMode_Additive", blendMode_Additive);
	INIT_CONSTANT("blendMode_Multiply", blendMode_Multiply);
	INIT_CONSTANT("blendMode_Screen", blendMode_Screen);
	INIT_CONSTANT("blendMode_Darken", blendMode_Darken);
	INIT_CONSTANT("blendMode_Lighten", blendMode_Lighten);

	INIT_CONSTANT("type_Line", type_Line);
	INIT_CONSTANT("type_Spline", type_Spline);
	INIT_CONSTANT("type_Arc", type_Arc);
	INIT_CONSTANT("type_Rect", type_Rect);
	INIT_CONSTANT("type_Quad", type_Quad);
	INIT_CONSTANT("type_Polygon", type_Polygon);
	INIT_CONSTANT("type_Ellipse", type_Ellipse);
	INIT_CONSTANT("type_Image", type_Image);
	INIT_CONSTANT("type_ImageStrip", type_ImageStrip);
	INIT_CONSTANT("type_Drawing", type_Drawing);
	INIT_CONSTANT("type_Text", type_Text);
    INIT_CONSTANT("type_SoundEmitter", type_SoundEmitter);

	INIT_CONSTANT("gradientType_None", gradientType_None);
	INIT_CONSTANT("gradientType_Linear", gradientType_Linear);
	INIT_CONSTANT("gradientType_Radial", gradientType_Radial);

	INIT_CONSTANT("fit_None", fit_None);
   	INIT_CONSTANT("fit_Fill", fit_Fill);
    INIT_CONSTANT("fit_Height", fit_Height);
    INIT_CONSTANT("fit_Width", fit_Width);
    INIT_CONSTANT("fit_Inside", fit_Inside);
    INIT_CONSTANT("fit_Overflow", fit_Overflow);
    INIT_CONSTANT("fit_FillKeepProportions", fit_Overflow);
    INIT_CONSTANT("fit_Clipped", fit_Clipped);
    INIT_CONSTANT("fit_TileX", fit_TileX);
    INIT_CONSTANT("fit_TileY", fit_TileY);
    INIT_CONSTANT("fit_Tile", fit_Tile);

    INIT_CONSTANT("init_CreateUniqueNewFile", LogManager::init_CreateUniqueNewFile);
    INIT_CONSTANT("init_OverwriteExisting", LogManager::init_OverwriteExisting);
    INIT_CONSTANT("init_AppendToExisting", LogManager::init_AppendToExisting);
    INIT_CONSTANT("init_StdOut", LogManager::init_StdOut);
    INIT_CONSTANT("init_StdErr", LogManager::init_StdErr);

	INIT_UINT_CONSTANT("partId_None", partId_None);
    INIT_UINT_CONSTANT("boneId_None", boneId_None);
    INIT_UINT_CONSTANT("physicsBody_None", physicsBody_None);
    INIT_UINT_CONSTANT("physicsBody_Dynamic", physicsBody_Dynamic);
    INIT_UINT_CONSTANT("physicsBody_Kinematic", physicsBody_Kinematic);
    INIT_UINT_CONSTANT("physicsBody_Static", physicsBody_Static);
    INIT_UINT_CONSTANT("physicsSolver_None", physicsSolver_None);
    INIT_UINT_CONSTANT("physicsSolver_Basic", physicsSolver_Basic);
    INIT_UINT_CONSTANT("physicsSolver_Chipmunk", physicsSolver_Chipmunk);
    // Bootstrap-only capability: the JavaScript facade removes it after setup.
    target->DefineOwnProperty(isolate->GetCurrentContext(), _V8_STR("_chipmunkIncluded"), UINT2VAL(chipmunkIncluded), v8::ReadOnly).ToChecked();
    INIT_UINT_CONSTANT("physicsForce_None", physicsForce_None);
    INIT_UINT_CONSTANT("collisionShape_None", collisionShape_None);
    INIT_UINT_CONSTANT("collisionShape_Circle", collisionShape_Circle);
    INIT_UINT_CONSTANT("collisionShape_Convex", collisionShape_Convex);
    INIT_UINT_CONSTANT("collision_Begin", collision_Begin);
    INIT_UINT_CONSTANT("collision_Stay", collision_Stay);
    INIT_UINT_CONSTANT("collision_End", collision_End);
    INIT_UINT_CONSTANT("constraint_Pin", constraint_Pin);
    INIT_UINT_CONSTANT("constraint_Slide", constraint_Slide);
    INIT_UINT_CONSTANT("constraint_Pivot", constraint_Pivot);
    INIT_UINT_CONSTANT("constraint_Groove", constraint_Groove);
    INIT_UINT_CONSTANT("constraint_Spring", constraint_Spring);
    INIT_UINT_CONSTANT("constraint_RotarySpring", constraint_RotarySpring);
    INIT_UINT_CONSTANT("constraint_RotaryLimit", constraint_RotaryLimit);
    INIT_UINT_CONSTANT("constraint_Ratchet", constraint_Ratchet);
    INIT_UINT_CONSTANT("constraint_Gear", constraint_Gear);
    INIT_UINT_CONSTANT("constraint_Motor", constraint_Motor);


    INIT_CONSTANT("partSpace_Local", partSpace_Local);
    INIT_CONSTANT("partSpace_Sprite", partSpace_Sprite);
    INIT_CONSTANT("partSpace_World", partSpace_World);
    INIT_CONSTANT("partPlacement_Snap", partPlacement_Snap);
    INIT_CONSTANT("partPlacement_PreserveWorld", partPlacement_PreserveWorld);
    INIT_CONSTANT("rotationDirection_AsSpecified", rotationDirection_AsSpecified);
	INIT_CONSTANT("rotationDirection_Shortest", rotationDirection_Shortest);
	INIT_CONSTANT("rotationDirection_Clockwise", rotationDirection_Clockwise);
	INIT_CONSTANT("rotationDirection_CounterClockwise", rotationDirection_CounterClockwise);
		
	INIT_CONSTANT("animate_StartToEnd", Sprite::animate_StartToEnd);
	INIT_CONSTANT("animate_EndToStart", Sprite::animate_EndToStart);
	INIT_CONSTANT("animate_Unidirectional", Sprite::animate_Unidirectional);
	INIT_CONSTANT("animate_Bidirectional", Sprite::animate_Bidirectional);
	INIT_CONSTANT("animate_NoLooping", Sprite::animate_NoLooping);
	INIT_CONSTANT("animate_Looping", Sprite::animate_Looping);
		
	INIT_CONSTANT("start_FromFirstFrame", Sprite::start_FromFirstFrame);
	INIT_CONSTANT("start_FromLastFrame", Sprite::start_FromLastFrame);
		
	INIT_CONSTANT("all_Frames", Sprite::all_Frames);

	INIT_CONSTANT("action_CollideSprite", Sprite::action_CollideSprite);
	INIT_CONSTANT("action_CollideWall", Sprite::action_CollideWall);
	INIT_CONSTANT("action_Offscreen", Sprite::action_Offscreen);
	INIT_CONSTANT("action_Onscreen", Sprite::action_Onscreen);
	INIT_CONSTANT("action_ExitLayer", Sprite::action_ExitLayer);
	INIT_CONSTANT("action_AnimationLoop", Sprite::action_AnimationLoop);
	INIT_CONSTANT("action_AnimationEnd", Sprite::action_AnimationEnd);
	INIT_CONSTANT("action_FadeComplete", Sprite::action_FadeComplete);
	INIT_CONSTANT("action_FadeInComplete", Sprite::action_FadeInComplete);
	INIT_CONSTANT("action_FadeOutComplete", Sprite::action_FadeOutComplete);
	INIT_CONSTANT("action_JointBreak", Sprite::action_JointBreak);
    INIT_CONSTANT("action_BodyBreak", Sprite::action_BodyBreak);
    INIT_CONSTANT("physicsBreak_Force", physicsBreak_Force);
    INIT_CONSTANT("physicsBreak_AngularSpeed", physicsBreak_AngularSpeed);
	INIT_CONSTANT("action_AnimationBlendComplete", Sprite::action_AnimationBlendComplete);
    INIT_CONSTANT("action_RigPhysicsRecoveryComplete", Sprite::action_RigPhysicsRecoveryComplete);
    INIT_CONSTANT("action_IKTargetReached", Sprite::action_IKTargetReached);
    INIT_CONSTANT("action_IKTargetObstructed", Sprite::action_IKTargetObstructed);
        INIT_CONSTANT("rigPhysics_Kinematic", rigPhysics_Kinematic);
    INIT_CONSTANT("rigPhysics_Dynamic", rigPhysics_Dynamic);
    INIT_CONSTANT("rigPhysics_Driven", rigPhysics_Driven);
    INIT_CONSTANT("rigPhysics_Mixed", rigPhysics_Mixed);
	
	INIT_CONSTANT("touch_MouseEnter", Sprite::touch_MouseEnter);
	INIT_CONSTANT("touch_MouseLeave", Sprite::touch_MouseLeave);
	INIT_CONSTANT("touch_MouseDown", Sprite::touch_MouseDown);
	INIT_CONSTANT("touch_MouseUp", Sprite::touch_MouseUp);
	INIT_CONSTANT("touch_MouseClick", Sprite::touch_MouseClick);
    INIT_CONSTANT("touch_MouseMove", Sprite::touch_MouseMove);

	INIT_CONSTANT("collide_None", Sprite::collide_None);
	INIT_CONSTANT("collide_Point", Sprite::collide_Point);
	INIT_CONSTANT("collide_BoundingBox", Sprite::collide_BoundingBox);
	INIT_CONSTANT("collide_CollisionRadius", Sprite::collide_CollisionRadius);
	INIT_CONSTANT("collide_AlphaChannel", Sprite::collide_AlphaChannel);
	INIT_CONSTANT("collide_SpriterCollisionBox", Sprite::collide_SpriterCollisionBox);
	INIT_CONSTANT("collide_Last", Sprite::collide_Last);

	INIT_CONSTANT("animationSpace_Local", animationSpace_Local);
	INIT_CONSTANT("animationSpace_Rig", animationSpace_Rig);
	INIT_CONSTANT("animationSpace_World", animationSpace_World);
	INIT_CONSTANT("animationDebug_None", animationDebug_None);
	INIT_CONSTANT("animationDebug_Bones", animationDebug_Bones);
	INIT_CONSTANT("animationDebug_Sockets", animationDebug_Sockets);
	INIT_CONSTANT("animationDebug_Boxes", animationDebug_Boxes);
	INIT_CONSTANT("animationDebug_All", animationDebug_All);
	INIT_CONSTANT("rigObject_Image", rigObject_Image);
	INIT_CONSTANT("rigObject_Point", rigObject_Point);
	INIT_CONSTANT("rigObject_Box", rigObject_Box);
	INIT_CONSTANT("animationVariable_Float", animationVariable_Float);
	INIT_CONSTANT("animationVariable_Int", animationVariable_Int);
	INIT_CONSTANT("animationVariable_String", animationVariable_String);
	INIT_CONSTANT("animationStage_PreConstraint", animationStage_PreConstraint);
	INIT_CONSTANT("animationStage_Constraint", animationStage_Constraint);
	INIT_CONSTANT("animationStage_PostConstraint", animationStage_PostConstraint);
	INIT_CONSTANT("animationSource_Clip", animationSource_Clip);
	INIT_CONSTANT("animationSource_Reference", animationSource_Reference);
	INIT_CONSTANT("animationSource_Procedural", animationSource_Procedural);
	INIT_CONSTANT("rigBody_Dynamic", rigBody_Dynamic);
	INIT_CONSTANT("rigBody_Kinematic", rigBody_Kinematic);
	INIT_CONSTANT("rigRoot_Fixed", rigRoot_Fixed);
	INIT_CONSTANT("rigRoot_Follow", rigRoot_Follow);
	INIT_CONSTANT("animationDraw_BeforeAll", animationDraw_BeforeAll);
	INIT_CONSTANT("animationDraw_AfterAll", animationDraw_AfterAll);
	INIT_CONSTANT("animationDraw_BeforeSlot", animationDraw_BeforeSlot);
	INIT_CONSTANT("animationDraw_AfterSlot", animationDraw_AfterSlot);
	INIT_CONSTANT("animationDraw_ReplaceSlot", animationDraw_ReplaceSlot);
	INIT_CONSTANT("animationStroke_PortPixels", animationStroke_PortPixels);
	INIT_CONSTANT("animationStroke_Local", animationStroke_Local);
	INIT_CONSTANT("animationIK_NoStretch", animationIK_NoStretch);
	INIT_CONSTANT("animationIK_Stretch", animationIK_Stretch);

	INIT_CONSTANT("action_ErasePort", SpriteLayer::action_ErasePort);
	INIT_CONSTANT("action_PreDrawLayer", SpriteLayer::action_PreDrawLayer);
	INIT_CONSTANT("action_PostDrawLayer", SpriteLayer::action_PostDrawLayer);
	INIT_CONSTANT("action_DrawPortComplete", SpriteLayer::action_DrawPortComplete);
	INIT_CONSTANT("action_AnimationStart", SpriteLayer::action_AnimationStart);
	INIT_CONSTANT("action_PreAnimateLayer", SpriteLayer::action_PreAnimateLayer);
	INIT_CONSTANT("action_PostAnimateLayer", SpriteLayer::action_PostAnimateLayer);
	INIT_CONSTANT("action_AnimationComplete", SpriteLayer::action_AnimationComplete);
	INIT_CONSTANT("action_LayerFadeInComplete", SpriteLayer::action_FadeInComplete);
	INIT_CONSTANT("action_LayerFadeOutComplete", SpriteLayer::action_FadeOutComplete);

	INIT_CONSTANT("facing_North", TileLayer::facing_North);
	INIT_CONSTANT("facing_East", TileLayer::facing_East);
	INIT_CONSTANT("facing_South", TileLayer::facing_South);
	INIT_CONSTANT("facing_West", TileLayer::facing_West);
	INIT_CONSTANT("facing_Ignore", TileLayer::facing_Ignore);
	INIT_CONSTANT("flipped_None", TileLayer::flipped_None);
	INIT_CONSTANT("flipped_Horizontal", TileLayer::flipped_Horizontal);
	INIT_CONSTANT("flipped_Vertical", TileLayer::flipped_Vertical);
	INIT_CONSTANT("flipped_Both", TileLayer::flipped_Both);
	INIT_CONSTANT("flipped_Ignore", TileLayer::flipped_Ignore);

	INIT_BOOL_CONSTANT("timer_OneShot", timer_OneShot);
	INIT_BOOL_CONSTANT("timer_Repeating", timer_Repeating);
	INIT_CONSTANT("timer_Never", timer_Never);

	// setup easing list, leave out custom easings since
	// we will register those constants when the easing function is
	// defined
	INIT_CONSTANT("linearTween", EasingFuncRef::linearTween);
	INIT_CONSTANT("easeInQuad", EasingFuncRef::easeInQuad);
	INIT_CONSTANT("easeOutQuad", EasingFuncRef::easeOutQuad);
	INIT_CONSTANT("easeInOutQuad", EasingFuncRef::easeInOutQuad);
	INIT_CONSTANT("easeInCubic", EasingFuncRef::easeInCubic);
	INIT_CONSTANT("easeOutCubic", EasingFuncRef::easeOutCubic);
	INIT_CONSTANT("easeInOutCubic", EasingFuncRef::easeInOutCubic);
	INIT_CONSTANT("easeInQuart", EasingFuncRef::easeInQuart);
	INIT_CONSTANT("easeOutQuart", EasingFuncRef::easeOutQuart);
	INIT_CONSTANT("easeInOutCubic", EasingFuncRef::easeInOutCubic);
	INIT_CONSTANT("easeInQuint", EasingFuncRef::easeInQuint);
	INIT_CONSTANT("easeOutQuint", EasingFuncRef::easeOutQuint);
	INIT_CONSTANT("easeInOutQuint", EasingFuncRef::easeInOutQuint);
	INIT_CONSTANT("easeInSine", EasingFuncRef::easeInSine);
	INIT_CONSTANT("easeOutSine", EasingFuncRef::easeOutSine);
	INIT_CONSTANT("easeInOutSine", EasingFuncRef::easeInOutSine);
	INIT_CONSTANT("easeInExpo", EasingFuncRef::easeInExpo);
	INIT_CONSTANT("easeOutExpo", EasingFuncRef::easeOutExpo);
	INIT_CONSTANT("easeInOutExpo", EasingFuncRef::easeInOutExpo);
	INIT_CONSTANT("easeInCirc", EasingFuncRef::easeInCirc);
	INIT_CONSTANT("easeOutCirc", EasingFuncRef::easeOutCirc);
	INIT_CONSTANT("easeInOutCirc", EasingFuncRef::easeInOutCirc);
	INIT_CONSTANT("easeInBounce", EasingFuncRef::easeInBounce);
	INIT_CONSTANT("easeOutBounce", EasingFuncRef::easeOutBounce);
	INIT_CONSTANT("easeInOutBounce", EasingFuncRef::easeInOutBounce);
	INIT_CONSTANT("easeInBack", EasingFuncRef::easeInBack);
	INIT_CONSTANT("easeOutBack", EasingFuncRef::easeOutBack);
	INIT_CONSTANT("easeInOutBack", EasingFuncRef::easeInOutBack);

	INIT_CONSTANT("ser_Positions", ser_Positions);
	INIT_CONSTANT("ser_ZOrder", ser_ZOrder);
	INIT_CONSTANT("ser_Sizes", ser_Sizes);
	INIT_CONSTANT("ser_Animations", ser_Animations);
	INIT_CONSTANT("ser_Motion", ser_Motion);
	INIT_CONSTANT("ser_Forces", ser_Forces);
	INIT_CONSTANT("ser_Physics", ser_Physics);
	INIT_CONSTANT("ser_LayerDraw", ser_LayerDraw);
	INIT_CONSTANT("ser_ImageRefs", ser_ImageRefs);
	INIT_CONSTANT("ser_SCMLRefs", ser_SCMLRefs);
	INIT_CONSTANT("ser_HelperRefs", ser_HelperRefs);
	INIT_CONSTANT("ser_HelperObjs", ser_HelperObjs);
	INIT_CONSTANT("ser_InitialData", ser_InitialData);
	INIT_CONSTANT("ser_Micro", ser_Micro);
	INIT_CONSTANT("ser_Update", ser_Update);
	INIT_CONSTANT("ser_Full", ser_Full);
    INIT_CONSTANT("serialization_Complete", serialization_Complete);
    INIT_CONSTANT("serialization_ExternalReferences", serialization_ExternalReferences);

	INIT_CONSTANT("spline_Hermite", 1);
	INIT_CONSTANT("spline_Cardinal", 2);
	INIT_CONSTANT("spline_UniformB", 3);
	INIT_CONSTANT("spline_CubicBezier", 4);
	INIT_CONSTANT("spline_TCB", 5);
	INIT_CONSTANT("spline_NaturalCubic", 6);

%#ifdef PDG_USE_CHIPMUNK_PHYSICS
	INIT_CLASS(cpArbiter);
	INIT_CLASS(cpConstraint);
	INIT_CLASS(cpSpace);
%#endif
}


void CreateSingletons() {
 	// this creation order matches the behavior of the native pdg framework app
    v8::Isolate* isolate = v8::Isolate::GetCurrent();
	FileManagerWrap::GetScriptSingletonInstance(isolate);  // there is now C++ singleton, only JavaScript

	LogManagerWrap::getSingletonInstance();
	ConfigManagerWrap::getSingletonInstance();
	ResourceManagerWrap::getSingletonInstance();
	EventManagerWrap::getSingletonInstance();
	TimerManagerWrap::getSingletonInstance();
  %#ifndef PDG_NO_GUI
	GraphicsManagerWrap::getSingletonInstance();
  %#endif
  %#ifndef PDG_NO_SOUND
	SoundManagerWrap::getSingletonInstance();
  %#endif
  %#ifndef PDG_NO_NETWORK
	NetworkManager::getSingletonInstance();
  %#endif
}

} // end pdg namespace

// this is called from pdg::main_run()
extern "C" void pdg_LibContainerDoIdle() {
	
	// give V8 some time to garbage collect
	v8::Isolate* isolate = v8::Isolate::GetCurrent();
	v8::Platform* platform = pdg::v8_GetPlatform();
	if (platform && platform->IdleTasksEnabled(isolate)) {
		v8::platform::RunIdleTasks(platform, isolate, 0.01);  // only give it 1/100th of a second
	}

	// report heap
	SCRIPT_DEBUG_ONLY(
	if ((sIdleLastHeapReport + 1000) < OS::getMilliseconds()) {
		v8::HeapStatistics hs;
		v8::V8::GetHeapStatistics(&hs);
		long deltaUsed = hs.used_heap_size() - sLastHeapUsed;
		sLastHeapUsed = hs.used_heap_size();
		if (deltaUsed != 0) {
			std::cout << "heap: delta ["<<deltaUsed<<"] used ["<<sLastHeapUsed<<"] total ["<<hs.total_heap_size()
				<<"] executable ["<<hs.total_heap_size_executable()
				<<"]  limit ["<<hs.heap_size_limit()<<"]\n";
			sIdleLastHeapReport = OS::getMilliseconds();
		}
	}
	)
}

/* @pdg-member
{
  "name": "IEventHandler.IEventHandler",
  "type": "constructor",
  "params": [
    {
      "name": "callback",
      "type": "function NativeEventCallback"
    }
  ],
  "returns": "object IEventHandler",
  "brief": "Wrap a synchronous event callback returning a boolean."
}
*/

/* @pdg-member
{
  "name": "IAnimationHelper.IAnimationHelper",
  "type": "constructor",
  "params": [
    {
      "name": "callback",
      "type": "function AnimationHelperCallback"
    }
  ],
  "returns": "object IAnimationHelper",
  "brief": "Wrap an animation helper callback."
}
*/

/* @pdg-member
{
  "name": "ISpriteDrawHelper.ISpriteDrawHelper",
  "type": "constructor",
  "params": [
    {
      "name": "callback",
      "type": "function SpriteDrawCallback"
    }
  ],
  "returns": "object ISpriteDrawHelper",
  "brief": "Wrap a sprite drawing callback."
}
*/

/* @pdg-member
{
  "name": "ISerializable.ISerializable",
  "type": "constructor",
  "params": [
    {
      "name": "getSerializedSize",
      "type": "function SerializedSizeCallback"
    },
    {
      "name": "serialize",
      "type": "function SerializeCallback"
    },
    {
      "name": "deserialize",
      "type": "function DeserializeCallback"
    },
    {
      "name": "getMyClassTag",
      "type": "function ClassTagCallback"
    }
  ],
  "returns": "object ISerializable",
  "brief": "Wrap serialization callbacks."
}
*/

/* @pdg-schema
{
  "name": "Event",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "EventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "Event"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "StartupEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "startupReason": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "StartupEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "StartupEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "ShutdownEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "exitReason": {
        "type": "number"
      },
      "exitCode": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "ShutdownEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "ShutdownEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "TimerEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "id": {
        "type": "number"
      },
      "millisec": {
        "type": "number"
      },
      "msElapsed": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "TimerEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "TimerEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "KeyEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "keyCode": {
        "type": "number"
      },
      "physicalCode": {
        "type": "string"
      },
      "displayLabel": {
        "type": "string"
      },
      "modifiers": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "KeyEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "KeyEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "KeyPressEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "shift": {
        "type": "boolean"
      },
      "ctrl": {
        "type": "boolean"
      },
      "alt": {
        "type": "boolean"
      },
      "meta": {
        "type": "boolean"
      },
      "unicode": {
        "type": "number"
      },
      "isRepeating": {
        "type": "boolean"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "KeyPressEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "KeyPressEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "MouseEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "shift": {
        "type": "boolean"
      },
      "ctrl": {
        "type": "boolean"
      },
      "alt": {
        "type": "boolean"
      },
      "meta": {
        "type": "boolean"
      },
      "mousePos": {
        "type": "object Point"
      },
      "lastClickPos": {
        "type": "object Point"
      },
      "leftButton": {
        "type": "boolean"
      },
      "rightButton": {
        "type": "boolean"
      },
      "buttonNumber": {
        "type": "number"
      },
      "lastClickElapsed": {
        "type": "number"
      },
      "deviceKind": {
        "type": "number"
      },
      "contactId": {
        "type": "number"
      },
      "cancelled": {
        "type": "boolean"
      },
      "camera": {
        "type": "object Camera",
        "nullable": true
      },
      "cameraPos": {
        "type": "object Point"
      },
      "port": {
        "type": "object Port",
        "nullable": true
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "MouseEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "MouseEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "ScrollWheelEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "shift": {
        "type": "boolean"
      },
      "ctrl": {
        "type": "boolean"
      },
      "alt": {
        "type": "boolean"
      },
      "meta": {
        "type": "boolean"
      },
      "horizDelta": {
        "type": "number"
      },
      "vertDelta": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "ScrollWheelEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "ScrollWheelEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "MouseTrackingEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "shift": {
        "type": "boolean"
      },
      "ctrl": {
        "type": "boolean"
      },
      "alt": {
        "type": "boolean"
      },
      "meta": {
        "type": "boolean"
      },
      "mousePos": {
        "type": "object Point"
      },
      "lastClickPos": {
        "type": "object Point"
      },
      "leftButton": {
        "type": "boolean"
      },
      "rightButton": {
        "type": "boolean"
      },
      "buttonNumber": {
        "type": "number"
      },
      "lastClickElapsed": {
        "type": "number"
      },
      "trackingRef": {
        "type": "number"
      },
      "camera": {
        "type": "object Camera",
        "nullable": true
      },
      "cameraPos": {
        "type": "object Point"
      },
      "port": {
        "type": "object Port",
        "nullable": true
      }
    },
    "description": "Browser mouse tracking payload; the native V8 converter does not deliver these events."
  }
}
*/

/* @pdg-schema
{
  "name": "MouseTrackingEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "MouseTrackingEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "PortDrawEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "port": {
        "type": "object Port"
      },
      "frameNum": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "PortDrawEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "PortDrawEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "PortResizeEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "port": {
        "type": "object Port"
      },
      "screenPos": {
        "type": "number"
      },
      "oldScreenPos": {
        "type": "number"
      },
      "oldWidth": {
        "type": "number"
      },
      "oldHeight": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "PortResizeEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "PortResizeEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "SoundEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "eventCode": {
        "type": "number"
      },
      "sound": {
        "type": "object Sound"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "SoundEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "SoundEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "CameraZoomEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "camera": {
        "type": "object Camera"
      },
      "zoom": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "CameraZoomEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "CameraZoomEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteAnimationEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "action": {
        "type": "number"
      },
      "actingSprite": {
        "type": "object Sprite",
        "nullable": true
      },
      "inLayer": {
        "type": "object SpriteLayer",
        "nullable": true
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteAnimationEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "SpriteAnimationEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteRecoveryEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "action": {
        "type": "number"
      },
      "actingSprite": {
        "type": "object Sprite",
        "nullable": true
      },
      "inLayer": {
        "type": "object SpriteLayer",
        "nullable": true
      },
      "id": {
        "type": "number"
      },
      "bone": {
        "type": "number"
      },
      "wholeRig": {
        "type": "boolean"
      },
      "includeDescendants": {
        "type": "boolean"
      },
      "mode": {
        "type": "number"
      },
      "bodyCount": {
        "type": "number"
      },
      "disabled": {
        "type": "boolean"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteRecoveryEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "SpriteRecoveryEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteLayerEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "action": {
        "type": "number"
      },
      "actingLayer": {
        "type": "object SpriteLayer",
        "nullable": true
      },
      "millisec": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteLayerEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "SpriteLayerEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteTouchEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "shift": {
        "type": "boolean"
      },
      "ctrl": {
        "type": "boolean"
      },
      "alt": {
        "type": "boolean"
      },
      "meta": {
        "type": "boolean"
      },
      "mousePos": {
        "type": "object Point"
      },
      "lastClickPos": {
        "type": "object Point"
      },
      "leftButton": {
        "type": "boolean"
      },
      "rightButton": {
        "type": "boolean"
      },
      "buttonNumber": {
        "type": "number"
      },
      "lastClickElapsed": {
        "type": "number"
      },
      "touchType": {
        "type": "number"
      },
      "touchedSprite": {
        "type": "object Sprite"
      },
      "inLayer": {
        "type": "object SpriteLayer"
      },
      "camera": {
        "type": "object Camera",
        "nullable": true
      },
      "cameraPos": {
        "type": "object Point"
      },
      "layerPos": {
        "type": "object Point"
      },
      "port": {
        "type": "object Port",
        "nullable": true
      },
      "cancelled": {
        "type": "boolean"
      },
      "contactId": {
        "type": "number"
      },
      "deviceKind": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteTouchEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "SpriteTouchEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteCollisionEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "action": {
        "type": "number"
      },
      "actingSprite": {
        "type": "object Sprite",
        "nullable": true
      },
      "inLayer": {
        "type": "object SpriteLayer",
        "nullable": true
      },
      "targetSprite": {
        "type": "object Sprite",
        "optional": true
      },
      "normal": {
        "type": "object Vector"
      },
      "impulse": {
        "type": "object Vector"
      },
      "force": {
        "type": "number"
      },
      "arbiter": {
        "type": "object CpArbiter",
        "optional": true
      },
      "isFirstContact": {
        "type": "boolean",
        "optional": true
      },
      "collisionName": {
        "type": "string",
        "nullable": true,
        "optional": true
      },
      "withCollisionName": {
        "type": "string",
        "nullable": true,
        "optional": true
      },
      "kineticEnergy": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteCollisionEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "SpriteCollisionEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "ColliderContactEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "collider": {
        "type": "object Collider"
      },
      "other": {
        "type": "object Collider"
      },
      "shape": {
        "type": "number"
      },
      "otherShape": {
        "type": "number"
      },
      "phase": {
        "type": "number"
      },
      "penetration": {
        "type": "number"
      },
      "point": {
        "type": "object Point"
      },
      "normal": {
        "type": "object Vector"
      },
      "impulse": {
        "type": "object Vector"
      },
      "sensor": {
        "type": "boolean"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "ColliderContactEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "ColliderContactEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "ParticleBreakEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "angularSpeed": {
        "type": "number"
      },
      "breakAngularSpeed": {
        "type": "number"
      },
      "body": {
        "type": "object PhysicsBody",
        "nullable": true
      },
      "referenceBody": {
        "type": "object PhysicsBody",
        "nullable": true
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "ParticleBreakEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "ParticleBreakEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteBreakEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "action": {
        "type": "number"
      },
      "actingSprite": {
        "type": "object Sprite",
        "nullable": true
      },
      "inLayer": {
        "type": "object SpriteLayer",
        "nullable": true
      },
      "targetSprite": {
        "type": "object Sprite",
        "nullable": true
      },
      "impulse": {
        "type": "number"
      },
      "force": {
        "type": "number"
      },
      "breakForce": {
        "type": "number"
      },
      "reason": {
        "type": "number"
      },
      "angularSpeed": {
        "type": "number"
      },
      "breakAngularSpeed": {
        "type": "number"
      },
      "body": {
        "type": "object PhysicsBody",
        "nullable": true
      },
      "referenceBody": {
        "type": "object PhysicsBody",
        "nullable": true
      },
      "part": {
        "type": "object Part",
        "nullable": true
      },
      "joint": {
        "type": "object CpConstraint",
        "nullable": true
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteBreakEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "SpriteBreakEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteTriggerEvent",
  "value": {
    "kind": "record",
    "fields": {
      "emitter": {
        "type": "object EventEmitter"
      },
      "eventType": {
        "type": "number"
      },
      "action": {
        "type": "number"
      },
      "actingSprite": {
        "type": "object Sprite",
        "nullable": true
      },
      "inLayer": {
        "type": "object SpriteLayer",
        "nullable": true
      },
      "triggerName": {
        "type": "string"
      },
      "clipName": {
        "type": "string"
      },
      "entityName": {
        "type": "string"
      },
      "timeSeconds": {
        "type": "number"
      },
      "offsetSeconds": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteTriggerEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "SpriteTriggerEvent"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "AnimationHelperCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "animated",
        "type": "object Animated"
      },
      {
        "name": "deltaSeconds",
        "type": "number"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteDrawCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "sprite",
        "type": "object Sprite"
      },
      {
        "name": "port",
        "type": "object Port"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "SerializedSizeCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "serializer",
        "type": "object Serializer"
      }
    ],
    "returns": {
      "type": "number"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "SerializeCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "serializer",
        "type": "object Serializer"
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
  "name": "DeserializeCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "deserializer",
        "type": "object Deserializer"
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
  "name": "ClassTagCallback",
  "value": {
    "kind": "callback",
    "params": [],
    "returns": {
      "type": "number"
    },
    "synchronous": true
  }
}
*/

/* @pdg-schema
{
  "name": "SerializableFactory",
  "value": {
    "kind": "constructor",
    "params": [],
    "returns": {
      "type": "object ISerializable"
    },
    "description": "A no-argument constructor returning an ISerializable instance."
  }
}
*/

/* @pdg-schema
{
  "name": "EasingCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "elapsed",
        "type": "number"
      },
      {
        "name": "begin",
        "type": "number"
      },
      {
        "name": "change",
        "type": "number"
      },
      {
        "name": "duration",
        "type": "number"
      }
    ],
    "returns": {
      "type": "number"
    },
    "synchronous": true
  }
}
*/

/* @pdg-contract
{
  "name": "pdg.registerSerializableClass",
  "value": {
    "params": {
      "klass": {
        "schema": "SerializableFactory"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "pdg.registerEasingFunction",
  "value": {
    "params": {
      "easingFunc": {
        "schema": "EasingCallback"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "DeviceOrientation",
  "value": {
    "kind": "record",
    "fields": {
      "roll": {
        "type": "number"
      },
      "pitch": {
        "type": "number"
      },
      "yaw": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "EventManager.getDeviceOrientation",
  "value": {
    "returns": {
      "schema": "DeviceOrientation"
    }
  }
}
*/

/* @pdg-schema
{
  "name": "ScreenMode",
  "value": {
    "kind": "record",
    "fields": {
      "width": {
        "type": "number"
      },
      "height": {
        "type": "number"
      },
      "depth": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "CurrentScreenMode",
  "value": {
    "kind": "record",
    "fields": {
      "maxWindowRect": {
        "type": "object Rect"
      }
    },
    "extends": [
      "ScreenMode"
    ]
  }
}
*/

/* @pdg-contract
{
  "name": "GraphicsManager.getCurrentScreenMode",
  "value": {
    "returns": {
      "schema": "CurrentScreenMode"
    }
  }
}
*/

/* @pdg-contract
{
  "name": "GraphicsManager.getNthSupportedScreenMode",
  "value": {
    "returns": {
      "schema": "ScreenMode"
    }
  }
}
*/

/* @pdg-schema
{
  "name": "EventMap",
  "value": {
    "kind": "event_map",
    "entries": {
      "eventType_Shutdown": {
        "schema": "ShutdownEvent"
      },
      "eventType_Timer": {
        "schema": "TimerEvent"
      },
      "eventType_KeyDown": {
        "schema": "KeyEvent"
      },
      "eventType_KeyUp": {
        "schema": "KeyEvent"
      },
      "eventType_KeyPress": {
        "schema": "KeyPressEvent"
      },
      "eventType_MouseDown": {
        "schema": "MouseEvent"
      },
      "eventType_MouseUp": {
        "schema": "MouseEvent"
      },
      "eventType_MouseMove": {
        "schema": "MouseEvent"
      },
      "eventType_ScrollWheel": {
        "schema": "ScrollWheelEvent"
      },
      "eventType_PortDraw": {
        "schema": "PortDrawEvent"
      },
      "eventType_PortResized": {
        "schema": "PortResizeEvent"
      },
      "eventType_SoundEvent": {
        "schema": "SoundEvent"
      },
      "eventType_SpriteAnimate": {
        "schema": "SpriteAnimationEvent"
      },
      "eventType_SpriteLayer": {
        "schema": "SpriteLayerEvent"
      },
      "eventType_SpriteTouch": {
        "schema": "SpriteTouchEvent"
      },
      "eventType_SpriteCollide": {
        "schema": "SpriteCollisionEvent"
      },
      "eventType_SpriteBreak": {
        "schema": "SpriteBreakEvent"
      },
      "eventType_SpriteTriggerEvent": {
        "schema": "SpriteTriggerEvent"
      },
      "eventType_ParticleBreak": {
        "schema": "ParticleBreakEvent"
      },
      "eventType_ColliderContact": {
        "schema": "ColliderContactEvent"
      },
      "eventType_ZoomComplete": {
        "schema": "CameraZoomEvent"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "NativeEventCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "Event"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

/* @pdg-contract
{
  "name": "IEventHandler.IEventHandler",
  "value": {
    "params": {
      "callback": {
        "schema": "NativeEventCallback"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteTouchNotification",
  "value": {
    "kind": "alias",
    "value": {
      "variants": [
        {
          "runtimes": [
            "native",
            "browser",
            "ios"
          ],
          "schema": "SpriteTouchEvent"
        },
        {
          "runtimes": [
            "node"
          ],
          "schema": "SpriteTouchNotificationSummary"
        }
      ]
    },
    "description": "Convenience handlers expose full pointer data in graphical runtimes and the Sprite/layer identity summary in headless Node."
  }
}
*/

/* @pdg-schema
{
  "name": "SpriteTouchNotificationCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "SpriteTouchNotification"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "synchronous": true
  }
}
*/

// @pdg-member {"name":"GraphicsManager.getCurrentScreenMode","native_binding":{"adapter":"browser.emscriptenGraphicsGetCurrentScreenMode"}}

// @pdg-member {"name":"GraphicsManager.getNthSupportedScreenMode","native_binding":{"adapter":"browser.emscriptenGraphicsGetNthSupportedScreenMode"}}

// @pdg-member {"name":"ResourceManager.getSound","native_binding":{"browser":{"guard":"!PDG_NO_SOUND"},"adapter":"browser.emscriptenResourceGetSound","allow_raw_pointers":true,"binding_name":"_getSound"}}

// @pdg-schema {"name":"SpriteTouchNotificationSummary","value":{"kind":"record","fields":{"emitter":{"type":"object EventEmitter"},"eventType":{"type":"number"},"touchType":{"type":"number"},"touchedSprite":{"type":"object Sprite"},"inLayer":{"type":"object SpriteLayer"}}}}
