// -----------------------------------------------
// polygon.cpp
//
// JavaScript bindings for Polygon class
//
// Written by AI Assistant, 2024
// Copyright (c) 2024, Dream Rock Studios, LLC
//
// -----------------------------------------------

#include "pdg_script_macros.h"

%#include "pdg_project.h"

%#define PDG_COMPILING_SCRIPT_IMPL

%#include "pdg_script_interface.h"
%#include "pdg_script_impl.h"

%#include "internals.h"
%#include "pdg-lib.h"

%#include <cstdlib>

namespace pdg {

#ifndef PDG_NO_GUI

WRAPPER_INITIALIZER_IMPL_CUSTOM(Polygon,
    OBJECT_SAVE_WEAK(cppObj->mPolygonScriptObj, obj)
)
    EXPORT_CLASS_SYMBOLS("Polygon", Polygon, , ,
        // method section
        HAS_METHOD(Polygon, "addPoint", AddPoint)
        HAS_METHOD(Polygon, "addSpline", AddSpline)
        HAS_METHOD(Polygon, "insertPoint", InsertPoint)
        HAS_METHOD(Polygon, "removePoint", RemovePoint)
        HAS_METHOD(Polygon, "getPointCount", GetPointCount)
        HAS_METHOD(Polygon, "getPoint", GetPoint)
        HAS_METHOD(Polygon, "setPoint", SetPoint)
        HAS_METHOD(Polygon, "clearPoints", ClearPoints)
        HAS_METHOD(Polygon, "getBounds", GetBounds)
        HAS_METHOD(Polygon, "centerPoint", CenterPoint)
        HAS_METHOD(Polygon, "contains", Contains)
        HAS_METHOD(Polygon, "empty", Empty)
        HAS_METHOD(Polygon, "equals", Equals)
        HAS_METHOD(Polygon, "move", Move)
        HAS_METHOD(Polygon, "moveLeft", MoveLeft)
        HAS_METHOD(Polygon, "moveRight", MoveRight)
        HAS_METHOD(Polygon, "moveUp", MoveUp)
        HAS_METHOD(Polygon, "moveDown", MoveDown)
        HAS_METHOD(Polygon, "moveXTo", MoveXTo)
        HAS_METHOD(Polygon, "moveYTo", MoveYTo)
        HAS_METHOD(Polygon, "moveTo", MoveTo)
        HAS_METHOD(Polygon, "center", Center)
        HAS_METHOD(Polygon, "scale", Scale)
        HAS_METHOD(Polygon, "horzScale", HorzScale)
        HAS_METHOD(Polygon, "vertScale", VertScale)
        HAS_METHOD(Polygon, "scaleAround", ScaleAround)
        HAS_METHOD(Polygon, "rotate", Rotate)
        HAS_METHOD(Polygon, "rotateAround", RotateAround)
        HAS_METHOD(Polygon, "intersection", Intersection)
        HAS_METHOD(Polygon, "unionWith", UnionWith)
    );
    END

CPP_MANAGED_CONSTRUCTOR_IMPL(Polygon)
    SETUP_CONSTRUCTOR_CALL;
    if (ARGC == 0 || (ARGC == 1 && (VALUE_IS_NULL(ARGV[0]) || VALUE_IS_UNDEFINED(ARGV[0])))) {
        return new pdg::Polygon();
    }
    std::vector<Point> points;
    auto appendPoint = [&](VALUE value) {
        Point point;
        auto converted = VALUE_IS_POINT(value, point);
        if (!converted.has_value()) return false;
        if (!*converted) {
            THROW_ARGUMENT_TYPE(1, "Point", value);
            return false;
        }
        points.push_back(point);
        return true;
    };
    %#ifdef PDG_USING_JAVASCRIPT_CORE
    if (ARGC == 1 && JSValueIsArray(ctx, ARGV[0])) {
        JSObjectRef array = JSValueToObject(ctx, ARGV[0], exception);
        JSStringRef lengthName = JSStringCreateWithUTF8CString("length");
        JSValueRef lengthValue = JSObjectGetProperty(ctx, array, lengthName, exception);
        JSStringRelease(lengthName);
        if (*exception) return nullptr;
        double length = JSValueToNumber(ctx, lengthValue, exception);
        if (*exception) return nullptr;
        for (unsigned i = 0; i < length; ++i) {
            auto value = JSObjectGetPropertyAtIndex(ctx, array, i, exception);
            if (*exception || !appendPoint(value)) return nullptr;
        }
    %#else
    if (ARGC == 1 && ARGV[0]->IsArray()) {
        auto array = ARGV[0].As<v8::Array>();
        auto context = isolate->GetCurrentContext();
        for (uint32_t i = 0; i < array->Length(); ++i) {
            v8::Local<v8::Value> value;
            if (!array->Get(context, i).ToLocal(&value) || !appendPoint(value)) return nullptr;
        }
    %#endif
    } else {
        for (int i = 0; i < ARGC; ++i) {
            if (!appendPoint(ARGV[i])) return nullptr;
        }
    }
    return new pdg::Polygon(points);
END

METHOD_IMPL(Polygon, AddPoint)
    METHOD_SIGNATURE("adds a point to the end of the polygon", [this], 1, ([object Point const&] point));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_POINT_ARG(1, point);
    self->addPoint(point);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, AddSpline)
    METHOD_SIGNATURE("adds a spline curve to the polygon", [this], 1, ([object Spline*] spline, number uStep = 0.01));
    REQUIRE_ARG_MIN_COUNT(1);
    REQUIRE_CPP_OBJECT_ARG(1, spline, Spline);
    float uStep = 0.01f;
    if (ARGC >= 2 && !VALUE_IS_UNDEFINED(ARGV[1]) && !VALUE_IS_NULL(ARGV[1])) {
        REQUIRE_NUMBER_ARG(2, uStepArg);
        uStep = uStepArg;
    }
    self->addSpline(spline, uStep);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, InsertPoint)
    METHOD_SIGNATURE("inserts a point at the specified index", [this], 2, ([number uint] index, [object Point const&] point));
    REQUIRE_ARG_COUNT(2);
    REQUIRE_UINT32_ARG(1, index);
    REQUIRE_POINT_ARG(2, point);
    self->insertPoint(index, point);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, RemovePoint)
    METHOD_SIGNATURE("removes the point at the specified index", [this], 1, ([number uint] index));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_UINT32_ARG(1, index);
    try {
        self->removePoint(index);
    } catch (const std::out_of_range& e) {
        THROW_RANGE_ERR("Polygon::removePoint: index out of range");
    }
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, GetPointCount)
    METHOD_SIGNATURE("", [number uint], 0, ());
    REQUIRE_ARG_COUNT(0);
    size_t count = self->getPointCount();
    RETURN_UINT32(count);
    END

