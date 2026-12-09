// -----------------------------------------------
// This file automatically generated from:
//
//    $PDG_ROOT/src/bindings/common/animation/animated.cpp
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
#include "pdg/sys/animationrecorder.h"
#include "../../common/animation/particle_trail_options.h"

namespace pdg
{

    float customEasing0(double ut, float b, float c, double ud)
    {
        return CallScriptEasingFunc(0, ut, b, c, ud);
    }

    float customEasing1(double ut, float b, float c, double ud)
    {
        return CallScriptEasingFunc(1, ut, b, c, ud);
    }

    float customEasing2(double ut, float b, float c, double ud)
    {
        return CallScriptEasingFunc(2, ut, b, c, ud);
    }

    float customEasing3(double ut, float b, float c, double ud)
    {
        return CallScriptEasingFunc(3, ut, b, c, ud);
    }

    float customEasing4(double ut, float b, float c, double ud)
    {
        return CallScriptEasingFunc(4, ut, b, c, ud);
    }

    float customEasing5(double ut, float b, float c, double ud)
    {
        return CallScriptEasingFunc(5, ut, b, c, ud);
    }

    float customEasing6(double ut, float b, float c, double ud)
    {
        return CallScriptEasingFunc(6, ut, b, c, ud);
    }

    float customEasing7(double ut, float b, float c, double ud)
    {
        return CallScriptEasingFunc(7, ut, b, c, ud);
    }

    float customEasing8(double ut, float b, float c, double ud)
    {
        return CallScriptEasingFunc(8, ut, b, c, ud);
    }

    float customEasing9(double ut, float b, float c, double ud)
    {
        return CallScriptEasingFunc(9, ut, b, c, ud);
    }

#ifdef PDG_USING_JAVASCRIPT_CORE
    static void AnimatedBase_finalize(JSObjectRef object)
    {
        auto* value=static_cast<AnimatedBase*>(JSObjectGetPrivate(object));
        if(value) { value->mAnimatedScriptObj=nullptr; value->release(); }
        JSObjectSetPrivate(object,nullptr);
    }
#endif
    static bool s_AnimatedBase_InNewFromCpp = false;

    void AnimatedBaseWrap::New(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = new AnimatedBaseWrap(args);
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
    v8::Local<v8::Object> AnimatedBaseWrap::NewFromCpp(v8::Isolate* isolate, AnimatedBase* cppObj)
    {
        s_AnimatedBase_InNewFromCpp = true;
        v8::EscapableHandleScope scope(isolate);
        v8::Local<v8::FunctionTemplate> constructor = v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_);
        v8::MaybeLocal<v8::Function> maybeFunc = constructor->GetFunction(isolate->GetCurrentContext());
        if (maybeFunc.IsEmpty())
        {
            s_AnimatedBase_InNewFromCpp = false;
            return v8::Local<v8::Object>();
        }
        v8::Local<v8::Function> func = maybeFunc.ToLocalChecked();
        v8::MaybeLocal<v8::Object> maybeInstance = func->NewInstance(isolate->GetCurrentContext());
        if (maybeInstance.IsEmpty())
        {
            s_AnimatedBase_InNewFromCpp = false;
            return v8::Local<v8::Object>();
        }
        v8::Local<v8::Object> instance = maybeInstance.ToLocalChecked();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(instance);
        { [[maybe_unused]] v8::Local<v8::Object> obj = instance; cppObj->mAnimatedScriptObj.Reset(isolate, obj); cppObj->mAnimatedScriptObj.SetWeak(); cppObj->addRef(); }
        DEBUG_ASSERT(objWrapper->cppPtr_ == 0, "NewFromCpp() already have C++ object!");
        if (objWrapper->cppPtr_) objWrapper->cppPtr_->release();
        objWrapper->cppPtr_ = cppObj;
        s_AnimatedBase_InNewFromCpp = false;
        return scope.Escape(instance);
    }

    v8::Persistent<v8::FunctionTemplate> AnimatedBaseWrap::constructorTpl_;

