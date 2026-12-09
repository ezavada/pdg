// -----------------------------------------------
// This file automatically generated from:
//
//    $PDG_ROOT/src/bindings/common/animation/animation_bindings.h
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



#ifndef PDG_NO_GUI
#endif

#ifndef PDG_ANIMATION_BINDINGS_H_INCLUDED
#define PDG_ANIMATION_BINDINGS_H_INCLUDED

#include "pdg_project.h"

#include "pdg_script_impl.h"
#include "pdg_script_interface.h"

#ifndef PDG_NO_APP_FRAMEWORK
#define PDG_NO_APP_FRAMEWORK
#endif
#include "pdg/framework.h"

#include <cstdlib>

namespace pdg
{

    IAnimationHelper* New_IAnimationHelper(const v8::FunctionCallbackInfo<v8::Value>& args);

    class IAnimationHelperWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            IAnimationHelper* getCppObject() { return cppPtr_; }
        protected:
            IAnimationHelper* cppPtr_;

            IAnimationHelperWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~IAnimationHelperWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, IAnimationHelper* cppObj);
            IAnimationHelperWrap(IAnimationHelper* obj) : cppPtr_(obj) {}

    };

    AnimatedBase* New_AnimatedBase(const v8::FunctionCallbackInfo<v8::Value>& args);

    class AnimatedBaseWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            AnimatedBase* getCppObject() { return cppPtr_; }
        protected:
            AnimatedBase* cppPtr_;

            AnimatedBaseWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~AnimatedBaseWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, AnimatedBase* cppObj);
            AnimatedBaseWrap(AnimatedBase* obj) : cppPtr_(obj) {}

#ifndef PDG_NO_SOUND
            static void GetDrawingSoundEmitter (const v8::FunctionCallbackInfo<v8::Value>& args);
