// -----------------------------------------------
// sound_manager.cpp
//
// Implementation file for SoundManager bindings
//
// Written by Ed Zavada, 2013
// Copyright (c) 2013, Dream Rock Studios, LLC
// All Rights Reserved Worldwide
// -----------------------------------------------

#include "pdg_script_macros.h"
#include "../core/core_impl_macros.h"
#include "../animation/animation_impl_macros.h"

%#include "pdg_project.h"

%#define PDG_COMPILING_SCRIPT_IMPL

%#include "pdg_script_interface.h"
%#include "pdg_script_impl.h"

%#include "internals.h"
%#include "pdg-lib.h"

%#include <cstdlib>


namespace pdg {

%#ifndef PDG_NO_SOUND

// ========================================================================================
//MARK: Sound
// ========================================================================================

// The wrapper and the playing-sounds list each own a native reference.
%#ifdef PDG_USING_JAVASCRIPT_CORE
static void Sound_finalize(JSObjectRef object) {
    auto* sound = static_cast<Sound*>(JSObjectGetPrivate(object));
    if (!sound) return;
    sound->mSoundScriptObj = nullptr;
    sound->mEventEmitterScriptObj = nullptr;
    JSObjectSetPrivate(object, nullptr);
    sound->release();
}
%#endif
BINDING_INITIALIZER_IMPL_REFCOUNTED(Sound,
    OBJECT_SAVE_WEAK(cppObj->mEventEmitterScriptObj, obj);
    OBJECT_SAVE_WEAK(cppObj->mSoundScriptObj, obj);
    cppObj->addRef() )
      EXPORT_FINALIZED_CLASS_SYMBOLS("Sound", Sound, Sound_finalize, , ,
          // method section
          HAS_EMITTER_METHODS(Sound)
          HAS_PROPERTY(Sound, Volume)
          HAS_METHOD(Sound, "play", Play)
          HAS_METHOD(Sound, "start", Start)
          HAS_METHOD(Sound, "stop", Stop)
          HAS_METHOD(Sound, "pause", Pause)
          HAS_METHOD(Sound, "resume", Resume)
          HAS_METHOD(Sound, "isPaused", IsPaused)
          HAS_METHOD(Sound, "setLooping", SetLooping)
        HAS_METHOD(Sound, "getChannelCount", GetChannelCount)
        HAS_METHOD(Sound, "supportsPitch", SupportsPitch)
        HAS_METHOD(Sound, "getPitchCapabilities", GetPitchCapabilities)
        HAS_METHOD(Sound, "setPlaybackRange", SetPlaybackRange)
          HAS_METHOD(Sound, "isLooping", IsLooping)
            HAS_METHOD(Sound, "setPlaybackRate", SetPlaybackRate)
          HAS_METHOD(Sound, "getPlaybackRate", GetPlaybackRate)
          HAS_METHOD(Sound, "setFollowAnimClock", SetFollowAnimClock)
          HAS_METHOD(Sound, "getFollowAnimClock", GetFollowAnimClock)
          HAS_METHOD(Sound, "getEffectivePlaybackRate", GetEffectivePlaybackRate)
          HAS_METHOD(Sound, "setPitch", SetPitch)
            HAS_METHOD(Sound, "changePitch", ChangePitch)
            HAS_METHOD(Sound, "setOffsetX", SetOffsetX)
            HAS_METHOD(Sound, "changeOffsetX", ChangeOffsetX)
          HAS_METHOD(Sound, "fadeOut", FadeOut)
          HAS_METHOD(Sound, "fadeIn", FadeIn)
          HAS_METHOD(Sound, "changeVolume", ChangeVolume)
          HAS_METHOD(Sound, "setPan", SetPan)
          HAS_METHOD(Sound, "setPanSpanPixels", SetPanSpanPixels)
          HAS_METHOD(Sound, "fadeTo", FadeTo)
          HAS_METHOD(Sound, "fadeBy", FadeBy)
          HAS_METHOD(Sound, "changePan", ChangePan)
          HAS_METHOD(Sound, "getPan", GetPan)
          HAS_METHOD(Sound, "getPitch", GetPitch)
          HAS_METHOD(Sound, "getGroup", GetGroup)
          HAS_METHOD(Sound, "setGroup", SetGroup)
          HAS_METHOD(Sound, "getScene", GetScene)
          HAS_METHOD(Sound, "setScene", SetScene)
          HAS_METHOD(Sound, "getPausePolicy", GetPausePolicy)
          HAS_METHOD(Sound, "getPlaybackState", GetPlaybackState)
          HAS_METHOD(Sound, "getPlaybackError", GetPlaybackError)
          HAS_METHOD(Sound, "getEffectiveVolume", GetEffectiveVolume)
          HAS_METHOD(Sound, "setPausePolicy", SetPausePolicy)
          HAS_METHOD(Sound, "skip", Skip)
          HAS_METHOD(Sound, "skipTo", SkipTo)
      );
      END
%#ifndef PDG_USING_JAVASCRIPT_CORE
SoundWrap::SoundWrap(SCRIPT_ARGS) : cppPtr_(New_Sound(args)) {
    if (!cppPtr_ && !s_Sound_InNewFromCpp) {
        [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
        THROW_ERR_LITERAL("Failed to create Sound instance");
    }
}
SoundWrap::~SoundWrap() {
    if (cppPtr_) {
        cppPtr_->mSoundScriptObj.Reset();
        cppPtr_->mEventEmitterScriptObj.Reset();
        cppPtr_->release();
    }
}
%#endif
  EMITTER_BASE_CLASS_IMPL(Sound)
  GETTER_IMPL(Sound, Volume, NUMBER)
  CUSTOM_SETTER_IMPL(Sound, Volume, NUMBER, 1, , ,
      try { self->setVolume(theVolume); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); })
  METHOD_IMPL(Sound, Play)
      METHOD_SIGNATURE("", [this], 0, (number vol = 1.0, [number int] offsetX = 0, number pitch = 0, number fromSeconds = 0, number lengthSeconds = -1));
      try {
      OPTIONAL_NUMBER_ARG(1, vol, 1.0);
      OPTIONAL_INT32_ARG(2, offsetX, 0);
      OPTIONAL_NUMBER_ARG(3, pitch, 0.0);
      OPTIONAL_NUMBER_ARG(4, fromSeconds, 0);
      OPTIONAL_NUMBER_ARG(5, lengthSeconds, -1);
      self->play(vol, offsetX, pitch, fromSeconds, lengthSeconds);
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, Start)
      METHOD_SIGNATURE("", [this], 0, ());
      try {
      REQUIRE_ARG_COUNT(0);
      self->start();
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, Stop)
      METHOD_SIGNATURE("", [this], 0, ());
      try {
      REQUIRE_ARG_COUNT(0);
      self->stop();
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, Pause)
      METHOD_SIGNATURE("", [this], 0, ());
      try {
      REQUIRE_ARG_COUNT(0);
      self->pause();
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, Resume)
      METHOD_SIGNATURE("", [this], 0, ());
      try {
      REQUIRE_ARG_COUNT(0);
      self->resume();
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, IsPaused)
      METHOD_SIGNATURE("", boolean, 0, ());
      try {
      REQUIRE_ARG_COUNT(0);
      bool result = self->isPaused();
      RETURN_BOOL(result);
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, SetLooping)
      METHOD_SIGNATURE("set if the sound should loop or not", [this], 1, (boolean loopingOn));
      try {
      REQUIRE_ARG_COUNT(1);
      REQUIRE_BOOL_ARG(1, loopingOn);
      self->setLooping(loopingOn);
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, IsLooping)
      METHOD_SIGNATURE("", boolean, 0, ());
      try {
      REQUIRE_ARG_COUNT(0);
      bool result = self->isLooping();
      RETURN_BOOL(result);
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, SetPlaybackRate)
    METHOD_SIGNATURE("", [this], 1, (number rate));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,rate); self->setPlaybackRate(rate); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
  METHOD_IMPL(Sound, GetPlaybackRate)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getPlaybackRate()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
  METHOD_IMPL(Sound, SetFollowAnimClock)
    METHOD_SIGNATURE("", [this], 1, (boolean follow));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_BOOL_ARG(1,follow); self->setFollowAnimClock(follow); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
  METHOD_IMPL(Sound, GetFollowAnimClock)
    METHOD_SIGNATURE("", boolean, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_BOOL(self->getFollowAnimClock()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
  METHOD_IMPL(Sound, GetEffectivePlaybackRate)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getEffectivePlaybackRate()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
  METHOD_IMPL(Sound, SetPitch)
      METHOD_SIGNATURE("set the pitch of a sound", [this], 1, (number pitchOffset));
      try {
      REQUIRE_ARG_COUNT(1);
      REQUIRE_NUMBER_ARG(1, pitchOffset);
      self->setPitch(pitchOffset);
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, ChangePitch)
      METHOD_SIGNATURE("", [this], 2, (number targetOffset, number durationSeconds, [number int] easing = easeInOutQuad));
      try {
      REQUIRE_ARG_MIN_COUNT(2);
      REQUIRE_NUMBER_ARG(1, targetOffset);
      REQUIRE_NUMBER_ARG(2, durationSeconds);
      OPTIONAL_INT32_ARG(3, easing, EasingFuncRef::easeInOutQuad);
      if (easing >= 0 && easing < NUM_EASING_FUNCTIONS) {
          self->changePitch(targetOffset, durationSeconds, gEasingFunctions[easing]);
      } else {
          self->changePitch(targetOffset, durationSeconds);
      }
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, SetOffsetX)
      METHOD_SIGNATURE("set the left/right positioning of the sound's origin", [this], 1, ([number int] offsetX));
      try {
      REQUIRE_ARG_COUNT(1);
      REQUIRE_INT32_ARG(1, offsetX);
      self->setOffsetX(offsetX);
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, ChangeOffsetX)
      METHOD_SIGNATURE("", [this], 2, ([number int] targetOffset, number durationSeconds, [number int] easing = linearTween));
      try {
      REQUIRE_ARG_MIN_COUNT(2);
      REQUIRE_INT32_ARG(1, targetOffset);
      REQUIRE_NUMBER_ARG(2, durationSeconds);
      OPTIONAL_INT32_ARG(3, easing, EasingFuncRef::linearTween);
      if (easing >= 0 && easing < NUM_EASING_FUNCTIONS) {
          self->changeOffsetX(targetOffset, durationSeconds, gEasingFunctions[easing]);
      } else {
          self->changeOffsetX(targetOffset, durationSeconds);
      }
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, FadeOut)
      METHOD_SIGNATURE("", [this], 1, (number durationSeconds, [number int] easing = linearTween));
      try {
      REQUIRE_ARG_MIN_COUNT(1);
      REQUIRE_NUMBER_ARG(1, durationSeconds);
      OPTIONAL_INT32_ARG(2, easing, EasingFuncRef::linearTween);
      if (easing >= 0 && easing < NUM_EASING_FUNCTIONS) {
          self->fadeOut(durationSeconds, gEasingFunctions[easing]);
      } else {
          self->fadeOut(durationSeconds);
      }
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, FadeIn)
      METHOD_SIGNATURE("", [this], 1, (number durationSeconds, [number int] easing = linearTween));
      try {
      REQUIRE_ARG_MIN_COUNT(1);
      REQUIRE_NUMBER_ARG(1, durationSeconds);
      OPTIONAL_INT32_ARG(2, easing, EasingFuncRef::linearTween);
      if (easing >= 0 && easing < NUM_EASING_FUNCTIONS) {
          self->fadeIn(durationSeconds, gEasingFunctions[easing]);
      } else {
          self->fadeIn(durationSeconds);
      }
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, ChangeVolume)
      METHOD_SIGNATURE("", [this], 2, (number level, number durationSeconds, [number int] easing = linearTween));
      try {
      REQUIRE_ARG_MIN_COUNT(2);
      REQUIRE_NUMBER_ARG(1, level);
      REQUIRE_NUMBER_ARG(2, durationSeconds);
      OPTIONAL_INT32_ARG(3, easing, EasingFuncRef::linearTween);
      if (easing >= 0 && easing < NUM_EASING_FUNCTIONS) {
          self->changeVolume(level, durationSeconds, gEasingFunctions[easing]);
      } else {
          self->changeVolume(level, durationSeconds);
      }
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, Skip)
      METHOD_SIGNATURE("skip ahead or back in a sound", [this], 1, (number deltaSeconds));
      try {
      REQUIRE_ARG_COUNT(1);
      REQUIRE_NUMBER_ARG(1, deltaSeconds);
      self->skip(deltaSeconds);
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, SkipTo)
      METHOD_SIGNATURE("skipTo a particular time position in a sound", [this], 1, (number positionSeconds));
      try {
      REQUIRE_ARG_COUNT(1);
      REQUIRE_NUMBER_ARG(1, positionSeconds);
      self->skipTo(positionSeconds);
      RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END

  METHOD_IMPL(Sound, SetPan)
      METHOD_SIGNATURE("", [this], 1, (number pan));
      try {
      REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1, pan);
      self->setPan(pan); RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, SetPanSpanPixels)
      METHOD_SIGNATURE("", [this], 1, (number pixels));
      try {
      REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1, pixels);
      self->setPanSpanPixels(pixels); RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, FadeTo)
      METHOD_SIGNATURE("", [this], 2, (number level, number durationSeconds, [number int] easing = linearTween));
      try {
      REQUIRE_ARG_MIN_COUNT(2); REQUIRE_NUMBER_ARG(1, level); REQUIRE_NUMBER_ARG(2, durationSeconds);
      OPTIONAL_INT32_ARG(3, easing, EasingFuncRef::linearTween);
      if (easing < 0 || easing >= NUM_EASING_FUNCTIONS) throw std::invalid_argument("invalid sound easing");
      self->fadeTo(level, durationSeconds, gEasingFunctions[easing]); RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, FadeBy)
      METHOD_SIGNATURE("", [this], 2, (number delta, number durationSeconds, [number int] easing = linearTween));
      try {
      REQUIRE_ARG_MIN_COUNT(2); REQUIRE_NUMBER_ARG(1, delta); REQUIRE_NUMBER_ARG(2, durationSeconds);
      OPTIONAL_INT32_ARG(3, easing, EasingFuncRef::linearTween);
      if (easing < 0 || easing >= NUM_EASING_FUNCTIONS) throw std::invalid_argument("invalid sound easing");
      self->fadeBy(delta, durationSeconds, gEasingFunctions[easing]); RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, ChangePan)
      METHOD_SIGNATURE("", [this], 2, (number pan, number durationSeconds, [number int] easing = linearTween));
      try {
      REQUIRE_ARG_MIN_COUNT(2); REQUIRE_NUMBER_ARG(1, pan); REQUIRE_NUMBER_ARG(2, durationSeconds);
      OPTIONAL_INT32_ARG(3, easing, EasingFuncRef::linearTween);
      if (easing < 0 || easing >= NUM_EASING_FUNCTIONS) throw std::invalid_argument("invalid sound easing");
      self->changePan(pan, durationSeconds, gEasingFunctions[easing]); RETURN_THIS;
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
      END
  METHOD_IMPL(Sound, GetPan)
      METHOD_SIGNATURE("", number, 0, ());
      try {
      REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getPan());
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); } END
  METHOD_IMPL(Sound, GetPitch)
      METHOD_SIGNATURE("", number, 0, ());
      try {
      REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getPitch());
      } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); } END