    void AnimatedBaseWrap::Init(v8::Isolate* isolate, v8::Local<v8::Object> target)
    {

        static bool initialized = false;
        if (initialized)
        {
            return;
        }
        initialized = true;
        v8::Local<v8::FunctionTemplate> t = v8::FunctionTemplate::New(isolate, New);
        t->InstanceTemplate()->SetInternalFieldCount(1);
        v8::Local<v8::String> name_str = v8::String::NewFromUtf8(isolate, "Animated").ToLocalChecked();
        t->SetClassName(name_str);
        constructorTpl_.Reset(isolate, t);
        v8::Local<v8::Signature> PlayScript_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> PlayScript_Tpl =
            v8::FunctionTemplate::New(isolate, PlayScript, v8::Local<v8::Value>(), PlayScript_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "playScript").ToLocalChecked(), PlayScript_Tpl);
        v8::Local<v8::Signature> Batch_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Batch_Tpl =
            v8::FunctionTemplate::New(isolate, Batch, v8::Local<v8::Value>(), Batch_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "batch").ToLocalChecked(), Batch_Tpl);
        v8::Local<v8::Signature> EndBatch_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> EndBatch_Tpl =
            v8::FunctionTemplate::New(isolate, EndBatch, v8::Local<v8::Value>(), EndBatch_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "endBatch").ToLocalChecked(), EndBatch_Tpl);
        v8::Local<v8::Signature> Series_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Series_Tpl =
            v8::FunctionTemplate::New(isolate, Series, v8::Local<v8::Value>(), Series_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "series").ToLocalChecked(), Series_Tpl);
        v8::Local<v8::Signature> EndSeries_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> EndSeries_Tpl =
            v8::FunctionTemplate::New(isolate, EndSeries, v8::Local<v8::Value>(), EndSeries_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "endSeries").ToLocalChecked(), EndSeries_Tpl);
        v8::Local<v8::Signature> AndAlso_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AndAlso_Tpl =
            v8::FunctionTemplate::New(isolate, AndAlso, v8::Local<v8::Value>(), AndAlso_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "andAlso").ToLocalChecked(), AndAlso_Tpl);
        v8::Local<v8::Signature> Stagger_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Stagger_Tpl =
            v8::FunctionTemplate::New(isolate, Stagger, v8::Local<v8::Value>(), Stagger_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stagger").ToLocalChecked(), Stagger_Tpl);
        v8::Local<v8::Signature> RegisterAnimatedValue_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> RegisterAnimatedValue_Tpl =
            v8::FunctionTemplate::New(isolate, RegisterAnimatedValue, v8::Local<v8::Value>(), RegisterAnimatedValue_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "registerAnimatedValue").ToLocalChecked(), RegisterAnimatedValue_Tpl);
        v8::Local<v8::Signature> UnregisterAnimatedValue_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> UnregisterAnimatedValue_Tpl =
            v8::FunctionTemplate::New(isolate, UnregisterAnimatedValue, v8::Local<v8::Value>(), UnregisterAnimatedValue_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "unregisterAnimatedValue").ToLocalChecked(), UnregisterAnimatedValue_Tpl);
        v8::Local<v8::Signature> AnimateValueTo_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AnimateValueTo_Tpl =
            v8::FunctionTemplate::New(isolate, AnimateValueTo, v8::Local<v8::Value>(), AnimateValueTo_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "animateValueTo").ToLocalChecked(), AnimateValueTo_Tpl);
        v8::Local<v8::Signature> AnimateValueBy_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AnimateValueBy_Tpl =
            v8::FunctionTemplate::New(isolate, AnimateValueBy, v8::Local<v8::Value>(), AnimateValueBy_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "animateValueBy").ToLocalChecked(), AnimateValueBy_Tpl);
        v8::Local<v8::Signature> StaggerOptions_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> StaggerOptions_Tpl =
            v8::FunctionTemplate::New(isolate, StaggerOptions, v8::Local<v8::Value>(), StaggerOptions_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "_staggerOptions").ToLocalChecked(), StaggerOptions_Tpl);
        v8::Local<v8::Signature> Mark_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Mark_Tpl =
            v8::FunctionTemplate::New(isolate, Mark, v8::Local<v8::Value>(), Mark_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "mark").ToLocalChecked(), Mark_Tpl);
        v8::Local<v8::Signature> JumpToMark_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> JumpToMark_Tpl =
            v8::FunctionTemplate::New(isolate, JumpToMark, v8::Local<v8::Value>(), JumpToMark_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "jumpToMark").ToLocalChecked(), JumpToMark_Tpl);
        v8::Local<v8::Signature> ScriptOn_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ScriptOn_Tpl =
            v8::FunctionTemplate::New(isolate, ScriptOn, v8::Local<v8::Value>(), ScriptOn_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "on").ToLocalChecked(), ScriptOn_Tpl);
        v8::Local<v8::Signature> TriggerEvent_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> TriggerEvent_Tpl =
            v8::FunctionTemplate::New(isolate, TriggerEvent, v8::Local<v8::Value>(), TriggerEvent_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "triggerEvent").ToLocalChecked(), TriggerEvent_Tpl);
        v8::Local<v8::Signature> OnStarted_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> OnStarted_Tpl =
            v8::FunctionTemplate::New(isolate, OnStarted, v8::Local<v8::Value>(), OnStarted_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onStarted").ToLocalChecked(), OnStarted_Tpl);
        v8::Local<v8::Signature> OnFinished_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> OnFinished_Tpl =
            v8::FunctionTemplate::New(isolate, OnFinished, v8::Local<v8::Value>(), OnFinished_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onFinished").ToLocalChecked(), OnFinished_Tpl);
        v8::Local<v8::Signature> OnScriptFinished_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> OnScriptFinished_Tpl =
            v8::FunctionTemplate::New(isolate, OnScriptFinished, v8::Local<v8::Value>(), OnScriptFinished_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onScriptFinished").ToLocalChecked(), OnScriptFinished_Tpl);
        v8::Local<v8::Signature> OnMark_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> OnMark_Tpl =
            v8::FunctionTemplate::New(isolate, OnMark, v8::Local<v8::Value>(), OnMark_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onMark").ToLocalChecked(), OnMark_Tpl);
        v8::Local<v8::Signature> OnYoyo_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> OnYoyo_Tpl =
            v8::FunctionTemplate::New(isolate, OnYoyo, v8::Local<v8::Value>(), OnYoyo_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onYoyo").ToLocalChecked(), OnYoyo_Tpl);
        v8::Local<v8::Signature> OnRepeat_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> OnRepeat_Tpl =
            v8::FunctionTemplate::New(isolate, OnRepeat, v8::Local<v8::Value>(), OnRepeat_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onRepeat").ToLocalChecked(), OnRepeat_Tpl);
        v8::Local<v8::Signature> OnUntilFired_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> OnUntilFired_Tpl =
            v8::FunctionTemplate::New(isolate, OnUntilFired, v8::Local<v8::Value>(), OnUntilFired_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onUntilFired").ToLocalChecked(), OnUntilFired_Tpl);
        v8::Local<v8::Signature> When_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> When_Tpl =
            v8::FunctionTemplate::New(isolate, When, v8::Local<v8::Value>(), When_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "when").ToLocalChecked(), When_Tpl);
        v8::Local<v8::Signature> Otherwise_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Otherwise_Tpl =
            v8::FunctionTemplate::New(isolate, Otherwise, v8::Local<v8::Value>(), Otherwise_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "otherwise").ToLocalChecked(), Otherwise_Tpl);
        v8::Local<v8::Signature> EndWhen_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> EndWhen_Tpl =
            v8::FunctionTemplate::New(isolate, EndWhen, v8::Local<v8::Value>(), EndWhen_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "endWhen").ToLocalChecked(), EndWhen_Tpl);
        v8::Local<v8::Signature> EndOtherwise_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> EndOtherwise_Tpl =
            v8::FunctionTemplate::New(isolate, EndOtherwise, v8::Local<v8::Value>(), EndOtherwise_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "endOtherwise").ToLocalChecked(), EndOtherwise_Tpl);
        v8::Local<v8::Signature> Until_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Until_Tpl =
            v8::FunctionTemplate::New(isolate, Until, v8::Local<v8::Value>(), Until_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "until").ToLocalChecked(), Until_Tpl);
        v8::Local<v8::Signature> Yoyo_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Yoyo_Tpl =
            v8::FunctionTemplate::New(isolate, Yoyo, v8::Local<v8::Value>(), Yoyo_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "yoyo").ToLocalChecked(), Yoyo_Tpl);
        v8::Local<v8::Signature> Repeat_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Repeat_Tpl =
            v8::FunctionTemplate::New(isolate, Repeat, v8::Local<v8::Value>(), Repeat_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "repeat").ToLocalChecked(), Repeat_Tpl);
        v8::Local<v8::Signature> Diminish_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Diminish_Tpl =
            v8::FunctionTemplate::New(isolate, Diminish, v8::Local<v8::Value>(), Diminish_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "diminish").ToLocalChecked(), Diminish_Tpl);
        v8::Local<v8::Signature> Increase_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Increase_Tpl =
            v8::FunctionTemplate::New(isolate, Increase, v8::Local<v8::Value>(), Increase_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "increase").ToLocalChecked(), Increase_Tpl);
        v8::Local<v8::Signature> SlowDown_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SlowDown_Tpl =
            v8::FunctionTemplate::New(isolate, SlowDown, v8::Local<v8::Value>(), SlowDown_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "slowDown").ToLocalChecked(), SlowDown_Tpl);
        v8::Local<v8::Signature> SpeedUp_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SpeedUp_Tpl =
            v8::FunctionTemplate::New(isolate, SpeedUp, v8::Local<v8::Value>(), SpeedUp_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "speedUp").ToLocalChecked(), SpeedUp_Tpl);
        v8::Local<v8::Signature> StopIt_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> StopIt_Tpl =
            v8::FunctionTemplate::New(isolate, StopIt, v8::Local<v8::Value>(), StopIt_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopIt").ToLocalChecked(), StopIt_Tpl);
        v8::Local<v8::Signature> RestartIt_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> RestartIt_Tpl =
            v8::FunctionTemplate::New(isolate, RestartIt, v8::Local<v8::Value>(), RestartIt_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "restartIt").ToLocalChecked(), RestartIt_Tpl);
        v8::Local<v8::Signature> PauseIt_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> PauseIt_Tpl =
            v8::FunctionTemplate::New(isolate, PauseIt, v8::Local<v8::Value>(), PauseIt_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "pauseIt").ToLocalChecked(), PauseIt_Tpl);
        v8::Local<v8::Signature> ResumeIt_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ResumeIt_Tpl =
            v8::FunctionTemplate::New(isolate, ResumeIt, v8::Local<v8::Value>(), ResumeIt_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "resumeIt").ToLocalChecked(), ResumeIt_Tpl);
        v8::Local<v8::Signature> GetBoundingBox_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetBoundingBox_Tpl =
            v8::FunctionTemplate::New(isolate, GetBoundingBox, v8::Local<v8::Value>(), GetBoundingBox_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getBoundingBox").ToLocalChecked(), GetBoundingBox_Tpl);
        v8::Local<v8::Signature> GetRotatedBounds_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetRotatedBounds_Tpl =
            v8::FunctionTemplate::New(isolate, GetRotatedBounds, v8::Local<v8::Value>(), GetRotatedBounds_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getRotatedBounds").ToLocalChecked(), GetRotatedBounds_Tpl);
        v8::Local<v8::Signature> GetLocation_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetLocation_Tpl =
            v8::FunctionTemplate::New(isolate, GetLocation, v8::Local<v8::Value>(), GetLocation_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getLocation").ToLocalChecked(), GetLocation_Tpl);
        v8::Local<v8::Signature> GetMovement_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetMovement_Tpl =
            v8::FunctionTemplate::New(isolate, GetMovement, v8::Local<v8::Value>(), GetMovement_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getMovement").ToLocalChecked(), GetMovement_Tpl);
        v8::Local<v8::Signature> GetSize_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetSize_Tpl =
            v8::FunctionTemplate::New(isolate, GetSize, v8::Local<v8::Value>(), GetSize_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getSize").ToLocalChecked(), GetSize_Tpl);
        v8::Local<v8::Signature> GetWidth_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetWidth_Tpl =
            v8::FunctionTemplate::New(isolate, GetWidth, v8::Local<v8::Value>(), GetWidth_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getWidth").ToLocalChecked(), GetWidth_Tpl);
        v8::Local<v8::Signature> GetHeight_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetHeight_Tpl =
            v8::FunctionTemplate::New(isolate, GetHeight, v8::Local<v8::Value>(), GetHeight_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getHeight").ToLocalChecked(), GetHeight_Tpl);
        v8::Local<v8::Signature> GetScale_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetScale_Tpl =
            v8::FunctionTemplate::New(isolate, GetScale, v8::Local<v8::Value>(), GetScale_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getScale").ToLocalChecked(), GetScale_Tpl);
        v8::Local<v8::Signature> GetStretching_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetStretching_Tpl =
            v8::FunctionTemplate::New(isolate, GetStretching, v8::Local<v8::Value>(), GetStretching_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getStretching").ToLocalChecked(), GetStretching_Tpl);
        v8::Local<v8::Signature> GetRotation_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetRotation_Tpl =
            v8::FunctionTemplate::New(isolate, GetRotation, v8::Local<v8::Value>(), GetRotation_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getRotation").ToLocalChecked(), GetRotation_Tpl);
        v8::Local<v8::Signature> GetCenterOffset_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetCenterOffset_Tpl =
            v8::FunctionTemplate::New(isolate, GetCenterOffset, v8::Local<v8::Value>(), GetCenterOffset_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getCenterOffset").ToLocalChecked(), GetCenterOffset_Tpl);
        v8::Local<v8::Signature> GetSpin_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetSpin_Tpl =
            v8::FunctionTemplate::New(isolate, GetSpin, v8::Local<v8::Value>(), GetSpin_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getSpin").ToLocalChecked(), GetSpin_Tpl);
        v8::Local<v8::Signature> SetLocation_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetLocation_Tpl =
            v8::FunctionTemplate::New(isolate, SetLocation, v8::Local<v8::Value>(), SetLocation_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setLocation").ToLocalChecked(), SetLocation_Tpl);
        v8::Local<v8::Signature> MoveTo_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> MoveTo_Tpl =
            v8::FunctionTemplate::New(isolate, MoveTo, v8::Local<v8::Value>(), MoveTo_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "moveTo").ToLocalChecked(), MoveTo_Tpl);
        v8::Local<v8::Signature> MoveBy_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> MoveBy_Tpl =
            v8::FunctionTemplate::New(isolate, MoveBy, v8::Local<v8::Value>(), MoveBy_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "moveBy").ToLocalChecked(), MoveBy_Tpl);
        v8::Local<v8::Signature> SetMovement_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetMovement_Tpl =
            v8::FunctionTemplate::New(isolate, SetMovement, v8::Local<v8::Value>(), SetMovement_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setMovement").ToLocalChecked(), SetMovement_Tpl);
        v8::Local<v8::Signature> ChangeMovementTo_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ChangeMovementTo_Tpl =
            v8::FunctionTemplate::New(isolate, ChangeMovementTo, v8::Local<v8::Value>(), ChangeMovementTo_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeMovementTo").ToLocalChecked(), ChangeMovementTo_Tpl);
        v8::Local<v8::Signature> ChangeMovementBy_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ChangeMovementBy_Tpl =
            v8::FunctionTemplate::New(isolate, ChangeMovementBy, v8::Local<v8::Value>(), ChangeMovementBy_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeMovementBy").ToLocalChecked(), ChangeMovementBy_Tpl);
        v8::Local<v8::Signature> SetSize_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetSize_Tpl =
            v8::FunctionTemplate::New(isolate, SetSize, v8::Local<v8::Value>(), SetSize_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setSize").ToLocalChecked(), SetSize_Tpl);
        v8::Local<v8::Signature> ChangeCenterOffsetTo_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ChangeCenterOffsetTo_Tpl =
            v8::FunctionTemplate::New(isolate, ChangeCenterOffsetTo, v8::Local<v8::Value>(), ChangeCenterOffsetTo_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeCenterOffsetTo").ToLocalChecked(), ChangeCenterOffsetTo_Tpl);
        v8::Local<v8::Signature> ChangeCenterOffsetBy_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ChangeCenterOffsetBy_Tpl =
            v8::FunctionTemplate::New(isolate, ChangeCenterOffsetBy, v8::Local<v8::Value>(), ChangeCenterOffsetBy_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeCenterOffsetBy").ToLocalChecked(), ChangeCenterOffsetBy_Tpl);
        v8::Local<v8::Signature> SetWidth_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetWidth_Tpl =
            v8::FunctionTemplate::New(isolate, SetWidth, v8::Local<v8::Value>(), SetWidth_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setWidth").ToLocalChecked(), SetWidth_Tpl);
        v8::Local<v8::Signature> SetHeight_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetHeight_Tpl =
            v8::FunctionTemplate::New(isolate, SetHeight, v8::Local<v8::Value>(), SetHeight_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setHeight").ToLocalChecked(), SetHeight_Tpl);
        v8::Local<v8::Signature> SetRotation_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetRotation_Tpl =
            v8::FunctionTemplate::New(isolate, SetRotation, v8::Local<v8::Value>(), SetRotation_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setRotation").ToLocalChecked(), SetRotation_Tpl);
        v8::Local<v8::Signature> SetSpin_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetSpin_Tpl =
            v8::FunctionTemplate::New(isolate, SetSpin, v8::Local<v8::Value>(), SetSpin_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setSpin").ToLocalChecked(), SetSpin_Tpl);
        v8::Local<v8::Signature> SetGrowing_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetGrowing_Tpl =
            v8::FunctionTemplate::New(isolate, SetGrowing, v8::Local<v8::Value>(), SetGrowing_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setGrowing").ToLocalChecked(), SetGrowing_Tpl);
        v8::Local<v8::Signature> SetStretching_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetStretching_Tpl =
            v8::FunctionTemplate::New(isolate, SetStretching, v8::Local<v8::Value>(), SetStretching_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setStretching").ToLocalChecked(), SetStretching_Tpl);
        v8::Local<v8::Signature> SetScale_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetScale_Tpl =
            v8::FunctionTemplate::New(isolate, SetScale, v8::Local<v8::Value>(), SetScale_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setScale").ToLocalChecked(), SetScale_Tpl);
        v8::Local<v8::Signature> ChangeSpinTo_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ChangeSpinTo_Tpl =
            v8::FunctionTemplate::New(isolate, ChangeSpinTo, v8::Local<v8::Value>(), ChangeSpinTo_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeSpinTo").ToLocalChecked(), ChangeSpinTo_Tpl);
        v8::Local<v8::Signature> ChangeSpinBy_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ChangeSpinBy_Tpl =
            v8::FunctionTemplate::New(isolate, ChangeSpinBy, v8::Local<v8::Value>(), ChangeSpinBy_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeSpinBy").ToLocalChecked(), ChangeSpinBy_Tpl);
        v8::Local<v8::Signature> ChangeGrowingTo_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ChangeGrowingTo_Tpl =
            v8::FunctionTemplate::New(isolate, ChangeGrowingTo, v8::Local<v8::Value>(), ChangeGrowingTo_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeGrowingTo").ToLocalChecked(), ChangeGrowingTo_Tpl);
        v8::Local<v8::Signature> ChangeGrowingBy_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ChangeGrowingBy_Tpl =
            v8::FunctionTemplate::New(isolate, ChangeGrowingBy, v8::Local<v8::Value>(), ChangeGrowingBy_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeGrowingBy").ToLocalChecked(), ChangeGrowingBy_Tpl);
        v8::Local<v8::Signature> ChangeStretchingTo_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ChangeStretchingTo_Tpl =
            v8::FunctionTemplate::New(isolate, ChangeStretchingTo, v8::Local<v8::Value>(), ChangeStretchingTo_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeStretchingTo").ToLocalChecked(), ChangeStretchingTo_Tpl);
        v8::Local<v8::Signature> ChangeStretchingBy_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ChangeStretchingBy_Tpl =
            v8::FunctionTemplate::New(isolate, ChangeStretchingBy, v8::Local<v8::Value>(), ChangeStretchingBy_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeStretchingBy").ToLocalChecked(), ChangeStretchingBy_Tpl);
        v8::Local<v8::Signature> ChangeScaleTo_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ChangeScaleTo_Tpl =
            v8::FunctionTemplate::New(isolate, ChangeScaleTo, v8::Local<v8::Value>(), ChangeScaleTo_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeScaleTo").ToLocalChecked(), ChangeScaleTo_Tpl);
        v8::Local<v8::Signature> ChangeScaleBy_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ChangeScaleBy_Tpl =
            v8::FunctionTemplate::New(isolate, ChangeScaleBy, v8::Local<v8::Value>(), ChangeScaleBy_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeScaleBy").ToLocalChecked(), ChangeScaleBy_Tpl);
        v8::Local<v8::Signature> Grow_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Grow_Tpl =
            v8::FunctionTemplate::New(isolate, Grow, v8::Local<v8::Value>(), Grow_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "grow").ToLocalChecked(), Grow_Tpl);
        v8::Local<v8::Signature> Stretch_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Stretch_Tpl =
            v8::FunctionTemplate::New(isolate, Stretch, v8::Local<v8::Value>(), Stretch_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stretch").ToLocalChecked(), Stretch_Tpl);
        v8::Local<v8::Signature> ResizeBy_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ResizeBy_Tpl =
            v8::FunctionTemplate::New(isolate, ResizeBy, v8::Local<v8::Value>(), ResizeBy_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "resizeBy").ToLocalChecked(), ResizeBy_Tpl);
        v8::Local<v8::Signature> ResizeTo_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ResizeTo_Tpl =
            v8::FunctionTemplate::New(isolate, ResizeTo, v8::Local<v8::Value>(), ResizeTo_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "resizeTo").ToLocalChecked(), ResizeTo_Tpl);
        v8::Local<v8::Signature> RotateBy_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> RotateBy_Tpl =
            v8::FunctionTemplate::New(isolate, RotateBy, v8::Local<v8::Value>(), RotateBy_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "rotateBy").ToLocalChecked(), RotateBy_Tpl);
        v8::Local<v8::Signature> RotateTo_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> RotateTo_Tpl =
            v8::FunctionTemplate::New(isolate, RotateTo, v8::Local<v8::Value>(), RotateTo_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "rotateTo").ToLocalChecked(), RotateTo_Tpl);
        v8::Local<v8::Signature> SetCenterOffset_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetCenterOffset_Tpl =
            v8::FunctionTemplate::New(isolate, SetCenterOffset, v8::Local<v8::Value>(), SetCenterOffset_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setCenterOffset").ToLocalChecked(), SetCenterOffset_Tpl);
        v8::Local<v8::Signature> SetFlipX_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetFlipX_Tpl =
            v8::FunctionTemplate::New(isolate, SetFlipX, v8::Local<v8::Value>(), SetFlipX_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setFlipX").ToLocalChecked(), SetFlipX_Tpl);
        v8::Local<v8::Signature> SetFlipY_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> SetFlipY_Tpl =
            v8::FunctionTemplate::New(isolate, SetFlipY, v8::Local<v8::Value>(), SetFlipY_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setFlipY").ToLocalChecked(), SetFlipY_Tpl);
        v8::Local<v8::Signature> StopMovement_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> StopMovement_Tpl =
            v8::FunctionTemplate::New(isolate, StopMovement, v8::Local<v8::Value>(), StopMovement_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopMovement").ToLocalChecked(), StopMovement_Tpl);
        v8::Local<v8::Signature> StopSpinning_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> StopSpinning_Tpl =
            v8::FunctionTemplate::New(isolate, StopSpinning, v8::Local<v8::Value>(), StopSpinning_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopSpinning").ToLocalChecked(), StopSpinning_Tpl);
        v8::Local<v8::Signature> StopGrowing_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> StopGrowing_Tpl =
            v8::FunctionTemplate::New(isolate, StopGrowing, v8::Local<v8::Value>(), StopGrowing_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopGrowing").ToLocalChecked(), StopGrowing_Tpl);
        v8::Local<v8::Signature> StopStretching_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> StopStretching_Tpl =
            v8::FunctionTemplate::New(isolate, StopStretching, v8::Local<v8::Value>(), StopStretching_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopStretching").ToLocalChecked(), StopStretching_Tpl);
        v8::Local<v8::Signature> PauseSchedule_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> PauseSchedule_Tpl =
            v8::FunctionTemplate::New(isolate, PauseSchedule, v8::Local<v8::Value>(), PauseSchedule_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "pauseSchedule").ToLocalChecked(), PauseSchedule_Tpl);
        v8::Local<v8::Signature> ResumeSchedule_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ResumeSchedule_Tpl =
            v8::FunctionTemplate::New(isolate, ResumeSchedule, v8::Local<v8::Value>(), ResumeSchedule_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "resumeSchedule").ToLocalChecked(), ResumeSchedule_Tpl);
        v8::Local<v8::Signature> CancelSchedule_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> CancelSchedule_Tpl =
            v8::FunctionTemplate::New(isolate, CancelSchedule, v8::Local<v8::Value>(), CancelSchedule_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "cancelSchedule").ToLocalChecked(), CancelSchedule_Tpl);
        v8::Local<v8::Signature> FlipX_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> FlipX_Tpl =
            v8::FunctionTemplate::New(isolate, FlipX, v8::Local<v8::Value>(), FlipX_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "flipX").ToLocalChecked(), FlipX_Tpl);
        v8::Local<v8::Signature> FlipY_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> FlipY_Tpl =
            v8::FunctionTemplate::New(isolate, FlipY, v8::Local<v8::Value>(), FlipY_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "flipY").ToLocalChecked(), FlipY_Tpl);
        v8::Local<v8::Signature> AndThen_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AndThen_Tpl =
            v8::FunctionTemplate::New(isolate, AndThen, v8::Local<v8::Value>(), AndThen_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "andThen").ToLocalChecked(), AndThen_Tpl);
        v8::Local<v8::Signature> IsFlippedX_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> IsFlippedX_Tpl =
            v8::FunctionTemplate::New(isolate, IsFlippedX, v8::Local<v8::Value>(), IsFlippedX_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "isFlippedX").ToLocalChecked(), IsFlippedX_Tpl);
        v8::Local<v8::Signature> IsFlippedY_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> IsFlippedY_Tpl =
            v8::FunctionTemplate::New(isolate, IsFlippedY, v8::Local<v8::Value>(), IsFlippedY_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "isFlippedY").ToLocalChecked(), IsFlippedY_Tpl);
        v8::Local<v8::Signature> IsSchedulePaused_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> IsSchedulePaused_Tpl =
            v8::FunctionTemplate::New(isolate, IsSchedulePaused, v8::Local<v8::Value>(), IsSchedulePaused_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "isSchedulePaused").ToLocalChecked(), IsSchedulePaused_Tpl);
        v8::Local<v8::Signature> HasScheduledAnimations_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> HasScheduledAnimations_Tpl =
            v8::FunctionTemplate::New(isolate, HasScheduledAnimations, v8::Local<v8::Value>(), HasScheduledAnimations_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "hasScheduledAnimations").ToLocalChecked(), HasScheduledAnimations_Tpl);
        v8::Local<v8::Signature> Wait_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> Wait_Tpl =
            v8::FunctionTemplate::New(isolate, Wait, v8::Local<v8::Value>(), Wait_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "wait").ToLocalChecked(), Wait_Tpl);
        v8::Local<v8::Signature> AddAnimationHelper_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> AddAnimationHelper_Tpl =
            v8::FunctionTemplate::New(isolate, AddAnimationHelper, v8::Local<v8::Value>(), AddAnimationHelper_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addAnimationHelper").ToLocalChecked(), AddAnimationHelper_Tpl);
        v8::Local<v8::Signature> RemoveAnimationHelper_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> RemoveAnimationHelper_Tpl =
            v8::FunctionTemplate::New(isolate, RemoveAnimationHelper, v8::Local<v8::Value>(), RemoveAnimationHelper_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "removeAnimationHelper").ToLocalChecked(), RemoveAnimationHelper_Tpl);
        v8::Local<v8::Signature> ClearAnimationHelpers_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> ClearAnimationHelpers_Tpl =
            v8::FunctionTemplate::New(isolate, ClearAnimationHelpers, v8::Local<v8::Value>(), ClearAnimationHelpers_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "clearAnimationHelpers").ToLocalChecked(), ClearAnimationHelpers_Tpl);
#ifndef PDG_NO_SOUND
        v8::Local<v8::Signature> GetDrawingSoundEmitter_Sig = v8::Signature::New(isolate, t);
        v8::Local<v8::FunctionTemplate> GetDrawingSoundEmitter_Tpl =
            v8::FunctionTemplate::New(isolate, GetDrawingSoundEmitter, v8::Local<v8::Value>(), GetDrawingSoundEmitter_Sig);
        t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getDrawingSoundEmitter").ToLocalChecked(), GetDrawingSoundEmitter_Tpl);
#endif
        v8::Local<v8::Function> func = t->GetFunction(isolate->GetCurrentContext()).ToLocalChecked();
        target->Set(isolate->GetCurrentContext(), name_str, func).ToChecked();

    }

    void AnimatedBaseWrap::PlayScript(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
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
            const char* name = *name_Str;;
            self->playScript(name); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::Batch(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->batch(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::EndBatch(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->endBatch(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::Series(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->series(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::EndSeries(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->endSeries(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::AndAlso(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->andAlso(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::Stagger(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""intervalSeconds"")");
                return;
            }
            double intervalSeconds = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            self->stagger(intervalSeconds); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::RegisterAnimatedValue(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 3)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 3);
                return;
            };
            if (!args[1 -1]->IsString())
            {
                v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                return;
            }
            v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
            const char* name = *name_Str;; if (!args[2 -1]->IsFunction())
            {
                v8_ThrowArgTypeException(isolate, 2, "a function (""getter"")");
                return;
            }
            v8::Local<v8::Function> getter = v8::Local<v8::Function>::Cast(args[2 -1]);; if (!args[3 -1]->IsFunction())
            {
                v8_ThrowArgTypeException(isolate, 3, "a function (""setter"")");
                return;
            }
            v8::Local<v8::Function> setter = v8::Local<v8::Function>::Cast(args[3 -1]);;
            RegisterScriptAnimatedValue(*self,name,getter,setter); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::UnregisterAnimatedValue(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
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
            const char* name = *name_Str;; self->unregisterAnimatedValue(name); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::AnimateValueTo(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 3)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 3, true);
                return;
            };
            if(args.Length()>4)
            {
                if (args.Length() != 4)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 4);
                    return;
                };
            }
            if (!args[1 -1]->IsString())
            {
                v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                return;
            }
            v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
            const char* name = *name_Str;; if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""value"")");
                return;
            }
            double value = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""seconds"")");
                return;
            }
            double seconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 4 && !args[4 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if(!std::isfinite(easingValue) || easingValue!=std::floor(easingValue) || easingValue<0 || easingValue>=NUM_EASING_FUNCTIONS || !gEasingFunctions[int(easingValue)]) throw std::invalid_argument("Invalid easing constant");
            self->animateValueTo(name,value,seconds,gEasingFunctions[int(easingValue)]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::AnimateValueBy(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 3)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 3, true);
                return;
            };
            if(args.Length()>4)
            {
                if (args.Length() != 4)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 4);
                    return;
                };
            }
            if (!args[1 -1]->IsString())
            {
                v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                return;
            }
            v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
            const char* name = *name_Str;; if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""value"")");
                return;
            }
            double value = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""seconds"")");
                return;
            }
            double seconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 4 && !args[4 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if(!std::isfinite(easingValue) || easingValue!=std::floor(easingValue) || easingValue<0 || easingValue>=NUM_EASING_FUNCTIONS || !gEasingFunctions[int(easingValue)]) throw std::invalid_argument("Invalid easing constant");
            self->animateValueBy(name,value,seconds,gEasingFunctions[int(easingValue)]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::StaggerOptions(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 6)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 6);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""seconds"")");
                return;
            }
            double seconds = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""rows"")");
                return;
            }
            unsigned long rows = args[2 -1]->Uint32Value(isolate->GetCurrentContext()).ToChecked(); if (!args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""columns"")");
                return;
            }
            unsigned long columns = args[3 -1]->Uint32Value(isolate->GetCurrentContext()).ToChecked(); if (!args[4 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 4, "a number (""origin"")");
                return;
            }
            long origin = args[4 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked(); if (!args[5 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 5, "a number (""index"")");
                return;
            }
            unsigned long index = args[5 -1]->Uint32Value(isolate->GetCurrentContext()).ToChecked(); if (!args[6 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 6, "a number (""easing"")");
                return;
            }
            long easing = args[6 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();
            if(easing<0 || easing>=NUM_EASING_FUNCTIONS || !gEasingFunctions[easing]) throw std::invalid_argument("Invalid easing constant");
            self->staggerOptions(seconds,rows,columns,origin,index,gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::Mark(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if(args.Length()>2)
            {
                if (args.Length() != 2)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 2);
                    return;
                };
            }
            if (!args[1 -1]->IsString())
            {
                v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                return;
            }
            v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
            const char* name = *name_Str;;
            if (args.Length() >= 2 && !args[2 -1]->IsBoolean())
            {
                v8_ThrowArgTypeException(isolate, 2, "a boolean (""saveState"")");
                return;
            }
            bool saveState = (args.Length()<2) ? true : args[2 -1]->BooleanValue(isolate);;
            self->mark(name, saveState); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::JumpToMark(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if(args.Length()>2)
            {
                if (args.Length() != 2)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 2);
                    return;
                };
            }
            if (!args[1 -1]->IsString())
            {
                v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                return;
            }
            v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
            const char* name = *name_Str;;
            if (args.Length() >= 2 && !args[2 -1]->IsBoolean())
            {
                v8_ThrowArgTypeException(isolate, 2, "a boolean (""restoreState"")");
                return;
            }
            bool restoreState = (args.Length()<2) ? true : args[2 -1]->BooleanValue(isolate);;
            self->jumpToMark(name, restoreState); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::When(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsFunction())
            {
                v8_ThrowArgTypeException(isolate, 1, "a function (""evaluator"")");
                return;
            }
            v8::Local<v8::Function> evaluator = v8::Local<v8::Function>::Cast(args[1 -1]);;
            self->when(MakeAnimationEvaluator(evaluator)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::ScriptOn(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
            ;
            if (args.Length() != 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2);
                return;
            };
            if (!args[1 -1]->IsString())
            {
                v8_ThrowArgTypeException(isolate, 1, "a string  (""event"")");
                return;
            }
            v8::String::Utf8Value event_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
            const char* event = *event_Str;;
            if (!args[2 -1]->IsFunction())
            {
                v8_ThrowArgTypeException(isolate, 2, "a function (""handler"")");
                return;
            }
            v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[2 -1]);;
            self->on(event, MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::OnStarted(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
            ;
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsFunction())
            {
                v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                return;
            }
            v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
            self->onStarted(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::TriggerEvent(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
            ;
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
            const char* name = *name_Str;;
            self->triggerEvent(name); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::OnFinished(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
            ;
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsFunction())
            {
                v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                return;
            }
            v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
            self->onFinished(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::OnScriptFinished(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
            ;
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsFunction())
            {
                v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                return;
            }
            v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
            self->onScriptFinished(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::OnMark(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
            ;
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsFunction())
            {
                v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                return;
            }
            v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
            self->onMark(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::OnYoyo(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
            ;
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsFunction())
            {
                v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                return;
            }
            v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
            self->onYoyo(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::OnRepeat(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
            ;
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsFunction())
            {
                v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                return;
            }
            v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
            self->onRepeat(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::OnUntilFired(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
            ;
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsFunction())
            {
                v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                return;
            }
            v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
            self->onUntilFired(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::Otherwise(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->otherwise(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::EndWhen(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->endWhen(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::EndOtherwise(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->endOtherwise(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::Until(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsFunction())
            {
                v8_ThrowArgTypeException(isolate, 1, "a function (""evaluator"")");
                return;
            }
            v8::Local<v8::Function> evaluator = v8::Local<v8::Function>::Cast(args[1 -1]);;
            self->until(MakeAnimationEvaluator(evaluator)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::Yoyo(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->yoyo(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::Repeat(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0, true);
                return;
            };
            if (args.Length()>1)
            {
                if (args.Length() != 1)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 1);
                    return;
                };
            }
            if (args.Length() >= 1 && !args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""countValue"")");
                return;
            }
            double countValue = (args.Length()<1) ? -1 : args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (args.Length() && (!std::isfinite(countValue) || countValue<0 || countValue>INT32_MAX || std::floor(countValue)!=countValue)) throw std::invalid_argument("Repeat count must be a nonnegative integer");
            self->repeat(static_cast<int>(countValue)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::Diminish(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                return;
            };
            if (args.Length()>3)
            {
                if (args.Length() != 3)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 3);
                    return;
                };
            }
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                return;
            }
            double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""seconds"")");
                return;
            }
            double seconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 3 && !args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""easing"")");
                return;
            }
            long easing = (args.Length()<3) ? 0 : args[3 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();;
            self->diminish(factor, seconds, easingIdToFunc(easing)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::Increase(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                return;
            };
            if (args.Length()>3)
            {
                if (args.Length() != 3)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 3);
                    return;
                };
            }
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                return;
            }
            double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""seconds"")");
                return;
            }
            double seconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 3 && !args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""easing"")");
                return;
            }
            long easing = (args.Length()<3) ? 0 : args[3 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();;
            self->increase(factor, seconds, easingIdToFunc(easing)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::SlowDown(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                return;
            };
            if (args.Length()>3)
            {
                if (args.Length() != 3)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 3);
                    return;
                };
            }
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                return;
            }
            double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""seconds"")");
                return;
            }
            double seconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 3 && !args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""easing"")");
                return;
            }
            long easing = (args.Length()<3) ? 0 : args[3 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();;
            self->slowDown(factor, seconds, easingIdToFunc(easing)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::SpeedUp(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                return;
            };
            if (args.Length()>3)
            {
                if (args.Length() != 3)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 3);
                    return;
                };
            }
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                return;
            }
            double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""seconds"")");
                return;
            }
            double seconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 3 && !args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""easing"")");
                return;
            }
            long easing = (args.Length()<3) ? 0 : args[3 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();;
            self->speedUp(factor, seconds, easingIdToFunc(easing)); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::StopIt(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->stopIt(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::RestartIt(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->restartIt(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::PauseIt(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->pauseIt(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::ResumeIt(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->resumeIt(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::GetBoundingBox(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            pdg::Rect value=self->getBoundingBox(); { args.GetReturnValue().Set( v8_MakeJavascriptRect(isolate, value) ); return; };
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

    void AnimatedBaseWrap::GetRotatedBounds(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            pdg::RotatedRect value=self->getRotatedBounds(); { args.GetReturnValue().Set( v8_MakeJavascriptRect(isolate, value) ); return; };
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

    void AnimatedBaseWrap::GetLocation(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            pdg::Point value=self->getLocation(); { args.GetReturnValue().Set( v8_MakeJavascriptPoint(isolate, value) ); return; };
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

    void AnimatedBaseWrap::GetMovement(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            pdg::Offset value=self->getMovement(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

    void AnimatedBaseWrap::GetSize(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            pdg::Offset value=self->getSize(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

    void AnimatedBaseWrap::GetWidth(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            double value=self->getWidth(); { args.GetReturnValue().Set( v8::Number::New(isolate, value) ); return; };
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

    void AnimatedBaseWrap::GetHeight(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            double value=self->getHeight(); { args.GetReturnValue().Set( v8::Number::New(isolate, value) ); return; };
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

    void AnimatedBaseWrap::GetScale(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            pdg::Offset value=self->getScale(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

    void AnimatedBaseWrap::GetStretching(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            pdg::Offset value=self->getStretching(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

    void AnimatedBaseWrap::GetRotation(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            double value=self->getRotation(); { args.GetReturnValue().Set( v8::Number::New(isolate, value) ); return; };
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

    void AnimatedBaseWrap::GetCenterOffset(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            pdg::Offset value=self->getCenterOffset(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

    void AnimatedBaseWrap::GetSpin(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            double value=self->getSpin(); { args.GetReturnValue().Set( v8::Number::New(isolate, value) ); return; };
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

    void AnimatedBaseWrap::SetLocation(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            pdg::Point value;
            auto isPoint = v8_ValueIsPoint(isolate, args[0], value);
            if (!isPoint.has_value())
            {
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            if (*isPoint)
            {
                if (args.Length() != 1)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 1);
                    return;
                };
                self->setLocation(value); { args.GetReturnValue().Set( args.This() ); return; };
            }
            else
            {
                if (!args[1 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                    return;
                }
                double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                    return;
                }
                double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() != 2)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 2);
                    return;
                };
                self->setLocation(x, y); { args.GetReturnValue().Set( args.This() ); return; };
            }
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

    void AnimatedBaseWrap::MoveTo(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            pdg::Point value;
            auto isPoint = v8_ValueIsPoint(isolate, args[0], value);
            if (!isPoint.has_value())
            {
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            if (*isPoint)
            {
                if (args.Length() == 1)
                {
                    self->moveTo(value);
                    {
                        args.GetReturnValue().Set( args.This() ); return;
                    };
                }
                if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                    return;
                }
                double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                    return;
                }
                double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an integer easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                const int easing = static_cast<int>(easingValue);
                if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                {
                    std::ostringstream excpt_;
                    excpt_ << "Unknown easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                self->moveTo(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
            }
            else
            {
                if (!args[1 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                    return;
                }
                double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                    return;
                }
                double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() == 2)
                {
                    self->moveTo(x, y);
                    {
                        args.GetReturnValue().Set( args.This() ); return;
                    };
                }
                if (!args[3 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                    return;
                }
                double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                    return;
                }
                double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an integer easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                const int easing = static_cast<int>(easingValue);
                if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                {
                    std::ostringstream excpt_;
                    excpt_ << "Unknown easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                self->moveTo(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
            }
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

    void AnimatedBaseWrap::MoveBy(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            pdg::Offset value;
            auto converted = v8_ValueIsOffset(isolate, args[0], value);
            if (!converted.has_value())
            {
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            if (*converted)
            {
                if (args.Length() == 1)
                {
                    self->moveBy(value);
                    {
                        args.GetReturnValue().Set( args.This() ); return;
                    };
                }
                if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                    return;
                }
                double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                    return;
                }
                double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an integer easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                const int easing = static_cast<int>(easingValue);
                if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                {
                    std::ostringstream excpt_;
                    excpt_ << "Unknown easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                self->moveBy(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
            }
            else
            {
                if (!args[1 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                    return;
                }
                double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                    return;
                }
                double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() == 2)
                {
                    self->moveBy(x, y);
                    {
                        args.GetReturnValue().Set( args.This() ); return;
                    };
                }
                if (!args[3 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                    return;
                }
                double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                    return;
                }
                double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an integer easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                const int easing = static_cast<int>(easingValue);
                if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                {
                    std::ostringstream excpt_;
                    excpt_ << "Unknown easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                self->moveBy(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
            }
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

    void AnimatedBaseWrap::SetMovement(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            pdg::Vector value;
            auto converted = v8_ValueIsVector(isolate, args[0], value);
            if (!converted.has_value())
            {
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            if (*converted)
            {
                if (args.Length() != 1)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 1);
                    return;
                };
                self->setMovement(value); { args.GetReturnValue().Set( args.This() ); return; };
            }
            else
            {
                if (!args[1 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 1, "a number (""xPerSecond"")");
                    return;
                }
                double xPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""yPerSecond"")");
                    return;
                }
                double yPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() != 2)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 2);
                    return;
                };
                self->setMovement(xPerSecond, yPerSecond); { args.GetReturnValue().Set( args.This() ); return; };
            }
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

    void AnimatedBaseWrap::ChangeMovementTo(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            pdg::Vector value;
            auto converted = v8_ValueIsVector(isolate, args[0], value);
            if (!converted.has_value())
            {
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            if (*converted)
            {
                if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                    return;
                }
                double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                    return;
                }
                double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an integer easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                const int easing = static_cast<int>(easingValue);
                if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                {
                    std::ostringstream excpt_;
                    excpt_ << "Unknown easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                self->changeMovementTo(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
            }
            else
            {
                if (!args[1 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 1, "a number (""xPerSecond"")");
                    return;
                }
                double xPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""yPerSecond"")");
                    return;
                }
                double yPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (!args[3 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                    return;
                }
                double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                    return;
                }
                double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::linearTween) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an integer easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                const int easing = static_cast<int>(easingValue);
                if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                {
                    std::ostringstream excpt_;
                    excpt_ << "Unknown easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                self->changeMovementTo(xPerSecond, yPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
            }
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

    void AnimatedBaseWrap::ChangeMovementBy(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            pdg::Vector value;
            auto converted = v8_ValueIsVector(isolate, args[0], value);
            if (!converted.has_value())
            {
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            if (*converted)
            {
                if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                    return;
                }
                double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                    return;
                }
                double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an integer easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                const int easing = static_cast<int>(easingValue);
                if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                {
                    std::ostringstream excpt_;
                    excpt_ << "Unknown easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                self->changeMovementBy(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
            }
            else
            {
                if (!args[1 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 1, "a number (""xPerSecond"")");
                    return;
                }
                double xPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""yPerSecond"")");
                    return;
                }
                double yPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (!args[3 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                    return;
                }
                double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                    return;
                }
                double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::linearTween) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an integer easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                const int easing = static_cast<int>(easingValue);
                if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                {
                    std::ostringstream excpt_;
                    excpt_ << "Unknown easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                self->changeMovementBy(xPerSecond, yPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
            }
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

    void AnimatedBaseWrap::SetSize(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            pdg::Offset value;
            auto converted = v8_ValueIsOffset(isolate, args[0], value);
            if (!converted.has_value())
            {
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            if (*converted)
            {
                if (args.Length() != 1)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 1);
                    return;
                };
                self->setSize(value); { args.GetReturnValue().Set( args.This() ); return; };
            }
            else
            {
                if (!args[1 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 1, "a number (""width"")");
                    return;
                }
                double width = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""height"")");
                    return;
                }
                double height = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() != 2)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 2);
                    return;
                };
                self->setSize(width, height); { args.GetReturnValue().Set( args.This() ); return; };
            }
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

    void AnimatedBaseWrap::ChangeCenterOffsetTo(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            pdg::Offset value;
            auto converted = v8_ValueIsOffset(isolate, args[0], value);
            if (!converted.has_value())
            {
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            if (*converted)
            {
                if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                    return;
                }
                double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                    return;
                }
                double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an integer easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                const int easing = static_cast<int>(easingValue);
                if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                {
                    std::ostringstream excpt_;
                    excpt_ << "Unknown easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                self->changeCenterOffsetTo(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
            }
            else
            {
                if (!args[1 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                    return;
                }
                double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                    return;
                }
                double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (!args[3 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                    return;
                }
                double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                    return;
                }
                double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an integer easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                const int easing = static_cast<int>(easingValue);
                if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                {
                    std::ostringstream excpt_;
                    excpt_ << "Unknown easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                self->changeCenterOffsetTo(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
            }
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

    void AnimatedBaseWrap::ChangeCenterOffsetBy(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            pdg::Offset value;
            auto converted = v8_ValueIsOffset(isolate, args[0], value);
            if (!converted.has_value())
            {
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            if (*converted)
            {
                if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                    return;
                }
                double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                    return;
                }
                double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an integer easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                const int easing = static_cast<int>(easingValue);
                if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                {
                    std::ostringstream excpt_;
                    excpt_ << "Unknown easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                self->changeCenterOffsetBy(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
            }
            else
            {
                if (!args[1 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                    return;
                }
                double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                    return;
                }
                double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (!args[3 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                    return;
                }
                double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                    return;
                }
                double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an integer easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                const int easing = static_cast<int>(easingValue);
                if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                {
                    std::ostringstream excpt_;
                    excpt_ << "Unknown easing constant";
                    isolate->ThrowException( v8::Exception::RangeError( ([&]()
                    {
                        v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                            return maybe.IsEmpty() ?
                            v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                    }
                    ())));
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
                self->changeCenterOffsetBy(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
            }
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

    void AnimatedBaseWrap::SetWidth(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                return;
            }
            double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            self->setWidth(value); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::SetHeight(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                return;
            }
            double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            self->setHeight(value); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::SetRotation(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                return;
            }
            double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            self->setRotation(value); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::SetSpin(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                return;
            }
            double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            self->setSpin(value); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::SetGrowing(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                return;
            }
            double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            self->setGrowing(value); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::SetStretching(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""widthPerSecond"")");
                return;
            }
            double widthPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""heightPerSecond"")");
                return;
            }
            double heightPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() != 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2);
                return;
            };
            self->setStretching(widthPerSecond, heightPerSecond); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::SetScale(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                return;
            }
            double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (args.Length() >= 2 && !args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                return;
            }
            double y = (args.Length()<2) ? x : args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            self->setScale(x, y); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::ChangeSpinTo(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""radiansPerSecond"")");
                return;
            }
            double radiansPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 3 && !args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int easing = static_cast<int>(easingValue);
            if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
            {
                std::ostringstream excpt_;
                excpt_ << "Unknown easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            self->changeSpinTo(radiansPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::ChangeSpinBy(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""radiansPerSecond"")");
                return;
            }
            double radiansPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 3 && !args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int easing = static_cast<int>(easingValue);
            if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
            {
                std::ostringstream excpt_;
                excpt_ << "Unknown easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            self->changeSpinBy(radiansPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::ChangeGrowingTo(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""amountPerSecond"")");
                return;
            }
            double amountPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 3 && !args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int easing = static_cast<int>(easingValue);
            if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
            {
                std::ostringstream excpt_;
                excpt_ << "Unknown easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            self->changeGrowingTo(amountPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::ChangeGrowingBy(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""amountPerSecond"")");
                return;
            }
            double amountPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 3 && !args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int easing = static_cast<int>(easingValue);
            if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
            {
                std::ostringstream excpt_;
                excpt_ << "Unknown easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            self->changeGrowingBy(amountPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::ChangeStretchingTo(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""widthPerSecond"")");
                return;
            }
            double widthPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""heightPerSecond"")");
                return;
            }
            double heightPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 4 && !args[4 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::linearTween) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int easing = static_cast<int>(easingValue);
            if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
            {
                std::ostringstream excpt_;
                excpt_ << "Unknown easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            self->changeStretchingTo(widthPerSecond, heightPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::ChangeStretchingBy(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""widthPerSecond"")");
                return;
            }
            double widthPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""heightPerSecond"")");
                return;
            }
            double heightPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 4 && !args[4 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::linearTween) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int easing = static_cast<int>(easingValue);
            if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
            {
                std::ostringstream excpt_;
                excpt_ << "Unknown easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            self->changeStretchingBy(widthPerSecond, heightPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::ChangeScaleTo(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                return;
            }
            double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                return;
            }
            double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 4 && !args[4 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int easing = static_cast<int>(easingValue);
            if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
            {
                std::ostringstream excpt_;
                excpt_ << "Unknown easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            self->changeScaleTo(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::ChangeScaleBy(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                return;
            }
            double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                return;
            }
            double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 4 && !args[4 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int easing = static_cast<int>(easingValue);
            if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
            {
                std::ostringstream excpt_;
                excpt_ << "Unknown easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            self->changeScaleBy(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::Grow(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                return;
            }
            double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() == 1)
            {
                self->grow(factor);
                {
                    args.GetReturnValue().Set( args.This() ); return;
                };
            }
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 3 && !args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int easing = static_cast<int>(easingValue);
            if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
            {
                std::ostringstream excpt_;
                excpt_ << "Unknown easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            self->grow(factor, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::Stretch(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""widthFactor"")");
                return;
            }
            double widthFactor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""heightFactor"")");
                return;
            }
            double heightFactor = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() == 2)
            {
                self->stretch(widthFactor, heightFactor);
                {
                    args.GetReturnValue().Set( args.This() ); return;
                };
            }
            if (!args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 4 && !args[4 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int easing = static_cast<int>(easingValue);
            if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
            {
                std::ostringstream excpt_;
                excpt_ << "Unknown easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            self->stretch(widthFactor, heightFactor, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::ResizeBy(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""deltaWidth"")");
                return;
            }
            double deltaWidth = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""deltaHeight"")");
                return;
            }
            double deltaHeight = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() == 2)
            {
                self->resizeBy(deltaWidth, deltaHeight);
                {
                    args.GetReturnValue().Set( args.This() ); return;
                };
            }
            if (!args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 4 && !args[4 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int easing = static_cast<int>(easingValue);
            if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
            {
                std::ostringstream excpt_;
                excpt_ << "Unknown easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            self->resizeBy(deltaWidth, deltaHeight, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::ResizeTo(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 2)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""width"")");
                return;
            }
            double width = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""height"")");
                return;
            }
            double height = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (!args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 4 && !args[4 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int easing = static_cast<int>(easingValue);
            if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
            {
                std::ostringstream excpt_;
                excpt_ << "Unknown easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            self->resizeTo(width, height, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::RotateBy(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""radians"")");
                return;
            }
            double radians = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() == 1)
            {
                self->rotateBy(radians);
                {
                    args.GetReturnValue().Set( args.This() ); return;
                };
            }
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 3 && !args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int easing = static_cast<int>(easingValue);
            if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
            {
                std::ostringstream excpt_;
                excpt_ << "Unknown easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            if (args.Length() >= 4 && !args[4 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 4, "a number (""directionValue"")");
                return;
            }
            double directionValue = (args.Length()<4) ? static_cast<int>(rotationDirection_AsSpecified) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(directionValue) || std::floor(directionValue) != directionValue || directionValue < 0 || directionValue > 3)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer rotation direction";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int direction = static_cast<int>(directionValue);
            self->rotateBy(radians, durationSeconds, gEasingFunctions[easing], direction); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::RotateTo(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""radians"")");
                return;
            }
            double radians = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() == 1)
            {
                self->rotateTo(radians);
                {
                    args.GetReturnValue().Set( args.This() ); return;
                };
            }
            if (!args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() >= 3 && !args[3 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                return;
            }
            double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int easing = static_cast<int>(easingValue);
            if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
            {
                std::ostringstream excpt_;
                excpt_ << "Unknown easing constant";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            if (args.Length() >= 4 && !args[4 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 4, "a number (""directionValue"")");
                return;
            }
            double directionValue = (args.Length()<4) ? static_cast<int>(rotationDirection_AsSpecified) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
            if (!std::isfinite(directionValue) || std::floor(directionValue) != directionValue || directionValue < 0 || directionValue > 3)
            {
                std::ostringstream excpt_;
                excpt_ << "Expected an integer rotation direction";
                isolate->ThrowException( v8::Exception::RangeError( ([&]()
                {
                    v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                        return maybe.IsEmpty() ?
                        v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                }
                ())));
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            const int direction = static_cast<int>(directionValue);
            self->rotateTo(radians, durationSeconds, gEasingFunctions[easing], direction); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::SetCenterOffset(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            }; pdg::Offset offset;
            auto offset_isOffset = v8_ValueIsOffset(isolate, args[1 -1], offset);
            if (!offset_isOffset.has_value())
            {
                {
                    args.GetReturnValue().SetNull(); return;
                };
            }
            if (!*offset_isOffset)
            {
                v8_ThrowArgTypeException(isolate, 1, "Offset", *args[1 -1]);
                return;
            };
            self->setCenterOffset(offset); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::SetFlipX(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsBoolean())
            {
                v8_ThrowArgTypeException(isolate, 1, "a boolean (""flip"")");
                return;
            }
            bool flip = args[1 -1]->BooleanValue(isolate);
            self->setFlipX(flip); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::SetFlipY(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            if (!args[1 -1]->IsBoolean())
            {
                v8_ThrowArgTypeException(isolate, 1, "a boolean (""flip"")");
                return;
            }
            bool flip = args[1 -1]->BooleanValue(isolate);
            self->setFlipY(flip); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::StopMovement(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->stopMovement(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::StopSpinning(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->stopSpinning(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::StopGrowing(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->stopGrowing(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::StopStretching(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->stopStretching(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::PauseSchedule(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->pauseSchedule(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::ResumeSchedule(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->resumeSchedule(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::CancelSchedule(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->cancelSchedule(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::FlipX(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->flipX(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::FlipY(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->flipY(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::AndThen(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->andThen(); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::IsFlippedX(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            try
            {
                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };
                { args.GetReturnValue().Set( v8::Boolean::New(isolate, self->isFlippedX()) ); return; };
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

    void AnimatedBaseWrap::IsFlippedY(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            try
            {
                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };
                { args.GetReturnValue().Set( v8::Boolean::New(isolate, self->isFlippedY()) ); return; };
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

    void AnimatedBaseWrap::IsSchedulePaused(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            { args.GetReturnValue().Set( v8::Boolean::New(isolate, self->isSchedulePaused()) ); return; };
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

    void AnimatedBaseWrap::HasScheduledAnimations(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            { args.GetReturnValue().Set( v8::Boolean::New(isolate, self->hasScheduledAnimations()) ); return; };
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

    void AnimatedBaseWrap::Wait(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() < 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                return;
            };
            if (!args[1 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 1, "a number (""durationSeconds"")");
                return;
            }
            double durationSeconds = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            self->wait(durationSeconds); { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::AddAnimationHelper(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
            SCRIPT_DEBUG_ONLY( if (args[0].IsEmpty())
            {
                std::cerr << __func__<<":"<< 81 << " - NIL JS Object (" "args[0]" "|"<<*((void**)&(args[0]))<<")\n";
            }
            else if (!args[0]->IsObject())
            {
                std::cerr << __func__<<":"<< 81 << " - NOT JS Object (" "args[0]" "|"<<*((void**)&(args[0]))<<") : " << (args[0].IsEmpty() ? "empty" : args[0]->IsArray() ? "array" : args[0]->IsFunction() ? "function" : args[0]->IsStringObject() ? "string (object)" : args[0]->IsString() ? "string" : args[0]->IsNull() ? "null" : args[0]->IsUndefined() ? "undefined" : args[0]->IsNumberObject() ? "number (object)" : args[0]->IsNumber() ? "number" : args[0]->IsBoolean() ? "boolean" : args[0]->IsDate() ? "date" : args[0]->IsRegExp() ? "regexp" : args[0]->IsNativeError() ? "error" : args[0]->IsObject() ? "object" : "unknown") << "\n";
            }
            else
            {
                v8::Local<v8::Object> obj_ = args[0]->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                    v8::String::Utf8Value objNameStr(isolate, obj_->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    char* objName = *objNameStr;
                    IAnimationHelperWrap* obj__ = dynamic_cast<IAnimationHelperWrap*>(pdg::v8script::safe_unwrap_object_wrap(obj_));
                    if (!obj__)
                {
                    v8::Local<v8::Value> protoVal_ = obj_->GetPrototypeV2();
                        if (!protoVal_.IsEmpty() && protoVal_->IsObject())
                    {
                        obj_ = protoVal_->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                            obj__ = dynamic_cast<IAnimationHelperWrap*>(pdg::v8script::safe_unwrap_object_wrap(obj_));
                    }
                    if (obj__)
                    {
                        std::cout << __func__<<":"<< 81 << " - JS Object (""args[0]""|"<<*((void**)&(args[0]))<<"): " << objName << " - is a subclass of C++ ""IAnimationHelper""\n";
                    }
                    else
                    {
                        std::cout << __func__<<":"<< 81 << " - JS Object (""args[0]""|"<<*((void**)&(args[0]))<<"): " << objName << " - does not wrap ""IAnimationHelper""\n";
                    }
                }
                else
                {
                    IAnimationHelper* obj = dynamic_cast<IAnimationHelper*>(obj__->getCppObject());
                        std::cout << __func__<<":"<< 81 << " - JS Object (""args[0]""|" << *((void**)&(args[0])) << "): " << objName<<" - wraps C++ ""IAnimationHelper"" ("<<(void*)obj<<")\n";
                }
            } );
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            REQUIRE_CPP_OBJECT_OR_SUBCLASS_ARG(1, helper, IAnimationHelper);
            self->addAnimationHelper(helper);
            { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::RemoveAnimationHelper(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 1)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 1);
                return;
            };
            REQUIRE_CPP_OBJECT_ARG(1, helper, IAnimationHelper);
            self->removeAnimationHelper(helper);
            { args.GetReturnValue().Set( args.This() ); return; };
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

    void AnimatedBaseWrap::ClearAnimationHelpers(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        try
        {
            ;
            if (args.Length() != 0)
            {
                v8_ThrowArgCountException(isolate, args.Length(), 0);
                return;
            };
            self->clearAnimationHelpers();
            { args.GetReturnValue().Set( args.This() ); return; };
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

#ifndef PDG_NO_SOUND

    void AnimatedBaseWrap::GetDrawingSoundEmitter(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        AnimatedBaseWrap* objWrapper = jswrap::ObjectWrap::Unwrap<AnimatedBaseWrap>(args.This());
        AnimatedBase* self = dynamic_cast<AnimatedBase*>(objWrapper->cppPtr_);

        ;
        try
        {
            if (!args[1 -1]->IsString())
            {
                v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                return;
            }
            v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
            const char* name = *name_Str;;if (args.Length() >= 2 && !args[2 -1]->IsNumber())
            {
                v8_ThrowArgTypeException(isolate, 2, "a number (""occurrence"")");
                return;
            }
            unsigned long occurrence = (args.Length()<2) ? 0 : args[2 -1]->Uint32Value(isolate->GetCurrentContext()).ToChecked();;if (!self->getDrawingSoundEmitter(name,occurrence)) { args.GetReturnValue().SetNull(); return; };
            if (self->getDrawingSoundEmitter(name,occurrence)->mSoundEmitterScriptObj.IsEmpty())
            {
                { args.GetReturnValue().Set( SoundEmitterWrap::NewFromCpp(isolate, self->getDrawingSoundEmitter(name,occurrence)) ); return; };
            }
            else
            {
                v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, self->getDrawingSoundEmitter(name,occurrence)->mSoundEmitterScriptObj );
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
#endif

    void CleanupAnimatedBaseScriptObject(v8::UniquePersistent<v8::Object> &obj) { }

#ifdef PDG_USING_JAVASCRIPT_CORE
    AnimatedBaseWrap::AnimatedBaseWrap(const v8::FunctionCallbackInfo<v8::Value>& args) { }

    AnimatedBaseWrap::~AnimatedBaseWrap() { }

    AnimatedBase* New_AnimatedBase(const v8::FunctionCallbackInfo<v8::Value>& args)
    {
        if (s_AnimatedBase_InNewFromCpp) return nullptr;
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
#else
        AnimatedBaseWrap::AnimatedBaseWrap(const v8::FunctionCallbackInfo<v8::Value>& args) : cppPtr_(New_AnimatedBase(args)) {}
        AnimatedBaseWrap::~AnimatedBaseWrap()
        {
            if(cppPtr_)
            {
                cppPtr_->mAnimatedScriptObj.Reset(); cppPtr_->release(); cppPtr_=nullptr;
            }
        }
        AnimatedBase* New_AnimatedBase(const v8::FunctionCallbackInfo<v8::Value>& args)
        {
            if(s_AnimatedBase_InNewFromCpp) return nullptr;
            auto* isolate=args.GetIsolate();
#endif
            auto* value=new AnimatedBase();
#ifdef PDG_USING_V8
            value->addRef(); value->mAnimatedScriptObj.Reset(isolate, args.This()); value->mAnimatedScriptObj.SetWeak();
#endif
            return value;
        }

#ifdef PDG_USING_JAVASCRIPT_CORE
        static void Troupe_finalize(JSObjectRef object)
        {
            auto* value=static_cast<Troupe*>(JSObjectGetPrivate(object));
            if(value) { value->mAnimatedScriptObj=nullptr; value->release(); }
            JSObjectSetPrivate(object,nullptr);
        }
#endif
        static bool s_Troupe_InNewFromCpp = false;

        void TroupeWrap::New(const v8::FunctionCallbackInfo<v8::Value>& args)
        {
            [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();

            if (args.IsConstructCall() && !s_Troupe_InNewFromCpp)
            {
                v8::Local<v8::String> error_msg = v8::String::NewFromUtf8(isolate,
                    "Troupe" " cannot be instantiated with 'new'. Use the factory function: pdg." "SpriteLayer.createTroupe" "()"
                    ).ToLocalChecked();
                isolate->ThrowException(v8::Exception::TypeError(error_msg));
                return;
            }

            TroupeWrap* objWrapper = new TroupeWrap(args);
            objWrapper->Wrap(args.This());

            if (s_HaveSavedError)
            {
                s_HaveSavedError = false;
                v8::Local<v8::Value> s_err_ = v8::Local<v8::Value>::New(isolate, s_SavedError);
                isolate->ThrowException(s_err_);
            };
            { args.GetReturnValue().Set( args.This() ); return; };
        }

        v8::Local<v8::Object> TroupeWrap::NewFromCpp(v8::Isolate* isolate, Troupe* cppObj)
        {
            s_Troupe_InNewFromCpp = true;
            v8::EscapableHandleScope scope(isolate);
            v8::Local<v8::FunctionTemplate> constructor = v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_);
            v8::MaybeLocal<v8::Function> maybeFunc = constructor->GetFunction(isolate->GetCurrentContext());
            if (maybeFunc.IsEmpty())
            {
                s_Troupe_InNewFromCpp = false;
                return v8::Local<v8::Object>();
            }
            v8::Local<v8::Function> func = maybeFunc.ToLocalChecked();
            v8::MaybeLocal<v8::Object> maybeInstance = func->NewInstance(isolate->GetCurrentContext());
            if (maybeInstance.IsEmpty())
            {
                s_Troupe_InNewFromCpp = false;
                return v8::Local<v8::Object>();
            }
            v8::Local<v8::Object> instance = maybeInstance.ToLocalChecked();
            TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(instance);
            {
                [[maybe_unused]] v8::Local<v8::Object> obj = instance;
                cppObj->mAnimatedScriptObj.Reset(isolate, obj); cppObj->mAnimatedScriptObj.SetWeak(); cppObj->addRef();
            }
            DEBUG_ASSERT(objWrapper->cppPtr_ == 0, "NewFromCpp() already have C++ object!");
            if (objWrapper->cppPtr_) objWrapper->cppPtr_->release();
            objWrapper->cppPtr_ = cppObj;
            s_Troupe_InNewFromCpp = false;
            return scope.Escape(instance);
        }

        v8::Persistent<v8::FunctionTemplate> TroupeWrap::constructorTpl_;

        void TroupeWrap::Init(v8::Isolate* isolate, v8::Local<v8::Object> target)
        {

            static bool initialized = false;
            if (initialized)
            {
                return;
            }
            initialized = true;
            v8::Local<v8::FunctionTemplate> t = v8::FunctionTemplate::New(isolate, New);
            t->Inherit(AnimatedBaseWrap::GetTemplate(isolate));
            t->InstanceTemplate()->SetInternalFieldCount(1);
            v8::Local<v8::String> name_str = v8::String::NewFromUtf8(isolate, "Troupe").ToLocalChecked();
            t->SetClassName(name_str);
            constructorTpl_.Reset(isolate, t);
            v8::Local<v8::Signature> PlayScript_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> PlayScript_Tpl =
                v8::FunctionTemplate::New(isolate, PlayScript, v8::Local<v8::Value>(), PlayScript_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "playScript").ToLocalChecked(), PlayScript_Tpl);
            v8::Local<v8::Signature> Batch_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Batch_Tpl =
                v8::FunctionTemplate::New(isolate, Batch, v8::Local<v8::Value>(), Batch_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "batch").ToLocalChecked(), Batch_Tpl);
            v8::Local<v8::Signature> EndBatch_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> EndBatch_Tpl =
                v8::FunctionTemplate::New(isolate, EndBatch, v8::Local<v8::Value>(), EndBatch_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "endBatch").ToLocalChecked(), EndBatch_Tpl);
            v8::Local<v8::Signature> Series_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Series_Tpl =
                v8::FunctionTemplate::New(isolate, Series, v8::Local<v8::Value>(), Series_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "series").ToLocalChecked(), Series_Tpl);
            v8::Local<v8::Signature> EndSeries_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> EndSeries_Tpl =
                v8::FunctionTemplate::New(isolate, EndSeries, v8::Local<v8::Value>(), EndSeries_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "endSeries").ToLocalChecked(), EndSeries_Tpl);
            v8::Local<v8::Signature> AndAlso_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> AndAlso_Tpl =
                v8::FunctionTemplate::New(isolate, AndAlso, v8::Local<v8::Value>(), AndAlso_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "andAlso").ToLocalChecked(), AndAlso_Tpl);
            v8::Local<v8::Signature> Stagger_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Stagger_Tpl =
                v8::FunctionTemplate::New(isolate, Stagger, v8::Local<v8::Value>(), Stagger_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stagger").ToLocalChecked(), Stagger_Tpl);
            v8::Local<v8::Signature> RegisterAnimatedValue_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> RegisterAnimatedValue_Tpl =
                v8::FunctionTemplate::New(isolate, RegisterAnimatedValue, v8::Local<v8::Value>(), RegisterAnimatedValue_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "registerAnimatedValue").ToLocalChecked(), RegisterAnimatedValue_Tpl);
            v8::Local<v8::Signature> UnregisterAnimatedValue_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> UnregisterAnimatedValue_Tpl =
                v8::FunctionTemplate::New(isolate, UnregisterAnimatedValue, v8::Local<v8::Value>(), UnregisterAnimatedValue_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "unregisterAnimatedValue").ToLocalChecked(), UnregisterAnimatedValue_Tpl);
            v8::Local<v8::Signature> AnimateValueTo_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> AnimateValueTo_Tpl =
                v8::FunctionTemplate::New(isolate, AnimateValueTo, v8::Local<v8::Value>(), AnimateValueTo_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "animateValueTo").ToLocalChecked(), AnimateValueTo_Tpl);
            v8::Local<v8::Signature> AnimateValueBy_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> AnimateValueBy_Tpl =
                v8::FunctionTemplate::New(isolate, AnimateValueBy, v8::Local<v8::Value>(), AnimateValueBy_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "animateValueBy").ToLocalChecked(), AnimateValueBy_Tpl);
            v8::Local<v8::Signature> StaggerOptions_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> StaggerOptions_Tpl =
                v8::FunctionTemplate::New(isolate, StaggerOptions, v8::Local<v8::Value>(), StaggerOptions_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "_staggerOptions").ToLocalChecked(), StaggerOptions_Tpl);
            v8::Local<v8::Signature> Mark_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Mark_Tpl =
                v8::FunctionTemplate::New(isolate, Mark, v8::Local<v8::Value>(), Mark_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "mark").ToLocalChecked(), Mark_Tpl);
            v8::Local<v8::Signature> JumpToMark_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> JumpToMark_Tpl =
                v8::FunctionTemplate::New(isolate, JumpToMark, v8::Local<v8::Value>(), JumpToMark_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "jumpToMark").ToLocalChecked(), JumpToMark_Tpl);
            v8::Local<v8::Signature> ScriptOn_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ScriptOn_Tpl =
                v8::FunctionTemplate::New(isolate, ScriptOn, v8::Local<v8::Value>(), ScriptOn_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "on").ToLocalChecked(), ScriptOn_Tpl);
            v8::Local<v8::Signature> TriggerEvent_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> TriggerEvent_Tpl =
                v8::FunctionTemplate::New(isolate, TriggerEvent, v8::Local<v8::Value>(), TriggerEvent_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "triggerEvent").ToLocalChecked(), TriggerEvent_Tpl);
            v8::Local<v8::Signature> OnStarted_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> OnStarted_Tpl =
                v8::FunctionTemplate::New(isolate, OnStarted, v8::Local<v8::Value>(), OnStarted_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onStarted").ToLocalChecked(), OnStarted_Tpl);
            v8::Local<v8::Signature> OnFinished_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> OnFinished_Tpl =
                v8::FunctionTemplate::New(isolate, OnFinished, v8::Local<v8::Value>(), OnFinished_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onFinished").ToLocalChecked(), OnFinished_Tpl);
            v8::Local<v8::Signature> OnScriptFinished_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> OnScriptFinished_Tpl =
                v8::FunctionTemplate::New(isolate, OnScriptFinished, v8::Local<v8::Value>(), OnScriptFinished_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onScriptFinished").ToLocalChecked(), OnScriptFinished_Tpl);
            v8::Local<v8::Signature> OnMark_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> OnMark_Tpl =
                v8::FunctionTemplate::New(isolate, OnMark, v8::Local<v8::Value>(), OnMark_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onMark").ToLocalChecked(), OnMark_Tpl);
            v8::Local<v8::Signature> OnYoyo_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> OnYoyo_Tpl =
                v8::FunctionTemplate::New(isolate, OnYoyo, v8::Local<v8::Value>(), OnYoyo_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onYoyo").ToLocalChecked(), OnYoyo_Tpl);
            v8::Local<v8::Signature> OnRepeat_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> OnRepeat_Tpl =
                v8::FunctionTemplate::New(isolate, OnRepeat, v8::Local<v8::Value>(), OnRepeat_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onRepeat").ToLocalChecked(), OnRepeat_Tpl);
            v8::Local<v8::Signature> OnUntilFired_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> OnUntilFired_Tpl =
                v8::FunctionTemplate::New(isolate, OnUntilFired, v8::Local<v8::Value>(), OnUntilFired_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onUntilFired").ToLocalChecked(), OnUntilFired_Tpl);
            v8::Local<v8::Signature> When_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> When_Tpl =
                v8::FunctionTemplate::New(isolate, When, v8::Local<v8::Value>(), When_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "when").ToLocalChecked(), When_Tpl);
            v8::Local<v8::Signature> Otherwise_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Otherwise_Tpl =
                v8::FunctionTemplate::New(isolate, Otherwise, v8::Local<v8::Value>(), Otherwise_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "otherwise").ToLocalChecked(), Otherwise_Tpl);
            v8::Local<v8::Signature> EndWhen_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> EndWhen_Tpl =
                v8::FunctionTemplate::New(isolate, EndWhen, v8::Local<v8::Value>(), EndWhen_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "endWhen").ToLocalChecked(), EndWhen_Tpl);
            v8::Local<v8::Signature> EndOtherwise_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> EndOtherwise_Tpl =
                v8::FunctionTemplate::New(isolate, EndOtherwise, v8::Local<v8::Value>(), EndOtherwise_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "endOtherwise").ToLocalChecked(), EndOtherwise_Tpl);
            v8::Local<v8::Signature> Until_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Until_Tpl =
                v8::FunctionTemplate::New(isolate, Until, v8::Local<v8::Value>(), Until_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "until").ToLocalChecked(), Until_Tpl);
            v8::Local<v8::Signature> Yoyo_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Yoyo_Tpl =
                v8::FunctionTemplate::New(isolate, Yoyo, v8::Local<v8::Value>(), Yoyo_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "yoyo").ToLocalChecked(), Yoyo_Tpl);
            v8::Local<v8::Signature> Repeat_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Repeat_Tpl =
                v8::FunctionTemplate::New(isolate, Repeat, v8::Local<v8::Value>(), Repeat_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "repeat").ToLocalChecked(), Repeat_Tpl);
            v8::Local<v8::Signature> Diminish_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Diminish_Tpl =
                v8::FunctionTemplate::New(isolate, Diminish, v8::Local<v8::Value>(), Diminish_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "diminish").ToLocalChecked(), Diminish_Tpl);
            v8::Local<v8::Signature> Increase_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Increase_Tpl =
                v8::FunctionTemplate::New(isolate, Increase, v8::Local<v8::Value>(), Increase_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "increase").ToLocalChecked(), Increase_Tpl);
            v8::Local<v8::Signature> SlowDown_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SlowDown_Tpl =
                v8::FunctionTemplate::New(isolate, SlowDown, v8::Local<v8::Value>(), SlowDown_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "slowDown").ToLocalChecked(), SlowDown_Tpl);
            v8::Local<v8::Signature> SpeedUp_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SpeedUp_Tpl =
                v8::FunctionTemplate::New(isolate, SpeedUp, v8::Local<v8::Value>(), SpeedUp_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "speedUp").ToLocalChecked(), SpeedUp_Tpl);
            v8::Local<v8::Signature> StopIt_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> StopIt_Tpl =
                v8::FunctionTemplate::New(isolate, StopIt, v8::Local<v8::Value>(), StopIt_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopIt").ToLocalChecked(), StopIt_Tpl);
            v8::Local<v8::Signature> RestartIt_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> RestartIt_Tpl =
                v8::FunctionTemplate::New(isolate, RestartIt, v8::Local<v8::Value>(), RestartIt_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "restartIt").ToLocalChecked(), RestartIt_Tpl);
            v8::Local<v8::Signature> PauseIt_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> PauseIt_Tpl =
                v8::FunctionTemplate::New(isolate, PauseIt, v8::Local<v8::Value>(), PauseIt_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "pauseIt").ToLocalChecked(), PauseIt_Tpl);
            v8::Local<v8::Signature> ResumeIt_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ResumeIt_Tpl =
                v8::FunctionTemplate::New(isolate, ResumeIt, v8::Local<v8::Value>(), ResumeIt_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "resumeIt").ToLocalChecked(), ResumeIt_Tpl);
            v8::Local<v8::Signature> GetBoundingBox_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetBoundingBox_Tpl =
                v8::FunctionTemplate::New(isolate, GetBoundingBox, v8::Local<v8::Value>(), GetBoundingBox_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getBoundingBox").ToLocalChecked(), GetBoundingBox_Tpl);
            v8::Local<v8::Signature> GetRotatedBounds_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetRotatedBounds_Tpl =
                v8::FunctionTemplate::New(isolate, GetRotatedBounds, v8::Local<v8::Value>(), GetRotatedBounds_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getRotatedBounds").ToLocalChecked(), GetRotatedBounds_Tpl);
            v8::Local<v8::Signature> GetLocation_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetLocation_Tpl =
                v8::FunctionTemplate::New(isolate, GetLocation, v8::Local<v8::Value>(), GetLocation_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getLocation").ToLocalChecked(), GetLocation_Tpl);
            v8::Local<v8::Signature> GetMovement_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetMovement_Tpl =
                v8::FunctionTemplate::New(isolate, GetMovement, v8::Local<v8::Value>(), GetMovement_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getMovement").ToLocalChecked(), GetMovement_Tpl);
            v8::Local<v8::Signature> GetSize_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetSize_Tpl =
                v8::FunctionTemplate::New(isolate, GetSize, v8::Local<v8::Value>(), GetSize_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getSize").ToLocalChecked(), GetSize_Tpl);
            v8::Local<v8::Signature> GetWidth_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetWidth_Tpl =
                v8::FunctionTemplate::New(isolate, GetWidth, v8::Local<v8::Value>(), GetWidth_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getWidth").ToLocalChecked(), GetWidth_Tpl);
            v8::Local<v8::Signature> GetHeight_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetHeight_Tpl =
                v8::FunctionTemplate::New(isolate, GetHeight, v8::Local<v8::Value>(), GetHeight_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getHeight").ToLocalChecked(), GetHeight_Tpl);
            v8::Local<v8::Signature> GetScale_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetScale_Tpl =
                v8::FunctionTemplate::New(isolate, GetScale, v8::Local<v8::Value>(), GetScale_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getScale").ToLocalChecked(), GetScale_Tpl);
            v8::Local<v8::Signature> GetStretching_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetStretching_Tpl =
                v8::FunctionTemplate::New(isolate, GetStretching, v8::Local<v8::Value>(), GetStretching_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getStretching").ToLocalChecked(), GetStretching_Tpl);
            v8::Local<v8::Signature> GetRotation_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetRotation_Tpl =
                v8::FunctionTemplate::New(isolate, GetRotation, v8::Local<v8::Value>(), GetRotation_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getRotation").ToLocalChecked(), GetRotation_Tpl);
            v8::Local<v8::Signature> GetCenterOffset_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetCenterOffset_Tpl =
                v8::FunctionTemplate::New(isolate, GetCenterOffset, v8::Local<v8::Value>(), GetCenterOffset_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getCenterOffset").ToLocalChecked(), GetCenterOffset_Tpl);
            v8::Local<v8::Signature> GetSpin_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetSpin_Tpl =
                v8::FunctionTemplate::New(isolate, GetSpin, v8::Local<v8::Value>(), GetSpin_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getSpin").ToLocalChecked(), GetSpin_Tpl);
            v8::Local<v8::Signature> SetLocation_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SetLocation_Tpl =
                v8::FunctionTemplate::New(isolate, SetLocation, v8::Local<v8::Value>(), SetLocation_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setLocation").ToLocalChecked(), SetLocation_Tpl);
            v8::Local<v8::Signature> MoveTo_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> MoveTo_Tpl =
                v8::FunctionTemplate::New(isolate, MoveTo, v8::Local<v8::Value>(), MoveTo_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "moveTo").ToLocalChecked(), MoveTo_Tpl);
            v8::Local<v8::Signature> MoveBy_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> MoveBy_Tpl =
                v8::FunctionTemplate::New(isolate, MoveBy, v8::Local<v8::Value>(), MoveBy_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "moveBy").ToLocalChecked(), MoveBy_Tpl);
            v8::Local<v8::Signature> SetMovement_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SetMovement_Tpl =
                v8::FunctionTemplate::New(isolate, SetMovement, v8::Local<v8::Value>(), SetMovement_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setMovement").ToLocalChecked(), SetMovement_Tpl);
            v8::Local<v8::Signature> ChangeMovementTo_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ChangeMovementTo_Tpl =
                v8::FunctionTemplate::New(isolate, ChangeMovementTo, v8::Local<v8::Value>(), ChangeMovementTo_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeMovementTo").ToLocalChecked(), ChangeMovementTo_Tpl);
            v8::Local<v8::Signature> ChangeMovementBy_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ChangeMovementBy_Tpl =
                v8::FunctionTemplate::New(isolate, ChangeMovementBy, v8::Local<v8::Value>(), ChangeMovementBy_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeMovementBy").ToLocalChecked(), ChangeMovementBy_Tpl);
            v8::Local<v8::Signature> SetSize_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SetSize_Tpl =
                v8::FunctionTemplate::New(isolate, SetSize, v8::Local<v8::Value>(), SetSize_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setSize").ToLocalChecked(), SetSize_Tpl);
            v8::Local<v8::Signature> ChangeCenterOffsetTo_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ChangeCenterOffsetTo_Tpl =
                v8::FunctionTemplate::New(isolate, ChangeCenterOffsetTo, v8::Local<v8::Value>(), ChangeCenterOffsetTo_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeCenterOffsetTo").ToLocalChecked(), ChangeCenterOffsetTo_Tpl);
            v8::Local<v8::Signature> ChangeCenterOffsetBy_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ChangeCenterOffsetBy_Tpl =
                v8::FunctionTemplate::New(isolate, ChangeCenterOffsetBy, v8::Local<v8::Value>(), ChangeCenterOffsetBy_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeCenterOffsetBy").ToLocalChecked(), ChangeCenterOffsetBy_Tpl);
            v8::Local<v8::Signature> SetWidth_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SetWidth_Tpl =
                v8::FunctionTemplate::New(isolate, SetWidth, v8::Local<v8::Value>(), SetWidth_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setWidth").ToLocalChecked(), SetWidth_Tpl);
            v8::Local<v8::Signature> SetHeight_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SetHeight_Tpl =
                v8::FunctionTemplate::New(isolate, SetHeight, v8::Local<v8::Value>(), SetHeight_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setHeight").ToLocalChecked(), SetHeight_Tpl);
            v8::Local<v8::Signature> SetRotation_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SetRotation_Tpl =
                v8::FunctionTemplate::New(isolate, SetRotation, v8::Local<v8::Value>(), SetRotation_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setRotation").ToLocalChecked(), SetRotation_Tpl);
            v8::Local<v8::Signature> SetSpin_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SetSpin_Tpl =
                v8::FunctionTemplate::New(isolate, SetSpin, v8::Local<v8::Value>(), SetSpin_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setSpin").ToLocalChecked(), SetSpin_Tpl);
            v8::Local<v8::Signature> SetGrowing_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SetGrowing_Tpl =
                v8::FunctionTemplate::New(isolate, SetGrowing, v8::Local<v8::Value>(), SetGrowing_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setGrowing").ToLocalChecked(), SetGrowing_Tpl);
            v8::Local<v8::Signature> SetStretching_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SetStretching_Tpl =
                v8::FunctionTemplate::New(isolate, SetStretching, v8::Local<v8::Value>(), SetStretching_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setStretching").ToLocalChecked(), SetStretching_Tpl);
            v8::Local<v8::Signature> SetScale_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SetScale_Tpl =
                v8::FunctionTemplate::New(isolate, SetScale, v8::Local<v8::Value>(), SetScale_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setScale").ToLocalChecked(), SetScale_Tpl);
            v8::Local<v8::Signature> ChangeSpinTo_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ChangeSpinTo_Tpl =
                v8::FunctionTemplate::New(isolate, ChangeSpinTo, v8::Local<v8::Value>(), ChangeSpinTo_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeSpinTo").ToLocalChecked(), ChangeSpinTo_Tpl);
            v8::Local<v8::Signature> ChangeSpinBy_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ChangeSpinBy_Tpl =
                v8::FunctionTemplate::New(isolate, ChangeSpinBy, v8::Local<v8::Value>(), ChangeSpinBy_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeSpinBy").ToLocalChecked(), ChangeSpinBy_Tpl);
            v8::Local<v8::Signature> ChangeGrowingTo_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ChangeGrowingTo_Tpl =
                v8::FunctionTemplate::New(isolate, ChangeGrowingTo, v8::Local<v8::Value>(), ChangeGrowingTo_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeGrowingTo").ToLocalChecked(), ChangeGrowingTo_Tpl);
            v8::Local<v8::Signature> ChangeGrowingBy_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ChangeGrowingBy_Tpl =
                v8::FunctionTemplate::New(isolate, ChangeGrowingBy, v8::Local<v8::Value>(), ChangeGrowingBy_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeGrowingBy").ToLocalChecked(), ChangeGrowingBy_Tpl);
            v8::Local<v8::Signature> ChangeStretchingTo_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ChangeStretchingTo_Tpl =
                v8::FunctionTemplate::New(isolate, ChangeStretchingTo, v8::Local<v8::Value>(), ChangeStretchingTo_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeStretchingTo").ToLocalChecked(), ChangeStretchingTo_Tpl);
            v8::Local<v8::Signature> ChangeStretchingBy_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ChangeStretchingBy_Tpl =
                v8::FunctionTemplate::New(isolate, ChangeStretchingBy, v8::Local<v8::Value>(), ChangeStretchingBy_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeStretchingBy").ToLocalChecked(), ChangeStretchingBy_Tpl);
            v8::Local<v8::Signature> ChangeScaleTo_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ChangeScaleTo_Tpl =
                v8::FunctionTemplate::New(isolate, ChangeScaleTo, v8::Local<v8::Value>(), ChangeScaleTo_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeScaleTo").ToLocalChecked(), ChangeScaleTo_Tpl);
            v8::Local<v8::Signature> ChangeScaleBy_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ChangeScaleBy_Tpl =
                v8::FunctionTemplate::New(isolate, ChangeScaleBy, v8::Local<v8::Value>(), ChangeScaleBy_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeScaleBy").ToLocalChecked(), ChangeScaleBy_Tpl);
            v8::Local<v8::Signature> Grow_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Grow_Tpl =
                v8::FunctionTemplate::New(isolate, Grow, v8::Local<v8::Value>(), Grow_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "grow").ToLocalChecked(), Grow_Tpl);
            v8::Local<v8::Signature> Stretch_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Stretch_Tpl =
                v8::FunctionTemplate::New(isolate, Stretch, v8::Local<v8::Value>(), Stretch_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stretch").ToLocalChecked(), Stretch_Tpl);
            v8::Local<v8::Signature> ResizeBy_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ResizeBy_Tpl =
                v8::FunctionTemplate::New(isolate, ResizeBy, v8::Local<v8::Value>(), ResizeBy_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "resizeBy").ToLocalChecked(), ResizeBy_Tpl);
            v8::Local<v8::Signature> ResizeTo_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ResizeTo_Tpl =
                v8::FunctionTemplate::New(isolate, ResizeTo, v8::Local<v8::Value>(), ResizeTo_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "resizeTo").ToLocalChecked(), ResizeTo_Tpl);
            v8::Local<v8::Signature> RotateBy_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> RotateBy_Tpl =
                v8::FunctionTemplate::New(isolate, RotateBy, v8::Local<v8::Value>(), RotateBy_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "rotateBy").ToLocalChecked(), RotateBy_Tpl);
            v8::Local<v8::Signature> RotateTo_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> RotateTo_Tpl =
                v8::FunctionTemplate::New(isolate, RotateTo, v8::Local<v8::Value>(), RotateTo_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "rotateTo").ToLocalChecked(), RotateTo_Tpl);
            v8::Local<v8::Signature> SetCenterOffset_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SetCenterOffset_Tpl =
                v8::FunctionTemplate::New(isolate, SetCenterOffset, v8::Local<v8::Value>(), SetCenterOffset_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setCenterOffset").ToLocalChecked(), SetCenterOffset_Tpl);
            v8::Local<v8::Signature> SetFlipX_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SetFlipX_Tpl =
                v8::FunctionTemplate::New(isolate, SetFlipX, v8::Local<v8::Value>(), SetFlipX_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setFlipX").ToLocalChecked(), SetFlipX_Tpl);
            v8::Local<v8::Signature> SetFlipY_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SetFlipY_Tpl =
                v8::FunctionTemplate::New(isolate, SetFlipY, v8::Local<v8::Value>(), SetFlipY_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setFlipY").ToLocalChecked(), SetFlipY_Tpl);
            v8::Local<v8::Signature> StopMovement_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> StopMovement_Tpl =
                v8::FunctionTemplate::New(isolate, StopMovement, v8::Local<v8::Value>(), StopMovement_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopMovement").ToLocalChecked(), StopMovement_Tpl);
            v8::Local<v8::Signature> StopSpinning_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> StopSpinning_Tpl =
                v8::FunctionTemplate::New(isolate, StopSpinning, v8::Local<v8::Value>(), StopSpinning_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopSpinning").ToLocalChecked(), StopSpinning_Tpl);
            v8::Local<v8::Signature> StopGrowing_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> StopGrowing_Tpl =
                v8::FunctionTemplate::New(isolate, StopGrowing, v8::Local<v8::Value>(), StopGrowing_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopGrowing").ToLocalChecked(), StopGrowing_Tpl);
            v8::Local<v8::Signature> StopStretching_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> StopStretching_Tpl =
                v8::FunctionTemplate::New(isolate, StopStretching, v8::Local<v8::Value>(), StopStretching_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopStretching").ToLocalChecked(), StopStretching_Tpl);
            v8::Local<v8::Signature> PauseSchedule_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> PauseSchedule_Tpl =
                v8::FunctionTemplate::New(isolate, PauseSchedule, v8::Local<v8::Value>(), PauseSchedule_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "pauseSchedule").ToLocalChecked(), PauseSchedule_Tpl);
            v8::Local<v8::Signature> ResumeSchedule_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ResumeSchedule_Tpl =
                v8::FunctionTemplate::New(isolate, ResumeSchedule, v8::Local<v8::Value>(), ResumeSchedule_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "resumeSchedule").ToLocalChecked(), ResumeSchedule_Tpl);
            v8::Local<v8::Signature> CancelSchedule_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> CancelSchedule_Tpl =
                v8::FunctionTemplate::New(isolate, CancelSchedule, v8::Local<v8::Value>(), CancelSchedule_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "cancelSchedule").ToLocalChecked(), CancelSchedule_Tpl);
            v8::Local<v8::Signature> FlipX_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> FlipX_Tpl =
                v8::FunctionTemplate::New(isolate, FlipX, v8::Local<v8::Value>(), FlipX_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "flipX").ToLocalChecked(), FlipX_Tpl);
            v8::Local<v8::Signature> FlipY_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> FlipY_Tpl =
                v8::FunctionTemplate::New(isolate, FlipY, v8::Local<v8::Value>(), FlipY_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "flipY").ToLocalChecked(), FlipY_Tpl);
            v8::Local<v8::Signature> AndThen_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> AndThen_Tpl =
                v8::FunctionTemplate::New(isolate, AndThen, v8::Local<v8::Value>(), AndThen_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "andThen").ToLocalChecked(), AndThen_Tpl);
            v8::Local<v8::Signature> IsFlippedX_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> IsFlippedX_Tpl =
                v8::FunctionTemplate::New(isolate, IsFlippedX, v8::Local<v8::Value>(), IsFlippedX_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "isFlippedX").ToLocalChecked(), IsFlippedX_Tpl);
            v8::Local<v8::Signature> IsFlippedY_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> IsFlippedY_Tpl =
                v8::FunctionTemplate::New(isolate, IsFlippedY, v8::Local<v8::Value>(), IsFlippedY_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "isFlippedY").ToLocalChecked(), IsFlippedY_Tpl);
            v8::Local<v8::Signature> IsSchedulePaused_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> IsSchedulePaused_Tpl =
                v8::FunctionTemplate::New(isolate, IsSchedulePaused, v8::Local<v8::Value>(), IsSchedulePaused_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "isSchedulePaused").ToLocalChecked(), IsSchedulePaused_Tpl);
            v8::Local<v8::Signature> HasScheduledAnimations_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> HasScheduledAnimations_Tpl =
                v8::FunctionTemplate::New(isolate, HasScheduledAnimations, v8::Local<v8::Value>(), HasScheduledAnimations_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "hasScheduledAnimations").ToLocalChecked(), HasScheduledAnimations_Tpl);
            v8::Local<v8::Signature> Wait_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Wait_Tpl =
                v8::FunctionTemplate::New(isolate, Wait, v8::Local<v8::Value>(), Wait_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "wait").ToLocalChecked(), Wait_Tpl);
            v8::Local<v8::Signature> AddAnimationHelper_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> AddAnimationHelper_Tpl =
                v8::FunctionTemplate::New(isolate, AddAnimationHelper, v8::Local<v8::Value>(), AddAnimationHelper_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addAnimationHelper").ToLocalChecked(), AddAnimationHelper_Tpl);
            v8::Local<v8::Signature> RemoveAnimationHelper_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> RemoveAnimationHelper_Tpl =
                v8::FunctionTemplate::New(isolate, RemoveAnimationHelper, v8::Local<v8::Value>(), RemoveAnimationHelper_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "removeAnimationHelper").ToLocalChecked(), RemoveAnimationHelper_Tpl);
            v8::Local<v8::Signature> ClearAnimationHelpers_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> ClearAnimationHelpers_Tpl =
                v8::FunctionTemplate::New(isolate, ClearAnimationHelpers, v8::Local<v8::Value>(), ClearAnimationHelpers_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "clearAnimationHelpers").ToLocalChecked(), ClearAnimationHelpers_Tpl);
            v8::Local<v8::Signature> RecordCommand_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> RecordCommand_Tpl =
                v8::FunctionTemplate::New(isolate, RecordCommand, v8::Local<v8::Value>(), RecordCommand_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "_recordAnimationCommand").ToLocalChecked(), RecordCommand_Tpl);
            v8::Local<v8::Signature> SetLayer_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> SetLayer_Tpl =
                v8::FunctionTemplate::New(isolate, SetLayer, v8::Local<v8::Value>(), SetLayer_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setLayer").ToLocalChecked(), SetLayer_Tpl);
            v8::Local<v8::Signature> GetLayer_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetLayer_Tpl =
                v8::FunctionTemplate::New(isolate, GetLayer, v8::Local<v8::Value>(), GetLayer_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getLayer").ToLocalChecked(), GetLayer_Tpl);
            v8::Local<v8::Signature> Add_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Add_Tpl =
                v8::FunctionTemplate::New(isolate, Add, v8::Local<v8::Value>(), Add_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "add").ToLocalChecked(), Add_Tpl);
            v8::Local<v8::Signature> Remove_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Remove_Tpl =
                v8::FunctionTemplate::New(isolate, Remove, v8::Local<v8::Value>(), Remove_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "remove").ToLocalChecked(), Remove_Tpl);
            v8::Local<v8::Signature> Clear_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Clear_Tpl =
                v8::FunctionTemplate::New(isolate, Clear, v8::Local<v8::Value>(), Clear_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "clear").ToLocalChecked(), Clear_Tpl);
            v8::Local<v8::Signature> Contains_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> Contains_Tpl =
                v8::FunctionTemplate::New(isolate, Contains, v8::Local<v8::Value>(), Contains_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "contains").ToLocalChecked(), Contains_Tpl);
            v8::Local<v8::Signature> GetMemberCount_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetMemberCount_Tpl =
                v8::FunctionTemplate::New(isolate, GetMemberCount, v8::Local<v8::Value>(), GetMemberCount_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getMemberCount").ToLocalChecked(), GetMemberCount_Tpl);
            v8::Local<v8::Signature> GetNthMember_Sig = v8::Signature::New(isolate, t);
            v8::Local<v8::FunctionTemplate> GetNthMember_Tpl =
                v8::FunctionTemplate::New(isolate, GetNthMember, v8::Local<v8::Value>(), GetNthMember_Sig);
            t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getNthMember").ToLocalChecked(), GetNthMember_Tpl);
            v8::Local<v8::Function> func = t->GetFunction(isolate->GetCurrentContext()).ToLocalChecked();
            target->Set(isolate->GetCurrentContext(), name_str, func).ToChecked();

        }
#ifdef PDG_USING_JAVASCRIPT_CORE
        TroupeWrap::TroupeWrap(const v8::FunctionCallbackInfo<v8::Value>& args) { }

        TroupeWrap::~TroupeWrap() { }

        Troupe* New_Troupe(const v8::FunctionCallbackInfo<v8::Value>& args)
        {
            if (s_Troupe_InNewFromCpp) return nullptr;
            [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
#else
            TroupeWrap::TroupeWrap(const v8::FunctionCallbackInfo<v8::Value>& args) : cppPtr_(New_Troupe(args)) {}
            TroupeWrap::~TroupeWrap()
            {
                if(cppPtr_)
                {
                    cppPtr_->mAnimatedScriptObj.Reset(); cppPtr_->release(); cppPtr_=nullptr;
                }
            }
            Troupe* New_Troupe(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                if(s_Troupe_InNewFromCpp) return nullptr;
#endif
                ;
                s_HaveSavedError = true;
                {
                    std::ostringstream excpt_;
                    excpt_ << "Use SpriteLayer.createTroupe()";
                    [[maybe_unused]] v8::Isolate* isolate = v8::Isolate::GetCurrent();
                    s_SavedError.Reset(isolate, v8::Exception::TypeError( v8::String::NewFromUtf8(isolate, excpt_.str().c_str()).ToLocalChecked()));
                }; return nullptr;
            }

            void TroupeWrap::PlayScript(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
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
                    const char* name = *name_Str;;
                    self->playScript(name); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::Batch(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->batch(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::EndBatch(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->endBatch(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::Series(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->series(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::EndSeries(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->endSeries(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::AndAlso(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->andAlso(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::Stagger(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""intervalSeconds"")");
                        return;
                    }
                    double intervalSeconds = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    self->stagger(intervalSeconds); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::RegisterAnimatedValue(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 3)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 3);
                        return;
                    };
                    if (!args[1 -1]->IsString())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                        return;
                    }
                    v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* name = *name_Str;; if (!args[2 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a function (""getter"")");
                        return;
                    }
                    v8::Local<v8::Function> getter = v8::Local<v8::Function>::Cast(args[2 -1]);; if (!args[3 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a function (""setter"")");
                        return;
                    }
                    v8::Local<v8::Function> setter = v8::Local<v8::Function>::Cast(args[3 -1]);;
                    RegisterScriptAnimatedValue(*self,name,getter,setter); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::UnregisterAnimatedValue(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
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
                    const char* name = *name_Str;; self->unregisterAnimatedValue(name); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::AnimateValueTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 3)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 3, true);
                        return;
                    };
                    if(args.Length()>4)
                    {
                        if (args.Length() != 4)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 4);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsString())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                        return;
                    }
                    v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* name = *name_Str;; if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""value"")");
                        return;
                    }
                    double value = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""seconds"")");
                        return;
                    }
                    double seconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if(!std::isfinite(easingValue) || easingValue!=std::floor(easingValue) || easingValue<0 || easingValue>=NUM_EASING_FUNCTIONS || !gEasingFunctions[int(easingValue)]) throw std::invalid_argument("Invalid easing constant");
                    self->animateValueTo(name,value,seconds,gEasingFunctions[int(easingValue)]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::AnimateValueBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 3)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 3, true);
                        return;
                    };
                    if(args.Length()>4)
                    {
                        if (args.Length() != 4)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 4);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsString())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                        return;
                    }
                    v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* name = *name_Str;; if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""value"")");
                        return;
                    }
                    double value = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""seconds"")");
                        return;
                    }
                    double seconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if(!std::isfinite(easingValue) || easingValue!=std::floor(easingValue) || easingValue<0 || easingValue>=NUM_EASING_FUNCTIONS || !gEasingFunctions[int(easingValue)]) throw std::invalid_argument("Invalid easing constant");
                    self->animateValueBy(name,value,seconds,gEasingFunctions[int(easingValue)]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::StaggerOptions(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 6)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 6);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""seconds"")");
                        return;
                    }
                    double seconds = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""rows"")");
                        return;
                    }
                    unsigned long rows = args[2 -1]->Uint32Value(isolate->GetCurrentContext()).ToChecked(); if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""columns"")");
                        return;
                    }
                    unsigned long columns = args[3 -1]->Uint32Value(isolate->GetCurrentContext()).ToChecked(); if (!args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""origin"")");
                        return;
                    }
                    long origin = args[4 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked(); if (!args[5 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 5, "a number (""index"")");
                        return;
                    }
                    unsigned long index = args[5 -1]->Uint32Value(isolate->GetCurrentContext()).ToChecked(); if (!args[6 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 6, "a number (""easing"")");
                        return;
                    }
                    long easing = args[6 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();
                    if(easing<0 || easing>=NUM_EASING_FUNCTIONS || !gEasingFunctions[easing]) throw std::invalid_argument("Invalid easing constant");
                    self->staggerOptions(seconds,rows,columns,origin,index,gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::Mark(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if(args.Length()>2)
                    {
                        if (args.Length() != 2)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 2);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsString())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                        return;
                    }
                    v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* name = *name_Str;;
                    if (args.Length() >= 2 && !args[2 -1]->IsBoolean())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a boolean (""saveState"")");
                        return;
                    }
                    bool saveState = (args.Length()<2) ? true : args[2 -1]->BooleanValue(isolate);;
                    self->mark(name, saveState); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::JumpToMark(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if(args.Length()>2)
                    {
                        if (args.Length() != 2)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 2);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsString())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                        return;
                    }
                    v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* name = *name_Str;;
                    if (args.Length() >= 2 && !args[2 -1]->IsBoolean())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a boolean (""restoreState"")");
                        return;
                    }
                    bool restoreState = (args.Length()<2) ? true : args[2 -1]->BooleanValue(isolate);;
                    self->jumpToMark(name, restoreState); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::When(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""evaluator"")");
                        return;
                    }
                    v8::Local<v8::Function> evaluator = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->when(MakeAnimationEvaluator(evaluator)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::ScriptOn(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2);
                        return;
                    };
                    if (!args[1 -1]->IsString())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a string  (""event"")");
                        return;
                    }
                    v8::String::Utf8Value event_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* event = *event_Str;;
                    if (!args[2 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[2 -1]);;
                    self->on(event, MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::OnStarted(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->onStarted(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::TriggerEvent(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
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
                    const char* name = *name_Str;;
                    self->triggerEvent(name); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::OnFinished(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->onFinished(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::OnScriptFinished(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->onScriptFinished(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::OnMark(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->onMark(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::OnYoyo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->onYoyo(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::OnRepeat(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->onRepeat(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::OnUntilFired(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->onUntilFired(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::Otherwise(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->otherwise(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::EndWhen(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->endWhen(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::EndOtherwise(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->endOtherwise(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::Until(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""evaluator"")");
                        return;
                    }
                    v8::Local<v8::Function> evaluator = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->until(MakeAnimationEvaluator(evaluator)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::Yoyo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->yoyo(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::Repeat(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0, true);
                        return;
                    };
                    if (args.Length()>1)
                    {
                        if (args.Length() != 1)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 1);
                            return;
                        };
                    }
                    if (args.Length() >= 1 && !args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""countValue"")");
                        return;
                    }
                    double countValue = (args.Length()<1) ? -1 : args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (args.Length() && (!std::isfinite(countValue) || countValue<0 || countValue>INT32_MAX || std::floor(countValue)!=countValue)) throw std::invalid_argument("Repeat count must be a nonnegative integer");
                    self->repeat(static_cast<int>(countValue)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::Diminish(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (args.Length()>3)
                    {
                        if (args.Length() != 3)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 3);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                        return;
                    }
                    double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""seconds"")");
                        return;
                    }
                    double seconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easing"")");
                        return;
                    }
                    long easing = (args.Length()<3) ? 0 : args[3 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();;
                    self->diminish(factor, seconds, easingIdToFunc(easing)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::Increase(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (args.Length()>3)
                    {
                        if (args.Length() != 3)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 3);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                        return;
                    }
                    double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""seconds"")");
                        return;
                    }
                    double seconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easing"")");
                        return;
                    }
                    long easing = (args.Length()<3) ? 0 : args[3 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();;
                    self->increase(factor, seconds, easingIdToFunc(easing)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::SlowDown(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (args.Length()>3)
                    {
                        if (args.Length() != 3)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 3);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                        return;
                    }
                    double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""seconds"")");
                        return;
                    }
                    double seconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easing"")");
                        return;
                    }
                    long easing = (args.Length()<3) ? 0 : args[3 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();;
                    self->slowDown(factor, seconds, easingIdToFunc(easing)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::SpeedUp(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (args.Length()>3)
                    {
                        if (args.Length() != 3)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 3);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                        return;
                    }
                    double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""seconds"")");
                        return;
                    }
                    double seconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easing"")");
                        return;
                    }
                    long easing = (args.Length()<3) ? 0 : args[3 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();;
                    self->speedUp(factor, seconds, easingIdToFunc(easing)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::StopIt(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->stopIt(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::RestartIt(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->restartIt(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::PauseIt(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->pauseIt(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::ResumeIt(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->resumeIt(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::GetBoundingBox(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::Rect value=self->getBoundingBox(); { args.GetReturnValue().Set( v8_MakeJavascriptRect(isolate, value) ); return; };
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

            void TroupeWrap::GetRotatedBounds(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::RotatedRect value=self->getRotatedBounds(); { args.GetReturnValue().Set( v8_MakeJavascriptRect(isolate, value) ); return; };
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

            void TroupeWrap::GetLocation(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::Point value=self->getLocation(); { args.GetReturnValue().Set( v8_MakeJavascriptPoint(isolate, value) ); return; };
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

            void TroupeWrap::GetMovement(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::Offset value=self->getMovement(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

            void TroupeWrap::GetSize(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::Offset value=self->getSize(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

            void TroupeWrap::GetWidth(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    double value=self->getWidth(); { args.GetReturnValue().Set( v8::Number::New(isolate, value) ); return; };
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

            void TroupeWrap::GetHeight(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    double value=self->getHeight(); { args.GetReturnValue().Set( v8::Number::New(isolate, value) ); return; };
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

            void TroupeWrap::GetScale(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::Offset value=self->getScale(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

            void TroupeWrap::GetStretching(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::Offset value=self->getStretching(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

            void TroupeWrap::GetRotation(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    double value=self->getRotation(); { args.GetReturnValue().Set( v8::Number::New(isolate, value) ); return; };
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

            void TroupeWrap::GetCenterOffset(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::Offset value=self->getCenterOffset(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

            void TroupeWrap::GetSpin(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    double value=self->getSpin(); { args.GetReturnValue().Set( v8::Number::New(isolate, value) ); return; };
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

            void TroupeWrap::SetLocation(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Point value;
                    auto isPoint = v8_ValueIsPoint(isolate, args[0], value);
                    if (!isPoint.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*isPoint)
                    {
                        if (args.Length() != 1)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 1);
                            return;
                        };
                        self->setLocation(value); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                            return;
                        }
                        double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                            return;
                        }
                        double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() != 2)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 2);
                            return;
                        };
                        self->setLocation(x, y); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void TroupeWrap::MoveTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Point value;
                    auto isPoint = v8_ValueIsPoint(isolate, args[0], value);
                    if (!isPoint.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*isPoint)
                    {
                        if (args.Length() == 1)
                        {
                            self->moveTo(value);
                            {
                                args.GetReturnValue().Set( args.This() ); return;
                            };
                        }
                        if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->moveTo(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                            return;
                        }
                        double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                            return;
                        }
                        double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() == 2)
                        {
                            self->moveTo(x, y);
                            {
                                args.GetReturnValue().Set( args.This() ); return;
                            };
                        }
                        if (!args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->moveTo(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void TroupeWrap::MoveBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Offset value;
                    auto converted = v8_ValueIsOffset(isolate, args[0], value);
                    if (!converted.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*converted)
                    {
                        if (args.Length() == 1)
                        {
                            self->moveBy(value);
                            {
                                args.GetReturnValue().Set( args.This() ); return;
                            };
                        }
                        if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->moveBy(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                            return;
                        }
                        double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                            return;
                        }
                        double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() == 2)
                        {
                            self->moveBy(x, y);
                            {
                                args.GetReturnValue().Set( args.This() ); return;
                            };
                        }
                        if (!args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->moveBy(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void TroupeWrap::SetMovement(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Vector value;
                    auto converted = v8_ValueIsVector(isolate, args[0], value);
                    if (!converted.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*converted)
                    {
                        if (args.Length() != 1)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 1);
                            return;
                        };
                        self->setMovement(value); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""xPerSecond"")");
                            return;
                        }
                        double xPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""yPerSecond"")");
                            return;
                        }
                        double yPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() != 2)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 2);
                            return;
                        };
                        self->setMovement(xPerSecond, yPerSecond); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void TroupeWrap::ChangeMovementTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Vector value;
                    auto converted = v8_ValueIsVector(isolate, args[0], value);
                    if (!converted.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*converted)
                    {
                        if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeMovementTo(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""xPerSecond"")");
                            return;
                        }
                        double xPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""yPerSecond"")");
                            return;
                        }
                        double yPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (!args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::linearTween) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeMovementTo(xPerSecond, yPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void TroupeWrap::ChangeMovementBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Vector value;
                    auto converted = v8_ValueIsVector(isolate, args[0], value);
                    if (!converted.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*converted)
                    {
                        if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeMovementBy(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""xPerSecond"")");
                            return;
                        }
                        double xPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""yPerSecond"")");
                            return;
                        }
                        double yPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (!args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::linearTween) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeMovementBy(xPerSecond, yPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void TroupeWrap::SetSize(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Offset value;
                    auto converted = v8_ValueIsOffset(isolate, args[0], value);
                    if (!converted.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*converted)
                    {
                        if (args.Length() != 1)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 1);
                            return;
                        };
                        self->setSize(value); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""width"")");
                            return;
                        }
                        double width = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""height"")");
                            return;
                        }
                        double height = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() != 2)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 2);
                            return;
                        };
                        self->setSize(width, height); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void TroupeWrap::ChangeCenterOffsetTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Offset value;
                    auto converted = v8_ValueIsOffset(isolate, args[0], value);
                    if (!converted.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*converted)
                    {
                        if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeCenterOffsetTo(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                            return;
                        }
                        double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                            return;
                        }
                        double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (!args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeCenterOffsetTo(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void TroupeWrap::ChangeCenterOffsetBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Offset value;
                    auto converted = v8_ValueIsOffset(isolate, args[0], value);
                    if (!converted.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*converted)
                    {
                        if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeCenterOffsetBy(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                            return;
                        }
                        double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                            return;
                        }
                        double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (!args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeCenterOffsetBy(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void TroupeWrap::SetWidth(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                        return;
                    }
                    double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    self->setWidth(value); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::SetHeight(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                        return;
                    }
                    double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    self->setHeight(value); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::SetRotation(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                        return;
                    }
                    double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    self->setRotation(value); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::SetSpin(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                        return;
                    }
                    double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    self->setSpin(value); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::SetGrowing(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                        return;
                    }
                    double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    self->setGrowing(value); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::SetStretching(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""widthPerSecond"")");
                        return;
                    }
                    double widthPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""heightPerSecond"")");
                        return;
                    }
                    double heightPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() != 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2);
                        return;
                    };
                    self->setStretching(widthPerSecond, heightPerSecond); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::SetScale(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                        return;
                    }
                    double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (args.Length() >= 2 && !args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                        return;
                    }
                    double y = (args.Length()<2) ? x : args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    self->setScale(x, y); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::ChangeSpinTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""radiansPerSecond"")");
                        return;
                    }
                    double radiansPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeSpinTo(radiansPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::ChangeSpinBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""radiansPerSecond"")");
                        return;
                    }
                    double radiansPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeSpinBy(radiansPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::ChangeGrowingTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""amountPerSecond"")");
                        return;
                    }
                    double amountPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeGrowingTo(amountPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::ChangeGrowingBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""amountPerSecond"")");
                        return;
                    }
                    double amountPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeGrowingBy(amountPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::ChangeStretchingTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""widthPerSecond"")");
                        return;
                    }
                    double widthPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""heightPerSecond"")");
                        return;
                    }
                    double heightPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::linearTween) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeStretchingTo(widthPerSecond, heightPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::ChangeStretchingBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""widthPerSecond"")");
                        return;
                    }
                    double widthPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""heightPerSecond"")");
                        return;
                    }
                    double heightPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::linearTween) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeStretchingBy(widthPerSecond, heightPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::ChangeScaleTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                        return;
                    }
                    double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                        return;
                    }
                    double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeScaleTo(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::ChangeScaleBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                        return;
                    }
                    double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                        return;
                    }
                    double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeScaleBy(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::Grow(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                        return;
                    }
                    double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() == 1)
                    {
                        self->grow(factor);
                        {
                            args.GetReturnValue().Set( args.This() ); return;
                        };
                    }
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->grow(factor, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::Stretch(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""widthFactor"")");
                        return;
                    }
                    double widthFactor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""heightFactor"")");
                        return;
                    }
                    double heightFactor = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() == 2)
                    {
                        self->stretch(widthFactor, heightFactor);
                        {
                            args.GetReturnValue().Set( args.This() ); return;
                        };
                    }
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->stretch(widthFactor, heightFactor, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::ResizeBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""deltaWidth"")");
                        return;
                    }
                    double deltaWidth = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""deltaHeight"")");
                        return;
                    }
                    double deltaHeight = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() == 2)
                    {
                        self->resizeBy(deltaWidth, deltaHeight);
                        {
                            args.GetReturnValue().Set( args.This() ); return;
                        };
                    }
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->resizeBy(deltaWidth, deltaHeight, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::ResizeTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""width"")");
                        return;
                    }
                    double width = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""height"")");
                        return;
                    }
                    double height = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->resizeTo(width, height, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::RotateBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""radians"")");
                        return;
                    }
                    double radians = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() == 1)
                    {
                        self->rotateBy(radians);
                        {
                            args.GetReturnValue().Set( args.This() ); return;
                        };
                    }
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""directionValue"")");
                        return;
                    }
                    double directionValue = (args.Length()<4) ? static_cast<int>(rotationDirection_AsSpecified) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(directionValue) || std::floor(directionValue) != directionValue || directionValue < 0 || directionValue > 3)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer rotation direction";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int direction = static_cast<int>(directionValue);
                    self->rotateBy(radians, durationSeconds, gEasingFunctions[easing], direction); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::RotateTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""radians"")");
                        return;
                    }
                    double radians = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() == 1)
                    {
                        self->rotateTo(radians);
                        {
                            args.GetReturnValue().Set( args.This() ); return;
                        };
                    }
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""directionValue"")");
                        return;
                    }
                    double directionValue = (args.Length()<4) ? static_cast<int>(rotationDirection_AsSpecified) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(directionValue) || std::floor(directionValue) != directionValue || directionValue < 0 || directionValue > 3)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer rotation direction";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int direction = static_cast<int>(directionValue);
                    self->rotateTo(radians, durationSeconds, gEasingFunctions[easing], direction); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::SetCenterOffset(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    }; pdg::Offset offset;
                    auto offset_isOffset = v8_ValueIsOffset(isolate, args[1 -1], offset);
                    if (!offset_isOffset.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (!*offset_isOffset)
                    {
                        v8_ThrowArgTypeException(isolate, 1, "Offset", *args[1 -1]);
                        return;
                    };
                    self->setCenterOffset(offset); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::SetFlipX(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsBoolean())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a boolean (""flip"")");
                        return;
                    }
                    bool flip = args[1 -1]->BooleanValue(isolate);
                    self->setFlipX(flip); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::SetFlipY(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsBoolean())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a boolean (""flip"")");
                        return;
                    }
                    bool flip = args[1 -1]->BooleanValue(isolate);
                    self->setFlipY(flip); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::StopMovement(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->stopMovement(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::StopSpinning(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->stopSpinning(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::StopGrowing(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->stopGrowing(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::StopStretching(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->stopStretching(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::PauseSchedule(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->pauseSchedule(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::ResumeSchedule(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->resumeSchedule(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::CancelSchedule(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->cancelSchedule(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::FlipX(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->flipX(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::FlipY(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->flipY(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::AndThen(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->andThen(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::IsFlippedX(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    try
                    {
                        ;
                        if (args.Length() != 0)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 0);
                            return;
                        };
                        { args.GetReturnValue().Set( v8::Boolean::New(isolate, self->isFlippedX()) ); return; };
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

            void TroupeWrap::IsFlippedY(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    try
                    {
                        ;
                        if (args.Length() != 0)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 0);
                            return;
                        };
                        { args.GetReturnValue().Set( v8::Boolean::New(isolate, self->isFlippedY()) ); return; };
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

            void TroupeWrap::IsSchedulePaused(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    { args.GetReturnValue().Set( v8::Boolean::New(isolate, self->isSchedulePaused()) ); return; };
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

            void TroupeWrap::HasScheduledAnimations(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    { args.GetReturnValue().Set( v8::Boolean::New(isolate, self->hasScheduledAnimations()) ); return; };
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

            void TroupeWrap::Wait(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    self->wait(durationSeconds); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::AddAnimationHelper(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    SCRIPT_DEBUG_ONLY( if (args[0].IsEmpty())
                    {
                        std::cerr << __func__<<":"<< 143 << " - NIL JS Object (" "args[0]" "|"<<*((void**)&(args[0]))<<")\n";
                    }
                    else if (!args[0]->IsObject())
                    {
                        std::cerr << __func__<<":"<< 143 << " - NOT JS Object (" "args[0]" "|"<<*((void**)&(args[0]))<<") : " << (args[0].IsEmpty() ? "empty" : args[0]->IsArray() ? "array" : args[0]->IsFunction() ? "function" : args[0]->IsStringObject() ? "string (object)" : args[0]->IsString() ? "string" : args[0]->IsNull() ? "null" : args[0]->IsUndefined() ? "undefined" : args[0]->IsNumberObject() ? "number (object)" : args[0]->IsNumber() ? "number" : args[0]->IsBoolean() ? "boolean" : args[0]->IsDate() ? "date" : args[0]->IsRegExp() ? "regexp" : args[0]->IsNativeError() ? "error" : args[0]->IsObject() ? "object" : "unknown") << "\n";
                    }
                    else
                    {
                        v8::Local<v8::Object> obj_ = args[0]->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                            v8::String::Utf8Value objNameStr(isolate, obj_->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                            char* objName = *objNameStr;
                            IAnimationHelperWrap* obj__ = dynamic_cast<IAnimationHelperWrap*>(pdg::v8script::safe_unwrap_object_wrap(obj_));
                            if (!obj__)
                        {
                            v8::Local<v8::Value> protoVal_ = obj_->GetPrototypeV2();
                                if (!protoVal_.IsEmpty() && protoVal_->IsObject())
                            {
                                obj_ = protoVal_->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                    obj__ = dynamic_cast<IAnimationHelperWrap*>(pdg::v8script::safe_unwrap_object_wrap(obj_));
                            }
                            if (obj__)
                            {
                                std::cout << __func__<<":"<< 143 << " - JS Object (""args[0]""|"<<*((void**)&(args[0]))<<"): " << objName << " - is a subclass of C++ ""IAnimationHelper""\n";
                            }
                            else
                            {
                                std::cout << __func__<<":"<< 143 << " - JS Object (""args[0]""|"<<*((void**)&(args[0]))<<"): " << objName << " - does not wrap ""IAnimationHelper""\n";
                            }
                        }
                        else
                        {
                            IAnimationHelper* obj = dynamic_cast<IAnimationHelper*>(obj__->getCppObject());
                                std::cout << __func__<<":"<< 143 << " - JS Object (""args[0]""|" << *((void**)&(args[0])) << "): " << objName<<" - wraps C++ ""IAnimationHelper"" ("<<(void*)obj<<")\n";
                        }
                    } );
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    REQUIRE_CPP_OBJECT_OR_SUBCLASS_ARG(1, helper, IAnimationHelper);
                    self->addAnimationHelper(helper);
                    { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::RemoveAnimationHelper(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    REQUIRE_CPP_OBJECT_ARG(1, helper, IAnimationHelper);
                    self->removeAnimationHelper(helper);
                    { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::ClearAnimationHelpers(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->clearAnimationHelpers();
                    { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::RecordCommand(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                try
                {
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""commandId"")");
                        return;
                    }
                    long commandId = args[1 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();
                    auto get = [&](auto value, const char* name)
                    {
                        if (!value->IsObject()) { throw std::invalid_argument("Expected options record"); }
#ifdef PDG_USING_JAVASCRIPT_CORE
                        auto key=JSStringCreateWithUTF8CString(name); auto result=JSObjectGetProperty(ctx,JSValueToObject(ctx,value,exception),key,exception); JSStringRelease(key);
                        if(exception && *exception) { throw std::invalid_argument("Unable to read animation argument"); }
                        return result;
#else
                        v8::Local<v8::Value> result;
                        if(!value.template As<v8::Object>()->Get(isolate->GetCurrentContext(),v8::String::NewFromUtf8(isolate,name).ToLocalChecked()).ToLocal(&result)) { throw std::invalid_argument("Unable to read animation argument"); }
                        return result;
#endif
                    };
                    auto number = [&](auto value) -> double
                    {
                        if (!value->IsNumber()) { throw std::invalid_argument("Expected numeric animation argument"); }
                        const double n=value->NumberValue(isolate->GetCurrentContext()).ToChecked(); if(!std::isfinite(n)) { throw std::invalid_argument("Expected finite animation argument"); }
                        return n;
                    };
                    auto boolean = [&](auto value) -> bool
                    {
                        if (!value->IsBoolean()) { throw std::invalid_argument("Expected boolean animation argument"); }
                        return value->BooleanValue(isolate);
                    };
                    auto easing = [&](auto value) -> EasingFunc
                    {
                        const double n=number(value); if(n<0 || n>=NUM_EASING_FUNCTIONS || std::floor(n)!=n) { throw std::invalid_argument("Invalid easing constant"); }
                        return gEasingFunctions[int(n)];
                    };
                    auto read = [&](int index, const std::string& kind) -> std::any
                    {
                        auto value=args[index+1];
                        if(kind=="number") return number(value);
                        if(kind=="boolean") return double(boolean(value));
                        if(kind=="string")
                        {
                            if(!value->IsString())
                            {
                                throw std::invalid_argument("Expected string animation argument");
                            } v8::String::Utf8Value text_Str(isolate, value->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                            const char* text = *text_Str;; return std::string(text);
                        }
                        if(kind=="EasingFunc") return easing(value);
                        if(kind=="Polygon")
                        {
                            if(!(dynamic_cast<PolygonWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, value)) != 0))throw std::invalid_argument("Expected Polygon");Polygon* object = 0;
                            if ((value)->IsObject())
                            {
                                v8::Local<v8::Object> object_scriptObj_ = (value)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                PolygonWrap* object__ = dynamic_cast<PolygonWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, value, &object_scriptObj_));
                                if (object__)
                                {
                                    object = object__->getCppObject();
                                }
                            };
                            if(!object)throw std::invalid_argument("Expected Polygon");return captureAnimationArgument(*object);
                        }
                        if(kind=="Point")
                        {
                            Point result; auto ok=v8_ValueIsPoint(isolate, value, result); if(!ok.has_value() || !*ok)
                            {
                                throw std::invalid_argument("Expected Point");
                            }
                            return result;
                        }
                        if(kind=="Offset")
                        {
                            Offset result; auto ok=v8_ValueIsOffset(isolate, value, result); if(!ok.has_value() || !*ok)
                            {
                                throw std::invalid_argument("Expected Offset");
                            }
                            return result;
                        }
                        if(kind=="Rect")
                        {
                            Rect result; auto ok=v8_ValueIsRect(isolate, value, result); if(!ok.has_value() || !*ok)
                            {
                                throw std::invalid_argument("Expected Rect");
                            }
                            return result;
                        }
                        if(kind=="Color")
                        {
                            Color result; auto ok=v8_ValueIsColor(isolate, value, result); if(!ok.has_value() || !*ok)
                            {
                                throw std::invalid_argument("Expected Color");
                            }
                            return result;
                        }
                        if(kind=="Camera")
                        {
                            if(value->IsNull())
                            {
                                return captureAnimationArgument(nullptr);
                            } Camera* object = 0;
                            if ((value)->IsObject())
                            {
                                v8::Local<v8::Object> object_scriptObj_ = (value)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                CameraWrap* object__ = dynamic_cast<CameraWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, value, &object_scriptObj_));
                                if (object__)
                                {
                                    object = object__->getCppObject();
                                }
                            };
                            if(!object)
                            {
                                throw std::invalid_argument("Expected Camera");
                            }
                            return captureAnimationArgument(*object);
                        }
                        if(kind=="Sprite")
                        {
                            if(value->IsNull())
                            {
                                return captureAnimationArgument(nullptr);
                            } Sprite* object = 0;
                            if ((value)->IsObject())
                            {
                                v8::Local<v8::Object> object_scriptObj_ = (value)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                SpriteWrap* object__ = dynamic_cast<SpriteWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, value, &object_scriptObj_));
                                if (object__)
                                {
                                    object = object__->getCppObject();
                                }
                            };
                            if(!object)
                            {
                                throw std::invalid_argument("Expected Sprite");
                            }
                            return captureAnimationArgument(object);
                        }
                        if(kind=="Part")
                        {
                            if(value->IsNull())
                            {
                                return captureAnimationArgument(nullptr);
                            } Part* object = 0;
                            if ((value)->IsObject())
                            {
                                v8::Local<v8::Object> object_scriptObj_ = (value)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                PartWrap* object__ = dynamic_cast<PartWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, value, &object_scriptObj_));
                                if (object__)
                                {
                                    object = object__->getCppObject();
                                }
                            };
                            if(!object)
                            {
                                throw std::invalid_argument("Expected Part");
                            }
                            return captureAnimationArgument(object);
                        }
                        if(kind=="Particle")
                        {
                            if(value->IsNull())
                            {
                                return captureAnimationArgument(nullptr);
                            } Particle* object = 0;
                            if ((value)->IsObject())
                            {
                                v8::Local<v8::Object> object_scriptObj_ = (value)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                ParticleWrap* object__ = dynamic_cast<ParticleWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, value, &object_scriptObj_));
                                if (object__)
                                {
                                    object = object__->getCppObject();
                                }
                            };
                            if(!object)
                            {
                                throw std::invalid_argument("Expected Particle");
                            }
                            return captureAnimationArgument(*object);
                        }
                        if(kind=="Animated")
                        {
                            if(value->IsNull())
                            {
                                return captureAnimationArgument(nullptr);
                            } AnimatedBase* object = 0;
                            if ((value)->IsObject())
                            {
                                v8::Local<v8::Object> object_scriptObj_ = (value)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                AnimatedBaseWrap* object__ = dynamic_cast<AnimatedBaseWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, value, &object_scriptObj_));
                                if (object__)
                                {
                                    object = object__->getCppObject();
                                }
                            };
                            if(!object)
                            {
                                throw std::invalid_argument("Expected Animated");
                            }
                            return captureAnimationArgument(*object);
                        }
#ifndef PDG_NO_GUI
                        if(kind=="Font")
                        {
                            if(value->IsNull())
                            {
                                return captureAnimationArgument(nullptr);
                            } Font* object = 0;
                            if ((value)->IsObject())
                            {
                                v8::Local<v8::Object> object_scriptObj_ = (value)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                FontWrap* object__ = dynamic_cast<FontWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, value, &object_scriptObj_));
                                if (object__)
                                {
                                    object = object__->getCppObject();
                                }
                            };
                            if(!object)
                            {
                                throw std::invalid_argument("Expected Font");
                            }
                            return captureAnimationArgument(object);
                        }
#endif
#ifndef PDG_NO_GUI
                        if(kind=="Image")
                        {
                            if(value->IsNull())
                            {
                                return captureAnimationArgument(nullptr);
                            } Image* object = 0;
                            if ((value)->IsObject())
                            {
                                v8::Local<v8::Object> object_scriptObj_ = (value)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                ImageWrap* object__ = dynamic_cast<ImageWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, value, &object_scriptObj_));
                                if (object__)
                                {
                                    object = object__->getCppObject();
                                }
                            };
                            if(!object)
                            {
                                throw std::invalid_argument("Expected Image");
                            }
                            return captureAnimationArgument(object);
                        }
#endif
#ifndef PDG_NO_GUI
                        if(kind=="Drawing")
                        {
                            if(value->IsNull())
                            {
                                return captureAnimationArgument(nullptr);
                            } Drawing* object = 0;
                            if ((value)->IsObject())
                            {
                                v8::Local<v8::Object> object_scriptObj_ = (value)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                DrawingWrap* object__ = dynamic_cast<DrawingWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, value, &object_scriptObj_));
                                if (object__)
                                {
                                    object = object__->getCppObject();
                                }
                            };
                            if(!object)
                            {
                                throw std::invalid_argument("Expected Drawing");
                            }
                            return captureAnimationArgument(*object);
                        }
#endif
#ifndef PDG_NO_SOUND
                        if(kind=="Sound")
                        {
                            if(value->IsNull())
                            {
                                return captureAnimationArgument(nullptr);
                            } Sound* object = 0;
                            if ((value)->IsObject())
                            {
                                v8::Local<v8::Object> object_scriptObj_ = (value)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                SoundWrap* object__ = dynamic_cast<SoundWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, value, &object_scriptObj_));
                                if (object__)
                                {
                                    object = object__->getCppObject();
                                }
                            };
                            if(!object)
                            {
                                throw std::invalid_argument("Expected Sound");
                            }
                            return captureAnimationArgument(object);
                        }
                        if(kind=="SoundGroup")
                        {
                            if(value->IsNull())
                            {
                                return captureAnimationArgument(nullptr);
                            } SoundGroup* object = 0;
                            if ((value)->IsObject())
                            {
                                v8::Local<v8::Object> object_scriptObj_ = (value)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                SoundGroupWrap* object__ = dynamic_cast<SoundGroupWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, value, &object_scriptObj_));
                                if (object__)
                                {
                                    object = object__->getCppObject();
                                }
                            };
                            if(!object)
                            {
                                throw std::invalid_argument("Expected SoundGroup");
                            }
                            return captureAnimationArgument(object);
                        }
                        if(kind=="SoundEmitter")
                        {
                            if(value->IsNull())
                            {
                                return captureAnimationArgument(nullptr);
                            } SoundEmitter* object = 0;
                            if ((value)->IsObject())
                            {
                                v8::Local<v8::Object> object_scriptObj_ = (value)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                SoundEmitterWrap* object__ = dynamic_cast<SoundEmitterWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, value, &object_scriptObj_));
                                if (object__)
                                {
                                    object = object__->getCppObject();
                                }
                            };
                            if(!object)
                            {
                                throw std::invalid_argument("Expected SoundEmitter");
                            }
                            return captureAnimationArgument(object);
                        }
#endif
                        if(kind=="Scene")
                        {
                            if(value->IsNull())
                            {
                                return captureAnimationArgument(nullptr);
                            } Scene* object = 0;
                            if ((value)->IsObject())
                            {
                                v8::Local<v8::Object> object_scriptObj_ = (value)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                SceneWrap* object__ = dynamic_cast<SceneWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, value, &object_scriptObj_));
                                if (object__)
                                {
                                    object = object__->getCppObject();
                                }
                            };
                            if(!object)
                            {
                                throw std::invalid_argument("Expected Scene");
                            }
                            return captureAnimationArgument(object);
                        }
                        if(kind=="SoundClock" || kind=="SoundPausePolicy" || kind=="SoundSpatialMode") return number(value);
                        if(kind=="AffineTransform") { glm::mat3 m(1.f); m[0][0]=number(get(value,"a"));m[0][1]=number(get(value,"b"));m[1][0]=number(get(value,"c"));m[1][1]=number(get(value,"d"));m[2][0]=number(get(value,"tx"));m[2][1]=number(get(value,"ty"));return m; }
                        auto numericField = [&](const char* key,double fallback) { auto v=get(value,key); return v->IsUndefined()?fallback:number(v); };
                        if(kind=="ParticleTrailOptions") return readParticleTrailOptions(numericField,[&](Color fallback)
                        {
                            auto v=get(value,"color");if(v->IsUndefined())return fallback;Color result;auto ok=v8_ValueIsColor(isolate, v, result);if(!ok.has_value() || !*ok)
                            {
                                throw std::invalid_argument("Expected trail Color");
                            }
                            return result;
                        });
                        if(kind=="RigPhysicsDriveSettings") { RigPhysicsDriveSettings s; s.maxForce=numericField("maxForce",s.maxForce);s.maxTorque=numericField("maxTorque",s.maxTorque);s.frequency=numericField("frequency",s.frequency);s.dampingRatio=numericField("dampingRatio",s.dampingRatio);s.direction=int(numericField("direction",s.direction));return s; }
                        if(kind=="CameraMatchOptions")
                        {
                            CameraMatchOptions s;
                            auto sourceValue=get(value,"matchSource"),targetValue=get(value,"matchTarget");
                            Sprite* source = 0;
                            if ((sourceValue)->IsObject())
                            {
                                v8::Local<v8::Object> source_scriptObj_ = (sourceValue)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                SpriteWrap* source__ = dynamic_cast<SpriteWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, sourceValue, &source_scriptObj_));
                                if (source__)
                                {
                                    source = source__->getCppObject();
                                }
                            }; Sprite* destination = 0;
                            if ((targetValue)->IsObject())
                            {
                                v8::Local<v8::Object> destination_scriptObj_ = (targetValue)->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                SpriteWrap* destination__ = dynamic_cast<SpriteWrap*>(pdg::v8script::safe_unwrap_object_wrap_or_prototype(isolate, targetValue, &destination_scriptObj_));
                                if (destination__)
                                {
                                    destination = destination__->getCppObject();
                                }
                            };
                            if(!source || !destination) { throw std::invalid_argument("Expected matchSource and matchTarget Sprites"); }
                            s.matchSource=source;s.matchTarget=destination;
                            s.mode=CameraMatchMode(int(numericField("mode",s.mode)));s.approachSeconds=numericField("approachSeconds",s.approachSeconds);s.settleSeconds=numericField("settleSeconds",s.settleSeconds);s.fadeSeconds=numericField("fadeSeconds",s.fadeSeconds);
                            auto restore=get(value,"settleReturnsCamera");if(!restore->IsUndefined())s.settleReturnsCamera=boolean(restore);
                            auto a=get(value,"approachEasing"),b=get(value,"settleEasing"),c=get(value,"fadeEasing");if(!a->IsUndefined())s.approachEasing=easing(a);if(!b->IsUndefined())s.settleEasing=easing(b);if(!c->IsUndefined())s.fadeEasing=easing(c);return captureRecorderMatchOptions(s);
                        }
                        throw std::invalid_argument("Unsupported animation argument type");
                    };
                    recordScriptCommand(*self, commandId, args.Length()-1, read); { args.GetReturnValue().Set( args.This() ); return; };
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

            void TroupeWrap::SetLayer(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                ;
                REQUIRE_CPP_OBJECT_ARG(1,layer,SpriteLayer);
                try
                {
                    self->setLayer(layer);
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

            void TroupeWrap::GetLayer(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                ;
                if (!self->getLayer()) { args.GetReturnValue().SetNull(); return; };
                if (self->getLayer()->mSpriteLayerScriptObj.IsEmpty())
                {
                    { args.GetReturnValue().Set( SpriteLayerWrap::NewFromCpp(isolate, self->getLayer()) ); return; };
                }
                else
                {
                    v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, self->getLayer()->mSpriteLayerScriptObj );
                    { args.GetReturnValue().Set( obj__ ); return; };
                };
            }

            void TroupeWrap::Add(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 1)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 1);
                    return;
                };
#ifdef PDG_USING_V8
                auto* member=V8_GetAnimationTarget(isolate,args[0]);
#else
                auto* member=JSC_GetAnimationTarget(ctx,args[0]);
#endif
                if(!member)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an Animated target";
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
                }
                try
                {
                    self->add(*member);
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

            void TroupeWrap::Remove(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 1)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 1);
                    return;
                };
