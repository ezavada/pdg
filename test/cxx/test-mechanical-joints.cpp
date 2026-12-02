#include "test-clock.h"
#include "../../src/sys/joint-solver-budget.h"
#include "pdg/sys/joint.h"
#include "pdg/sys/physicsbody.h"
#include <cmath>
#include <iostream>
#include <stdexcept>
#ifdef PDG_USE_CHIPMUNK_PHYSICS
#include "chipmunk/chipmunk.h"
#endif
using namespace pdg;
#ifdef PDG_USE_CHIPMUNK_PHYSICS
static cpSpace* testSpace;
static int adapterReads=0,adapterWrites=0;
struct TestSolver : PhysicsBody::Solver {
    cpBody* body;
    TestSolver(double mass,double inertia):body(cpBodyNew(mass,inertia)){cpSpaceAddBody(testSpace,body);}
    ~TestSolver(){cpSpaceRemoveBody(testSpace,body);cpBodyFree(body);}
    PhysicsBodyState readState()const override{++adapterReads;auto p=cpBodyGetPosition(body),v=cpBodyGetVelocity(body);return {p.x,p.y,cpBodyGetAngle(body),v.x,v.y,cpBodyGetAngularVelocity(body)};}
    void writeState(const PhysicsBodyState& s)override{++adapterWrites;cpBodySetPosition(body,cpv(s.x,s.y));cpBodySetAngle(body,s.rotation);cpBodySetVelocity(body,cpv(s.velocityX,s.velocityY));cpBodySetAngularVelocity(body,s.angularVelocity);}
    void addForce(double x,double y,double t)override{cpBodyApplyForceAtWorldPoint(body,cpv(x,y),cpBodyGetPosition(body));cpBodySetTorque(body,cpBodyGetTorque(body)+t);}
    void configure(const PhysicsBody& owner)override{cpBodySetType(body,owner.getMode()==physicsBody_Static?CP_BODY_TYPE_STATIC:CP_BODY_TYPE_DYNAMIC);if(owner.getMode()==physicsBody_Dynamic){cpBodySetMass(body,owner.getMass());cpBodySetMoment(body,owner.getMomentOfInertia());}}
    void* nativeBody()const override{return body;}
};
struct Body:PhysicsBody {Body(double mass=1,double inertia=1):PhysicsBody(mass,inertia){attachSolver(std::make_unique<TestSolver>(mass,inertia));}};
#else
using Body=PhysicsBody;
#endif
static void expect(bool v,const char* why){if(!v)throw std::runtime_error(why);}
static void close(double a,double b,double tolerance,const char* why){expect(std::abs(a-b)<tolerance,why);}
static void step(PhysicsBody& a,PhysicsBody& b,double dt){
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    PhysicsBody::prepareConstraints({&a,&b});cpSpaceStep(testSpace,dt);PhysicsBody::solveConstraints({&a,&b},dt);
#else
    pdg_test::PhysicsClock::advance(a, dt);pdg_test::PhysicsClock::advance(b, dt);PhysicsBody::solveConstraints({&a,&b},dt);
#endif
}
struct Response:JointResponseSolver{double effort(const JointCoordinateSample&)override{return 2;}};
static int closureCalls=0;
struct Closure:JointClosureSolver {
    int calls=0;
    std::array<double,3> impulse(const JointClosureSample& sample) override {
        expect(sample.path && sample.coordinates && sample.seconds>0,"Closure receives path and solver context");
        ++calls;++closureCalls;return {0,0,0};
    }
    std::vector<double> saveState()const override{return {double(calls)};}
    void restoreState(const std::vector<double>& state)override{if(state.size()!=1)throw std::invalid_argument("Closure state");calls=int(state[0]);}
};
int main(){try{
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    testSpace=cpSpaceNew();cpSpaceSetIterations(testSpace,30);
#endif
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    {
        Body a,b;b.teleport(pdg::Point(2,0),0);
        auto& j=a.createJoint(b,chipmunk::pinJoint(pdg::Point(),pdg::Point()));
        expect(j.getAttributes().getNativeConstraint()->at(7)==2,"Exact pin captures creation distance");
        expect(a.getJointCount()==1,"Exact primitive has one public Joint owner");
        b.setVelocity(5,2);for(int i=0;i<50;++i)step(a,b,.01);
        auto pa=a.getState(),pb=b.getState();expect(std::abs(std::hypot(pb.x-pa.x,pb.y-pa.y)-2)<.03,"Exact pin uses native distance closure");
        const auto packet=j.getAttributes().encode();expect(JointAttributes::decode(packet).encode()==packet,"Exact primitive survives attribute codec");
        j.resetAttributes(chipmunk::rotaryLimit(-.2,.2));b.setAngularVelocity(4);for(int i=0;i<50;++i)step(a,b,.01);
        expect(b.getState().rotation-a.getState().rotation<.23,"Replacement selects exact rotary limit");
        j.disconnect();expect(a.getJointCount()==0,"Exact native constraint disconnects with Joint");
    }
#else
    {Body a,b;bool rejected=false;try{a.createJoint(b,chipmunk::pivotJoint(pdg::Point(),pdg::Point()));}catch(...){rejected=true;}expect(rejected,"Exact factories cannot silently use Basic");}
#endif
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    {
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(2,0),0);
        auto& joint=a.createJoint(b,hingeJoint(pdg::Point(),pdg::Point(-2,0),PivotMotionAttributes().setLimits(-.2,.3)));
        PhysicsBody::prepareConstraints({&a,&b});
        expect(cpConstraintIsPivotJoint(static_cast<cpConstraint*>(joint.nativeChipmunkConstraint(0))),"Hinge compiles to a stock Chipmunk pivot");
        expect(cpConstraintIsRotaryLimitJoint(static_cast<cpConstraint*>(joint.nativeChipmunkConstraint(1))),"Hinge limits compile to a stock rotary limit");
        expect(joint.nativeChipmunkConstraint(2)==nullptr,"Constraint enumeration ends after the composition");
        b.setAngularVelocity(4);for(int i=0;i<100;++i)step(a,b,.005);
        expect(b.getState().rotation<.31,"Composed native hinge obeys its angular stop");
        joint.updateAttributes(JointAttributes().clearAngleLimits());PhysicsBody::prepareConstraints({&a,&b});
        expect(joint.nativeChipmunkConstraint(1)==nullptr,"Removing angular limits removes only the logical composition component");
        joint.disconnect();
    }
    {
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(3,1),.3);
        auto& joint=a.createJoint(b,armJoint(pdg::Point(2,0),{},pdg::Point(1,1),.3));
        b.setVelocity(0,2);for(int i=0;i<100;++i)step(a,b,.005);
        auto state=b.getState();const double angle=state.rotation-.3;
        close(state.x,1+2*std::cos(angle),.02,"Native arm transforms its body-local anchor x");
        close(state.y,1+2*std::sin(angle),.02,"Native arm transforms its body-local anchor y");
        joint.disconnect();
    }
    {
        // Both aggregate caps must hold across warm-started, variable steps.
        Body a(2,3),b(1,2);b.teleport(pdg::Point(2,1),.4);
        auto& joint=a.createJoint(b,fixedJoint(pdg::Point(2,0)).setMaxForce(2).setMaxTorque(.1));
        b.setVelocity(10,5);b.setAngularVelocity(4);
        for(int i=0;i<30;++i){step(a,b,i%2?.005:.01);const auto d=joint.getDiagnostics();
            expect(d.force<=2+1e-7 && d.torque<=.1+1e-7,"Native composition preserves joint-wide caps across cached impulses");}
        joint.disconnect();
    }
    {
        Body a,b;a.setMode(physicsBody_Static);
        auto& joint=a.createJoint(b,slideJoint(Vector(1,0),SlideAttributes().setLimits(-2,3),pdg::Point(0,1),.2));
        b.teleport(pdg::Point(0,1),.2);b.setVelocity(2,1);b.setAngularVelocity(2);
        for(int i=0;i<300;++i)step(a,b,.005);
        auto state=b.getState();close(state.y,1,.01,"Stock slide preserves its rail");close(state.rotation,.2,.01,"Stock slide preserves its angular lock");
        expect(state.x<=3.02 && state.x>=-2.02,"Stock slide enforces finite travel");
        expect(cpConstraintIsGrooveJoint(static_cast<cpConstraint*>(joint.nativeChipmunkConstraint())),"Slide uses a stock Chipmunk groove");joint.disconnect();
    }
    {
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(100000,0),0);
        auto& joint=a.createJoint(b,slideJoint(Vector(1,0)));b.setVelocity(100,0);
        for(int i=0;i<20;++i)step(a,b,.01);
        close(b.getState().velocityX,100,1e-6,"Unbounded native rail does not expose artificial groove endpoints");joint.disconnect();
    }
    {
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(1,0),0);
        auto& joint=a.createJoint(b,grooveJoint(pdg::Point(),Vector(1,0),3));
        b.setVelocity(1,0);b.setAngularVelocity(2);for(int i=0;i<50;++i)step(a,b,.005);
        close(b.getState().y,0,.01,"Stock groove constrains transverse motion");expect(b.getState().rotation>.4,"Stock groove preserves free rotation");joint.disconnect();
    }
    {
        Body a,b;a.setMode(physicsBody_Static);
        auto motion=PivotMotionAttributes().setSpring(1,200,10).setMotor(2,3).setFriction(1).setMaxEffort(2);
        auto& joint=a.createJoint(b,hingeJoint(pdg::Point(),pdg::Point(),motion));
        for(int i=0;i<30;++i){step(a,b,.005);expect(joint.getDiagnostics().torque<=2+1e-7,"Stock spring, motor and friction share the coordinate effort cap");}
        expect(joint.nativeChipmunkConstraint(3)!=nullptr,"Native response constraints are exposed as composition members");joint.disconnect();
    }
    {
        Body a,b;a.setMode(physicsBody_Static);
        auto& joint=a.createJoint(b,hingeJoint(pdg::Point(),pdg::Point(),PivotMotionAttributes().setMotor(1,10).setRatchet(.2)));
        for(int i=0;i<100;++i)step(a,b,.005);const double before=b.getState().rotation;
        expect(before>.2,"Stock rotary motor advances the ratchet");
        b.setAngularVelocity(-2);for(int i=0;i<40;++i)step(a,b,.005);
        expect(b.getState().rotation>before-.23,"Stock ratchet blocks reverse travel beyond its tooth");joint.disconnect();
    }
    {
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(3,0),0);
        auto& joint=a.createJoint(b,swivelJoint(3));b.setVelocity(0,2);b.setAngularVelocity(1);
        for(int i=0;i<200;++i)step(a,b,.005);
        const auto state=b.getState();close(std::hypot(state.x,state.y),3,.02,"Native swivel preserves connector distance");
        expect(cpConstraintIsPinJoint(static_cast<cpConstraint*>(joint.nativeChipmunkConstraint())),"Swivel uses a stock pin");
        int bodies=0;cpSpaceEachBody(testSpace,[](cpBody*,void* p){++*static_cast<int*>(p);},&bodies);
        expect(bodies==2,"Swivel creates no extra physics bodies");expect(a.getJointCount()==1 && b.getJointCount()==1,"Composition keeps one logical joint");joint.disconnect();
    }
    {
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(3,0),0);
        auto motion=PivotMotionAttributes().setLimits(-.2,.2);
        auto& joint=a.createJoint(b,swivelJoint(3,{}, {},motion));b.setVelocity(0,5);
        for(int i=0;i<200;++i)step(a,b,.005);
        const auto state=b.getState();expect(std::atan2(state.y,state.x)<.23,"Native distance constraints preserve a swivel endpoint sector");
        joint.disconnect();
    }
    {
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(2,0),0);
        auto& joint=a.createJoint(b,slideSwivelJoint(SlideAttributes().setLimits(1,3)));
        b.setVelocity(5,0);for(int i=0;i<100;++i)step(a,b,.005);
        const auto state=b.getState();expect(std::hypot(state.x,state.y)<=3.02,"Native extending swivel enforces reach");
        expect(cpConstraintIsSlideJoint(static_cast<cpConstraint*>(joint.nativeChipmunkConstraint())),"Extending swivel uses a stock slide");joint.disconnect();
    }
    {
        Body a,b;a.setMode(physicsBody_Static);
        JointAttributes complex; complex.addSlide("s1",Vector(1,0),SlideAttributes().setLimits(-1,1)).addPivot("p1",PivotMotionAttributes().setLimits(-.2,.2))
            .addSlide("s2",Vector(0,1),SlideAttributes().setLimits(0,2).setSpring(1,10,2)).addPivot("p2",PivotMotionAttributes().setLimits(-.3,.3)).addSlide("s3",Vector(1,0),SlideAttributes().setLimits(0,1));
        auto& joint=a.createJoint(b,complex);b.setVelocity(20,10);b.setAngularVelocity(3);
        detail::JointSolverBudget budget(0);
        for(int i=0;i<200;++i)step(a,b,.005);
        expect(budget.sweeps==0,"Complex paths do not fall back to PDG physics closure");
        expect(cpConstraintIsSlideJoint(static_cast<cpConstraint*>(joint.nativeChipmunkConstraint())),"SPSPS uses a conservative stock slide approximation");
        const auto state=b.getState();expect(std::hypot(state.x,state.y)<=4.1 && state.rotation<.55,"Complex approximation preserves aggregate reach and angle bounds");
        expect(joint.getState().coordinates.size()==5,"Approximate physics retains the authored coordinate interface");
        int bodies=0;cpSpaceEachBody(testSpace,[](cpBody*,void* p){++*static_cast<int*>(p);},&bodies);expect(bodies==2,"Complex approximation creates no extra bodies");joint.disconnect();
    }
    {
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(2,0),0);
        auto& joint=a.createJoint(b,fixedJoint(pdg::Point(2,0)));step(a,b,.01);
        b.teleport(pdg::Point(2,0),2*std::acos(-1.0));step(a,b,.01);
        close(b.getState().angularVelocity,0,1e-6,"Native angular locks treat a full-turn pose edit as equivalent");joint.disconnect();
    }
    {
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(2,0),0);
        auto& joint=a.createJoint(b,slideSwivelJoint(SlideAttributes().setLimits(1,3)));
        b.setAngularVelocity(20);for(int i=0;i<400;++i)step(a,b,.005);
        const auto before=joint.getState();const auto saved=joint.encodeState();joint.restoreState(saved);step(a,b,.005);
        const auto after=joint.getState();
        close(after.coordinates[2],before.coordinates[2]+.1,.001,"Restoring a native swivel preserves accumulated turns");joint.disconnect();
    }
    {
        detail::JointSolverBudget budget(1);budget.spent=2; // Deterministically expired; no sleeping.
        Body a(2,.1),b(1,1);b.teleport(pdg::Point(2,1),0);
        auto& joint=a.createJoint(b,JointAttributes().addFixed("bar",pdg::Point(2,1)));
        b.setVelocity(0,3);for(int i=0;i<20;++i)step(a,b,.005);
        expect(budget.budgetStops==0,"Stock Chipmunk joints do not enter PDG refinement");
        expect(budget.sweeps==0,"Stock Chipmunk joints do not perform local PDG sweeps");
        expect(joint.getDiagnostics().positionError<.02,"Budget exhaustion retains attachment accuracy");joint.disconnect();
    }
