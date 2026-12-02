// -----------------------------------------------
// element_ref.cpp
//
// Class-specific JavaScript bindings.
//
// Written by AI Assistant, 2025
// Copyright (c) 2025, Dream Rock Studios, LLC
//
// -----------------------------------------------

#include "pdg_script_macros.h"
#include "graphics_macros.h"
#include "sound_definition_macros.h"

%#include "pdg_project.h"

%#define PDG_COMPILING_SCRIPT_IMPL

%#include "pdg_script_interface.h"
%#include "pdg_script_impl.h"

%#include "internals.h"
%#include "pdg-lib.h"

%#include <cstdlib>

namespace pdg {

// ===== ElementRef Bindings =====

WRAPPER_INITIALIZER_IMPL_CUSTOM(ElementRef,
    OBJECT_SAVE_WEAK(cppObj->mElementRefScriptObj, obj)
)
    EXPORT_CLASS_SYMBOLS("ElementRef", ElementRef, , ,
        // method section
        HAS_METHOD(ElementRef, "getSoundEmitterDefinition", GetSoundEmitterDefinition)
        HAS_METHOD(ElementRef, "setSoundEmitterDefinition", SetSoundEmitterDefinition)
        HAS_METHOD(ElementRef, "getText", GetText)
        HAS_METHOD(ElementRef, "setText", SetText)
        HAS_METHOD(ElementRef, "getAnimator", GetAnimator)
        HAS_METHOD(ElementRef, "type", Type)
        HAS_METHOD(ElementRef, "getControlPoints", GetControlPoints)
        HAS_METHOD(ElementRef, "getControlPoint", GetControlPoint)
        HAS_METHOD(ElementRef, "changeControlPoint", ChangeControlPoint)
        HAS_METHOD(ElementRef, "getAttributes", GetAttributes)
        HAS_METHOD(ElementRef, "resetAttributes", ResetAttributes)
        HAS_METHOD(ElementRef, "setLiveAttributes", SetLiveAttributes)
        HAS_METHOD(ElementRef, "clearLiveAttributes", ClearLiveAttributes)
        HAS_METHOD(ElementRef, "hasLiveAttributes", HasLiveAttributes)
        HAS_METHOD(ElementRef, "moveForward", MoveForward)
        HAS_METHOD(ElementRef, "moveBackward", MoveBackward)
        HAS_METHOD(ElementRef, "moveToFront", MoveToFront)
        HAS_METHOD(ElementRef, "moveToBack", MoveToBack)
        HAS_METHOD(ElementRef, "remove", Remove)
    );
    END

CPP_MANAGED_CONSTRUCTOR_IMPL(ElementRef)
    SETUP_NON_SCRIPT_CALL;
    
    // ElementRef should not be constructed directly by JavaScript
    return nullptr;
END

CLEANUP_IMPL(ElementRef)

METHOD_IMPL(ElementRef, GetText)
    METHOD_SIGNATURE("Read a text element's UTF-8 contents.", string, 0, ());
    REQUIRE_ARG_COUNT(0);
    try {RETURN_STRING(self->getText());}catch(const std::exception& error) {THROW_ERR(error.what());}
END
METHOD_IMPL(ElementRef, SetText)
    METHOD_SIGNATURE("Replace a text element's UTF-8 contents.", undefined, 1, (string text));
    REQUIRE_ARG_COUNT(1);REQUIRE_STRING_ARG(1,text);
    try {self->setText(text);}catch(const std::exception& error) {THROW_ERR(error.what());}
    NO_RETURN;
END

METHOD_IMPL(ElementRef, Type)
    METHOD_SIGNATURE("", [number uint], 0, ()); 
    REQUIRE_ARG_COUNT(0);
    ElementType type = self->type();
    RETURN_UINT32(static_cast<uint32_t>(type));
    END

METHOD_IMPL(ElementRef, GetControlPoints)
    METHOD_SIGNATURE("", [array], 0, ()); 
    REQUIRE_ARG_COUNT(0);
    const std::vector<Point>& points = self->getControlPoints();
    
    // Create JavaScript array of Point objects
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    JSObjectRef result = JSObjectMakeArray(ctx, 0, nullptr, exception);
    for (size_t i = 0; i < points.size(); i++) {
        Point point = points[i];
        JSObjectSetPropertyAtIndex(ctx, result, (unsigned)i, POINT2VAL(point), exception);
    }
    %#else
    v8::Local<v8::Array> result = v8::Array::New(isolate, points.size());
    v8::Local<v8::Context> context = isolate->GetCurrentContext();
    