#ifdef PDG_USING_V8
                auto* member=V8_GetAnimationTarget(isolate,args[0]);
#else
                auto* member=JSC_GetAnimationTarget(ctx,args[0]);
#endif
                if(!member)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an Animated target";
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
                }
                try
                {
                    self->remove(*member);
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

            void TroupeWrap::Clear(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };
                try
                {
                    self->clear();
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

            void TroupeWrap::Contains(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 1)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 1);
                    return;
                };
#ifdef PDG_USING_V8
                auto* member=V8_GetAnimationTarget(isolate,args[0]);
#else
                auto* member=JSC_GetAnimationTarget(ctx,args[0]);
#endif
                if(!member)
                {
                    std::ostringstream excpt_;
                    excpt_ << "Expected an Animated target";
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
                }
                { args.GetReturnValue().Set( v8::Boolean::New(isolate, self->contains(*member)) ); return; };
            }

            void TroupeWrap::GetNthMember(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                ;
                if (!args[1 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 1, "a number (""index"")");
                    return;
                }
                long index = args[1 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();auto* member=self->getNthMember(index);
                if(!member)
                {
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                }
#ifdef PDG_USING_V8
                if(!member->mAnimatedScriptObj.IsEmpty())
                {
                    {
                        args.GetReturnValue().Set( v8::Local<v8::Object>::New(isolate,member->mAnimatedScriptObj) ); return;
                    };
                }
#else
                if(member->mAnimatedScriptObj)
                {
                    {
                        args.GetReturnValue().Set( member->mAnimatedScriptObj ); return;
                    };
                }
#endif
                if(auto* value=dynamic_cast<Troupe*>(member))
                {
                    if (!value)
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                    { args.GetReturnValue().Set( TroupeWrap::NewFromCpp(isolate, value) ); return; };
                    ;
                }
                if(auto* value=dynamic_cast<Sprite*>(member))
                {
                    if (!value)
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                    { args.GetReturnValue().Set( SpriteWrap::NewFromCpp(isolate, value) ); return; };
                    ;
                }
                if(auto* value=dynamic_cast<Part*>(member))
                {
                    if (!value)
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                    { args.GetReturnValue().Set( PartWrap::NewFromCpp(isolate, value) ); return; };
                    ;
                }
                if(auto* value=dynamic_cast<Particle*>(member))
                {
                    if (!value)
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                    { args.GetReturnValue().Set( ParticleWrap::NewFromCpp(isolate, value) ); return; };
                    ;
                }
                if(auto* value=dynamic_cast<ParticleEmitter*>(member))
                {
                    if (!value)
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                    { args.GetReturnValue().Set( ParticleEmitterWrap::NewFromCpp(isolate, value) ); return; };
                    ;
                }
                if(auto* value=dynamic_cast<Camera*>(member))
                {
                    if (!value)
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                    { args.GetReturnValue().Set( CameraWrap::NewFromCpp(isolate, value) ); return; };
                    ;
                }
                if(auto* value=dynamic_cast<IKTarget*>(member))
                {
                    if (!value)
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                    { args.GetReturnValue().Set( IKTargetWrap::NewFromCpp(isolate, value) ); return; };
                    ;
                }
                if(auto* value=dynamic_cast<AnimatedAttributesBase*>(member))
                {
                    if (!value)
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                    { args.GetReturnValue().Set( AnimatedAttributesBaseWrap::NewFromCpp(isolate, value) ); return; };
                    ;
                }
                if(auto* value=dynamic_cast<Bone*>(member))
                {
                    if (!value)
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                    { args.GetReturnValue().Set( BoneWrap::NewFromCpp(isolate, value) ); return; };
                    ;
                }
#ifndef PDG_NO_SOUND
                if(auto* value=dynamic_cast<SoundGroup*>(member))
                {
                    if (!value)
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                    { args.GetReturnValue().Set( SoundGroupWrap::NewFromCpp(isolate, value) ); return; };
                    ;
                }
#endif
#ifndef PDG_NO_SOUND
                if(auto* value=dynamic_cast<SoundEmitter*>(member))
                {
                    if (!value)
                    {
                        args.GetReturnValue().SetNull(); return;
                    };
                    { args.GetReturnValue().Set( SoundEmitterWrap::NewFromCpp(isolate, value) ); return; };
                    ;
                }
#endif
                if (!member) { args.GetReturnValue().SetNull(); return; };
                { args.GetReturnValue().Set( AnimatedBaseWrap::NewFromCpp(isolate, member) ); return; };
                ;
            }

            void TroupeWrap::GetMemberCount(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                TroupeWrap* objWrapper = jswrap::ObjectWrap::Unwrap<TroupeWrap>(args.This());
                Troupe* self = dynamic_cast<Troupe*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };
                {
                    args.GetReturnValue().Set( v8::Integer::NewFromUnsigned(isolate, self->getMemberCount()) ); return;
                };
            }
            void CleanupTroupeScriptObject(v8::UniquePersistent<v8::Object> &obj) { }

        }

        namespace pdg
        {
#ifdef PDG_USING_JAVASCRIPT_CORE
            Gear* New_Gear(const v8::FunctionCallbackInfo<v8::Value>& args) { return nullptr; }
            static void Gear_finalize(JSObjectRef object)
            {
                auto* gear=static_cast<Gear*>(JSObjectGetPrivate(object));
                if(gear){gear->mGearScriptObj=nullptr;JSObjectSetPrivate(object,nullptr);gear->release();}
            }
#define GEAR_SAVE_WEAK(cppObj,obj) cppObj->mGearScriptObj=obj
#else
#define GEAR_SAVE_WEAK(cppObj,obj) cppObj->mGearScriptObj.Reset(isolate,obj);cppObj->mGearScriptObj.SetWeak()
            GearWrap::GearWrap(const v8::FunctionCallbackInfo<v8::Value>& args):cppPtr_(nullptr){}
            GearWrap::~GearWrap()
            {
                if(cppPtr_)
                {
                    cppPtr_->mGearScriptObj.Reset();cppPtr_->release();cppPtr_=nullptr;
                }
            }
#endif
            static bool s_Gear_InNewFromCpp = false;

            void GearWrap::New(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();

                if (args.IsConstructCall() && !s_Gear_InNewFromCpp)
                {
                    v8::Local<v8::String> error_msg = v8::String::NewFromUtf8(isolate,
                        "Gear" " cannot be instantiated with 'new'. Use the factory function: pdg." "pdg.gear" "()"
                        ).ToLocalChecked();
                    isolate->ThrowException(v8::Exception::TypeError(error_msg));
                    return;
                }

                GearWrap* objWrapper = new GearWrap(args);
                objWrapper->Wrap(args.This());

                if (s_HaveSavedError)
                {
                    s_HaveSavedError = false;
                    v8::Local<v8::Value> s_err_ = v8::Local<v8::Value>::New(isolate, s_SavedError);
                    isolate->ThrowException(s_err_);
                };
                { args.GetReturnValue().Set( args.This() ); return; };
            }

            v8::Local<v8::Object> GearWrap::NewFromCpp(v8::Isolate* isolate, Gear* cppObj)
            {
                s_Gear_InNewFromCpp = true;
                v8::EscapableHandleScope scope(isolate);
                v8::Local<v8::FunctionTemplate> constructor = v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_);
                v8::MaybeLocal<v8::Function> maybeFunc = constructor->GetFunction(isolate->GetCurrentContext());
                if (maybeFunc.IsEmpty())
                {
                    s_Gear_InNewFromCpp = false;
                    return v8::Local<v8::Object>();
                }
                v8::Local<v8::Function> func = maybeFunc.ToLocalChecked();
                v8::MaybeLocal<v8::Object> maybeInstance = func->NewInstance(isolate->GetCurrentContext());
                if (maybeInstance.IsEmpty())
                {
                    s_Gear_InNewFromCpp = false;
                    return v8::Local<v8::Object>();
                }
                v8::Local<v8::Object> instance = maybeInstance.ToLocalChecked();
                GearWrap* objWrapper = jswrap::ObjectWrap::Unwrap<GearWrap>(instance);
                {
                    [[maybe_unused]] v8::Local<v8::Object> obj = instance;
                    GEAR_SAVE_WEAK(cppObj,obj);cppObj->addRef();
                }
                DEBUG_ASSERT(objWrapper->cppPtr_ == 0, "NewFromCpp() already have C++ object!");
                if (objWrapper->cppPtr_) objWrapper->cppPtr_->release();
                objWrapper->cppPtr_ = cppObj;
                s_Gear_InNewFromCpp = false;
                return scope.Escape(instance);
            }

            v8::Persistent<v8::FunctionTemplate> GearWrap::constructorTpl_;

            void GearWrap::Init(v8::Isolate* isolate, v8::Local<v8::Object> target)
            {

                static bool initialized = false;
                if (initialized)
                {
                    return;
                }
                initialized = true;
                v8::Local<v8::FunctionTemplate> t = v8::FunctionTemplate::New(isolate, New);
                t->InstanceTemplate()->SetInternalFieldCount(1);
                v8::Local<v8::String> name_str = v8::String::NewFromUtf8(isolate, "Gear").ToLocalChecked();
                t->SetClassName(name_str);
                constructorTpl_.Reset(isolate, t);
                v8::Local<v8::Signature> Control_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Control_Tpl =
                    v8::FunctionTemplate::New(isolate, Control, v8::Local<v8::Value>(), Control_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "_control").ToLocalChecked(), Control_Tpl);
                v8::Local<v8::Signature> IsActive_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> IsActive_Tpl =
                    v8::FunctionTemplate::New(isolate, IsActive, v8::Local<v8::Value>(), IsActive_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "isActive").ToLocalChecked(), IsActive_Tpl);
                v8::Local<v8::Signature> GetError_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetError_Tpl =
                    v8::FunctionTemplate::New(isolate, GetError, v8::Local<v8::Value>(), GetError_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getError").ToLocalChecked(), GetError_Tpl);
                v8::Local<v8::Signature> Dispose_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Dispose_Tpl =
                    v8::FunctionTemplate::New(isolate, Dispose, v8::Local<v8::Value>(), Dispose_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "dispose").ToLocalChecked(), Dispose_Tpl);
                v8::Local<v8::Function> func = t->GetFunction(isolate->GetCurrentContext()).ToLocalChecked();
                target->Set(isolate->GetCurrentContext(), name_str, func).ToChecked();

            }