METHOD_IMPL(Sound, GetGroup)
    METHOD_SIGNATURE("", [object SoundGroup*], 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_CPP_OBJECT(self->getGroup(),SoundGroup); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(Sound, SetGroup)
    METHOD_SIGNATURE("", [this], 1, ([object SoundGroup*] value));
    try { REQUIRE_ARG_COUNT(1); SoundGroup* value=nullptr; if (!VALUE_IS_NULL(ARGV[0])) { REQUIRE_CPP_OBJECT_ARG(1,object,SoundGroup); value=object; } self->setGroup(value); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(Sound, GetScene)
    METHOD_SIGNATURE("", [object Scene*], 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_CPP_OBJECT(self->getScene(),Scene); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(Sound, SetScene)
    METHOD_SIGNATURE("", [this], 1, ([object Scene*] value));
    try { REQUIRE_ARG_COUNT(1); Scene* value=nullptr; if (!VALUE_IS_NULL(ARGV[0])) { REQUIRE_CPP_OBJECT_ARG(1,object,Scene); value=object; } self->setScene(value); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(Sound, GetPausePolicy)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getPausePolicy()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(Sound, GetPlaybackState)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getPlaybackState()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(Sound, GetPlaybackError)
    METHOD_SIGNATURE("", string, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_STRING(self->getPlaybackError().c_str()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(Sound, GetEffectiveVolume)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getEffectiveVolume()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(Sound, SetPausePolicy)
    METHOD_SIGNATURE("", [this], 1, ([number int] policy));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_INT32_ARG(1,policy); self->setPausePolicy(static_cast<SoundPausePolicy>(policy)); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
  CLEANUP_IMPL(Sound)

  Sound* New_Sound(SCRIPT_ARGS) {
%#ifndef PDG_USING_JAVASCRIPT_CORE
      if (s_Sound_InNewFromCpp) return nullptr;
      [[maybe_unused]] v8::Isolate* isolate = args.GetIsolate();
%#endif
      SETUP_NON_SCRIPT_CALL;
      if (ARGC < 1) {
          return 0;
      } else if (HAVE_ONLY_ONE_NULL_ARG) {
          return Sound::createEmptySoundForIntrospection();
      } else if (!VALUE_IS_STRING(ARGV[0])) {
          SAVE_SYNTAX_ERR("argument 1 must be a string (filename)");
          return 0;
      } else {
          VALUE_TO_CSTRING(filename, ARGV[0]);
          Sound* snd = Sound::createSoundFromFile(filename);
          if (!snd) {
              SAVE_ERR("could not create Sound from file ["<<filename<<"]");
              return 0;
          } else {
              return snd;
          }
      }
      END


%#ifdef PDG_USING_JAVASCRIPT_CORE
static void SoundGroup_finalize(JSObjectRef object) {
    auto* value=static_cast<SoundGroup*>(JSObjectGetPrivate(object)); if (!value) return;
    value->mSoundGroupScriptObj=nullptr; value->mAnimatedScriptObj=nullptr; value->mEventEmitterScriptObj=nullptr;
    JSObjectSetPrivate(object,nullptr); value->release();
}
%#define SOUND_GROUP_SAVE(cppObj,obj) cppObj->mSoundGroupScriptObj=obj; cppObj->mAnimatedScriptObj=obj; cppObj->mEventEmitterScriptObj=obj
%#else
%#define SOUND_GROUP_SAVE(cppObj,obj) cppObj->mSoundGroupScriptObj.Reset(isolate,obj); cppObj->mSoundGroupScriptObj.SetWeak(); cppObj->mAnimatedScriptObj.Reset(isolate,obj); cppObj->mAnimatedScriptObj.SetWeak(); cppObj->mEventEmitterScriptObj.Reset(isolate,obj); cppObj->mEventEmitterScriptObj.SetWeak()
%#endif
WRAPPER_INITIALIZER_IMPL_REFCOUNTED_FACTORY(SoundGroup, "SoundManager.createGroup", SOUND_GROUP_SAVE(cppObj,obj); cppObj->addRef())
    EXPORT_DERIVED_CLASS_SYMBOLS("SoundGroup", SoundGroup, AnimatedBase, SoundGroup_finalize, , ,
        HAS_ANIMATED_METHODS(SoundGroup)
        HAS_EMITTER_METHODS(SoundGroup)
        HAS_METHOD(SoundGroup, "getName", GetName)
        HAS_METHOD(SoundGroup, "isValid", IsValid)
        HAS_METHOD(SoundGroup, "getParent", GetParent)
        HAS_METHOD(SoundGroup, "setParent", SetParent)
        HAS_METHOD(SoundGroup, "getVolume", GetVolume)
        HAS_METHOD(SoundGroup, "setVolume", SetVolume)
        HAS_METHOD(SoundGroup, "getEffectiveVolume", GetEffectiveVolume)
        HAS_METHOD(SoundGroup, "getConfiguredVolume", GetConfiguredVolume)
        HAS_METHOD(SoundGroup, "isMuted", IsMuted)
        HAS_METHOD(SoundGroup, "setMute", SetMute)
        HAS_METHOD(SoundGroup, "pause", Pause)
        HAS_METHOD(SoundGroup, "resume", Resume)
        HAS_METHOD(SoundGroup, "stop", Stop)
        HAS_METHOD(SoundGroup, "isPaused", IsPaused)
        HAS_METHOD(SoundGroup, "fadeTo", FadeTo)
        HAS_METHOD(SoundGroup, "fadeBy", FadeBy)
        HAS_METHOD(SoundGroup, "setClock", SetClock)
        HAS_METHOD(SoundGroup, "getClock", GetClock)
        HAS_METHOD(SoundGroup, "getScene", GetScene)

    ); END
ANIMATED_BASE_CLASS_IMPL(SoundGroup)
EMITTER_BASE_CLASS_IMPL(SoundGroup)
CLEANUP_IMPL(SoundGroup)
%#ifdef PDG_USING_JAVASCRIPT_CORE
SoundGroup* New_SoundGroup(SCRIPT_ARGS) { return nullptr; }
%#else
SoundGroupWrap::SoundGroupWrap(SCRIPT_ARGS) : cppPtr_(nullptr) {}
SoundGroupWrap::~SoundGroupWrap() { if (cppPtr_) { cppPtr_->mSoundGroupScriptObj.Reset(); cppPtr_->mAnimatedScriptObj.Reset(); cppPtr_->mEventEmitterScriptObj.Reset(); cppPtr_->release(); } }
SoundGroup* New_SoundGroup(SCRIPT_ARGS) { return nullptr; }
%#endif
%#undef SOUND_GROUP_SAVE
METHOD_IMPL(SoundGroup, GetName)
    METHOD_SIGNATURE("", string, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_STRING(self->getName().c_str()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, IsValid)
    METHOD_SIGNATURE("", boolean, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_BOOL(self->isValid()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, GetVolume)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getVolume()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, GetEffectiveVolume)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getEffectiveVolume()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, GetConfiguredVolume)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getConfiguredVolume()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, IsMuted)
    METHOD_SIGNATURE("", boolean, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_BOOL(self->isMuted()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, IsPaused)
    METHOD_SIGNATURE("", boolean, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_BOOL(self->isPaused()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, GetParent)
    METHOD_SIGNATURE("", [object SoundGroup*], 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_CPP_OBJECT(self->getParent(),SoundGroup); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, SetParent)
    METHOD_SIGNATURE("", [this], 1, ([object SoundGroup*] parent));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_CPP_OBJECT_ARG(1,parent,SoundGroup); self->setParent(parent); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, SetVolume)
    METHOD_SIGNATURE("", [this], 1, (number volume));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,volume); self->setVolume(volume); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, SetMute)
    METHOD_SIGNATURE("", [this], 1, (boolean muted));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_BOOL_ARG(1,muted); self->setMute(muted); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, Pause)
    METHOD_SIGNATURE("", [this], 0, ());
    try { REQUIRE_ARG_COUNT(0); self->pause(); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, Resume)
    METHOD_SIGNATURE("", [this], 0, ());
    try { REQUIRE_ARG_COUNT(0); self->resume(); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, Stop)
    METHOD_SIGNATURE("", [this], 0, ());
    try { REQUIRE_ARG_COUNT(0); self->stop(); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, FadeTo)
    METHOD_SIGNATURE("", [this], 2, (number volume, number durationSeconds, [number int] easing = linearTween));
    try { REQUIRE_ARG_MIN_COUNT(2); REQUIRE_NUMBER_ARG(1,volume); REQUIRE_NUMBER_ARG(2,durationSeconds); OPTIONAL_INT32_ARG(3,easing,EasingFuncRef::linearTween); if (easing<0 || easing>=NUM_EASING_FUNCTIONS) throw std::invalid_argument("invalid audio easing"); self->fadeTo(volume,durationSeconds,gEasingFunctions[easing]); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, FadeBy)
    METHOD_SIGNATURE("", [this], 2, (number volume, number durationSeconds, [number int] easing = linearTween));
    try { REQUIRE_ARG_MIN_COUNT(2); REQUIRE_NUMBER_ARG(1,volume); REQUIRE_NUMBER_ARG(2,durationSeconds); OPTIONAL_INT32_ARG(3,easing,EasingFuncRef::linearTween); if (easing<0 || easing>=NUM_EASING_FUNCTIONS) throw std::invalid_argument("invalid audio easing"); self->fadeBy(volume,durationSeconds,gEasingFunctions[easing]); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, GetClock)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getClock()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, GetScene)
    METHOD_SIGNATURE("", [object Scene*], 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_CPP_OBJECT(self->getScene(),Scene); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundGroup, SetClock)
    METHOD_SIGNATURE("", [this], 1, ([number int] clock, [object Scene*] scene = null));
    try { REQUIRE_ARG_MIN_COUNT(1); REQUIRE_INT32_ARG(1,clock); Scene* scene=nullptr; if (ARGC>1 && !VALUE_IS_NULL(ARGV[1])) { REQUIRE_CPP_OBJECT_ARG(2,value,Scene); scene=value; } self->setClock(static_cast<SoundClock>(clock),scene); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END

%#ifdef PDG_USING_JAVASCRIPT_CORE
static void SoundEmitter_finalize(JSObjectRef object) {
    auto* value=static_cast<SoundEmitter*>(JSObjectGetPrivate(object)); if (!value) return;
    value->mSoundEmitterScriptObj=nullptr; value->mAnimatedScriptObj=nullptr; value->mEventEmitterScriptObj=nullptr;
    JSObjectSetPrivate(object,nullptr); value->release();
}
%#define SOUND_EMITTER_SAVE(cppObj,obj) cppObj->mSoundEmitterScriptObj=obj; cppObj->mAnimatedScriptObj=obj; cppObj->mEventEmitterScriptObj=obj
%#else
%#define SOUND_EMITTER_SAVE(cppObj,obj) cppObj->mSoundEmitterScriptObj.Reset(isolate,obj); cppObj->mSoundEmitterScriptObj.SetWeak(); cppObj->mAnimatedScriptObj.Reset(isolate,obj); cppObj->mAnimatedScriptObj.SetWeak(); cppObj->mEventEmitterScriptObj.Reset(isolate,obj); cppObj->mEventEmitterScriptObj.SetWeak()
%#endif
WRAPPER_INITIALIZER_IMPL_REFCOUNTED_CUSTOM(SoundEmitter, SOUND_EMITTER_SAVE(cppObj,obj); cppObj->addRef())
    EXPORT_DERIVED_CLASS_SYMBOLS("SoundEmitter", SoundEmitter, AnimatedBase, SoundEmitter_finalize, , ,
        HAS_ANIMATED_METHODS(SoundEmitter)
        HAS_EMITTER_METHODS(SoundEmitter)
        HAS_METHOD(SoundEmitter, "setSound", SetSound)
        HAS_METHOD(SoundEmitter, "getSound", GetSound)
        HAS_METHOD(SoundEmitter, "setGroup", SetGroup)
        HAS_METHOD(SoundEmitter, "getGroup", GetGroup)
        HAS_METHOD(SoundEmitter, "setScene", SetScene)
        HAS_METHOD(SoundEmitter, "getScene", GetScene)
        HAS_METHOD(SoundEmitter, "setClock", SetClock)
        HAS_METHOD(SoundEmitter, "getClock", GetClock)
        HAS_METHOD(SoundEmitter, "setPausePolicy", SetPausePolicy)
        HAS_METHOD(SoundEmitter, "getPausePolicy", GetPausePolicy)
        HAS_METHOD(SoundEmitter, "exportDefinition", ExportDefinition)
        HAS_METHOD(SoundEmitter, "importDefinition", ImportDefinition)
        HAS_METHOD(SoundEmitter, "setLooping", SetLooping)
        HAS_METHOD(SoundEmitter, "setPlaybackRange", SetPlaybackRange)
        HAS_METHOD(SoundEmitter, "skip", Skip)
        HAS_METHOD(SoundEmitter, "skipTo", SkipTo)
        HAS_METHOD(SoundEmitter, "isLooping", IsLooping)
        HAS_METHOD(SoundEmitter, "start", Start)
        HAS_METHOD(SoundEmitter, "stop", Stop)
        HAS_METHOD(SoundEmitter, "pause", Pause)
        HAS_METHOD(SoundEmitter, "resume", Resume)
        HAS_METHOD(SoundEmitter, "isPaused", IsPaused)
        HAS_METHOD(SoundEmitter, "isPlaying", IsPlaying)
        HAS_METHOD(SoundEmitter, "getPlaybackState", GetPlaybackState)
        HAS_METHOD(SoundEmitter, "getPlaybackError", GetPlaybackError)
        HAS_METHOD(SoundEmitter, "setVolume", SetVolume)
        HAS_METHOD(SoundEmitter, "getVolume", GetVolume)
        HAS_METHOD(SoundEmitter, "getConfiguredVolume", GetConfiguredVolume)
        HAS_METHOD(SoundEmitter, "fadeTo", FadeTo)
        HAS_METHOD(SoundEmitter, "fadeBy", FadeBy)
        HAS_METHOD(SoundEmitter, "fadeIn", FadeIn)
        HAS_METHOD(SoundEmitter, "fadeOut", FadeOut)
        HAS_METHOD(SoundEmitter, "setPlaybackRate", SetPlaybackRate)
          HAS_METHOD(SoundEmitter, "getPlaybackRate", GetPlaybackRate)
          HAS_METHOD(SoundEmitter, "setFollowAnimClock", SetFollowAnimClock)
          HAS_METHOD(SoundEmitter, "getFollowAnimClock", GetFollowAnimClock)
          HAS_METHOD(SoundEmitter, "getEffectivePlaybackRate", GetEffectivePlaybackRate)
          HAS_METHOD(SoundEmitter, "setPitch", SetPitch)
        HAS_METHOD(SoundEmitter, "getPitch", GetPitch)
        HAS_METHOD(SoundEmitter, "changePitch", ChangePitch)
        HAS_METHOD(SoundEmitter, "setPan", SetPan)
        HAS_METHOD(SoundEmitter, "getPan", GetPan)
        HAS_METHOD(SoundEmitter, "changePan", ChangePan)
        HAS_METHOD(SoundEmitter, "setSpatialMode", SetSpatialMode)
        HAS_METHOD(SoundEmitter, "setAutomaticSpatialEffects", SetAutomaticSpatialEffects)
        HAS_METHOD(SoundEmitter, "resetMotionHistory", ResetMotionHistory)
        HAS_METHOD(SoundEmitter, "getSpatialMode", GetSpatialMode)
        HAS_METHOD(SoundEmitter, "attachToSprite", AttachToSprite)
        HAS_METHOD(SoundEmitter, "attachToPart", AttachToPart)
        HAS_METHOD(SoundEmitter, "attachToParticle", AttachToParticle)
        HAS_METHOD(SoundEmitter, "detach", Detach)
        HAS_METHOD(SoundEmitter, "isAttached", IsAttached)
        HAS_METHOD(SoundEmitter, "getWorldPosition", GetWorldPosition)

    ); END
ANIMATED_BASE_CLASS_IMPL(SoundEmitter)
EMITTER_BASE_CLASS_IMPL(SoundEmitter)
CLEANUP_IMPL(SoundEmitter)
%#ifdef PDG_USING_JAVASCRIPT_CORE
SoundEmitter* New_SoundEmitter(SCRIPT_ARGS) {
    SETUP_NON_SCRIPT_CALL;
    if(ARGC>1){SAVE_SYNTAX_ERR("SoundEmitter accepts at most one Sound");return nullptr;}
    Sound* sound=nullptr;
    if(ARGC && !VALUE_IS_NULL(ARGV[0])) {
        if(!JSValueIsObject(ctx,ARGV[0])){SAVE_SYNTAX_ERR("Expected a Sound");return nullptr;}
        sound=Sound_getCppObject(JSValueToObject(ctx,ARGV[0],exception));
        if(!sound){SAVE_SYNTAX_ERR("Expected a Sound");return nullptr;}
    }
    return new SoundEmitter(sound);
}
%#else
SoundEmitterWrap::SoundEmitterWrap(SCRIPT_ARGS) : cppPtr_(New_SoundEmitter(args)) {}
SoundEmitterWrap::~SoundEmitterWrap() { if (cppPtr_) { cppPtr_->mSoundEmitterScriptObj.Reset(); cppPtr_->mAnimatedScriptObj.Reset(); cppPtr_->mEventEmitterScriptObj.Reset(); cppPtr_->release(); } }
SoundEmitter* New_SoundEmitter(SCRIPT_ARGS) {
    if (s_SoundEmitter_InNewFromCpp) return nullptr;
    auto* isolate=args.GetIsolate(); Sound* sound=nullptr; if (ARGC>0 && !VALUE_IS_NULL(ARGV[0])) { REQUIRE_CPP_OBJECT_ARG(1,value,Sound); sound=value; } auto* cppObj=new SoundEmitter(sound); cppObj->addRef();
    SOUND_EMITTER_SAVE(cppObj,args.This()); return cppObj;
}
%#endif
%#undef SOUND_EMITTER_SAVE
METHOD_IMPL(SoundEmitter, GetClock)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getClock()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, GetPausePolicy)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getPausePolicy()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, GetPlaybackState)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getPlaybackState()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, GetVolume)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getVolume()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, GetConfiguredVolume)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getConfiguredVolume()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, GetPitch)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getPitch()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, GetPan)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getPan()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, IsLooping)
    METHOD_SIGNATURE("", boolean, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_BOOL(self->isLooping()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, IsPaused)
    METHOD_SIGNATURE("", boolean, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_BOOL(self->isPaused()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, IsPlaying)
    METHOD_SIGNATURE("", boolean, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_BOOL(self->isPlaying()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, GetSound)
    METHOD_SIGNATURE("", [object Sound*], 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_CPP_OBJECT(self->getSound(),Sound); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, SetSound)
    METHOD_SIGNATURE("", [this], 1, ([object Sound*] value));
    try { REQUIRE_ARG_COUNT(1); Sound* value=nullptr; if (!VALUE_IS_NULL(ARGV[0])) { REQUIRE_CPP_OBJECT_ARG(1,object,Sound); value=object; } self->setSound(value); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, GetGroup)
    METHOD_SIGNATURE("", [object SoundGroup*], 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_CPP_OBJECT(self->getGroup(),SoundGroup); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, SetGroup)
    METHOD_SIGNATURE("", [this], 1, ([object SoundGroup*] value));
    try { REQUIRE_ARG_COUNT(1); SoundGroup* value=nullptr; if (!VALUE_IS_NULL(ARGV[0])) { REQUIRE_CPP_OBJECT_ARG(1,object,SoundGroup); value=object; } self->setGroup(value); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, GetScene)
    METHOD_SIGNATURE("", [object Scene*], 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_CPP_OBJECT(self->getScene(),Scene); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, SetScene)
    METHOD_SIGNATURE("", [this], 1, ([object Scene*] value));
    try { REQUIRE_ARG_COUNT(1); Scene* value=nullptr; if (!VALUE_IS_NULL(ARGV[0])) { REQUIRE_CPP_OBJECT_ARG(1,object,Scene); value=object; } self->setScene(value); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, SetClock)
    METHOD_SIGNATURE("", [this], 1, ([number int] value));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_INT32_ARG(1,value); self->setClock(static_cast<SoundClock>(value)); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, SetPausePolicy)
    METHOD_SIGNATURE("", [this], 1, ([number int] value));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_INT32_ARG(1,value); self->setPausePolicy(static_cast<SoundPausePolicy>(value)); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, Start)
    METHOD_SIGNATURE("", [this], 0, ());
    try { REQUIRE_ARG_COUNT(0); self->start(); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, Stop)
    METHOD_SIGNATURE("", [this], 0, ());
    try { REQUIRE_ARG_COUNT(0); self->stop(); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, Pause)
    METHOD_SIGNATURE("", [this], 0, ());
    try { REQUIRE_ARG_COUNT(0); self->pause(); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, Resume)
    METHOD_SIGNATURE("", [this], 0, ());
    try { REQUIRE_ARG_COUNT(0); self->resume(); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, SetVolume)
    METHOD_SIGNATURE("", [this], 1, (number volume));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,volume); self->setVolume(volume); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, SetPlaybackRate)
    METHOD_SIGNATURE("", [this], 1, (number rate));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,rate); self->setPlaybackRate(rate); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
  METHOD_IMPL(SoundEmitter, GetPlaybackRate)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getPlaybackRate()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
  METHOD_IMPL(SoundEmitter, SetFollowAnimClock)
    METHOD_SIGNATURE("", [this], 1, (boolean follow));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_BOOL_ARG(1,follow); self->setFollowAnimClock(follow); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
  METHOD_IMPL(SoundEmitter, GetFollowAnimClock)
    METHOD_SIGNATURE("", boolean, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_BOOL(self->getFollowAnimClock()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
  METHOD_IMPL(SoundEmitter, GetEffectivePlaybackRate)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getEffectivePlaybackRate()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
  METHOD_IMPL(SoundEmitter, SetPitch)
    METHOD_SIGNATURE("", [this], 1, (number octaves));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,octaves); self->setPitch(octaves); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, SetPan)
    METHOD_SIGNATURE("", [this], 1, (number pan));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,pan); self->setPan(pan); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, SetLooping)
    METHOD_SIGNATURE("", [this], 1, (boolean looping));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_BOOL_ARG(1,looping); self->setLooping(looping); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, FadeTo)
    METHOD_SIGNATURE("", [this], 2, (number volume, number durationSeconds, [number int] easing = linearTween));
    try { REQUIRE_NUMBER_ARG(1,volume); REQUIRE_NUMBER_ARG(2,durationSeconds); OPTIONAL_INT32_ARG(3,easing,EasingFuncRef::linearTween); if (easing<0 || easing>=NUM_EASING_FUNCTIONS) throw std::invalid_argument("invalid audio easing"); self->fadeTo(volume,durationSeconds,gEasingFunctions[easing]); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, FadeBy)
    METHOD_SIGNATURE("", [this], 2, (number delta, number durationSeconds, [number int] easing = linearTween));
    try { REQUIRE_NUMBER_ARG(1,delta); REQUIRE_NUMBER_ARG(2,durationSeconds); OPTIONAL_INT32_ARG(3,easing,EasingFuncRef::linearTween); if (easing<0 || easing>=NUM_EASING_FUNCTIONS) throw std::invalid_argument("invalid audio easing"); self->fadeBy(delta,durationSeconds,gEasingFunctions[easing]); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, ChangePitch)
    METHOD_SIGNATURE("", [this], 2, (number octaves, number durationSeconds, [number int] easing = linearTween));
    try { REQUIRE_NUMBER_ARG(1,octaves); REQUIRE_NUMBER_ARG(2,durationSeconds); OPTIONAL_INT32_ARG(3,easing,EasingFuncRef::linearTween); if (easing<0 || easing>=NUM_EASING_FUNCTIONS) throw std::invalid_argument("invalid audio easing"); self->changePitch(octaves,durationSeconds,gEasingFunctions[easing]); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, ChangePan)
    METHOD_SIGNATURE("", [this], 2, (number pan, number durationSeconds, [number int] easing = linearTween));
    try { REQUIRE_NUMBER_ARG(1,pan); REQUIRE_NUMBER_ARG(2,durationSeconds); OPTIONAL_INT32_ARG(3,easing,EasingFuncRef::linearTween); if (easing<0 || easing>=NUM_EASING_FUNCTIONS) throw std::invalid_argument("invalid audio easing"); self->changePan(pan,durationSeconds,gEasingFunctions[easing]); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, FadeIn)
    METHOD_SIGNATURE("", [this], 1, (number durationSeconds, [number int] easing = linearTween));
    try { REQUIRE_NUMBER_ARG(1,durationSeconds); OPTIONAL_INT32_ARG(2,easing,EasingFuncRef::linearTween); if (easing<0 || easing>=NUM_EASING_FUNCTIONS) throw std::invalid_argument("invalid audio easing"); self->fadeIn(durationSeconds,gEasingFunctions[easing]); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundEmitter, FadeOut)
    METHOD_SIGNATURE("", [this], 1, (number durationSeconds, [number int] easing = linearTween));
    try { REQUIRE_NUMBER_ARG(1,durationSeconds); OPTIONAL_INT32_ARG(2,easing,EasingFuncRef::linearTween); if (easing<0 || easing>=NUM_EASING_FUNCTIONS) throw std::invalid_argument("invalid audio easing"); self->fadeOut(durationSeconds,gEasingFunctions[easing]); RETURN_THIS; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END

METHOD_IMPL(SoundEmitter, SetSpatialMode)
    METHOD_SIGNATURE("Configure opt-in spatial audio without changing authored controls.", [this], 1, ([number int] mode));
    try { REQUIRE_ARG_MIN_COUNT(1); REQUIRE_INT32_ARG(1,mode); self->setSpatialMode(static_cast<SoundSpatialMode>(mode)); RETURN_THIS; } catch(const std::exception& e) { THROW_ERR_MESSAGE(e.what()); }
    END

METHOD_IMPL(SoundEmitter, SetAutomaticSpatialEffects)
    METHOD_SIGNATURE("Configure opt-in spatial audio without changing authored controls.", [this], 0, (boolean distanceGain = true, boolean pan = true, boolean doppler = true));
    try { REQUIRE_ARG_MIN_COUNT(0); OPTIONAL_BOOL_ARG(1,distanceGain,true); OPTIONAL_BOOL_ARG(2,pan,true); OPTIONAL_BOOL_ARG(3,doppler,true); self->setAutomaticSpatialEffects(distanceGain,pan,doppler); RETURN_THIS; } catch(const std::exception& e) { THROW_ERR_MESSAGE(e.what()); }
    END

METHOD_IMPL(SoundEmitter, ResetMotionHistory)
    METHOD_SIGNATURE("Configure opt-in spatial audio without changing authored controls.", [this], 0, ());
    try { REQUIRE_ARG_MIN_COUNT(0);  self->resetMotionHistory(); RETURN_THIS; } catch(const std::exception& e) { THROW_ERR_MESSAGE(e.what()); }
    END

METHOD_IMPL(SoundEmitter, GetSpatialMode)
    METHOD_SIGNATURE("Inspect spatial mode.", number, 0, ());
    RETURN_NUMBER(self->getSpatialMode());
    END
METHOD_IMPL(SoundEmitter, GetPlaybackError)
    METHOD_SIGNATURE("Last playback failure; empty when no failure.", string, 0, ());
    const auto value=self->getPlaybackError(); RETURN_STRING(value.c_str());
    END

METHOD_IMPL(SoundEmitter, AttachToSprite)
    METHOD_SIGNATURE("Attach sound to authoritative owner transforms; optional one-shot tails survive removal.", [this], 1, ([object Sprite*] owner, [object Point const&] offset = null, boolean finishOneShot = false));
    try { REQUIRE_ARG_MIN_COUNT(1); REQUIRE_CPP_OBJECT_ARG(1,owner,Sprite); Point offset(0,0); if(ARGC>1 && !VALUE_IS_NULL(ARGV[1])) { REQUIRE_POINT_ARG(2,p); offset=p; } OPTIONAL_BOOL_ARG(3,finishOneShot,false); self->attachToSprite(owner,offset,finishOneShot); RETURN_THIS; } catch(const std::exception& e) { THROW_ERR_MESSAGE(e.what()); }
    END

METHOD_IMPL(SoundEmitter, AttachToPart)
    METHOD_SIGNATURE("Attach to a Part, including its bone or named socket binding.", [this], 1, ([object Part*] owner, [object Point const&] offset = null, boolean finishOneShot = false));
    try { REQUIRE_ARG_MIN_COUNT(1); REQUIRE_CPP_OBJECT_ARG(1,owner,Part); Point offset(0,0); if(ARGC>1 && !VALUE_IS_NULL(ARGV[1])) { REQUIRE_POINT_ARG(2,p); offset=p; } OPTIONAL_BOOL_ARG(3,finishOneShot,false); self->attachToPart(owner,offset,finishOneShot); RETURN_THIS; } catch(const std::exception& e) { THROW_ERR_MESSAGE(e.what()); }
    END
METHOD_IMPL(SoundEmitter, AttachToParticle)
    METHOD_SIGNATURE("Attach sound to authoritative owner transforms; optional one-shot tails survive removal.", [this], 1, ([object Particle*] owner, [object Point const&] offset = null, boolean finishOneShot = false));
    try { REQUIRE_ARG_MIN_COUNT(1); REQUIRE_CPP_OBJECT_ARG(1,owner,Particle); Point offset(0,0); if(ARGC>1 && !VALUE_IS_NULL(ARGV[1])) { REQUIRE_POINT_ARG(2,p); offset=p; } OPTIONAL_BOOL_ARG(3,finishOneShot,false); self->attachToParticle(owner,offset,finishOneShot); RETURN_THIS; } catch(const std::exception& e) { THROW_ERR_MESSAGE(e.what()); }
    END

METHOD_IMPL(SoundEmitter, Detach)
    METHOD_SIGNATURE("Attach sound to authoritative owner transforms; optional one-shot tails survive removal.", [this], 0, (boolean finishOneShot = false));
    try { REQUIRE_ARG_MIN_COUNT(0); OPTIONAL_BOOL_ARG(1,finishOneShot,false); self->detach(finishOneShot); RETURN_THIS; } catch(const std::exception& e) { THROW_ERR_MESSAGE(e.what()); }
    END

METHOD_IMPL(SoundEmitter, IsAttached)
    METHOD_SIGNATURE("Inspect sound ownership.", boolean, 0, ());
    RETURN_BOOL(self->isAttached());
    END
METHOD_IMPL(SoundEmitter, GetWorldPosition)
    METHOD_SIGNATURE("Read final world position without advancing playback.", [object Point], 0, ());
    auto value=self->getWorldPosition(); RETURN_POINT(value);
    END
%#endif //! PDG_NO_SOUND

} // pdg namespace

