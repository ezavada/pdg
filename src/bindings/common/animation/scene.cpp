#include "pdg_script_macros.h"
#include "../core/core_impl_macros.h"
%#include "pdg_project.h"
%#define PDG_COMPILING_SCRIPT_IMPL
%#include "pdg_script_impl.h"
%#include "pdg_script_interface.h"
%#include "internals.h"
%#include "pdg-lib.h"
%#include <stdexcept>
%#include <cmath>
namespace pdg {
%#ifdef PDG_USING_JAVASCRIPT_CORE
static void Scene_finalize(JSObjectRef object) {
    auto* value=static_cast<Scene*>(JSObjectGetPrivate(object)); if(!value)return;
    value->mSceneScriptObj=nullptr;value->mEventEmitterScriptObj=nullptr;
    JSObjectSetPrivate(object,nullptr);value->release();
}
%#define SCENE_SAVE(cppObj,obj) cppObj->mSceneScriptObj=obj;cppObj->mEventEmitterScriptObj=obj
%#else
%#define SCENE_SAVE(cppObj,obj) cppObj->mSceneScriptObj.Reset(isolate,obj);cppObj->mSceneScriptObj.SetWeak();cppObj->mEventEmitterScriptObj.Reset(isolate,obj);cppObj->mEventEmitterScriptObj.SetWeak()
%#endif
WRAPPER_INITIALIZER_IMPL_REFCOUNTED_CUSTOM(Scene, SCENE_SAVE(cppObj,obj);cppObj->addRef())
EXPORT_DERIVED_CLASS_SYMBOLS("Scene", Scene, EventEmitter, Scene_finalize, , ,
    HAS_EMITTER_METHODS(Scene)
    HAS_METHOD(Scene,"addAnimated",AddAnimated)
    HAS_METHOD(Scene,"removeAnimated",RemoveAnimated)
    HAS_METHOD(Scene, "_raycast", Raycast)
    HAS_METHOD(Scene, "_sweepCircle", SweepCircle)
    HAS_METHOD(Scene, "_overlapPoint", OverlapPoint)
    HAS_METHOD(Scene, "_overlapCircle", OverlapCircle)
    HAS_METHOD(Scene, "_overlapBox", OverlapBox)
    HAS_METHOD(Scene, "_overlapCapsule", OverlapCapsule)
    HAS_METHOD(Scene, "_nearestPoint", NearestPoint)
    HAS_METHOD(Scene,"moveLayerGroup",MoveLayerGroup)
    HAS_METHOD(Scene,"getLayerEntryCount",GetLayerEntryCount)
    HAS_METHOD(Scene,"getLayerGroup",GetLayerGroup)
    HAS_METHOD(Scene,"getLayerEntry",GetLayerEntry)
    HAS_METHOD(Scene, "addLayerGroup", AddLayerGroup)
    HAS_METHOD(Scene, "removeLayerGroup", RemoveLayerGroup)
    HAS_METHOD(Scene, "disposeLayerGroup", DisposeLayerGroup)
    HAS_METHOD(Scene, "createLayerGroup", CreateLayerGroup)
    HAS_METHOD(Scene, "addLayer", AddLayer)
    HAS_METHOD(Scene, "removeLayer", RemoveLayer)
    HAS_METHOD(Scene, "disposeLayer", DisposeLayer)
    HAS_METHOD(Scene, "createSpriteLayer", CreateSpriteLayer)
    HAS_METHOD(Scene, "getLayer", GetLayer)
    HAS_METHOD(Scene, "pause", Pause)
    HAS_METHOD(Scene, "resume", Resume)
    HAS_METHOD(Scene, "dispose", Dispose)
    HAS_METHOD(Scene, "cancelAllTimers", CancelAllTimers)
    HAS_METHOD(Scene, "isPaused", IsPaused)
    HAS_METHOD(Scene, "isDisposed", IsDisposed)
    HAS_METHOD(Scene, "getLayerCount", GetLayerCount)
    HAS_METHOD(Scene, "getTimeScale", GetTimeScale)
    HAS_METHOD(Scene, "getFixedStep", GetFixedStep)
    HAS_METHOD(Scene, "getPhysicsSolverBudget", GetPhysicsSolverBudget)
    HAS_METHOD(Scene, "getSimulationTime", GetSimulationTime)
    HAS_METHOD(Scene, "getDroppedTime", GetDroppedTime)
    HAS_METHOD(Scene, "getInterpolationAlpha", GetInterpolationAlpha)
    HAS_METHOD(Scene, "getTick", GetTick)
    HAS_METHOD(Scene, "isInputEnabled", IsInputEnabled)
    HAS_METHOD(Scene, "getHoverEnabled", GetHoverEnabled)
    HAS_METHOD(Scene, "setHoverEnabled", SetHoverEnabled)
    HAS_METHOD(Scene, "isManual", IsManual)
    HAS_METHOD(Scene, "isInterpolationEnabled", IsInterpolationEnabled)
    HAS_METHOD(Scene, "exportAudioSettings", ExportAudioSettings)
    HAS_METHOD(Scene, "importAudioSettings", ImportAudioSettings)
    HAS_METHOD(Scene, "resetAudioMotionHistory", ResetAudioMotionHistory)
    HAS_METHOD(Scene, "setAudioListener", SetAudioListener)
    HAS_METHOD(Scene, "setAudioStereoListeners", SetAudioStereoListeners)
    HAS_METHOD(Scene, "setAudioScale", SetAudioScale)
    HAS_METHOD(Scene, "setAudioOrientation", SetAudioOrientation)
    HAS_METHOD(Scene, "setAudioDistances", SetAudioDistances)
    HAS_METHOD(Scene, "setAudioDoppler", SetAudioDoppler)
    HAS_METHOD(Scene, "setTimeScale", SetTimeScale)
    HAS_METHOD(Scene, "setFixedStep", SetFixedStep)
    HAS_METHOD(Scene, "setPhysicsSolverBudget", SetPhysicsSolverBudget)
    HAS_METHOD(Scene, "advance", Advance)
    HAS_METHOD(Scene, "setManual", SetManual)
    HAS_METHOD(Scene, "setInputEnabled", SetInputEnabled)
    HAS_METHOD(Scene, "setInterpolation", SetInterpolation)
    HAS_METHOD(Scene, "getCamera", GetCamera)
    HAS_METHOD(Scene, "setCamera", SetCamera)
    HAS_METHOD(Scene, "startTimer", StartTimer)
    HAS_METHOD(Scene, "cancelTimer", CancelTimer)
    HAS_METHOD(Scene, "pauseTimer", PauseTimer)
    HAS_METHOD(Scene, "unpauseTimer", UnpauseTimer)
    HAS_METHOD(Scene, "delayTimer", DelayTimer)
    HAS_METHOD(Scene, "isTimerPaused", IsTimerPaused)
    HAS_METHOD(Scene, "getWhenTimerFiresNext", GetWhenTimerFiresNext)
);
END
EMITTER_BASE_CLASS_IMPL(Scene)
%#ifdef PDG_USING_JAVASCRIPT_CORE
Scene* New_Scene(SCRIPT_ARGS) { return new Scene(); }
%#else
SceneWrap::SceneWrap(SCRIPT_ARGS) : cppPtr_(New_Scene(args)) {}
SceneWrap::~SceneWrap() {if(cppPtr_){cppPtr_->mSceneScriptObj.Reset();cppPtr_->mEventEmitterScriptObj.Reset();cppPtr_->release();cppPtr_=nullptr;}}
Scene* New_Scene(SCRIPT_ARGS) {if(s_Scene_InNewFromCpp) { return nullptr; }auto* isolate=args.GetIsolate();auto* cppObj=new Scene();cppObj->addRef();SCENE_SAVE(cppObj,args.This());return cppObj;}
%#endif
%#undef SCENE_SAVE
METHOD_IMPL(Scene,AddAnimated)
    METHOD_SIGNATURE("Manage explicit standalone Scene animation registration.", [this], 1, ([object Animated&] animated));
    REQUIRE_ARG_COUNT(1);
%#ifdef PDG_USING_V8
    auto* animated=V8_GetAnimationTarget(isolate,ARGV[0]);
%#else
    auto* animated=JSC_GetAnimationTarget(ctx,ARGV[0]);
%#endif
    if(!animated) { THROW_TYPE_ERR("Expected an Animated object"); RETURN_NULL; }
    try { self->addAnimated(*animated); RETURN_THIS; }catch(const std::exception& error) { THROW_ERR(error.what()); }
END
METHOD_IMPL(Scene,RemoveAnimated)
    METHOD_SIGNATURE("Manage explicit standalone Scene animation registration.", [this], 1, ([object Animated&] animated));
    REQUIRE_ARG_COUNT(1);
%#ifdef PDG_USING_V8
    auto* animated=V8_GetAnimationTarget(isolate,ARGV[0]);
%#else
    auto* animated=JSC_GetAnimationTarget(ctx,ARGV[0]);
%#endif
    if(!animated) { THROW_TYPE_ERR("Expected an Animated object"); RETURN_NULL; }
    try { self->removeAnimated(*animated); RETURN_THIS; }catch(const std::exception& error) { THROW_ERR(error.what()); }
END
METHOD_IMPL(Scene,MoveLayerGroup)
    METHOD_SIGNATURE("Inspect or reorder scene entries without splitting groups.", undefined, 2, ([object LayerGroup*] group, [number uint] entryIndex));
    try{REQUIRE_CPP_OBJECT_ARG(1,group,LayerGroup);REQUIRE_UINT32_ARG(2,entryIndex);self->moveLayerGroup(group,entryIndex);NO_RETURN;}catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(Scene,GetLayerEntryCount)
    METHOD_SIGNATURE("Inspect or reorder scene entries without splitting groups.", number int, 0, ());
    try{RETURN_INTEGER(self->getLayerEntryCount());}catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(Scene,GetLayerGroup)
    METHOD_SIGNATURE("Inspect or reorder scene entries without splitting groups.", [object LayerGroup*], 1, ([number int] entryIndex));
    try{REQUIRE_INT32_ARG(1,entryIndex);auto* group=self->getLayerGroup(entryIndex);RETURN_CPP_OBJECT(group,LayerGroup);}catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(Scene,GetLayerEntry)
    METHOD_SIGNATURE("Inspect or reorder scene entries without splitting groups.", [object SpriteLayer*], 1, ([number int] entryIndex));
    try{REQUIRE_INT32_ARG(1,entryIndex);auto* layer=self->getLayerEntry(entryIndex);RETURN_CPP_OBJECT(layer,SpriteLayer);}catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(Scene, AddLayerGroup)
    METHOD_SIGNATURE("Adopt an ordered composition group.", undefined, 1, ([object LayerGroup*] group));
    try { REQUIRE_CPP_OBJECT_ARG(1,group,LayerGroup); self->addLayerGroup(group); NO_RETURN; }catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(Scene, RemoveLayerGroup)
    METHOD_SIGNATURE("Detach group and its children without destroying them.", undefined, 1, ([object LayerGroup*] group));
    try { REQUIRE_CPP_OBJECT_ARG(1,group,LayerGroup); self->removeLayerGroup(group); group->release(); NO_RETURN; }catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(Scene, DisposeLayerGroup)
    METHOD_SIGNATURE("Dispose an attached group and its children.", undefined, 1, ([object LayerGroup*] group));
    try { REQUIRE_CPP_OBJECT_ARG(1,group,LayerGroup); self->disposeLayerGroup(group); NO_RETURN; }catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(Scene, CreateLayerGroup)
    METHOD_SIGNATURE("Create a scene-owned composition group.", [object LayerGroup*], 0, ());
    try {auto* group=self->createLayerGroup(); RETURN_CPP_OBJECT(group,LayerGroup);}catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(Scene, AddLayer)
    METHOD_SIGNATURE("Attach a detached or legacy layer to this scene.", undefined, 1, ([object SpriteLayer*] layer));
    try { REQUIRE_CPP_OBJECT_ARG(1, layer, SpriteLayer); self->addLayer(layer); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, RemoveLayer)
    METHOD_SIGNATURE("Detach without destroying; caller owns the surviving layer.", undefined, 1, ([object SpriteLayer*] layer));
    try { REQUIRE_CPP_OBJECT_ARG(1, layer, SpriteLayer); self->removeLayer(layer); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, DisposeLayer)
    METHOD_SIGNATURE("Detach and destroy an attached layer safely.", undefined, 1, ([object SpriteLayer*] layer));
    try { REQUIRE_CPP_OBJECT_ARG(1, layer, SpriteLayer); self->disposeLayer(layer); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, CreateSpriteLayer)
    METHOD_SIGNATURE("Create a scene-owned sprite layer; setSpritePort selects its output.", [object SpriteLayer*], 0, ());
    try {auto* layer=self->createSpriteLayer(); RETURN_NEW_CPP_OBJECT(layer, SpriteLayer); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, GetLayer)
    METHOD_SIGNATURE("Borrow an attached layer by draw order.", [object SpriteLayer*], 1, ([number int] index));
    try { REQUIRE_INT32_ARG(1,index); RETURN_CPP_OBJECT(self->getLayer(index),SpriteLayer); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, Pause)
    METHOD_SIGNATURE("Freeze scene simulation and owned timers while keeping rendering.", undefined, 0, ());
    try { self->pause(); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, Resume)
    METHOD_SIGNATURE("Resume without catch-up; individually paused timers remain paused.", undefined, 0, ());
    try { self->resume(); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, Dispose)
    METHOD_SIGNATURE("Dispose attached layers and cancel timers; detached layers survive.", undefined, 0, ());
    try { self->dispose(); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, CancelAllTimers)
    METHOD_SIGNATURE("Cancel only this scene's timers.", undefined, 0, ());
    try { self->cancelAllTimers(); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, IsPaused)
    METHOD_SIGNATURE("Inspect scene state.", boolean, 0, ());
    try { RETURN_BOOL(self->isPaused()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, IsDisposed)
    METHOD_SIGNATURE("Inspect scene state.", boolean, 0, ());
    try { RETURN_BOOL(self->isDisposed()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, GetLayerCount)
    METHOD_SIGNATURE("Inspect scene state.", number int, 0, ());
    try { RETURN_INTEGER(self->getLayerCount()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, GetTimeScale)
    METHOD_SIGNATURE("Inspect scene state.", number, 0, ());
    try { RETURN_NUMBER(self->getTimeScale()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, GetPhysicsSolverBudget)
    METHOD_SIGNATURE("Get the optional shared joint refinement budget in milliseconds; zero disables timing.", number, 0, ());
    RETURN_NUMBER(self->getPhysicsSolverBudget());
    END
METHOD_IMPL(Scene, SetPhysicsSolverBudget)
    METHOD_SIGNATURE("Set a soft Scene-wide joint refinement budget in milliseconds; zero disables timing.", undefined, 1, (number milliseconds));
    try { REQUIRE_NUMBER_ARG(1,milliseconds); self->setPhysicsSolverBudget(milliseconds); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, GetFixedStep)
    METHOD_SIGNATURE("Inspect scene state.", number, 0, ());
    try { RETURN_NUMBER(self->getFixedStep()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, GetSimulationTime)
    METHOD_SIGNATURE("Inspect scene state.", number, 0, ());
    try { RETURN_NUMBER(self->getSimulationTime()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, GetDroppedTime)
    METHOD_SIGNATURE("Inspect scene state.", number, 0, ());
    try { RETURN_NUMBER(self->getDroppedTime()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, GetInterpolationAlpha)
    METHOD_SIGNATURE("Inspect scene state.", number, 0, ());
    try { RETURN_NUMBER(self->getInterpolationAlpha()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, GetTick)
    METHOD_SIGNATURE("Inspect scene state.", number, 0, ());
    try { RETURN_NUMBER(self->getTick()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, IsInputEnabled)
    METHOD_SIGNATURE("Inspect scene state.", boolean, 0, ());
    try { RETURN_BOOL(self->isInputEnabled()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, IsManual)
    METHOD_SIGNATURE("Inspect scene state.", boolean, 0, ());
    try { RETURN_BOOL(self->isManual()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, IsInterpolationEnabled)
    METHOD_SIGNATURE("Inspect scene state.", boolean, 0, ());
    try { RETURN_BOOL(self->isInterpolationEnabled()); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, SetTimeScale)
    METHOD_SIGNATURE("Set timing or advance a scene manually; values must be finite and nonnegative.", undefined, 1, (number scale));
    try { REQUIRE_NUMBER_ARG(1,scale); self->setTimeScale(scale); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, SetFixedStep)
    METHOD_SIGNATURE("Set timing or advance a scene manually; values must be finite and nonnegative.", undefined, 1, (number seconds));
    try { REQUIRE_NUMBER_ARG(1,seconds); self->setFixedStep(seconds); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, Advance)
    METHOD_SIGNATURE("Set timing or advance a scene manually; values must be finite and nonnegative.", undefined, 1, (number seconds));
    try { REQUIRE_NUMBER_ARG(1,seconds); self->advance(seconds); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, SetManual)
    METHOD_SIGNATURE("Configure scene update, input or interpolation behavior.", undefined, 1, (boolean enabled));
    try { REQUIRE_BOOL_ARG(1,enabled); self->setManual(enabled); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, GetHoverEnabled)
    METHOD_SIGNATURE("Read the scene-wide hover gate, enabled by default.", boolean, 0, ());
    REQUIRE_ARG_COUNT(0);RETURN_BOOL(self->getHoverEnabled());END
METHOD_IMPL(Scene, SetHoverEnabled)
    METHOD_SIGNATURE("Gate hover for all layers without changing their individual preferences.", undefined, 1, (boolean enabled = true));
    OPTIONAL_BOOL_ARG(1,enabled,true);self->setHoverEnabled(enabled);NO_RETURN;END
METHOD_IMPL(Scene, SetInputEnabled)
    METHOD_SIGNATURE("Configure scene update, input or interpolation behavior.", undefined, 1, (boolean enabled));
    try { REQUIRE_BOOL_ARG(1,enabled); self->setInputEnabled(enabled); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, SetInterpolation)
    METHOD_SIGNATURE("Configure scene update, input or interpolation behavior.", undefined, 1, (boolean enabled));
    try { REQUIRE_BOOL_ARG(1,enabled); self->setInterpolation(enabled); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, GetCamera)
    METHOD_SIGNATURE("Borrow the scene camera inherited by its layers.", [object Camera*], 0, ());
    try { RETURN_CPP_OBJECT(self->getCamera(),Camera); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, SetCamera)
    METHOD_SIGNATURE("Retain a camera as scene default; reject ownership by another scene.", undefined, 1, ([object Camera*] camera));
    try { REQUIRE_CPP_OBJECT_ARG(1,camera,Camera); self->setCamera(camera); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, StartTimer)
    METHOD_SIGNATURE("Create a scene-local timer in scaled logical milliseconds; scene pause and disposal apply automatically.", undefined, 3, ([number int] id, number delayMs, boolean oneShot = true));
    try { REQUIRE_INT32_ARG(1,id); REQUIRE_NUMBER_ARG(2,delayMs); OPTIONAL_BOOL_ARG(3,oneShot,true); self->startTimer(id,delayMs,oneShot); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, CancelTimer)
    METHOD_SIGNATURE("Control one scene-local timer independently of scene suspension.", undefined, 1, ([number int] id));
    try { REQUIRE_INT32_ARG(1,id); self->cancelTimer(id); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, PauseTimer)
    METHOD_SIGNATURE("Control one scene-local timer independently of scene suspension.", undefined, 1, ([number int] id));
    try { REQUIRE_INT32_ARG(1,id); self->pauseTimer(id); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, UnpauseTimer)
    METHOD_SIGNATURE("Control one scene-local timer independently of scene suspension.", undefined, 1, ([number int] id));
    try { REQUIRE_INT32_ARG(1,id); self->unpauseTimer(id); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, DelayTimer)
    METHOD_SIGNATURE("Add logical time to the remaining delay.", undefined, 2, ([number int] id, number delayMs));
    try { REQUIRE_INT32_ARG(1,id); REQUIRE_NUMBER_ARG(2,delayMs); self->delayTimer(id,delayMs); NO_RETURN; } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, IsTimerPaused)
    METHOD_SIGNATURE("Inspect effective scene/timer suspension.", boolean, 1, ([number int] id));
    try { REQUIRE_INT32_ARG(1,id); RETURN_BOOL(self->isTimerPaused(id)); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, GetWhenTimerFiresNext)
    METHOD_SIGNATURE("Logical deadline in scene milliseconds, or -1 when missing/suspended.", number, 1, ([number int] id));
    try { REQUIRE_INT32_ARG(1,id); RETURN_NUMBER(self->getWhenTimerFiresNext(id)); } catch(const std::exception& error) { THROW_ERR(error.what()); }
    END
METHOD_IMPL(Scene, Raycast)
    METHOD_SIGNATURE("Query authoritative scene geometry into reusable retained results.", number uint, 3, ([object Point const&] start, [object Point const&] end, [object CollisionQueryBuffer&] results));
    try { REQUIRE_ARG_COUNT(3); REQUIRE_POINT_ARG(1,start); REQUIRE_POINT_ARG(2,end); REQUIRE_CPP_OBJECT_ARG(3,results,CollisionQueryBuffer);
        RETURN_NUMBER(self->raycast(start,end,*results));
    } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END

METHOD_IMPL(Scene, SweepCircle)
    METHOD_SIGNATURE("Query authoritative scene geometry into reusable retained results.", number uint, 4, ([object Point const&] center, number radius, [object Vector const&] delta, [object CollisionQueryBuffer&] results));
    try { REQUIRE_ARG_COUNT(4); REQUIRE_POINT_ARG(1,center); REQUIRE_NUMBER_ARG(2,radius); REQUIRE_VECTOR_ARG(3,delta); REQUIRE_CPP_OBJECT_ARG(4,results,CollisionQueryBuffer);
        RETURN_NUMBER(self->sweepCircle(center,radius,delta,*results));
    } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END

METHOD_IMPL(Scene, OverlapPoint)
    METHOD_SIGNATURE("Query authoritative scene geometry into reusable retained results.", number uint, 2, ([object Point const&] point, [object CollisionQueryBuffer&] results));
    try { REQUIRE_ARG_COUNT(2); REQUIRE_POINT_ARG(1,point); REQUIRE_CPP_OBJECT_ARG(2,results,CollisionQueryBuffer);
        RETURN_NUMBER(self->overlapPoint(point,*results));
    } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END

METHOD_IMPL(Scene, OverlapCircle)
    METHOD_SIGNATURE("Query authoritative scene geometry into reusable retained results.", number uint, 3, ([object Point const&] center, number radius, [object CollisionQueryBuffer&] results));
    try { REQUIRE_ARG_COUNT(3); REQUIRE_POINT_ARG(1,center); REQUIRE_NUMBER_ARG(2,radius); REQUIRE_CPP_OBJECT_ARG(3,results,CollisionQueryBuffer);
        RETURN_NUMBER(self->overlapCircle(center,radius,*results));
    } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END

METHOD_IMPL(Scene, OverlapBox)
    METHOD_SIGNATURE("Query authoritative scene geometry into reusable retained results.", number uint, 2, ([object RotatedRect const&] box, [object CollisionQueryBuffer&] results));
    try { REQUIRE_ARG_COUNT(2); REQUIRE_ROTATED_RECT_ARG(1,box); REQUIRE_CPP_OBJECT_ARG(2,results,CollisionQueryBuffer);
        RETURN_NUMBER(self->overlapBox(box,*results));
    } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END

METHOD_IMPL(Scene, OverlapCapsule)
    METHOD_SIGNATURE("Query authoritative scene geometry into reusable retained results.", number uint, 4, ([object Point const&] start, [object Point const&] end, number radius, [object CollisionQueryBuffer&] results));
    try { REQUIRE_ARG_COUNT(4); REQUIRE_POINT_ARG(1,start); REQUIRE_POINT_ARG(2,end); REQUIRE_NUMBER_ARG(3,radius); REQUIRE_CPP_OBJECT_ARG(4,results,CollisionQueryBuffer);
        RETURN_NUMBER(self->overlapCapsule(start,end,radius,*results));
    } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END

METHOD_IMPL(Scene, NearestPoint)
    METHOD_SIGNATURE("Query authoritative scene geometry into reusable retained results.", number uint, 3, ([object Point const&] point, number maxDistance, [object CollisionQueryBuffer&] results));
    try { REQUIRE_ARG_COUNT(3); REQUIRE_POINT_ARG(1,point); REQUIRE_NUMBER_ARG(2,maxDistance); REQUIRE_CPP_OBJECT_ARG(3,results,CollisionQueryBuffer);
        RETURN_NUMBER(self->queryNearestPoint(point,maxDistance,*results));
    } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END

%#ifdef PDG_USING_JAVASCRIPT_CORE
static void CollisionQueryBuffer_finalize(JSObjectRef object) {
    auto* value=static_cast<CollisionQueryBuffer*>(JSObjectGetPrivate(object)); if(!value)return;
    value->mCollisionQueryBufferScriptObj=nullptr;JSObjectSetPrivate(object,nullptr);value->release();
}
%#define QUERY_SAVE(cppObj,obj) cppObj->mCollisionQueryBufferScriptObj=obj
%#else
%#define QUERY_SAVE(cppObj,obj) cppObj->mCollisionQueryBufferScriptObj.Reset(isolate,obj);cppObj->mCollisionQueryBufferScriptObj.SetWeak()
%#endif
WRAPPER_INITIALIZER_IMPL_REFCOUNTED_CUSTOM(CollisionQueryBuffer, QUERY_SAVE(cppObj,obj);cppObj->addRef())
EXPORT_FINALIZED_CLASS_SYMBOLS("CollisionQueryBuffer", CollisionQueryBuffer, CollisionQueryBuffer_finalize, , ,
    HAS_METHOD(CollisionQueryBuffer, "getCapacity", GetCapacity)
    HAS_METHOD(CollisionQueryBuffer, "getPointX", GetPointX)
    HAS_METHOD(CollisionQueryBuffer, "getPointY", GetPointY)
    HAS_METHOD(CollisionQueryBuffer, "getNormalX", GetNormalX)
    HAS_METHOD(CollisionQueryBuffer, "getNormalY", GetNormalY)
    HAS_METHOD(CollisionQueryBuffer, "getCount", GetCount)
    HAS_METHOD(CollisionQueryBuffer, "isOverflowed", IsOverflowed)
    HAS_METHOD(CollisionQueryBuffer, "clear", Clear)
    HAS_METHOD(CollisionQueryBuffer, "getCollider", GetCollider)
    HAS_METHOD(CollisionQueryBuffer, "getShapeId", GetShapeId)
    HAS_METHOD(CollisionQueryBuffer, "getPoint", GetPoint)
    HAS_METHOD(CollisionQueryBuffer, "getNormal", GetNormal)
    HAS_METHOD(CollisionQueryBuffer, "getFraction", GetFraction)
    HAS_METHOD(CollisionQueryBuffer, "getDistance", GetDistance)
    HAS_METHOD(CollisionQueryBuffer, "getInitialOverlap", GetInitialOverlap)
    HAS_METHOD(CollisionQueryBuffer, "configure", Configure)
    HAS_METHOD(CollisionQueryBuffer, "selectLayers", SelectLayers)
    HAS_METHOD(CollisionQueryBuffer, "addLayer", AddLayer)
    HAS_METHOD(CollisionQueryBuffer, "excludeCollider", ExcludeCollider)
    HAS_METHOD(CollisionQueryBuffer, "excludeBody", ExcludeBody)
    HAS_METHOD(CollisionQueryBuffer, "setPredicate", SetPredicate)
);
END
CollisionQueryBuffer* New_CollisionQueryBuffer(SCRIPT_ARGS) {
    SETUP_CONSTRUCTOR_CALL;
%#ifndef PDG_USING_JAVASCRIPT_CORE
    if(s_CollisionQueryBuffer_InNewFromCpp) { return nullptr; }auto* isolate=args.GetIsolate();
%#endif
    if(ARGC>1 || (ARGC && !VALUE_IS_NUMBER(ARGV[0]))) { SAVE_ERR("Expected optional query capacity"); return nullptr; }
    const double capacity=ARGC ? VAL2NUM(ARGV[0]) : 16;
    if(!std::isfinite(capacity)||capacity<0||capacity>1048576||std::floor(capacity)!=capacity) { SAVE_ERR("Expected integer query capacity from 0 to 1048576"); return nullptr; }
    auto* cppObj=new CollisionQueryBuffer(uint32_t(capacity));
%#ifndef PDG_USING_JAVASCRIPT_CORE
    cppObj->addRef();QUERY_SAVE(cppObj,args.This());
%#endif
    return cppObj;
}
%#ifndef PDG_USING_JAVASCRIPT_CORE
CollisionQueryBufferWrap::CollisionQueryBufferWrap(SCRIPT_ARGS):cppPtr_(New_CollisionQueryBuffer(args)) {}
CollisionQueryBufferWrap::~CollisionQueryBufferWrap(){if(cppPtr_){cppPtr_->mCollisionQueryBufferScriptObj.Reset();cppPtr_->release();cppPtr_=nullptr;}}
%#endif
%#undef QUERY_SAVE
METHOD_IMPL(CollisionQueryBuffer, GetCapacity)
    METHOD_SIGNATURE("Inspect reusable query results.", [number uint], 0, ());
    try { REQUIRE_ARG_COUNT(0);  auto value=self->getCapacity(); RETURN_NUMBER(value); } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(CollisionQueryBuffer, GetPointX)
    METHOD_SIGNATURE("Read internal result coordinate.", number, 1, ([number uint] index));
    try { REQUIRE_UINT32_ARG(1,index); RETURN_NUMBER(self->getPointX(index)); } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(CollisionQueryBuffer, GetPointY)
    METHOD_SIGNATURE("Read internal result coordinate.", number, 1, ([number uint] index));
    try { REQUIRE_UINT32_ARG(1,index); RETURN_NUMBER(self->getPointY(index)); } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(CollisionQueryBuffer, GetNormalX)
    METHOD_SIGNATURE("Read internal result coordinate.", number, 1, ([number uint] index));
    try { REQUIRE_UINT32_ARG(1,index); RETURN_NUMBER(self->getNormalX(index)); } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(CollisionQueryBuffer, GetNormalY)
    METHOD_SIGNATURE("Read internal result coordinate.", number, 1, ([number uint] index));
    try { REQUIRE_UINT32_ARG(1,index); RETURN_NUMBER(self->getNormalY(index)); } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(CollisionQueryBuffer, GetCount)
    METHOD_SIGNATURE("Inspect reusable query results.", [number uint], 0, ());
    try { REQUIRE_ARG_COUNT(0);  auto value=self->getCount(); RETURN_NUMBER(value); } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(CollisionQueryBuffer, IsOverflowed)
    METHOD_SIGNATURE("Inspect reusable query results.", [boolean], 0, ());
    try { REQUIRE_ARG_COUNT(0);  auto value=self->isOverflowed(); RETURN_BOOL(value); } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(CollisionQueryBuffer, GetShapeId)
    METHOD_SIGNATURE("Inspect reusable query results.", [number uint], 1, ([number uint] index));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,indexValue); if(!std::isfinite(indexValue)||indexValue<0||indexValue>4294967295.0||std::floor(indexValue)!=indexValue) { THROW_RANGE_ERR("Expected unsigned integer hit index"); RETURN_NULL; } const auto index=uint32_t(indexValue); auto value=self->getShapeId(index); RETURN_NUMBER(value); } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(CollisionQueryBuffer, GetPoint)
    METHOD_SIGNATURE("Inspect reusable query results.", [object Point], 1, ([number uint] index));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,indexValue); if(!std::isfinite(indexValue)||indexValue<0||indexValue>4294967295.0||std::floor(indexValue)!=indexValue) { THROW_RANGE_ERR("Expected unsigned integer hit index"); RETURN_NULL; } const auto index=uint32_t(indexValue); auto value=self->getPoint(index); RETURN_POINT(value); } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(CollisionQueryBuffer, GetNormal)
    METHOD_SIGNATURE("Inspect reusable query results.", [object Vector], 1, ([number uint] index));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,indexValue); if(!std::isfinite(indexValue)||indexValue<0||indexValue>4294967295.0||std::floor(indexValue)!=indexValue) { THROW_RANGE_ERR("Expected unsigned integer hit index"); RETURN_NULL; } const auto index=uint32_t(indexValue); auto value=self->getNormal(index); RETURN_VECTOR(value); } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(CollisionQueryBuffer, GetFraction)
    METHOD_SIGNATURE("Inspect reusable query results.", [number], 1, ([number uint] index));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,indexValue); if(!std::isfinite(indexValue)||indexValue<0||indexValue>4294967295.0||std::floor(indexValue)!=indexValue) { THROW_RANGE_ERR("Expected unsigned integer hit index"); RETURN_NULL; } const auto index=uint32_t(indexValue); auto value=self->getFraction(index); RETURN_NUMBER(value); } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(CollisionQueryBuffer, GetDistance)
    METHOD_SIGNATURE("Inspect reusable query results.", [number], 1, ([number uint] index));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,indexValue); if(!std::isfinite(indexValue)||indexValue<0||indexValue>4294967295.0||std::floor(indexValue)!=indexValue) { THROW_RANGE_ERR("Expected unsigned integer hit index"); RETURN_NULL; } const auto index=uint32_t(indexValue); auto value=self->getDistance(index); RETURN_NUMBER(value); } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(CollisionQueryBuffer, GetInitialOverlap)
    METHOD_SIGNATURE("Inspect reusable query results.", [boolean], 1, ([number uint] index));
    try { REQUIRE_ARG_COUNT(1); REQUIRE_NUMBER_ARG(1,indexValue); if(!std::isfinite(indexValue)||indexValue<0||indexValue>4294967295.0||std::floor(indexValue)!=indexValue) { THROW_RANGE_ERR("Expected unsigned integer hit index"); RETURN_NULL; } const auto index=uint32_t(indexValue); auto value=self->getInitialOverlap(index); RETURN_BOOL(value); } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(CollisionQueryBuffer, GetCollider)
    METHOD_SIGNATURE("Borrow the retained collider for a hit.", [object Collider*], 1, ([number uint] index));
    try { REQUIRE_NUMBER_ARG(1,indexValue); if(!std::isfinite(indexValue)||indexValue<0||indexValue>4294967295.0||std::floor(indexValue)!=indexValue) { THROW_RANGE_ERR("Expected unsigned integer hit index"); RETURN_NULL; } const auto index=uint32_t(indexValue); RETURN_CPP_OBJECT(self->getCollider(index),Collider); } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(CollisionQueryBuffer, Clear)
    METHOD_SIGNATURE("Release previous hits and reset overflow.", undefined, 0, ());
    try {self->clear();NO_RETURN;} catch(const std::exception& e){THROW_ERR(e.what());}
    END
METHOD_IMPL(CollisionQueryBuffer, Configure)
    METHOD_SIGNATURE("Configure selection for a synchronous query.", undefined, 3, ([number uint] layers, [number uint] categories, boolean sensors));
    REQUIRE_UINT32_ARG(1,layers);REQUIRE_UINT32_ARG(2,categories);REQUIRE_BOOL_ARG(3,sensors);
    try {self->configure(layers,categories,sensors);NO_RETURN;} catch(const std::exception& e){THROW_ERR(e.what());}
    END
METHOD_IMPL(CollisionQueryBuffer, SelectLayers)
    METHOD_SIGNATURE("Select an explicit layer list initially empty.", undefined, 0, ());
    try {self->selectLayers();NO_RETURN;} catch(const std::exception& e){THROW_ERR(e.what());}
    END
METHOD_IMPL(CollisionQueryBuffer, AddLayer)
    METHOD_SIGNATURE("Configure query selection.", undefined, 1, ([object SpriteLayer*] layer));
    REQUIRE_CPP_OBJECT_ARG(1,layer,SpriteLayer);try {self->addLayer(layer);NO_RETURN;} catch(const std::exception& e){THROW_ERR(e.what());}
    END
METHOD_IMPL(CollisionQueryBuffer, ExcludeCollider)
    METHOD_SIGNATURE("Configure query selection.", undefined, 1, ([object Collider*] collider));
    REQUIRE_CPP_OBJECT_ARG(1,collider,Collider);try {self->excludeCollider(collider);NO_RETURN;} catch(const std::exception& e){THROW_ERR(e.what());}
    END
METHOD_IMPL(CollisionQueryBuffer, ExcludeBody)
    METHOD_SIGNATURE("Configure query selection.", undefined, 1, ([object PhysicsBody*] body));
    REQUIRE_CPP_OBJECT_ARG(1,body,PhysicsBody);try {self->excludeBody(body);NO_RETURN;} catch(const std::exception& e){THROW_ERR(e.what());}
    END
struct QueryScriptPredicate {
%#ifdef PDG_USING_JAVASCRIPT_CORE
    JSGlobalContextRef context; JSObjectRef function;
    QueryScriptPredicate(JSContextRef ctx,JSObjectRef f):context(JSGlobalContextRetain(JSContextGetGlobalContext(ctx))),function(f){JSValueProtect(context,function);}
    ~QueryScriptPredicate(){JSValueUnprotect(context,function);JSGlobalContextRelease(context);}
%#else
    v8::Isolate* isolate; v8::Global<v8::Context> context; v8::Global<v8::Function> function;
    QueryScriptPredicate(v8::Isolate* i,v8::Local<v8::Function> f):isolate(i),context(i,i->GetCurrentContext()),function(i,f){}
%#endif
    bool invoke(const Collider& collider) {
        auto* c=const_cast<Collider*>(&collider);
%#ifdef PDG_USING_JAVASCRIPT_CORE
        auto ctx=context; JSValueRef error=nullptr;
        JSValueRef argv[]={c->mColliderScriptObj?c->mColliderScriptObj:Collider_newFromCpp(ctx,c)};
        auto result=JSObjectCallAsFunction(ctx,function,nullptr,1,argv,&error);
        if(error)throw std::runtime_error("Query predicate failed");
        if(!JSValueIsBoolean(ctx,result))throw std::runtime_error("Query predicate must return a boolean");
        return JSValueToBoolean(ctx,result);
%#else
        v8::HandleScope handles(isolate);auto ctx=context.Get(isolate);v8::Context::Scope scope(ctx);v8::TryCatch catcher(isolate);
        v8::Local<v8::Value> argv[]={c->mColliderScriptObj.IsEmpty()?ColliderWrap::NewFromCpp(isolate,c):v8::Local<v8::Object>::New(isolate,c->mColliderScriptObj)},result;
        if(!function.Get(isolate)->Call(ctx,v8::Undefined(isolate),1,argv).ToLocal(&result)) {
            v8::String::Utf8Value message(isolate,catcher.Exception());throw std::runtime_error(*message?*message:"Query predicate failed");
        }
        if(!result->IsBoolean())throw std::runtime_error("Query predicate must return a boolean");
        return result->BooleanValue(isolate);
%#endif
    }
};
METHOD_IMPL(CollisionQueryBuffer, SetPredicate)
    METHOD_SIGNATURE("Set a synchronous collider predicate; null clears it.", undefined, 1, (function callback));
    try { REQUIRE_ARG_COUNT(1);if(VALUE_IS_NULL(ARGV[0])){self->setPredicate({});NO_RETURN;}
        REQUIRE_FUNCTION_ARG(1,func);
%#ifdef PDG_USING_JAVASCRIPT_CORE
        auto predicate=std::make_shared<QueryScriptPredicate>(ctx,func);
%#else
        auto predicate=std::make_shared<QueryScriptPredicate>(isolate,func);
%#endif
        self->setPredicate([predicate](const Collider& c){return predicate->invoke(c);});NO_RETURN;
    } catch(const std::exception& e){THROW_ERR(e.what());}
    END

METHOD_IMPL(Scene, ExportAudioSettings)
    METHOD_SIGNATURE("Export portable listener and spatial profile settings; excludes motion and voices.", string, 0, ());
    try {REQUIRE_ARG_COUNT(0);const auto json=self->exportAudioSettings();RETURN_STRING(json.c_str());}catch(const std::exception& error){THROW_ERR(error.what());}
END
METHOD_IMPL(Scene, ImportAudioSettings)
    METHOD_SIGNATURE("Atomically restore a versioned listener and spatial profile definition.", [this], 1, (string json));
    try {REQUIRE_STRING_ARG(1,json);self->importAudioSettings(json);RETURN_THIS;}catch(const std::exception& error){THROW_ERR(error.what());}
END
METHOD_IMPL(Scene, ResetAudioMotionHistory)
    METHOD_SIGNATURE("Reset listener Doppler history after a teleport; ordinary listener edits are sampled as motion.", [this], 0, ());
    try { REQUIRE_ARG_COUNT(0); self->resetAudioMotionHistory(); RETURN_THIS; } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END
METHOD_IMPL(Scene, SetAudioListener)
    METHOD_SIGNATURE("Configure scene audio in map coordinates and meters.", [this], 1, ([object Point const&] point));
    try { REQUIRE_ARG_MIN_COUNT(1); REQUIRE_POINT_ARG(1,point); self->setAudioListener(point); RETURN_THIS; } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END

METHOD_IMPL(Scene, SetAudioStereoListeners)
    METHOD_SIGNATURE("Configure scene audio in map coordinates and meters.", [this], 2, ([object Point const&] left, [object Point const&] right));
    try { REQUIRE_ARG_MIN_COUNT(2); REQUIRE_POINT_ARG(1,left); REQUIRE_POINT_ARG(2,right); self->setAudioStereoListeners(left,right); RETURN_THIS; } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END

METHOD_IMPL(Scene, SetAudioScale)
    METHOD_SIGNATURE("Configure scene audio in map coordinates and meters.", [this], 1, (number unitsPerMeter));
    try { REQUIRE_ARG_MIN_COUNT(1); REQUIRE_NUMBER_ARG(1,unitsPerMeter); self->setAudioScale(unitsPerMeter); RETURN_THIS; } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END

METHOD_IMPL(Scene, SetAudioOrientation)
    METHOD_SIGNATURE("Configure scene audio in map coordinates and meters.", [this], 1, (number radians));
    try { REQUIRE_ARG_MIN_COUNT(1); REQUIRE_NUMBER_ARG(1,radians); self->setAudioOrientation(radians); RETURN_THIS; } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END

METHOD_IMPL(Scene, SetAudioDistances)
    METHOD_SIGNATURE("Configure scene audio in map coordinates and meters.", [this], 2, (number referenceMeters, number maximumMeters, number panMeters = 0));
    try { REQUIRE_ARG_MIN_COUNT(2); REQUIRE_NUMBER_ARG(1,referenceMeters); REQUIRE_NUMBER_ARG(2,maximumMeters); OPTIONAL_NUMBER_ARG(3,panMeters,0); self->setAudioDistances(referenceMeters,maximumMeters,panMeters); RETURN_THIS; } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END

METHOD_IMPL(Scene, SetAudioDoppler)
    METHOD_SIGNATURE("Configure scene audio in map coordinates and meters.", [this], 0, (number strength = 1, number speedMetersPerSecond = 343, number maximumRatio = 2, number smoothingSeconds = 0.02));
    try { REQUIRE_ARG_MIN_COUNT(0); OPTIONAL_NUMBER_ARG(1,strength,1); OPTIONAL_NUMBER_ARG(2,speedMetersPerSecond,343); OPTIONAL_NUMBER_ARG(3,maximumRatio,2); OPTIONAL_NUMBER_ARG(4,smoothingSeconds,0.02); self->setAudioDoppler(strength,speedMetersPerSecond,maximumRatio,smoothingSeconds); RETURN_THIS; } catch(const std::exception& e) { THROW_ERR(e.what()); }
    END

%#ifdef PDG_USING_JAVASCRIPT_CORE
static void LayerGroup_finalize(JSObjectRef object){auto* g=static_cast<LayerGroup*>(JSObjectGetPrivate(object));if(g){g->mLayerGroupScriptObj=nullptr;g->release();}JSObjectSetPrivate(object,nullptr);}
%#define GROUP_SAVE(cppObj,obj) cppObj->mLayerGroupScriptObj=obj
%#else
%#define GROUP_SAVE(cppObj,obj) cppObj->mLayerGroupScriptObj.Reset(isolate,obj);cppObj->mLayerGroupScriptObj.SetWeak()
%#endif
WRAPPER_INITIALIZER_IMPL_REFCOUNTED_CUSTOM(LayerGroup, GROUP_SAVE(cppObj,obj);cppObj->addRef())
EXPORT_FINALIZED_CLASS_SYMBOLS("LayerGroup", LayerGroup, LayerGroup_finalize, , ,
    HAS_METHOD(LayerGroup,"setCamera",SetCamera)
    HAS_METHOD(LayerGroup,"getCamera",GetCamera)
    HAS_METHOD(LayerGroup,"setInputEnabled",SetInputEnabled)
    HAS_METHOD(LayerGroup,"isInputEnabled",IsInputEnabled)
    HAS_METHOD(LayerGroup,"setCoverageEnabled",SetCoverageEnabled)
    HAS_METHOD(LayerGroup,"moveLayer",MoveLayer)
    HAS_METHOD(LayerGroup,"addLayer",AddLayer)
    HAS_METHOD(LayerGroup,"removeLayer",RemoveLayer)
    HAS_METHOD(LayerGroup,"disposeLayer",DisposeLayer)
    HAS_METHOD(LayerGroup,"dispose",Dispose)
    HAS_METHOD(LayerGroup,"getLayerCount",GetLayerCount)
    HAS_METHOD(LayerGroup,"getLayer",GetLayer)
    HAS_METHOD(LayerGroup,"hide",Hide)
    HAS_METHOD(LayerGroup,"show",Show)
    HAS_METHOD(LayerGroup,"isHidden",IsHidden)
);
END
%#ifdef PDG_USING_JAVASCRIPT_CORE
LayerGroup* New_LayerGroup(SCRIPT_ARGS){return new LayerGroup();}
%#else
LayerGroupWrap::LayerGroupWrap(SCRIPT_ARGS):cppPtr_(New_LayerGroup(args)){}
LayerGroupWrap::~LayerGroupWrap(){if(cppPtr_){cppPtr_->mLayerGroupScriptObj.Reset();cppPtr_->release();}}
LayerGroup* New_LayerGroup(SCRIPT_ARGS){if(s_LayerGroup_InNewFromCpp)return nullptr;auto* isolate=args.GetIsolate();auto* cppObj=new LayerGroup();cppObj->addRef();GROUP_SAVE(cppObj,args.This());return cppObj;}
%#endif
%#undef GROUP_SAVE
METHOD_IMPL(LayerGroup,SetCamera)
    METHOD_SIGNATURE("Configure shared group camera, input or coverage.", undefined, 1, ([object Camera*] camera = null));
    try{if(!ARGC||VALUE_IS_NULL(ARGV[0])||VALUE_IS_UNDEFINED(ARGV[0])){self->setCamera(nullptr);NO_RETURN;}else{REQUIRE_CPP_OBJECT_ARG(1,camera,Camera);self->setCamera(camera);NO_RETURN;}}catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(LayerGroup,GetCamera)
    METHOD_SIGNATURE("Configure shared group camera, input or coverage.", [object Camera*], 0, ());
    try{auto* camera=self->getCamera();RETURN_CPP_OBJECT(camera,Camera);}catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(LayerGroup,SetInputEnabled)
    METHOD_SIGNATURE("Configure shared group camera, input or coverage.", undefined, 1, (boolean enabled));
    try{REQUIRE_BOOL_ARG(1,enabled);self->setInputEnabled(enabled);NO_RETURN;}catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(LayerGroup,IsInputEnabled)
    METHOD_SIGNATURE("Configure shared group camera, input or coverage.", boolean, 0, ());
    try{RETURN_BOOL(self->isInputEnabled());}catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(LayerGroup,SetCoverageEnabled)
    METHOD_SIGNATURE("Configure shared group camera, input or coverage.", undefined, 1, (boolean enabled));
    try{REQUIRE_BOOL_ARG(1,enabled);self->setCoverageEnabled(enabled);NO_RETURN;}catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(LayerGroup,MoveLayer)
    METHOD_SIGNATURE("Reorder a child without changing scene or physics ownership.", undefined, 2, ([object SpriteLayer*] layer, [number uint] index));
    try{REQUIRE_CPP_OBJECT_ARG(1,layer,SpriteLayer);REQUIRE_UINT32_ARG(2,index);self->moveLayer(layer,index);NO_RETURN;}catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(LayerGroup,AddLayer)
    METHOD_SIGNATURE("Change group child ownership.", undefined, 1, ([object SpriteLayer*] layer));
    try { REQUIRE_CPP_OBJECT_ARG(1,layer,SpriteLayer);self->addLayer(layer);NO_RETURN; }catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(LayerGroup,RemoveLayer)
    METHOD_SIGNATURE("Change group child ownership.", undefined, 1, ([object SpriteLayer*] layer));
    try { REQUIRE_CPP_OBJECT_ARG(1,layer,SpriteLayer);self->removeLayer(layer);NO_RETURN; }catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(LayerGroup,DisposeLayer)
    METHOD_SIGNATURE("Change group child ownership.", undefined, 1, ([object SpriteLayer*] layer));
    try { REQUIRE_CPP_OBJECT_ARG(1,layer,SpriteLayer);self->disposeLayer(layer);NO_RETURN; }catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(LayerGroup,Dispose)
    METHOD_SIGNATURE("Group lifetime or visibility operation.", undefined, 0, ());
    try{self->dispose();NO_RETURN;}catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(LayerGroup,Hide)
    METHOD_SIGNATURE("Group lifetime or visibility operation.", undefined, 0, ());
    try{self->hide();NO_RETURN;}catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(LayerGroup,Show)
    METHOD_SIGNATURE("Group lifetime or visibility operation.", undefined, 0, ());
    try{self->show();NO_RETURN;}catch(const std::exception& e){THROW_ERR(e.what());}
END
METHOD_IMPL(LayerGroup,GetLayerCount)
    METHOD_SIGNATURE("Number of group children.", number int, 0, ());
    RETURN_INTEGER(self->getLayerCount());
END
METHOD_IMPL(LayerGroup,GetLayer)
    METHOD_SIGNATURE("Borrow a child by group order.", [object SpriteLayer*], 1, ([number int] index));
    REQUIRE_INT32_ARG(1,index);auto* layer=self->getLayer(index);RETURN_CPP_OBJECT(layer,SpriteLayer);
END
METHOD_IMPL(LayerGroup,IsHidden)
    METHOD_SIGNATURE("Inspect group visibility gate.", boolean, 0, ());
    RETURN_BOOL(self->isHidden());
END

}
// @pdg-member {"name":"Scene.Scene","type":"constructor","native":true,"brief":"Create an independently advancing scene with its own camera and physics world.","returns":"object Scene","params":[]}
// @pdg-class {"name":"Scene","native_binding":{"ownership":"retained","browser":{"generate":true,"constructors":[{"types":[],"public":true}],"defaults":{"exceptions":"javascript","arguments":"idl"}}}}