METHOD_IMPL(Polygon, GetPoint)
    METHOD_SIGNATURE("", [object Point], 1, ([number uint] index));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_UINT32_ARG(1, index);
    try {
        Point point = self->getPoint(index);
        RETURN_POINT(point);
    } catch (const std::out_of_range& e) {
        THROW_RANGE_ERR("Polygon::getPoint: index out of range");
    }
    END

METHOD_IMPL(Polygon, SetPoint)
    METHOD_SIGNATURE("sets the point at the specified index", [this], 2, ([number uint] index, [object Point const&] point));
    REQUIRE_ARG_COUNT(2);
    REQUIRE_UINT32_ARG(1, index);
    REQUIRE_POINT_ARG(2, point);
    try {
        self->setPoint(index, point);
        RETURN_THIS;
    } catch (const std::out_of_range& e) {
        THROW_RANGE_ERR("Polygon::setPoint: index out of range");
    }
    END

METHOD_IMPL(Polygon, ClearPoints)
    METHOD_SIGNATURE("removes all points from the polygon", [this], 0, ());
    REQUIRE_ARG_COUNT(0);
    self->clearPoints();
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, GetBounds)
    METHOD_SIGNATURE("", [object Rect], 0, ());
    REQUIRE_ARG_COUNT(0);
    Rect bounds = self->getBounds();
    RETURN_RECT(bounds);
    END