/* @pdg-member
{
  "name": "Sound.Sound",
  "type": "constructor",
  "params": [
    {
      "name": "filename",
      "type": "string"
    }
  ],
  "returns": "object Sound",
  "brief": "Load a sound from a file."
}
*/

// @pdg-class {"name":"Sound","native_binding":{"ownership":"retained","browser":{"defaults":{"arguments":"idl","exceptions":"javascript"},"base":null,"generate":true,"guard":"!PDG_NO_SOUND","constructors":[{"factory":"pdg::emscriptenCreateSound","allow_raw_pointers":true}]}}}

// @pdg-member {"name":"Sound.play","native_binding":{"binding_name":"_play","browser":{"wrapper":false}}}








// @pdg-class {"name":"SoundGroup","native_binding":{"browser":{"generate":true,"guard":"!PDG_NO_SOUND","defaults":{"arguments":"idl","exceptions":"javascript"},"constructors":[]}}}

// @pdg-member {"name":"SoundEmitter.SoundEmitter","type":"constructor","params":[{"name":"sound","type":"object Sound","optional":true,"default":"null"}],"returns":"object SoundEmitter","brief":"Create independent animated sound playback."}
// @pdg-class {"name":"SoundEmitter","native_binding":{"browser":{"generate":true,"guard":"!PDG_NO_SOUND","defaults":{"arguments":"idl","exceptions":"javascript"},"constructors":[{"factory":"pdg::browserCreateSoundEmitter"}]}}}

