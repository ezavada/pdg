// -----------------------------------------------
// audio_bindings.h
//
// Header file that contains audio-related interface declarations
// for pdg classes that are exposed to scripting languages
//
// Written by Ed Zavada, 2013
// Copyright (c) 2013, Dream Rock Studios, LLC
// All Rights Reserved Worldwide
// -----------------------------------------------

// Include the interface declarations for audio classes

#ifdef PDG_GENERATING_DOCS
#include "../../tools/js_docs_macros.h"
namespace pdg {
#else

#undef THIS // eliminate warning about Windows duplicate Macro
#include "pdg_script_macros.h"
#include "../core/core_macros.h"
#include "../animation/animation_macros.h"

%#ifndef PDG_AUDIO_BINDINGS_H_INCLUDED
%#define PDG_AUDIO_BINDINGS_H_INCLUDED

%#include "pdg_project.h"

%#include "pdg_script_impl.h"
%#include "pdg_script.h"

%#ifndef PDG_NO_APP_FRAMEWORK
%#define PDG_NO_APP_FRAMEWORK
%#endif
%#include "pdg/framework.h"

%#include <cstdlib>

namespace pdg {

#endif //!PDG_GENERATING_DOCS

%#ifndef PDG_NO_SOUND
BINDING_CLASS(Sound)
  EMITTER_METHODS(Sound)
  PROPERTY(Sound, Volume)
  METHOD(Sound, Play)
  METHOD(Sound, Start)
  METHOD(Sound, Stop)
  METHOD(Sound, Pause)
  METHOD(Sound, Resume)
  METHOD(Sound, IsPaused)
  METHOD(Sound, GetChannelCount)
  METHOD(Sound, SupportsPitch)
  METHOD(Sound, GetPitchCapabilities)
  METHOD(Sound, SetPlaybackRange)
  METHOD(Sound, SetLooping)
  METHOD(Sound, IsLooping)
  METHOD(Sound, SetPlaybackRate)
  METHOD(Sound, GetPlaybackRate)
  METHOD(Sound, SetFollowAnimClock)
  METHOD(Sound, GetFollowAnimClock)
  METHOD(Sound, GetEffectivePlaybackRate)
  METHOD(Sound, SetPitch)
  METHOD(Sound, ChangePitch)
  METHOD(Sound, SetOffsetX)
  METHOD(Sound, ChangeOffsetX)
  METHOD(Sound, FadeOut)
  METHOD(Sound, FadeIn)
  METHOD(Sound, ChangeVolume)
  METHOD(Sound, SetPan)
  METHOD(Sound, GetPan)
  METHOD(Sound, GetPitch)
  METHOD(Sound, SetPanSpanPixels)
  METHOD(Sound, FadeTo)
  METHOD(Sound, FadeBy)
  METHOD(Sound, ChangePan)
  METHOD(Sound, SetGroup)
  METHOD(Sound, GetGroup)
  METHOD(Sound, SetScene)
  METHOD(Sound, GetScene)
  METHOD(Sound, SetPausePolicy)
  METHOD(Sound, GetPausePolicy)
  METHOD(Sound, GetPlaybackState)
  METHOD(Sound, GetPlaybackError)
  METHOD(Sound, GetEffectiveVolume)
  METHOD(Sound, Skip)
  METHOD(Sound, SkipTo)
DECL_END

BINDING_CLASS(SoundGroup)
  ANIMATED_METHODS(SoundGroup)
  EMITTER_METHODS(SoundGroup)
  METHOD(SoundGroup, GetName)
  METHOD(SoundGroup, IsValid)
  METHOD(SoundGroup, GetParent)
  METHOD(SoundGroup, SetParent)
  METHOD(SoundGroup, GetVolume)
  METHOD(SoundGroup, SetVolume)
  METHOD(SoundGroup, GetEffectiveVolume)
  METHOD(SoundGroup, GetConfiguredVolume)
  METHOD(SoundGroup, IsMuted)
  METHOD(SoundGroup, SetMute)
  METHOD(SoundGroup, Pause)
  METHOD(SoundGroup, Resume)
  METHOD(SoundGroup, Stop)
  METHOD(SoundGroup, IsPaused)
  METHOD(SoundGroup, FadeTo)
  METHOD(SoundGroup, FadeBy)
  METHOD(SoundGroup, SetClock)
  METHOD(SoundGroup, GetClock)
  METHOD(SoundGroup, GetScene)

DECL_END

BINDING_CLASS(SoundEmitter)
  ANIMATED_METHODS(SoundEmitter)
  EMITTER_METHODS(SoundEmitter)
  METHOD(SoundEmitter, SetSound)
  METHOD(SoundEmitter, GetSound)
  METHOD(SoundEmitter, SetGroup)
  METHOD(SoundEmitter, GetGroup)
  METHOD(SoundEmitter, SetScene)
  METHOD(SoundEmitter, GetScene)
  METHOD(SoundEmitter, SetClock)
  METHOD(SoundEmitter, GetClock)
  METHOD(SoundEmitter, SetPausePolicy)
  METHOD(SoundEmitter, GetPausePolicy)
  METHOD(SoundEmitter, SetPlaybackRange)
  METHOD(SoundEmitter, Skip)
  METHOD(SoundEmitter, SkipTo)
  METHOD(SoundEmitter, ExportDefinition)
  METHOD(SoundEmitter, ImportDefinition)
  METHOD(SoundEmitter, SetLooping)
  METHOD(SoundEmitter, IsLooping)
  METHOD(SoundEmitter, Start)
  METHOD(SoundEmitter, Stop)
  METHOD(SoundEmitter, Pause)
  METHOD(SoundEmitter, Resume)
  METHOD(SoundEmitter, IsPaused)
  METHOD(SoundEmitter, IsPlaying)
  METHOD(SoundEmitter, GetPlaybackState)
  METHOD(SoundEmitter, GetPlaybackError)
  METHOD(SoundEmitter, SetVolume)
  METHOD(SoundEmitter, GetVolume)
  METHOD(SoundEmitter, GetConfiguredVolume)
  METHOD(SoundEmitter, FadeTo)
  METHOD(SoundEmitter, FadeBy)
  METHOD(SoundEmitter, FadeIn)
  METHOD(SoundEmitter, FadeOut)
  METHOD(SoundEmitter, SetPlaybackRate)
  METHOD(SoundEmitter, GetPlaybackRate)
  METHOD(SoundEmitter, SetFollowAnimClock)
  METHOD(SoundEmitter, GetFollowAnimClock)
  METHOD(SoundEmitter, GetEffectivePlaybackRate)
  METHOD(SoundEmitter, SetPitch)
  METHOD(SoundEmitter, GetPitch)
  METHOD(SoundEmitter, ChangePitch)
  METHOD(SoundEmitter, SetPan)
  METHOD(SoundEmitter, GetPan)
  METHOD(SoundEmitter, ChangePan)
  METHOD(SoundEmitter, SetSpatialMode)
  METHOD(SoundEmitter, SetAutomaticSpatialEffects)
  METHOD(SoundEmitter, ResetMotionHistory)
  METHOD(SoundEmitter, GetSpatialMode)
  METHOD(SoundEmitter, AttachToSprite)
  METHOD(SoundEmitter, AttachToPart)
  METHOD(SoundEmitter, AttachToParticle)
  METHOD(SoundEmitter, Detach)
  METHOD(SoundEmitter, IsAttached)
  METHOD(SoundEmitter, GetWorldPosition)

DECL_END

SINGLETON_CLASS(SoundManager)
  METHOD(SoundManager, GetDeviceState)
  METHOD(SoundManager, ResumeAudioDevice)
  METHOD(SoundManager, SetVolume)  // TODO: make property
  METHOD(SoundManager, SetMute)
  METHOD(SoundManager, GetMasterGroup)
  METHOD(SoundManager, CreateGroup)
  METHOD(SoundManager, GetGroup)
  METHOD(SoundManager, RemoveGroup)
  METHOD(SoundManager, SetVoiceLimit)
  METHOD(SoundManager, GetVoiceLimit)
  METHOD(SoundManager, GetLiveVoiceCount)
  METHOD(SoundManager, GetVolume)
  METHOD(SoundManager, ExportSettings)
  METHOD(SoundManager, ImportSettings)
  METHOD(SoundManager, IsMuted)
  METHOD(SoundManager, StopAllSounds)
  METHOD(SoundManager, Idle)
DECL_END
%#endif //! PDG_NO_SOUND


%#endif // PDG_AUDIO_BINDINGS_H_INCLUDED 

} // namespace pdg