// @pdg-member {"name":"CollisionQueryBuffer.CollisionQueryBuffer","type":"constructor","native":true,"brief":"Reserve retained collision query result slots.","returns":"object CollisionQueryBuffer","params":[{"name":"capacity","type":"number uint","optional":true,"default_value":"16"}]}
// @pdg-class {"name":"CollisionQueryBuffer","native_binding":{"ownership":"retained","browser":{"generate":true,"constructors":[{"types":["uint32_t"],"public":true}],"defaults":{"exceptions":"javascript","arguments":"idl"}}},"internal":true}
// @pdg-member {"name":"CollisionQueryBuffer.setPredicate","native_binding":{"adapter":"CollisionQueryBuffer.setPredicate","browser":{"generate":true}}}
// @pdg-member {"name":"CollisionQueryBuffer.getCollider","native_binding":{"adapter":"CollisionQueryBuffer.getCollider","browser":{"generate":true}}}

// @pdg-member {"name":"Scene._raycast","native_binding":{"symbol":"pdg::Scene::raycast","signature":"uint32_t(const pdg::Point&, const pdg::Point&, pdg::CollisionQueryBuffer&)"},"type":"function","native":true,"brief":"Native query entry point used by the options wrapper.","returns":"number uint","params":[{"name":"arg0","type":"object Point"},{"name":"arg1","type":"object Point"},{"name":"arg2","type":"object CollisionQueryBuffer"}],"internal":true}