%#ifndef PDG_NO_SOUND
namespace pdg {

METHOD_IMPL(Sound, SetPlaybackRange)
    METHOD_SIGNATURE("Configure a stopped voice's seconds-based media interval.", [this], 0, (number fromSeconds = 0, number lengthSeconds = -1));
    try {OPTIONAL_NUMBER_ARG(1,fromSeconds,0);OPTIONAL_NUMBER_ARG(2,lengthSeconds,-1);self->setPlaybackRange(fromSeconds,lengthSeconds);RETURN_THIS;}
    catch(const std::exception& error){THROW_ERR(error.what());}
END
}
%#endif

%#ifndef PDG_NO_SOUND
namespace pdg {

METHOD_IMPL(SoundEmitter, SetPlaybackRange)
    METHOD_SIGNATURE("Configure a stopped voice's seconds-based media interval.", [this], 0, (number fromSeconds = 0, number lengthSeconds = -1));
    try {OPTIONAL_NUMBER_ARG(1,fromSeconds,0);OPTIONAL_NUMBER_ARG(2,lengthSeconds,-1);self->setPlaybackRange(fromSeconds,lengthSeconds);RETURN_THIS;}
    catch(const std::exception& error){THROW_ERR(error.what());}
END
METHOD_IMPL(SoundEmitter, Skip)
    METHOD_SIGNATURE("Seek in seconds without clearing pause reasons.", [this], 1, (number deltaSeconds));
    try {REQUIRE_NUMBER_ARG(1,deltaSeconds);self->skip(deltaSeconds);RETURN_THIS;}catch(const std::exception& error){THROW_ERR(error.what());}
END
METHOD_IMPL(SoundEmitter, SkipTo)
    METHOD_SIGNATURE("Seek in seconds without clearing pause reasons.", [this], 1, (number positionSeconds));
    try {REQUIRE_NUMBER_ARG(1,positionSeconds);self->skipTo(positionSeconds);RETURN_THIS;}catch(const std::exception& error){THROW_ERR(error.what());}
END
}
%#endif

