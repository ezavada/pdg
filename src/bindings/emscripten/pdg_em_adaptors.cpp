// this C++ file contains all the code that adapts between the JavaScript and C++ classes, which
// do not always have identical method signatures

#include "pdg_em_adaptors.h"
#include "../common/animation/particle_trail_options.h"
#include "pdg-lib.h"

#ifndef PDG_NO_GUI
#include "glfw/internals-glfw.h"
#include "image-opengl.h"
#endif

#include <emscripten.h>

#include <algorithm>
#include <array>
#include <stdexcept>
#include <memory>
#include <unordered_map>
#include <vector>

namespace pdg {

namespace {

// JS storage and Wasm storage are distinct. Copy Uint8Array bytes into Wasm;
// an existing MemBlock can be borrowed for this synchronous call.
struct ScriptBytes {
    std::vector<uint8> storage;
    const uint8* data = nullptr;
    size_t size = 0;
    explicit ScriptBytes(const emscripten::val& value) {
        if (value.instanceof(emscripten::val::global("Uint8Array"))) {
            auto buffer = value["buffer"];
            auto shared = emscripten::val::global("SharedArrayBuffer");
            if (!shared.isUndefined() && buffer.instanceof(shared))
                throw std::invalid_argument("shared byte arrays are not supported");
            // Also rejects detached buffers, including zero-length views.
            auto view = emscripten::val::global("Uint8Array").new_(buffer, value["byteOffset"], value["byteLength"]);
            size = view["byteLength"].as<size_t>();
            storage.resize(size);
            if (size) emscripten::val(emscripten::typed_memory_view(size, storage.data())).call<void>("set", view);
            data = storage.data();
        } else {
            auto* block = value.as<MemBlock*>(emscripten::allow_raw_pointers());
            if (!block) throw std::invalid_argument("expected Uint8Array or MemBlock");
            data = reinterpret_cast<const uint8*>(block->ptr);
            size = block->bytes;
        }
    }
};

emscripten::val pointToVal(const Point& point) {
    emscripten::val result = emscripten::val::object();
    result.set("x", point.x);
    result.set("y", point.y);
    return result;
}

void setModifierKeys(emscripten::val& event, const ModifierKeyInfo& info) {
    event.set("shift", info.shift);
    event.set("ctrl", info.ctrl);
    event.set("alt", info.alt);
    event.set("meta", info.meta);
}

void setMouseInfo(emscripten::val& event, const MouseInfo& info) {
    setModifierKeys(event, info);
    event.set("mousePos", pointToVal(info.mousePos));
    event.set("port",info.port?emscripten::val(info.port,emscripten::allow_raw_pointers()):emscripten::val::null());
    event.set("camera", info.camera?emscripten::val(browserRetain(info.camera)):emscripten::val::null());
    event.set("cameraPos", pointToVal(info.cameraPos));
    event.set("leftButton", info.leftButton);
    event.set("rightButton", info.rightButton);
    event.set("buttonNumber", info.buttonNumber);
    event.set("deviceKind", info.deviceKind);
    event.set("contactId", static_cast<double>(info.contactId));
    event.set("cancelled", info.cancelled);
    event.set("lastClickPos", pointToVal(info.lastClickPos));
    event.set("lastClickElapsed", static_cast<double>(info.lastClickElapsed));
}

}  // namespace

class EmscriptenEventBridge : public IEventHandler {
public:
    explicit EmscriptenEventBridge(const emscripten::val& jsEmitter)
        : mJsEmitter(jsEmitter), mRefs(0) {}

    void addRef() const noexcept override { ++mRefs; }
    void release() const noexcept override {
        if (--mRefs == 0) delete this;
    }

