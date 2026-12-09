// -----------------------------------------------
// This file automatically generated from:
//
//    $PDG_ROOT/src/bindings/common/audio/audio_bindings.h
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

#ifndef PDG_AUDIO_BINDINGS_H_INCLUDED
#define PDG_AUDIO_BINDINGS_H_INCLUDED

#include "pdg_project.h"

#include "pdg_script_impl.h"
#include "pdg_script.h"

#ifndef PDG_NO_APP_FRAMEWORK
#define PDG_NO_APP_FRAMEWORK
#endif
#include "pdg/framework.h"

#include <cstdlib>

namespace pdg
{

#ifndef PDG_NO_SOUND
    Sound* New_Sound(const v8::FunctionCallbackInfo<v8::Value>& args);

    class SoundWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            Sound* getCppObject() { return cppPtr_; }
        protected:
            Sound* cppPtr_;

            SoundWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~SoundWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, Sound* cppObj);
            SoundWrap(Sound* obj) : cppPtr_(obj) {}

            static void AddHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveHandler (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Clear (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void BlockEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void UnblockEvent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetVolume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetVolume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Play (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Start (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stop (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Pause (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Resume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsPaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetChannelCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SupportsPitch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPitchCapabilities (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPlaybackRange (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLooping (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsLooping (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPlaybackRate (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPlaybackRate (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFollowAnimClock (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetFollowAnimClock (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetEffectivePlaybackRate (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPitch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangePitch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetOffsetX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeOffsetX (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeOut (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeIn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangeVolume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPan (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPan (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPitch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPanSpanPixels (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangePan (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetScene (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetScene (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPausePolicy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPausePolicy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPlaybackState (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPlaybackError (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetEffectiveVolume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Skip (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SkipTo (const v8::FunctionCallbackInfo<v8::Value>& args);
    };

    SoundGroup* New_SoundGroup(const v8::FunctionCallbackInfo<v8::Value>& args);

    class SoundGroupWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            SoundGroup* getCppObject() { return cppPtr_; }
        protected:
            SoundGroup* cppPtr_;

            SoundGroupWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~SoundGroupWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, SoundGroup* cppObj);
            SoundGroupWrap(SoundGroup* obj) : cppPtr_(obj) {}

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
            static void GetName (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsValid (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetParent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetParent (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetVolume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetVolume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetEffectiveVolume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetConfiguredVolume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsMuted (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMute (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Pause (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Resume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stop (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsPaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetClock (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetClock (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetScene (const v8::FunctionCallbackInfo<v8::Value>& args);

    };

    SoundEmitter* New_SoundEmitter(const v8::FunctionCallbackInfo<v8::Value>& args);

    class SoundEmitterWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            SoundEmitter* getCppObject() { return cppPtr_; }
        protected:
            SoundEmitter* cppPtr_;

            SoundEmitterWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~SoundEmitterWrap();

        public:
            static v8::Local<v8::Object> NewFromCpp(v8::Isolate* isolate, SoundEmitter* cppObj);
            SoundEmitterWrap(SoundEmitter* obj) : cppPtr_(obj) {}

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
            static void SetSound (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSound (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetScene (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetScene (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetClock (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetClock (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPausePolicy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPausePolicy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPlaybackRange (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Skip (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SkipTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ExportDefinition (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ImportDefinition (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetLooping (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsLooping (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Start (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Stop (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Pause (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Resume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsPaused (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsPlaying (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPlaybackState (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPlaybackError (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetVolume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetVolume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetConfiguredVolume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeTo (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeBy (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeIn (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void FadeOut (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPlaybackRate (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPlaybackRate (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetFollowAnimClock (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetFollowAnimClock (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetEffectivePlaybackRate (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPitch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPitch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangePitch (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetPan (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetPan (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ChangePan (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetSpatialMode (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetAutomaticSpatialEffects (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResetMotionHistory (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetSpatialMode (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AttachToSprite (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AttachToPart (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void AttachToParticle (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Detach (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsAttached (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetWorldPosition (const v8::FunctionCallbackInfo<v8::Value>& args);

    };

    SoundManager* New_SoundManager(const v8::FunctionCallbackInfo<v8::Value>& args);

    class SoundManagerWrap : public jswrap::ObjectWrap
    {
        public:
            static void Init(v8::Isolate* isolate, v8::Local<v8::Object> target);
            static void New(const v8::FunctionCallbackInfo<v8::Value>& args);
            static v8::Local<v8::FunctionTemplate> GetTemplate(v8::Isolate* isolate) { return v8::Local<v8::FunctionTemplate>::New(isolate, constructorTpl_); }
        protected:
            static v8::Persistent<v8::FunctionTemplate> constructorTpl_;
        public:
            SoundManager* getCppObject() { return cppPtr_; }
        protected:
            SoundManager* cppPtr_;

            SoundManagerWrap(const v8::FunctionCallbackInfo<v8::Value>& args);
            ~SoundManagerWrap();

        public:
            static SoundManager* getSingletonInstance();
        public:
            static v8::Local<v8::Object> GetScriptSingletonInstance(v8::Isolate* isolate);
        protected:
            static v8::Persistent<v8::Object> instance_;
            static bool instanced_;

            static void GetDeviceState (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ResumeAudioDevice (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetVolume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetMute (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetMasterGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void CreateGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void RemoveGroup (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void SetVoiceLimit (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetVoiceLimit (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetLiveVoiceCount (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void GetVolume (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ExportSettings (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void ImportSettings (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void IsMuted (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void StopAllSounds (const v8::FunctionCallbackInfo<v8::Value>& args);
            static void Idle (const v8::FunctionCallbackInfo<v8::Value>& args);
    };
#endif
#endif

}