#endif
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    {
        detail::JointSolverBudget budget(0);
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(3,1),0);
        auto& joint=a.createJoint(b,JointAttributes().addFixed("bar",pdg::Point(2,1)));
        step(a,b,.01);
        expect(joint.getDiagnostics().positionError>.1,"Uncontrolled joints retain transient position error across steps");
        for(int i=0;i<80;++i)step(a,b,.01);
        expect(joint.getDiagnostics().positionError<.001,"Deferred correction settles attachment error over later steps");
        expect(budget.sweeps<=81*cpSpaceGetIterations(testSpace)*2,"Uncontrolled joints bound local refinement to two sweeps");
        joint.disconnect();
    }
#endif
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    {
        const auto adapterCost=[](int iterations) {
            Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(2,0),0);
            auto& joint=a.createJoint(b,hingeJoint(pdg::Point(),pdg::Point(-2,0)));
            joint.solvers.setIterations(iterations);b.setVelocity(2,3);
            adapterReads=adapterWrites=0;step(a,b,.01);
            const auto result=std::pair(adapterReads,adapterWrites);joint.disconnect();return result;
        };
        expect(adapterCost(1)==adapterCost(64),"Native iteration count does not multiply body-state adapter traffic");
    }
#endif
    {
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(3,1),0);
        auto definition=hingeJoint(pdg::Point(),pdg::Point(-2,0));definition.setMaxForce(1);
        auto& joint=a.createJoint(b,definition);step(a,b,.01);
        expect(joint.getDiagnostics().saturated && joint.getDiagnostics().force<=1+1e-8,"Joint solver preserves the force cap");
        joint.disconnect();
    }
    {
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(),1);
        JointAttributes definition;definition.addPivot("locked",PivotMotionAttributes().setLimits(0,0)).setMaxForce(0).setMaxTorque(.1);
        auto& joint=a.createJoint(b,definition);step(a,b,.01);
        expect(joint.getDiagnostics().saturated && joint.getDiagnostics().torque<=.1+1e-8,"Joint solver preserves the torque cap");
        joint.disconnect();
    }
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    {
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(2,0),0);
        auto& joint=a.createJoint(b,hingeJoint(pdg::Point(),pdg::Point(-2,0),PivotMotionAttributes().setSpring(0,1,1)));
        b.setVelocity(200,0);step(a,b,.01);
        const auto moving=joint.encodeState();expect(moving.back()==0,"Stock rotary springs do not enter adaptive PDG refinement");
        joint.restoreState(moving);expect(joint.encodeState()==moving,"Stock spring mechanical state survives snapshots");
        detail::JointSolverBudget precisionBudget(1);precisionBudget.spent=2;
        b.setDriveTarget(pdg::Point(2,0),0,100,100);step(a,b,.01);
        expect(joint.encodeState().back()==0,"Explicit drive targets retain precise refinement during fast motion");
        expect(precisionBudget.budgetStops==0,"An expired budget cannot relax an explicit drive target");
        joint.disconnect();
    }