    bool handleEvent(EventEmitter*, long eventType, void* eventData) noexcept override {
        try {
            emscripten::val event = emscripten::val::object();
            event.set("emitter", mJsEmitter);
            if (eventData && eventType == eventType_Shutdown) {
                const ShutdownInfo* info = static_cast<const ShutdownInfo*>(eventData);
                event.set("exitReason", info->exitReason);
                event.set("exitCode", info->exitCode);
            } else if (eventData && eventType == eventType_Timer) {
                const TimerInfo* info = static_cast<const TimerInfo*>(eventData);
                if (info->id <= 0) return false;
                event.set("id", info->id);
                event.set("millisec", static_cast<double>(info->millisec));
                event.set("msElapsed", static_cast<double>(info->msElapsed));
            } else if (eventData &&
                       (eventType == eventType_KeyDown || eventType == eventType_KeyUp)) {
                event.set("keyCode", static_cast<const KeyInfo*>(eventData)->keyCode);
                event.set("physicalCode", std::string(static_cast<const KeyInfo*>(eventData)->physicalCode ? static_cast<const KeyInfo*>(eventData)->physicalCode : ""));
                event.set("displayLabel", std::string(static_cast<const KeyInfo*>(eventData)->displayLabel ? static_cast<const KeyInfo*>(eventData)->displayLabel : ""));
                event.set("modifiers", static_cast<const KeyInfo*>(eventData)->modifiers);
            } else if (eventData && eventType == eventType_KeyPress) {
                const KeyPressInfo* info = static_cast<const KeyPressInfo*>(eventData);
                setModifierKeys(event, *info);
                event.set("unicode", static_cast<int>(info->unicode));
                event.set("isRepeating", info->isRepeating);
            } else if (eventData &&
                       (eventType == eventType_MouseDown || eventType == eventType_MouseUp ||
                        eventType == eventType_MouseMove)) {
                setMouseInfo(event, *static_cast<const MouseInfo*>(eventData));
            } else if (eventData &&
                       (eventType == eventType_MouseEnter || eventType == eventType_MouseLeave)) {
                const MouseTrackingInfo* info =
                    static_cast<const MouseTrackingInfo*>(eventData);
                setMouseInfo(event, *info);
                event.set("entering", info->entering);
                event.set("trackingRef", info->trackingRef);
            } else if (eventData && eventType == eventType_SpriteTouch) {
                const auto* info=static_cast<const SpriteTouchInfo*>(eventData);
                setMouseInfo(event,*info);
                event.set("touchType",info->touchType);
                event.set("touchedSpriteIdentity",reinterpret_cast<uintptr_t>(info->touchedSprite));
                event.set("inLayerIdentity",reinterpret_cast<uintptr_t>(info->inLayer));
                event.set("layerPos",pointToVal(info->layerPos));
            } else if (eventData && eventType == eventType_ScrollWheel) {
                const ScrollWheelInfo* info = static_cast<const ScrollWheelInfo*>(eventData);
                setModifierKeys(event, *info);
                event.set("horizDelta", info->horizDelta);
                event.set("vertDelta", info->vertDelta);
            } else if (eventData && eventType == eventType_PortResized) {
                const PortResizeInfo* info = static_cast<const PortResizeInfo*>(eventData);
                event.set("portIdentity", reinterpret_cast<uintptr_t>(info->port));
                event.set("screenPos", info->screenPos);
                event.set("oldScreenPos", info->oldScreenPos);
                event.set("oldWidth", info->oldWidth);
                event.set("oldHeight", info->oldHeight);
            } else if (eventData && eventType == eventType_SpriteLayer) {
                const SpriteLayerInfo* info = static_cast<const SpriteLayerInfo*>(eventData);
                event.set("action", info->action);
                event.set("actingLayer", mJsEmitter);
                event.set("millisec", static_cast<double>(info->millisec));
            } else if (eventData && eventType == eventType_ZoomComplete) {
                const auto* info = static_cast<const CameraZoomInfo*>(eventData);
                event.set("camera", mJsEmitter);
                event.set("zoom", info->zoom);
            } else if (eventData && eventType == eventType_ColliderContact) {
                const auto* info = static_cast<const ColliderContact*>(eventData);
                auto handle=[](Collider* c) { c->addRef(); return std::shared_ptr<Collider>(c,[](Collider* p){p->release();}); };
                const auto canonical=emscripten::val::global("pdg")["_canonicalPhysicsOwner"];
                event.set("collider",canonical(emscripten::val(handle(info->collider))));
                event.set("other",canonical(emscripten::val(handle(info->other))));
                event.set("shape",info->shape);event.set("otherShape",info->otherShape);event.set("phase",info->phase);
                event.set("point",pointToVal(info->point));event.set("normal",pointToVal(Point(info->normal.x,info->normal.y)));
                event.set("impulse",pointToVal(Point(info->impulse.x,info->impulse.y)));
                event.set("penetration",info->penetration);event.set("sensor",info->sensor);
            } else if (eventData && eventType == eventType_ParticleBreak) {
                const auto* info = static_cast<const PhysicsBodyBreakInfo*>(eventData);
                const auto canonical=emscripten::val::global("pdg")["_canonicalPhysicsOwner"];
                auto handle=[&](PhysicsBody* value) {
                    if (!value) return emscripten::val::null();
                    value->addRef();
                    return canonical(emscripten::val(std::shared_ptr<PhysicsBody>(value,[](PhysicsBody* p){p->release();})));
                };
                event.set("body",handle(info->body)); event.set("referenceBody",handle(info->referenceBody));
                event.set("angularSpeed",info->angularSpeed); event.set("breakAngularSpeed",info->breakAngularSpeed);
            } else if (eventData && eventType == eventType_SpriteBreak) {
                const auto* info = static_cast<const SpriteJointBreakInfo*>(eventData);
                const auto canonical=emscripten::val::global("pdg")["_canonicalPhysicsOwner"];
                auto handle=[&](auto* value) {
                    using T = std::remove_pointer_t<decltype(value)>;
                    if (!value) return emscripten::val::null();
                    value->addRef();
                    return canonical(emscripten::val(std::shared_ptr<T>(value,[](T* p){p->release();})));
                };
                event.set("action",info->action); event.set("reason",info->reason);
                event.set("actingSprite",handle(info->actingSprite));
                event.set("inLayerIdentity",reinterpret_cast<uintptr_t>(info->inLayer));
                event.set("targetSprite",emscripten::val::null()); event.set("joint",emscripten::val::null());
                event.set("body",handle(info->body)); event.set("part",handle(info->part));
                event.set("referenceBody",handle(info->referenceBody));
                event.set("angularSpeed",info->angularSpeed); event.set("breakAngularSpeed",info->breakAngularSpeed);
                event.set("impulse",info->impulse); event.set("force",info->force); event.set("breakForce",info->breakForce);
            } else if (eventData && eventType == eventType_SpriteCollide) {
                const SpriteCollideInfo* info = static_cast<const SpriteCollideInfo*>(eventData);
                event.set("action", info->action);
                event.set("actingSprite", mJsEmitter);
                event.set("inLayerIdentity", reinterpret_cast<uintptr_t>(info->inLayer));
                event.set("targetSpriteIdentity", reinterpret_cast<uintptr_t>(info->targetSprite));
                event.set("normal", pointToVal(Point(info->normal.x, info->normal.y)));
                event.set("impulse", pointToVal(Point(info->impulse.x, info->impulse.y)));
                event.set("force", info->force);
                event.set("kineticEnergy", info->kineticEnergy);
#ifdef PDG_SPRITER_SUPPORT
                event.set("isFirstContact", info->isFirstContact);
                event.set("collisionName", info->collisionName
                    ? emscripten::val(info->collisionName) : emscripten::val::null());
                event.set("withCollisionName", info->withCollisionName
                    ? emscripten::val(info->withCollisionName) : emscripten::val::null());
            } else if (eventData && eventType == eventType_SpriteTriggerEvent) {
                const auto* info=static_cast<const SpriteTriggerEventInfo*>(eventData);
                event.set("triggerName",std::string(info->triggerName));event.set("clipName",std::string(info->clipName));event.set("entityName",std::string(info->entityName));
                event.set("timeSeconds",info->timeSeconds);event.set("offsetSeconds",info->offsetSeconds);
                event.set("actingSprite",mJsEmitter);event.set("inLayerIdentity",reinterpret_cast<uintptr_t>(info->inLayer));event.set("id",info->id);
#endif
            } else if (eventData && eventType == eventType_SpriteAnimate) {
                const SpriteAnimateInfo* info = static_cast<const SpriteAnimateInfo*>(eventData);
                event.set("action", info->action);
                event.set("actingSprite", mJsEmitter);
                event.set("inLayerIdentity",reinterpret_cast<uintptr_t>(info->inLayer));
                event.set("id", info->id);
                if(info->action==Sprite::action_IKTargetReached || info->action==Sprite::action_IKTargetObstructed){
                    const auto* ik=static_cast<const SpriteIKTargetInfo*>(info);
                    event.set("partId",ik->partId);
                    event.set("targetX",ik->targetX);
                    event.set("targetY",ik->targetY);
                    event.set("positionError",ik->positionError);
                    event.set("reason",ik->reason);
                }
                if(info->action==Sprite::action_RigPhysicsRecoveryComplete) {
                    const auto* recovery=static_cast<const SpriteRigPhysicsRecoveryInfo*>(info);
                    event.set("bone",recovery->bone);
                    event.set("wholeRig",recovery->wholeRig);
                    event.set("includeDescendants",recovery->includeDescendants);
                    event.set("mode",recovery->mode);
                    event.set("bodyCount",recovery->bodyCount);
                    event.set("disabled",recovery->disabled);
                }
            } else if (eventData && eventType == eventType_SoundEvent) {
                const SoundEventInfo* info = static_cast<const SoundEventInfo*>(eventData);
                event.set("eventCode", info->eventCode);
                event.set("sound", mJsEmitter);
            } else if (eventData && eventType == eventType_PortDraw) {
                const PortDrawInfo* info = static_cast<const PortDrawInfo*>(eventData);
                event.set("portIdentity", reinterpret_cast<uintptr_t>(info->port));
                event.set("frameNum", info->frameNum);
            }
            return mJsEmitter.call<bool>("__dispatchNativeEvent", eventType, event);
        } catch (...) {
            return false;
        }
    }

private:
    emscripten::val mJsEmitter;
    mutable int mRefs;
};

void emscriptenEventEmitterAddBridge(EventEmitter& emitter, long eventType,
                                     const emscripten::val& jsEmitter) {
    emitter.addHandler(new EmscriptenEventBridge(jsEmitter), eventType);
}

void emscriptenSpriteAddEventBridge(Sprite& emitter, long eventType,
                                    const emscripten::val& jsEmitter) {
    emitter.addHandler(new EmscriptenEventBridge(jsEmitter), eventType);
}

void emscriptenSpriteLayerAddEventBridge(SpriteLayer& emitter, long eventType,
                                         const emscripten::val& jsEmitter) {
    emitter.addHandler(new EmscriptenEventBridge(jsEmitter), eventType);
}

void emscriptenEventManagerAddEventBridge(EventManager& emitter, long eventType,
                                          const emscripten::val& jsEmitter) {
    emitter.addHandler(new EmscriptenEventBridge(jsEmitter), eventType);
}

SpriteLayer* emscriptenCreateSpriteLayer() {
#ifndef PDG_NO_GUI
    return createSpriteLayer(nullptr);
#else
    return createSpriteLayer();
#endif
}

TileLayer* emscriptenCreateTileLayer() {
#ifndef PDG_NO_GUI
    return createTileLayer(nullptr);
#else
    return createTileLayer();
#endif
}

SpriteLayer* emscriptenCreateSpriteLayerForPort(Port* port) {
#ifndef PDG_NO_GUI
    return createSpriteLayer(port);
#else
    return emscriptenCreateSpriteLayer();
#endif
}

TileLayer* emscriptenCreateTileLayerForPort(Port* port) {
#ifndef PDG_NO_GUI
    return createTileLayer(port);
#else
    return emscriptenCreateTileLayer();
#endif
}

#ifndef PDG_NO_GUI
emscripten::val emscriptenGraphicsGetCurrentScreenMode(GraphicsManager& manager, int screenNum) {
    Rect maxWindowRect;
    GraphicsManager::ScreenMode mode = manager.getCurrentScreenMode(screenNum, &maxWindowRect);
    emscripten::val result = emscripten::val::object();
    result.set("width", mode.width);
    result.set("height", mode.height);
    result.set("depth", mode.bpp);
    emscripten::val maxRect = emscripten::val::object();
    maxRect.set("left", maxWindowRect.left);
    maxRect.set("top", maxWindowRect.top);
    maxRect.set("right", maxWindowRect.right);
    maxRect.set("bottom", maxWindowRect.bottom);
    result.set("maxWindowRect", maxRect);
    return result;
}

emscripten::val emscriptenGraphicsGetNthSupportedScreenMode(GraphicsManager& manager, int n,
                                                            int screenNum) {
    GraphicsManager::ScreenMode mode = manager.getNthSupportedScreenMode(n, screenNum);
    emscripten::val result = emscripten::val::object();
    result.set("width", mode.width);
    result.set("height", mode.height);
    result.set("depth", mode.bpp);
    return result;
}

Port* emscriptenGraphicsCreateWindowPort(GraphicsManager& manager, const Rect& rect,
                                         const std::string& name, int bpp) {
    return manager.createWindowPort(rect, name.empty() ? nullptr : name.c_str(), bpp);
}

Port* emscriptenCreatePort(long width, long height) {
    return GraphicsManager::getSingletonInstance()->createWindowPort(
        Rect(0, 0, width, height), "PDG Emscripten Port", 0);
}

uintptr_t emscriptenPortGetIdentity(Port& port) {
    return reinterpret_cast<uintptr_t>(&port);
}

Font* emscriptenGraphicsCreateFont(GraphicsManager& manager, const std::string& name,
                                   float scalingFactor) {
    return manager.createFont(name.c_str(), scalingFactor);
}

static bool emscriptenReadDestinationRect(const emscripten::val& destination, Rect& rect) {
    const auto right = destination["right"];
    if (right.isUndefined()) return false;
    const auto bottom = destination["bottom"];
    if (bottom.isUndefined()) return false;
    // Retain value-object validation while reusing the dispatch reads.
    const auto readRequiredEdge = [](const emscripten::val& value) {
        if (value.isUndefined()) {
            emscripten::val::global("TypeError").new_(
                std::string("Rect requires left and top fields")).throw_();
        }
        return value.as<PDG_BASE_COORD_TYPE>();
    };
    const auto leftNumber = readRequiredEdge(destination["left"]);
    const auto topNumber = readRequiredEdge(destination["top"]);
    const auto rightNumber = right.as<PDG_BASE_COORD_TYPE>();
    const auto bottomNumber = bottom.as<PDG_BASE_COORD_TYPE>();
    rect = Rect(leftNumber, topNumber, rightNumber, bottomNumber);
    return true;
}

void emscriptenPortDrawImage(Port& port, Image* image, const emscripten::val& destination,
                             const Attributes& attributes) {
    const auto points = destination["points"];
    Rect rect;
    if (!points.isUndefined()) {
        const auto vertices = points.as<std::array<Point, 4>>();
        port.drawImage(image, Quad(vertices[0], vertices[1], vertices[2], vertices[3]), attributes);
    } else if (emscriptenReadDestinationRect(destination, rect)) {
        port.drawImage(image, rect, attributes);
    } else {
        port.drawImage(image, destination.as<Point>(), attributes);
    }
}

void emscriptenPortDrawDrawing(Port& port, const Drawing& drawing,
                               const emscripten::val& destination, const Attributes& attributes) {
    Rect rect;
    if (emscriptenReadDestinationRect(destination, rect)) {
        port.drawDrawing(drawing, rect, attributes);
    } else {
        port.drawDrawing(drawing, destination.as<Point>(), attributes);
    }
}

void emscriptenPortDrawText(Port& port, const std::string& text,
                            const emscripten::val& destination, const Attributes& attributes) {
    Rect rect;
    if (emscriptenReadDestinationRect(destination, rect)) {
        port.drawText(text.c_str(), rect, attributes);
    } else {
        port.drawText(text.c_str(), destination.as<Point>(), attributes);
    }
}

int emscriptenPortGetTextWidth(Port& port, const std::string& text, int size, uint32 style, int len) {
    return port.getTextWidth(text.c_str(), size, style, len);
}

int emscriptenPortStartTrackingMouse(Port& port, const Rect& rect) {
    return port.startTrackingMouse(rect, nullptr);
}



std::string emscriptenFontGetName(Font& font) {
    return font.getFontName();
}

float emscriptenFontGetHeight(Font& font, int size, int style) {
    return font.getFontHeight(size, static_cast<uint32>(style));
}

float emscriptenFontGetLeading(Font& font, int size, int style) {
    return font.getFontLeading(size, static_cast<uint32>(style));
}

float emscriptenFontGetCapHeight(Font& font, int size, int style) {
    return font.getFontCapHeight(size, static_cast<uint32>(style));
}

float emscriptenFontGetAscent(Font& font, int size, int style) {
    return font.getFontAscent(size, static_cast<uint32>(style));
}

float emscriptenFontGetDescent(Font& font, int size, int style) {
    return font.getFontDescent(size, static_cast<uint32>(style));
}







namespace {
using ScriptValue = emscripten::val;
ScriptValue poseTransformValue(const AnimationTransform& transform) {
    auto result = ScriptValue::object();
    result.set("x", transform.x); result.set("y", transform.y);
    result.set("rotation", transform.rotation);
    result.set("scaleX", transform.scaleX); result.set("scaleY", transform.scaleY);
    result.set("alpha", transform.alpha);
    return result;
}
ScriptValue poseNamesValue(const std::vector<std::string>& names) {
    auto result = ScriptValue::array();
    for (size_t i = 0; i < names.size(); ++i) result.set(i, names[i]);
    return result;
}
ScriptValue poseSnapshotValue(const AnimationPose& pose) {
    auto result = ScriptValue::object(), bones = ScriptValue::array(), bindings = ScriptValue::array();
    const auto& rig = pose.getRig();
    result.set("rigRevision", std::to_string(rig->getRevision()));
    for (AnimationBoneId id = 0; id < rig->getBoneCount(); ++id) {
        const auto& bone = rig->getBone(id);
        auto value = poseTransformValue(pose.getLocalTransform(id));
        value.set("name", bone.name);
        value.set("parent", bone.parent == animation_NoBone ? ScriptValue::null() : ScriptValue(bone.parent));
        bones.set(id, value);
    }
    for (RigObjectId id = 0; id < rig->getRigObjectCount(); ++id) {
        const auto& binding = rig->getRigObject(id);
        auto value = poseTransformValue(pose.getRigObjectLocalTransform(id));
        value.set("name", binding.name);
        value.set("parent", binding.bone == animation_NoBone ? ScriptValue::null() : ScriptValue(binding.bone));
        value.set("kind", static_cast<int>(binding.kind));
        bindings.set(id, value);
    }
    auto variables = ScriptValue::array(), tags = ScriptValue::array();
    size_t id = 0;
    for (const auto& variable : pose.getMetadata().variables) {
        auto value = ScriptValue::object(); value.set("object", variable.object); value.set("name", variable.name);
        if (const auto* number = std::get_if<double>(&variable.value)) { value.set("type", static_cast<int>(animationVariable_Float)); value.set("value", *number); }
        else if (const auto* integer = std::get_if<int>(&variable.value)) { value.set("type", static_cast<int>(animationVariable_Int)); value.set("value", *integer); }
        else { value.set("type", static_cast<int>(animationVariable_String)); value.set("value", std::get<std::string>(variable.value)); }
        variables.set(id++, value);
    }
    id = 0;
    for (const auto& group : pose.getMetadata().tags) {
        auto value = ScriptValue::object(); value.set("object", group.object); value.set("tags", poseNamesValue(group.tags));
        tags.set(id++, value);
    }
    result.set("bones", bones); result.set("rigObjects", bindings);
    result.set("variables", variables); result.set("tags", tags);
    return result;
}
template<class Operation> auto poseScriptCall(Operation operation) -> decltype(operation()) {
    try { return operation(); }
    catch (const std::exception& error) { ScriptValue::global("Error").new_(std::string(error.what())).throw_(); }
}
}

#ifdef PDG_SPRITER_SUPPORT
void emscriptenSpriteSeekAnimation(Sprite& sprite,const std::string& clip,double seconds) {poseScriptCall([&]{sprite.seekAnimation(clip.c_str(),seconds);});}
#endif
#ifdef PDG_SPRITER_SUPPORT
void emscriptenSpriteTransitionToAnimation(Sprite& sprite,const std::string& clip,double seconds,double duration) {poseScriptCall([&]{sprite.transitionToAnimation(clip.c_str(),seconds,duration);});}
#endif
#ifdef PDG_SPRITER_SUPPORT
void emscriptenSpriteSetupRigPhysics(Sprite& sprite,emscripten::val values){poseScriptCall([&]{
    if(!ScriptValue::global("Array").call<bool>("isArray",values))throw std::invalid_argument("Invalid physical rig array");
    std::vector<double> numbers;const auto count=values["length"].as<unsigned>();if(count>1500000)throw std::invalid_argument("Invalid physical rig array length");
    for(unsigned i=0;i<count;++i){if(values[i].typeOf().as<std::string>()!="number")throw std::invalid_argument("Invalid physical rig number");numbers.push_back(values[i].as<double>());}
    sprite.setupRigPhysics(decodeRigPhysicsDefinition(numbers));});}
#endif
void emscriptenSpriteSetRigPhysicsMode(Sprite& sprite,int mode,double bone,bool descendants,double seconds,int direction){poseScriptCall([&]{if(bone<0)sprite.setRigPhysicsMode(mode,seconds,direction);else sprite.setRigPhysicsMode(mode,AnimationBoneId(bone),descendants,seconds,direction);});}
int emscriptenSpriteGetRigPhysicsMode(const Sprite& sprite,double bone,bool descendants){return poseScriptCall([&]{return bone<0?sprite.getRigPhysicsMode():sprite.getRigPhysicsMode(AnimationBoneId(bone),descendants);});}
void emscriptenSpriteSetRigPhysicsDriveSettings(Sprite& sprite,double force,double torque,double frequency,double damping,int direction,double bone,bool descendants){poseScriptCall([&]{RigPhysicsDriveSettings settings{force,torque,frequency,damping,direction};if(bone<0)sprite.setRigPhysicsDriveSettings(settings);else sprite.setRigPhysicsDriveSettings(settings,AnimationBoneId(bone),descendants);});}
emscripten::val emscriptenSpriteGetRigPhysicsDriveSettings(const Sprite& sprite,uint32_t bone){return poseScriptCall([&]{const auto settings=sprite.getRigPhysicsDriveSettings(bone);if(!settings)return emscripten::val::null();auto result=emscripten::val::array();int i=0;for(double value:{settings->maxForce,settings->maxTorque,settings->frequency,settings->dampingRatio,double(settings->direction)})result.set(i++,value);return result;});}

uint32_t emscriptenSpriteAddAnimationDrawable(Sprite& sprite,emscripten::val callback,emscripten::val values,const std::string& slot){return poseScriptCall([&]{
    if(!ScriptValue::global("Array").call<bool>("isArray",values)||values["length"].as<unsigned>()!=9)throw std::invalid_argument("Invalid drawing options");
    std::vector<double> numbers;for(unsigned i=0;i<9;++i){if(values[i].typeOf().as<std::string>()!="number")throw std::invalid_argument("Invalid drawing option");numbers.push_back(values[i].as<double>());}
    auto options=decodeAnimationDrawableOptions(numbers,slot);
    if(callback.typeOf().as<std::string>()!="function"){
        auto* drawing=callback.as<Drawing*>(emscripten::allow_raw_pointers());
        if(!drawing)throw std::invalid_argument("Expected a Drawing or callback");
        return sprite.addAnimationDrawable(options,*drawing);
    }
    return sprite.addAnimationDrawable(options,[callback](AnimationDrawingContext context)->std::shared_ptr<Drawing>{
        auto result=callback(poseSnapshotValue(context.copyPose()),poseTransformValue(context.getTransform(animationSpace_Local)),poseTransformValue(context.getTransform(animationSpace_Rig)),poseTransformValue(context.getTransform(animationSpace_World)));
        if(result.typeOf().as<std::string>()=="string")throw std::runtime_error(result.as<std::string>());
        if(result.isNull())return {};
        auto* drawing=result.as<Drawing*>(emscripten::allow_raw_pointers());
        if(!drawing)throw std::invalid_argument("Animation drawing callback must return a Drawing or null");
        return drawing->share();
    });});}
emscripten::val emscriptenSpriteGetAnimationDrawBounds(const Sprite& sprite){return poseScriptCall([&]{const auto bounds=sprite.getAnimationDrawBounds();auto result=ScriptValue::object();result.set("left",bounds.left);result.set("top",bounds.top);result.set("right",bounds.right);result.set("bottom",bounds.bottom);result.set("uncullable",bounds.uncullable);return result;});}

#ifdef PDG_SPRITER_SUPPORT
uint32_t emscriptenSpriteAddAnimationIK(Sprite& sprite, emscripten::val object, int order) {
    return poseScriptCall([&]{AnimationTwoBoneIK config;
        config.root=object["root"].as<unsigned>();
        config.middle=object["middle"].as<unsigned>();
        config.tip=object["tip"].as<unsigned>();
        config.rootLength=object["rootLength"].as<double>();
        config.middleLength=object["middleLength"].as<double>();
        config.targetX=object["targetX"].as<double>();
        config.targetY=object["targetY"].as<double>();
        config.influence=object["influence"].as<double>();
        config.space=object["space"].as<int>();
        config.bendDirection=object["bendDirection"].as<int>();
        config.stretch=object["stretch"].as<int>();
        config.matchOrientation=object["matchOrientation"].as<int>();
        config.targetRotation=object["targetRotation"].as<double>();
        config.rootMin=object["rootMin"].as<double>();
        config.rootMax=object["rootMax"].as<double>();
        config.middleMin=object["middleMin"].as<double>();
        config.middleMax=object["middleMax"].as<double>();
        return sprite.addAnimationIK(config,order);});
}
#endif
#ifdef PDG_SPRITER_SUPPORT
emscripten::val emscriptenSpriteGetAnimationIKResult(const Sprite& sprite,uint32_t id) {
    return poseScriptCall([&]{auto value=sprite.getAnimationIKResult(id);auto result=ScriptValue::object();
        result.set("reachError",value.reachError);
        result.set("reachable",value.reachable);
        result.set("clamped",value.clamped);
        result.set("limited",value.limited);
        result.set("stretched",value.stretched);
        return result;});
}
#endif

uint32_t emscriptenSpriteAddAnimationModifier(Sprite& sprite, emscripten::val callback, int stage, int order) {
    return poseScriptCall([&] { return sprite.addAnimationModifier([callback](AnimationPoseView view,const AnimationModifierContext& context) {
        auto info=ScriptValue::object();info.set("deltaSeconds",context.deltaSeconds);info.set("simulationDeltaSeconds",context.simulationDeltaSeconds);info.set("root",poseTransformValue(context.root));info.set("revision",std::to_string(context.revision));
        const auto snapshot=view.copy();auto edits=callback(poseSnapshotValue(snapshot),info);
        if (edits.typeOf().as<std::string>()=="string") throw std::runtime_error(edits.as<std::string>());
        if (!ScriptValue::global("Array").call<bool>("isArray",edits) || edits["length"].as<unsigned>()!=snapshot.getRig()->getBoneCount()) throw std::runtime_error("Wrong modifier bone count");
        const char* names[]={"x","y","rotation","scaleX","scaleY","alpha"};
        for (AnimationBoneId id=0;id<snapshot.getRig()->getBoneCount();++id) {
            AnimationTransform value;double* fields[]={&value.x,&value.y,&value.rotation,&value.scaleX,&value.scaleY,&value.alpha};
            for(int field=0;field<6;++field){auto number=edits[id][names[field]];if(number.typeOf().as<std::string>()!="number")throw std::invalid_argument("Invalid modifier transform");*fields[field]=number.as<double>();}
            view.setLocalTransform(id,value);
        }
    },stage,order); });
}

#ifdef PDG_SPRITER_SUPPORT
bool emscriptenSpriteEnableAnimationPose(Sprite& sprite, const std::string& clip) { return sprite.enableAnimationPose(clip.c_str()); }
#endif
emscripten::val emscriptenSpriteGetAnimationPose(const Sprite& sprite) {
    return poseScriptCall([&] { return poseSnapshotValue(sprite.getAnimationPose()); });
}
#ifdef PDG_SPRITER_SUPPORT
emscripten::val emscriptenSpriteSampleAnimationPose(const Sprite& sprite, const std::string& clip, double seconds) {
    return poseScriptCall([&] { return poseSnapshotValue(sprite.sampleAnimationPose(clip.c_str(), seconds)); });
}
#endif
emscripten::val emscriptenSpriteGetAnimationBoneNames(const Sprite& sprite) { return poseNamesValue(sprite.getAnimationBoneNames()); }
emscripten::val emscriptenSpriteGetRigPhysicsSetupWarnings(const Sprite& sprite) { return poseNamesValue(sprite.getRigPhysicsSetupWarnings()); }
emscripten::val emscriptenSpriteGetRigObjectNames(const Sprite& sprite) { return poseNamesValue(sprite.getRigObjectNames()); }
emscripten::val emscriptenSpriteGetAnimationBoneTransform(const Sprite& sprite, const std::string& name, int space) {
    return poseScriptCall([&] { return poseTransformValue(sprite.getAnimationBoneTransform(name.c_str(), space)); });
}
emscripten::val emscriptenSpriteGetRigObjectTransform(const Sprite& sprite, const std::string& name, int space) {
    return poseScriptCall([&] { return poseTransformValue(sprite.getRigObjectTransform(name.c_str(), space)); });
}
void emscriptenSpriteSetAnimationBoneTransform(Sprite& sprite, const std::string& name, const emscripten::val& transform) {
    poseScriptCall([&] {
        if (transform.isNull() || transform.typeOf().as<std::string>() != "object")
            throw std::invalid_argument("Animation transform must be an object");
        AnimationTransform value;
        const char* fields[] = {"x", "y", "rotation", "scaleX", "scaleY", "alpha"};
        double* values[] = {&value.x, &value.y, &value.rotation, &value.scaleX, &value.scaleY, &value.alpha};
        for (size_t i = 0; i < 6; ++i) {
            const auto property = transform[fields[i]];
            if (property.typeOf().as<std::string>() != "number") throw std::invalid_argument("Animation transform fields must be numbers");
            *values[i] = property.as<double>();
        }
        sprite.setAnimationBoneTransform(name.c_str(), value);
    });
}

#ifdef PDG_SPRITER_SUPPORT
bool emscriptenSpriteHasAnimation(Sprite& sprite, const emscripten::val& animation) {
    if (animation.typeOf().as<std::string>() == "number") {
        const double id = animation.as<double>();
        return std::isfinite(id) && id >= 0 && id <= 4294967295.0
            && id == std::floor(id) && sprite.hasAnimation(static_cast<uint32>(id));
    }
    if (animation.typeOf().as<std::string>() != "string")
        throw std::invalid_argument("Expected an animation name or numeric ID");
    return sprite.hasAnimation(animation.as<std::string>().c_str());
}
#endif

#ifdef PDG_SPRITER_SUPPORT
void emscriptenSpriteStartAnimation(Sprite& sprite, const emscripten::val& animation) {
    if (animation.typeOf().as<std::string>() == "number") sprite.startAnimation(animation.as<int>());
    else sprite.startAnimation(animation.isNull() ? "" : animation.as<std::string>().c_str());
}
#endif

#ifdef PDG_SPRITER_SUPPORT
void emscriptenSpriteBlendToAnimation(Sprite& sprite, const emscripten::val& animation, float blendTime) {
    if (animation.typeOf().as<std::string>() == "number") sprite.blendToAnimation(animation.as<int>(), blendTime);
    else sprite.blendToAnimation(animation.isNull() ? "" : animation.as<std::string>().c_str(), blendTime);
}
#endif

#ifdef PDG_SPRITER_SUPPORT
void emscriptenSpriteApplyCharacterMap(Sprite& sprite, const std::string& name) { sprite.applyCharacterMap(name.c_str()); }
#endif
#ifdef PDG_SPRITER_SUPPORT
void emscriptenSpriteRemoveCharacterMap(Sprite& sprite, const std::string& name) { sprite.removeCharacterMap(name.c_str()); }
#endif

#ifdef PDG_SPRITER_SUPPORT
emscripten::val emscriptenSpriteGetAppliedCharacterMaps(const Sprite& sprite) {
    emscripten::val result = emscripten::val::array();
    std::vector<std::string> maps = sprite.getAppliedCharacterMaps();
    for (size_t i = 0; i < maps.size(); ++i) result.set(i, maps[i]);
    return result;
}
#endif

#ifdef PDG_SPRITER_SUPPORT
bool emscriptenSpriteHasAttachPoint(const Sprite& sprite, const std::string& name) { return sprite.hasAttachPoint(name.c_str()); }
#endif
#ifdef PDG_SPRITER_SUPPORT
Offset emscriptenSpriteGetAttachPoint(const Sprite& sprite, const std::string& name) { return sprite.getAttachPoint(name.c_str()); }
#endif
#ifdef PDG_SPRITER_SUPPORT
void emscriptenSpriteAttachSprite(Sprite& sprite, Sprite* attached, const std::string& name) { sprite.attachSprite(attached, name.c_str()); }
#endif
#ifdef PDG_SPRITER_SUPPORT
Sprite* emscriptenSpriteGetAttachedSprite(const Sprite& sprite, const std::string& name) { return sprite.getAttachedSprite(name.c_str()); }
#endif
#ifdef PDG_SPRITER_SUPPORT
void emscriptenSpriteActivateSubEntity(Sprite& sprite, const std::string& entity, const std::string& animation) { sprite.activateSubEntity(entity.c_str(), animation.c_str()); }
#endif
#ifdef PDG_SPRITER_SUPPORT
bool emscriptenSpriteIsCollisionActive(const Sprite& sprite, const std::string& name) { return sprite.isSpriterCollisionActive(name.c_str()); }
#endif
#ifdef PDG_SPRITER_SUPPORT
emscripten::val emscriptenSpriteGetCollisionBox(const Sprite& sprite, const std::string& name) {
    RotatedRect box = sprite.getSpriterCollisionBox(name.c_str());
    emscripten::val result = emscripten::val::object();
    result.set("left", box.left);
    result.set("top", box.top);
    result.set("right", box.right);
    result.set("bottom", box.bottom);
    result.set("radians", box.radians);
    emscripten::val center = emscripten::val::object();
    center.set("x", box.centerOffset.x);
    center.set("y", box.centerOffset.y);
    result.set("centerOffset", center);
    return result;
}
#endif
#ifdef PDG_SPRITER_SUPPORT
emscripten::val emscriptenSpriteGetCollisionBoxName(const Sprite& sprite, int index) {
    const char* name = sprite.getSpriterCollisionBoxName(index);
    return name ? emscripten::val(name) : emscripten::val::null();
}
#endif

#ifdef PDG_SPRITER_SUPPORT
Sprite* emscriptenLayerCreateSpriteFromFile(SpriteLayer& layer, const std::string& path, const std::string& entity) {
    return layer.createSpriteFromSpriterFile(path.c_str(), entity.empty() ? nullptr : entity.c_str());
}
#endif
#ifdef PDG_SPRITER_SUPPORT
Sprite* emscriptenLayerCreateSpriteFromEntity(SpriteLayer& layer, const std::string& entity) { return layer.createSpriteFromSpriterEntity(entity.c_str()); }
#endif
#ifdef PDG_SPRITER_SUPPORT
void emscriptenLayerApplyCharacterMap(SpriteLayer& layer, const std::string& name) { layer.applyCharacterMapToAll(name.c_str()); }
#endif
#ifdef PDG_SPRITER_SUPPORT
void emscriptenLayerRemoveCharacterMap(SpriteLayer& layer, const std::string& name) { layer.removeCharacterMapFromAll(name.c_str()); }
#endif
#endif

#ifndef PDG_NO_SOUND

Sound& emscriptenSoundChangePitch(Sound& sound, float target, double duration) {
    return sound.changePitch(target, duration);
}
Sound& emscriptenSoundChangeOffset(Sound& sound, int32 target, double duration) {
    return sound.changeOffsetX(target, duration);
}
Sound& emscriptenSoundFadeOut(Sound& sound, double duration) { return sound.fadeOut(duration); }
Sound& emscriptenSoundFadeIn(Sound& sound, double duration) { return sound.fadeIn(duration); }
Sound& emscriptenSoundChangeVolume(Sound& sound, float target, double duration) {
    return sound.changeVolume(target, duration);
}
std::shared_ptr<Sound> emscriptenResourceGetSound(ResourceManager& manager, const std::string& soundName) {
    // Resource loads must retain the native object for the JS handle, just as
    // the Sound constructor does. Playback may release its own reference.
    return browserRetain(manager.getSound(soundName.c_str()));
}
#endif

// extend the config manager to handle API differences between C++ and Javascript

std::string&  ConfigManagerWrap::getConfigString(std::string& arg0) {
    static std::string s = "";
    ConfigManagerUnix::getConfigString(arg0.c_str(), s);
    return s;
}

long ConfigManagerWrap::getConfigLong(std::string& arg0) {
    long n;
    ConfigManagerUnix::getConfigLong(arg0.c_str(), n);
    return n;
}

float ConfigManagerWrap::getConfigFloat(std::string& arg0) {
    float n;
    ConfigManagerUnix::getConfigFloat(arg0.c_str(), n);
    return n;
}

bool ConfigManagerWrap::getConfigBool(std::string& arg0) {
    bool n = false;
    ConfigManagerUnix::getConfigBool(arg0.c_str(), n);
    return n;
}

bool emscriptenConfigUseConfig(ConfigManager& manager, const std::string& name) {
    return manager.useConfig(name.c_str());
}

emscripten::val emscriptenConfigGetString(ConfigManager& manager, const std::string& key) {
    std::string value;
    if (!manager.getConfigString(key.c_str(), value)) return emscripten::val::undefined();
    return emscripten::val(value);
}

emscripten::val emscriptenConfigGetLong(ConfigManager& manager, const std::string& key) {
    long value = 0;
    if (!manager.getConfigLong(key.c_str(), value)) return emscripten::val::undefined();
    return emscripten::val(value);
}

emscripten::val emscriptenConfigGetFloat(ConfigManager& manager, const std::string& key) {
    float value = 0.0f;
    if (!manager.getConfigFloat(key.c_str(), value)) return emscripten::val::undefined();
    return emscripten::val(value);
}

emscripten::val emscriptenConfigGetBool(ConfigManager& manager, const std::string& key) {
    bool value = false;
    if (!manager.getConfigBool(key.c_str(), value)) return emscripten::val::undefined();
    return emscripten::val(value);
}

void emscriptenConfigSetString(ConfigManager& manager, const std::string& key, const std::string& value) {
    manager.setConfigString(key.c_str(), value);
}

void emscriptenConfigSetLong(ConfigManager& manager, const std::string& key, long value) {
    manager.setConfigLong(key.c_str(), value);
}

void emscriptenConfigSetFloat(ConfigManager& manager, const std::string& key, float value) {
    manager.setConfigFloat(key.c_str(), value);
}

void emscriptenConfigSetBool(ConfigManager& manager, const std::string& key, bool value) {
    manager.setConfigBool(key.c_str(), value);
}

MemBlock* emscriptenCreateEmptyMemBlock() {
    return new MemBlock(0);
}

EasingFunc emscriptenEasingArgument(double id) {
    if (!std::isfinite(id) || std::floor(id) != id || id < 0 || id >= NUM_EASING_FUNCTIONS ||
        !gEasingFunctions[static_cast<int>(id)]) throw std::invalid_argument("Unknown easing constant");
    return gEasingFunctions[static_cast<int>(id)];
}


emscripten::val browserSnapshotObject(const ISerializable* object) {
    if(!object) return emscripten::val::null();
    auto* value=const_cast<ISerializable*>(object);
    if(auto* target=dynamic_cast<AnimationRig*>(value))return emscripten::val(browserRetain(target));
    if(auto* target=dynamic_cast<Troupe*>(value)) return emscripten::val(browserRetain(target));
    if(auto* target=dynamic_cast<Sprite*>(value)) return emscripten::val(browserRetain(target));
    if(auto* target=dynamic_cast<Camera*>(value)) return emscripten::val(browserRetain(target));
#ifndef PDG_NO_SOUND
    if(auto* target=dynamic_cast<SoundEmitter*>(value))return emscripten::val(browserRetain(target));
#endif
    if(auto* target=dynamic_cast<ElementController*>(value)) return emscripten::val(browserRetain(target));
    if(auto* target=dynamic_cast<AnimatedAttributesBase*>(value)) return emscripten::val(browserRetain(target));
    if(auto* target=dynamic_cast<AnimatedBase*>(value)) return emscripten::val(browserRetain(target));
    if(auto* target=dynamic_cast<SpriteLayer*>(value)) return emscripten::val(target,emscripten::allow_raw_pointers());
    if(auto* target=dynamic_cast<ImageStrip*>(value)) return emscripten::val(target,emscripten::allow_raw_pointers());
    return emscripten::val(value,emscripten::allow_raw_pointers());
}
ISerializable* browserSnapshotPointer(const emscripten::val& value) {
    if(value.isNull() || value.isUndefined() || value["$$"].isUndefined()) return nullptr;
    const auto tag=value.call<uint32>("getMyClassTag");
#ifndef PDG_NO_SOUND
    if(tag==CLASSTAG_SOUND_EMITTER)return value.as<SoundEmitter*>(emscripten::allow_raw_pointers());
#endif
    if(tag==CLASSTAG_ANIMATION_RIG)return value.as<AnimationRig*>(emscripten::allow_raw_pointers());
    if(tag==CLASSTAG_TROUPE) return value.as<Troupe*>(emscripten::allow_raw_pointers());
    if(tag==CLASSTAG_ELEMENT_CONTROLLER) return value.as<ElementController*>(emscripten::allow_raw_pointers());
    if(tag==CLASSTAG_ANIMATED) return value.as<AnimatedBase*>(emscripten::allow_raw_pointers());
    if(tag==CLASSTAG_CAMERA) return value.as<Camera*>(emscripten::allow_raw_pointers());
    if(tag==CLASSTAG_SPRITE) return value.as<Sprite*>(emscripten::allow_raw_pointers());
    if(tag==CLASSTAG_SPRITE_LAYER || tag==CLASSTAG_TILE_LAYER) return value.as<SpriteLayer*>(emscripten::allow_raw_pointers());
    if(tag==CLASSTAG_IMAGE) return value.as<Image*>(emscripten::allow_raw_pointers());
    return value.as<ISerializable*>(emscripten::allow_raw_pointers());
}

ImageStrip* emscriptenCreateSnapshotImage() {
    auto* image = new ImageOpenGL();
    image->addRef();
    return image;
}

Image* emscriptenCreateImage(const std::string& path) {
    return Image::createImageFromFile(path.c_str());
}

ImageStrip* emscriptenCreateImageStrip(const std::string& path) {
    return ImageStrip::createImageStripFromFile(path.c_str());
}

SoundEmitterDefinition browserSoundDefinition(const emscripten::val& value) {
    SoundEmitterDefinition definition;
    auto number=[&](const char* key,double fallback){auto item=value[key];if(item.isUndefined())return fallback;if(item.typeOf().as<std::string>()!="number")throw std::invalid_argument("Expected numeric sound definition field");return item.as<double>();};
    auto text=[&](const char* key,const std::string& fallback){auto item=value[key];if(item.isUndefined())return fallback;if(item.typeOf().as<std::string>()!="string")throw std::invalid_argument("Expected string sound definition field");return item.as<std::string>();};
    auto boolean=[&](const char* key,bool fallback){auto item=value[key];if(item.isUndefined())return fallback;if(item.typeOf().as<std::string>()!="boolean")throw std::invalid_argument("Expected boolean sound definition field");return item.as<bool>();};
    definition.name=text("name",definition.name);
    definition.resource=text("resource",definition.resource);
    definition.group=text("group",definition.group);
    definition.script=text("script",definition.script);
    definition.x=number("x",definition.x);
    definition.y=number("y",definition.y);
    definition.volume=number("volume",definition.volume);
    definition.pitch=number("pitch",definition.pitch);
    definition.playbackRate=number("playbackRate",definition.playbackRate);
    definition.followAnimClock=boolean("followAnimClock",definition.followAnimClock);
    definition.pan=number("pan",definition.pan);
    definition.from=number("from",definition.from);
    definition.length=number("length",definition.length);
    {const double option=number("pausePolicy",0);if(!std::isfinite(option) || option!=std::floor(option) || option<0 || option>2)throw std::invalid_argument("sound enum must be an integer");definition.pausePolicy=option;}
    {const double option=number("spatialMode",0);if(!std::isfinite(option) || option!=std::floor(option) || option<0 || option>2)throw std::invalid_argument("sound enum must be an integer");definition.spatialMode=option;}
    definition.looping=boolean("looping",definition.looping);
    definition.startOnActivation=boolean("startOnActivation",definition.startOnActivation);
    definition.distanceGain=boolean("distanceGain",definition.distanceGain);
    definition.automaticPan=boolean("automaticPan",definition.automaticPan);
    definition.doppler=boolean("doppler",definition.doppler);
    definition.finishOneShot=boolean("finishOneShot",definition.finishOneShot);
    definition.validate();return definition;
}
std::shared_ptr<Sound> emscriptenCreateSound(const std::string& path) {
    return browserRetain(Sound::createSoundFromFile(path.c_str()));
}
#ifndef PDG_NO_SOUND
std::shared_ptr<SoundEmitter> browserCreateSoundEmitter(std::shared_ptr<Sound> source) {return browserRetain(new SoundEmitter(source.get()));}
#endif

Rect emscriptenImageGetBoundsAt(Image& image, const Point& point) {
    Point mutablePoint(point);
    return image.getImageBounds(mutablePoint);
}

Image* emscriptenImageGetSubsection(Image& image, const Rect& rect) {
    Rect mutableRect(rect);
    return image.getSubsection(mutableRect);
}

void emscriptenResourceSetLanguage(ResourceManager& manager, const std::string& language) {
    manager.setLanguage(language.c_str());
}

std::string emscriptenResourceGetLanguage(ResourceManager& manager) {
    return manager.getLanguage();
}

int emscriptenResourceOpenFile(ResourceManager& manager, const std::string& filename) {
    return manager.openResourceFile(filename.c_str());
}

std::string emscriptenResourceGetString(ResourceManager& manager, int id, int substring) {
    std::string value;
    manager.getString(value, static_cast<short>(id), static_cast<short>(substring));
    return value;
}

size_t emscriptenResourceGetSize(ResourceManager& manager, const std::string& resourceName) {
    return manager.getResourceSize(resourceName.c_str());
}

emscripten::val emscriptenResourceGet(ResourceManager& manager, const std::string& resourceName, int maxSize) {
    size_t resourceSize = manager.getResourceSize(resourceName.c_str());
    size_t bufferSize = maxSize < 0 ? resourceSize : std::min(resourceSize, static_cast<size_t>(maxSize));
    if (bufferSize == 0) return emscripten::val(false);

    std::vector<uint8> value(bufferSize);
    if (!manager.getResource(resourceName.c_str(), value.data(), bufferSize)) {
        return emscripten::val(false);
    }
    auto result = emscripten::val::global("Uint8Array").new_(bufferSize);
    result.call<void>("set", emscripten::val(emscripten::typed_memory_view(bufferSize, value.data())));
    return result;
}

Image* emscriptenResourceGetImage(ResourceManager& manager, const std::string& imageName) {
    return manager.getImage(imageName.c_str());
}

ImageStrip* emscriptenResourceGetImageStrip(ResourceManager& manager, const std::string& imageName) {
    return manager.getImageStrip(imageName.c_str());
}

void emscriptenAttributesSetLineStyle(Attributes& attributes, int style) {
    poseScriptCall([&] {
    attributes.lineStyle(static_cast<LineStyle>(style));
    });
}

void emscriptenAttributesSetFitType(Attributes& attributes, int fit) {
    poseScriptCall([&] {
    attributes.fitType(static_cast<FitType>(fit));
    });
}

void emscriptenAttributesSetBlendMode(Attributes& attributes, int mode) {
    poseScriptCall([&] {
    attributes.blendMode(static_cast<BlendMode>(mode));
    });
}

static glm::mat3 attributesMatrix(const emscripten::val& matrix) {
    if (!emscripten::val::global("Array").call<bool>("isArray", matrix) || matrix["length"].as<int>() != 9) {
        throw std::invalid_argument("Attributes.transform requires an array of 9 numbers");
    }

    glm::mat3 nativeMatrix;
    for (int column = 0; column < 3; ++column) {
        for (int row = 0; row < 3; ++row) {
            emscripten::val value = matrix[column * 3 + row];
            if (value.typeOf().as<std::string>() != "number") {
                throw std::invalid_argument("Attributes.transform requires an array of 9 numbers");
            }
            nativeMatrix[column][row] = value.as<float>();
        }
    }
    return nativeMatrix;
}

void emscriptenAttributesTransform(Attributes& attributes, const emscripten::val& matrix) {
    poseScriptCall([&] {
    attributes.transform(attributesMatrix(matrix));
    });
}

void emscriptenAttributesSetTransform(Attributes& attributes, const emscripten::val& matrix) {
    poseScriptCall([&] {
    attributes.setTransform(attributesMatrix(matrix));
    });
}

// Embind has one registered base per class. Adjust to the Attributes subobject
// here; the returned handle borrows storage from its AnimatedAttributesBase owner.
Attributes* emscriptenAnimatedAttributesBase(AnimatedAttributesBase& self) {
    return static_cast<Attributes*>(&self);
}

void emscriptenAnimatedAttributesChangeTransform(AnimatedAttributesBase& self, const emscripten::val& matrix, double seconds, int easing) {
    poseScriptCall([&] {
    self.changeTransform(attributesMatrix(matrix), seconds, emscriptenEasingArgument(easing));
    });
}

emscripten::val emscriptenAttributesGetTransform(Attributes& attributes) {
    const glm::mat3& matrix = attributes.getTransform();
    emscripten::val result = emscripten::val::array();
    for (int column = 0; column < 3; ++column) {
        for (int row = 0; row < 3; ++row) {
            result.set(column * 3 + row, matrix[column][row]);
        }
    }
    return result;
}

int emscriptenAttributesGetLineStyle(Attributes& attributes) {
    return static_cast<int>(attributes.getLineStyle());
}

int emscriptenAttributesGetGradientType(Attributes& attributes) {
    return static_cast<int>(attributes.getGradientType());
}

int emscriptenAttributesGetFitType(Attributes& attributes) {
    return static_cast<int>(attributes.getFitType());
}

int emscriptenAttributesGetBlendMode(Attributes& attributes) {
    return static_cast<int>(attributes.getBlendMode());
}

ElementRef* emscriptenDrawingAddText(Drawing& drawing, const std::string& text, const Rect& rect, const Attributes& attrs) {
    return poseScriptCall([&]{return drawing.addText(text.c_str(),rect,attrs);});
}
std::string emscriptenElementGetText(ElementRef& element) {
    return poseScriptCall([&]{return std::string(element.getText());});
}
void emscriptenElementSetText(ElementRef& element, const std::string& text) {
    poseScriptCall([&]{element.setText(text.c_str());});
}

emscripten::val emscriptenElementGetControlPoints(ElementRef& element) {
    emscripten::val result = emscripten::val::array();
    const std::vector<Point>& points = element.getControlPoints();
    for (size_t i = 0; i < points.size(); ++i) {
        emscripten::val point = emscripten::val::object();
        point.set("x", points[i].x);
        point.set("y", points[i].y);
        result.set(i, point);
    }
    return result;
}

Attributes* emscriptenElementGetAttributes(ElementRef& element) {
    Attributes* attributes = new Attributes();
    element.getAttributes(*attributes);
    return attributes;
}

int emscriptenElementGetType(ElementRef& element) {
    return static_cast<int>(element.type());
}

static std::unordered_map<int, std::unique_ptr<FindDataT>> sEmscriptenFindData;
static int sEmscriptenNextFindId = 1;

static void emscriptenUpdateFindObject(emscripten::val& object, int id, const FindDataT& data, bool found) {
    object.set("_pdgFindId", id);
    object.set("nodeName", found ? data.nodeName : "");
    object.set("isDirectory", found && data.isDirectory);
    object.set("found", found);
}

emscripten::val emscriptenFileFindFirst(FileManager&, const std::string& pattern) {
    std::unique_ptr<FindDataT> data(new FindDataT());
    data->privateData = nullptr;
    bool found = OS::findFirst(pattern.c_str(), *data);
    emscripten::val result = emscripten::val::object();
    if (!found) {
        OS::findClose(*data);
        emscriptenUpdateFindObject(result, 0, *data, false);
        return result;
    }

    int id = sEmscriptenNextFindId++;
    emscriptenUpdateFindObject(result, id, *data, true);
    sEmscriptenFindData.emplace(id, std::move(data));
    return result;
}

bool emscriptenFileFindNext(FileManager&, emscripten::val findData) {
    int id = findData["_pdgFindId"].as<int>();
    auto foundData = sEmscriptenFindData.find(id);
    if (foundData == sEmscriptenFindData.end()) return false;
    bool found = OS::findNext(*foundData->second);
    emscriptenUpdateFindObject(findData, id, *foundData->second, found);
    return found;
}

void emscriptenFileFindClose(FileManager&, const emscripten::val& findData) {
    int id = findData["_pdgFindId"].as<int>();
    auto foundData = sEmscriptenFindData.find(id);
    if (foundData == sEmscriptenFindData.end()) return;
    OS::findClose(*foundData->second);
    sEmscriptenFindData.erase(foundData);
}

void emscriptenLogInitialize(LogManager& manager, const std::string& baseName, int mode) {
    manager.initialize(baseName.c_str(), mode);
}

void emscriptenLogWrite(LogManager& manager, int level, const std::string& category, const std::string& message) {
    manager.writeLogEntry(static_cast<int8>(level), category.c_str(), message.c_str());
}



void emscriptenTileLoadMapData(TileLayer& layer, const emscripten::val& data, int width, int height, int dstX, int dstY) {
    auto world = layer.getWorldSize();
    if (width < 0 || height < 0 || dstX < 0 || dstY < 0 ||
            width > world.width() - dstX || height > world.height() - dstY)
        throw std::out_of_range("tile map region exceeds world bounds");
    ScriptBytes bytes(data);
    if (static_cast<size_t>(width) * static_cast<size_t>(height) > bytes.size)
        throw std::out_of_range("insufficient tile map bytes");
    if (width && height) layer.loadMapData(bytes.data, width, height, dstX, dstY);
}



int emscriptenTileGetType(TileLayer& layer, long x, long y) {
    return layer.getTileTypeAt(x, y);
}

void emscriptenTileSetType(TileLayer& layer, long x, long y, int tileType, int facing) {
    layer.setTileTypeAt(x, y, static_cast<uint8>(tileType), static_cast<TileLayer::TFacing>(facing));
}

emscripten::val emscriptenTileGetTypeAndFacing(TileLayer& layer, long x, long y) {
    TileLayer::TFacing facing;
    int tileType = layer.getTileTypeAt(x, y, &facing);
    emscripten::val result = emscripten::val::object();
    result.set("tileType", tileType - static_cast<int>(facing));
    result.set("facing", static_cast<int>(facing));
    return result;
}

Quad emscriptenQuadFromVal(const emscripten::val& value) {
    emscripten::val points = value["points"];
    return Quad(
        Point(points[0]["x"].as<float>(), points[0]["y"].as<float>()),
        Point(points[1]["x"].as<float>(), points[1]["y"].as<float>()),
        Point(points[2]["x"].as<float>(), points[2]["y"].as<float>()),
        Point(points[3]["x"].as<float>(), points[3]["y"].as<float>()));
}

void emscriptenSerializerSerialize8(Serializer& serializer, double value) {
    serializer.serialize_8(static_cast<int64>(value));
}

void emscriptenSerializerSerializeString(Serializer& serializer, const std::string& value) {
    serializer.serialize_str(value.c_str());
}

void emscriptenSerializerSerializeMem(Serializer& serializer, const emscripten::val& value) {
    ScriptBytes bytes(value);
    serializer.serialize_mem(bytes.data, static_cast<uint32>(bytes.size));
}

uint32 emscriptenSerializerSizeofString(Serializer& serializer, const std::string& value) {
    return serializer.sizeof_str(value.c_str());
}

uint32 emscriptenSerializerSizeofMem(Serializer& serializer, const emscripten::val& value) {
    ScriptBytes bytes(value);
    return serializer.sizeof_mem(bytes.data, static_cast<uint32>(bytes.size));
}

MemBlock* emscriptenSerializerGetData(Serializer& serializer) {
    return new MemBlock(reinterpret_cast<char*>(serializer.getDataPtr()), serializer.getDataSize(), false);
}

double emscriptenDeserializerDeserialize8(Deserializer& deserializer) {
    return static_cast<double>(deserializer.deserialize_8());
}

std::string emscriptenDeserializerDeserializeString(Deserializer& deserializer) {
    std::string result;
    deserializer.deserialize_string(result);
    if (!result.empty() && result.back() == '\0') result.pop_back();
    return result;
}

MemBlock* emscriptenDeserializerDeserializeMem(Deserializer& deserializer) {
    uint32 size = deserializer.deserialize_memGetLen();
    MemBlock* result = new MemBlock(size);
    deserializer.deserialize_mem(result->ptr, size);
    return result;
}

emscripten::val emscriptenQuadValue(const Quad& value) {
    emscripten::val points = emscripten::val::array();
    for (int i = 0; i < 4; ++i) {
        emscripten::val point = emscripten::val::object();
        point.set("x", value.points[i].x);
        point.set("y", value.points[i].y);
        points.call<void>("push", point);
    }
    emscripten::val result = emscripten::val::object();
    result.set("points", points);
    return result;
}

void emscriptenDeserializerSetData(Deserializer& deserializer, const emscripten::val& data) {
    if (data.instanceof(emscripten::val::global("Uint8Array"))) {
        ScriptBytes bytes(data);
        deserializer.setDataCopy(bytes.data, static_cast<uint32>(bytes.size));
    } else {
        auto* block = data.as<MemBlock*>(emscripten::allow_raw_pointers());
        deserializer.setDataPtr(block->ptr, static_cast<uint32>(block->bytes));
    }
}

uint32 emscriptenSpriteLayerGetSerializedSize(SpriteLayer& layer, Serializer& serializer) {
    return layer.getSerializedSize(&serializer);
}

void emscriptenSpriteLayerSerialize(SpriteLayer& layer, Serializer& serializer) {
    layer.serialize(&serializer);
}

void emscriptenSpriteLayerDeserialize(SpriteLayer& layer, Deserializer& deserializer) {
    layer.deserialize(&deserializer);
}

void setSerializationDebugMode(bool mode) {
    ISerializer::s_DebugMode = mode;
}

void emscriptenInit() {
    static const char* argv[] = { "pdg-wasm" };
    pdg_LibSaveArgs(1, argv);
    pdg_LibInit();
}

void emscriptenIdle() {
    pdg_LibIdle();
}

void emscriptenQuit() {
    pdg_LibQuit();
}

bool emscriptenIsQuitting() {
    return pdg_LibIsQuitting();
}

// end stuff to add to C++ API

FileManager* FileManager::createSingletonInstance() {
    return new FileManager();
}
std::string& FileManager::getApplicationDataDirectory() {
    static std::string _wdstr;
    _wdstr.assign( OS::getApplicationDataDirectory() );
    return _wdstr;
}
std::string& FileManager::getApplicationDirectory() {
    static std::string _wdstr;
    _wdstr.assign( OS::getApplicationDirectory() );
    return _wdstr;
}
std::string& FileManager::getApplicationResourceDirectory() {
    static std::string _wdstr;
    _wdstr.assign( OS::getApplicationResourceDirectory() );
    return _wdstr;
}

static bool sEmscriptenGlfwInitialized = false;

void platform_cleanup() 
{
#ifndef PDG_NO_GUI
  if (sEmscriptenGlfwInitialized) {
    glfwCleanup();
    sEmscriptenGlfwInitialized = false;
  }
#endif
  EM_ASM(
     pdg_em_platform_cleanup();
  );
}

void platform_init(int argc, const char* argv[])
{
#ifndef PDG_NO_GUI
  if (EM_ASM_INT({
      return typeof window !== 'undefined' &&
             typeof window.addEventListener === 'function' &&
             typeof document !== 'undefined';
  })) {
    sEmscriptenGlfwInitialized = glfwInitIfNeeded();
  }
#endif
  EM_ASM({
     pdg_em_platform_init($0, $1);
  }, argc, argv);
}

void platform_pollEvents()
{
#ifndef PDG_NO_GUI
  if (sEmscriptenGlfwInitialized) glfwPollEvents();
#endif
  EM_ASM(
     pdg_em_platform_pollEvents();
  );
}

} // end namespace pdg

