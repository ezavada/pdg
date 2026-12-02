// -----------------------------------------------
// This file automatically generated from:
//
//    $PDG_ROOT/src/bindings/common/graphics/drawing.cpp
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

    static bool s_Drawing_InNewFromCpp = false;

    void DrawingWrap::New(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = new DrawingWrap(args);
        objWrapper->Wrap(args.This());
        ;
        if (s_HaveSavedError)
        {
            s_HaveSavedError = false;
            v8::Local<v8::Value> s_err_ = v8::Local<v8::Value>::New(isolate, s_SavedError);
            isolate->ThrowException(s_err_);
        };
        { args.GetReturnValue().Set( args.This() ); return; };
    }
    v8::Local<v8::Object> DrawingWrap::NewFromCpp(v8::Isolate* isolate, Drawing* cppObj)
    {
        s_Drawing_InNewFromCpp = true;
        v8::EscapableHandleScope scope(isolate);
        v8::Local<v8::FunctionTemplate> constructor = v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_);
        v8::MaybeLocal<v8::Function> maybeFunc = constructor->GetFunction(isolate->GetCurrentContext());
        if (maybeFunc.IsEmpty())
        {
            s_Drawing_InNewFromCpp = false;
            return v8::Local<v8::Object>();
        }
        v8::Local<v8::Function> func = maybeFunc.ToLocalChecked();
        v8::MaybeLocal<v8::Object> maybeInstance = func->NewInstance(isolate->GetCurrentContext());
        if (maybeInstance.IsEmpty())
        {
            s_Drawing_InNewFromCpp = false;
            return v8::Local<v8::Object>();
        }
        v8::Local<v8::Object> instance = maybeInstance.ToLocalChecked();
        v8::Global<v8::Object> obj(isolate, instance);
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(instance);
        {
            [[maybe_unused]] v8::Local<v8::Object> obj = instance;
            cppObj->mDrawingScriptObj.Reset(isolate, obj); cppObj->mDrawingScriptObj.SetWeak();
        }
        DEBUG_ASSERT(objWrapper->cppPtr_ == 0, "NewFromCpp() already have C++ object!");
        if (objWrapper->cppPtr_) delete objWrapper->cppPtr_;
        objWrapper->cppPtr_ = cppObj;
        s_Drawing_InNewFromCpp = false;
        return scope.Escape(instance);
    }

    v8::Persistent<v8::FunctionTemplate> DrawingWrap::constructorTpl_;

    void DrawingWrap::Init(v8::Isolate* isolate, v8::Local<v8::Object> target)
    {

        static bool initialized = false;
        if (initialized)
        {
            return;
        }
        initialized = true;
        v8::Local<v8::FunctionTemplate> t = v8::FunctionTemplate::New(isolate, New);
        t->InstanceTemplate()->SetInternalFieldCount(1);
        v8::Local<v8::String> name_str = v8::String::NewFromUtf8(isolate, "Drawing").ToLocalChecked();
        t->SetClassName(name_str);
        constructorTpl_.Reset(isolate, t);
        v8::Local<v8::Signature> AddSoundEmitter_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AddSoundEmitter_Tpl =
            v8::FunctionTemplate::New(isolate, AddSoundEmitter, v8::Local<v8::Value>(), AddSoundEmitter_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addSoundEmitter").ToLocalChecked(), AddSoundEmitter_Tpl);
#ifndef PDG_NO_SOUND
        v8::Local<v8::Signature> CreateSoundInstance_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> CreateSoundInstance_Tpl =
            v8::FunctionTemplate::New(isolate, CreateSoundInstance, v8::Local<v8::Value>(), CreateSoundInstance_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "createSoundInstance").ToLocalChecked(), CreateSoundInstance_Tpl);
#endif
        v8::Local<v8::Signature> AddText_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AddText_Tpl =
            v8::FunctionTemplate::New(isolate, AddText, v8::Local<v8::Value>(), AddText_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addText").ToLocalChecked(), AddText_Tpl);
        v8::Local<v8::Signature> AddLine_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AddLine_Tpl =
            v8::FunctionTemplate::New(isolate, AddLine, v8::Local<v8::Value>(), AddLine_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addLine").ToLocalChecked(), AddLine_Tpl);
        v8::Local<v8::Signature> AddSpline_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AddSpline_Tpl =
            v8::FunctionTemplate::New(isolate, AddSpline, v8::Local<v8::Value>(), AddSpline_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addSpline").ToLocalChecked(), AddSpline_Tpl);
        v8::Local<v8::Signature> AddRect_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AddRect_Tpl =
            v8::FunctionTemplate::New(isolate, AddRect, v8::Local<v8::Value>(), AddRect_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addRect").ToLocalChecked(), AddRect_Tpl);
        v8::Local<v8::Signature> AddArc_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AddArc_Tpl =
            v8::FunctionTemplate::New(isolate, AddArc, v8::Local<v8::Value>(), AddArc_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addArc").ToLocalChecked(), AddArc_Tpl);
        v8::Local<v8::Signature> AddQuad_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AddQuad_Tpl =
            v8::FunctionTemplate::New(isolate, AddQuad, v8::Local<v8::Value>(), AddQuad_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addQuad").ToLocalChecked(), AddQuad_Tpl);
        v8::Local<v8::Signature> AddPolygon_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AddPolygon_Tpl =
            v8::FunctionTemplate::New(isolate, AddPolygon, v8::Local<v8::Value>(), AddPolygon_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addPolygon").ToLocalChecked(), AddPolygon_Tpl);
        v8::Local<v8::Signature> AddEllipse_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AddEllipse_Tpl =
            v8::FunctionTemplate::New(isolate, AddEllipse, v8::Local<v8::Value>(), AddEllipse_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addEllipse").ToLocalChecked(), AddEllipse_Tpl);
        v8::Local<v8::Signature> AddImage_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AddImage_Tpl =
            v8::FunctionTemplate::New(isolate, AddImage, v8::Local<v8::Value>(), AddImage_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addImage").ToLocalChecked(), AddImage_Tpl);
        v8::Local<v8::Signature> AddImageStrip_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AddImageStrip_Tpl =
            v8::FunctionTemplate::New(isolate, AddImageStrip, v8::Local<v8::Value>(), AddImageStrip_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addImageStrip").ToLocalChecked(), AddImageStrip_Tpl);
        v8::Local<v8::Signature> AddDrawing_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AddDrawing_Tpl =
            v8::FunctionTemplate::New(isolate, AddDrawing, v8::Local<v8::Value>(), AddDrawing_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addDrawing").ToLocalChecked(), AddDrawing_Tpl);
        v8::Local<v8::Signature> GetElementCount_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetElementCount_Tpl =
            v8::FunctionTemplate::New(isolate, GetElementCount, v8::Local<v8::Value>(), GetElementCount_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getElementCount").ToLocalChecked(), GetElementCount_Tpl);
        v8::Local<v8::Signature> GetElement_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetElement_Tpl =
            v8::FunctionTemplate::New(isolate, GetElement, v8::Local<v8::Value>(), GetElement_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getElement").ToLocalChecked(), GetElement_Tpl);
        v8::Local<v8::Signature> GetElementHitBy_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetElementHitBy_Tpl =
            v8::FunctionTemplate::New(isolate, GetElementHitBy, v8::Local<v8::Value>(), GetElementHitBy_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getElementHitBy").ToLocalChecked(), GetElementHitBy_Tpl);
        v8::Local<v8::Signature> GetBounds_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetBounds_Tpl =
            v8::FunctionTemplate::New(isolate, GetBounds, v8::Local<v8::Value>(), GetBounds_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getBounds").ToLocalChecked(), GetBounds_Tpl);
        v8::Local<v8::Signature> CenterPoint_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> CenterPoint_Tpl =
            v8::FunctionTemplate::New(isolate, CenterPoint, v8::Local<v8::Value>(), CenterPoint_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "centerPoint").ToLocalChecked(), CenterPoint_Tpl);
        v8::Local<v8::Signature> Empty_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Empty_Tpl =
            v8::FunctionTemplate::New(isolate, Empty, v8::Local<v8::Value>(), Empty_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "empty").ToLocalChecked(), Empty_Tpl);

        v8::Local<v8::Function> func = t->GetFunction(isolate->GetCurrentContext()).ToLocalChecked();
        target->Set(isolate->GetCurrentContext(), name_str, func).ToChecked();

    }

    DrawingWrap::DrawingWrap(const v8::FunctionCallbackInfo<v8::Value>& args) : cppPtr_(NULL)
    {
        {
            v8::TryCatch caught(args.GetIsolate());
            cppPtr_ = New_Drawing(args);
            if (caught.HasCaught()) { caught.ReThrow(); return; }
        }
        if (!cppPtr_ && !s_Drawing_InNewFromCpp)
        {
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                isolate->ThrowException(v8::Exception::Error(v8::String::NewFromUtf8Literal(isolate, "Failed to create " "Drawing" " instance")));
            };
        }
    }

    DrawingWrap::~DrawingWrap()
    {
        if (cppPtr_)
        {
            delete cppPtr_;
            cppPtr_ = NULL;
        }
    }

    Drawing* New_Drawing(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        if (s_Drawing_InNewFromCpp) return nullptr;
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        ;

        return nullptr;
    }

    void CleanupDrawingScriptObject(v8::UniquePersistent<v8::Object> &obj) { }

    void CreateDrawing(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        ;
        if (args.Length() != 0)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 0);
            return;
        };
        Drawing* drawing = Drawing::create();
        if (!drawing) { args.GetReturnValue().SetNull(); return; };
        { args.GetReturnValue().Set( DrawingWrap::NewFromCpp(isolate, drawing) ); return; };
        ;
    }

    void DrawingWrap::AddText(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 3)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 3);
            return;
        };
        if (!args[1 -1]->IsString())
        {
            v8_ThrowArgTypeException(isolate, 1, "a string  (""text"")");
            return;
        }
        v8::String::Utf8Value text_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
        const char* text = *text_Str;;pdg::Rect rect;
        auto rect_isRect = v8_ValueIsRect(isolate, args[2 -1], rect);
        if (!rect_isRect.has_value())
        {
            {
                args.GetReturnValue().SetNull(); return;
            };
        }
        if (!*rect_isRect)
        {
            v8_ThrowArgTypeException(isolate, 2, "Rect", *args[2 -1]);
            return;
        };
        Attributes* attrs = ExtractAttributes(args[3 -1]);
        if (!attrs)
        {
            std::ostringstream excpt_;
            excpt_ << "Expected Attributes or AnimatedAttributes";
            isolate->ThrowException( v8::Exception::TypeError( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
            {
                args.GetReturnValue().SetNull(); return;
            };
        };
        try
        {
            auto* result=self->addText(text,rect,*attrs);if (!result)
            {
                args.GetReturnValue().SetNull(); return;
            };
            if (result->mElementRefScriptObj.IsEmpty())
            {
                { args.GetReturnValue().Set( ElementRefWrap::NewFromCpp(isolate, result) ); return; };
            }
            else
            {
                v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mElementRefScriptObj );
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

    void DrawingWrap::AddLine(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 3)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 3);
            return;
        };
        pdg::Point from;
        auto from_isPoint = v8_ValueIsPoint(isolate, args[1 -1], from);
        if (!from_isPoint.has_value())
        {
            {
                args.GetReturnValue().SetNull(); return;
            };
        }
        if (!*from_isPoint)
        {
            v8_ThrowArgTypeException(isolate, 1, "Point", *args[1 -1]);
            return;
        };
        pdg::Point to;
        auto to_isPoint = v8_ValueIsPoint(isolate, args[2 -1], to);
        if (!to_isPoint.has_value())
        {
            {
                args.GetReturnValue().SetNull(); return;
            };
        }
        if (!*to_isPoint)
        {
            v8_ThrowArgTypeException(isolate, 2, "Point", *args[2 -1]);
            return;
        };

        Attributes* attrs = ExtractAttributes(args[3 -1]);
        if (!attrs)
        {
            std::ostringstream excpt_;
            excpt_ << "Expected Attributes or AnimatedAttributes";
            isolate->ThrowException( v8::Exception::TypeError( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
            {
                args.GetReturnValue().SetNull(); return;
            };
        };
        ElementRef* result = self->addLine(from, to, *attrs);
        if (!result) { args.GetReturnValue().SetNull(); return; };
        if (result->mElementRefScriptObj.IsEmpty())
        {
            { args.GetReturnValue().Set( ElementRefWrap::NewFromCpp(isolate, result) ); return; };
        }
        else
        {
            v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mElementRefScriptObj );
            { args.GetReturnValue().Set( obj__ ); return; };
        };
    }

    void DrawingWrap::AddSpline(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 2)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 2);
            return;
        };
        REQUIRE_CPP_OBJECT_ARG(1, spline, Spline);

        Attributes* attrs = ExtractAttributes(args[2 -1]);
        if (!attrs)
        {
            std::ostringstream excpt_;
            excpt_ << "Expected Attributes or AnimatedAttributes";
            isolate->ThrowException( v8::Exception::TypeError( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
            {
                args.GetReturnValue().SetNull(); return;
            };
        };
        ElementRef* result = self->addSpline(std::move(*spline), *attrs);
        if (!result) { args.GetReturnValue().SetNull(); return; };
        if (result->mElementRefScriptObj.IsEmpty())
        {
            { args.GetReturnValue().Set( ElementRefWrap::NewFromCpp(isolate, result) ); return; };
        }
        else
        {
            v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mElementRefScriptObj );
            { args.GetReturnValue().Set( obj__ ); return; };
        };
    }

    void DrawingWrap::AddRect(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 2)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 2);
            return;
        };
        pdg::Rect rect;
        auto rect_isRect = v8_ValueIsRect(isolate, args[1 -1], rect);
        if (!rect_isRect.has_value())
        {
            {
                args.GetReturnValue().SetNull(); return;
            };
        }
        if (!*rect_isRect)
        {
            v8_ThrowArgTypeException(isolate, 1, "Rect", *args[1 -1]);
            return;
        };

        Attributes* attrs = ExtractAttributes(args[2 -1]);
        if (!attrs)
        {
            std::ostringstream excpt_;
            excpt_ << "Expected Attributes or AnimatedAttributes";
            isolate->ThrowException( v8::Exception::TypeError( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
            {
                args.GetReturnValue().SetNull(); return;
            };
        };
        ElementRef* result = self->addRect(rect, *attrs);
        if (!result) { args.GetReturnValue().SetNull(); return; };
        if (result->mElementRefScriptObj.IsEmpty())
        {
            { args.GetReturnValue().Set( ElementRefWrap::NewFromCpp(isolate, result) ); return; };
        }
        else
        {
            v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mElementRefScriptObj );
            { args.GetReturnValue().Set( obj__ ); return; };
        };
    }

    void DrawingWrap::AddQuad(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 2)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 2);
            return;
        };
        pdg::Quad quad;
        auto quad_isQuad = v8_ValueIsQuad(isolate, args[1 -1], quad);
        if (!quad_isQuad.has_value())
        {
            {
                args.GetReturnValue().SetNull(); return;
            };
        }
        if (!*quad_isQuad)
        {
            v8_ThrowArgTypeException(isolate, 1, "Quad", *args[1 -1]);
            return;
        };

        Attributes* attrs = ExtractAttributes(args[2 -1]);
        if (!attrs)
        {
            std::ostringstream excpt_;
            excpt_ << "Expected Attributes or AnimatedAttributes";
            isolate->ThrowException( v8::Exception::TypeError( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
            {
                args.GetReturnValue().SetNull(); return;
            };
        };
        ElementRef* result = self->addQuad(quad, *attrs);
        if (!result) { args.GetReturnValue().SetNull(); return; };
        if (result->mElementRefScriptObj.IsEmpty())
        {
            { args.GetReturnValue().Set( ElementRefWrap::NewFromCpp(isolate, result) ); return; };
        }
        else
        {
            v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mElementRefScriptObj );
            { args.GetReturnValue().Set( obj__ ); return; };
        };
    }

    void DrawingWrap::AddPolygon(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 2)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 2);
            return;
        };
        REQUIRE_CPP_OBJECT_ARG(1, polygon, Polygon);

        Attributes* attrs = ExtractAttributes(args[2 -1]);
        if (!attrs)
        {
            std::ostringstream excpt_;
            excpt_ << "Expected Attributes or AnimatedAttributes";
            isolate->ThrowException( v8::Exception::TypeError( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
            {
                args.GetReturnValue().SetNull(); return;
            };
        };
        ElementRef* result = self->addPolygon(std::move(*polygon), *attrs);
        if (!result) { args.GetReturnValue().SetNull(); return; };
        if (result->mElementRefScriptObj.IsEmpty())
        {
            { args.GetReturnValue().Set( ElementRefWrap::NewFromCpp(isolate, result) ); return; };
        }
        else
        {
            v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mElementRefScriptObj );
            { args.GetReturnValue().Set( obj__ ); return; };
        };
    }

    void DrawingWrap::AddEllipse(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 4)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 4);
            return;
        };
        pdg::Point center;
        auto center_isPoint = v8_ValueIsPoint(isolate, args[1 -1], center);
        if (!center_isPoint.has_value())
        {
            {
                args.GetReturnValue().SetNull(); return;
            };
        }
        if (!*center_isPoint)
        {
            v8_ThrowArgTypeException(isolate, 1, "Point", *args[1 -1]);
            return;
        };
        if (!args[2 -1]->IsNumber())
        {
            v8_ThrowArgTypeException(isolate, 2, "a number (""xRadius"")");
            return;
        }
        double xRadius = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
        if (!args[3 -1]->IsNumber())
        {
            v8_ThrowArgTypeException(isolate, 3, "a number (""yRadius"")");
            return;
        }
        double yRadius = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();

        Attributes* attrs = ExtractAttributes(args[4 -1]);
        if (!attrs)
        {
            std::ostringstream excpt_;
            excpt_ << "Expected Attributes or AnimatedAttributes";
            isolate->ThrowException( v8::Exception::TypeError( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
            {
                args.GetReturnValue().SetNull(); return;
            };
        };
        ElementRef* result = self->addEllipse(center, xRadius, yRadius, *attrs);
        if (!result) { args.GetReturnValue().SetNull(); return; };
        if (result->mElementRefScriptObj.IsEmpty())
        {
            { args.GetReturnValue().Set( ElementRefWrap::NewFromCpp(isolate, result) ); return; };
        }
        else
        {
            v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mElementRefScriptObj );
            { args.GetReturnValue().Set( obj__ ); return; };
        };
    }

    void DrawingWrap::AddArc(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 6)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 6);
            return;
        };
        pdg::Point center;
        auto center_isPoint = v8_ValueIsPoint(isolate, args[1 -1], center);
        if (!center_isPoint.has_value())
        {
            {
                args.GetReturnValue().SetNull(); return;
            };
        }
        if (!*center_isPoint)
        {
            v8_ThrowArgTypeException(isolate, 1, "Point", *args[1 -1]);
            return;
        };
        if (!args[2 -1]->IsNumber())
        {
            v8_ThrowArgTypeException(isolate, 2, "a number (""xRadius"")");
            return;
        }
        double xRadius = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
        if (!args[3 -1]->IsNumber())
        {
            v8_ThrowArgTypeException(isolate, 3, "a number (""yRadius"")");
            return;
        }
        double yRadius = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
        if (!args[4 -1]->IsNumber())
        {
            v8_ThrowArgTypeException(isolate, 4, "a number (""startAngle"")");
            return;
        }
        double startAngle = args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
        if (!args[5 -1]->IsNumber())
        {
            v8_ThrowArgTypeException(isolate, 5, "a number (""endAngle"")");
            return;
        }
        double endAngle = args[5 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();

        Attributes* attrs = ExtractAttributes(args[6 -1]);
        if (!attrs)
        {
            std::ostringstream excpt_;
            excpt_ << "Expected Attributes or AnimatedAttributes";
            isolate->ThrowException( v8::Exception::TypeError( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
            {
                args.GetReturnValue().SetNull(); return;
            };
        };
        ElementRef* result = self->addArc(center, xRadius, yRadius, startAngle, endAngle, *attrs);
        if (!result) { args.GetReturnValue().SetNull(); return; };
        if (result->mElementRefScriptObj.IsEmpty())
        {
            { args.GetReturnValue().Set( ElementRefWrap::NewFromCpp(isolate, result) ); return; };
        }
        else
        {
            v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mElementRefScriptObj );
            { args.GetReturnValue().Set( obj__ ); return; };
        };
    }

    void DrawingWrap::AddImage(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 3)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 3);
            return;
        };
        pdg::Rect rect;
        auto rect_isRect = v8_ValueIsRect(isolate, args[1 -1], rect);
        if (!rect_isRect.has_value())
        {
            {
                args.GetReturnValue().SetNull(); return;
            };
        }
        if (!*rect_isRect)
        {
            v8_ThrowArgTypeException(isolate, 1, "Rect", *args[1 -1]);
            return;
        };
        REQUIRE_CPP_OBJECT_ARG(2, image, Image);

        Attributes* attrs = ExtractAttributes(args[3 -1]);
        if (!attrs)
        {
            std::ostringstream excpt_;
            excpt_ << "Expected Attributes or AnimatedAttributes";
            isolate->ThrowException( v8::Exception::TypeError( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
            {
                args.GetReturnValue().SetNull(); return;
            };
        };
        ElementRef* result = self->addImage(rect, *image, *attrs);
        if (!result) { args.GetReturnValue().SetNull(); return; };
        if (result->mElementRefScriptObj.IsEmpty())
        {
            { args.GetReturnValue().Set( ElementRefWrap::NewFromCpp(isolate, result) ); return; };
        }
        else
        {
            v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mElementRefScriptObj );
            { args.GetReturnValue().Set( obj__ ); return; };
        };
    }

    void DrawingWrap::AddImageStrip(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 3)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 3);
            return;
        };
        pdg::Rect rect;
        auto rect_isRect = v8_ValueIsRect(isolate, args[1 -1], rect);
        if (!rect_isRect.has_value())
        {
            {
                args.GetReturnValue().SetNull(); return;
            };
        }
        if (!*rect_isRect)
        {
            v8_ThrowArgTypeException(isolate, 1, "Rect", *args[1 -1]);
            return;
        };
        REQUIRE_CPP_OBJECT_ARG(2, imageStrip, ImageStrip);

        Attributes* attrs = ExtractAttributes(args[3 -1]);
        if (!attrs)
        {
            std::ostringstream excpt_;
            excpt_ << "Expected Attributes or AnimatedAttributes";
            isolate->ThrowException( v8::Exception::TypeError( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
            {
                args.GetReturnValue().SetNull(); return;
            };
        };
        ElementRef* result = self->addImageStrip(rect, *imageStrip, *attrs);
        if (!result) { args.GetReturnValue().SetNull(); return; };
        if (result->mElementRefScriptObj.IsEmpty())
        {
            { args.GetReturnValue().Set( ElementRefWrap::NewFromCpp(isolate, result) ); return; };
        }
        else
        {
            v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mElementRefScriptObj );
            { args.GetReturnValue().Set( obj__ ); return; };
        };
    }

    void DrawingWrap::AddDrawing(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 3)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 3);
            return;
        };
        pdg::Rect rect;
        auto rect_isRect = v8_ValueIsRect(isolate, args[1 -1], rect);
        if (!rect_isRect.has_value())
        {
            {
                args.GetReturnValue().SetNull(); return;
            };
        }
        if (!*rect_isRect)
        {
            v8_ThrowArgTypeException(isolate, 1, "Rect", *args[1 -1]);
            return;
        };
        REQUIRE_CPP_OBJECT_ARG(2, drawing, Drawing);

        Attributes* attrs = ExtractAttributes(args[3 -1]);
        if (!attrs)
        {
            std::ostringstream excpt_;
            excpt_ << "Expected Attributes or AnimatedAttributes";
            isolate->ThrowException( v8::Exception::TypeError( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }
            ())));
            {
                args.GetReturnValue().SetNull(); return;
            };
        };
        try
        {
            ElementRef* result = self->addDrawing(rect, *drawing, *attrs);
            if (!result) { args.GetReturnValue().SetNull(); return; };
            if (result->mElementRefScriptObj.IsEmpty())
            {
                { args.GetReturnValue().Set( ElementRefWrap::NewFromCpp(isolate, result) ); return; };
            }
            else
            {
                v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mElementRefScriptObj );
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
            }())));
        }
    }

    void DrawingWrap::GetElementCount(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 0)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 0);
            return;
        };
        size_t count = self->getElementCount();
        { args.GetReturnValue().Set( v8::Integer::NewFromUnsigned(isolate, count) ); return; };
    }

    void DrawingWrap::GetElement(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 1)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 1);
            return;
        };
        if (!args[1 -1]->IsNumber())
        {
            v8_ThrowArgTypeException(isolate, 1, "a number (""index"")");
            return;
        }
        unsigned long index = args[1 -1]->Uint32Value(isolate->GetCurrentContext()).ToChecked();
        try
        {
            ElementRef* result = self->getElement(index);
            if (!result) { args.GetReturnValue().SetNull(); return; };
            if (result->mElementRefScriptObj.IsEmpty())
            {
                { args.GetReturnValue().Set( ElementRefWrap::NewFromCpp(isolate, result) ); return; };
            }
            else
            {
                v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mElementRefScriptObj );
                { args.GetReturnValue().Set( obj__ ); return; };
            };
        }
        catch (const std::out_of_range& e)
        {
            std::ostringstream excpt_;
            excpt_ << "Drawing::getElement: index out of range";
            isolate->ThrowException( v8::Exception::RangeError( ([&]()
            {
                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                    return maybe.IsEmpty() ?
                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
            }())));
        }
    }

    void DrawingWrap::GetElementHitBy(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 1)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 1);
            return;
        };
        pdg::Point point;
        auto point_isPoint = v8_ValueIsPoint(isolate, args[1 -1], point);
        if (!point_isPoint.has_value())
        {
            {
                args.GetReturnValue().SetNull(); return;
            };
        }
        if (!*point_isPoint)
        {
            v8_ThrowArgTypeException(isolate, 1, "Point", *args[1 -1]);
            return;
        };
        ElementRef* result = self->getElementHitBy(point);
        if (!result) { args.GetReturnValue().SetNull(); return; };
        if (result->mElementRefScriptObj.IsEmpty())
        {
            { args.GetReturnValue().Set( ElementRefWrap::NewFromCpp(isolate, result) ); return; };
        }
        else
        {
            v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mElementRefScriptObj );
            { args.GetReturnValue().Set( obj__ ); return; };
        };
    }

    void DrawingWrap::GetBounds(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 0)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 0);
            return;
        };
        Rect bounds = self->getBounds();
        { args.GetReturnValue().Set( v8_MakeJavascriptRect(isolate, bounds) ); return; };
    }

    void DrawingWrap::CenterPoint(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 0)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 0);
            return;
        };
        Point center = self->centerPoint();
        { args.GetReturnValue().Set( v8_MakeJavascriptPoint(isolate, center) ); return; };
    }

    void DrawingWrap::Empty(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        if (args.Length() != 0)
        {
            v8_ThrowArgCountException(isolate, args.Length(), 0);
            return;
        };
        bool empty = self->empty();
        { args.GetReturnValue().Set( v8::Boolean::New(isolate, empty) ); return; };
    }

