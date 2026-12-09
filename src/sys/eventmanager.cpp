#include "pdg/sys/inputmanager.h"
// -----------------------------------------------
// eventmanager.cpp
// 
// Implementation of core application/system interface
//
// Written by Ed Zavada, 2001-2012
// Copyright (c) 2012, Dream Rock Studios, LLC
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
#include <vector>

#ifdef _MSC_VER
#include "pdg/msvcfix.h"  // fix non-standard MSVC
#endif

#include "pdg/sys/eventmanager.h"
#include "pdg/sys/os.h"
#include "pdg/sys/events.h"
#ifndef PDG_NO_GUI
#include "pdg/sys/graphicsmanager.h"
#include "pdg/sys/port.h"
#include "pdg/sys/camera.h"
#endif

#ifndef PDG_NO_EVENT_QUEUE
#include <mutex>
#endif // PDG_NO_EVENT_QUEUE

// define the following in your build environment, or uncomment it here to get
// debug output for the core events and timers
//#define PDG_DEBUG_EVENTS

#ifndef PDG_DEBUG_EVENTS
  // if the network layer is not being debugged, we ignore all 
  #define EVENT_DEBUG_ONLY(_expression)
#else
  #define EVENT_DEBUG_ONLY DEBUG_ONLY
#endif