namespace pdg {
ParticleTrailOptions browserParticleTrailOptions(const emscripten::val& value) {
    if(value.isNull() || value.typeOf().as<std::string>()!="object") throw std::invalid_argument("Expected trail options record");
    auto number=[&](const char* key,double fallback) {auto v=value[key];if(v.isUndefined())return fallback;if(v.typeOf().as<std::string>()!="number")throw std::invalid_argument("Expected numeric trail option");return v.as<double>();};
    auto color=[&](Color fallback) {
        auto v=value["color"];if(v.isUndefined())return fallback;
        const auto type=v.typeOf().as<std::string>();
        if(type=="string")return Color::makeColor(v.as<std::string>().c_str());
        if(type=="number")return Color(v.as<uint32>());
        if(v.isNull() || type!="object")throw std::invalid_argument("Expected trail Color");
        return v.as<Color>();
    };
    return readParticleTrailOptions(number,color);
}
}

namespace pdg {
void emscriptenPartSetDrawingUpdater(Part& part,emscripten::val callback,emscripten::val bones,const Rect& bounds) {
    poseScriptCall([&] {
        if(callback.typeOf().as<std::string>()!="function" || !ScriptValue::global("Array").call<bool>("isArray",bones))
            throw std::invalid_argument("Expected a callback and drawing dependencies");
        const auto count=bones["length"].as<unsigned>();if(count>50000)throw std::invalid_argument("Too many drawing dependencies");
        std::vector<BoneId> ids;
        for(unsigned i=0;i<count;++i){if(bones[i].typeOf().as<std::string>()!="number")throw std::invalid_argument("Invalid drawing bone ID");const auto id=bones[i].as<double>();if(!std::isfinite(id)||id<0||id>=4294967295.0||id!=std::floor(id))throw std::invalid_argument("Invalid drawing bone ID");ids.push_back(BoneId(id));}
        part.setDrawingUpdater([callback](const PartDrawingUpdate& update){
            auto values=ScriptValue::array();unsigned index=0;values.set(index++,update.initial?1:0);
            for(double v:{update.cameraFacing.yaw,update.cameraFacing.pitch,update.previousCameraFacing.yaw,update.previousCameraFacing.pitch})values.set(index++,v);
            for(size_t i=0;i<update.bones.size();++i){const auto& now=update.bones[i];const auto& before=update.previousBones[i];for(double v:{double(now.bone),now.twist,now.chainTwist,now.broken?1.0:0.0,before.twist,before.chainTwist,before.broken?1.0:0.0})values.set(index++,v);}
            auto result=callback(values);
            if(result.typeOf().as<std::string>()=="string")throw std::runtime_error(result.as<std::string>());
        },ids,bounds);
    });
}
}

