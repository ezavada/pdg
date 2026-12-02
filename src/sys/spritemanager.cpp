#include "rig-profile.h"
#include "joint-solver-budget.h"
// -----------------------------------------------
// spritemanager.cpp
//
// sprite manager functionality
//
// Written by Ed Zavada, 2009-2012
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
#include "pdg/sys/layergroup.h"
#include "pdg/sys/animationcontroller.h"
#include <stdexcept>
#include <map>
#include <set>
#include <tuple>
#include <memory>
#include <cmath>
#include <algorithm>
#include "pdg/sys/animationphysics.h"

#include "pdg/sys/sprite.h"
#include "pdg/sys/spritelayer.h"
#include "pdg/sys/camera.h"
#include "pdg/sys/particle.h"
#ifndef PDG_NO_SOUND
#include "pdg/sys/sound.h"
#endif
#include "pdg/sys/tilelayer.h"
#include "pdg/sys/os.h"

#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
#include "pdg_script_interface.h"
#endif

#ifndef PDG_NO_GUI
#include "pdg/sys/port.h"
#include "pdg/sys/graphicsmanager.h"
#endif

#include "spritemanager.h"
#include "pdg/sys/scene.h"

//#define PDG_DEBUG_CHIPMUNK

#ifdef PDG_DEBUG_CHIPMUNK
#define CHIPMUNK_DEBUG_ONLY(_expression) _expression
#else
#define CHIPMUNK_DEBUG_ONLY(_expression)
#endif

#define SPRITE_LAYER_TIMER_ID -1234031
#define SPRITE_TIMER_INTERVAL_MS 10  // 100 fps for sprite animation

//#define SPRITE_IGNORE_ANIMATION_TIMER_DRIFT