#endif
    {
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(2,0),.8);
        auto& joint=a.createJoint(b,hingeJoint(pdg::Point(),pdg::Point(-2,0),PivotMotionAttributes().setLimits(-.2,.2)));
        joint.solvers.setCorrectionRate(0);b.setAngularVelocity(4);step(a,b,.01);
        expect(b.getState().angularVelocity<1e-4,"A displaced hinge uses the actual body angle to stop outward angular motion");
        joint.disconnect();
    }
    {
        // Equivalent angular branches must not create closure impulses.
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(2,0),2*std::acos(-1.0));
        auto& joint=a.createJoint(b,hingeJoint(pdg::Point(),pdg::Point(-2,0)));
        for(int i=0;i<10;++i)step(a,b,.01);
        const auto state=b.getState();
        close(state.x,2,1e-5,"Full-turn hinge preserves coincident anchors");
        close(state.y,0,1e-5,"Full-turn hinge does not inject translation");
        close(state.angularVelocity,0,1e-5,"Full-turn hinge does not inject rotation");
        joint.disconnect();
    }
    {
        Body a,b;a.setMode(physicsBody_Static);
        auto definition=hingeJoint(pdg::Point(),pdg::Point(),PivotMotionAttributes().setSpring(0,20,0));definition.setJiggle(JiggleAttributes().setLag(.2));
        auto& joint=a.createJoint(b,definition);step(a,b,.01);
        joint.updateAttributes(JointAttributes().setSegmentAttributes("hinge",PivotMotionAttributes().setSpring(1,20,0)));
        step(a,b,.01);
        expect(joint.getDiagnostics().torque>0&&joint.getDiagnostics().torque<3,"Physical spring targets pass through desired-motion lag before effort calculation");
    }
    {
        JointAttributes attributes=hingeJoint();
        attributes.setJiggle(JiggleAttributes().setLag(.2).setTremor(.02,3).setImprecision(.03,2).setSeed(42));
        auto* joint=new Joint(attributes);joint->addRef();
        joint->filterDesired("hinge",0,.01);
        const double delayed=joint->filterDesired("hinge",1,.01);
        expect(delayed<.2,"Joint control lag delays desired motion");
        auto saved=joint->encodeState();auto* copy=new Joint(JointAttributes::decode(attributes.encode()));copy->addRef();copy->restoreState(saved);
        for(int n=0;n<20;++n)expect(std::abs(joint->filterDesired("hinge",1,.01)-copy->filterDesired("hinge",1,.01))<1e-12,"Seeded joint effects continue identically from snapshots");
        joint->updateAttributes(JointAttributes().setAngleLimits(-.1,.1));
        expect(joint->filterDesired("hinge",1,.1)<=.1,"Jiggle obeys updated joint bounds");
        joint->resetJiggle();expect(std::abs(joint->filterDesired("hinge",.05,0)-.05)<1e-12,"Reset reseeds desired control without advancing time");
        joint->release();copy->release();
    }
    {
        auto* pose=new Joint(hingeJoint(pdg::Point(2,0)));pose->addRef();
        expect(pose->isActive() && pose->getBodyA()==PhysicsBody::NoPhysics,"Pose joint exists without bodies");
        pose->updateAttributes(JointAttributes().setAngleLimits(-.2,.3));
        expect(std::abs(pose->getPivotLimits().first+.2)<1e-8,"Pose joint limit patch");
        Body a,b;pose->attachBodies(a,b);
        expect(&a.getJoint(0)==pose && &b.getJoint(0)==pose,"Physical activation preserves joint identity");
        bool rejected=false;try{pose->attachBodies(a,b);}catch(...){rejected=true;}expect(rejected,"Duplicate physical activation rejected");
        pose->detachBodies();expect(pose->isActive() && a.getJointCount()==0 && b.getJointCount()==0,"Physical deactivation retains pose connection");
        auto state=pose->encodeState();pose->restoreState(state);expect(std::abs(pose->getPivotLimits().second-.3)<1e-8,"Pose state continuation preserves limits");
        auto version4=state;version4[0]=4;version4.pop_back();pose->restoreState(version4);
        expect(pose->encodeState()==state,"Version 4 snapshots initialize refinement history safely");
        auto oldState=state;oldState[0]=2;oldState.pop_back();oldState.pop_back();oldState.erase(oldState.begin()+5);pose->restoreState(oldState);
        expect(pose->encodeState()==state,"Previous joint state format remains readable");
        auto highRevision=state;highRevision[2]=9007199254740991.0;
        pose->restoreState(highRevision);
        expect(pose->encodeState()==highRevision,"Joint revisions retain JavaScript-safe integers beyond 32 bits");
        highRevision[2]=9007199254740992.0;rejected=false;
        try{pose->restoreState(highRevision);}catch(const std::invalid_argument&){rejected=true;}
        expect(rejected,"Joint revisions reject integers beyond JavaScript precision");
        pose->disconnect();expect(!pose->isActive(),"Explicit disconnect invalidates pose connection");
        state[5]=1;pose->restoreState(state);expect(pose->isBroken() && !pose->isActive(),"Broken dormant state remains broken after restoration");pose->release();
    }
    {
        JointSolvers::registerClosure("test.closure",[](const std::vector<double>&){return std::make_unique<Closure>();});
        Body a,b;auto& j=a.createJoint(b,JointAttributes().addPivot("hinge"));
        j.solvers.replace("closure","test.closure");j.solvers.setIterations(31);closureCalls=0;step(a,b,.01);
#ifdef PDG_USE_CHIPMUNK_PHYSICS
        expect(closureCalls==31*cpSpaceGetIterations(testSpace),"Native custom closures preserve their per-pass sweep budget");
#else
        expect(closureCalls==31,"Standalone closure uses the requested sweep budget");
#endif
        expect(j.getDiagnostics().error.empty(),"Registered custom closure runs in world solve");
        auto saved=j.encodeState();j.solvers.reset("closure");j.restoreState(saved);
        expect(j.encodeState()==saved && j.solvers.list()[0].implementation=="test.closure","Custom closure and its codec survive restore");
        j.solvers.reset("closure");expect(j.solvers.list()[0].implementation=="pdg.path.v1","Default closure can be restored independently");
    }
    {
        Body a(2,3),b(5,7);b.teleport(pdg::Point(2,0),0);
        auto& j=a.createJoint(b,JointAttributes().addFixed("bar",pdg::Point(2,0)));j.addRef();
        b.applyImpulse(Vector(0,3),pdg::Point(3,0));
        for(int i=0;i<1000;++i)step(a,b,.001);
        auto x=a.getState(),y=b.getState();double c=std::cos(x.rotation),s=std::sin(x.rotation);
        close(y.x-x.x,2*c,.015,"Fixed preserves relative x");close(y.y-x.y,2*s,.015,"Fixed preserves relative y");close(y.rotation,x.rotation,.015,"Fixed preserves relative angle");
        close(2*x.velocityX+5*y.velocityX,0,1e-5,"Linear x momentum conserved");close(2*x.velocityY+5*y.velocityY,3,1e-5,"Linear y momentum conserved");
        expect(a.getJointCount()==1 && b.getJointCount()==1,"Both endpoints own joint");
        j.disconnect();expect(!j.isActive() && a.getJointCount()==0 && b.getJointCount()==0,"Whole-joint disconnect");j.release();
    }
    {
        Body a,b;b.teleport(pdg::Point(1,0),0);auto& j=a.createJoint(b,JointAttributes().addPivot("hinge").setAnchorA(pdg::Point(1,0)));b.setAngularVelocity(2);
        for(int i=0;i<100;++i)step(a,b,.001);
        close(b.getAngularVelocity(),2,1e-5,"Centered pivot permits independent B rotation");expect(j.getDiagnostics().rank==1,"Pivot reports one freedom");
    }
    {
        Body a,b;a.setMode(physicsBody_Static);b.teleport(pdg::Point(2,1),0);
        auto& j=a.createJoint(b,JointAttributes().addPivot("hinge").setAnchorA(pdg::Point(2,1)).setSlotA(Vector(0,1),3));b.setVelocity(0,1);
        for(int i=0;i<500;++i)step(a,b,.001);
        close(b.getState().x,2,.01,"Nonradial slot stays on track");close(b.getState().y,1.5,.01,"Slot allows travel");
        auto ik=JointPath(j.getAttributes()).solveIK({2,3,0},{},j.getState().coordinates);expect(ik.converged,"Slot IK reaches nonradial target");
    }
    {
        Body a,b;b.teleport(pdg::Point(1,0),0);auto& j=a.createJoint(b,JointAttributes().addFixed("bar",pdg::Point(1,0)).setBreakForce(.1));j.addRef();int breaks=0;j.onBreak([&](const JointBreakInfo& info){++breaks;expect(info.joint==&j && info.bodyA==&a && !j.isActive(),"Break notification retains former endpoints");});b.applyImpulse(Vector(0,5));step(a,b,.01);expect(breaks==1,"Break delivered exactly once");expect(j.isBroken()&&!j.isActive(),"Breaking disconnects whole connection");j.release();
    }
    {
        Body a,b;auto& j=a.createJoint(b,JointAttributes().addPivot("angle"));JointSolvers::registerResponse("test.constant",[](const std::vector<double>&){return std::make_unique<Response>();});j.solvers.replace("angle","test.constant");step(a,b,.01);expect(b.getAngularVelocity()>0&&a.getAngularVelocity()<0,"Custom response applies opposing torque");j.solvers.reset("angle");
    }
    {
        Body a,b;auto definition=JointAttributes().addPivot("pivot").setSlotA(Vector(1,0),10).setSlotB(Vector(1,0),10)
            .setSlotAttributesA(SlideAttributes().setSpring(3,10,0)).setSlotAttributesB(SlideAttributes().setSpring(1,10,0));
        auto& j=a.createJoint(b,definition);step(a,b,.001);auto state=j.getState();close(state.coordinates[0],2,.02,"Massless internal slot A reaches force balance");close(state.coordinates[2],2,.02,"Massless internal slot B reaches force balance");
        auto packet=j.encodeState();j.restoreState(packet);expect(j.encodeState()==packet,"Coordinate history snapshot roundtrip");
    }
    {
        Body a,b;a.setMode(physicsBody_Static);auto& j=a.createJoint(b,JointAttributes().addSlide("travel",Vector(1,0),SlideAttributes().setLimits(0,2).setMotor(1,20)));
        for(int i=0;i<100;++i)step(a,b,.001);expect(b.getState().x>.05,"Motor can leave lower travel stop into allowed range");
        j.updateAttributes(JointAttributes().setSegmentAttributes("travel",SlideAttributes().disableMotor().setFriction(5)));b.setVelocity(-.01,0);step(a,b,.001);expect(b.getState().velocityX<=1e-8,"Friction does not reverse velocity");
    }
    std::cout<<"Mechanical joint physics passed\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