METHOD_IMPL(Polygon, CenterPoint)
    METHOD_SIGNATURE("", [object Point], 0, ());
    REQUIRE_ARG_COUNT(0);
    Point center = self->centerPoint();
    RETURN_POINT(center);
    END

METHOD_IMPL(Polygon, Contains)
    METHOD_SIGNATURE("", [boolean], 1, ([object Point const&] point));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_POINT_ARG(1, point);
    bool contains = self->contains(point);
    RETURN_BOOL(contains);
    END

METHOD_IMPL(Polygon, Empty)
    METHOD_SIGNATURE("", [boolean], 0, ());
    REQUIRE_ARG_COUNT(0);
    bool empty = self->empty();
    RETURN_BOOL(empty);
    END

METHOD_IMPL(Polygon, Equals)
    METHOD_SIGNATURE("", [boolean], 1, ([object Polygon const&] other));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_CPP_OBJECT_ARG(1, other, Polygon);
    RETURN_BOOL(*self == *other); // compare contents, not pointers
    END

METHOD_IMPL(Polygon, Move)
    METHOD_SIGNATURE("moves the polygon by the specified offset vector", [this], 1, ([object Offset const&] offset));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_OFFSET_ARG(1, offset);
    self->move(offset);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, MoveLeft)
    METHOD_SIGNATURE("moves the polygon left by the specified amount", [this], 1, (number delta));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_NUMBER_ARG(1, delta);
    self->moveLeft(delta);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, MoveRight)
    METHOD_SIGNATURE("moves the polygon right by the specified amount", [this], 1, (number delta));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_NUMBER_ARG(1, delta);
    self->moveRight(delta);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, MoveUp)
    METHOD_SIGNATURE("moves the polygon up by the specified amount", [this], 1, (number delta));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_NUMBER_ARG(1, delta);
    self->moveUp(delta);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, MoveDown)
    METHOD_SIGNATURE("moves the polygon down by the specified amount", [this], 1, (number delta));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_NUMBER_ARG(1, delta);
    self->moveDown(delta);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, MoveXTo)
    METHOD_SIGNATURE("moves the polygon to the specified x coordinate", [this], 1, (number x));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_NUMBER_ARG(1, x);
    self->moveXTo(x);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, MoveYTo)
    METHOD_SIGNATURE("moves the polygon to the specified y coordinate", [this], 1, (number y));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_NUMBER_ARG(1, y);
    self->moveYTo(y);
    RETURN_THIS;
    END