namespace pdg {
void emscriptenSpriteSetCameraFacing(Sprite& sprite, double yaw, double pitch) {
    poseScriptCall([&] { sprite.setCameraFacing(yaw, pitch); });
}
emscripten::val emscriptenSpriteGetCameraFacing(const Sprite& sprite) {
    const auto facing = sprite.getCameraFacing();
    auto result = emscripten::val::object();
    result.set("yaw", facing.yaw); result.set("pitch", facing.pitch);
    return result;
}
}

namespace pdg {
Polygon* emscriptenControllerGetPolygon(ElementController& self){return poseScriptCall([&]{return new Polygon(self.getPolygon());});}
void emscriptenControllerMorph(ElementController& self,const emscripten::val& target,double seconds,int easing){poseScriptCall([&]{
    const auto curve=emscriptenEasingArgument(easing);
    if(target.instanceof(emscripten::val::module_property("Polygon")))self.morph(*target.as<Polygon*>(emscripten::allow_raw_pointers()),seconds,curve);
    else if(target.instanceof(emscripten::val::module_property("ElementRef")))self.morph(*target.as<ElementRef*>(emscripten::allow_raw_pointers()),seconds,curve);
    else if(target.instanceof(emscripten::val::module_property("ElementController")))self.morph(*target.as<ElementController*>(emscripten::allow_raw_pointers()),seconds,curve);
    else throw std::invalid_argument("Expected Polygon, polygon ElementRef or ElementController");
});}
emscripten::val emscriptenPrepareMorph(const emscripten::val& inputs,const emscripten::val& options){return poseScriptCall([&]{
    std::vector<const Polygon*> polygons;for(unsigned i=0;i<inputs["length"].as<unsigned>();++i)polygons.push_back(inputs[i].as<Polygon*>(emscripten::allow_raw_pointers()));
    MorphPreparationOptions settings;
    if(!options.isUndefined() && !options.isNull()){
        if(!options["maxPoints"].isUndefined())settings.maxPoints=options["maxPoints"].as<unsigned>();
        const auto landmarks=options["landmarks"];
        if(!landmarks.isUndefined())for(unsigned i=0;i<landmarks["length"].as<unsigned>();++i){std::vector<unsigned> row;for(unsigned j=0;j<landmarks[i]["length"].as<unsigned>();++j)row.push_back(landmarks[i][j].as<unsigned>());settings.landmarks.push_back(std::move(row));}
    }
    auto prepared=prepareMorph(polygons,settings);auto result=emscripten::val::array();
    for(auto& polygon:prepared)result.call<void>("push",emscripten::val(new Polygon(std::move(polygon)),emscripten::allow_raw_pointers()));return result;
});}
}