namespace pdg {

const char* getEventName(long eventType) {
    switch (eventType) {
    case eventType_ZoomComplete:
        return "eventType_ZoomComplete";
    case eventType_ParticleBreak:
        return "eventType_ParticleBreak";
    case eventType_ColliderContact:
        return "eventType_ColliderContact";
    case all_events:
    	return "ALL EVENTS";
	case eventType_Startup:
	    return "eventType_Startup";
    case eventType_QuitRequest:
        return "eventType_QuitRequest";
    case eventType_Shutdown:
	    return "eventType_Shutdown";
    case eventType_Timer:
	    return "eventType_Timer";
    case eventType_KeyDown:
	    return "eventType_KeyDown";
    case eventType_KeyUp:
	    return "eventType_KeyUp";
    case eventType_KeyPress:
	    return "eventType_KeyPress";
    case eventType_MouseDown:
	    return "eventType_MouseDown";
	case eventType_MouseUp:
	    return "eventType_MouseUp";
	case eventType_MouseMove:
	    return "eventType_MouseMove";
    case eventType_NetConnect:
	    return "eventType_NetConnect";
    case eventType_NetDisconnect:
	    return "eventType_NetDisconnect";
    case eventType_NetData:
	    return "eventType_NetData";
	case eventType_NetError:
	    return "eventType_NetError";
	case eventType_SoundEvent:
	    return "eventType_SoundEvent";
	case eventType_PortResized:
	    return "eventType_PortResized";
	case eventType_ScrollWheel:
		return "eventType_ScrollWheel";
	case eventType_SpriteAnimate:
		return "eventType_SpriteAnimate";
	case eventType_SpriteLayer:
		return "eventType_SpriteLayer";
	case eventType_SpriteTouch:
		return "eventType_SpriteTouch";
	case eventType_SpriteCollide:
		return "eventType_SpriteCollide";
    case eventType_SpriteBreak:
        return "eventType_SpriteBreak";
	case eventType_MouseEnter:
		return "eventType_MouseEnter";
	case eventType_MouseLeave:
		return "eventType_MouseLeave";
	case eventType_PortDraw:
		return "eventType_PortDraw";
	}
	return "** UNKNOWN EVENT TYPE **";
}

// ==========================================================================
// Event Manager
// ==========================================================================

// EventEmitter destructor
EventManager::~EventManager() {
	// cleanup all handlers and unprocessed events
	clear();
}

bool 
EventManager::postEvent(long inEventType, void* inEventData, EventEmitter* fromEmitter) {
#ifndef PDG_NO_GUI
    // Action and raw handlers can dispose the selected view during dispatch.
    struct PointerCameraLease {
        Camera* camera=nullptr;
        ~PointerCameraLease() {if(camera)camera->release();}
    } pointerCameraLease;
#endif
    if (inEventData && (inEventType==eventType_MouseDown || inEventType==eventType_MouseUp ||
        inEventType==eventType_MouseMove || inEventType==eventType_MouseEnter || inEventType==eventType_MouseLeave)) {
        auto& info=*static_cast<MouseInfo*>(inEventData);
        info.camera=nullptr;
        info.cameraPos=info.mousePos;
#ifndef PDG_NO_GUI
        if (auto* port=info.port ? info.port : GraphicsManager::getSingletonInstance()->getMainPort()) {
            info.port=port;
            info.camera=port->getCameraAt(info.mousePos);
            if (info.camera) {
                pointerCameraLease.camera=info.camera;info.camera->addRef();
                info.cameraPos=info.camera->viewToWorld(info.mousePos);
            }
        }
#endif
    }
    // Normalize before handler dispatch, including when raw events are blocked or consumed.
    if (inEventData) {
        InputSample sample;
        bool input = true;
        if (inEventType == eventType_KeyDown || inEventType == eventType_KeyUp) {
            const auto& info = *static_cast<KeyInfo*>(inEventData);
            sample.kind = InputSample::Kind::Key; sample.code = info.physicalCode ? info.physicalCode : "";
            sample.displayLabel = info.displayLabel ? info.displayLabel : "";
            sample.down = inEventType == eventType_KeyDown; sample.modifiers = info.modifiers;
            input = !sample.code.empty();
#ifdef __EMSCRIPTEN__
            // Browser actions use KeyboardEvent.code; GLFW still dispatches raw keys.
            input = false;
#endif
        } else if (inEventType == eventType_MouseDown || inEventType == eventType_MouseUp || inEventType == eventType_MouseMove) {
            const auto& info = *static_cast<MouseInfo*>(inEventData);
            sample.x = info.mousePos.x; sample.y = info.mousePos.y;
            sample.button = info.buttonNumber; sample.down = inEventType == eventType_MouseDown;
            sample.modifiers = (info.shift?1:0)|(info.ctrl?2:0)|(info.alt?4:0)|(info.meta?8:0);
            if (info.deviceKind == 1) {
                sample.contact = info.contactId;
                sample.kind = info.cancelled ? InputSample::Kind::TouchCancel : inEventType == eventType_MouseDown ? InputSample::Kind::TouchBegin :
                    inEventType == eventType_MouseUp ? InputSample::Kind::TouchEnd : InputSample::Kind::TouchMove;
            } else sample.kind = inEventType == eventType_MouseMove ? InputSample::Kind::Pointer : InputSample::Kind::MouseButton;
        } else if (inEventType == eventType_ScrollWheel) {
            const auto& info = *static_cast<ScrollWheelInfo*>(inEventData);
            sample.kind = InputSample::Kind::Wheel; sample.x = info.horizDelta; sample.y = info.vertDelta;
            sample.modifiers = (info.shift?1:0)|(info.ctrl?2:0)|(info.alt?4:0)|(info.meta?8:0);
        } else input = false;
#ifdef __EMSCRIPTEN__
        // DOM capture listeners normalize device kinds and feed before GLFW raw dispatch.
        input = false;
#endif
        if (input) InputManager::getSingletonInstance()->feed(sample);
    }
    if (fromEmitter == 0) {
    	fromEmitter = this;
    }
    if (mHandlers.size() == 0) {
        DEBUG_ONLY( OS::_DOUT("EventMgr::postEvent but no handlers at all have been registered"); )
        return false;
    }
    bool wasHandled = emitEvent(fromEmitter, inEventType, inEventData);
    // pretend mouse move events are always handled, so we don't overwhelm our logs
    // also don't give unhandled warnings for anything we are going to post to another
    // emitter, because they will just send back to us eventually if they don't have a
    // handler for it
    bool warnUnhandled = !wasHandled;
    if ((inEventType == eventType_MouseMove) || (inEventType == eventType_KeyUp) 
      || (inEventType == eventType_SpriteTouch) || (inEventType == eventType_SpriteLayer) || (inEventType == eventType_PortDraw) ) {
        warnUnhandled = false;
    }
    if (warnUnhandled) {
        DEBUG_ONLY( OS::_DOUT("EventMgr::postEvent got unhandled event type [%d][%s] data [%p]", inEventType, 
                              getEventName(inEventType), inEventData); )
    }
    cleanupRemovedHandlers();
    return wasHandled;
}

std::string EventManager::_inputCommand(const std::string& command) {
    return InputManager::getSingletonInstance()->scriptCommand(command);
}

bool 
EventManager::postEventToEmitter(long inEventType, void* inEventData, EventEmitter* toEmitter) {
    if ((toEmitter == 0) || (toEmitter == this)) {
    	return postEvent(inEventType, inEventData);
	} else {
        bool wasHandled = toEmitter->emitEvent(toEmitter, inEventType, inEventData);
        toEmitter->cleanupRemovedHandlers();
        return wasHandled;
    }
}

void 
EventManager::clear(bool doRelease) {
    EventEmitter::clear(doRelease);
#ifndef PDG_NO_EVENT_QUEUE
    std::lock_guard lock(mEventQueueMutex);
    DEBUG_ONLY( if (mEventQueue.size() != 0) OS::_DOUT("WARNING: unhandled events in queue when EventMgr::clear() called"); )
    while (mEventQueue.size() > 0) {
        EventQueueEntry& evt = mEventQueue.front();
        // release the user data if there was any
        if (evt.userData) {
        	evt.userData->release();
        	evt.userData = 0;
        }
        mEventQueue.pop();
    }
#endif
}

void 
EventManager::blockEvent(long inEventType) {
	EventEmitter::blockEvent(inEventType);
// TODO: block other singleton emitters such as NetworkManager and SoundManager?
}

void 
EventManager::unblockEvent(long inEventType) {
	EventEmitter::unblockEvent(inEventType);
// TODO: unblock other singleton emitters such as NetworkManager and SoundManager?
}

#ifndef PDG_NO_EVENT_QUEUE
void 
EventManager::enqueueEvent(long inEventType, UserData* inEventData, EventEmitter* inEmitter) {
 // mutexed for posting events between threads
    std::lock_guard lock(mEventQueueMutex);
    DEBUG_ASSERT(inEventData != 0, "bad event data ptr");
    EventQueueEntry entry(inEventType, inEventData, inEmitter);
    mEventQueue.push(entry);
}

bool 
EventManager::getQueuedEvent(long& outEventType, UserData*& outEventData, EventEmitter*& outEmitter) {
 // mutexed for posting events between threads
    std::lock_guard lock(mEventQueueMutex);
    if (mEventQueue.size() == 0) {
        return false;
    } else {
        EventQueueEntry& evt = mEventQueue.front();
        outEventType = evt.eventType;
        outEventData = evt.userData;
        outEmitter = evt.emitter;
        mEventQueue.pop();
        return true;
    }
}

void
EventManager::RemoveEnqueuedEventsForEmitter(EventEmitter* emitter) {
    RemoveEnqueuedEvents([emitter](EventQueueEntry entry){return entry.emitter==emitter;});
}
void
EventManager::RemoveEnqueuedEvents(std::function<bool(EventQueueEntry)> predicate) {
    std::vector<UserData*> removed;
    {
        std::lock_guard lock(mEventQueueMutex);
        std::queue<EventQueueEntry> retained;
        while(!mEventQueue.empty()) {
            auto entry=mEventQueue.front();mEventQueue.pop();
            if(predicate(entry))removed.push_back(entry.userData);
            else retained.push(entry);
        }
        mEventQueue.swap(retained);
    }
    // Releasing an event can destroy its last Sprite reference and reenter the
    // event manager. Never run ownership callbacks under the queue mutex.
    for(auto* data:removed)if(data)data->release();
}
void
EventManager::RemoveEnqueuedEventsByType(long eventType) {
    RemoveEnqueuedEvents([eventType](EventQueueEntry entry){return entry.eventType==eventType;});
}

#endif // PDG_NO_EVENT_QUEUE

EventManager* EventManager::createSingletonInstance() {
	return new EventManager();
}

} // end namespace pdg
