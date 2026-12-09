#include "../../src/sys/joint-solver-budget.h"
#include "pdg/sys/scene.h"
#include "pdg/sys/part.h"
#include "pdg/sys/animatedattributes.h"
#include "pdg/sys/drawing.h"
#include "pdg/sys/inputmanager.h"
#include "pdg/sys/eventmanager.h"
#include "pdg/sys/layergroup.h"
#include "pdg/sys/spritelayer.h"
#include "pdg/sys/sprite.h"
#include "pdg/sys/camera.h"
#include "pdg/sys/initializer.h"
#include "pdg/sys/ieventhandler.h"
#include "pdg/sys/events.h"
#include "pdg/sys/part.h"
#include "pdg/sys/particle.h"
#include "pdg/sys/image.h"
#ifndef PDG_NO_GUI
#include "image-opengl.h"
#include "pdg/sys/port.h"
#endif
#include <cstring>
#include <functional>
#include "pdg-main.h"
#include "spritemanager.h"
#include <cmath>
#include <iostream>
#include <stdexcept>
namespace pdg {
bool Initializer::allowHorizontalOrientation() throw(){return true;}
bool Initializer::allowVerticalOrientation() throw(){return true;}
const char* Initializer::getAppName(bool) throw(){return "Scene tests";}
const char* Initializer::getMainResourceFileName() throw(){return nullptr;}
bool Initializer::installGlobalHandlers() throw(){return false;}
bool Initializer::getGraphicsEnvironmentDimensions(Rect,Rect,long& width,long& height,uint8& depth) throw(){width=height=1;depth=32;return false;}
}
namespace {
void check(bool value,const char* message){if(!value)throw std::runtime_error(message);}
void checkNear(double value,double expected){check(std::abs(value-expected)<.0001,"Unexpected scene simulation value");}
class Count : public pdg::IEventHandler {
public:int count=0;
    bool handleEvent(pdg::EventEmitter*,long,void*) noexcept override{++count;return true;}
};
#include "scene-collision-query-tests.inc"
#include "scene-camera-pointer-tests.inc"
#include "scene-pointer-routing-tests.inc"
}
static pdg::detail::JointSolverBudget::Clock::time_point solverNow;
static int solverClockReads=0;
static auto solverClock()->pdg::detail::JointSolverBudget::Clock::time_point {++solverClockReads;return solverNow;}
static void solverBudgetChecks() {
    using namespace pdg::detail;using namespace std::chrono;
    {
        JointSolverBudget untimed(0,solverClock);JointSolverStep step;
        check(!untimed.exhausted() && solverClockReads==0,"Deterministic solver mode never reads the clock");
    }
    JointSolverBudget frame(2,solverClock);
    {JointSolverStep step;solverNow+=milliseconds(1);check(!frame.exhausted(),"First physics substep has budget remaining");}
    {JointSolverStep step;solverNow+=milliseconds(2);check(frame.exhausted(),"Substeps share one frame budget");}
    check(frame.spent==3,"Only physics-step time is charged");
    {JointSolverBudget nested(10,solverClock);check(!jointSolverBudgetExhausted(),"Nested Scene update has an independent budget");}
    check(jointSolverBudgetExhausted(),"Nested update restores its parent's budget");
}
int main(){
    using namespace pdg;
    try{
        check(main_initManagers()==0,"Initialize managers");
        solverBudgetChecks();
        collisionQueryChecks();
        cameraPointerChecks();
#ifndef PDG_NO_GUI
        pointerRoutingChecks();
#endif
        Scene game,ui;game.setManual(true);ui.setManual(true);
        Scene::advanceAll();check(!game.isDisposed(),"Host pump preserves stack scene lifetime");
        auto* l=game.createSpriteLayer();auto* hud=ui.createSpriteLayer();
        auto* player=l->createSprite();auto* indicator=hud->createSprite();
        player->setMovement(100,0);indicator->setMovement(20,0);
        auto* counter=new Count();counter->addRef();game.addHandler(counter,eventType_Timer);
        game.startTimer(7,100,false);game.advance(.1);ui.advance(.1);game.pause();
        for(int i=0;i<5;++i){game.advance(.1);ui.advance(.1);}
        checkNear(player->getLocation().x,10);checkNear(indicator->getLocation().x,12);check(counter->count==1,"Gameplay timer paused");
        game.resume();game.advance(.1);checkNear(player->getLocation().x,20);check(counter->count==2,"Gameplay timer resumed");
        game.pauseTimer(7);game.pause();game.resume();game.advance(.1);check(counter->count==2,"Scene resume preserves timer-local pause");
        game.getCamera()->setMovement(10,0);game.advance(.1);checkNear(game.getCamera()->getLocation().x,1);
        game.pause();game.advance(.1);checkNear(game.getCamera()->getLocation().x,1);game.resume();
        check(l->getEffectiveCamera()==game.getCamera(),"Scene camera inherited");
        game.removeLayer(l);check(l->getNthSprite(0)==player,"Detach keeps sprite alive");
        game.dispose();ui.addLayer(l);ui.advance(.1);checkNear(player->getLocation().x,50);ui.disposeLayer(l);
        check(ui.getLayerCount()==1,"disposeLayer preserves HUD layer");counter->release();
        Scene fixed;fixed.setManual(true);fixed.setFixedStep(1.0/60);fixed.setInterpolation(true);
        fixed.advance(.1);check(fixed.getTick()==6,"Fixed clock retains fractional precision");checkNear(fixed.getSimulationTime(),.1);
        auto* interpolated=fixed.createSpriteLayer()->createSprite();interpolated->setMovement(60,0);
        fixed.advance(1.0/60+.5/60);checkNear(interpolated->getLocation().x,1);
        checkNear(fixed.presentationTransform(interpolated).transformPoint(interpolated->getLocation()).x,.5);
        fixed.pause();checkNear(fixed.presentationTransform(interpolated).transformPoint(interpolated->getLocation()).x,.5);
        interpolated->setLocation(10,0);checkNear(fixed.presentationTransform(interpolated).transformPoint(interpolated->getLocation()).x,10);
        fixed.resume();fixed.setInterpolation(false);fixed.setFixedStep(1.0/60);
        fixed.pause();fixed.advance(10);fixed.resume();fixed.advance(1.0/60);check(fixed.getTick()==8,"Pause adds no debt");
        Scene subscriber,source;subscriber.setManual(true);source.setManual(true);
        auto* external=new Count();external->addRef();subscriber.subscribe(source,external,eventType_Timer);
        source.startTimer(1,10,false);source.advance(.01);check(external->count==1,"Scene subscription receives source events");
        subscriber.dispose();source.advance(.01);check(external->count==1,"Disposal disconnects subscription");external->release();
#ifdef PDG_USE_CHIPMUNK_PHYSICS
        Scene physics,next;physics.setManual(true);next.setManual(true);
        auto* pl=physics.createSpriteLayer();pl->setUseChipmunkPhysics(true);auto* body=pl->createSprite();
        body->setupPhysicsBody().setVelocity(Vector(20,0));physics.advance(.1);double x=body->getLocation().x;
        physics.pause();next.advance(.1);physics.advance(.1);checkNear(body->getLocation().x,x);
        auto* oldWorld=pl->getSpace();physics.removeLayer(pl);check(pl->getSpace()!=oldWorld,"Detached layer has unstepped storage world");
        next.addLayer(pl);next.advance(.1);check(body->getLocation().x>x,"Transferred body resumes in destination scene");
#endif
#ifdef PDG_USE_CHIPMUNK_PHYSICS
        Scene groupedSource,groupedDestination;groupedSource.setManual(true);groupedDestination.setManual(true);
        auto* left=groupedSource.createSpriteLayer();auto* right=groupedSource.createSpriteLayer();auto* outside=groupedSource.createSpriteLayer();
        for(auto* layer:{left,right,outside})layer->setUseChipmunkPhysics(true);
        auto* sa=left->createSprite();auto* sb=right->createSprite();auto* sc=outside->createSprite();sb->setLocation(20,0);sc->setLocation(40,0);
        auto* ba=static_cast<cpBody*>(sa->setupPhysicsBody().nativeBody());auto* bb=static_cast<cpBody*>(sb->setupPhysicsBody().nativeBody());auto* bc=static_cast<cpBody*>(sc->setupPhysicsBody().nativeBody());
        auto* internalJoint=cpPinJointNew(ba,bb,cpvzero,cpvzero);auto* externalJoint=cpPinJointNew(bb,bc,cpvzero,cpvzero);auto* original=left->getSpace();cpSpaceAddConstraint(original,internalJoint);cpSpaceAddConstraint(original,externalJoint);
        auto* terrain=groupedSource.createLayerGroup();terrain->addLayer(left);terrain->addLayer(right);
        bool rejected=false;try{groupedSource.removeLayerGroup(terrain);}catch(const std::logic_error&){rejected=true;}
        check(rejected&&groupedSource.getLayerCount()==3&&left->getSpace()==original,"Cross-group links reject transfer before mutation");
        cpSpaceRemoveConstraint(original,externalJoint);cpConstraintFree(externalJoint);
        groupedSource.removeLayerGroup(terrain);check(left->getSpace()==right->getSpace()&&left->getSpace()!=original,"Detached group shares isolated storage world");check(cpSpaceContainsConstraint(left->getSpace(),internalJoint),"Internal group joint survives detachment");
        groupedDestination.addLayerGroup(terrain);terrain->release();check(left->getSpace()==right->getSpace()&&cpSpaceContainsConstraint(left->getSpace(),internalJoint),"Whole group joint survives scene adoption");
        cpSpaceRemoveConstraint(left->getSpace(),internalJoint);cpConstraintFree(internalJoint);
#endif
        {
            Scene budgetScene;check(budgetScene.getPhysicsSolverBudget()==0,"Scene solver timing is disabled by default");
            budgetScene.setPhysicsSolverBudget(2.5);checkNear(budgetScene.getPhysicsSolverBudget(),2.5);
            bool invalidBudget=false;try{budgetScene.setPhysicsSolverBudget(-1);}catch(const std::invalid_argument&){invalidBudget=true;}
            check(invalidBudget && budgetScene.getPhysicsSolverBudget()==2.5,"Invalid solver budget preserves current setting");
            Scene source,destination;source.setManual(true);destination.setManual(true);
            auto* layer=source.createSpriteLayer();layer->setUseChipmunkPhysics(false);
            auto* targetLayer=destination.createSpriteLayer();targetLayer->setUseChipmunkPhysics(false);
            Animated<> value;value.moveTo(pdg::Point(10,0),1,linearTween);source.addAnimated(value);source.addAnimated(value);
            source.advance(.2);checkNear(value.getLocation().x,2);
            bool rejected=false;try{destination.addAnimated(value);}catch(const std::logic_error&){rejected=true;}
            check(rejected,"Standalone object cannot use two Scene clocks");source.removeAnimated(value);
            auto* troupe=layer->createTroupe();troupe->add(value);source.advance(.2);checkNear(value.getLocation().x,4);
            auto* sprite=layer->createSprite();auto* part=sprite->createPart("gun");troupe->add(*part);
            check(troupe->getNthMember(0)==&value,"Troupe preserves direct insertion order");
            check(troupe->getNthMember(1)==part,"Troupe exposes concrete Part member");
            check(!troupe->getNthMember(-1)&&!troupe->getNthMember(2),"Troupe invalid indices return null");
            troupe->setLayer(targetLayer);check(sprite->getLayer()==targetLayer,"Part Troupe transfers its Sprite");
            source.advance(.1);checkNear(value.getLocation().x,4);destination.advance(.1);checkNear(value.getLocation().x,5);
            layer->addSprite(sprite);check(!troupe->contains(*part),"Independent Scene transfer removes Part membership");
            AnimatedAttributes<> appearance;
            auto drawing=std::unique_ptr<Drawing>(Drawing::create());
            auto element=std::unique_ptr<ElementRef>(drawing->addRect(pdg::Rect(0,0,10,10),Attributes()));element->setLiveAttributes(appearance);part->setDrawing(*drawing);
            appearance.moveTo(pdg::Point(10,0),1,linearTween);source.advance(.1);checkNear(appearance.getLocation().x,1);
            auto* other=targetLayer->createSprite()->createPart("other");rejected=false;
            try{other->setDrawing(*drawing);}catch(const std::logic_error&){rejected=true;}
            check(rejected&&!other->hasContent(),"Conflicting Drawing attachment is atomic");
        }
        std::cout<<"Scene lifecycle, timers, HUD, camera, fixed-step and physics checks passed\n";
        return 0;
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
