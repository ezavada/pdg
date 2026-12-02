// -----------------------------------------------
//  deserializer.cpp
//
// Written by Ed Zavada, 2010-2012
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


#include "pdg_project.h"
#include "pdg/sys/camera.h"
#ifndef PDG_NO_SOUND
#include "pdg/sys/soundemitter.h"
#endif

#include "pdg/sys/deserializer.h"
#include "pdg/sys/serializable.h"
#include "pdg/sys/os.h"

#include "serializer-impl.h"

#include <limits.h>
#include <cstring>
#include <vector>
#include <map>
#include <cstdlib>
#include "pdg/sys/sprite.h"
#ifdef PDG_NO_GUI
#include "image-impl.h"
#else
#include "image-opengl.h"
#endif

#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
  #include "pdg_script_bindings.h"
  #include "pdg_script_interface.h"
  #ifdef PDG_USING_V8
    #include "../bindings/javascript/v8/javascript_object_wrap.h"
  #endif
#endif

namespace pdg {

// maps class tags to class factory functions
typedef std::map<uint32, IDeserializer::CreateSerializableFunc> SerializableRegistryT;
static SerializableRegistryT& serializableRegistry() {
    // Drawing and other components register classes before main. Construct the
    // registry on first use, independently of translation-unit initializer order.
    static SerializableRegistryT registry;
    return registry;
}

// maps object unique ids to the object pointers
ObjectRegistryT gObjectRegistry;

#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
  typedef std::map< uint32, SAVED_FUNCTION > ScriptRegistryT;
  ScriptRegistryT gScriptRegistry;
#endif // PDG_COMPILING_FOR_SCRIPT_BINDINGS

//! Deserialize an 8 byte (64 bit) value
uint64 Deserializer::deserialize_8u() {
	DESERIALIZE_IN("8u  ", 8);
	STREAM_SAFETY_CHECK(p + 8 <= mDataEnd, "OUT OF SYNC: insufficient data remaining in buffer", out_of_data, DESERIALIZE_OUT);
	if (p + 8 > mDataEnd) return 0;
	uint64 val = 0;
	val |= ((uint64)*p++ << 56);
	val |= ((uint64)*p++ << 48);
	val |= ((uint64)*p++ << 40);
	val |= ((uint64)*p++ << 32);
	// Widen before shifting: bit 31 must not sign-extend into the high word.
	val |= ((uint64)*p++ << 24);
	val |= (*p++ << 16);
	val |= (*p++ << 8);
	val |= *p++;
	DESERIALIZE_OUT;
	return val;
}

//! Deserialize a 4 byte (32 bit) value
uint32 Deserializer::deserialize_4u() {
	DESERIALIZE_IN("4u  ", 4)
	STREAM_SAFETY_CHECK(p + 4 <= mDataEnd, "OUT OF SYNC: insufficient data remaining in buffer", out_of_data, DESERIALIZE_OUT);
	if (p + 4 > mDataEnd) return 0;
	uint32 val = 0;
	val |= (*p++ << 24);
	val |= (*p++ << 16);
	val |= (*p++ << 8);
	val |= *p++;
	DESERIALIZE_OUT;
	return val;
}

//! Deserialize a 3 byte (24 bit) value
uint32 Deserializer::deserialize_3u() {
	DESERIALIZE_IN("3u  ", 3)
	STREAM_SAFETY_CHECK(p + 3 <= mDataEnd, "OUT OF SYNC: insufficient data remaining in buffer", out_of_data, DESERIALIZE_OUT);
	if (p + 3 > mDataEnd) return 0;
	uint32 val = 0;
	val |= (*p++ << 16);
	val |= (*p++ << 8);
	val |= *p++;
	DESERIALIZE_OUT;
	return val;
}

//! Deserialize a 2 byte (16 bit) value
uint16 Deserializer::deserialize_2u() {
	DESERIALIZE_IN("2u  ", 2)
	STREAM_SAFETY_CHECK(p + 2 <= mDataEnd, "OUT OF SYNC: insufficient data remaining in buffer", out_of_data, DESERIALIZE_OUT);
	if (p + 2 > mDataEnd) return 0;
	uint16 val = 0;
	val |= (*p++ << 8);
	val |= *p++;
	DESERIALIZE_OUT;
	return val;
}

//! Deserialize an 1 byte (8 bit) value
uint8 Deserializer::deserialize_1u() {
	DESERIALIZE_IN("1u  ", 1)
	STREAM_SAFETY_CHECK(p + 1 <= mDataEnd, "OUT OF SYNC: insufficient data remaining in buffer", out_of_data, DESERIALIZE_OUT);
	DESERIALIZE_OUT;
	if (p + 1 > mDataEnd) return 0;
	return *p++;
}
	
bool Deserializer::deserialize_bool() {
	DESERIALIZE_IN("bool", mBoolBitOffset ? 0 : 1);
	if (mBoolBitOffset == 0) {
		STREAM_SAFETY_CHECK(p + 1 <= mDataEnd, "OUT OF SYNC: insufficient data remaining in buffer", out_of_data, DESERIALIZE_OUT);
		mLastBoolByte = *p++;
	}
	bool val = ((mLastBoolByte & (1 << mBoolBitOffset)) != 0);
	mBoolBitOffset++;
	if (mBoolBitOffset > 7) {
		// all the bits from this byte have been read
		mLastBoolByte = 0;
		mBoolBitOffset = 0;
	}
	DESERIALIZE_OUT;
	return val;
}

//! Deserialize an unsigned int value 
uint32 Deserializer::deserialize_uint() {
	DESERIALIZE_IN("uint", 0)
	STREAM_SAFETY_CHECK(p + 1 <= mDataEnd, "OUT OF SYNC: insufficient data remaining in buffer", out_of_data, DESERIALIZE_OUT);
	if (p + 1 > mDataEnd) return 0;
	uint32 val = *p++;
	if (val == tag_longLen) {
		val = deserialize_2u();
	} else if (val == tag_veryLongLen) {
		val = deserialize_4u();
	}
	DESERIALIZE_OUT;
	return val;
}

Color Deserializer::deserialize_color() {
	DESERIALIZE_IN("colr", 0)
	bool hasAlpha = deserialize_bool();
	Color c;
	if (hasAlpha) {
		c.alpha = (float)deserialize_1u()/255.0f;
	} else {
		c.alpha = 1.0f;
	}
	c.red = (float)deserialize_1u()/255.0f;
	c.green = (float)deserialize_1u()/255.0f;
	c.blue = (float)deserialize_1u()/255.0f;	
	DESERIALIZE_OUT;
	return c;
}

Offset Deserializer::deserialize_offset() {
	DESERIALIZE_IN("off ", 0)
	Offset o(0, 0);
	bool nonZero = deserialize_bool();
	if (nonZero) {
		bool xIsInt = deserialize_bool();
		bool yIsInt = deserialize_bool();	
		o.x = (xIsInt) ? deserialize_uint() : deserialize_f();
		o.y = (yIsInt) ? deserialize_uint() : deserialize_f();
	}
	DESERIALIZE_OUT;
	return o;
}

Rect Deserializer::deserialize_rect() {
	DESERIALIZE_IN("rect", 0)
	Point rightTop = deserialize_point();
	Offset leftBotOffset = deserialize_offset();
	Rect r;
	r.top = rightTop.y;
	r.left = rightTop.x;
	r.right = r.left + leftBotOffset.x;
	r.bottom = r.top + leftBotOffset.y;
	DESERIALIZE_OUT;
	return r;
}

RotatedRect Deserializer::deserialize_rotr() {
	DESERIALIZE_IN("rotr", 0)
	RotatedRect rr = deserialize_rect();
	rr.radians = deserialize_f();
	rr.centerOffset = deserialize_offset();
	DESERIALIZE_OUT;
	return rr;
}

Quad Deserializer::deserialize_quad() {
	DESERIALIZE_IN("quad", 0)
	Quad q;
	q.points[0] = deserialize_point();
	q.points[1] = deserialize_point();
	q.points[2] = deserialize_point();
	q.points[3] = deserialize_point();
	DESERIALIZE_OUT;
	return q;
}

uint32
Deserializer::deserialize_str(char* outStr, size_t strMaxLen) {
	DESERIALIZE_IN("str ", 0)
    if (mUsingTags) {
        uint32 tag = deserialize_3u();
        STREAM_SAFETY_CHECK(tag_string == tag, "OUT OF SYNC: expected String", bad_tag, DESERIALIZE_OUT);
    }
	uint32 strLen = deserialize_uint();
	if (!strLen) return 0;  // nothing in buffer, nothing to copy
	size_t copyLen = strMaxLen ? std::min<size_t>(strLen, strMaxLen - 1) : 0;  // strMaxLen includes NUL terminator space
	STREAM_SAFETY_CHECK(strLen <= static_cast<uint32>(mDataEnd-p), "OUT OF SYNC: insufficient data remaining in buffer", out_of_data, DESERIALIZE_OUT);
	if (strLen > static_cast<uint32>(mDataEnd-p)) {  // copyLen always <= strLen
		p = mDataEnd;
		copyLen = 0;
	} else {
		if (copyLen) std::memcpy(outStr, p, copyLen);
		p += strLen;  // always advance to end of entire string in buffer, not just by amount we copied
	}
	DESERIALIZE_OUT;
	return (uint32)copyLen;
}

uint32 
Deserializer::deserialize_strGetLen() { 
	uint8* ps = p;	
    if (mUsingTags) {
    	uint32 tag = deserialize_3u();
	    STREAM_SAFETY_CHECK(tag_string == tag, "OUT OF SYNC: expected String", bad_tag, );
    }
	uint32 len = deserialize_uint(); 
	p = ps;
	return len + 1; // add one for the NUL terminator
}

uint32
Deserializer::deserialize_mem(void* outMem, uint32 memMaxLen) {
	DESERIALIZE_IN("str ", 0)
    if (mUsingTags) {
    	uint32 tag = deserialize_3u();
    	STREAM_SAFETY_CHECK(tag_mem == tag, "OUT OF SYNC: expected Memory", bad_tag, DESERIALIZE_OUT);
    }
	uint32 memLen = deserialize_uint();
	if (!memLen) return 0;  // nothing in buffer, nothing to copy
	uint32 copyLen = (memLen < memMaxLen) ? memLen : memMaxLen;
	STREAM_SAFETY_CHECK(memLen <= static_cast<uint32>(mDataEnd-p), "OUT OF SYNC: insufficient data remaining in buffer", out_of_data, DESERIALIZE_OUT);
	if (memLen > static_cast<uint32>(mDataEnd-p)) {  // copyLen always <= memLen
		p = mDataEnd;
		copyLen = 0;
	} else {
		std::memcpy(outMem, p, copyLen);
		p += memLen;  // always advance to end of entire mem block in buffer, not just by amount we copied
	}
	DESERIALIZE_OUT;
	return copyLen;
}


uint32
Deserializer::deserialize_memGetLen() {
	uint8* ps = p;	
    if (mUsingTags) {
    	uint32 tag = deserialize_3u();
    	STREAM_SAFETY_CHECK(tag_mem == tag, "OUT OF SYNC: expected Memory", bad_tag, );
    }
	uint32 memLen = deserialize_uint();
	p = ps;
	return memLen;
}


ISerializable*
Deserializer::deserialize_obj() {
	DESERIALIZE_IN("obj ", 0)
	ISerializable* obj = 0;
	uint32 serializationType = deserialize_3u();
	if (serializationType == tag_objectNil) {
		DESERIALIZE_OUT;
	} else if (serializationType == tag_objectRef) {
		uint32 index = deserialize_uint();
        STREAM_SAFETY_CHECK(index < mDeserializedInstances.size(), "Invalid Instance Ref index", sync_error, DESERIALIZE_OUT);
		obj = mDeserializedInstances[index];
		STREAM_SAFETY_CHECK(obj, "Invalid Instance Ref!! Obsolete stream?", sync_error, DESERIALIZE_OUT);
		obj->addRef();
		DESERIALIZE_OUT;
	} else if (serializationType == tag_object) {
		uint32 classTag = deserialize_4u();
      #ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
       #ifdef PDG_USING_V8
		// first we try to find a javascript constructor function in our class registry
		ScriptRegistryT::iterator it = gScriptRegistry.find(classTag);
		if (it != gScriptRegistry.end()) {
			// we found one, so call it with no params to create a new JS Object
			v8::Isolate* isolate = v8::Isolate::GetCurrent();
			v8::HandleScope handle_scope(isolate);
			v8::Local<v8::Context> context = isolate->GetCurrentContext();
			
			// Check if the Persistent handle is valid
			if (it->second.IsEmpty()) {
				std::cerr << "fatal error: registered constructor function is empty for class tag " << std::hex << classTag << std::dec << "\n";
				exit(1);
			}
			
			v8::Local<v8::Function> constructor = v8::Local<v8::Function>::New(isolate, it->second);
			if (!constructor.IsEmpty()) {
				v8::Local<v8::Value> resVal = constructor->CallAsConstructor(context, 0, nullptr).ToLocalChecked();
				if (resVal.IsEmpty() || !resVal->IsObject()) {
					v8::String::Utf8Value funcNameStr(isolate, constructor->GetName());
					std::cerr << "fatal error: return value from constructor Function was not an object ("
						<< *funcNameStr << ")\n";
					// this is a programming error on the part of the person writing the deserialization
					// code, since they've registered something that is not a constructor
					exit(1);
				} else {
					// if we succeeded, try to unwrap it to get to the underlying native ISerializable object
					v8::Local<v8::Object> obj_ = resVal->ToObject(context).ToLocalChecked();
					ISerializableWrap* obj__ = jswrap::ObjectWrap::Unwrap<ISerializableWrap>(obj_);
					if (!obj__) { 
						// usually we can't unwrap it directly, because it will be a subclass of ISerializable
						// so we grab the prototype (obj.__proto__), which should be the ISerializable
						v8::Local<v8::Value> protoVal = obj_->GetPrototypeV2();
						if (protoVal->IsObject()) {
							obj__ = jswrap::ObjectWrap::Unwrap<ISerializableWrap>(protoVal->ToObject(context).ToLocalChecked());
						}
					}
					if (obj__) {
						// at this point we know we have a wrapped ISerializable, so grab the pointer
						// to the native object and make sure the native object has a reference to the
						// newly created JS object
						obj = obj__->getCppObject();
						obj->mISerializableScriptObj.Reset(isolate, obj_);
						// JS object is now completely set up and ready to be deserialized
					}
				}
			}
		}
       #endif // PDG_USING_V8
       #ifdef PDG_USING_JAVASCRIPT_CORE
		// First try the JavaScript constructor registered for this class tag.
		ScriptRegistryT::iterator it = gScriptRegistry.find(classTag);
		if (it != gScriptRegistry.end() && it->second) {
			JSValueRef exception = 0;
			JSObjectRef scriptObj = JSObjectCallAsConstructor(
				gMainContext, it->second, 0, 0, &exception);
			if (exception) {
				FatalException(exception, it->second);
			} else if (scriptObj) {
				obj = ISerializable_getCppObject(scriptObj);
				if (!obj) {
					// ES subclass instances may keep the native wrapper on their prototype.
					JSValueRef protoVal = JSObjectGetPrototype(gMainContext, scriptObj);
					if (protoVal && JSValueIsObject(gMainContext, protoVal)) {
						JSObjectRef protoObj = JSValueToObject(gMainContext, protoVal, 0);
						obj = ISerializable_getCppObject(protoObj);
					}
				}
				if (obj) {
					obj->mISerializableScriptObj = scriptObj;
					JSValueProtect(gMainContext, scriptObj);
				}
			}
		}
       #endif // PDG_USING_JAVASCRIPT_CORE
      #endif // PDG_COMPILING_FOR_SCRIPT_BINDINGS
        if (!obj) {
            // if we didn't find the object in the Javascript registry, then
            // check for it in the native C++ registry
			IDeserializer::CreateSerializableFunc create_func = serializableRegistry()[classTag];
			if (create_func) { 
				obj = create_func();
			}
		}
        if (!obj && classTag == CLASSTAG_SPRITE) obj = Sprite::CreateInstance();
        if (!obj && classTag == CLASSTAG_CAMERA) obj = Camera::CreateInstance();
#ifndef PDG_NO_SOUND
        if (!obj && classTag == CLASSTAG_SOUND_EMITTER) obj = new SoundEmitter();
#endif
        if (!obj && classTag == CLASSTAG_ANIMATION_RIG) obj = new AnimationRig();
        if (!obj && classTag == CLASSTAG_TROUPE) obj = new Troupe();
        if (!obj && classTag == CLASSTAG_ANIMATED) obj = AnimatedBase::CreateInstance();
        if (!obj && classTag == CLASSTAG_IMAGE) {
#ifdef PDG_NO_GUI
            obj = new ImageImpl();
#else
            obj = new ImageOpenGL();
#endif
        }
		if (!obj) {
		    // still couldn't instantiate our object
            // this is pretty important to know about, so we are going to write it to stderr
            std::fprintf(stderr, "UKNOWN OBJECT: Deserializer got unregistered class tag [%X] @%05lu/%05lu\n",
                (unsigned int)classTag, (unsigned long)(p - mDataPtr), (unsigned long)(mDataEnd - mDataPtr));
		}
		STREAM_SAFETY_CHECK(obj, "Unregistered Class!!", unknown_object, DESERIALIZE_OUT);
		if (obj) {
			obj->addRef();
		}
        const auto firstNewInstance = mDeserializedInstances.size();
        mDeserializedInstances.push_back(obj);
        try {
            if (mUsingTags) {
                const auto count = deserialize_2u();
                STREAM_SAFETY_CHECK(count == mDeserializedInstances.size(), "Serialized Class Count Incorrect", sync_error, DESERIALIZE_OUT);
            }
            // The length field is present with or without optional sync tags.
            const uint32 objLen = deserialize_uint();
            STREAM_SAFETY_CHECK(objLen <= static_cast<uint32>(mDataEnd-p), "OUT OF SYNC: insufficient object data", out_of_data, DESERIALIZE_OUT);
            DESERIALIZE_OUT;
            obj->deserialize(this);
        } catch (...) {
            mDeserializedInstances.resize(firstNewInstance);
            obj->release();
            throw;
        }

	} else {
		STREAM_SAFETY_CHECK(false, "OUT OF SYNC: expected Object or Object Ref", bad_tag, );
	}
	return obj;
}

void* Deserializer::deserialize_ptr() {
	DESERIALIZE_IN("ptr ", 0)
    if (mUsingTags) {
        uint32 tag = deserialize_3u();
        STREAM_SAFETY_CHECK(tag_pointerRef == tag, "OUT OF SYNC: expected Pointer Ref", bad_tag, DESERIALIZE_OUT);
    }
	uint32 uniqueObjectId = deserialize_uint();
    void* ptr = gObjectRegistry[uniqueObjectId];
	DESERIALIZE_OUT;
	return ptr;
}

void Deserializer::setDataCopy(const void* ptr, uint32 ptrSize) {
    std::vector<uint8> copy(ptrSize);
    if (ptrSize) std::memcpy(copy.data(), ptr, ptrSize);
    mOwnedData.swap(copy);
    setDataPtr(mOwnedData.data(), ptrSize);
}

void Deserializer::setDataPtr(void* ptr, uint32 ptrSize) {
    if (ptr != mOwnedData.data()) mOwnedData.clear();
    mUsingTags = false;
    mLastBoolByte = 0;
    mBoolBitOffset = 0;
	mDataPtr = (uint8*)ptr; 
	mDataSize = ptrSize;
	mDataEnd = (uint8*)ptr + ptrSize; 
//	DEBUG_PRINT("Deserializer Initialized with Ptr [%p] size [%ld] bytes", mDataPtr, mDataEnd - mDataPtr);
	p = (uint8*)ptr;
	uint32 tag = deserialize_3u();
	if (tag_pdgTaggedStream == tag) {
	    mUsingTags = true;
	} else {
	    p = (uint8*)ptr;  // reset to start of stream
	}
}
	
Deserializer::Deserializer()
 :  mDataPtr(0),
	mDataEnd(0),
	p(0),
	mDataSize(0),
	mLastBoolByte(0),
	mBoolBitOffset(0),
	mUsingTags(false),
	mDeserializedInstances()
{
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
	INIT_SCRIPT_OBJECT(mDeserializerScriptObj);
#endif
}

Deserializer::Deserializer(void* ptr, uint32 ptrSize)
 :  mDataPtr(0),
	mDataEnd(0),
	p(0),
	mDataSize(0),
	mLastBoolByte(0),
	mBoolBitOffset(0),
	mUsingTags(false),
	mDeserializedInstances()
{
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
	INIT_SCRIPT_OBJECT(mDeserializerScriptObj);
#endif
	setDataPtr(ptr, ptrSize);
}

Deserializer::~Deserializer() {
	// setDataCopy() stores bytes in mOwnedData; that vector releases its own
	// allocation. Pointer-based readers retain their legacy malloc ownership.
	if (mDataPtr && mDataPtr != mOwnedData.data()) {
		std::free(mDataPtr);
		mDataPtr = 0;
	}
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
	CleanupDeserializerScriptObject(mDeserializerScriptObj);
#endif
}
	
char* Deserializer::statusDump(int hiliteBytes) {
	static char buf[1024];
	char* targBuf = buf + 22;
	long blockNum = (p - mDataPtr)/16;
	size_t blockStart = 16 * blockNum;
	size_t blockLen = 20;
	if ((mDataPtr + blockStart + blockLen) > mDataEnd) blockLen = mDataEnd - (mDataPtr + blockStart);
	long hiliteStart = (p - mDataPtr) - blockStart;
	std::snprintf(buf, sizeof(buf), "@%05lu/%05lu:  %04lX | ", (unsigned long)(p - mDataPtr), (unsigned long)(mDataEnd - mDataPtr), (unsigned long)(blockStart));
	OS::binaryDump(targBuf, 1000, (char*)(mDataPtr + blockStart), blockLen, 20, (int)hiliteStart, hiliteBytes);
	return buf;
}

void
IDeserializer::registerObject(void* obj, uint32 uniqueId) {
	gObjectRegistry[uniqueId] = obj;
}

void
IDeserializer::registerClass(uint32 classTag, CreateSerializableFunc classNewFunc) {
	serializableRegistry()[classTag] = classNewFunc;
}

#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
void 
Deserializer::registerScriptClass(uint32 classTag, FUNCTION_REF constructorFunc) {
  #ifdef PDG_USING_V8
	v8::Isolate* isolate = v8::Isolate::GetCurrent();
	v8::HandleScope handle_scope(isolate);
	v8::Local<v8::Function> func = v8::Local<v8::Function>::New(isolate, constructorFunc);
	gScriptRegistry[classTag].Reset(isolate, func);
  #endif
  #ifdef PDG_USING_JAVASCRIPT_CORE
  	gScriptRegistry[classTag] = constructorFunc;
  	JSValueProtect(gMainContext, constructorFunc);
  #endif
}
#endif //PDG_COMPILING_FOR_SCRIPT_BINDINGS

} // end namespace pdg