// @pdg-member {"name":"Polygon.moveTo","native_binding":{"overloads":[{"binding_name":"_moveToPoint","parameters":["point"],"signature":"pdg::Polygon&(const pdg::Point&)"},{"binding_name":"_moveToXY","parameters":["x","y"],"signature":"pdg::Polygon&(float, float)"}]}}
METHOD_IMPL(Polygon, MoveTo)
    METHOD_SIGNATURE("moves the polygon to the specified coordinates", [this], 2, ({[object Point const&] point|number x, number y}));
    REQUIRE_ARG_MIN_COUNT(1);
    pdg::Point point;
    auto isPoint = VALUE_IS_POINT(ARGV[0], point);
    if (!isPoint.has_value()) { RETURN_NULL; }
    if (*isPoint) {
        REQUIRE_ARG_COUNT(1);
        self->moveTo(point);
    } else {
        REQUIRE_ARG_COUNT(2);
        REQUIRE_NUMBER_ARG(1, x);
        REQUIRE_NUMBER_ARG(2, y);
        self->moveTo(x, y);
    }
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, Center)
    METHOD_SIGNATURE("centers the polygon at the specified point", [this], 1, ([object Point const&] point));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_POINT_ARG(1, point);
    self->center(point);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, Scale)
    METHOD_SIGNATURE("scales the polygon by the specified factor", [this], 1, (number factor));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_NUMBER_ARG(1, factor);
    self->scale(factor);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, HorzScale)
    METHOD_SIGNATURE("scales the polygon horizontally by the specified factor", [this], 1, (number factor));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_NUMBER_ARG(1, factor);
    self->horzScale(factor);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, VertScale)
    METHOD_SIGNATURE("scales the polygon vertically by the specified factor", [this], 1, (number factor));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_NUMBER_ARG(1, factor);
    self->vertScale(factor);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, ScaleAround)
    METHOD_SIGNATURE("scales the polygon around the specified center point", [this], 2, (number factor, [object Point const&] centerPoint));
    REQUIRE_ARG_COUNT(2);
    REQUIRE_NUMBER_ARG(1, factor);
    REQUIRE_POINT_ARG(2, centerPoint);
    self->scaleAround(factor, centerPoint);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, Rotate)
    METHOD_SIGNATURE("rotates the polygon by the specified angle in radians", [this], 1, (number radians));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_NUMBER_ARG(1, radians);
    self->rotate(radians);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, RotateAround)
    METHOD_SIGNATURE("rotates the polygon around the specified center point", [this], 2, (number radians, [object Point const&] centerPoint));
    REQUIRE_ARG_COUNT(2);
    REQUIRE_NUMBER_ARG(1, radians);
    REQUIRE_POINT_ARG(2, centerPoint);
    self->rotateAround(radians, centerPoint);
    RETURN_THIS;
    END

METHOD_IMPL(Polygon, Intersection)
    METHOD_SIGNATURE("", [object Polygon], 1, ([object Polygon const&] other));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_CPP_OBJECT_ARG(1, other, Polygon);
    Polygon* result = new Polygon(self->intersection(*other));
    RETURN_NEW_CPP_OBJECT(result, Polygon);
    END

METHOD_IMPL(Polygon, UnionWith)
    METHOD_SIGNATURE("", [object Polygon], 1, ([object Polygon const&] other));
    REQUIRE_ARG_COUNT(1);
    REQUIRE_CPP_OBJECT_ARG(1, other, Polygon);
    Polygon* result = new Polygon(self->unionWith(*other));
    RETURN_NEW_CPP_OBJECT(result, Polygon);
    END

CLEANUP_IMPL(Polygon)

#endif // !PDG_NO_GUI

} // namespace pdg

/* @pdg-member
{
  "name": "Polygon.Polygon",
  "type": "constructor",
  "params": [
    [],
    [
      {
        "name": "points",
        "type": "array object Point",
        "contract": {
          "items": {
            "type": "object Point"
          },
          "nullable": true
        }
      }
    ],
    [
      {
        "name": "points",
        "type": "array object Point",
        "rest": true
      }
    ]
  ],
  "returns": "object Polygon",
  "brief": "Create an empty polygon or copy its points."
}
*/


// @pdg-member {"name":"Polygon.addSpline","native_binding":{"allow_raw_pointers":true}}


// @pdg-member {"name":"Polygon.centerPoint","native_binding":{"binding_name":"_centerPointValue"}}


// @pdg-member {"name":"Polygon.center","native_binding":{"browser":{"registrations":[{"name":"_centerPoint","signature":"pdg::Polygon&(const pdg::Point&)"},{"name":"_centerRect","signature":"pdg::Polygon&(const pdg::Rect&)"}]}}}


// @pdg-member {"name":"Polygon.rotate","native_binding":{"signature":"pdg::Polygon&(float)"}}


// @pdg-member {"name":"Polygon.equals","native_binding":{"symbol":"pdg::Polygon::operator=="}}

// @pdg-class {"name":"Polygon","native_binding":{"browser":{"generate":true,"base":null,"constructors":[{"types":[]}],"support_bindings":[{"name":"isSelfIntersecting","symbol":"pdg::Polygon::isSelfIntersecting"}]}}}