#undef GEAR_SAVE_WEAK

            void GearWrap::Control(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                GearWrap* objWrapper = jswrap::ObjectWrap::Unwrap<GearWrap>(args.This());
                Gear* self = dynamic_cast<Gear*>(objWrapper->cppPtr_);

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
                    auto output=self->scriptControl(int(operation),input);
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

            void GearWrap::IsActive(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                GearWrap* objWrapper = jswrap::ObjectWrap::Unwrap<GearWrap>(args.This());
                Gear* self = dynamic_cast<Gear*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };
                {
                    args.GetReturnValue().Set( v8::Boolean::New(isolate, self->isActive()) ); return;
                };
            }

            void GearWrap::GetError(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                GearWrap* objWrapper = jswrap::ObjectWrap::Unwrap<GearWrap>(args.This());
                Gear* self = dynamic_cast<Gear*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };
                {
                    args.GetReturnValue().Set( v8::String::NewFromUtf8(isolate, self->getError().c_str()).ToLocalChecked() ); return;
                };
            }

            void GearWrap::Dispose(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                GearWrap* objWrapper = jswrap::ObjectWrap::Unwrap<GearWrap>(args.This());
                Gear* self = dynamic_cast<Gear*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };self->dispose();args.GetReturnValue().SetUndefined();
            }
            void CreateGear(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                ;
                try
                {
                    if (args.Length() != 7)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 7);
                        return;
                    };
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""ratio"")");
                        return;
                    }
                    double ratio = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();if (!args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""phase"")");
                        return;
                    }
                    double phase = args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();if (!args[5 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 5, "a number (""maxTorque"")");
                        return;
                    }
                    double maxTorque = args[5 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();if (!args[6 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 6, "a number (""mode"")");
                        return;
                    }
                    long mode = args[6 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();if (!args[7 -1]->IsBoolean())
                    {
                        v8_ThrowArgTypeException(isolate, 7, "a boolean (""capturePhase"")");
                        return;
                    }
                    bool capturePhase = args[7 -1]->BooleanValue(isolate);
#ifdef PDG_USING_V8
                    auto* source=V8_GetAnimationTarget(isolate,args[0]);auto* target=V8_GetAnimationTarget(isolate,args[1]);
#else
                    auto* source=JSC_GetAnimationTarget(ctx,args[0]);auto* target=JSC_GetAnimationTarget(ctx,args[1]);
#endif
                    auto* result=gearFromParameters(source,target,ratio,phase,maxTorque,mode,capturePhase);if (!result) { args.GetReturnValue().SetNull(); return; };
                    if (result->mGearScriptObj.IsEmpty())
                    {
                        { args.GetReturnValue().Set( GearWrap::NewFromCpp(isolate, result) ); return; };
                    }
                    else
                    {
                        v8::Local<v8::Object> obj__ = v8::Local<v8::Object>::New(isolate, result->mGearScriptObj );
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

        namespace pdg
        {
#ifdef PDG_USING_JAVASCRIPT_CORE
            IKController* New_IKController(const v8::FunctionCallbackInfo<v8::Value>& args) { return nullptr; }
            static void IKController_finalize(JSObjectRef object)
            {
                auto* controller=static_cast<IKController*>(JSObjectGetPrivate(object));
                if(controller){controller->mIKControllerScriptObj=nullptr;JSObjectSetPrivate(object,nullptr);controller->release();}
            }
#define IK_SAVE_WEAK(cppObj,obj) cppObj->mIKControllerScriptObj=obj
#else
#define IK_SAVE_WEAK(cppObj,obj) cppObj->mIKControllerScriptObj.Reset(isolate,obj);cppObj->mIKControllerScriptObj.SetWeak()
            IKControllerWrap::IKControllerWrap(const v8::FunctionCallbackInfo<v8::Value>& args):cppPtr_(nullptr){}
            IKControllerWrap::~IKControllerWrap()
            {
                if(cppPtr_)
                {
                    cppPtr_->mIKControllerScriptObj.Reset();cppPtr_->release();cppPtr_=nullptr;
                }
            }
#endif
            static bool s_IKController_InNewFromCpp = false;

            void IKControllerWrap::New(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();

                if (args.IsConstructCall() && !s_IKController_InNewFromCpp)
                {
                    v8::Local<v8::String> error_msg = v8::String::NewFromUtf8(isolate,
                        "IKController" " cannot be instantiated with 'new'. Use the factory function: pdg." "Sprite.createIK" "()"
                        ).ToLocalChecked();
                    isolate->ThrowException(v8::Exception::TypeError(error_msg));
                    return;
                }

                IKControllerWrap* objWrapper = new IKControllerWrap(args);
                objWrapper->Wrap(args.This());

                if (s_HaveSavedError)
                {
                    s_HaveSavedError = false;
                    v8::Local<v8::Value> s_err_ = v8::Local<v8::Value>::New(isolate, s_SavedError);
                    isolate->ThrowException(s_err_);
                };
                { args.GetReturnValue().Set( args.This() ); return; };
            }

            v8::Local<v8::Object> IKControllerWrap::NewFromCpp(v8::Isolate* isolate, IKController* cppObj)
            {
                s_IKController_InNewFromCpp = true;
                v8::EscapableHandleScope scope(isolate);
                v8::Local<v8::FunctionTemplate> constructor = v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_);
                v8::MaybeLocal<v8::Function> maybeFunc = constructor->GetFunction(isolate->GetCurrentContext());
                if (maybeFunc.IsEmpty())
                {
                    s_IKController_InNewFromCpp = false;
                    return v8::Local<v8::Object>();
                }
                v8::Local<v8::Function> func = maybeFunc.ToLocalChecked();
                v8::MaybeLocal<v8::Object> maybeInstance = func->NewInstance(isolate->GetCurrentContext());
                if (maybeInstance.IsEmpty())
                {
                    s_IKController_InNewFromCpp = false;
                    return v8::Local<v8::Object>();
                }
                v8::Local<v8::Object> instance = maybeInstance.ToLocalChecked();
                IKControllerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKControllerWrap>(instance);
                {
                    [[maybe_unused]] v8::Local<v8::Object> obj = instance;
                    IK_SAVE_WEAK(cppObj,obj);cppObj->addRef();
                }
                DEBUG_ASSERT(objWrapper->cppPtr_ == 0, "NewFromCpp() already have C++ object!");
                if (objWrapper->cppPtr_) objWrapper->cppPtr_->release();
                objWrapper->cppPtr_ = cppObj;
                s_IKController_InNewFromCpp = false;
                return scope.Escape(instance);
            }

            v8::Persistent<v8::FunctionTemplate> IKControllerWrap::constructorTpl_;

            void IKControllerWrap::Init(v8::Isolate* isolate, v8::Local<v8::Object> target)
            {

                static bool initialized = false;
                if (initialized)
                {
                    return;
                }
                initialized = true;
                v8::Local<v8::FunctionTemplate> t = v8::FunctionTemplate::New(isolate, New);
                t->InstanceTemplate()->SetInternalFieldCount(1);
                v8::Local<v8::String> name_str = v8::String::NewFromUtf8(isolate, "IKController").ToLocalChecked();
                t->SetClassName(name_str);
                constructorTpl_.Reset(isolate, t);
                v8::Local<v8::Signature> Control_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Control_Tpl =
                    v8::FunctionTemplate::New(isolate, Control, v8::Local<v8::Value>(), Control_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "_control").ToLocalChecked(), Control_Tpl);
                v8::Local<v8::Signature> IsPresent_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> IsPresent_Tpl =
                    v8::FunctionTemplate::New(isolate, IsPresent, v8::Local<v8::Value>(), IsPresent_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "isPresent").ToLocalChecked(), IsPresent_Tpl);
                v8::Local<v8::Signature> GetError_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetError_Tpl =
                    v8::FunctionTemplate::New(isolate, GetError, v8::Local<v8::Value>(), GetError_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getError").ToLocalChecked(), GetError_Tpl);
                v8::Local<v8::Signature> Dispose_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Dispose_Tpl =
                    v8::FunctionTemplate::New(isolate, Dispose, v8::Local<v8::Value>(), Dispose_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "dispose").ToLocalChecked(), Dispose_Tpl);
                v8::Local<v8::Function> func = t->GetFunction(isolate->GetCurrentContext()).ToLocalChecked();
                target->Set(isolate->GetCurrentContext(), name_str, func).ToChecked();

            }
#undef IK_SAVE_WEAK

            void IKControllerWrap::Control(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKControllerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKControllerWrap>(args.This());
                IKController* self = dynamic_cast<IKController*>(objWrapper->cppPtr_);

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
                    auto output=self->scriptControl(int(operation),input);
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

            void IKControllerWrap::IsPresent(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKControllerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKControllerWrap>(args.This());
                IKController* self = dynamic_cast<IKController*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };
                {
                    args.GetReturnValue().Set( v8::Boolean::New(isolate, self->isPresent()) ); return;
                };
            }

            void IKControllerWrap::GetError(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKControllerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKControllerWrap>(args.This());
                IKController* self = dynamic_cast<IKController*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };
                {
                    args.GetReturnValue().Set( v8::String::NewFromUtf8(isolate, self->getError().c_str()).ToLocalChecked() ); return;
                };
            }

            void IKControllerWrap::Dispose(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKControllerWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKControllerWrap>(args.This());
                IKController* self = dynamic_cast<IKController*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };
                try
                {
                    self->dispose();args.GetReturnValue().SetUndefined();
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
#ifdef PDG_USING_JAVASCRIPT_CORE
            IKTarget* New_IKTarget(const v8::FunctionCallbackInfo<v8::Value>& args) { return nullptr; }
            static void IKTarget_finalize(JSObjectRef object)
            {
                auto* target = static_cast<IKTarget*>(JSObjectGetPrivate(object));
                if (!target) return;
                target->mIKTargetScriptObj = nullptr;
                target->mAnimatedScriptObj = nullptr;
                JSObjectSetPrivate(object, nullptr);
                target->release();
            }
#define IKTARGET_SAVE_WEAK(cppObj, obj) cppObj->mIKTargetScriptObj = obj; cppObj->mAnimatedScriptObj = obj
#else
#define IKTARGET_SAVE_WEAK(cppObj, obj) cppObj->mIKTargetScriptObj.Reset(isolate,obj); cppObj->mIKTargetScriptObj.SetWeak(); cppObj->mAnimatedScriptObj.Reset(isolate,obj); cppObj->mAnimatedScriptObj.SetWeak()
            IKTargetWrap::IKTargetWrap(const v8::FunctionCallbackInfo<v8::Value>& args) : cppPtr_(nullptr) {}
            IKTargetWrap::~IKTargetWrap()
            {
                if (cppPtr_)
                {
                    cppPtr_->mIKTargetScriptObj.Reset(); cppPtr_->mAnimatedScriptObj.Reset();
                    cppPtr_->release(); cppPtr_ = nullptr;
                }
            }
#endif

            static bool s_IKTarget_InNewFromCpp = false;

            void IKTargetWrap::New(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();

                if (args.IsConstructCall() && !s_IKTarget_InNewFromCpp)
                {
                    v8::Local<v8::String> error_msg = v8::String::NewFromUtf8(isolate,
                        "IKTarget" " cannot be instantiated with 'new'. Use the factory function: pdg." "Part.ik" "()"
                        ).ToLocalChecked();
                    isolate->ThrowException(v8::Exception::TypeError(error_msg));
                    return;
                }

                IKTargetWrap* objWrapper = new IKTargetWrap(args);
                objWrapper->Wrap(args.This());

                if (s_HaveSavedError)
                {
                    s_HaveSavedError = false;
                    v8::Local<v8::Value> s_err_ = v8::Local<v8::Value>::New(isolate, s_SavedError);
                    isolate->ThrowException(s_err_);
                };
                { args.GetReturnValue().Set( args.This() ); return; };
            }

            v8::Local<v8::Object> IKTargetWrap::NewFromCpp(v8::Isolate* isolate, IKTarget* cppObj)
            {
                s_IKTarget_InNewFromCpp = true;
                v8::EscapableHandleScope scope(isolate);
                v8::Local<v8::FunctionTemplate> constructor = v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_);
                v8::MaybeLocal<v8::Function> maybeFunc = constructor->GetFunction(isolate->GetCurrentContext());
                if (maybeFunc.IsEmpty())
                {
                    s_IKTarget_InNewFromCpp = false;
                    return v8::Local<v8::Object>();
                }
                v8::Local<v8::Function> func = maybeFunc.ToLocalChecked();
                v8::MaybeLocal<v8::Object> maybeInstance = func->NewInstance(isolate->GetCurrentContext());
                if (maybeInstance.IsEmpty())
                {
                    s_IKTarget_InNewFromCpp = false;
                    return v8::Local<v8::Object>();
                }
                v8::Local<v8::Object> instance = maybeInstance.ToLocalChecked();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(instance);
                {
                    [[maybe_unused]] v8::Local<v8::Object> obj = instance;
                    IKTARGET_SAVE_WEAK(cppObj, obj); cppObj->addRef();
                }
                DEBUG_ASSERT(objWrapper->cppPtr_ == 0, "NewFromCpp() already have C++ object!");
                if (objWrapper->cppPtr_) objWrapper->cppPtr_->release();
                objWrapper->cppPtr_ = cppObj;
                s_IKTarget_InNewFromCpp = false;
                return scope.Escape(instance);
            }

            v8::Persistent<v8::FunctionTemplate> IKTargetWrap::constructorTpl_;

            void IKTargetWrap::Init(v8::Isolate* isolate, v8::Local<v8::Object> target)
            {

                static bool initialized = false;
                if (initialized)
                {
                    return;
                }
                initialized = true;
                v8::Local<v8::FunctionTemplate> t = v8::FunctionTemplate::New(isolate, New);
                t->Inherit(AnimatedBaseWrap::GetTemplate(isolate));
                t->InstanceTemplate()->SetInternalFieldCount(1);
                v8::Local<v8::String> name_str = v8::String::NewFromUtf8(isolate, "IKTarget").ToLocalChecked();
                t->SetClassName(name_str);
                constructorTpl_.Reset(isolate, t);
                v8::Local<v8::Signature> PlayScript_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> PlayScript_Tpl =
                    v8::FunctionTemplate::New(isolate, PlayScript, v8::Local<v8::Value>(), PlayScript_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "playScript").ToLocalChecked(), PlayScript_Tpl);
                v8::Local<v8::Signature> Batch_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Batch_Tpl =
                    v8::FunctionTemplate::New(isolate, Batch, v8::Local<v8::Value>(), Batch_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "batch").ToLocalChecked(), Batch_Tpl);
                v8::Local<v8::Signature> EndBatch_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> EndBatch_Tpl =
                    v8::FunctionTemplate::New(isolate, EndBatch, v8::Local<v8::Value>(), EndBatch_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "endBatch").ToLocalChecked(), EndBatch_Tpl);
                v8::Local<v8::Signature> Series_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Series_Tpl =
                    v8::FunctionTemplate::New(isolate, Series, v8::Local<v8::Value>(), Series_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "series").ToLocalChecked(), Series_Tpl);
                v8::Local<v8::Signature> EndSeries_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> EndSeries_Tpl =
                    v8::FunctionTemplate::New(isolate, EndSeries, v8::Local<v8::Value>(), EndSeries_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "endSeries").ToLocalChecked(), EndSeries_Tpl);
                v8::Local<v8::Signature> AndAlso_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> AndAlso_Tpl =
                    v8::FunctionTemplate::New(isolate, AndAlso, v8::Local<v8::Value>(), AndAlso_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "andAlso").ToLocalChecked(), AndAlso_Tpl);
                v8::Local<v8::Signature> Stagger_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Stagger_Tpl =
                    v8::FunctionTemplate::New(isolate, Stagger, v8::Local<v8::Value>(), Stagger_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stagger").ToLocalChecked(), Stagger_Tpl);
                v8::Local<v8::Signature> RegisterAnimatedValue_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> RegisterAnimatedValue_Tpl =
                    v8::FunctionTemplate::New(isolate, RegisterAnimatedValue, v8::Local<v8::Value>(), RegisterAnimatedValue_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "registerAnimatedValue").ToLocalChecked(), RegisterAnimatedValue_Tpl);
                v8::Local<v8::Signature> UnregisterAnimatedValue_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> UnregisterAnimatedValue_Tpl =
                    v8::FunctionTemplate::New(isolate, UnregisterAnimatedValue, v8::Local<v8::Value>(), UnregisterAnimatedValue_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "unregisterAnimatedValue").ToLocalChecked(), UnregisterAnimatedValue_Tpl);
                v8::Local<v8::Signature> AnimateValueTo_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> AnimateValueTo_Tpl =
                    v8::FunctionTemplate::New(isolate, AnimateValueTo, v8::Local<v8::Value>(), AnimateValueTo_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "animateValueTo").ToLocalChecked(), AnimateValueTo_Tpl);
                v8::Local<v8::Signature> AnimateValueBy_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> AnimateValueBy_Tpl =
                    v8::FunctionTemplate::New(isolate, AnimateValueBy, v8::Local<v8::Value>(), AnimateValueBy_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "animateValueBy").ToLocalChecked(), AnimateValueBy_Tpl);
                v8::Local<v8::Signature> StaggerOptions_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> StaggerOptions_Tpl =
                    v8::FunctionTemplate::New(isolate, StaggerOptions, v8::Local<v8::Value>(), StaggerOptions_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "_staggerOptions").ToLocalChecked(), StaggerOptions_Tpl);
                v8::Local<v8::Signature> Mark_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Mark_Tpl =
                    v8::FunctionTemplate::New(isolate, Mark, v8::Local<v8::Value>(), Mark_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "mark").ToLocalChecked(), Mark_Tpl);
                v8::Local<v8::Signature> JumpToMark_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> JumpToMark_Tpl =
                    v8::FunctionTemplate::New(isolate, JumpToMark, v8::Local<v8::Value>(), JumpToMark_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "jumpToMark").ToLocalChecked(), JumpToMark_Tpl);
                v8::Local<v8::Signature> ScriptOn_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ScriptOn_Tpl =
                    v8::FunctionTemplate::New(isolate, ScriptOn, v8::Local<v8::Value>(), ScriptOn_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "on").ToLocalChecked(), ScriptOn_Tpl);
                v8::Local<v8::Signature> TriggerEvent_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> TriggerEvent_Tpl =
                    v8::FunctionTemplate::New(isolate, TriggerEvent, v8::Local<v8::Value>(), TriggerEvent_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "triggerEvent").ToLocalChecked(), TriggerEvent_Tpl);
                v8::Local<v8::Signature> OnStarted_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> OnStarted_Tpl =
                    v8::FunctionTemplate::New(isolate, OnStarted, v8::Local<v8::Value>(), OnStarted_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onStarted").ToLocalChecked(), OnStarted_Tpl);
                v8::Local<v8::Signature> OnFinished_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> OnFinished_Tpl =
                    v8::FunctionTemplate::New(isolate, OnFinished, v8::Local<v8::Value>(), OnFinished_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onFinished").ToLocalChecked(), OnFinished_Tpl);
                v8::Local<v8::Signature> OnScriptFinished_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> OnScriptFinished_Tpl =
                    v8::FunctionTemplate::New(isolate, OnScriptFinished, v8::Local<v8::Value>(), OnScriptFinished_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onScriptFinished").ToLocalChecked(), OnScriptFinished_Tpl);
                v8::Local<v8::Signature> OnMark_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> OnMark_Tpl =
                    v8::FunctionTemplate::New(isolate, OnMark, v8::Local<v8::Value>(), OnMark_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onMark").ToLocalChecked(), OnMark_Tpl);
                v8::Local<v8::Signature> OnYoyo_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> OnYoyo_Tpl =
                    v8::FunctionTemplate::New(isolate, OnYoyo, v8::Local<v8::Value>(), OnYoyo_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onYoyo").ToLocalChecked(), OnYoyo_Tpl);
                v8::Local<v8::Signature> OnRepeat_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> OnRepeat_Tpl =
                    v8::FunctionTemplate::New(isolate, OnRepeat, v8::Local<v8::Value>(), OnRepeat_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onRepeat").ToLocalChecked(), OnRepeat_Tpl);
                v8::Local<v8::Signature> OnUntilFired_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> OnUntilFired_Tpl =
                    v8::FunctionTemplate::New(isolate, OnUntilFired, v8::Local<v8::Value>(), OnUntilFired_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "onUntilFired").ToLocalChecked(), OnUntilFired_Tpl);
                v8::Local<v8::Signature> When_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> When_Tpl =
                    v8::FunctionTemplate::New(isolate, When, v8::Local<v8::Value>(), When_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "when").ToLocalChecked(), When_Tpl);
                v8::Local<v8::Signature> Otherwise_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Otherwise_Tpl =
                    v8::FunctionTemplate::New(isolate, Otherwise, v8::Local<v8::Value>(), Otherwise_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "otherwise").ToLocalChecked(), Otherwise_Tpl);
                v8::Local<v8::Signature> EndWhen_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> EndWhen_Tpl =
                    v8::FunctionTemplate::New(isolate, EndWhen, v8::Local<v8::Value>(), EndWhen_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "endWhen").ToLocalChecked(), EndWhen_Tpl);
                v8::Local<v8::Signature> EndOtherwise_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> EndOtherwise_Tpl =
                    v8::FunctionTemplate::New(isolate, EndOtherwise, v8::Local<v8::Value>(), EndOtherwise_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "endOtherwise").ToLocalChecked(), EndOtherwise_Tpl);
                v8::Local<v8::Signature> Until_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Until_Tpl =
                    v8::FunctionTemplate::New(isolate, Until, v8::Local<v8::Value>(), Until_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "until").ToLocalChecked(), Until_Tpl);
                v8::Local<v8::Signature> Yoyo_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Yoyo_Tpl =
                    v8::FunctionTemplate::New(isolate, Yoyo, v8::Local<v8::Value>(), Yoyo_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "yoyo").ToLocalChecked(), Yoyo_Tpl);
                v8::Local<v8::Signature> Repeat_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Repeat_Tpl =
                    v8::FunctionTemplate::New(isolate, Repeat, v8::Local<v8::Value>(), Repeat_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "repeat").ToLocalChecked(), Repeat_Tpl);
                v8::Local<v8::Signature> Diminish_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Diminish_Tpl =
                    v8::FunctionTemplate::New(isolate, Diminish, v8::Local<v8::Value>(), Diminish_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "diminish").ToLocalChecked(), Diminish_Tpl);
                v8::Local<v8::Signature> Increase_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Increase_Tpl =
                    v8::FunctionTemplate::New(isolate, Increase, v8::Local<v8::Value>(), Increase_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "increase").ToLocalChecked(), Increase_Tpl);
                v8::Local<v8::Signature> SlowDown_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SlowDown_Tpl =
                    v8::FunctionTemplate::New(isolate, SlowDown, v8::Local<v8::Value>(), SlowDown_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "slowDown").ToLocalChecked(), SlowDown_Tpl);
                v8::Local<v8::Signature> SpeedUp_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SpeedUp_Tpl =
                    v8::FunctionTemplate::New(isolate, SpeedUp, v8::Local<v8::Value>(), SpeedUp_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "speedUp").ToLocalChecked(), SpeedUp_Tpl);
                v8::Local<v8::Signature> StopIt_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> StopIt_Tpl =
                    v8::FunctionTemplate::New(isolate, StopIt, v8::Local<v8::Value>(), StopIt_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopIt").ToLocalChecked(), StopIt_Tpl);
                v8::Local<v8::Signature> RestartIt_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> RestartIt_Tpl =
                    v8::FunctionTemplate::New(isolate, RestartIt, v8::Local<v8::Value>(), RestartIt_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "restartIt").ToLocalChecked(), RestartIt_Tpl);
                v8::Local<v8::Signature> PauseIt_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> PauseIt_Tpl =
                    v8::FunctionTemplate::New(isolate, PauseIt, v8::Local<v8::Value>(), PauseIt_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "pauseIt").ToLocalChecked(), PauseIt_Tpl);
                v8::Local<v8::Signature> ResumeIt_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ResumeIt_Tpl =
                    v8::FunctionTemplate::New(isolate, ResumeIt, v8::Local<v8::Value>(), ResumeIt_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "resumeIt").ToLocalChecked(), ResumeIt_Tpl);
                v8::Local<v8::Signature> GetBoundingBox_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetBoundingBox_Tpl =
                    v8::FunctionTemplate::New(isolate, GetBoundingBox, v8::Local<v8::Value>(), GetBoundingBox_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getBoundingBox").ToLocalChecked(), GetBoundingBox_Tpl);
                v8::Local<v8::Signature> GetRotatedBounds_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetRotatedBounds_Tpl =
                    v8::FunctionTemplate::New(isolate, GetRotatedBounds, v8::Local<v8::Value>(), GetRotatedBounds_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getRotatedBounds").ToLocalChecked(), GetRotatedBounds_Tpl);
                v8::Local<v8::Signature> GetLocation_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetLocation_Tpl =
                    v8::FunctionTemplate::New(isolate, GetLocation, v8::Local<v8::Value>(), GetLocation_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getLocation").ToLocalChecked(), GetLocation_Tpl);
                v8::Local<v8::Signature> GetMovement_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetMovement_Tpl =
                    v8::FunctionTemplate::New(isolate, GetMovement, v8::Local<v8::Value>(), GetMovement_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getMovement").ToLocalChecked(), GetMovement_Tpl);
                v8::Local<v8::Signature> GetSize_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetSize_Tpl =
                    v8::FunctionTemplate::New(isolate, GetSize, v8::Local<v8::Value>(), GetSize_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getSize").ToLocalChecked(), GetSize_Tpl);
                v8::Local<v8::Signature> GetWidth_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetWidth_Tpl =
                    v8::FunctionTemplate::New(isolate, GetWidth, v8::Local<v8::Value>(), GetWidth_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getWidth").ToLocalChecked(), GetWidth_Tpl);
                v8::Local<v8::Signature> GetHeight_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetHeight_Tpl =
                    v8::FunctionTemplate::New(isolate, GetHeight, v8::Local<v8::Value>(), GetHeight_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getHeight").ToLocalChecked(), GetHeight_Tpl);
                v8::Local<v8::Signature> GetScale_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetScale_Tpl =
                    v8::FunctionTemplate::New(isolate, GetScale, v8::Local<v8::Value>(), GetScale_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getScale").ToLocalChecked(), GetScale_Tpl);
                v8::Local<v8::Signature> GetStretching_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetStretching_Tpl =
                    v8::FunctionTemplate::New(isolate, GetStretching, v8::Local<v8::Value>(), GetStretching_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getStretching").ToLocalChecked(), GetStretching_Tpl);
                v8::Local<v8::Signature> GetRotation_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetRotation_Tpl =
                    v8::FunctionTemplate::New(isolate, GetRotation, v8::Local<v8::Value>(), GetRotation_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getRotation").ToLocalChecked(), GetRotation_Tpl);
                v8::Local<v8::Signature> GetCenterOffset_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetCenterOffset_Tpl =
                    v8::FunctionTemplate::New(isolate, GetCenterOffset, v8::Local<v8::Value>(), GetCenterOffset_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getCenterOffset").ToLocalChecked(), GetCenterOffset_Tpl);
                v8::Local<v8::Signature> GetSpin_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetSpin_Tpl =
                    v8::FunctionTemplate::New(isolate, GetSpin, v8::Local<v8::Value>(), GetSpin_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getSpin").ToLocalChecked(), GetSpin_Tpl);
                v8::Local<v8::Signature> SetLocation_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetLocation_Tpl =
                    v8::FunctionTemplate::New(isolate, SetLocation, v8::Local<v8::Value>(), SetLocation_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setLocation").ToLocalChecked(), SetLocation_Tpl);
                v8::Local<v8::Signature> MoveTo_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> MoveTo_Tpl =
                    v8::FunctionTemplate::New(isolate, MoveTo, v8::Local<v8::Value>(), MoveTo_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "moveTo").ToLocalChecked(), MoveTo_Tpl);
                v8::Local<v8::Signature> MoveBy_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> MoveBy_Tpl =
                    v8::FunctionTemplate::New(isolate, MoveBy, v8::Local<v8::Value>(), MoveBy_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "moveBy").ToLocalChecked(), MoveBy_Tpl);
                v8::Local<v8::Signature> SetMovement_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetMovement_Tpl =
                    v8::FunctionTemplate::New(isolate, SetMovement, v8::Local<v8::Value>(), SetMovement_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setMovement").ToLocalChecked(), SetMovement_Tpl);
                v8::Local<v8::Signature> ChangeMovementTo_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ChangeMovementTo_Tpl =
                    v8::FunctionTemplate::New(isolate, ChangeMovementTo, v8::Local<v8::Value>(), ChangeMovementTo_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeMovementTo").ToLocalChecked(), ChangeMovementTo_Tpl);
                v8::Local<v8::Signature> ChangeMovementBy_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ChangeMovementBy_Tpl =
                    v8::FunctionTemplate::New(isolate, ChangeMovementBy, v8::Local<v8::Value>(), ChangeMovementBy_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeMovementBy").ToLocalChecked(), ChangeMovementBy_Tpl);
                v8::Local<v8::Signature> SetSize_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetSize_Tpl =
                    v8::FunctionTemplate::New(isolate, SetSize, v8::Local<v8::Value>(), SetSize_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setSize").ToLocalChecked(), SetSize_Tpl);
                v8::Local<v8::Signature> ChangeCenterOffsetTo_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ChangeCenterOffsetTo_Tpl =
                    v8::FunctionTemplate::New(isolate, ChangeCenterOffsetTo, v8::Local<v8::Value>(), ChangeCenterOffsetTo_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeCenterOffsetTo").ToLocalChecked(), ChangeCenterOffsetTo_Tpl);
                v8::Local<v8::Signature> ChangeCenterOffsetBy_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ChangeCenterOffsetBy_Tpl =
                    v8::FunctionTemplate::New(isolate, ChangeCenterOffsetBy, v8::Local<v8::Value>(), ChangeCenterOffsetBy_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeCenterOffsetBy").ToLocalChecked(), ChangeCenterOffsetBy_Tpl);
                v8::Local<v8::Signature> SetWidth_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetWidth_Tpl =
                    v8::FunctionTemplate::New(isolate, SetWidth, v8::Local<v8::Value>(), SetWidth_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setWidth").ToLocalChecked(), SetWidth_Tpl);
                v8::Local<v8::Signature> SetHeight_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetHeight_Tpl =
                    v8::FunctionTemplate::New(isolate, SetHeight, v8::Local<v8::Value>(), SetHeight_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setHeight").ToLocalChecked(), SetHeight_Tpl);
                v8::Local<v8::Signature> SetRotation_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetRotation_Tpl =
                    v8::FunctionTemplate::New(isolate, SetRotation, v8::Local<v8::Value>(), SetRotation_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setRotation").ToLocalChecked(), SetRotation_Tpl);
                v8::Local<v8::Signature> SetSpin_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetSpin_Tpl =
                    v8::FunctionTemplate::New(isolate, SetSpin, v8::Local<v8::Value>(), SetSpin_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setSpin").ToLocalChecked(), SetSpin_Tpl);
                v8::Local<v8::Signature> SetGrowing_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetGrowing_Tpl =
                    v8::FunctionTemplate::New(isolate, SetGrowing, v8::Local<v8::Value>(), SetGrowing_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setGrowing").ToLocalChecked(), SetGrowing_Tpl);
                v8::Local<v8::Signature> SetStretching_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetStretching_Tpl =
                    v8::FunctionTemplate::New(isolate, SetStretching, v8::Local<v8::Value>(), SetStretching_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setStretching").ToLocalChecked(), SetStretching_Tpl);
                v8::Local<v8::Signature> SetScale_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetScale_Tpl =
                    v8::FunctionTemplate::New(isolate, SetScale, v8::Local<v8::Value>(), SetScale_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setScale").ToLocalChecked(), SetScale_Tpl);
                v8::Local<v8::Signature> ChangeSpinTo_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ChangeSpinTo_Tpl =
                    v8::FunctionTemplate::New(isolate, ChangeSpinTo, v8::Local<v8::Value>(), ChangeSpinTo_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeSpinTo").ToLocalChecked(), ChangeSpinTo_Tpl);
                v8::Local<v8::Signature> ChangeSpinBy_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ChangeSpinBy_Tpl =
                    v8::FunctionTemplate::New(isolate, ChangeSpinBy, v8::Local<v8::Value>(), ChangeSpinBy_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeSpinBy").ToLocalChecked(), ChangeSpinBy_Tpl);
                v8::Local<v8::Signature> ChangeGrowingTo_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ChangeGrowingTo_Tpl =
                    v8::FunctionTemplate::New(isolate, ChangeGrowingTo, v8::Local<v8::Value>(), ChangeGrowingTo_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeGrowingTo").ToLocalChecked(), ChangeGrowingTo_Tpl);
                v8::Local<v8::Signature> ChangeGrowingBy_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ChangeGrowingBy_Tpl =
                    v8::FunctionTemplate::New(isolate, ChangeGrowingBy, v8::Local<v8::Value>(), ChangeGrowingBy_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeGrowingBy").ToLocalChecked(), ChangeGrowingBy_Tpl);
                v8::Local<v8::Signature> ChangeStretchingTo_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ChangeStretchingTo_Tpl =
                    v8::FunctionTemplate::New(isolate, ChangeStretchingTo, v8::Local<v8::Value>(), ChangeStretchingTo_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeStretchingTo").ToLocalChecked(), ChangeStretchingTo_Tpl);
                v8::Local<v8::Signature> ChangeStretchingBy_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ChangeStretchingBy_Tpl =
                    v8::FunctionTemplate::New(isolate, ChangeStretchingBy, v8::Local<v8::Value>(), ChangeStretchingBy_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeStretchingBy").ToLocalChecked(), ChangeStretchingBy_Tpl);
                v8::Local<v8::Signature> ChangeScaleTo_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ChangeScaleTo_Tpl =
                    v8::FunctionTemplate::New(isolate, ChangeScaleTo, v8::Local<v8::Value>(), ChangeScaleTo_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeScaleTo").ToLocalChecked(), ChangeScaleTo_Tpl);
                v8::Local<v8::Signature> ChangeScaleBy_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ChangeScaleBy_Tpl =
                    v8::FunctionTemplate::New(isolate, ChangeScaleBy, v8::Local<v8::Value>(), ChangeScaleBy_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "changeScaleBy").ToLocalChecked(), ChangeScaleBy_Tpl);
                v8::Local<v8::Signature> Grow_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Grow_Tpl =
                    v8::FunctionTemplate::New(isolate, Grow, v8::Local<v8::Value>(), Grow_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "grow").ToLocalChecked(), Grow_Tpl);
                v8::Local<v8::Signature> Stretch_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Stretch_Tpl =
                    v8::FunctionTemplate::New(isolate, Stretch, v8::Local<v8::Value>(), Stretch_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stretch").ToLocalChecked(), Stretch_Tpl);
                v8::Local<v8::Signature> ResizeBy_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ResizeBy_Tpl =
                    v8::FunctionTemplate::New(isolate, ResizeBy, v8::Local<v8::Value>(), ResizeBy_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "resizeBy").ToLocalChecked(), ResizeBy_Tpl);
                v8::Local<v8::Signature> ResizeTo_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ResizeTo_Tpl =
                    v8::FunctionTemplate::New(isolate, ResizeTo, v8::Local<v8::Value>(), ResizeTo_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "resizeTo").ToLocalChecked(), ResizeTo_Tpl);
                v8::Local<v8::Signature> RotateBy_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> RotateBy_Tpl =
                    v8::FunctionTemplate::New(isolate, RotateBy, v8::Local<v8::Value>(), RotateBy_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "rotateBy").ToLocalChecked(), RotateBy_Tpl);
                v8::Local<v8::Signature> RotateTo_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> RotateTo_Tpl =
                    v8::FunctionTemplate::New(isolate, RotateTo, v8::Local<v8::Value>(), RotateTo_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "rotateTo").ToLocalChecked(), RotateTo_Tpl);
                v8::Local<v8::Signature> SetCenterOffset_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetCenterOffset_Tpl =
                    v8::FunctionTemplate::New(isolate, SetCenterOffset, v8::Local<v8::Value>(), SetCenterOffset_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setCenterOffset").ToLocalChecked(), SetCenterOffset_Tpl);
                v8::Local<v8::Signature> SetFlipX_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetFlipX_Tpl =
                    v8::FunctionTemplate::New(isolate, SetFlipX, v8::Local<v8::Value>(), SetFlipX_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setFlipX").ToLocalChecked(), SetFlipX_Tpl);
                v8::Local<v8::Signature> SetFlipY_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetFlipY_Tpl =
                    v8::FunctionTemplate::New(isolate, SetFlipY, v8::Local<v8::Value>(), SetFlipY_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setFlipY").ToLocalChecked(), SetFlipY_Tpl);
                v8::Local<v8::Signature> StopMovement_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> StopMovement_Tpl =
                    v8::FunctionTemplate::New(isolate, StopMovement, v8::Local<v8::Value>(), StopMovement_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopMovement").ToLocalChecked(), StopMovement_Tpl);
                v8::Local<v8::Signature> StopSpinning_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> StopSpinning_Tpl =
                    v8::FunctionTemplate::New(isolate, StopSpinning, v8::Local<v8::Value>(), StopSpinning_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopSpinning").ToLocalChecked(), StopSpinning_Tpl);
                v8::Local<v8::Signature> StopGrowing_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> StopGrowing_Tpl =
                    v8::FunctionTemplate::New(isolate, StopGrowing, v8::Local<v8::Value>(), StopGrowing_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopGrowing").ToLocalChecked(), StopGrowing_Tpl);
                v8::Local<v8::Signature> StopStretching_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> StopStretching_Tpl =
                    v8::FunctionTemplate::New(isolate, StopStretching, v8::Local<v8::Value>(), StopStretching_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "stopStretching").ToLocalChecked(), StopStretching_Tpl);
                v8::Local<v8::Signature> PauseSchedule_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> PauseSchedule_Tpl =
                    v8::FunctionTemplate::New(isolate, PauseSchedule, v8::Local<v8::Value>(), PauseSchedule_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "pauseSchedule").ToLocalChecked(), PauseSchedule_Tpl);
                v8::Local<v8::Signature> ResumeSchedule_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ResumeSchedule_Tpl =
                    v8::FunctionTemplate::New(isolate, ResumeSchedule, v8::Local<v8::Value>(), ResumeSchedule_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "resumeSchedule").ToLocalChecked(), ResumeSchedule_Tpl);
                v8::Local<v8::Signature> CancelSchedule_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> CancelSchedule_Tpl =
                    v8::FunctionTemplate::New(isolate, CancelSchedule, v8::Local<v8::Value>(), CancelSchedule_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "cancelSchedule").ToLocalChecked(), CancelSchedule_Tpl);
                v8::Local<v8::Signature> FlipX_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> FlipX_Tpl =
                    v8::FunctionTemplate::New(isolate, FlipX, v8::Local<v8::Value>(), FlipX_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "flipX").ToLocalChecked(), FlipX_Tpl);
                v8::Local<v8::Signature> FlipY_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> FlipY_Tpl =
                    v8::FunctionTemplate::New(isolate, FlipY, v8::Local<v8::Value>(), FlipY_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "flipY").ToLocalChecked(), FlipY_Tpl);
                v8::Local<v8::Signature> AndThen_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> AndThen_Tpl =
                    v8::FunctionTemplate::New(isolate, AndThen, v8::Local<v8::Value>(), AndThen_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "andThen").ToLocalChecked(), AndThen_Tpl);
                v8::Local<v8::Signature> IsFlippedX_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> IsFlippedX_Tpl =
                    v8::FunctionTemplate::New(isolate, IsFlippedX, v8::Local<v8::Value>(), IsFlippedX_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "isFlippedX").ToLocalChecked(), IsFlippedX_Tpl);
                v8::Local<v8::Signature> IsFlippedY_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> IsFlippedY_Tpl =
                    v8::FunctionTemplate::New(isolate, IsFlippedY, v8::Local<v8::Value>(), IsFlippedY_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "isFlippedY").ToLocalChecked(), IsFlippedY_Tpl);
                v8::Local<v8::Signature> IsSchedulePaused_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> IsSchedulePaused_Tpl =
                    v8::FunctionTemplate::New(isolate, IsSchedulePaused, v8::Local<v8::Value>(), IsSchedulePaused_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "isSchedulePaused").ToLocalChecked(), IsSchedulePaused_Tpl);
                v8::Local<v8::Signature> HasScheduledAnimations_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> HasScheduledAnimations_Tpl =
                    v8::FunctionTemplate::New(isolate, HasScheduledAnimations, v8::Local<v8::Value>(), HasScheduledAnimations_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "hasScheduledAnimations").ToLocalChecked(), HasScheduledAnimations_Tpl);
                v8::Local<v8::Signature> Wait_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Wait_Tpl =
                    v8::FunctionTemplate::New(isolate, Wait, v8::Local<v8::Value>(), Wait_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "wait").ToLocalChecked(), Wait_Tpl);
                v8::Local<v8::Signature> AddAnimationHelper_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> AddAnimationHelper_Tpl =
                    v8::FunctionTemplate::New(isolate, AddAnimationHelper, v8::Local<v8::Value>(), AddAnimationHelper_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "addAnimationHelper").ToLocalChecked(), AddAnimationHelper_Tpl);
                v8::Local<v8::Signature> RemoveAnimationHelper_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> RemoveAnimationHelper_Tpl =
                    v8::FunctionTemplate::New(isolate, RemoveAnimationHelper, v8::Local<v8::Value>(), RemoveAnimationHelper_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "removeAnimationHelper").ToLocalChecked(), RemoveAnimationHelper_Tpl);
                v8::Local<v8::Signature> ClearAnimationHelpers_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ClearAnimationHelpers_Tpl =
                    v8::FunctionTemplate::New(isolate, ClearAnimationHelpers, v8::Local<v8::Value>(), ClearAnimationHelpers_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "clearAnimationHelpers").ToLocalChecked(), ClearAnimationHelpers_Tpl);
                v8::Local<v8::Signature> Activate_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> Activate_Tpl =
                    v8::FunctionTemplate::New(isolate, Activate, v8::Local<v8::Value>(), Activate_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "_activate").ToLocalChecked(), Activate_Tpl);
                v8::Local<v8::Signature> IsPresent_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> IsPresent_Tpl =
                    v8::FunctionTemplate::New(isolate, IsPresent, v8::Local<v8::Value>(), IsPresent_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "isPresent").ToLocalChecked(), IsPresent_Tpl);
                v8::Local<v8::Signature> HasTarget_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> HasTarget_Tpl =
                    v8::FunctionTemplate::New(isolate, HasTarget, v8::Local<v8::Value>(), HasTarget_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "hasTarget").ToLocalChecked(), HasTarget_Tpl);
                v8::Local<v8::Signature> GetError_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetError_Tpl =
                    v8::FunctionTemplate::New(isolate, GetError, v8::Local<v8::Value>(), GetError_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getError").ToLocalChecked(), GetError_Tpl);
                v8::Local<v8::Signature> IsTargetReached_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> IsTargetReached_Tpl =
                    v8::FunctionTemplate::New(isolate, IsTargetReached, v8::Local<v8::Value>(), IsTargetReached_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "isTargetReached").ToLocalChecked(), IsTargetReached_Tpl);
                v8::Local<v8::Signature> GetSpace_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> GetSpace_Tpl =
                    v8::FunctionTemplate::New(isolate, GetSpace, v8::Local<v8::Value>(), GetSpace_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "getSpace").ToLocalChecked(), GetSpace_Tpl);
                v8::Local<v8::Signature> SetSpace_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetSpace_Tpl =
                    v8::FunctionTemplate::New(isolate, SetSpace, v8::Local<v8::Value>(), SetSpace_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setSpace").ToLocalChecked(), SetSpace_Tpl);
                v8::Local<v8::Signature> SetPhysicsMode_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> SetPhysicsMode_Tpl =
                    v8::FunctionTemplate::New(isolate, SetPhysicsMode, v8::Local<v8::Value>(), SetPhysicsMode_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "setPhysicsMode").ToLocalChecked(), SetPhysicsMode_Tpl);
                v8::Local<v8::Signature> ClearTarget_Sig = v8::Signature::New(isolate, t);
                v8::Local<v8::FunctionTemplate> ClearTarget_Tpl =
                    v8::FunctionTemplate::New(isolate, ClearTarget, v8::Local<v8::Value>(), ClearTarget_Sig);
                t->PrototypeTemplate()->Set(v8::String::NewFromUtf8(isolate, "clearTarget").ToLocalChecked(), ClearTarget_Tpl);
                v8::Local<v8::Function> func = t->GetFunction(isolate->GetCurrentContext()).ToLocalChecked();
                target->Set(isolate->GetCurrentContext(), name_str, func).ToChecked();

            }
#undef IKTARGET_SAVE_WEAK

            void IKTargetWrap::PlayScript(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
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
                    const char* name = *name_Str;;
                    self->playScript(name); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::Batch(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->batch(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::EndBatch(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->endBatch(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::Series(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->series(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::EndSeries(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->endSeries(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::AndAlso(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->andAlso(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::Stagger(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""intervalSeconds"")");
                        return;
                    }
                    double intervalSeconds = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    self->stagger(intervalSeconds); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::RegisterAnimatedValue(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 3)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 3);
                        return;
                    };
                    if (!args[1 -1]->IsString())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                        return;
                    }
                    v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* name = *name_Str;; if (!args[2 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a function (""getter"")");
                        return;
                    }
                    v8::Local<v8::Function> getter = v8::Local<v8::Function>::Cast(args[2 -1]);; if (!args[3 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a function (""setter"")");
                        return;
                    }
                    v8::Local<v8::Function> setter = v8::Local<v8::Function>::Cast(args[3 -1]);;
                    RegisterScriptAnimatedValue(*self,name,getter,setter); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::UnregisterAnimatedValue(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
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
                    const char* name = *name_Str;; self->unregisterAnimatedValue(name); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::AnimateValueTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 3)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 3, true);
                        return;
                    };
                    if(args.Length()>4)
                    {
                        if (args.Length() != 4)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 4);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsString())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                        return;
                    }
                    v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* name = *name_Str;; if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""value"")");
                        return;
                    }
                    double value = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""seconds"")");
                        return;
                    }
                    double seconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if(!std::isfinite(easingValue) || easingValue!=std::floor(easingValue) || easingValue<0 || easingValue>=NUM_EASING_FUNCTIONS || !gEasingFunctions[int(easingValue)]) throw std::invalid_argument("Invalid easing constant");
                    self->animateValueTo(name,value,seconds,gEasingFunctions[int(easingValue)]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::AnimateValueBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 3)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 3, true);
                        return;
                    };
                    if(args.Length()>4)
                    {
                        if (args.Length() != 4)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 4);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsString())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                        return;
                    }
                    v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* name = *name_Str;; if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""value"")");
                        return;
                    }
                    double value = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""seconds"")");
                        return;
                    }
                    double seconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if(!std::isfinite(easingValue) || easingValue!=std::floor(easingValue) || easingValue<0 || easingValue>=NUM_EASING_FUNCTIONS || !gEasingFunctions[int(easingValue)]) throw std::invalid_argument("Invalid easing constant");
                    self->animateValueBy(name,value,seconds,gEasingFunctions[int(easingValue)]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::StaggerOptions(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 6)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 6);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""seconds"")");
                        return;
                    }
                    double seconds = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""rows"")");
                        return;
                    }
                    unsigned long rows = args[2 -1]->Uint32Value(isolate->GetCurrentContext()).ToChecked(); if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""columns"")");
                        return;
                    }
                    unsigned long columns = args[3 -1]->Uint32Value(isolate->GetCurrentContext()).ToChecked(); if (!args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""origin"")");
                        return;
                    }
                    long origin = args[4 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked(); if (!args[5 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 5, "a number (""index"")");
                        return;
                    }
                    unsigned long index = args[5 -1]->Uint32Value(isolate->GetCurrentContext()).ToChecked(); if (!args[6 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 6, "a number (""easing"")");
                        return;
                    }
                    long easing = args[6 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();
                    if(easing<0 || easing>=NUM_EASING_FUNCTIONS || !gEasingFunctions[easing]) throw std::invalid_argument("Invalid easing constant");
                    self->staggerOptions(seconds,rows,columns,origin,index,gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::Mark(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if(args.Length()>2)
                    {
                        if (args.Length() != 2)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 2);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsString())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                        return;
                    }
                    v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* name = *name_Str;;
                    if (args.Length() >= 2 && !args[2 -1]->IsBoolean())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a boolean (""saveState"")");
                        return;
                    }
                    bool saveState = (args.Length()<2) ? true : args[2 -1]->BooleanValue(isolate);;
                    self->mark(name, saveState); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::JumpToMark(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if(args.Length()>2)
                    {
                        if (args.Length() != 2)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 2);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsString())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a string  (""name"")");
                        return;
                    }
                    v8::String::Utf8Value name_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* name = *name_Str;;
                    if (args.Length() >= 2 && !args[2 -1]->IsBoolean())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a boolean (""restoreState"")");
                        return;
                    }
                    bool restoreState = (args.Length()<2) ? true : args[2 -1]->BooleanValue(isolate);;
                    self->jumpToMark(name, restoreState); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::When(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""evaluator"")");
                        return;
                    }
                    v8::Local<v8::Function> evaluator = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->when(MakeAnimationEvaluator(evaluator)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::ScriptOn(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2);
                        return;
                    };
                    if (!args[1 -1]->IsString())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a string  (""event"")");
                        return;
                    }
                    v8::String::Utf8Value event_Str(isolate, args[1 -1]->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                    const char* event = *event_Str;;
                    if (!args[2 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[2 -1]);;
                    self->on(event, MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::OnStarted(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->onStarted(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::TriggerEvent(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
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
                    const char* name = *name_Str;;
                    self->triggerEvent(name); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::OnFinished(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->onFinished(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::OnScriptFinished(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->onScriptFinished(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::OnMark(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->onMark(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::OnYoyo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->onYoyo(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::OnRepeat(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->onRepeat(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::OnUntilFired(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""handler"")");
                        return;
                    }
                    v8::Local<v8::Function> handler = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->onUntilFired(MakeAnimationEventHandler(handler)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::Otherwise(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->otherwise(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::EndWhen(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->endWhen(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::EndOtherwise(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->endOtherwise(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::Until(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsFunction())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a function (""evaluator"")");
                        return;
                    }
                    v8::Local<v8::Function> evaluator = v8::Local<v8::Function>::Cast(args[1 -1]);;
                    self->until(MakeAnimationEvaluator(evaluator)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::Yoyo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->yoyo(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::Repeat(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0, true);
                        return;
                    };
                    if (args.Length()>1)
                    {
                        if (args.Length() != 1)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 1);
                            return;
                        };
                    }
                    if (args.Length() >= 1 && !args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""countValue"")");
                        return;
                    }
                    double countValue = (args.Length()<1) ? -1 : args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (args.Length() && (!std::isfinite(countValue) || countValue<0 || countValue>INT32_MAX || std::floor(countValue)!=countValue)) throw std::invalid_argument("Repeat count must be a nonnegative integer");
                    self->repeat(static_cast<int>(countValue)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::Diminish(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (args.Length()>3)
                    {
                        if (args.Length() != 3)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 3);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                        return;
                    }
                    double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""seconds"")");
                        return;
                    }
                    double seconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easing"")");
                        return;
                    }
                    long easing = (args.Length()<3) ? 0 : args[3 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();;
                    self->diminish(factor, seconds, easingIdToFunc(easing)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::Increase(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (args.Length()>3)
                    {
                        if (args.Length() != 3)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 3);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                        return;
                    }
                    double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""seconds"")");
                        return;
                    }
                    double seconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easing"")");
                        return;
                    }
                    long easing = (args.Length()<3) ? 0 : args[3 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();;
                    self->increase(factor, seconds, easingIdToFunc(easing)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::SlowDown(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (args.Length()>3)
                    {
                        if (args.Length() != 3)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 3);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                        return;
                    }
                    double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""seconds"")");
                        return;
                    }
                    double seconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easing"")");
                        return;
                    }
                    long easing = (args.Length()<3) ? 0 : args[3 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();;
                    self->slowDown(factor, seconds, easingIdToFunc(easing)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::SpeedUp(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (args.Length()>3)
                    {
                        if (args.Length() != 3)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 3);
                            return;
                        };
                    }
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                        return;
                    }
                    double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""seconds"")");
                        return;
                    }
                    double seconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easing"")");
                        return;
                    }
                    long easing = (args.Length()<3) ? 0 : args[3 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();;
                    self->speedUp(factor, seconds, easingIdToFunc(easing)); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::StopIt(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->stopIt(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::RestartIt(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->restartIt(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::PauseIt(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->pauseIt(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::ResumeIt(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->resumeIt(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::GetBoundingBox(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::Rect value=self->getBoundingBox(); { args.GetReturnValue().Set( v8_MakeJavascriptRect(isolate, value) ); return; };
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

            void IKTargetWrap::GetRotatedBounds(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::RotatedRect value=self->getRotatedBounds(); { args.GetReturnValue().Set( v8_MakeJavascriptRect(isolate, value) ); return; };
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

            void IKTargetWrap::GetLocation(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::Point value=self->getLocation(); { args.GetReturnValue().Set( v8_MakeJavascriptPoint(isolate, value) ); return; };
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

            void IKTargetWrap::GetMovement(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::Offset value=self->getMovement(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

            void IKTargetWrap::GetSize(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::Offset value=self->getSize(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

            void IKTargetWrap::GetWidth(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    double value=self->getWidth(); { args.GetReturnValue().Set( v8::Number::New(isolate, value) ); return; };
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

            void IKTargetWrap::GetHeight(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    double value=self->getHeight(); { args.GetReturnValue().Set( v8::Number::New(isolate, value) ); return; };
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

            void IKTargetWrap::GetScale(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::Offset value=self->getScale(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

            void IKTargetWrap::GetStretching(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::Offset value=self->getStretching(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

            void IKTargetWrap::GetRotation(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    double value=self->getRotation(); { args.GetReturnValue().Set( v8::Number::New(isolate, value) ); return; };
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

            void IKTargetWrap::GetCenterOffset(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    pdg::Offset value=self->getCenterOffset(); { args.GetReturnValue().Set( v8_MakeJavascriptOffset(isolate, value) ); return; };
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

            void IKTargetWrap::GetSpin(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    double value=self->getSpin(); { args.GetReturnValue().Set( v8::Number::New(isolate, value) ); return; };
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

            void IKTargetWrap::SetLocation(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Point value;
                    auto isPoint = v8_ValueIsPoint(isolate, args[0], value);
                    if (!isPoint.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*isPoint)
                    {
                        if (args.Length() != 1)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 1);
                            return;
                        };
                        self->setLocation(value); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                            return;
                        }
                        double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                            return;
                        }
                        double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() != 2)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 2);
                            return;
                        };
                        self->setLocation(x, y); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void IKTargetWrap::MoveTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Point value;
                    auto isPoint = v8_ValueIsPoint(isolate, args[0], value);
                    if (!isPoint.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*isPoint)
                    {
                        if (args.Length() == 1)
                        {
                            self->moveTo(value);
                            {
                                args.GetReturnValue().Set( args.This() ); return;
                            };
                        }
                        if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->moveTo(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                            return;
                        }
                        double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                            return;
                        }
                        double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() == 2)
                        {
                            self->moveTo(x, y);
                            {
                                args.GetReturnValue().Set( args.This() ); return;
                            };
                        }
                        if (!args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->moveTo(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void IKTargetWrap::MoveBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Offset value;
                    auto converted = v8_ValueIsOffset(isolate, args[0], value);
                    if (!converted.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*converted)
                    {
                        if (args.Length() == 1)
                        {
                            self->moveBy(value);
                            {
                                args.GetReturnValue().Set( args.This() ); return;
                            };
                        }
                        if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->moveBy(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                            return;
                        }
                        double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                            return;
                        }
                        double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() == 2)
                        {
                            self->moveBy(x, y);
                            {
                                args.GetReturnValue().Set( args.This() ); return;
                            };
                        }
                        if (!args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->moveBy(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void IKTargetWrap::SetMovement(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Vector value;
                    auto converted = v8_ValueIsVector(isolate, args[0], value);
                    if (!converted.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*converted)
                    {
                        if (args.Length() != 1)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 1);
                            return;
                        };
                        self->setMovement(value); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""xPerSecond"")");
                            return;
                        }
                        double xPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""yPerSecond"")");
                            return;
                        }
                        double yPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() != 2)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 2);
                            return;
                        };
                        self->setMovement(xPerSecond, yPerSecond); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void IKTargetWrap::ChangeMovementTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Vector value;
                    auto converted = v8_ValueIsVector(isolate, args[0], value);
                    if (!converted.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*converted)
                    {
                        if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeMovementTo(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""xPerSecond"")");
                            return;
                        }
                        double xPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""yPerSecond"")");
                            return;
                        }
                        double yPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (!args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::linearTween) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeMovementTo(xPerSecond, yPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void IKTargetWrap::ChangeMovementBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Vector value;
                    auto converted = v8_ValueIsVector(isolate, args[0], value);
                    if (!converted.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*converted)
                    {
                        if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeMovementBy(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""xPerSecond"")");
                            return;
                        }
                        double xPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""yPerSecond"")");
                            return;
                        }
                        double yPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (!args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::linearTween) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeMovementBy(xPerSecond, yPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void IKTargetWrap::SetSize(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Offset value;
                    auto converted = v8_ValueIsOffset(isolate, args[0], value);
                    if (!converted.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*converted)
                    {
                        if (args.Length() != 1)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 1);
                            return;
                        };
                        self->setSize(value); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""width"")");
                            return;
                        }
                        double width = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""height"")");
                            return;
                        }
                        double height = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() != 2)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 2);
                            return;
                        };
                        self->setSize(width, height); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void IKTargetWrap::ChangeCenterOffsetTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Offset value;
                    auto converted = v8_ValueIsOffset(isolate, args[0], value);
                    if (!converted.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*converted)
                    {
                        if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeCenterOffsetTo(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                            return;
                        }
                        double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                            return;
                        }
                        double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (!args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeCenterOffsetTo(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void IKTargetWrap::ChangeCenterOffsetBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    pdg::Offset value;
                    auto converted = v8_ValueIsOffset(isolate, args[0], value);
                    if (!converted.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (*converted)
                    {
                        if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeCenterOffsetBy(value, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
                    else
                    {
                        if (!args[1 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                            return;
                        }
                        double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (!args[2 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                            return;
                        }
                        double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (!args[3 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                            return;
                        }
                        double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                        if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                        {
                            v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                            return;
                        }
                        double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                        if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Expected an integer easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        const int easing = static_cast<int>(easingValue);
                        if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                        {
                            std::ostringstream excpt_;
                            excpt_ << "Unknown easing constant";
                            isolate->ThrowException( v8::Exception::RangeError( ([&]()
                            {
                                v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                    return maybe.IsEmpty() ?
                                    v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                            }
                            ())));
                            {
                                args.GetReturnValue().SetNull(); return;
                            };
                        }
                        self->changeCenterOffsetBy(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
                    }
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

            void IKTargetWrap::SetWidth(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                        return;
                    }
                    double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    self->setWidth(value); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::SetHeight(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                        return;
                    }
                    double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    self->setHeight(value); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::SetRotation(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                        return;
                    }
                    double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    self->setRotation(value); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::SetSpin(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                        return;
                    }
                    double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    self->setSpin(value); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::SetGrowing(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""value"")");
                        return;
                    }
                    double value = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    self->setGrowing(value); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::SetStretching(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""widthPerSecond"")");
                        return;
                    }
                    double widthPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""heightPerSecond"")");
                        return;
                    }
                    double heightPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() != 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2);
                        return;
                    };
                    self->setStretching(widthPerSecond, heightPerSecond); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::SetScale(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                        return;
                    }
                    double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked(); if (args.Length() >= 2 && !args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                        return;
                    }
                    double y = (args.Length()<2) ? x : args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    self->setScale(x, y); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::ChangeSpinTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""radiansPerSecond"")");
                        return;
                    }
                    double radiansPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeSpinTo(radiansPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::ChangeSpinBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""radiansPerSecond"")");
                        return;
                    }
                    double radiansPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeSpinBy(radiansPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::ChangeGrowingTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""amountPerSecond"")");
                        return;
                    }
                    double amountPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeGrowingTo(amountPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::ChangeGrowingBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""amountPerSecond"")");
                        return;
                    }
                    double amountPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::linearTween) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeGrowingBy(amountPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::ChangeStretchingTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""widthPerSecond"")");
                        return;
                    }
                    double widthPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""heightPerSecond"")");
                        return;
                    }
                    double heightPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::linearTween) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeStretchingTo(widthPerSecond, heightPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::ChangeStretchingBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""widthPerSecond"")");
                        return;
                    }
                    double widthPerSecond = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""heightPerSecond"")");
                        return;
                    }
                    double heightPerSecond = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::linearTween) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeStretchingBy(widthPerSecond, heightPerSecond, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::ChangeScaleTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                        return;
                    }
                    double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                        return;
                    }
                    double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeScaleTo(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::ChangeScaleBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""x"")");
                        return;
                    }
                    double x = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""y"")");
                        return;
                    }
                    double y = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->changeScaleBy(x, y, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::Grow(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""factor"")");
                        return;
                    }
                    double factor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() == 1)
                    {
                        self->grow(factor);
                        {
                            args.GetReturnValue().Set( args.This() ); return;
                        };
                    }
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->grow(factor, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::Stretch(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""widthFactor"")");
                        return;
                    }
                    double widthFactor = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""heightFactor"")");
                        return;
                    }
                    double heightFactor = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() == 2)
                    {
                        self->stretch(widthFactor, heightFactor);
                        {
                            args.GetReturnValue().Set( args.This() ); return;
                        };
                    }
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->stretch(widthFactor, heightFactor, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::ResizeBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""deltaWidth"")");
                        return;
                    }
                    double deltaWidth = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""deltaHeight"")");
                        return;
                    }
                    double deltaHeight = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() == 2)
                    {
                        self->resizeBy(deltaWidth, deltaHeight);
                        {
                            args.GetReturnValue().Set( args.This() ); return;
                        };
                    }
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->resizeBy(deltaWidth, deltaHeight, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::ResizeTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 2)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 2, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""width"")");
                        return;
                    }
                    double width = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""height"")");
                        return;
                    }
                    double height = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (!args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<4) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    self->resizeTo(width, height, durationSeconds, gEasingFunctions[easing]); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::RotateBy(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""radians"")");
                        return;
                    }
                    double radians = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() == 1)
                    {
                        self->rotateBy(radians);
                        {
                            args.GetReturnValue().Set( args.This() ); return;
                        };
                    }
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""directionValue"")");
                        return;
                    }
                    double directionValue = (args.Length()<4) ? static_cast<int>(rotationDirection_AsSpecified) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(directionValue) || std::floor(directionValue) != directionValue || directionValue < 0 || directionValue > 3)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer rotation direction";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int direction = static_cast<int>(directionValue);
                    self->rotateBy(radians, durationSeconds, gEasingFunctions[easing], direction); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::RotateTo(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""radians"")");
                        return;
                    }
                    double radians = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() == 1)
                    {
                        self->rotateTo(radians);
                        {
                            args.GetReturnValue().Set( args.This() ); return;
                        };
                    }
                    if (!args[2 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 2, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() >= 3 && !args[3 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 3, "a number (""easingValue"")");
                        return;
                    }
                    double easingValue = (args.Length()<3) ? static_cast<int>(EasingFuncRef::easeInOutQuad) : args[3 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(easingValue) || std::floor(easingValue) != easingValue || easingValue < 0 || easingValue >= NUM_EASING_FUNCTIONS)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int easing = static_cast<int>(easingValue);
                    if (easing < 0 || easing >= NUM_EASING_FUNCTIONS || !gEasingFunctions[easing])
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Unknown easing constant";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (args.Length() >= 4 && !args[4 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 4, "a number (""directionValue"")");
                        return;
                    }
                    double directionValue = (args.Length()<4) ? static_cast<int>(rotationDirection_AsSpecified) : args[4 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;
                    if (!std::isfinite(directionValue) || std::floor(directionValue) != directionValue || directionValue < 0 || directionValue > 3)
                    {
                        std::ostringstream excpt_;
                        excpt_ << "Expected an integer rotation direction";
                        isolate->ThrowException( v8::Exception::RangeError( ([&]()
                        {
                            v8::MaybeLocal<v8::String> maybe = v8::String::NewFromUtf8(isolate, excpt_.str().c_str());
                                return maybe.IsEmpty() ?
                                v8::String::NewFromUtf8Literal(isolate, "[String creation failed]") : maybe.ToLocalChecked();
                        }
                        ())));
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    const int direction = static_cast<int>(directionValue);
                    self->rotateTo(radians, durationSeconds, gEasingFunctions[easing], direction); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::SetCenterOffset(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    }; pdg::Offset offset;
                    auto offset_isOffset = v8_ValueIsOffset(isolate, args[1 -1], offset);
                    if (!offset_isOffset.has_value())
                    {
                        {
                            args.GetReturnValue().SetNull(); return;
                        };
                    }
                    if (!*offset_isOffset)
                    {
                        v8_ThrowArgTypeException(isolate, 1, "Offset", *args[1 -1]);
                        return;
                    };
                    self->setCenterOffset(offset); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::SetFlipX(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsBoolean())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a boolean (""flip"")");
                        return;
                    }
                    bool flip = args[1 -1]->BooleanValue(isolate);
                    self->setFlipX(flip); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::SetFlipY(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    if (!args[1 -1]->IsBoolean())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a boolean (""flip"")");
                        return;
                    }
                    bool flip = args[1 -1]->BooleanValue(isolate);
                    self->setFlipY(flip); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::StopMovement(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->stopMovement(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::StopSpinning(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->stopSpinning(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::StopGrowing(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->stopGrowing(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::StopStretching(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->stopStretching(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::PauseSchedule(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->pauseSchedule(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::ResumeSchedule(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->resumeSchedule(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::CancelSchedule(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->cancelSchedule(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::FlipX(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->flipX(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::FlipY(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->flipY(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::AndThen(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->andThen(); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::IsFlippedX(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    try
                    {
                        ;
                        if (args.Length() != 0)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 0);
                            return;
                        };
                        { args.GetReturnValue().Set( v8::Boolean::New(isolate, self->isFlippedX()) ); return; };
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

            void IKTargetWrap::IsFlippedY(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    try
                    {
                        ;
                        if (args.Length() != 0)
                        {
                            v8_ThrowArgCountException(isolate, args.Length(), 0);
                            return;
                        };
                        { args.GetReturnValue().Set( v8::Boolean::New(isolate, self->isFlippedY()) ); return; };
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

            void IKTargetWrap::IsSchedulePaused(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    { args.GetReturnValue().Set( v8::Boolean::New(isolate, self->isSchedulePaused()) ); return; };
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

            void IKTargetWrap::HasScheduledAnimations(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    { args.GetReturnValue().Set( v8::Boolean::New(isolate, self->hasScheduledAnimations()) ); return; };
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

            void IKTargetWrap::Wait(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() < 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1, true);
                        return;
                    };
                    if (!args[1 -1]->IsNumber())
                    {
                        v8_ThrowArgTypeException(isolate, 1, "a number (""durationSeconds"")");
                        return;
                    }
                    double durationSeconds = args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    self->wait(durationSeconds); { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::AddAnimationHelper(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    self->mAnimatedScriptObj.Reset(isolate, args.This()); self->mAnimatedScriptObj.SetWeak();
                    SCRIPT_DEBUG_ONLY( if (args[0].IsEmpty())
                    {
                        std::cerr << __func__<<":"<< 478 << " - NIL JS Object (" "args[0]" "|"<<*((void**)&(args[0]))<<")\n";
                    }
                    else if (!args[0]->IsObject())
                    {
                        std::cerr << __func__<<":"<< 478 << " - NOT JS Object (" "args[0]" "|"<<*((void**)&(args[0]))<<") : " << (args[0].IsEmpty() ? "empty" : args[0]->IsArray() ? "array" : args[0]->IsFunction() ? "function" : args[0]->IsStringObject() ? "string (object)" : args[0]->IsString() ? "string" : args[0]->IsNull() ? "null" : args[0]->IsUndefined() ? "undefined" : args[0]->IsNumberObject() ? "number (object)" : args[0]->IsNumber() ? "number" : args[0]->IsBoolean() ? "boolean" : args[0]->IsDate() ? "date" : args[0]->IsRegExp() ? "regexp" : args[0]->IsNativeError() ? "error" : args[0]->IsObject() ? "object" : "unknown") << "\n";
                    }
                    else
                    {
                        v8::Local<v8::Object> obj_ = args[0]->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                            v8::String::Utf8Value objNameStr(isolate, obj_->ToString(isolate->GetCurrentContext()).ToLocalChecked());
                            char* objName = *objNameStr;
                            IAnimationHelperWrap* obj__ = dynamic_cast<IAnimationHelperWrap*>(pdg::v8script::safe_unwrap_object_wrap(obj_));
                            if (!obj__)
                        {
                            v8::Local<v8::Value> protoVal_ = obj_->GetPrototypeV2();
                                if (!protoVal_.IsEmpty() && protoVal_->IsObject())
                            {
                                obj_ = protoVal_->ToObject(isolate->GetCurrentContext()).ToLocalChecked();
                                    obj__ = dynamic_cast<IAnimationHelperWrap*>(pdg::v8script::safe_unwrap_object_wrap(obj_));
                            }
                            if (obj__)
                            {
                                std::cout << __func__<<":"<< 478 << " - JS Object (""args[0]""|"<<*((void**)&(args[0]))<<"): " << objName << " - is a subclass of C++ ""IAnimationHelper""\n";
                            }
                            else
                            {
                                std::cout << __func__<<":"<< 478 << " - JS Object (""args[0]""|"<<*((void**)&(args[0]))<<"): " << objName << " - does not wrap ""IAnimationHelper""\n";
                            }
                        }
                        else
                        {
                            IAnimationHelper* obj = dynamic_cast<IAnimationHelper*>(obj__->getCppObject());
                                std::cout << __func__<<":"<< 478 << " - JS Object (""args[0]""|" << *((void**)&(args[0])) << "): " << objName<<" - wraps C++ ""IAnimationHelper"" ("<<(void*)obj<<")\n";
                        }
                    } );
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    REQUIRE_CPP_OBJECT_OR_SUBCLASS_ARG(1, helper, IAnimationHelper);
                    self->addAnimationHelper(helper);
                    { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::RemoveAnimationHelper(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 1)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 1);
                        return;
                    };
                    REQUIRE_CPP_OBJECT_ARG(1, helper, IAnimationHelper);
                    self->removeAnimationHelper(helper);
                    { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::ClearAnimationHelpers(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                try
                {
                    ;
                    if (args.Length() != 0)
                    {
                        v8_ThrowArgCountException(isolate, args.Length(), 0);
                        return;
                    };
                    self->clearAnimationHelpers();
                    { args.GetReturnValue().Set( args.This() ); return; };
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

            void IKTargetWrap::IsPresent(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };
                {
                    args.GetReturnValue().Set( v8::Boolean::New(isolate, self->isPresent()) ); return;
                };
            }

            void IKTargetWrap::HasTarget(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };
                {
                    args.GetReturnValue().Set( v8::Boolean::New(isolate, self->hasTarget()) ); return;
                };
            }

            void IKTargetWrap::GetError(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };
                {
                    args.GetReturnValue().Set( v8::String::NewFromUtf8(isolate, self->getError().c_str()).ToLocalChecked() ); return;
                };
            }

            void IKTargetWrap::IsTargetReached(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };
                {
                    args.GetReturnValue().Set( v8::Boolean::New(isolate, self->isTargetReached()) ); return;
                };
            }

            void IKTargetWrap::GetSpace(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                ;
                if (args.Length() != 0)
                {
                    v8_ThrowArgCountException(isolate, args.Length(), 0);
                    return;
                };
                {
                    args.GetReturnValue().Set( v8::Number::New(isolate, self->getSpace()) ); return;
                };
            }

            void IKTargetWrap::SetSpace(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                ;
                if (!args[1 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 1, "a number (""space"")");
                    return;
                }
                long space = args[1 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();try
                {
                    self->setSpace(space);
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

            void IKTargetWrap::ClearTarget(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                ;
                if (args.Length() >= 1 && !args[1 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 1, "a number (""recoverySeconds"")");
                    return;
                }
                double recoverySeconds = (args.Length()<1) ? .5 : args[1 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;try
                {
                    self->clearTarget(recoverySeconds);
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

            void IKTargetWrap::Activate(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                ;
                if (!args[1 -1]->IsBoolean())
                {
                    v8_ThrowArgTypeException(isolate, 1, "a boolean (""orientation"")");
                    return;
                }
                bool orientation = args[1 -1]->BooleanValue(isolate);try
                {
                    self->activate(orientation);args.GetReturnValue().SetUndefined();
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

            void IKTargetWrap::SetPhysicsMode(const v8::FunctionCallbackInfo<v8::Value>& args)
            {
                [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
                IKTargetWrap* objWrapper = jswrap::ObjectWrap::Unwrap<IKTargetWrap>(args.This());
                IKTarget* self = dynamic_cast<IKTarget*>(objWrapper->cppPtr_);

                ;
                if (!args[1 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 1, "a number (""mode"")");
                    return;
                }
                long mode = args[1 -1]->Int32Value(isolate->GetCurrentContext()).ToChecked();if (args.Length() >= 2 && !args[2 -1]->IsNumber())
                {
                    v8_ThrowArgTypeException(isolate, 2, "a number (""seconds"")");
                    return;
                }
                double seconds = (args.Length()<2) ? 0 : args[2 -1]->NumberValue(isolate->GetCurrentContext()).ToChecked();;try
                {
                    self->setPhysicsMode(mode,seconds);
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
