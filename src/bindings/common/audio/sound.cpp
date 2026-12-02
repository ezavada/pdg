// -----------------------------------------------
// sound.cpp
//
// Implementation file for Sound bindings
//
// Written by Ed Zavada, 2013
// Copyright (c) 2013, Dream Rock Studios, LLC
// All Rights Reserved Worldwide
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
    
    %#ifndef PDG_NO_SOUND

    // ========================================================================================
    //MARK: Sound Manager
    // ========================================================================================
    
    SINGLETON_MANAGER_INITIALIZER_IMPL(SoundManager, "snd")
        EXPORT_CLASS_SYMBOLS("SoundManager", SoundManager, , ,
            // method section
            HAS_METHOD(SoundManager, "getDeviceState", GetDeviceState)
            HAS_METHOD(SoundManager, "resumeAudioDevice", ResumeAudioDevice)
            HAS_METHOD(SoundManager, "setVolume", SetVolume)
            HAS_METHOD(SoundManager, "getMasterGroup", GetMasterGroup)
            HAS_METHOD(SoundManager, "createGroup", CreateGroup)
            HAS_METHOD(SoundManager, "getGroup", GetGroup)
            HAS_METHOD(SoundManager, "removeGroup", RemoveGroup)
            HAS_METHOD(SoundManager, "setVoiceLimit", SetVoiceLimit)
            HAS_METHOD(SoundManager, "getVoiceLimit", GetVoiceLimit)
            HAS_METHOD(SoundManager, "getLiveVoiceCount", GetLiveVoiceCount)
            HAS_METHOD(SoundManager, "getVolume", GetVolume)
            HAS_METHOD(SoundManager, "exportSettings", ExportSettings)
            HAS_METHOD(SoundManager, "importSettings", ImportSettings)
            HAS_METHOD(SoundManager, "isMuted", IsMuted)
            HAS_METHOD(SoundManager, "stopAllSounds", StopAllSounds)
            HAS_METHOD(SoundManager, "setMute", SetMute)
        );
        END
    METHOD_IMPL(SoundManager, GetDeviceState)
        METHOD_SIGNATURE("Audio device readiness, independent of compiled support.", string, 0, ());
        REQUIRE_ARG_COUNT(0);const auto state=self->getDeviceState();RETURN_STRING(state.c_str());
    END
    METHOD_IMPL(SoundManager, ResumeAudioDevice)
        METHOD_SIGNATURE("Call from a browser user gesture to resume its audio context.", undefined, 0, ());
        REQUIRE_ARG_COUNT(0);self->resumeAudioDevice();NO_RETURN;
    END
    METHOD_IMPL(SoundManager, SetVolume)
        METHOD_SIGNATURE("0.0 - silent to 1.0 - full volume", undefined, 1, (number level));
        REQUIRE_ARG_COUNT(1);
        REQUIRE_NUMBER_ARG(1, level);
        try { self->setVolume(level); } catch(const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
        NO_RETURN;
        END
    METHOD_IMPL(SoundManager, SetMute)
        METHOD_SIGNATURE("", undefined, 1, (boolean muted));
        REQUIRE_ARG_COUNT(1);
        REQUIRE_BOOL_ARG(1, muted);
        self->setMute(muted);
        NO_RETURN;
        END
    
    // FUNCTION_IMPL(GetSoundManager)
    // 	METHOD_SIGNATURE("", [object SoundManager], 0, ()); 
    //     RETURN( SoundManager_getScriptSingletonInstance() );
    //     END
    
METHOD_IMPL(SoundManager, GetMasterGroup)
    METHOD_SIGNATURE("", [object SoundGroup*], 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_CPP_OBJECT(self->getMasterGroup(),SoundGroup); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundManager, GetGroup)
    METHOD_SIGNATURE("", [object SoundGroup*], 1, (string name));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_STRING_ARG(1,name); RETURN_CPP_OBJECT(self->getGroup(name),SoundGroup); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundManager, CreateGroup)
    METHOD_SIGNATURE("", [object SoundGroup*], 1, (string name, [object SoundGroup*] parent = null));
    try { REQUIRE_ARG_MIN_COUNT(1); REQUIRE_STRING_ARG(1,name); SoundGroup* parent=nullptr; if (ARGC>1 && !VALUE_IS_NULL(ARGV[1])) { REQUIRE_CPP_OBJECT_ARG(2,object,SoundGroup); parent=object; } auto* result=self->createGroup(name,parent); RETURN_CPP_OBJECT(result,SoundGroup); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundManager, RemoveGroup)
    METHOD_SIGNATURE("", undefined, 1, ([object SoundGroup*] group));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_CPP_OBJECT_ARG(1,group,SoundGroup); self->removeGroup(group); NO_RETURN; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundManager, SetVoiceLimit)
    METHOD_SIGNATURE("", undefined, 1, ([number uint] limit));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_UINT32_ARG(1,limit); self->setVoiceLimit(limit); NO_RETURN; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundManager, GetVoiceLimit)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getVoiceLimit()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundManager, GetLiveVoiceCount)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getLiveVoiceCount()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundManager, GetVolume)
    METHOD_SIGNATURE("", number, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_NUMBER(self->getVolume()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundManager, IsMuted)
    METHOD_SIGNATURE("", boolean, 0, ());
    try { REQUIRE_ARG_COUNT(0); RETURN_BOOL(self->isMuted()); } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END
METHOD_IMPL(SoundManager, StopAllSounds)
    METHOD_SIGNATURE("", undefined, 0, ());
    try { REQUIRE_ARG_COUNT(0); self->stopAllSounds(); NO_RETURN; } catch (const std::exception& error) { THROW_ERR_MESSAGE(error.what()); }
    END

    CPP_SINGLETON_CONSTRUCTOR_IMPL(SoundManager)


METHOD_IMPL(SoundManager, ExportSettings)
    METHOD_SIGNATURE("Export versioned named-group configuration; excludes live voices and pause reasons.", string, 0, ());
    try { REQUIRE_ARG_COUNT(0); const auto value=self->exportSettings(); RETURN_STRING(value.c_str()); } catch(const std::exception& e) { THROW_ERR_MESSAGE(e.what()); }
    END
METHOD_IMPL(SoundManager, ImportSettings)
    METHOD_SIGNATURE("Validate complete settings before applying them to known groups.", undefined, 1, (string json));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_STRING_ARG(1,json); self->importSettings(json); NO_RETURN; } catch(const std::exception& e) { THROW_ERR_MESSAGE(e.what()); }
    END
%#endif //!PDG_NO_SOUND

} // pdg namespace


// @pdg-class {"name":"SoundManager","native_binding":{"browser":{"generate":true,"guard":"!PDG_NO_SOUND","base":null,"defaults":{"arguments":"idl","exceptions":"javascript"}}}}