// @pdg-member {"name":"Scene._sweepCircle","native_binding":{"symbol":"pdg::Scene::sweepCircle","signature":"uint32_t(const pdg::Point&, double, const pdg::Vector&, pdg::CollisionQueryBuffer&)"},"type":"function","native":true,"brief":"Native query entry point used by the options wrapper.","returns":"number uint","params":[{"name":"arg0","type":"object Point"},{"name":"arg1","type":"number"},{"name":"arg2","type":"object Vector"},{"name":"arg3","type":"object CollisionQueryBuffer"}],"internal":true}

// @pdg-member {"name":"Scene._overlapPoint","native_binding":{"symbol":"pdg::Scene::overlapPoint","signature":"uint32_t(const pdg::Point&, pdg::CollisionQueryBuffer&)"},"type":"function","native":true,"brief":"Native query entry point used by the options wrapper.","returns":"number uint","params":[{"name":"arg0","type":"object Point"},{"name":"arg1","type":"object CollisionQueryBuffer"}],"internal":true}

// @pdg-member {"name":"Scene._overlapCircle","native_binding":{"symbol":"pdg::Scene::overlapCircle","signature":"uint32_t(const pdg::Point&, double, pdg::CollisionQueryBuffer&)"},"type":"function","native":true,"brief":"Native query entry point used by the options wrapper.","returns":"number uint","params":[{"name":"arg0","type":"object Point"},{"name":"arg1","type":"number"},{"name":"arg2","type":"object CollisionQueryBuffer"}],"internal":true}