#endif
            static void PlayScript (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Batch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndBatch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Series (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndSeries (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndAlso (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stagger (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RegisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnregisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StaggerOptions (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Mark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void JumpToMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ScriptOn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TriggerEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnStarted (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnScriptFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnYoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnRepeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnUntilFired (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void When (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Otherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndWhen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndOtherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Until (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Yoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Repeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Diminish (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Increase (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SlowDown (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SpeedUp (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RestartIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBoundingBox (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotatedBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Grow (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stretch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopSpinning (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CancelSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndThen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSchedulePaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasScheduledAnimations (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Wait (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearAnimationHelpers (const v8::FunctionCallbackInfo<v8::Value>& args);

    };

    Troupe* New_Troupe(const v8::FunctionCallbackInfo<v8::Value>& args);

    class TroupeWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            Troupe* getCppObject() { return cppPtr_; }
        protected:
            Troupe* cppPtr_;

            TroupeWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~TroupeWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, Troupe* cppObj);
            TroupeWrap(Troupe* obj) : cppPtr_(obj) {}

            static void SetLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RecordCommand (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PlayScript (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Batch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndBatch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Series (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndSeries (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndAlso (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stagger (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RegisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnregisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StaggerOptions (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Mark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void JumpToMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ScriptOn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TriggerEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnStarted (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnScriptFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnYoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnRepeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnUntilFired (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void When (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Otherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndWhen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndOtherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Until (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Yoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Repeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Diminish (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Increase (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SlowDown (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SpeedUp (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RestartIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBoundingBox (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotatedBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Grow (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stretch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopSpinning (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CancelSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndThen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSchedulePaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasScheduledAnimations (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Wait (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearAnimationHelpers (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void Add (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Remove (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Clear (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Contains (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMemberCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetNthMember (const v8::FunctionCallbackInfo<v8::Value>& args);
    };

    AnimationScript* New_AnimationScript(const v8::FunctionCallbackInfo<v8::Value>& args);

    class AnimationScriptWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            AnimationScript* getCppObject() { return cppPtr_; }
        protected:
            AnimationScript* cppPtr_;

            AnimationScriptWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~AnimationScriptWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, AnimationScript* cppObj);
            AnimationScriptWrap(AnimationScript* obj) : cppPtr_(obj) {}

            static void RecordPhysics (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RecordCommand (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PlayScript (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Batch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndBatch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Series (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndSeries (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndAlso (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stagger (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RegisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnregisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StaggerOptions (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Mark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void JumpToMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ScriptOn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TriggerEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnStarted (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnScriptFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnYoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnRepeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnUntilFired (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void When (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Otherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndWhen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndOtherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Until (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Yoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Repeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Diminish (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Increase (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SlowDown (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SpeedUp (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RestartIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBoundingBox (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotatedBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Grow (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stretch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopSpinning (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CancelSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndThen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSchedulePaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasScheduledAnimations (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Wait (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearAnimationHelpers (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetIK (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndScript (const v8::FunctionCallbackInfo<v8::Value>& args);
    };

    AnimationRig* New_AnimationRig(const v8::FunctionCallbackInfo<v8::Value>& args);

    class AnimationRigWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            AnimationRig* getCppObject() { return cppPtr_; }
        protected:
            AnimationRig* cppPtr_;

            AnimationRigWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~AnimationRigWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, AnimationRig* cppObj);
            AnimationRigWrap(AnimationRig* obj) : cppPtr_(obj) {}

            static void GetSerializedSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Serialize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Deserialize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMyClassTag (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsPresent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsAttached (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsEditable (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsProcedural (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBoneCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBoneNames (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBoneDefinition (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EditBone (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveBone (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Clone (const v8::FunctionCallbackInfo<v8::Value>& args);
    };

    Bone* New_Bone(const v8::FunctionCallbackInfo<v8::Value>& args);

    class BoneWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            Bone* getCppObject() { return cppPtr_; }
        protected:
            Bone* cppPtr_;

            BoneWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~BoneWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, Bone* cppObj);
            BoneWrap(Bone* obj) : cppPtr_(obj) {}

            static void DiminishInfluence (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void PlayScript (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Batch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndBatch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Series (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndSeries (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndAlso (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stagger (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RegisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnregisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StaggerOptions (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Mark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void JumpToMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ScriptOn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TriggerEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnStarted (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnScriptFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnYoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnRepeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnUntilFired (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void When (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Otherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndWhen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndOtherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Until (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Yoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Repeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Diminish (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Increase (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SlowDown (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SpeedUp (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RestartIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBoundingBox (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotatedBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Grow (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stretch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopSpinning (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CancelSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndThen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSchedulePaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasScheduledAnimations (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Wait (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearAnimationHelpers (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetId (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetName (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetJoint (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsAttached (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetInfluence (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTwist (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetTwistChain (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearTwistChain (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasTwistChain (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTwistWeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTwistStiffness (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetChainTwist (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TwistTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TwistBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetTwistLimits (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearTwistLimits (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasTwistLimits (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTwistMinAngle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTwistMaxAngle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetTwistBreakTorque (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTwistBreakTorque (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ApplyTwistTorque (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTwistTorque (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsTwistBroken (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResetTwistBreak (const v8::FunctionCallbackInfo<v8::Value>& args);
    };

    CollisionQueryBuffer* New_CollisionQueryBuffer(const v8::FunctionCallbackInfo<v8::Value>& args);

    class CollisionQueryBufferWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            CollisionQueryBuffer* getCppObject() { return cppPtr_; }
        protected:
            CollisionQueryBuffer* cppPtr_;

            CollisionQueryBufferWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~CollisionQueryBufferWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, CollisionQueryBuffer* cppObj);
            CollisionQueryBufferWrap(CollisionQueryBuffer* obj) : cppPtr_(obj) {}

            static void GetPointX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPointY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetNormalX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetNormalY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCapacity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsOverflowed (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Clear (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetShapeId (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPoint (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetNormal (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetFraction (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetDistance (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetInitialOverlap (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Configure (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SelectLayers (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ExcludeCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ExcludeBody (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPredicate (const v8::FunctionCallbackInfo<v8::Value>& args);
    };

    Scene* New_Scene(const v8::FunctionCallbackInfo<v8::Value>& args);

    class SceneWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            Scene* getCppObject() { return cppPtr_; }
        protected:
            Scene* cppPtr_;

            SceneWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~SceneWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, Scene* cppObj);
            SceneWrap(Scene* obj) : cppPtr_(obj) {}

            static void AddAnimated (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAnimated (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveLayerGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLayerEntryCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLayerGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLayerEntry (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void AddLayerGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveLayerGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DisposeLayerGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreateLayerGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Clear (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void BlockEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnblockEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Raycast (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SweepCircle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OverlapPoint (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OverlapCircle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OverlapBox (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OverlapCapsule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void NearestPoint (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DisposeLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreateSpriteLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Pause (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Resume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Dispose (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CancelAllTimers (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsPaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsDisposed (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLayerCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTimeScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetFixedStep (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSimulationTime (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetDroppedTime (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetInterpolationAlpha (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTick (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsInputEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetHoverEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetHoverEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsManual (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsInterpolationEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ExportAudioSettings (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ImportAudioSettings (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResetAudioMotionHistory (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetAudioListener (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetAudioStereoListeners (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetAudioScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetAudioOrientation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetAudioDistances (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetAudioDoppler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetTimeScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFixedStep (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPhysicsSolverBudget (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPhysicsSolverBudget (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Advance (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetManual (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetInputEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetInterpolation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCamera (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCamera (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StartTimer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CancelTimer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseTimer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnpauseTimer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DelayTimer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsTimerPaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWhenTimerFiresNext (const v8::FunctionCallbackInfo<v8::Value>& args);
    };

    Camera* New_Camera(const v8::FunctionCallbackInfo<v8::Value>& args);

    class CameraWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            Camera* getCppObject() { return cppPtr_; }
        protected:
            Camera* cppPtr_;

            CameraWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~CameraWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, Camera* cppObj);
            CameraWrap(Camera* obj) : cppPtr_(obj) {}

            static void PlayScript (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Batch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndBatch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Series (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndSeries (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndAlso (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stagger (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RegisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnregisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StaggerOptions (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Mark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void JumpToMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ScriptOn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TriggerEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnStarted (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnScriptFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnYoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnRepeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnUntilFired (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void When (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Otherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndWhen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndOtherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Until (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Yoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Repeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Diminish (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Increase (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SlowDown (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SpeedUp (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RestartIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBoundingBox (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotatedBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Grow (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stretch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopSpinning (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CancelSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndThen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSchedulePaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasScheduledAnimations (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Wait (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearAnimationHelpers (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Clear (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void BlockEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnblockEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetZoom (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetZoom (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPixelSnapping (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPixelSnapping (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Zoom (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ZoomTo (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void Follow (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopFollowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFollowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSmoothing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSmoothing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLookAhead (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLookAhead (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetDeadzone (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetDeadzone (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFollowOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetFollowOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetViewBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearViewBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasViewBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetViewBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetViewport (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetViewport (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void WorldToView (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ViewToWorld (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetEffects (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Flash (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetFlashOpacity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Show (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Hide (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsHidden (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetInputEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetInputEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsInputEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetOpacity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetOpacity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeIn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeOut (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CutTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MatchCutTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MatchFadeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TransitionTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LumaFadeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void WhipPanTo (const v8::FunctionCallbackInfo<v8::Value>& args);
#ifndef PDG_NO_GUI
#endif
    };

    Particle* New_Particle(const v8::FunctionCallbackInfo<v8::Value>& args);

    class ParticleWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            Particle* getCppObject() { return cppPtr_; }
        protected:
            Particle* cppPtr_;

            ParticleWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~ParticleWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, Particle* cppObj);
            ParticleWrap(Particle* obj) : cppPtr_(obj) {}

            static void PlayScript (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Batch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndBatch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Series (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndSeries (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndAlso (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stagger (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RegisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnregisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StaggerOptions (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Mark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void JumpToMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ScriptOn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TriggerEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnStarted (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnScriptFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnYoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnRepeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnUntilFired (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void When (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Otherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndWhen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndOtherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Until (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Yoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Repeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Diminish (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Increase (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SlowDown (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SpeedUp (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RestartIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBoundingBox (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotatedBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Grow (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stretch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopSpinning (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CancelSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndThen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSchedulePaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasScheduledAnimations (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Wait (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearAnimationHelpers (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Clear (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void BlockEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnblockEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ReadPhysics (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetupPhysicsBody (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemovePhysicsBody (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ReadCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetupCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetupParticleEmitter (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetParticleEmitter (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveParticleEmitter (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetTrail (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearTrail (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void BreakTrail (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasTrail (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTrailPointCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearContent (const v8::FunctionCallbackInfo<v8::Value>& args);
#ifndef PDG_NO_SOUND
            static void GetDrawingSoundEmitter (const v8::FunctionCallbackInfo<v8::Value>& args);
#endif
            static void HasContent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetOpacity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetOpacity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLifetime (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLifetime (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAge (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsAlive (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Expire (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLayer (const v8::FunctionCallbackInfo<v8::Value>& args);

#ifndef PDG_NO_GUI
            static void SetImage (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetDrawing (const v8::FunctionCallbackInfo<v8::Value>& args);
#endif
    };

    ParticleEmitter* New_ParticleEmitter(const v8::FunctionCallbackInfo<v8::Value>& args);

    class ParticleEmitterWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            ParticleEmitter* getCppObject() { return cppPtr_; }
        protected:
            ParticleEmitter* cppPtr_;

            ParticleEmitterWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~ParticleEmitterWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, ParticleEmitter* cppObj);
            ParticleEmitterWrap(ParticleEmitter* obj) : cppPtr_(obj) {}

            static void PlayScript (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Batch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndBatch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Series (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndSeries (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndAlso (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stagger (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RegisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnregisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StaggerOptions (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Mark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void JumpToMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ScriptOn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TriggerEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnStarted (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnScriptFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnYoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnRepeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnUntilFired (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void When (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Otherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndWhen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndOtherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Until (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Yoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Repeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Diminish (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Increase (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SlowDown (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SpeedUp (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RestartIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBoundingBox (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotatedBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Grow (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stretch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopSpinning (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CancelSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndThen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSchedulePaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasScheduledAnimations (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Wait (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearAnimationHelpers (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetParticleTemplate (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasParticleTemplate (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetEmissionRate (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetEmissionRate (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetParticleSpeed (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMinParticleSpeed (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMaxParticleSpeed (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpread (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpread (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetVelocityInheritance (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetVelocityInheritance (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSeed (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSeed (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StartEmitting (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopEmitting (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsEmitting (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Emit (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetParticle (const v8::FunctionCallbackInfo<v8::Value>& args);

    };

    Collider* New_Collider(const v8::FunctionCallbackInfo<v8::Value>& args);

    class ColliderWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            Collider* getCppObject() { return cppPtr_; }
        protected:
            Collider* cppPtr_;

            ColliderWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~ColliderWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, Collider* cppObj);
            ColliderWrap(Collider* obj) : cppPtr_(obj) {}

            static void SetFriction (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRestitution (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetFriction (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRestitution (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UseBodyMaterial (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void SetWantsContactEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWantsContactEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsPresent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsAttached (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSensor (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetId (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCategory (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCollisionMask (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetShapeCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSensor (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCategory (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCollisionMask (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPhysicsBody (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCircle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddCircle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCapsule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddCapsule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCapsuleStart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCapsuleEnd (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCapsuleRadius (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetBox (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddBox (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearShapes (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UseOwnerPhysics (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPhysicsBody (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Contains (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Overlaps (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveShape (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetShapeId (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetContactError (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddPolygon (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPolygon (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetImageMask (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddImageMask (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetGeometrySource (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSourceShape (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetShapeName (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetShapeType (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCircleRadius (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetContactHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCollisionFilter (const v8::FunctionCallbackInfo<v8::Value>& args);

    };

    Gear* New_Gear(const v8::FunctionCallbackInfo<v8::Value>& args);

    class GearWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            Gear* getCppObject() { return cppPtr_; }
        protected:
            Gear* cppPtr_;

            GearWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~GearWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, Gear* cppObj);
            GearWrap(Gear* obj) : cppPtr_(obj) {}

            static void Control (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsActive (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetError (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Dispose (const v8::FunctionCallbackInfo<v8::Value>& args);
    };
    IKTarget* New_IKTarget(const v8::FunctionCallbackInfo<v8::Value>& args);

    class IKTargetWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            IKTarget* getCppObject() { return cppPtr_; }
        protected:
            IKTarget* cppPtr_;

            IKTargetWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~IKTargetWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, IKTarget* cppObj);
            IKTargetWrap(IKTarget* obj) : cppPtr_(obj) {}

            static void Activate (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PlayScript (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Batch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndBatch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Series (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndSeries (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndAlso (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stagger (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RegisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnregisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StaggerOptions (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Mark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void JumpToMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ScriptOn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TriggerEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnStarted (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnScriptFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnYoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnRepeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnUntilFired (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void When (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Otherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndWhen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndOtherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Until (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Yoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Repeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Diminish (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Increase (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SlowDown (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SpeedUp (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RestartIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBoundingBox (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotatedBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Grow (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stretch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopSpinning (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CancelSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndThen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSchedulePaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasScheduledAnimations (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Wait (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearAnimationHelpers (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void IsPresent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasTarget (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetError (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsTargetReached (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpace (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpace (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPhysicsMode (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearTarget (const v8::FunctionCallbackInfo<v8::Value>& args);
    };

    IKController* New_IKController(const v8::FunctionCallbackInfo<v8::Value>& args);

    class IKControllerWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            IKController* getCppObject() { return cppPtr_; }
        protected:
            IKController* cppPtr_;

            IKControllerWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~IKControllerWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, IKController* cppObj);
            IKControllerWrap(IKController* obj) : cppPtr_(obj) {}

            static void Control (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsPresent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetError (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Dispose (const v8::FunctionCallbackInfo<v8::Value>& args);
    };

    Joint* New_Joint(const v8::FunctionCallbackInfo<v8::Value>& args);

    class JointWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            Joint* getCppObject() { return cppPtr_; }
        protected:
            Joint* cppPtr_;

            JointWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~JointWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, Joint* cppObj);
            JointWrap(Joint* obj) : cppPtr_(obj) {}

            static void GetChipmunkConstraint (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Command (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Response (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void BreakHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AttachBodies (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DetachBodies (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBodyA (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBodyB (const v8::FunctionCallbackInfo<v8::Value>& args);
    };

    PhysicsBody* New_PhysicsBody(const v8::FunctionCallbackInfo<v8::Value>& args);

    class PhysicsBodyWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            PhysicsBody* getCppObject() { return cppPtr_; }
        protected:
            PhysicsBody* cppPtr_;

            PhysicsBodyWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~PhysicsBodyWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, PhysicsBody* cppObj);
            PhysicsBodyWrap(PhysicsBody* obj) : cppPtr_(obj) {}

            static void CreateJoint (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetJoint (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetJointCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Disconnect (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetDriveTarget (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearDrive (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsDriveEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetDriveState (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMode (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMode (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMass (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMass (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMomentOfInertia (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMomentOfInertia (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLinearDamping (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLinearDamping (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAngularDamping (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetAngularDamping (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetFriction (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFriction (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRestitution (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRestitution (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetBreakAngularSpeed (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBreakAngularSpeed (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBreakAngularSpeedReference (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAngularVelocity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetAngularVelocity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpeed (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpeed (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSolver (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAngularMomentum (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMovementDirectionInRadians (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsPresent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsAttached (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetState (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetVelocity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetVelocity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetVelocityInRadians (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Teleport (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ApplyImpulse (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ApplyAngularImpulse (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ApplyForce (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ApplyTorque (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddContinuousForce (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddContinuousTorque (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveForce (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopAllForces (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopMoving (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopSpinning (const v8::FunctionCallbackInfo<v8::Value>& args);
    };

    Part* New_Part(const v8::FunctionCallbackInfo<v8::Value>& args);

    class PartWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            Part* getCppObject() { return cppPtr_; }
        protected:
            Part* cppPtr_;

            PartWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~PartWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, Part* cppObj);
            PartWrap(Part* obj) : cppPtr_(obj) {}

            static void ReadCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetupCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetupFrameCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetupAnimationCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ReadIK (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ReadPhysics (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetupPhysicsBody (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemovePhysicsBody (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void PlayScript (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Batch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndBatch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Series (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndSeries (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndAlso (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stagger (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RegisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnregisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StaggerOptions (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Mark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void JumpToMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ScriptOn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TriggerEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnStarted (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnScriptFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnYoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnRepeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnUntilFired (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void When (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Otherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndWhen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndOtherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Until (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Yoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Repeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Diminish (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Increase (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SlowDown (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SpeedUp (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RestartIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBoundingBox (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotatedBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Grow (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stretch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopSpinning (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CancelSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndThen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSchedulePaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasScheduledAnimations (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Wait (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearAnimationHelpers (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void GetId (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetName (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetJoint (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsAttached (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBoneId (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsBoundToBone (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void BindToBone (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnbindFromBone (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetParentPart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetParentPart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTransform (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void AttachSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAttachedSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DetachSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAttachmentError (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void BindToRigObject (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void BindToSocket (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRigObjectName (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSocketName (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetDrawingUpdater (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearDrawingUpdater (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasDrawingUpdater (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void InvalidateDrawing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UpdateDrawing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetDrawingUpdateError (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearContent (const v8::FunctionCallbackInfo<v8::Value>& args);
#ifndef PDG_NO_SOUND
            static void GetDrawingSoundEmitter (const v8::FunctionCallbackInfo<v8::Value>& args);
#endif
            static void HasContent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetContentBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
#ifndef PDG_NO_GUI
            static void SetDrawing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetImage (const v8::FunctionCallbackInfo<v8::Value>& args);
#endif
    };

#ifndef PDG_NO_GUI
    ISpriteDrawHelper* New_ISpriteDrawHelper(const v8::FunctionCallbackInfo<v8::Value>& args);

    class ISpriteDrawHelperWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            ISpriteDrawHelper* getCppObject() { return cppPtr_; }
        protected:
            ISpriteDrawHelper* cppPtr_;

            ISpriteDrawHelperWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~ISpriteDrawHelperWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, ISpriteDrawHelper* cppObj);
            ISpriteDrawHelperWrap(ISpriteDrawHelper* obj) : cppPtr_(obj) {}

    };
#endif

    Sprite* New_Sprite(const v8::FunctionCallbackInfo<v8::Value>& args);

    class SpriteWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            Sprite* getCppObject() { return cppPtr_; }
        protected:
            Sprite* cppPtr_;

            SpriteWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~SpriteWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, Sprite* cppObj);
            SpriteWrap(Sprite* obj) : cppPtr_(obj) {}

            static void ReadCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetupCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ReadPhysics (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetupPhysicsBody (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemovePhysicsBody (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void GetAttachmentPart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetupFrameCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetupAnimationCollider (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFrameCollisionMask (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCameraFacing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCameraFacing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreatePart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TransferPart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FindPart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPartCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IKControllerCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IKControllerAt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPartNames (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemovePart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearParts (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Clear (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void BlockEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnblockEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PlayScript (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Batch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndBatch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Series (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndSeries (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndAlso (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stagger (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RegisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnregisterAnimatedValue (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AnimateValueBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StaggerOptions (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Mark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void JumpToMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ScriptOn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TriggerEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnStarted (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnScriptFinished (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMark (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnYoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnRepeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnUntilFired (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void When (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Otherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndWhen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EndOtherwise (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Until (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Yoyo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Repeat (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Diminish (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Increase (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SlowDown (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SpeedUp (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RestartIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeIt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBoundingBox (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotatedBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLocation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeMovementBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeCenterOffsetBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWidth (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetHeight (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRotation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetScale (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeSpinBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeGrowingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeStretchingBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeScaleBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Grow (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stretch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResizeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RotateTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopMovement (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopSpinning (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopGrowing (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopStretching (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CancelSchedule (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FlipY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AndThen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsFlippedY (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSchedulePaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasScheduledAnimations (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Wait (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAnimationHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearAnimationHelpers (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSerializedSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Serialize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Deserialize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMyClassTag (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWantsAnimLoopEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWantsAnimLoopEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWantsAnimEndEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWantsAnimEndEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetOpacity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetOpacity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWantsCollideWallEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWantsCollideWallEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetFrameRotatedBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFrame (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCurrentFrame (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetFrameCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StartFrameAnimation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopFrameAnimation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddFramesImage (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void AddAnimationDrawable (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddAnimationModifier (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AttachRigPhysicsPart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearAnimationBoneTransforms (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearAnimationDrawables (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearAnimationModifiers (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearRigPhysicsRoot (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreateIK (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DetachRigPhysicsPart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DisableAnimationPose (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAnimationBoneNames (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAnimationBoneTransform (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAnimationDebugDraw (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAnimationDrawBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAnimationDrawableError (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAnimationModifierError (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAnimationPose (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAnimationRigError (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAnimationSource (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAnimationTransitionProgress (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBone (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRigObjectNames (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRigObjectTransform (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRigPhysicsDriveSettings (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRigPhysicsMode (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRigPhysicsRoot (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRigPhysicsRootMode (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetRigPhysicsSetupWarnings (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasRigPhysics (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsAnimationDrawingSupported (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsAnimationPoseEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsAnimationTransitioning (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsRigPhysicsPartAttached (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAnimationDrawable (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAnimationModifier (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveRigPhysics (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetAnimationBoneTransform (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetAnimationDebugDraw (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetAnimationDrawableEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetAnimationSource (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRigPhysicsDriveSettings (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRigPhysicsMode (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRigPhysicsRoot (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetRigPhysicsRootMode (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetupRigPhysics (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ReadRig (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetupRig (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveRig (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreateRig (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasProceduralRig (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EditProceduralBone (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveBone (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreateRigAsset (const v8::FunctionCallbackInfo<v8::Value>& args);
#ifdef PDG_SPRITER_SUPPORT
            static void SeekAnimation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void TransitionToAnimation (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void EnableAnimationPose (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void SampleAnimationPose (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasAnimation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StartAnimation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ApplyCharacterMap (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveCharacterMap (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAllCharacterMaps (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAppliedCharacterMaps (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EnableSpriterEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AreSpriterEventsEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void BlendToAnimation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsBlending (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetBlendProgress (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PauseAnimation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeAnimation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopAnimation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsAnimationPlaying (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsAnimationPaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAnimationProgress (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAnimationName (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasAttachPoint (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAttachPoint (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AttachSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ActivateSubEntity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DetachSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetAttachedSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpriterCollisionBox (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSpriterCollisionActive (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpriterCollisionBoxCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpriterCollisionBoxName (const v8::FunctionCallbackInfo<v8::Value>& args);
#endif
#ifndef PDG_NO_GUI
            static void GetWantsMouseOverEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWantsMouseOverEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWantsClickEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWantsClickEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMouseDetectMode (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMouseDetectMode (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWantsOffscreenEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWantsOffscreenEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetDrawHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPostDrawHelper (const v8::FunctionCallbackInfo<v8::Value>& args);
#endif
            static void ChangeFramesImage (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OffsetFrameCenters (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetFrameCenterOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeIn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeOut (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsBehind (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetZOrder (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveBehind (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveInFrontOf (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveToFront (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveToBack (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetUserData (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FreeUserData (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLayer (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void On (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnCollideSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnCollideWall (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnOffscreen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnOnscreen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnExitLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnAnimationLoop (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnAnimationEnd (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnRigPhysicsRecoveryComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnIKTargetReached (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnIKTargetObstructed (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnAnimationBlendComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFadeComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFadeInComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFadeOutComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseEnter (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseMove (const v8::FunctionCallbackInfo<v8::Value>& args);
#ifndef PDG_NO_GUI

            static void HitTestInCamera (const v8::FunctionCallbackInfo<v8::Value>& args);
#endif

            static void OnMouseLeave (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseDown (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseUp (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseClick (const v8::FunctionCallbackInfo<v8::Value>& args);
    };

    SpriteLayer* New_SpriteLayer(const v8::FunctionCallbackInfo<v8::Value>& args);

    class SpriteLayerWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            SpriteLayer* getCppObject() { return cppPtr_; }
        protected:
            SpriteLayer* cppPtr_;

            SpriteLayerWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~SpriteLayerWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, SpriteLayer* cppObj);
            SpriteLayerWrap(SpriteLayer* obj) : cppPtr_(obj) {}

            static void CreateTroupe (const v8::FunctionCallbackInfo<v8::Value>& args);
#ifndef PDG_USING_JAVASCRIPT_CORE
        public:
            void forgetCppObject() { cppPtr_=nullptr; }
#endif
            static void AddHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Clear (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void BlockEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnblockEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSerializedSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Serialize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Deserialize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMyClassTag (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetDrawTileCallback (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPostDrawTileCallback (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LoadGridChunk (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LoadGridRegion (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGridAnimation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGridIndexShift (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGridCallbackPadding (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetGridDrawnCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetGridCoveredCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ConfigureTileGrid (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ConfigureHexGrid (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGridOrigin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DefineGridSheet (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGridCell (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetGridCell (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearGridCell (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearGrid (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GridToWorld (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void WorldToGrid (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetQueryBits (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetQueryBits (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCamera (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCamera (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetEffectiveCamera (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCameraParallax (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWorldBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWorldBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreateParticle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddParticle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveParticle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAllParticles (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetParticleTrailCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetParticleCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetNthParticle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMaxParticles (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMaxParticles (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreateParticleEmitter (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveParticleEmitter (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAllParticleEmitters (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSerializationFlags (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StartAnimations (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopAnimations (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Hide (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Show (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsHidden (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeIn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeOut (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveBehind (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveInFrontOf (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveToFront (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveToBack (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetZOrder (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FindSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetNthSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpriteZOrder (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSpriteBehind (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAllSprites (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EnableCollisions (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DisableCollisions (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EnableCollisionsWithLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DisableCollisionsWithLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreateSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
#ifndef PDG_NO_GUI
            static void GetSpritePort (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpritePort (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LayerToPortPoint (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LayerToPortOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LayerToPortVector (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LayerToPortRect (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LayerToPortQuad (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PortToLayerPoint (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PortToLayerOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PortToLayerVector (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PortToLayerRect (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PortToLayerQuad (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetHoverEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetHoverEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
#endif
#ifdef PDG_USE_CHIPMUNK_PHYSICS
            static void SetUseChipmunkPhysics (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetStaticLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGravity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetDamping (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpace (const v8::FunctionCallbackInfo<v8::Value>& args);
#endif
#ifdef PDG_SPRITER_SUPPORT
            static void CreateSpriteFromSpriter (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreateSpriteFromSpriterFile (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreateSpriteFromSpriterEntity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ApplyCharacterMapToAll (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveCharacterMapFromAll (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EnableSpriterEvents (const v8::FunctionCallbackInfo<v8::Value>& args);
#endif
            static void On (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnCollideSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnCollideWall (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnOffscreen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnOnscreen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnExitLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnAnimationLoop (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnAnimationEnd (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFadeComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFadeInComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFadeOutComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseEnter (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseMove (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseLeave (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseDown (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseUp (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseClick (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnErasePort (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnPreDrawLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnPostDrawLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnDrawPortComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnAnimationStart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnPreAnimateLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnPostAnimateLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnAnimationComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnLayerFadeInComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnLayerFadeOutComplete (const v8::FunctionCallbackInfo<v8::Value>& args);

    };

    LayerGroup* New_LayerGroup(const v8::FunctionCallbackInfo<v8::Value>& args);

    class LayerGroupWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            LayerGroup* getCppObject() { return cppPtr_; }
        protected:
            LayerGroup* cppPtr_;

            LayerGroupWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~LayerGroupWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, LayerGroup* cppObj);
            LayerGroupWrap(LayerGroup* obj) : cppPtr_(obj) {}

            static void MoveLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCamera (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCamera (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetInputEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsInputEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCoverageEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);

            static void AddLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DisposeLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Dispose (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLayerCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Hide (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Show (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsHidden (const v8::FunctionCallbackInfo<v8::Value>& args);
    };

    TileLayer* New_TileLayer(const v8::FunctionCallbackInfo<v8::Value>& args);

    class TileLayerWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            TileLayer* getCppObject() { return cppPtr_; }
        protected:
            TileLayer* cppPtr_;

            TileLayerWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~TileLayerWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, TileLayer* cppObj);
            TileLayerWrap(TileLayer* obj) : cppPtr_(obj) {}

#ifndef PDG_USING_JAVASCRIPT_CORE
        public:
            void forgetCppObject() { cppPtr_=nullptr; }
#endif
            static void AddHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Clear (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void BlockEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnblockEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSerializedSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Serialize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Deserialize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMyClassTag (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetDrawTileCallback (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPostDrawTileCallback (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LoadGridChunk (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LoadGridRegion (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGridAnimation (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGridIndexShift (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGridCallbackPadding (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetGridDrawnCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetGridCoveredCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ConfigureTileGrid (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ConfigureHexGrid (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGridOrigin (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DefineGridSheet (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGridCell (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetGridCell (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearGridCell (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ClearGrid (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GridToWorld (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void WorldToGrid (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetQueryBits (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetQueryBits (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCamera (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetCamera (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetEffectiveCamera (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetCameraParallax (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWorldBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWorldBounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreateParticle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddParticle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveParticle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAllParticles (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetParticleTrailCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetParticleCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetNthParticle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMaxParticles (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMaxParticles (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreateParticleEmitter (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveParticleEmitter (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAllParticleEmitters (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSerializationFlags (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StartAnimations (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopAnimations (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Hide (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Show (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsHidden (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeIn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeOut (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveBehind (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveInFrontOf (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveToFront (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void MoveToBack (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetZOrder (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FindSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetNthSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpriteZOrder (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsSpriteBehind (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void HasSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AddSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveAllSprites (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EnableCollisions (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DisableCollisions (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void EnableCollisionsWithLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DisableCollisionsWithLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreateSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
#ifndef PDG_NO_GUI
            static void GetSpritePort (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpritePort (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LayerToPortPoint (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LayerToPortOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LayerToPortVector (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LayerToPortRect (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LayerToPortQuad (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PortToLayerPoint (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PortToLayerOffset (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PortToLayerVector (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PortToLayerRect (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void PortToLayerQuad (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetHoverEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetHoverEnabled (const v8::FunctionCallbackInfo<v8::Value>& args);
#endif
#ifdef PDG_USE_CHIPMUNK_PHYSICS
            static void SetUseChipmunkPhysics (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetStaticLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGravity (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetDamping (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpace (const v8::FunctionCallbackInfo<v8::Value>& args);
#endif
            static void GetWorldSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetWorldSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void DefineTileSet (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void LoadMapData (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMapData (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTileSetImage (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTileSize (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTileTypeAt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetTileTypeAndFacingAt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetTileTypeAt (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CheckCollision (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void On (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnCollideSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnCollideWall (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnOffscreen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnOnscreen (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnExitLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnAnimationLoop (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnAnimationEnd (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFadeComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFadeInComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnFadeOutComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseEnter (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseMove (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseLeave (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseDown (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseUp (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnMouseClick (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnErasePort (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnPreDrawLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnPostDrawLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnDrawPortComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnAnimationStart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnPreAnimateLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnPostAnimateLayer (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnAnimationComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnLayerFadeInComplete (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void OnLayerFadeOutComplete (const v8::FunctionCallbackInfo<v8::Value>& args);

    };
#endif

}