#ifndef PDG_NO_SOUND

    void DrawingWrap::CreateSoundInstance(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        try
        {
            Scene* scene=nullptr;if(args.Length()>0 && !args[0]->IsNull())
            {
                REQUIRE_CPP_OBJECT_ARG(1,selected,Scene);scene=selected;
            }auto* instance=self->createSoundInstance(scene);
#ifdef PDG_USING_V8
            { args.GetReturnValue().Set( AnimatedBaseWrap::NewFromCpp(isolate,instance) ); return; };
#else
            { args.GetReturnValue().Set( AnimatedBase_newFromCpp(ctx,instance) ); return; };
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
#endif

    void DrawingWrap::AddSoundEmitter(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        DrawingWrap* objWrapper = jswrap::ObjectWrap::Unwrap<DrawingWrap>(args.This());
        Drawing* self = dynamic_cast<Drawing*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            REQUIRE_OBJECT_ARG(1, options);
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
                auto value=getSoundOption("name");if(!value->IsUndefined())
                {
                    if(!value->IsString())throw std::invalid_argument("Expected string sound field: name");v8::String::Utf8Value text_Str(isolate, value->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* text = *text_Str;;definition.name=text;
                }
            }
            {
                auto value=getSoundOption("resource");if(!value->IsUndefined())
                {
                    if(!value->IsString())throw std::invalid_argument("Expected string sound field: resource");v8::String::Utf8Value text_Str(isolate, value->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* text = *text_Str;;definition.resource=text;
                }
            }
            {
                auto value=getSoundOption("group");if(!value->IsUndefined())
                {
                    if(!value->IsString())throw std::invalid_argument("Expected string sound field: group");v8::String::Utf8Value text_Str(isolate, value->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* text = *text_Str;;definition.group=text;
                }
            }
            {
                auto value=getSoundOption("script");if(!value->IsUndefined())
                {
                    if(!value->IsString())throw std::invalid_argument("Expected string sound field: script");v8::String::Utf8Value text_Str(isolate, value->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* text = *text_Str;;definition.script=text;
                }
            }
            {
                auto value=getSoundOption("x");if(!value->IsUndefined())
                {
                    if(!value->IsNumber())throw std::invalid_argument("Expected numeric sound field: x");const double number=value->NumberValue(isolate->GetCurrentContext()).ToChecked();definition.x=number;
                }
            }
            {
                auto value=getSoundOption("y");if(!value->IsUndefined())
                {
                    if(!value->IsNumber())throw std::invalid_argument("Expected numeric sound field: y");const double number=value->NumberValue(isolate->GetCurrentContext()).ToChecked();definition.y=number;
                }
            }
            {
                auto value=getSoundOption("volume");if(!value->IsUndefined())
                {
                    if(!value->IsNumber())throw std::invalid_argument("Expected numeric sound field: volume");const double number=value->NumberValue(isolate->GetCurrentContext()).ToChecked();definition.volume=number;
                }
            }
            {
                auto value=getSoundOption("pitch");if(!value->IsUndefined())
                {
                    if(!value->IsNumber())throw std::invalid_argument("Expected numeric sound field: pitch");const double number=value->NumberValue(isolate->GetCurrentContext()).ToChecked();definition.pitch=number;
                }
            }
            {
                auto value=getSoundOption("pan");if(!value->IsUndefined())
                {
                    if(!value->IsNumber())throw std::invalid_argument("Expected numeric sound field: pan");const double number=value->NumberValue(isolate->GetCurrentContext()).ToChecked();definition.pan=number;
                }
            }
            {
                auto value=getSoundOption("from");if(!value->IsUndefined())
                {
                    if(!value->IsNumber())throw std::invalid_argument("Expected numeric sound field: from");const double number=value->NumberValue(isolate->GetCurrentContext()).ToChecked();definition.from=number;
                }
            }
            {
                auto value=getSoundOption("length");if(!value->IsUndefined())
                {
                    if(!value->IsNumber())throw std::invalid_argument("Expected numeric sound field: length");const double number=value->NumberValue(isolate->GetCurrentContext()).ToChecked();definition.length=number;
                }
            }
            {
                auto value=getSoundOption("pausePolicy");if(!value->IsUndefined())
                {
                    if(!value->IsNumber())throw std::invalid_argument("Expected numeric sound field: pausePolicy");const double number=value->NumberValue(isolate->GetCurrentContext()).ToChecked();if(!std::isfinite(number) || number!=std::floor(number) || number<0 || number>2)throw std::invalid_argument("Expected sound enum field: pausePolicy");definition.pausePolicy=number;
                }
            }
            {
                auto value=getSoundOption("spatialMode");if(!value->IsUndefined())
                {
                    if(!value->IsNumber())throw std::invalid_argument("Expected numeric sound field: spatialMode");const double number=value->NumberValue(isolate->GetCurrentContext()).ToChecked();if(!std::isfinite(number) || number!=std::floor(number) || number<0 || number>2)throw std::invalid_argument("Expected sound enum field: spatialMode");definition.spatialMode=number;
                }
            }
            {
                auto value=getSoundOption("looping");if(!value->IsUndefined())
                {
                    if(!value->IsBoolean())throw std::invalid_argument("Expected boolean sound field: looping");definition.looping=value->BooleanValue(isolate);
                }
            }
            {
                auto value=getSoundOption("startOnActivation");if(!value->IsUndefined())
                {
                    if(!value->IsBoolean())throw std::invalid_argument("Expected boolean sound field: startOnActivation");definition.startOnActivation=value->BooleanValue(isolate);
                }
            }
            {
                auto value=getSoundOption("distanceGain");if(!value->IsUndefined())
                {
                    if(!value->IsBoolean())throw std::invalid_argument("Expected boolean sound field: distanceGain");definition.distanceGain=value->BooleanValue(isolate);
                }
            }
            {
                auto value=getSoundOption("automaticPan");if(!value->IsUndefined())
                {
                    if(!value->IsBoolean())throw std::invalid_argument("Expected boolean sound field: automaticPan");definition.automaticPan=value->BooleanValue(isolate);
                }
            }
            {
                auto value=getSoundOption("doppler");if(!value->IsUndefined())
                {
                    if(!value->IsBoolean())throw std::invalid_argument("Expected boolean sound field: doppler");definition.doppler=value->BooleanValue(isolate);
                }
            }
            {
                auto value=getSoundOption("finishOneShot");if(!value->IsUndefined())
                {
                    if(!value->IsBoolean())throw std::invalid_argument("Expected boolean sound field: finishOneShot");definition.finishOneShot=value->BooleanValue(isolate);
                }
            }
            {
                auto value=getSoundOption("playbackRate");if(!value->IsUndefined())
                {
                    if(!value->IsNumber())throw std::invalid_argument("Expected numeric sound field: playbackRate");definition.playbackRate=value->NumberValue(isolate->GetCurrentContext()).ToChecked();
                }
            }
            {
                auto value=getSoundOption("followAnimClock");if(!value->IsUndefined())
                {
                    if(!value->IsBoolean())throw std::invalid_argument("Expected boolean sound field: followAnimClock");definition.followAnimClock=value->BooleanValue(isolate);
                }
            }
            definition.validate();;auto* result=self->addSoundEmitter(definition);if (!result) { args.GetReturnValue().SetNull(); return; };
            if (result->mElementRefScriptObj.IsEmpty())
            {
                { args.GetReturnValue().Set( ElementRefWrap::NewFromCpp(isolate, result) ); return; };
            }
            else
            {
                v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mElementRefScriptObj );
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

}