    for (size_t i = 0; i < points.size(); i++) {
        Point point = points[i]; // Create a non-const copy
        result->Set(context, i, POINT2VAL(point)).ToChecked();
    }
    %#endif

    RETURN_OBJECT(result);
    END

METHOD_IMPL(ElementRef, GetControlPoint)
    METHOD_SIGNATURE("", [object Point const&], 1, ([number uint] controlPointIndex));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_UINT32_ARG(1, controlPointIndex);
    try {
        const Point& point = self->getControlPoint(controlPointIndex);
        Point pointCopy = point; // Create a non-const copy
        RETURN_POINT(pointCopy);
    } catch (const std::out_of_range& e) {
        THROW_RANGE_ERR("ElementRef::getControlPoint: index out of range");
    }
    END

METHOD_IMPL(ElementRef, ChangeControlPoint)
    METHOD_SIGNATURE("", undefined, 2, ([number uint] controlPointIndex, [object Point const&] controlPoint));
    REQUIRE_ARG_COUNT(2);
    REQUIRE_UINT32_ARG(1, controlPointIndex);
    REQUIRE_POINT_ARG(2, controlPoint);
    try {
        self->changeControlPoint(controlPointIndex, controlPoint);
    } catch (const std::out_of_range& e) {
        THROW_RANGE_ERR("ElementRef::changeControlPoint: index out of range");
    }
    NO_RETURN;
    END

METHOD_IMPL(ElementRef, GetAttributes)
    METHOD_SIGNATURE("", [object Attributes], 0, ()); 
    REQUIRE_ARG_COUNT(0);
    Attributes* attrsPtr = new Attributes();
    self->getAttributes(*attrsPtr);
    RETURN_CPP_OBJECT(attrsPtr, Attributes);
    END

METHOD_IMPL(ElementRef, ResetAttributes)
    METHOD_SIGNATURE("", undefined, 1, ([object Attributes const&] attrs));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_ATTRIBUTES_ARG(1, attrs);
    self->resetAttributes(*attrs);
    NO_RETURN;
    END

METHOD_IMPL(ElementRef, SetLiveAttributes)
    METHOD_SIGNATURE("", undefined, 1, ([object Attributes const&] attrs));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_ATTRIBUTES_ARG(1, attrs);
    try{self->setLiveAttributes(*attrs);}catch(const std::exception& error){THROW_ERR(error.what());}
    NO_RETURN;
    END
METHOD_IMPL(ElementRef, ClearLiveAttributes)
    METHOD_SIGNATURE("", undefined, 0, ());
    REQUIRE_ARG_COUNT(0);
    try{self->clearLiveAttributes();}catch(const std::exception& error){THROW_ERR(error.what());}
    NO_RETURN;
    END
METHOD_IMPL(ElementRef, HasLiveAttributes)
    METHOD_SIGNATURE("", boolean, 0, ());
    REQUIRE_ARG_COUNT(0);
    RETURN_BOOL(self->hasLiveAttributes());
    END

METHOD_IMPL(ElementRef, MoveForward)
    METHOD_SIGNATURE("", undefined, 0, ()); 
    REQUIRE_ARG_COUNT(0);
    self->moveForward();
    NO_RETURN;
    END

METHOD_IMPL(ElementRef, MoveBackward)
    METHOD_SIGNATURE("", undefined, 0, ()); 
    REQUIRE_ARG_COUNT(0);
    self->moveBackward();
    NO_RETURN;
    END

METHOD_IMPL(ElementRef, MoveToFront)
    METHOD_SIGNATURE("", undefined, 0, ()); 
    REQUIRE_ARG_COUNT(0);
    self->moveToFront();
    NO_RETURN;
    END

METHOD_IMPL(ElementRef, MoveToBack)
    METHOD_SIGNATURE("", undefined, 0, ()); 
    REQUIRE_ARG_COUNT(0);
    self->moveToBack();
    NO_RETURN;
    END

METHOD_IMPL(ElementRef, Remove)
    METHOD_SIGNATURE("", undefined, 0, ()); 
    REQUIRE_ARG_COUNT(0);
    self->remove();
    NO_RETURN;
    END


METHOD_IMPL(ElementRef, SetSoundEmitterDefinition)
    METHOD_SIGNATURE("Replace the portable audio definition.", undefined, 1, ([object SoundEmitterDefinition const&] definition));
    try {REQUIRE_ARG_COUNT(1);REQUIRE_SOUND_DEFINITION_ARG(1,definition);self->setSoundEmitterDefinition(definition);NO_RETURN;}
    catch(const std::exception& error){THROW_ERR(error.what());}
END
DECLARE_SYMBOL(name);
DECLARE_SYMBOL(resource);
DECLARE_SYMBOL(group);
DECLARE_SYMBOL(script);
DECLARE_SYMBOL(x);
DECLARE_SYMBOL(y);
DECLARE_SYMBOL(volume);
DECLARE_SYMBOL(pitch);
DECLARE_SYMBOL(pan);
DECLARE_SYMBOL(from);
DECLARE_SYMBOL(length);
DECLARE_SYMBOL(pausePolicy);
DECLARE_SYMBOL(spatialMode);
DECLARE_SYMBOL(looping);
DECLARE_SYMBOL(startOnActivation);
DECLARE_SYMBOL(distanceGain);
DECLARE_SYMBOL(automaticPan);
DECLARE_SYMBOL(doppler);
DECLARE_SYMBOL(finishOneShot);
DECLARE_SYMBOL(playbackRate);
DECLARE_SYMBOL(followAnimClock);
METHOD_IMPL(ElementRef, GetSoundEmitterDefinition)
    METHOD_SIGNATURE("Return a copy of the audio definition.", [object SoundEmitterDefinition], 0, ());
    try {REQUIRE_ARG_COUNT(0);auto definition=self->getSoundEmitterDefinition();OBJECT_REF result=OBJECT_CREATE_EMPTY(0);
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(name),STR2VAL(definition.name.c_str()));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(resource),STR2VAL(definition.resource.c_str()));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(group),STR2VAL(definition.group.c_str()));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(script),STR2VAL(definition.script.c_str()));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(x),NUM2VAL(definition.x));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(y),NUM2VAL(definition.y));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(volume),NUM2VAL(definition.volume));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(pitch),NUM2VAL(definition.pitch));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(pan),NUM2VAL(definition.pan));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(from),NUM2VAL(definition.from));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(length),NUM2VAL(definition.length));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(pausePolicy),NUM2VAL(definition.pausePolicy));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(spatialMode),NUM2VAL(definition.spatialMode));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(looping),BOOL2VAL(definition.looping));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(startOnActivation),BOOL2VAL(definition.startOnActivation));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(distanceGain),BOOL2VAL(definition.distanceGain));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(automaticPan),BOOL2VAL(definition.automaticPan));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(doppler),BOOL2VAL(definition.doppler));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(finishOneShot),BOOL2VAL(definition.finishOneShot));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(playbackRate),NUM2VAL(definition.playbackRate));
        OBJECT_SET_PROPERTY_VALUE(result,SYMBOL(followAnimClock),BOOL2VAL(definition.followAnimClock));
        RETURN_OBJECT(result);
    }catch(const std::exception& error){THROW_ERR(error.what());}