namespace pdg {
SpriteManager* SpriteManager::sDefault=nullptr;
namespace {
// One contiguous snapshot avoids allocating a shared_ptr control block for
// every Sprite on every tick, while retaining objects across helper callbacks.
template<class T> struct RetainedFrame {
    std::vector<T*> items;
    void add(T* value) { items.push_back(value); value->addRef(); }
    ~RetainedFrame() { for (auto* value : items) value->release(); }
};

// Event and draw helpers may request layer removal during traversal. Keep all
// traversed layers alive until the outermost update/draw returns, with or
// without physics enabled. Nested dispatch cannot clear an outer guard.
struct LayerTraversalScope {
    SpriteManager& manager;
    explicit LayerTraversalScope(SpriteManager& value) : manager(value) {
        ++manager.mLayerUpdateDepth;
    }
    ~LayerTraversalScope() { manager.finishLayerTraversal(); }
};
}
void SpriteManager::finishLayerTraversal() {
    if (--mLayerUpdateDepth) return;
    auto pending = std::move(mDeferredLayerCleanup);
    mDeferredLayerCleanup.clear();
    for (auto* doomed : pending) {
        // Releasing one layer can also remove a later queued layer.
        auto* alive = mFirstLayer;
        while (alive && alive != doomed) alive = alive->mNextLayer;
        if (alive) cleanupLayer(alive);
    }
}



#ifdef PDG_USE_CHIPMUNK_PHYSICS

namespace { std::map<cpBody*,Sprite*> rootBodyOwners; }
void SpriteManager::registerBody(cpBody* body,Sprite* sprite){if(sprite)rootBodyOwners[body]=sprite;else rootBodyOwners.erase(body);}
Sprite* SpriteManager::bodyOwner(cpBody* body){
    if(auto* rig=RigPhysicsRig::find(body))return static_cast<Sprite*>(rig->owner);
    auto found=rootBodyOwners.find(body);return found==rootBodyOwners.end()?nullptr:found->second;
}
void SpriteManager::stepRigPhysics(double elapsed) {
    LayerTraversalScope traversal(*this);
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    const auto hasDynamicJoinedBodies=[](const Sprite* sprite) {
        bool rig=false;
#ifdef PDG_SPRITER_SUPPORT
        rig=bool(sprite->mRigPhysics);
#endif
        const auto joined=[](const PhysicsBody& body){return body.getMode()==physicsBody_Dynamic &&
            (body.getJointCount()>0 || body.getConstraintCount()>0);};
        if(joined(sprite->physics))return true;
        return std::any_of(sprite->mParts.begin(),sprite->mParts.end(),[&](const Part* part) {
            return part->physics.getMode()==physicsBody_Dynamic && (rig || joined(part->physics));
        });
    };
    // All articulated bodies share stable steps, whether authored directly or
    // activated from a rig. Controlled rigs resample targets on fine substeps;
    // free ragdolls bound impact sampling and correct remaining error later.
    ms_delta maxRigStep=SPRITE_TIMER_INTERVAL_MS;
    bool articulated=false;
    if(elapsed>1) {
        for(auto* layer=mFirstLayer;layer;layer=layer->mNextLayer)
            if(layer->mUseChipmunkPhysics)
                for(auto* sprite=layer->mFirstSprite;sprite;sprite=sprite->mNextSprite)
                    if(hasDynamicJoinedBodies(sprite)) {
                        articulated=true;
                        const auto count=std::count_if(sprite->mParts.begin(),sprite->mParts.end(),[](const Part* part){return part->physics.isPresent();});
                        bool freeRig=false;
#ifdef PDG_SPRITER_SUPPORT
                        freeRig=sprite->mRigPhysics && sprite->getRigPhysicsMode()==rigPhysics_Dynamic;
#endif
                        if(freeRig) {
                            maxRigStep=std::min(maxRigStep,ms_delta(5));
                            continue; // Avoid the former 1 ms high-speed resampling.
                        }
                        if(count>8)maxRigStep=std::min(maxRigStep,ms_delta(5));
                        const auto angularStep=[&](const PhysicsBody& body) {
                            const double speed=std::abs(body.getAngularVelocity());
                            if(speed>0)maxRigStep=std::min(maxRigStep,
                                ms_delta(std::max(1.0,std::min(double(maxRigStep),std::floor(20.0/speed)))));
                        };
                        if(sprite->physics.isPresent())angularStep(sprite->physics);
                        for(auto* part:sprite->mParts)if(part->physics.isPresent())angularStep(part->physics);
                    }
    }
    if(articulated && elapsed>maxRigStep) {
#ifdef PDG_SPRITER_SUPPORT
        // Free bodies do not track the desired pose. Evaluate that pose once
        // with the full frame delta, then reuse it during collision substeps.
        RetainedFrame<Sprite> freeSprites;
        for(auto* layer=mFirstLayer;layer;layer=layer->mNextLayer)
            if(layer->mUseChipmunkPhysics && layer->mAnimating)
                for(auto* sprite=layer->mFirstSprite;sprite;sprite=sprite->mNextSprite)
                    if(sprite->mRigPhysics && sprite->getRigPhysicsMode()==rigPhysics_Dynamic && !sprite->mAnimationPrepared)
                        freeSprites.add(sprite);
        for(auto* sprite:freeSprites.items)if(sprite->mLayer && !sprite->mAnimationPrepared) {
            sprite->advanceAnimation(elapsed);
            sprite->mAnimationPrepared=sprite->mLayer!=nullptr;
        }
#endif
        const unsigned count=unsigned(std::ceil(elapsed/maxRigStep));
        for(unsigned n=0;n<count;++n)stepRigPhysics(elapsed/count);
        return;
    }
#endif
    RetainedFrame<Sprite> sprites;
    RetainedFrame<Particle> particles;
    RetainedFrame<PhysicsBody> bodies;
    for (auto* layer=mFirstLayer; layer; layer=layer->mNextLayer) {
        if (!layer->mUseChipmunkPhysics) continue;
        for (auto* sprite=layer->mFirstSprite; sprite; sprite=sprite->mNextSprite) {
            sprites.add(sprite);
            auto capture = [&](PhysicsBody& body) {
                if (body == PhysicsBody::NoPhysics) return;
                bodies.add(&body);
                body.beginKinematicStep();
            };
            capture(sprite->physics);
            for (auto* part : sprite->mParts) { part->syncPhysicsSolver(); if (!part->mRigPhysicsBody) capture(part->physics); }
        }
    }
    for (auto* layer=mFirstLayer; layer; layer=layer->mNextLayer) {
        if (!layer->mUseChipmunkPhysics) continue;
        for (auto* particle : layer->mParticles) {
            particles.add(particle); particle->syncPhysicsSolver();
            if (particle->physics.isPresent()) { bodies.add(particle->physics.operator->()); particle->physics->beginKinematicStep(); }
        }
    }
    const double seconds=double(elapsed)/1000.0;
    for (auto* layer=mFirstLayer; layer; layer=layer->mNextLayer)
        if (layer->mUseChipmunkPhysics) layer->advanceParticles(seconds);
    for (auto* sprite : sprites.items) {
        if (!sprite->mLayer) continue;
        bool preparedFree=false;
        preparedFree=sprite->mAnimationPrepared && sprite->mRigPhysics && sprite->getRigPhysicsMode()==rigPhysics_Dynamic;
        if (sprite->mLayer->mAnimating && !preparedFree) {
            sprite->advanceAnimation(elapsed);
            sprite->mAnimationPrepared=sprite->mLayer != nullptr;
        }
        try { sprite->prepareRigPhysics(elapsed); }
        catch (const std::exception& error) { sprite->mAnimationRigError=error.what(); sprite->releaseRigPhysics(); }
    }
    // Resolve all mounts after independent clips, before collecting world targets.
    for (auto* sprite : sprites.items)
        if (sprite->mLayer && !sprite->mAttachmentPart) {detail::RigProfile::Scope profile(detail::RigProfile::Attachments);sprite->updatePartAttachments();}
    for (auto* body : bodies.items) body->prepareKinematicStep(seconds);
    if (seconds>0) {
        std::vector<PhysicsBody*> constraintBodies;
        {detail::RigProfile::Scope bodyProfile(detail::RigProfile::BodyPrepare);
        for (auto* layer=mFirstLayer; layer; layer=layer->mNextLayer)
            for (auto* sprite=layer->mFirstSprite; sprite; sprite=sprite->mNextSprite) {
                if (sprite->physics != PhysicsBody::NoPhysics) {
                    sprite->physics->prepareWorldStep(seconds);
                    constraintBodies.push_back(sprite->physics.operator->());
                }
                for (auto* part : sprite->mParts) {
                    part->syncPhysicsSolver();
                    if (part->physics != PhysicsBody::NoPhysics) {
                        part->physics->prepareWorldStep(seconds);
                        constraintBodies.push_back(part->physics.operator->());
                    }
                }
            }
        for (auto* particle : particles.items) if (particle->mLayer && particle->physics.isPresent()) {
            particle->physics->prepareWorldStep(seconds);
            constraintBodies.push_back(particle->physics.operator->());
        }
        }
        for(auto* layer=mFirstLayer;layer;layer=layer->mNextLayer) {
            detail::RigProfile::Scope profile(detail::RigProfile::Colliders);
            layer->prepareColliders(layer->mUseChipmunkPhysics ? mSpace : nullptr);
        }
        RetainedFrame<PhysicsBody> constraintLease;for(auto* body:constraintBodies)constraintLease.add(body);
        PhysicsBody::prepareConstraints(constraintBodies);
        const int savedIterations=cpSpaceGetIterations(mSpace);
#ifdef PDG_USE_CHIPMUNK_PHYSICS
        // Driven chains propagate target impulses within the step. Free
        // ragdolls use the normal world passes and carry residual error onward.
        int iterations=savedIterations;
        for(auto* sprite:sprites.items)
            if(sprite->mLayer && hasDynamicJoinedBodies(sprite)
            ) {
                int required=std::min(64,8+2*int(std::count_if(sprite->mParts.begin(),sprite->mParts.end(),[](const Part* part){return part->physics.isPresent();})));
#ifdef PDG_SPRITER_SUPPORT
                if(sprite->mRigPhysics && sprite->getRigPhysicsMode()==rigPhysics_Dynamic)required=32;
#endif
                iterations=std::max(iterations,required);
            }
        cpSpaceSetIterations(mSpace,iterations);
#endif
        {detail::RigProfile::Scope profile(detail::RigProfile::World);
            detail::RigProfile::add(detail::RigProfile::Substeps);
            detail::RigProfile::maximum(detail::RigProfile::MaxSubstepUs,std::uint64_t(seconds*1e6));
            detail::RigProfile::add(detail::RigProfile::WorldPasses,cpSpaceGetIterations(mSpace));
            if(detail::RigProfile::enabled())cpSpaceEachConstraint(mSpace,[](cpConstraint*,void*){detail::RigProfile::add(detail::RigProfile::Constraints);},nullptr);
            detail::JointSolverStep solverStep;cpSpaceStep(mSpace,seconds);}
        cpSpaceSetIterations(mSpace,savedIterations);
        {detail::RigProfile::Scope profile(detail::RigProfile::FinishJoints);PhysicsBody::finishNativeJoints(constraintBodies,seconds);}
    }
    // Observe solved velocities before restoring temporary kinematic sweep rates.
    // Break callbacks run outside cpSpaceStep, where topology edits are safe.
    if (seconds > 0) {
        std::vector<PhysicsBody*> monitored;
        for (auto* sprite : sprites.items) if (sprite->mLayer) {
            if (sprite->physics.getBreakAngularSpeed() > 0) monitored.push_back(sprite->physics.operator->());
            for (auto* part : sprite->mParts) if (part->physics.getBreakAngularSpeed() > 0) monitored.push_back(part->physics.operator->());
        }
        for (auto* particle : particles.items) if (particle->mLayer && particle->physics.getBreakAngularSpeed() > 0)
            monitored.push_back(particle->physics.operator->());
        PhysicsBody::checkBreakAngularSpeeds(monitored);
    }
    for (auto* body : bodies.items) body->finishKinematicStep();
    for (auto* particle : particles.items) {
        if (particle->mLayer && particle->physics.isPresent()) particle->physics->publishWorldStep();
        // A shared physics world may substep several times before animateLayer.
        // Sample each solved step, not just the final one of the display frame.
        if (particle->mLayer) particle->finishTrailStep();
    }
    for (auto* sprite : sprites.items) {
        if (!sprite->mLayer) continue;
        if (sprite->physics != PhysicsBody::NoPhysics) sprite->physics->publishWorldStep();
        try { sprite->publishRigPhysics(); }
        catch (const std::exception& error) { sprite->mAnimationRigError=error.what(); sprite->releaseRigPhysics(); }
        sprite->refreshPartPhysics();
        sprite->finishRigPhysics();
    }
    for (auto* sprite : sprites.items)
        if (sprite->mLayer && !sprite->mAttachmentPart) {detail::RigProfile::Scope profile(detail::RigProfile::Attachments);sprite->updatePartAttachments();}
}

cpBool
SpriteManager::ChipmunkSpriteCollisionBeginFunc(cpArbiter *arb, struct cpSpace *space, void *data) {
    // TODO: deal with Sensors, which will never generate the PostSolve callback
    //     if (cpShapeGetSensor())

    // Get pointers to the two bodies in the collision pair and define local variables for them.
    // Their order matches the order of the collision types passed
    // to the collision handler this function was defined for
    CP_ARBITER_GET_BODIES(arb, sprite1, sprite2);
    Sprite* s1 = bodyOwner(sprite1);
    if(!s1)return false;
    Sprite* s2 = bodyOwner(sprite2);
    if (!s2) return false;
	if (!s2 || !s1->mLayer || !s2->mLayer) {
		CHIPMUNK_DEBUG_ONLY(OS::_DOUT("SpriteManager::ChipmunkSpriteCollisionBeginFunc s1->mLayer or s2->mLayer is null, skipping"));
		return false;
	}
	if (SpriteLayer::getLayer(s1->mLayer->layerId) != s1->mLayer) {
		CHIPMUNK_DEBUG_ONLY(OS::_DOUT("SpriteManager::ChipmunkSpriteCollisionBeginFunc s1->mLayer is invalid, skipping"));
		return false;
	}
	if (SpriteLayer::getLayer(s2->mLayer->layerId) != s2->mLayer) {
		CHIPMUNK_DEBUG_ONLY(OS::_DOUT("SpriteManager::ChipmunkSpriteCollisionBeginFunc s2->mLayer is invalid, skipping"));
		return false;
	}
    // same layer, okay to collide
	bool canCollide =  (s1->mLayer == s2->mLayer);
	if (!canCollide) {
		// layer to layer collisions, only between layers specifically marked
		for (std::vector<SpriteLayer*>::iterator itr = s1->mLayer->mCollideLayers.begin(); itr != s1->mLayer->mCollideLayers.end(); itr++) {
			if (s2->mLayer == *itr) {
				canCollide = true;
				break;
			}
		}
    }
	if (!canCollide) {
    	for (std::vector<SpriteLayer*>::iterator itr = s2->mLayer->mCollideLayers.begin(); itr != s2->mLayer->mCollideLayers.end(); itr++) {
       	 	if (s1->mLayer == *itr) {
				canCollide = true;
				break;
			}
		}
    }
    return canCollide;
}

void
SpriteManager::ChipmunkSpriteCollisionPostSolveFunc(cpArbiter *arb, cpSpace *space, void *data) {
    // this is only called if we have approved the collision
    CP_ARBITER_GET_BODIES(arb, sprite1, sprite2);
    Sprite* s1 = bodyOwner(sprite1);
    if(!s1)return;
    Sprite* s2 = bodyOwner(sprite2);
	if (!s2 || !s1->mLayer || !s2->mLayer) {
		CHIPMUNK_DEBUG_ONLY(OS::_DOUT("SpriteManager::ChipmunkSpriteCollisionPostSolveFunc s1->mLayer or s2->mLayer is null, skipping"));
		return;
	}
	if (SpriteLayer::getLayer(s1->mLayer->layerId) != s1->mLayer) {
		CHIPMUNK_DEBUG_ONLY(OS::_DOUT("SpriteManager::ChipmunkSpriteCollisionPostSolveFunc s1->mLayer is invalid, skipping"));
		return;
	}
	if (SpriteLayer::getLayer(s2->mLayer->layerId) != s2->mLayer) {
		CHIPMUNK_DEBUG_ONLY(OS::_DOUT("SpriteManager::ChipmunkSpriteCollisionPostSolveFunc s2->mLayer is invalid, skipping"));
		return;
	}
    cpVect norm = cpArbiterGetNormal(arb);
    cpVect imp = cpArbiterTotalImpulse(arb);
    Vector normal(norm.x, norm.y);
    Vector impulse(imp.x, imp.y);
    cpFloat kineticEnergy = cpArbiterTotalKE(arb);
    const cpFloat dt = cpSpaceGetCurrentTimeStep(space);
    const cpFloat force = dt > 0 ? impulse.vectorLength() / dt : 0;
	CHIPMUNK_DEBUG_ONLY(OS::_DOUT("SpriteManager::ChipmunkSpriteCollisionPostSolveFunc calling notifyCollisionAction sprite"));
    s1->mLayer->notifyCollisionAction(Sprite::action_CollideSprite, s1, normal, impulse, force, kineticEnergy, arb,
		#ifdef PDG_SPRITER_SUPPORT
            RigPhysicsRig::find(sprite1) && s1->getAnimationRig() ? s1->getAnimationRig()->getBone(RigPhysicsRig::find(sprite1)->definition().bodies[RigPhysicsRig::find(sprite1)->bodyIndex(sprite1)].bone).name.c_str() : nullptr,
            RigPhysicsRig::find(sprite2) && s2->getAnimationRig() ? s2->getAnimationRig()->getBone(RigPhysicsRig::find(sprite2)->definition().bodies[RigPhysicsRig::find(sprite2)->bodyIndex(sprite2)].bone).name.c_str() : nullptr,
			cpArbiterIsFirstContact(arb),
		#endif // PDG_SPRITER_SUPPORT
		s2);
}

cpBool
SpriteManager::ChipmunkWallCollisionBeginFunc(cpArbiter *arb, struct cpSpace *space, void *data) {
    // Get pointers to the two bodies in the collision pair and define local variables for them.
    // Their order matches the order of the collision types passed
    // to the collision handler this function was defined for
    CP_ARBITER_GET_BODIES(arb, sprite, wall);

    return true; // if we want this collision to happen
}

void
SpriteManager::ChipmunkWallCollisionPostSolveFunc(cpArbiter *arb, cpSpace *space, void *data) {
}

#endif  // PDG_USE_CHIPMUNK_PHYSICS

#ifndef PDG_NO_GUI
SpriteLayer*
SpriteManager::createSpriteLayer(Port* port) {
    return new SpriteLayer(port);
}

TileLayer*
SpriteManager::createTileLayer(Port* port) {
    return new TileLayer(port);
}
#endif // ! PDG_NO_GUI

SpriteLayer*
SpriteManager::createSpriteLayer() {
    return new SpriteLayer();
}

TileLayer*
SpriteManager::createTileLayer() {
    return new TileLayer();
}

void
SpriteManager::cleanupLayer(SpriteLayer* layer) {
    if (AnimationPipeline::isInsideCallback()) throw std::logic_error("Layer membership cannot change inside an animation modifier");
    if(!layer)return;
    auto* manager=layer->mManager;
    if (!manager) { delete layer; return; }
    if(manager->mLayerUpdateDepth){
        auto& queue=manager->mDeferredLayerCleanup;
        if(std::find(queue.begin(),queue.end(),layer)==queue.end())queue.push_back(layer);
        return;
    }
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(cpSpaceIsLocked(manager->mSpace)){
        cpSpaceAddPostStepCallback(manager->mSpace,[](cpSpace*,void* key,void*){cleanupLayer(static_cast<SpriteLayer*>(key));},layer,nullptr);
        return;
    }
#endif
    delete layer;
}

// add a layer to the end
void SpriteManager::addLayer(SpriteLayer* layer) {
	if (!layer) return;
    if (layer->mManager) throw std::logic_error("Layer is already attached to a manager");
    const auto oldClock=layer->animationMilliseconds();
    layer->mManager=this;layer->mClockDetached=false;
    layer->rebaseFadeClock(oldClock,layer->animationMilliseconds());
	layer->mNextLayer = nullptr;
	if (mFirstLayer == nullptr) {
		mFirstLayer = layer;
		layer->mPrevLayer = nullptr;
		if (!mScene) mTimerMgr->unpauseTimer(SPRITE_LAYER_TIMER_ID);
	} else {
		layer->mPrevLayer = mLastLayer;
		mLastLayer->mNextLayer = layer;
	}
	mLastLayer = layer;  // we are always the new last layer
}

void SpriteManager::removeLayer(SpriteLayer* layer) {
    if (!layer || layer->mManager != this) return;
	// update our first and last layers
	if (layer == mFirstLayer) {
		mFirstLayer = layer->mNextLayer;
	}
	if (layer == mLastLayer) {
		mLastLayer = layer->mPrevLayer;
	}
	// now update the previous and next layers to point to one another
	if (layer->mPrevLayer) {
		layer->mPrevLayer->mNextLayer = layer->mNextLayer;
	}
	if (layer->mNextLayer) {
		layer->mNextLayer->mPrevLayer = layer->mPrevLayer;
	}
	// finally clear our prev and next layers
	layer->mNextLayer = nullptr;
	layer->mPrevLayer = nullptr;
	layer->mDetachedClock=layer->animationMilliseconds();layer->mClockDetached=mScene!=nullptr;
	layer->mManager=nullptr;
	if (nullptr == mFirstLayer && !mScene) {
		mTimerMgr->pauseTimer(SPRITE_LAYER_TIMER_ID);
	}
}

SpriteManager::SpriteManager(EventManager* eventMgr, TimerManager* timerMgr, Scene* scene):
    mScene(scene),
	mEventMgr(eventMgr),
	mTimerMgr(timerMgr),
	mFirstLayer(nullptr),
	mLastLayer(nullptr)
{
	// for now we need these
	DEBUG_ASSERT(mEventMgr, "must have a pdg::EventManager");
	DEBUG_ASSERT(mTimerMgr, "must have a pdg::TimerManager");

	if (!mScene) {
    eventMgr->addHandler(this, eventType_Timer);
	eventMgr->addHandler(this, eventType_PortDraw);
	eventMgr->addHandler(this, eventType_MouseDown);
	eventMgr->addHandler(this, eventType_MouseUp);
	eventMgr->addHandler(this, eventType_MouseMove);
    eventMgr->addHandler(this, eventType_MouseEnter);
    eventMgr->addHandler(this, eventType_MouseLeave);

	timerMgr->startTimer(SPRITE_LAYER_TIMER_ID, SPRITE_TIMER_INTERVAL_MS,
						 timer_Repeating, UserData::makeUserDataFromPointer(this, data_DoNothing) );
    }
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    mSpace = cpSpaceNew();
    cpCollisionHandler* spriteToSpriteHdlr = cpSpaceAddCollisionHandler(mSpace, CP_COLLIDE_TYPE_SPRITE, CP_COLLIDE_TYPE_SPRITE);
    spriteToSpriteHdlr->beginFunc = ChipmunkSpriteCollisionBeginFunc;
    spriteToSpriteHdlr->postSolveFunc = ChipmunkSpriteCollisionPostSolveFunc;
    // Imported physical rigs still own their capsule primitives. Route their
    // contacts with shared Collider shapes through the rig event adapter too.
    auto* rigToCollider = cpSpaceAddCollisionHandler(mSpace, CP_COLLIDE_TYPE_SPRITE, 0x434f4c4c);
    rigToCollider->beginFunc = ChipmunkSpriteCollisionBeginFunc;
    rigToCollider->postSolveFunc = ChipmunkSpriteCollisionPostSolveFunc;

    cpCollisionHandler* spriteToWallHdlr = cpSpaceAddCollisionHandler(mSpace, CP_COLLIDE_TYPE_SPRITE, CP_COLLIDE_TYPE_WALL);
    spriteToWallHdlr->beginFunc = ChipmunkWallCollisionBeginFunc;
    spriteToWallHdlr->postSolveFunc = ChipmunkWallCollisionPostSolveFunc;
#endif

}

SpriteManager::~SpriteManager() {
    if(sDefault==this)sDefault=nullptr;
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    cpSpaceFree(mSpace);
    mSpace = 0;
#endif
}

void SpriteManager::advance(double elapsedMs) {
    detail::RigProfile::Scope updateProfile(detail::RigProfile::Update);
    detail::RigProfile::add(detail::RigProfile::SimulatedUs,std::uint64_t(elapsedMs*1000));
    if (!mFirstLayer) return;
			SpriteLayerInfo evntInfo;
			// Animate all the layers to their position at the next draw loop
			SpriteLayer* layer = mFirstLayer;
            LayerTraversalScope traversal(*this);
			evntInfo.actingLayer = mFirstLayer;
			evntInfo.action = SpriteLayer::action_AnimationStart;
			evntInfo.millisec = OS::getMilliseconds();
			mFirstLayer->postEvent(eventType_SpriteLayer, &evntInfo);

            // Pre-animation handlers may choose this tick's IK/kinematic
            // targets. Deliver them before evaluating or solving any layer.
            for (auto* preparing=mFirstLayer; preparing && (!mScene || !mScene->isDisposed()); preparing=preparing->mNextLayer) {
                SpriteLayerInfo pre;
                pre.actingLayer=preparing; pre.action=SpriteLayer::action_PreAnimateLayer;
                {detail::RigProfile::Scope profile(detail::RigProfile::PreEvents);preparing->postEvent(eventType_SpriteLayer, &pre);}
            }

          #ifdef PDG_USE_CHIPMUNK_PHYSICS
            // Chipmunk docs say it is highly recommended we use a regular step amount,
            // but when we force the amount to a regular step that doesn't correspond
            // to the time it actually took, we get erratic movement. Instead we
            // try to do a lot of simulations with a small step decoupled from the
            // drawing loop and that seems to work well
            if (!mScene || !mScene->isDisposed()) stepRigPhysics(elapsedMs);
          #endif

			layer=mFirstLayer;
			while (layer && (!mScene || !mScene->isDisposed())) {
				{detail::RigProfile::Scope profile(detail::RigProfile::LayerAnimation);layer->animateLayer(elapsedMs);}
				SpriteLayerInfo evntInfo3;
				evntInfo3.actingLayer = layer;
				evntInfo3.action = SpriteLayer::action_PostAnimateLayer;
				{detail::RigProfile::Scope profile(detail::RigProfile::PostEvents);layer->postEvent(eventType_SpriteLayer, &evntInfo3);}
				layer = layer->mNextLayer;
			}
			SpriteLayerInfo evntInfo4;
			evntInfo4.actingLayer = mLastLayer;
			evntInfo4.action = SpriteLayer::action_AnimationComplete;
            if(mLastLayer && (!mScene || !mScene->isDisposed()))mLastLayer->postEvent(eventType_SpriteLayer, &evntInfo4);
#ifndef PDG_NO_SOUND
            if(!mScene)SoundManager::advanceOwnerAudio(elapsedMs/1000);
#endif

}

// return true if completely handled
#ifndef PDG_NO_GUI
namespace {
template<class T> T* pointerObject(const std::weak_ptr<EventEmitter*>& weak) {
    auto life=weak.lock();return life && *life ? dynamic_cast<T*>(*life) : nullptr;
}
Port* pointerPort(const std::weak_ptr<Port*>& weak) {auto life=weak.lock();return life?*life:nullptr;}
struct PointerTarget {
    std::weak_ptr<EventEmitter*> sprite,layer,camera;
    SpriteTouchInfo info{};
    bool consumed=false;
    bool same(const PointerTarget& other) const {
        auto* s=pointerObject<Sprite>(sprite);
        return s && s==pointerObject<Sprite>(other.sprite) &&
            pointerObject<SpriteLayer>(layer)==pointerObject<SpriteLayer>(other.layer) &&
            pointerObject<Camera>(camera)==pointerObject<Camera>(other.camera);
    }
};
struct SpritePointerState {
    std::weak_ptr<Port*> port;
    MouseInfo last{};
    std::vector<PointerTarget> hover;
    std::map<int,std::vector<PointerTarget>> down;
    uint64 revision=0;
};
using SpritePointerKey=std::tuple<Port*,int,uint64>;
std::map<SpritePointerKey,std::shared_ptr<SpritePointerState>>& spritePointers() {
    static std::map<SpritePointerKey,std::shared_ptr<SpritePointerState>> states;return states;
}
}
bool SpriteManager::dispatchPointer(EventEmitter* emitter,long type,void* data,bool scenesOnly,bool refresh) {
    if(!data)return false;
    if((type==eventType_MouseEnter || type==eventType_MouseLeave) &&
       static_cast<MouseTrackingInfo*>(data)->trackingRef!=0)return false;
    const auto mouse=*static_cast<MouseInfo*>(data);
    if(!std::isfinite(mouse.mousePos.x)||!std::isfinite(mouse.mousePos.y))return false;
    auto* port=mouse.port;
    if(!port)port=GraphicsManager::instance().getMainPort();
    if(!port)return false;
    auto& states=spritePointers();
    for(auto it=states.begin();it!=states.end();) {
        if(!pointerPort(it->second->port))it=states.erase(it);else ++it;
    }
    const SpritePointerKey key{port,int(mouse.deviceKind),mouse.deviceKind?mouse.contactId:0};
    auto& entry=states[key];if(!entry){entry=std::make_shared<SpritePointerState>();entry->port=port->mPointerLifetime;}
    auto state=entry;const auto revision=++state->revision;state->last=mouse;state->last.port=port;
    state->last.camera=nullptr; // Never persist borrowed raw camera pointers.

    auto layers=Scene::layersInDrawOrder();
    if(!scenesOnly) {
        std::vector<SpriteLayer*> legacy;
        for(auto* l=instance().mFirstLayer;l;l=l->mNextLayer)legacy.push_back(l);
        legacy.insert(legacy.end(),layers.begin(),layers.end());layers=std::move(legacy);
    }
    // Callback removal/disposal must not destroy traversed managers or layers.
    struct Traversal {
        SpriteManager* manager;Scene* scene;bool retained;
        explicit Traversal(SpriteManager* m):manager(m),scene(m->mScene),retained(scene && scene->refs>0) {
            if(retained)scene->addRef();++manager->mLayerUpdateDepth;
        }
        ~Traversal(){manager->finishLayerTraversal();if(scene){scene->finishDisposal();if(retained)scene->release();}}
    };
    std::vector<std::unique_ptr<Traversal>> guards;std::set<SpriteManager*> guarded;
    auto guard=[&](SpriteLayer* l){if(l && l->mManager && guarded.insert(l->mManager).second)guards.emplace_back(new Traversal(l->mManager));};
    for(auto* l:layers)guard(l);
    for(const auto& old:state->hover)guard(pointerObject<SpriteLayer>(old.layer));
    for(const auto& [button,targets]:state->down)for(const auto& old:targets)guard(pointerObject<SpriteLayer>(old.layer));

    auto deliver=[&](const PointerTarget& target,long touchType,bool cancelled=false) {
        auto* sprite=pointerObject<Sprite>(target.sprite);auto* layer=pointerObject<SpriteLayer>(target.layer);
        auto* camera=pointerObject<Camera>(target.camera);
        if(!sprite || !layer || !camera || sprite->getLayer()!=layer)return false;
        RetainedFrame<Sprite> spriteLease;spriteLease.add(sprite);
        RetainedFrame<Camera> cameraLease;cameraLease.add(camera);
        auto info=target.info;
        if(touchType==Sprite::touch_MouseLeave) {
            static_cast<MouseInfo&>(info)=mouse;
            info.cameraPos=camera->viewToWorld(mouse.mousePos);
            if(layer->getEffectiveCamera()==camera)info.layerPos=layer->portToLayer(mouse.mousePos);
        }
        info.touchType=touchType;info.cancelled=cancelled;
        info.touchedSprite=sprite;info.inLayer=layer;info.camera=camera;info.port=port;
        auto* scene=(layer->mManager ? layer->mManager->mScene : nullptr);
        if((scene && scene->isDisposed()) || (layer->mManager &&
           std::find(layer->mManager->mDeferredLayerCleanup.begin(),layer->mManager->mDeferredLayerCleanup.end(),layer)!=layer->mManager->mDeferredLayerCleanup.end()))return false;
        bool handled=sprite->emitEvent(sprite,eventType_SpriteTouch,&info);
        if(!handled && pointerPort(state->port) && sprite->getLayer()==layer && (!scene || !scene->isDisposed()))
            handled=layer->emitEvent(sprite,eventType_SpriteTouch,&info);
        if(!handled && pointerPort(state->port) && scene && !scene->isDisposed())handled=scene->postEvent(eventType_SpriteTouch,&info,sprite);
        if(!handled && pointerPort(state->port) && sprite->getLayer()==layer && (!scene || !scene->isDisposed()))
            handled=EventManager::instance().postEvent(eventType_SpriteTouch,&info,sprite);
        return handled;
    };
    auto eligible=[&](const PointerTarget& target,bool hover) {
        auto* sprite=pointerObject<Sprite>(target.sprite);auto* layer=pointerObject<SpriteLayer>(target.layer);auto* camera=pointerObject<Camera>(target.camera);
        if(!sprite || !layer || !camera || sprite->getLayer()!=layer || layer->mPort!=port || layer->isHidden() ||
           layer->getEffectiveCamera()!=camera || !camera->canPick())return false;
        if(layer->mManager && std::find(layer->mManager->mDeferredLayerCleanup.begin(),layer->mManager->mDeferredLayerCleanup.end(),layer)!=layer->mManager->mDeferredLayerCleanup.end())return false;
        if(layer->mLayerGroup && !layer->mLayerGroup->isInputEnabled())return false;
        if(auto* scene=(layer->mManager ? layer->mManager->mScene : nullptr);scene && (!scene->isInputEnabled() || (hover && !scene->getHoverEnabled())))return false;
        return hover ? layer->getHoverEnabled() && sprite->wantsMouseOver : sprite->wantsClicks;
    };
    auto oldHover=state->hover;
    const bool leaving=type==eventType_MouseLeave || mouse.cancelled;
    if(leaving) {
        auto oldDown=std::move(state->down);state->down.clear();state->hover.clear();
        for(const auto& [button,targets]:oldDown)for(const auto& old:targets) {
            deliver(old,Sprite::touch_MouseUp,true);if(state->revision!=revision)return false;
        }
        for(const auto& old:oldHover){deliver(old,Sprite::touch_MouseLeave,mouse.cancelled);if(state->revision!=revision)break;}
        if(state->revision==revision)states.erase(key);
        return false;
    }
    std::vector<PointerTarget> interrupted;
    for(auto& [button,targets]:state->down) {
        for(const auto& target:targets)if(!eligible(target,false))interrupted.push_back(target);
        std::erase_if(targets,[&](const auto& target){return !eligible(target,false);});
    }
    for(const auto& target:interrupted){deliver(target,Sprite::touch_MouseUp,true);if(state->revision!=revision)return false;}
    const bool hovering=mouse.deviceKind==0 && (type==eventType_MouseMove || type==eventType_MouseEnter || refresh);
    if(!hovering && type!=eventType_MouseDown && type!=eventType_MouseUp)return false;
    std::vector<PointerTarget> hits;
    for(auto li=layers.rbegin();li!=layers.rend();++li) {
        auto* layer=*li;if(layer->mPort!=port)continue;
        auto* scene=(layer->mManager ? layer->mManager->mScene : nullptr);
        if(hovering && (!layer->getHoverEnabled() || (scene && !scene->getHoverEnabled())))continue;
        auto* camera=layer->getEffectiveCamera();if(!camera)continue;
        for(auto* sprite=layer->mLastSprite;sprite;sprite=sprite->mPrevSprite) {
            if(!(hovering?sprite->wantsMouseOver:sprite->wantsClicks) || !sprite->hitTestInCamera(mouse.mousePos,camera))continue;
            PointerTarget target;target.sprite=sprite->eventLifetime();target.layer=layer->eventLifetime();target.camera=camera->eventLifetime();
            static_cast<MouseInfo&>(target.info)=mouse;
            target.info.camera=camera;target.info.cameraPos=camera->viewToWorld(mouse.mousePos);
            target.info.layerPos=layer->portToLayer(mouse.mousePos);hits.push_back(target);
        }
    }
    auto contains=[](const std::vector<PointerTarget>& list,const PointerTarget& target) {
        return std::find_if(list.begin(),list.end(),[&](const auto& item){return item.same(target);})!=list.end();
    };
    bool handled=false;
    if(hovering) {
        state->hover.clear();
        // Geometric exits precede entry into a new target.
        for(const auto& old:oldHover)if(!contains(hits,old)) {
            deliver(old,Sprite::touch_MouseLeave);
            if(state->revision!=revision)return false;
        }
        for(auto& hit:hits) {
            if(!eligible(hit,true))continue;
            auto previous=std::find_if(oldHover.begin(),oldHover.end(),[&](const auto& old){return old.same(hit);});
            state->hover.push_back(hit);
            bool consumed=false;
            if(previous==oldHover.end())consumed=deliver(hit,Sprite::touch_MouseEnter);
            if(state->revision!=revision)return consumed;
            if(!refresh && eligible(hit,true)){bool moved=deliver(hit,Sprite::touch_MouseMove);consumed|=moved;}
            else if(previous!=oldHover.end())consumed=previous->consumed;
            if(state->revision!=revision)return consumed;
            state->hover.back().consumed=consumed;
            if(consumed){handled=true;break;}
        }
        for(const auto& old:oldHover)if(contains(hits,old) && !contains(state->hover,old)) {
            deliver(old,Sprite::touch_MouseLeave);
            if(state->revision!=revision)return handled;
        }
    } else {
        auto pressed=state->down[mouse.buttonNumber];state->down.erase(mouse.buttonNumber);
        for(const auto& hit:hits) {
            if(!eligible(hit,false))continue;
            if(type==eventType_MouseDown)state->down[mouse.buttonNumber].push_back(hit);
            bool consumed=deliver(hit,type==eventType_MouseDown?Sprite::touch_MouseDown:Sprite::touch_MouseUp);
            if(state->revision!=revision)return consumed;
            if(type==eventType_MouseUp && contains(pressed,hit)) {
                bool clicked=deliver(hit,Sprite::touch_MouseClick);consumed|=clicked;
                if(state->revision!=revision)return consumed;
            }
            if(consumed){handled=true;break;}
        }
    }
    if(mouse.deviceKind && type==eventType_MouseUp && state->revision==revision)states.erase(key);
    return handled;
}
void SpriteManager::refreshPointerHover(Port* port) {
    std::vector<std::shared_ptr<SpritePointerState>> snapshot;
    for(const auto& [key,state]:spritePointers())if(pointerPort(state->port)==port && std::get<1>(key)==0)snapshot.push_back(state);
    for(const auto& state:snapshot){auto mouse=state->last;dispatchPointer(nullptr,eventType_MouseMove,&mouse,false,true);}
}
void SpriteManager::cancelPointerInput() {
    auto snapshot=spritePointers();
    for(const auto& [key,state]:snapshot)if(auto life=state->port.lock();life && *life) {
        auto mouse=state->last;mouse.cancelled=true;dispatchPointer(nullptr,eventType_MouseMove,&mouse);
    }
}
#endif

bool SpriteManager::handleEvent(EventEmitter* inEmitter, long inEventType, void* inEventData) noexcept {
#ifndef PDG_NO_GUI
    if (inEventType==eventType_MouseDown || inEventType==eventType_MouseUp || inEventType==eventType_MouseMove ||
        inEventType==eventType_MouseEnter || inEventType==eventType_MouseLeave) {
        try { return dispatchPointer(inEmitter,inEventType,inEventData); }
        catch(const std::exception& error) { DEBUG_PRINT("Pointer dispatch failed: %s",error.what());return false; }
    }
    if (!mScene && inEventType==eventType_PortDraw && inEventData)
        refreshPointerHover(static_cast<PortDrawInfo*>(inEventData)->port);
#endif
    struct DispatchScenes { bool active; EventEmitter* emitter;long type;void* data;
        ~DispatchScenes(){if(active)Scene::dispatch(emitter,type,data);}
    } dispatch{!mScene && inEventType!=eventType_Timer,inEmitter,inEventType,inEventData};
    if (mScene && (!mScene->isInputEnabled()) && inEventType != eventType_PortDraw) return false;
	if (inEventType == eventType_Timer) {
		//SpriteLayer* layer = dynamic_cast<SpriteLayer*>(mFirstLayer);
		pdg::TimerInfo* infoP = static_cast<TimerInfo*>(inEventData);
		if ((infoP->id == SPRITE_LAYER_TIMER_ID) && (infoP->userData == (void*) this)) {
			if (mFirstLayer == nullptr) return true;  // this is our timer, but we don't have any sprite layers so fully handled

			// time passed since we last animated
          #ifdef SPRITE_IGNORE_ANIMATION_TIMER_DRIFT
			uint32 elapsedMs = SPRITE_TIMER_INTERVAL_MS; // this is how long we told it to take
          #else
			ms_delta elapsedMs = infoP->msElapsed;  // this is the actual time it took
			if (elapsedMs > 100) {
				// 1/10 of a second is more than timer drift. We were probably
				// paused or in the debugger or something. So use the normal timer interval
				elapsedMs = SPRITE_TIMER_INTERVAL_MS;
			}
          #endif

            advance(elapsedMs);

			return true;
		}
	}

	if (mFirstLayer == nullptr) return false;  // we can't do anything further if we don't have any sprite layers

#ifndef PDG_NO_GUI
	if (inEventType == eventType_PortDraw) {
		pdg::PortDrawInfo* infoP = static_cast<PortDrawInfo*>(inEventData);
		Port* mainPort = GraphicsManager::instance().getMainPort();
		auto belongsToPort = [infoP, mainPort](SpriteLayer* layer) {
			return layer && (layer->mPort ? layer->mPort == infoP->port
			                                : infoP->port == mainPort);
		};
		SpriteLayer* firstLayerForPort = nullptr;
		SpriteLayer* lastLayerForPort = nullptr;
		for (SpriteLayer* layer = mFirstLayer; layer; layer = layer->mNextLayer) {
			if (belongsToPort(layer)) {
				if (!firstLayerForPort) firstLayerForPort = layer;
				lastLayerForPort = layer;
			}
		}

		if (firstLayerForPort) {
            LayerTraversalScope traversal(*this);
			SpriteLayerInfo evntInfo;
			evntInfo.actingLayer = firstLayerForPort;
			evntInfo.action = SpriteLayer::action_ErasePort;
			evntInfo.millisec = OS::getMilliseconds();
			bool handled = firstLayerForPort->postEvent(eventType_SpriteLayer, &evntInfo);
			if (!handled && firstLayerForPort->mPort) {
				// erase the port to black
//					firstLayerForPort->mPort->fillRect(firstLayerForPort->mPort->getDrawingArea(), PDG_BLACK_COLOR );
			}

			SpriteLayer* layer = mFirstLayer;

			while (layer && (!mScene || !mScene->isDisposed())) {
				if (belongsToPort(layer)) {
					SpriteLayerInfo evntInfo2;
					evntInfo2.actingLayer = layer;
					evntInfo2.action = SpriteLayer::action_PreDrawLayer;
					layer->postEvent(eventType_SpriteLayer, &evntInfo2);
                    {
                        const auto clip=infoP->port->getClipRect();
                        struct RestoreClip {Port& port;Rect clip;~RestoreClip(){port.setClipRect(clip);}} restore{*infoP->port,clip};
                        if (auto* camera=layer->getEffectiveCamera()) {
                            infoP->port->setClipRect(clip.intersection(camera->getViewport()));
                            infoP->port->queueCameraEffects(camera);
                        }
                        auto* previousCamera=infoP->port->mLayerDrawingCamera;
                        infoP->port->mLayerDrawingCamera=layer->getEffectiveCamera();
                        struct RestoreCamera {Port& port;Camera* previous;~RestoreCamera(){port.mLayerDrawingCamera=previous;}} restoreCamera{*infoP->port,previousCamera};
                        if (infoP->port->mLayerDrawingCamera && infoP->port->mLayerDrawingCamera->isHidden()) {
                            layer=layer->mNextLayer;continue;
                        }
                        try { layer->drawLayer(); }
                        catch (const std::exception& error) { DEBUG_PRINT("Layer drawing failed: %s",error.what()); }
                        catch (...) { DEBUG_PRINT("Layer drawing callback failed"); }
                    }
					SpriteLayerInfo evntInfo3;
					evntInfo3.actingLayer = layer;
					evntInfo3.action = SpriteLayer::action_PostDrawLayer;
					{detail::RigProfile::Scope profile(detail::RigProfile::PostEvents);layer->postEvent(eventType_SpriteLayer, &evntInfo3);}
				}
				layer = layer->mNextLayer;
			}
			SpriteLayerInfo evntInfo4;
			evntInfo4.actingLayer = lastLayerForPort;
			evntInfo4.action = SpriteLayer::action_DrawPortComplete;
			lastLayerForPort->postEvent(eventType_SpriteLayer, &evntInfo4);
			return false; // we didn't completely handle this, others may want to draw
		}
	}
#endif // !PDG_NO_GUI


	return false;
}



SpriteManager* SpriteManager::createSingletonInstance() {
	EventManager* evtMgr = EventManager::getSingletonInstance();
	TimerManager* tmrMgr = TimerManager::getSingletonInstance();
	return new SpriteManager(evtMgr, tmrMgr);
}


} // end namespace pdg