// @pdg-member {"name":"Scene._overlapBox","native_binding":{"symbol":"pdg::Scene::overlapBox","signature":"uint32_t(const pdg::RotatedRect&, pdg::CollisionQueryBuffer&)"},"type":"function","native":true,"brief":"Native query entry point used by the options wrapper.","returns":"number uint","params":[{"name":"arg0","type":"object RotatedRect"},{"name":"arg1","type":"object CollisionQueryBuffer"}],"internal":true}

// @pdg-member {"name":"Scene._overlapCapsule","native_binding":{"symbol":"pdg::Scene::overlapCapsule","signature":"uint32_t(const pdg::Point&, const pdg::Point&, double, pdg::CollisionQueryBuffer&)"},"type":"function","native":true,"brief":"Native query entry point used by the options wrapper.","returns":"number uint","params":[{"name":"arg0","type":"object Point"},{"name":"arg1","type":"object Point"},{"name":"arg2","type":"number"},{"name":"arg3","type":"object CollisionQueryBuffer"}],"internal":true}

// @pdg-member {"name":"Scene._nearestPoint","native_binding":{"symbol":"pdg::Scene::queryNearestPoint","signature":"uint32_t(const pdg::Point&, double, pdg::CollisionQueryBuffer&)"},"type":"function","native":true,"brief":"Native query entry point used by the options wrapper.","returns":"number uint","params":[{"name":"arg0","type":"object Point"},{"name":"arg1","type":"number"},{"name":"arg2","type":"object CollisionQueryBuffer"}],"internal":true}