END

} // namespace pdg

// @pdg-class {"name":"ElementRef","construction":{"kind":"factory","factory":"Drawing.addLine and other element factories"},"native_binding":{"browser":{"generate":true,"base":null}}}
// @pdg-member {"name":"ElementRef.getText","native_binding":{"adapter":"ElementRef.getText"}}
// @pdg-member {"name":"ElementRef.setText","native_binding":{"adapter":"ElementRef.setText"}}

/* @pdg-contract
{
  "name": "ElementRef.getControlPoints",
  "value": {
    "returns": {
      "items": {
        "type": "object Point"
      },
      "ownership": "owned"
    }
  }

}
*/

namespace pdg {
METHOD_IMPL(ElementRef, GetAnimator)
    METHOD_SIGNATURE("Get this element's canonical retained animation controller.", [object ElementController*], 0, ());
    try{REQUIRE_ARG_COUNT(0);auto* controller=self->getAnimator();RETURN_CPP_OBJECT(controller,ElementController);}
    catch(const std::exception& error){THROW_ERR(error.what());}
END
}
// @pdg-member {"name":"ElementRef.getAnimator","native_binding":{"allow_raw_pointers":true}}

namespace pdg {
FUNCTION_IMPL(PrepareMorph)
    METHOD_SIGNATURE("Prepare exact-outline polygon correspondence for a family of forms.", [array], 2, ([array] polygons, [object MorphPreparationOptions] options));
    try {
        REQUIRE_ARG_COUNT(2);
        auto get=[&](auto value,const char* key) {
%#ifdef PDG_USING_JAVASCRIPT_CORE
            if(!JSValueIsObject(ctx,value))throw std::invalid_argument("Expected morph options object");
            auto name=JSStringCreateWithUTF8CString(key);auto result=JSObjectGetProperty(ctx,JSValueToObject(ctx,value,exception),name,exception);JSStringRelease(name);return result;
%#else
            if(!value->IsObject())throw std::invalid_argument("Expected morph options object");
            return value.template As<v8::Object>()->Get(isolate->GetCurrentContext(),v8::String::NewFromUtf8(isolate,key).ToLocalChecked()).ToLocalChecked();
%#endif
        };
        auto length=[&](auto value)->unsigned {
%#ifdef PDG_USING_JAVASCRIPT_CORE
            if(!JSValueIsArray(ctx,value))throw std::invalid_argument("Expected array");
%#else
            if(!value->IsArray())throw std::invalid_argument("Expected array");
%#endif
            return unsigned(VAL2NUM(get(value,"length")));
        };
        auto at=[&](auto value,unsigned index) {
%#ifdef PDG_USING_JAVASCRIPT_CORE
            return JSObjectGetPropertyAtIndex(ctx,JSValueToObject(ctx,value,exception),index,exception);
%#else
            return value.template As<v8::Array>()->Get(isolate->GetCurrentContext(),index).ToLocalChecked();
%#endif
        };
        auto index=[&](auto value)->unsigned {
            if(!VALUE_IS_NUMBER(value))throw std::invalid_argument("Expected unsigned integer");
            const auto number=VAL2NUM(value);
            if(!std::isfinite(number) || number<0 || number>1000000 || number!=std::floor(number))throw std::invalid_argument("Morph indices and budgets must be integers between 0 and 1000000");
            return unsigned(number);
        };
        std::vector<const Polygon*> polygons;const auto count=length(ARGV[0]);
        if(count>10000)throw std::invalid_argument("Too many morph forms");
        for(unsigned i=0;i<count;++i){auto value=at(ARGV[0],i);if(!VALUE_IS_OBJECT_OF_CLASS(value,Polygon))throw std::invalid_argument("Expected Polygon");EXTRACT_CPP_OBJECT_OR_SUBCLASS_VALUE(value,polygon,Polygon);if(!polygon)throw std::invalid_argument("Expected Polygon");polygons.push_back(polygon);}
        MorphPreparationOptions options;
        auto maxPoints=get(ARGV[1],"maxPoints");if(!VALUE_IS_UNDEFINED(maxPoints))options.maxPoints=index(maxPoints);
        auto landmarks=get(ARGV[1],"landmarks");
        if(!VALUE_IS_UNDEFINED(landmarks)){const auto rows=length(landmarks);if(rows!=count)throw std::invalid_argument("One landmark row is required per polygon");
            for(unsigned i=0;i<rows;++i){auto row=at(landmarks,i);const auto n=length(row);if(n>options.maxPoints)throw std::invalid_argument("Too many landmarks");std::vector<unsigned> indices;for(unsigned j=0;j<n;++j)indices.push_back(index(at(row,j)));options.landmarks.push_back(std::move(indices));}}
        auto prepared=prepareMorph(polygons,options);
%#ifdef PDG_USING_JAVASCRIPT_CORE
        auto result=JSObjectMakeArray(ctx,0,nullptr,exception);
        for(unsigned i=0;i<prepared.size();++i){auto* polygon=new Polygon(std::move(prepared[i]));auto object=Polygon_newFromCpp(ctx,polygon);JSObjectSetPropertyAtIndex(ctx,result,i,object,exception);}
%#else
        auto result=v8::Array::New(isolate,prepared.size());
        for(unsigned i=0;i<prepared.size();++i){auto* polygon=new Polygon(std::move(prepared[i]));auto object=PolygonWrap::NewFromCpp(isolate,polygon);result->Set(isolate->GetCurrentContext(),i,object).ToChecked();}
%#endif
        RETURN_OBJECT(result);
    }catch(const std::exception& error){THROW_ERR(error.what());}
END
}
