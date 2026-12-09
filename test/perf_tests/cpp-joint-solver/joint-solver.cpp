// Equal-work physics comparison: composed PDG joints, exact PDG wrappers and
// direct Chipmunk primitives. No renderer, script callbacks or rig publication.
#include "pdg/sys/joint.h"
#include "pdg/sys/physicsbody.h"
#include "chipmunk/chipmunk_private.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace pdg;
namespace {
using Clock=std::chrono::steady_clock;
double us(Clock::time_point start){return std::chrono::duration<double,std::micro>(Clock::now()-start).count();}
struct Adapter final:PhysicsBody::Solver {
    cpSpace* space;cpBody* body;
    Adapter(cpSpace* s,double mass,double inertia):space(s),body(cpBodyNew(mass,inertia)){cpSpaceAddBody(space,body);}
    ~Adapter(){cpSpaceRemoveBody(space,body);cpBodyFree(body);}
    PhysicsBodyState readState()const override{auto p=cpBodyGetPosition(body),v=cpBodyGetVelocity(body);return {p.x,p.y,cpBodyGetAngle(body),v.x,v.y,cpBodyGetAngularVelocity(body)};}
    void writeState(const PhysicsBodyState& s)override{cpBodySetPosition(body,cpv(s.x,s.y));cpBodySetAngle(body,s.rotation);cpBodySetVelocity(body,cpv(s.velocityX,s.velocityY));cpBodySetAngularVelocity(body,s.angularVelocity);}
    void addForce(double x,double y,double torque)override{cpBodyApplyForceAtWorldPoint(body,cpv(x,y),cpBodyGetPosition(body));cpBodySetTorque(body,cpBodyGetTorque(body)+torque);}
    void configure(const PhysicsBody& owner)override{cpBodySetType(body,owner.getMode()==physicsBody_Static?CP_BODY_TYPE_STATIC:CP_BODY_TYPE_DYNAMIC);if(owner.getMode()==physicsBody_Dynamic){cpBodySetMass(body,owner.getMass());cpBodySetMoment(body,owner.getMomentOfInertia());}}
    void* nativeBody()const override{return body;}
};
struct Body:PhysicsBody {Body(cpSpace* space,double mass,double inertia):PhysicsBody(mass,inertia){attachSolver(std::make_unique<Adapter>(space,mass,inertia));}};
struct Case {const char* name;int count;bool limits,contacts,unequal;};
void run(const Case& test,const std::string& solver,int passes,int repeat) {
    constexpr double length=10,dt=.005;constexpr int warmup=100,steps=1000;
    auto* space=cpSpaceNew();cpSpaceSetGravity(space,cpv(0,98.1));cpSpaceSetIterations(space,passes);
    const bool raw=solver.starts_with("chipmunk-"),exact=solver=="pdg-exact";
    std::vector<std::unique_ptr<Body>> owned;
    std::vector<PhysicsBody*> bodies;
    std::vector<cpBody*> native;
    std::vector<cpConstraint*> constraints;
    std::vector<std::unique_ptr<cpConstraintClass>> coldClasses;
    std::vector<cpShape*> shapes;
    const auto setupStart=Clock::now();
    for(int i=0;i<=test.count;++i) {
        const double mass=test.unequal && i%2?8:1;
        owned.push_back(std::make_unique<Body>(space,mass,mass*length*length/12));
        auto* body=owned.back().get();body->teleport(pdg::Point(i*length,0),0);if(!i)body->setMode(physicsBody_Static);
        bodies.push_back(body);native.push_back(static_cast<cpBody*>(body->nativeBody()));
        // Mark a driven body without adding a second, unmatched
        // servo. Identical prescribed loads are applied below to every variant.
        if(i && solver=="pdg-joint-driven")body->setDriveTarget(pdg::Point(i*length,0),0,1e6,1e6);
    }
    const auto add=[&](cpConstraint* constraint) {
        cpConstraintSetCollideBodies(constraint,false);
        // Match PDG's .2 positional correction per 5 ms step.
        cpConstraintSetErrorBias(constraint,std::pow(.8,1/dt));
        if(solver=="chipmunk-cold") {
            auto klass=std::make_unique<cpConstraintClass>(*constraint->klass);
            if(cpConstraintIsPivotJoint(constraint))
                klass->applyCachedImpulse=[](cpConstraint* c,cpFloat){reinterpret_cast<cpPivotJoint*>(c)->jAcc=cpvzero;};
            else
                klass->applyCachedImpulse=[](cpConstraint* c,cpFloat){reinterpret_cast<cpRotaryLimitJoint*>(c)->jAcc=0;};
            constraint->klass=klass.get();coldClasses.push_back(std::move(klass));
        }
        constraints.push_back(constraint);cpSpaceAddConstraint(space,constraint);
    };
    for(int i=1;i<=test.count;++i) {
        if(raw) {
            add(cpPivotJointNew2(native[i-1],native[i],cpvzero,cpv(-length,0)));
            if(test.limits)add(cpRotaryLimitJointNew(native[i-1],native[i],-.7,.7));
        } else if(exact) {
            bodies[i-1]->createJoint(*bodies[i],chipmunk::pivotJoint(pdg::Point(),pdg::Point(-length,0)));
            if(test.limits)bodies[i-1]->createJoint(*bodies[i],chipmunk::rotaryLimit(-.7,.7));
        } else {
            auto motion=PivotMotionAttributes();if(test.limits)motion.setLimits(-.7,.7);
            auto& joint=bodies[i-1]->createJoint(*bodies[i],hingeJoint(pdg::Point(),pdg::Point(-length,0),motion));
            if(solver=="pdg-joint-one")joint.solvers.setIterations(1);
        }
        if(test.contacts) {
            auto* shape=cpSegmentShapeNew(native[i],cpv(-length,0),cpvzero,.75);
            cpShapeSetFilter(shape,cpShapeFilterNew(1,CP_ALL_CATEGORIES,CP_ALL_CATEGORIES));
            cpShapeSetFriction(shape,.6);cpSpaceAddShape(space,shape);shapes.push_back(shape);
        }
    }
    if(test.contacts) {
        auto* shape=cpSegmentShapeNew(cpSpaceGetStaticBody(space),cpv(-200,35),cpv(200,35),1);
        cpShapeSetFriction(shape,.6);cpSpaceAddShape(space,shape);shapes.push_back(shape);
    }
    if(!raw)PhysicsBody::prepareConstraints(bodies);
    // Exact wrappers otherwise keep Chipmunk's default bias. Set all native
    // constraints to the same correction as the composed joint before timing.
    cpSpaceEachConstraint(space,[](cpConstraint* c,void*){cpConstraintSetErrorBias(c,std::pow(.8,200));},nullptr);
    const double setup=us(setupStart);
    std::vector<double> samples,prepareSamples,worldSamples,finishSamples;
    double squared=0,peak=0,anglePeak=0,settled=0;int observations=0,settledObservations=0;
    for(int step=0;step<warmup+steps;++step) {
        // One shove followed by settling, using identical body-space loads.
        if(step>=warmup && step<warmup+40) {
            cpBodyApplyForceAtWorldPoint(native.back(),cpv(1500,0),cpBodyGetPosition(native.back()));
            cpBodySetTorque(native.back(),500);
        }
        const auto start=Clock::now();
        if(!raw)PhysicsBody::prepareConstraints(bodies);
        const double prepare=us(start);auto split=Clock::now();
        cpSpaceStep(space,dt);const double world=us(split);split=Clock::now();
        if(!raw)PhysicsBody::finishNativeJoints(bodies,dt);
        const double finish=us(split),total=us(start);
        if(step<warmup)continue;
        samples.push_back(total);prepareSamples.push_back(prepare);worldSamples.push_back(world);finishSamples.push_back(finish);
        for(int i=1;i<=test.count;++i) {
            const auto a=cpBodyGetPosition(native[i-1]),b=cpBodyLocalToWorld(native[i],cpv(-length,0));
            const double gap=cpvlength(cpvsub(a,b)),angle=std::abs(cpBodyGetAngle(native[i])-cpBodyGetAngle(native[i-1]));
            if(!std::isfinite(gap+angle))throw std::runtime_error("Nonfinite physics state");
            squared+=gap*gap;peak=std::max(peak,gap);++observations;
            if(test.limits)anglePeak=std::max(anglePeak,std::max(0.0,angle-.7));
            if(step>=warmup+steps-100){settled+=gap;++settledObservations;}
        }
    }
    const auto mean=[](const auto& values){double sum=0;for(auto value:values)sum+=value;return sum/values.size();};
    std::sort(samples.begin(),samples.end());
    std::cout<<test.name<<','<<solver<<','<<test.count<<','<<passes<<','<<repeat<<','<<setup<<','<<mean(samples)<<','
        <<samples[samples.size()/2]<<','<<samples[size_t(samples.size()*.95)]<<','<<samples.back()<<','
        <<mean(prepareSamples)<<','<<mean(worldSamples)<<','<<mean(finishSamples)<<','<<std::sqrt(squared/observations)<<','
        <<peak<<','<<settled/settledObservations<<','<<anglePeak*180/std::acos(-1.)<<'\n';
    for(auto* shape:shapes){cpSpaceRemoveShape(space,shape);cpShapeFree(shape);}
    for(auto* constraint:constraints){cpSpaceRemoveConstraint(space,constraint);cpConstraintFree(constraint);}
    for(auto* body:bodies)while(body->getJointCount())body->getJoint(0).disconnect();
    owned.clear();cpSpaceFree(space);
}
}
int main() {
    try {
        std::cout<<std::setprecision(8)<<"case,solver,bodies,world_passes,repeat,setup_us,mean_us,p50_us,p95_us,max_us,prepare_us,world_us,finish_us,anchor_rms,anchor_peak,anchor_settled_mean,angle_peak_degrees\n";
        for(const auto& test:{Case{"hinge",1,false,false,false},Case{"limited-hinge",1,true,false,false},
            Case{"arm",3,true,false,false},Case{"chain",16,true,false,true},Case{"floor-chain",16,true,true,true}})
            for(int passes:{10,32,40})for(int repeat=0;repeat<3;++repeat)
                for(const auto& solver:{"chipmunk-warm","chipmunk-cold","pdg-exact","pdg-joint-one","pdg-joint-free","pdg-joint-driven"})run(test,solver,passes,repeat);
        return 0;
    }catch(const std::exception& error){std::cerr<<error.what()<<'\n';return 1;}
}