%#ifndef PDG_NO_SOUND
namespace pdg {
METHOD_IMPL(SoundEmitter, ExportDefinition)
    METHOD_SIGNATURE("Export a portable configuration; excludes voices and rejects live schedules.", string, 0, ());
    try {REQUIRE_ARG_COUNT(0);const auto json=self->exportDefinition();RETURN_STRING(json.c_str());}catch(const std::exception& error){THROW_ERR(error.what());}
END
METHOD_IMPL(SoundEmitter, ImportDefinition)
    METHOD_SIGNATURE("Restore a portable configuration without starting playback.", [this], 1, (string json));
    try {REQUIRE_STRING_ARG(1,json);self->importDefinition(json);RETURN_THIS;}catch(const std::exception& error){THROW_ERR(error.what());}
END
}
%#endif

%#ifndef PDG_NO_SOUND
namespace pdg {
METHOD_IMPL(Sound, GetChannelCount)
    METHOD_SIGNATURE("Mono/stereo source channels; zero while asynchronous metadata is unavailable.", [number uint], 0, ());
    REQUIRE_ARG_COUNT(0);RETURN_UINT32(self->getChannelCount());
END
METHOD_IMPL(Sound, SupportsPitch)
    METHOD_SIGNATURE("Whether this resource can preserve duration at the requested octave offset.", boolean, 1, (number octaves));
    REQUIRE_NUMBER_ARG(1,octaves);RETURN_BOOL(self->supportsPitch(octaves));
END
METHOD_IMPL(Sound, GetPitchCapabilities)
    METHOD_SIGNATURE("JSON processor, range, channel, quantization and measured latency capabilities.", string, 0, ());
    try {REQUIRE_ARG_COUNT(0);const auto json=self->getPitchCapabilities();RETURN_STRING(json.c_str());}catch(const std::exception& error){THROW_ERR(error.what());}
END
}
%#endif