// @pdg-member {"name":"LayerGroup.LayerGroup","type":"constructor","native":true,"brief":"Create a detached ordered layer group.","returns":"object LayerGroup","params":[]}

// @pdg-contract {"name":"LayerGroup.getCamera","value":{"returns":{"type":"object Camera","nullable":true}}}

// @pdg-contract {"name":"LayerGroup.getLayer","value":{"returns":{"type":"object SpriteLayer","nullable":true}}}

// @pdg-contract {"name":"Scene.getLayerGroup","value":{"returns":{"type":"object LayerGroup","nullable":true}}}

// @pdg-contract {"name":"Scene.getLayerEntry","value":{"returns":{"type":"object SpriteLayer","nullable":true}}}

// @pdg-contract {"name":"LayerGroup.setCamera","value":{"params":{"camera":{"type":"object Camera","nullable":true}}}}

// @pdg-class {"name":"LayerGroup","native_binding":{"ownership":"retained","browser":{"generate":true,"base":null,"support_bindings":[{"name":"_getNativeIdentity","symbol":"pdg::browserLayerGroupIdentity"}],"constructors":[{"types":[],"public":true}],"defaults":{"exceptions":"javascript","arguments":"idl"}}}}
// @pdg-member {"name":"Scene.removeLayerGroup","native_binding":{"adapter":"Scene.removeLayerGroup","browser":{"generate":true}}}

// @pdg-member {"name":"Scene.addAnimated","native_binding":{"return_policy":"reference"}}
// @pdg-member {"name":"Scene.removeAnimated","native_binding":{"return_policy":"reference"}}
