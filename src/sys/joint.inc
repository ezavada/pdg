// Mechanical path implementation shared by standalone Basic tests and the engine.
#include "pdg/sys/joint.h"
#ifdef PDG_USE_CHIPMUNK_PHYSICS
// The public header supplies C++ operators and manages its own C linkage.
// Match the dependency's private-function linkage. The MSVC CMake build uses
// C++, while node-gyp and POSIX builds compile Chipmunk as C.
#ifndef PDG_CHIPMUNK_PRIVATE_CPP_LINKAGE
extern "C" {
struct cpConstraint;
struct cpConstraintClass;
struct cpBody;
void cpConstraintInit(cpConstraint*, const cpConstraintClass*, cpBody*, cpBody*);
}
#endif
#include "chipmunk/chipmunk_private.h"
#endif
namespace pdg {
namespace {
std::map<std::string,JointSolvers::Factory>& jointFactories(){static std::map<std::string,JointSolvers::Factory> value;return value;}
std::map<std::string,JointSolvers::ClosureFactory>& jointClosureFactories(){static std::map<std::string,JointSolvers::ClosureFactory> value;return value;}
std::mutex& jointFactoryMutex(){static std::mutex value;return value;}
JointAttributes captureExactDefinition(PhysicsBody& a,PhysicsBody& b,const JointAttributes& attrs){
    auto packet=attrs.getNativeConstraint();if(!packet)return attrs;
#ifndef PDG_USE_CHIPMUNK_PHYSICS
    throw std::logic_error("Exact constraints require Chipmunk support");
#else
    if(!a.nativeBody() || !b.nativeBody())throw std::logic_error("Exact constraints require Chipmunk bodies");
    if(int((*packet)[0])==constraint_Pin && (*packet)[7]==-1){auto world=[](const PhysicsBodyState& s,double x,double y){return Point(s.x+std::cos(s.rotation)*x-std::sin(s.rotation)*y,s.y+std::sin(s.rotation)*x+std::cos(s.rotation)*y);};auto pa=world(a.getState(),(*packet)[1],(*packet)[2]),pb=world(b.getState(),(*packet)[3],(*packet)[4]);(*packet)[7]=std::hypot(pb.x-pa.x,pb.y-pa.y);}
    auto copy=attrs;copy.setNativeConstraint(int((*packet)[0]),std::vector<double>(packet->begin()+1,packet->end()));return copy;
#endif
}
using JVec=std::array<double,3>;
double dot3(JVec a,JVec b){return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];}
double length3(JVec a){return std::sqrt(dot3(a,a));}
double wrenchScale(const JVec& wrench,const JVec& accumulated,double anchorX,double anchorY,double forceCap,double torqueCap) {
    double scale=1;
    if(std::isfinite(forceCap) && std::hypot(accumulated[0]+wrench[0],accumulated[1]+wrench[1])>forceCap) {
        const double a=wrench[0]*wrench[0]+wrench[1]*wrench[1],b=2*(accumulated[0]*wrench[0]+accumulated[1]*wrench[1]);
        const double c=accumulated[0]*accumulated[0]+accumulated[1]*accumulated[1]-forceCap*forceCap;
        if(a>0)scale=std::min(scale,std::clamp((-b+std::sqrt(std::max(0.0,b*b-4*a*c)))/(2*a),0.0,1.0));
    }
    const double torque=accumulated[2]-anchorX*accumulated[1]+anchorY*accumulated[0];
    const double delta=wrench[2]-anchorX*wrench[1]+anchorY*wrench[0];
    if(std::isfinite(torqueCap) && std::abs(torque+scale*delta)>torqueCap && delta!=0)
        scale=std::min(scale,std::clamp((std::copysign(torqueCap,torque+scale*delta)-torque)/delta,0.0,1.0));
    return scale;
}
JVec projectedSolve(const std::vector<JVec>& j,const std::vector<double>& rhs,double epsilon=1e-8){
    double a[3][4]{};
    for(size_t i=0;i<j.size();++i)for(int r=0;r<3;++r){a[r][3]+=j[i][r]*rhs[i];for(int c=0;c<3;++c)a[r][c]+=j[i][r]*j[i][c];}
    for(int r=0;r<3;++r)a[r][r]+=epsilon;
    for(int k=0;k<3;++k){int p=k;for(int r=k+1;r<3;++r)if(std::abs(a[r][k])>std::abs(a[p][k]))p=r;for(int c=k;c<4;++c)std::swap(a[k][c],a[p][c]);double d=a[k][k];if(std::abs(d)<1e-20)throw std::runtime_error("Singular joint solve");for(int c=k;c<4;++c)a[k][c]/=d;for(int r=0;r<3;++r)if(r!=k){d=a[r][k];for(int c=k;c<4;++c)a[r][c]-=d*a[k][c];}}
    return {a[0][3],a[1][3],a[2][3]};
}
std::vector<JVec> orthonormal(const std::vector<JVec>& j){std::vector<JVec>b;for(auto v:j){for(auto u:b){double d=dot3(u,v);for(int k=0;k<3;++k)v[k]-=d*u[k];}double n=length3(v);if(n>1e-7){for(auto& x:v)x/=n;b.push_back(v);}}return b;}
}
struct Joint::Native {
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    struct Constraint {cpConstraint base;Joint* owner;};
    Constraint* value=nullptr;
    PhysicsBody* a=nullptr;PhysicsBody* b=nullptr;Joint* owner=nullptr;
    cpBody *bodyA=nullptr,*bodyB=nullptr;
    double anchorX=0,anchorY=0,forceCap=0,torqueCap=0;
#include "joint-chipmunk.inc"
    static void pre(cpConstraint* c,cpFloat dt){auto* j=reinterpret_cast<Constraint*>(c)->owner;if(!j)return;j->mNativeStepPending=true;try{if(!j->mClosure)j->mNative->preStock(dt);else j->beginStep(dt);}catch(const std::exception& e){j->mDiagnostics.error=e.what();j->mFailed=true;j->mRows.clear();}}
    static void post(cpConstraint* c,cpSpace*){auto* j=reinterpret_cast<Constraint*>(c)->owner;if(j)j->mSolving=false;}
    static void cached(cpConstraint* c,cpFloat dt){auto* j=reinterpret_cast<Constraint*>(c)->owner;if(j && !j->mNative->stock.empty() && j->mDiagnostics.error.empty())try{j->mNative->cachedStock(dt);}catch(const std::exception& e){j->mDiagnostics.error=e.what();j->mFailed=true;}}
    static void impulse(cpConstraint* c,cpFloat dt){auto* j=reinterpret_cast<Constraint*>(c)->owner;if(j && j->mDiagnostics.error.empty())try{if(!j->mClosure)j->mNative->solveStock(dt);else for(int i=0;i<j->mIterations;++i)j->solveIteration();}catch(const std::exception& e){j->mDiagnostics.error=e.what();j->mFailed=true;}}
    static cpFloat getImpulse(cpConstraint* c){auto* j=reinterpret_cast<Constraint*>(c)->owner;return j?std::hypot(j->mImpulseX,j->mImpulseY):0;}
    static const cpConstraintClass* constraintClass(){static const cpConstraintClass klass={pre,cached,impulse,getImpulse};return &klass;}
    ~Native(){if(a)a->removeSolverObserver(owner);if(b)b->removeSolverObserver(owner);if(!value)return;value->owner=nullptr;auto* space=cpConstraintGetSpace(&value->base);if(space && cpSpaceIsLocked(space)){cpSpaceAddPostStepCallback(space,[](cpSpace* s,void* key,void*){auto* v=static_cast<Constraint*>(key);cpSpaceRemoveConstraint(s,&v->base);delete v;},value,nullptr);}else{if(space)cpSpaceRemoveConstraint(space,&value->base);delete value;}}
#endif
};
void* Joint::nativeChipmunkConstraint(uint32_t index)const{
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(!isActive()||isBroken())return nullptr;
    if(mPrimitive)return index==0?mPrimitive->nativeChipmunkConstraint():nullptr;
    if(mNative && !mNative->stock.empty())return index<mNative->stock.size()?mNative->stock[index]->constraint:nullptr;
    return index==0&&mNative&&mNative->value?&mNative->value->base:nullptr;
#else
    return nullptr;
#endif
}
bool Joint::disconnectOwnedNativeConstraint(void* value) {
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    auto* constraint=static_cast<cpConstraint*>(value);
    if(constraint->klass!=Native::constraintClass())return false;
    auto* owner=reinterpret_cast<Native::Constraint*>(constraint)->owner;
    if(owner)owner->disconnect();
    return true;
#else
    return false;
#endif
}
Joint::Joint(PhysicsBody& a,PhysicsBody& b,const JointAttributes& attributes):solvers(*this),mA(&a),mB(&b),mPath(captureExactDefinition(a,b,attributes)),mCoordinates(mPath.initialCoordinates()),mVelocities(mCoordinates.size()),mRatchets(mCoordinates.size()){
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    INIT_SCRIPT_OBJECT(mJointScriptObj);
#endif
    // Pose fitting preserves the caller's seed branch rather than guessing from zero.
    auto fit=mPath.solveIK(relativeFrame(),{},mCoordinates);mCoordinates=fit.coordinates;
    for(size_t i=0;i<mCoordinates.size();++i)mRatchets[i]=mCoordinates[i];
    if(auto n=mPath.attributes().nativeConstraint)if(int((*n)[0])==constraint_Ratchet)mRatchets[0]=relativeFrame().angle;
}
Joint::Joint(const JointAttributes& attributes):solvers(*this),mPose(true),mPath(attributes),mCoordinates(mPath.initialCoordinates()),mVelocities(mCoordinates.size()),mRatchets(mCoordinates) {
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    INIT_SCRIPT_OBJECT(mJointScriptObj);
#endif
}
Joint& Joint::attachBodies(PhysicsBody& a,PhysicsBody& b) {
    requireEditable();
    if(!mPose)throw std::logic_error("Only a pose connection can attach physical bodies");
    if(mA || mB)throw std::logic_error("Connection already has physical bodies");
    if(!a.isPresent() || !b.isPresent() || &a==&b || a.world()!=b.world())throw std::invalid_argument("Joint bodies must be distinct and in the same world");
    auto definition=captureExactDefinition(a,b,getAttributes());
    a.mJoints.reserve(a.mJoints.size()+1);b.mJoints.reserve(b.mJoints.size()+1);mPath=JointPath(definition);
    mA=&a;mB=&b;addRef();addRef();a.mJoints.push_back(this);b.mJoints.push_back(this);
    return *this;
}
Joint& Joint::attachMappedBodies(PhysicsBody& a,PhysicsBody& b,std::function<JointAttributes(const JointAttributes&)> mapping){
    if(!mapping)throw std::invalid_argument("Missing rig joint frame mapping");auto mapped=JointPath(mapping(getAttributes()));
    if(mapped.coordinateIds()!=mPath.coordinateIds()||mapped.angularCoordinates()!=mPath.angularCoordinates())throw std::invalid_argument("Rig mapping changed joint freedoms");
    mapped.solvers=mPath.solvers;attachBodies(a,b);mBodyMapping=std::move(mapping);mMappedPath=std::move(mapped);
    return *this;
}
void Joint::refreshMappedPath(){if(!mBodyMapping)return;auto mapped=JointPath(mBodyMapping(getAttributes()));if(mapped.coordinateIds()!=mPath.coordinateIds())throw std::logic_error("Rig mapping changed joint coordinates");mapped.solvers=mPath.solvers;mMappedPath=std::move(mapped);}
void Joint::freezeBodyMapping(){if(!mBodyMapping)return;requireEditable();refreshMappedPath();mPath=std::move(*mMappedPath);mMappedPath.reset();mBodyMapping={};++mRevision;}
void Joint::reflectFrozenBodyFrame() {
    if(!mPose || mBodyMapping)return;
    requireEditable();
    auto attributes=mPath.attributes();
    if(attributes.anchorA)attributes.anchorA->y=-attributes.anchorA->y;
    if(attributes.anchorB)attributes.anchorB->y=-attributes.anchorB->y;
    for(auto& segment:attributes.segments){
        segment.frame.y=-segment.frame.y;
        segment.frame.angle=-segment.frame.angle;
        if(segment.kind==joint_Pivot)segment.axisX=-segment.axisX;
        else segment.axisY=-segment.axisY;
    }
    if(attributes.slotA)attributes.slotA->axisY=-attributes.slotA->axisY;
    if(attributes.slotB)attributes.slotB->axisY=-attributes.slotB->axisY;
    resetAttributes(attributes);
}

void Joint::detachBodies() {
    requireEditable();if(mEvaluating)throw std::logic_error("Cannot detach bodies inside a solver callback");
    if(!mA){mBodyMapping={};mMappedPath.reset();return;}
    mBodyMapping={};mMappedPath.reset();mNativeStepPending=false;mSolving=false;
    addRef();resetPrimitive();mNative.reset();auto* a=mA;auto* b=mB;mA=mB=nullptr;
    for(auto* body:{a,b}) {auto& list=body->mJoints;auto it=std::find(list.begin(),list.end(),this);if(it!=list.end()){list.erase(it);release();}}
    release();
}
Joint::~Joint(){resetPrimitive();}
void Joint::resetPrimitive(){if(mPrimitive){mPrimitive->mJointOwner=nullptr;mPrimitive->disconnect();mPrimitive->release();mPrimitive=nullptr;}}
PhysicsBody& Joint::getBodyA()const{return mA?*mA:PhysicsBody::NoPhysics;}
PhysicsBody& Joint::getBodyB()const{return mB?*mB:PhysicsBody::NoPhysics;}
JointFrame Joint::relativeFrame()const{if(!mA || !mB)return mPath.evaluate(mCoordinates);const auto a=mA->getState(),b=mB->getState();double c=std::cos(a.rotation),s=std::sin(a.rotation),x=b.x-a.x,y=b.y-a.y;return {c*x+s*y,-s*x+c*y,b.rotation-a.rotation};}
void Joint::requireEditable()const{if(mSolving)throw std::logic_error("Edit joints outside the physical solve");
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(mA){auto* body=static_cast<cpBody*>(mA->nativeBody());auto* space=body?cpBodyGetSpace(body):nullptr;if(space&&cpSpaceIsLocked(space))throw std::logic_error("Edit joints outside the physical solve");}
#endif
}
Joint& Joint::updateAttributes(const JointAttributes& patch){requireEditable();auto next=mPath.attributes().patched(patch);return resetAttributes(next);}
Joint& Joint::resetAttributes(const JointAttributes& definition){requireEditable();auto authored=definition;if(mPath.attributes().isBoneAttributes()&&!authored.isBoneAttributes())authored=BoneJointAttributes(authored);JointPath next(mA && mB?captureExactDefinition(*mA,*mB,authored):authored);std::optional<JointPath> mapped;if(mBodyMapping){mapped.emplace(mBodyMapping(next.attributes()));if(mapped->coordinateIds()!=next.coordinateIds())throw std::invalid_argument("Rig mapping changed coordinates");mapped->solvers=mPath.solvers;}auto coordinates=next.initialCoordinates();auto ratchets=coordinates;std::vector<double> velocities(coordinates.size());for(size_t i=0;i<next.coordinateIds().size();++i){auto p=std::find(mPath.coordinateIds().begin(),mPath.coordinateIds().end(),next.coordinateIds()[i]);if(p!=mPath.coordinateIds().end()){size_t old=p-mPath.coordinateIds().begin();coordinates[i]=std::clamp(mCoordinates[old],*next.motions()[i].minimum,*next.motions()[i].maximum);velocities[i]=mVelocities[old];ratchets[i]=mPath.motions()[old].ratchetStep==next.motions()[i].ratchetStep && mPath.motions()[old].ratchetPhase==next.motions()[i].ratchetPhase?mRatchets[old]:coordinates[i];}}
    for(const auto& entry:mResponses)if(std::find(next.coordinateIds().begin(),next.coordinateIds().end(),entry.first)==next.coordinateIds().end())throw std::logic_error("Remove custom response before removing its coordinate");
    if(next.attributes().nativeConstraint!=mPath.attributes().nativeConstraint)resetPrimitive();next.solvers=mPath.solvers;mPath=std::move(next);mMappedPath=std::move(mapped);mCoordinates=std::move(coordinates);mVelocities=std::move(velocities);mRatchets=std::move(ratchets);for(auto iterator=mJiggleRuntime.begin();iterator!=mJiggleRuntime.end();){if(std::find(mPath.coordinateIds().begin(),mPath.coordinateIds().end(),iterator->first)==mPath.coordinateIds().end())iterator=mJiggleRuntime.erase(iterator);else ++iterator;}++mRevision;return *this;}

bool Joint::hasJiggle()const{for(const auto& [coordinate,settings]:mPath.attributes().jiggle)if(settings.enabled.value_or(false)&&(settings.lag.value_or(0)>0||settings.tremor.value_or(0)>0||settings.imprecision.value_or(0)>0))return true;return false;}
double Joint::filterDesiredAngle(double desired,double seconds){
    double reference=0;const JointSegment* pivot=nullptr;
    for(const auto& segment:mPath.attributes().segments){reference+=segment.frame.angle;if(segment.kind==joint_Pivot){if(pivot)return desired;pivot=&segment;}else if(!segment.fixed)return desired;}
    if(!pivot)return desired;
    return reference+pivot->axisX*filterDesired(pivot->id,(desired-reference)/pivot->axisX,seconds);
}
void Joint::retargetDesiredAngle(double desired){
    double reference=0;const JointSegment* pivot=nullptr;
    for(const auto& segment:mPath.attributes().segments){reference+=segment.frame.angle;if(segment.kind==joint_Pivot){if(pivot)return;pivot=&segment;}else if(!segment.fixed)return;}
    if(!pivot)return;auto state=mJiggleRuntime.find(pivot->id);if(state!=mJiggleRuntime.end())state->second.desired=(desired-reference)/pivot->axisX;
}
std::optional<double> Joint::savedDesiredAngle()const{
    double reference=0;const JointSegment* pivot=nullptr;
    for(const auto& segment:mPath.attributes().segments){reference+=segment.frame.angle;if(segment.kind==joint_Pivot){if(pivot)return {};pivot=&segment;}else if(!segment.fixed)return {};}
    if(!pivot)return {};auto state=mJiggleRuntime.find(pivot->id);return state==mJiggleRuntime.end()?std::nullopt:std::optional<double>(reference+pivot->axisX*state->second.desired);
}
Joint& Joint::resetJiggle(){requireEditable();mJiggleRuntime.clear();++mRevision;return *this;}
double Joint::filterDesired(const std::string& coordinate,double desired,double seconds){
    if(!std::isfinite(desired)||!std::isfinite(seconds)||seconds<0)throw std::invalid_argument("Invalid desired joint motion");
    const auto& ids=mPath.coordinateIds();auto coordinateIndex=std::find(ids.begin(),ids.end(),coordinate);
    if(coordinateIndex==ids.end())throw std::invalid_argument("Unknown desired-motion coordinate");
    size_t index=coordinateIndex-ids.begin();const auto& motion=mPath.motions()[index];
    const auto found=mPath.attributes().jiggle.find(coordinate);
    if(found==mPath.attributes().jiggle.end()||!found->second.enabled.value_or(false))return std::clamp(desired,*motion.minimum,*motion.maximum);
    const auto config=found->second.resolved();
    if(*config.lag==0&&*config.tremor==0&&*config.imprecision==0)return std::clamp(desired,*motion.minimum,*motion.maximum);
    auto existing=mJiggleRuntime.find(coordinate);
    auto random=[](JiggleRuntime& state){state.random=state.random*1664525u+1013904223u;return double(state.random)/4294967295.0*2-1;};
    if(existing==mJiggleRuntime.end()){
        JiggleRuntime state;state.desired=state.lagged=state.output=desired;state.random=uint32_t(*config.seed);
        for(unsigned char character:coordinate)state.random=(state.random^character)*16777619u;
        state.error=random(state)* *config.imprecision;
        existing=mJiggleRuntime.emplace(coordinate,state).first;
    }
    auto state=existing->second;
    if(seconds>0){
        const double change=desired-state.desired;
        if(change!=0)state.error=std::clamp(state.error+random(state)*std::min(std::abs(change),*config.imprecision),-*config.imprecision,*config.imprecision);
        state.error*=std::exp(-*config.correctionRate*seconds);
        const double pursuit=*config.lag>0?-std::expm1(-seconds/ *config.lag):1;
        state.lagged=double((1-pursuit)*static_cast<long double>(state.lagged)+pursuit*static_cast<long double>(desired));
        state.time=std::fmod(state.time+seconds,1048576.0);
        state.desired=desired;
        const double phase=double(uint32_t(*config.seed)%65536)/65536.0*6.283185307179586;
        const long double cycles=std::fmod(static_cast<long double>(state.time)* *config.tremorFrequency,1.0L);
        const long double output=static_cast<long double>(state.lagged)+state.error+ *config.tremor*std::sin(cycles*6.283185307179586L+phase);
        state.output=double(std::clamp(output,static_cast<long double>(*motion.minimum),static_cast<long double>(*motion.maximum)));
        if(!std::isfinite(state.output))throw std::invalid_argument("Desired joint effect output overflows");
    }
    existing->second=state;
    if(mPose && !mA){mCoordinates[index]=state.output;mVelocities[index]=0;}
    return std::clamp(state.output,*motion.minimum,*motion.maximum);
}
Joint& Joint::clearSlotA(){requireEditable();auto a=getAttributes();if(!a.slotA)return *this;auto it=std::find(mPath.coordinateIds().begin(),mPath.coordinateIds().end(),"slotA");double q=it==mPath.coordinateIds().end()?*a.slotA->motion.minimum:mCoordinates[it-mPath.coordinateIds().begin()];a.setAnchorA(Point(a.anchorA->x+a.slotA->axisX*q,a.anchorA->y+a.slotA->axisY*q)).clearSlotA();return resetAttributes(a);}
Joint& Joint::clearSlotB(){requireEditable();auto a=getAttributes();if(!a.slotB)return *this;auto it=std::find(mPath.coordinateIds().begin(),mPath.coordinateIds().end(),"slotB");double q=it==mPath.coordinateIds().end()?*a.slotB->motion.minimum:mCoordinates[it-mPath.coordinateIds().begin()];a.setAnchorB(Point(a.anchorB->x+a.slotB->axisX*q,a.anchorB->y+a.slotB->axisY*q)).clearSlotB();return resetAttributes(a);}
std::pair<double,double> Joint::getPivotLimits()const {
    const auto& attrs=mPath.attributes();if((attrs.slotA && *attrs.slotA->motion.minimum!=*attrs.slotA->motion.maximum)||(attrs.slotB && *attrs.slotB->motion.minimum!=*attrs.slotB->motion.maximum))throw std::invalid_argument("Hinge-chain IK cannot consume endpoint slots");
    double reference=0;const JointMotionAttributes* pivot=nullptr;
    for(const auto& segment:attrs.segments){reference+=segment.frame.angle;if(segment.kind==joint_Pivot){if(pivot)throw std::invalid_argument("Hinge-chain IK requires one pivot");pivot=&segment.motion;}else if(!segment.fixed)throw std::invalid_argument("Hinge-chain IK cannot consume telescopic motion");}
    if(!pivot)throw std::invalid_argument("Hinge-chain IK requires a pivot");
    double direction=1;for(const auto& segment:attrs.segments)if(segment.kind==joint_Pivot)direction=segment.axisX;const double a=reference+direction* *pivot->minimum,b=reference+direction* *pivot->maximum;return {std::min(a,b),std::max(a,b)};
}
Joint& Joint::onBreak(std::function<void(const JointBreakInfo&)> handler){requireEditable();if(handler && !isActive())throw std::logic_error("Break handler requires an active joint");mBreakHandler=std::move(handler);return *this;}
JointState Joint::getState()const{return {mCoordinates,mVelocities,isActive(),mBroken,mRevision};}
JointIKResult Joint::solveIK(const JointFrame& target,const JointIKOptions& options)const{if(mPath.attributes().nativeConstraint)throw std::logic_error("Exact Chipmunk primitives do not expose mechanical IK geometry");return mPath.solveIK(target,options,mCoordinates);}
void Joint::disconnect(){
    if(mEvaluating)throw std::logic_error("Cannot disconnect a joint inside its solver callback");
    mPose=false;mBreakHandler={};detachBodies();
}

void PhysicsBody::validateJointRemoval()const {
    for(auto* joint:mJoints)if(joint->mEvaluating)
        throw std::logic_error("Cannot remove a body inside its joint solver callback");
}
Joint& PhysicsBody::createJoint(PhysicsBody& other,const JointAttributes& attributes){if(!isPresent()||!other.isPresent()||this==&other||world()!=other.world())throw std::invalid_argument("Joint requires distinct bodies in the same world");mJoints.reserve(mJoints.size()+1);other.mJoints.reserve(other.mJoints.size()+1);auto* j=new Joint(*this,other,attributes);j->addRef();j->addRef();mJoints.push_back(j);other.mJoints.push_back(j);return *j;}
uint32_t PhysicsBody::getJointCount()const{return uint32_t(mJoints.size());}
Joint& PhysicsBody::getJoint(uint32_t i)const{if(i>=mJoints.size())throw std::out_of_range("Joint index");return *mJoints[i];}
void Joint::prepareNative(){
    if(mBodyMapping)refreshMappedPath();
    if(mA && mB && mPath.attributes().nativeConstraint) {
#ifndef PDG_USE_CHIPMUNK_PHYSICS
        throw std::logic_error("Exact constraints require Chipmunk support");
#else
        if(!mA->nativeBody() || !mB->nativeBody())throw std::logic_error("Exact constraints require Chipmunk bodies");
        if(!mPrimitive) {
            auto n=*mPath.attributes().nativeConstraint;double first=n[7];
            if(int(n[0])==constraint_Pin && n[7]==-1) {const auto a=mA->getState(),b=mB->getState();auto transform=[](const PhysicsBodyState& s,double x,double y){return Point(s.x+std::cos(s.rotation)*x-std::sin(s.rotation)*y,s.y+std::sin(s.rotation)*x+std::cos(s.rotation)*y);};auto pa=transform(a,n[1],n[2]),pb=transform(b,n[3],n[4]);first=std::hypot(pb.x-pa.x,pb.y-pa.y);}
            mPrimitive=new PhysicsConstraint(*mA,*mB,int(n[0]),Point(n[1],n[2]),Point(n[3],n[4]),Point(n[5],n[6]),first,n[8],int(n[0])==constraint_Ratchet?mRatchets[0]:n[9]);mPrimitive->addRef();mPrimitive->mJointOwner=this;
        }
        const auto& a=mPath.attributes();mPrimitive->setMaxForce(int((*a.nativeConstraint)[0])>=constraint_RotarySpring?*a.maxTorque:*a.maxForce).setCollideBodies(*a.collideBodies);mPrimitive->prepareNative();return;
#endif
    }
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(!mA || !mB)return;
    auto* a=static_cast<cpBody*>(mA->nativeBody());auto* b=static_cast<cpBody*>(mB->nativeBody());auto* space=a?cpBodyGetSpace(a):nullptr;
    if(!a||!b||!space||space!=cpBodyGetSpace(b)||(cpBodyGetType(a)!=CP_BODY_TYPE_DYNAMIC&&cpBodyGetType(b)!=CP_BODY_TYPE_DYNAMIC)){mNative.reset();return;}
    if(!mNative){if(cpSpaceIsLocked(space))throw std::logic_error("Install joints outside physical solve");auto next=std::make_unique<Native>();next->value=new Native::Constraint{};next->value->owner=this;next->owner=this;next->a=mA;next->b=mB;cpConstraintInit(&next->value->base,Native::constraintClass(),a,b);cpConstraintSetPostSolveFunc(&next->value->base,Native::post);cpSpaceAddConstraint(space,&next->value->base);mA->addSolverObserver(this,[this]{mNative.reset();});mB->addSolverObserver(this,[this]{mNative.reset();});mNative=std::move(next);}
    if(mClosure){mNative->stock.clear();mNative->stockDefinition.clear();}
    else if(!mNative->configureStock())mNative->configureApproximateStock();
    cpConstraintSetErrorBias(&mNative->value->base,std::pow(1-mCorrectionRate,100));
    cpConstraintSetCollideBodies(&mNative->value->base,*mPath.attributes().collideBodies);
#endif
}
double Joint::applyWrench(const JVec& input){
    if(!mA || !mB)return 0;auto w=input;double scale=1;const auto& attrs=physicalPath().attributes();
    auto f=relativeFrame();auto anchor=*attrs.anchorB;if(attrs.slotB){auto it=std::find(physicalPath().coordinateIds().begin(),physicalPath().coordinateIds().end(),"slotB");double q=it==physicalPath().coordinateIds().end()?*attrs.slotB->motion.minimum:mCoordinates[it-physicalPath().coordinateIds().begin()];anchor.x+=attrs.slotB->axisX*q;anchor.y+=attrs.slotB->axisY*q;}
    const double rc=std::cos(f.angle),rs=std::sin(f.angle),rx=rc*anchor.x-rs*anchor.y,ry=rs*anchor.x+rc*anchor.y;
    scale=wrenchScale(w,{mImpulseX,mImpulseY,mImpulseAngle},rx,ry,*attrs.maxForce*mSeconds,*attrs.maxTorque*mSeconds);
    mDiagnostics.saturated|=scale<1;for(auto& x:w)x*=scale;
    auto a=mA->getState(),b=mB->getState();const double c=std::cos(a.rotation),s=std::sin(a.rotation);double fx=c*w[0]-s*w[1],fy=s*w[0]+c*w[1];
    if(mA->mMode==physicsBody_Dynamic){a.velocityX-=fx/mA->mMass;a.velocityY-=fy/mA->mMass;a.angularVelocity+=(w[0]*f.y-w[1]*f.x-w[2])/mA->mInertia;}
    if(mB->mMode==physicsBody_Dynamic){b.velocityX+=fx/mB->mMass;b.velocityY+=fy/mB->mMass;b.angularVelocity+=w[2]/mB->mInertia;}
    for(double value:{a.velocityX,a.velocityY,a.angularVelocity,b.velocityX,b.velocityY,b.angularVelocity})if(!std::isfinite(value))throw std::overflow_error("Joint impulse exceeds finite body state");
    // A native solver impulse changes velocity only. Writing the complete
    // body state here also reads and reapplies pose through the owner adapter.
    auto commitVelocity=[](PhysicsBody* body,const PhysicsBodyState& state){
        if(body->mMode!=physicsBody_Dynamic)return;
        body->mState=state;
#ifdef PDG_USE_CHIPMUNK_PHYSICS
        if(auto* native=static_cast<cpBody*>(body->nativeBody());native && cpBodyGetSpace(native) && cpSpaceIsLocked(cpBodyGetSpace(native))) {
            native->v=cpv(state.velocityX,state.velocityY);native->w=state.angularVelocity;return;
        }
#endif
        body->commitState(false);
    };
    commitVelocity(mA,a);commitVelocity(mB,b);
    mImpulseX+=w[0];mImpulseY+=w[1];mImpulseAngle+=w[2];return scale;
}
void Joint::beginStep(double dt){
    detail::RigProfile::Scope profile(detail::RigProfile::JointPrepare);
    detail::RigProfile::add(detail::RigProfile::JointPrepares);
    if(!mA || !mB)return;if(physicalPath().attributes().nativeConstraint){mSeconds=dt;return;}if(mFailed)throw std::runtime_error("Joint solver failed; reset its solvers before retrying");if(!std::isfinite(dt)||dt<=0)throw std::invalid_argument("Joint step must be positive finite seconds");mSolving=true;mSeconds=dt;mImpulseX=mImpulseY=mImpulseAngle=0;mDiagnostics={};mRows.clear();
    mSpringTargets.clear();for(size_t index=0;index<physicalPath().motions().size();++index){double rest=*physicalPath().motions()[index].rest;auto settings=mPath.attributes().getJiggle(physicalPath().coordinateIds()[index]);if(!mPose && settings && settings->getEnabled().value_or(false) && *physicalPath().motions()[index].stiffness>0)rest=filterDesired(physicalPath().coordinateIds()[index],rest,dt);mSpringTargets.push_back(rest);}
    const auto previousCoordinates=mCoordinates;
    auto target=relativeFrame();auto closurePath=physicalPath();closurePath.solvers.reset();auto fit=[&]{detail::RigProfile::Scope fitProfile(detail::RigProfile::JointFit);return closurePath.solveIK(target,{},mCoordinates);}();detail::RigProfile::add(detail::RigProfile::FitIterations,fit.iterations);mCoordinates=fit.coordinates;auto frame=fit.frame;auto j=physicalPath().jacobian(mCoordinates);
    // Massless internal self-motion obeys constitutive force balance. No hidden
    // bodies or artificial inertias are introduced for redundant paths.
    for(int iteration=0;iteration<32 && !j.empty();++iteration){
        const size_t n=j.size();std::vector<double> forces(n),curvature(n);
        for(size_t i=0;i<n;++i){const auto& m=physicalPath().motions()[i];double rate=(mCoordinates[i]-previousCoordinates[i])/dt;
            forces[i]=-*m.stiffness*(mCoordinates[i]-mSpringTargets[i])-*m.damping*rate;curvature[i]=*m.stiffness+*m.damping/dt;
            if(rate!=0)forces[i]-=std::copysign(*m.friction,rate);
            if(m.speed && *m.motorEffort>0){forces[i]+=std::clamp((*m.speed-rate)/dt,-*m.motorEffort,*m.motorEffort);curvature[i]+=1/dt;}
        }
        std::vector<std::vector<double>> rowBasis,nullBasis;
        auto addBasis=[&](std::vector<double> v,std::vector<std::vector<double>>& basis){for(const auto& b:basis){double d=0;for(size_t i=0;i<n;++i)d+=v[i]*b[i];for(size_t i=0;i<n;++i)v[i]-=d*b[i];}double norm=0;for(double x:v)norm+=x*x;if(norm>1e-14){norm=std::sqrt(norm);for(auto& x:v)x/=norm;basis.push_back(v);}};
        for(int axis=0;axis<3;++axis){std::vector<double> row(n);for(size_t i=0;i<n;++i)row[i]=j[i][axis];addBasis(row,rowBasis);}
        for(size_t i=0;i<n;++i){const auto& m=physicalPath().motions()[i];if((mCoordinates[i]<=*m.minimum+1e-7 && forces[i]<0)||(mCoordinates[i]>=*m.maximum-1e-7 && forces[i]>0)){std::vector<double> row(n);row[i]=1;addBasis(row,rowBasis);}}
        for(size_t k=0;k<n;++k){std::vector<double> v(n);v[k]=1;for(const auto& row:rowBasis){double d=0;for(size_t i=0;i<n;++i)d+=v[i]*row[i];for(size_t i=0;i<n;++i)v[i]-=d*row[i];}addBasis(v,nullBasis);}
        const size_t freedom=nullBasis.size();if(!freedom)break;
        std::vector<std::vector<double>> matrix(freedom,std::vector<double>(freedom+1));double residual=0;
        for(size_t r=0;r<freedom;++r){for(size_t i=0;i<n;++i)matrix[r][freedom]+=nullBasis[r][i]*forces[i];residual=std::max(residual,std::abs(matrix[r][freedom]));for(size_t c=0;c<freedom;++c)for(size_t i=0;i<n;++i)matrix[r][c]+=nullBasis[r][i]*curvature[i]*nullBasis[c][i];}
        if(residual<1e-6)break;
        for(size_t k=0;k<freedom;++k){size_t pivot=k;for(size_t r=k+1;r<freedom;++r)if(std::abs(matrix[r][k])>std::abs(matrix[pivot][k]))pivot=r;std::swap(matrix[k],matrix[pivot]);double d=matrix[k][k];if(std::abs(d)<1e-12)throw std::runtime_error("Massless internal motion has no force-balanced response; add damping/stiffness or an explicit connector body");for(size_t c=k;c<=freedom;++c)matrix[k][c]/=d;for(size_t r=0;r<freedom;++r)if(r!=k){d=matrix[r][k];for(size_t c=k;c<=freedom;++c)matrix[r][c]-=d*matrix[k][c];}}
        auto candidate=mCoordinates;for(size_t i=0;i<n;++i){double delta=0;for(size_t r=0;r<freedom;++r)delta+=nullBasis[r][i]*matrix[r][freedom];candidate[i]=std::clamp(candidate[i]+std::clamp(delta,-1.0,1.0),*physicalPath().motions()[i].minimum,*physicalPath().motions()[i].maximum);}
        auto next=closurePath.solveIK(target,{},candidate);double change=0;for(size_t i=0;i<n;++i)change=std::max(change,std::abs(next.coordinates[i]-mCoordinates[i]));mCoordinates=next.coordinates;j=physicalPath().jacobian(mCoordinates);frame=physicalPath().evaluate(mCoordinates);if(change<1e-10)break;
        if(iteration==31)throw std::runtime_error("Massless internal force balance did not converge");
    }
    const auto a=mA->getState(),b=mB->getState();const double c=std::cos(a.rotation),s=std::sin(a.rotation);JVec v{c*(b.velocityX-a.velocityX)+s*(b.velocityY-a.velocityY)+target.y*a.angularVelocity,-s*(b.velocityX-a.velocityX)+c*(b.velocityY-a.velocityY)-target.x*a.angularVelocity,b.angularVelocity-a.angularVelocity};
    std::vector<JVec> duals(j.size());
    for(size_t i=0;i<j.size();++i){std::vector<double> unit(j.size());unit[i]=1;duals[i]=projectedSolve(j,unit);}
    const double massA=mA->getMode()==physicsBody_Dynamic?1/mA->mMass:0,massB=mB->getMode()==physicsBody_Dynamic?1/mB->mMass:0;
    const double inertiaA=mA->getMode()==physicsBody_Dynamic?1/mA->mInertia:0,inertiaB=mB->getMode()==physicsBody_Dynamic?1/mB->mInertia:0;
    const bool internalMotion=j.size()>orthonormal(j).size();
    std::vector<JVec> freedom;std::vector<double> effort(j.size(),0);
    const JVec closureError{target.x-frame.x,target.y-frame.y,std::remainder(target.angle-frame.angle,2*std::acos(-1.0))};
    for(size_t i=0;i<j.size();++i){const auto& m=physicalPath().motions()[i];double q=mCoordinates[i],rate=dot3(duals[i],v);if(internalMotion)rate=(q-previousCoordinates[i])/dt;mVelocities[i]=rate;double lo=*m.minimum,hi=*m.maximum;
        const double step=*m.ratchetStep;if(step!=0){const double phase=*m.ratchetPhase;if(step>0){mRatchets[i]=std::max(mRatchets[i],phase+std::floor((q-phase)/step)*step);lo=std::max(lo,mRatchets[i]);}else{mRatchets[i]=std::min(mRatchets[i],phase+std::ceil((q-phase)/(-step))*(-step));hi=std::min(hi,mRatchets[i]);}}
        freedom.push_back(j[i]);
        // A single pivot has a directly observable physical angle. Its stop
        // must not trade angular error against attachment error in the path fit.
        const bool singlePivot=j.size()==1 && std::abs(j[i][2])>.5;
        const double limitPosition=singlePivot?q+closureError[2]/j[i][2]:q;
        const JVec limitNormal=singlePivot?JVec{0,0,1/j[i][2]}:duals[i];
        const double limitError=singlePivot?0:dot3(duals[i],closureError);
        if(limitPosition<=lo+1e-7)mRows.push_back({limitNormal,limitPosition-lo+limitError,0,true});
        if(limitPosition>=hi-1e-7){auto normal=limitNormal;for(auto& x:normal)x=-x;mRows.push_back({normal,hi-limitPosition-limitError,0,true});}
        auto dual=duals[i];double torqueA=dual[0]*target.y-dual[1]*target.x-dual[2];
        double inverseMass=(dual[0]*dual[0]+dual[1]*dual[1])*(massA+massB)+torqueA*torqueA*inertiaA+dual[2]*dual[2]*inertiaB;
        double force=-*m.stiffness*(q-mSpringTargets[i])-*m.damping*rate;
        if(inverseMass>1e-12){force-=std::clamp(rate/(dt*inverseMass),-*m.friction,*m.friction);if(m.speed && *m.motorEffort>0)force+=std::clamp((*m.speed-rate)/(dt*inverseMass),-*m.motorEffort,*m.motorEffort);}
        auto custom=mResponses.find(physicalPath().coordinateIds()[i]);if(custom!=mResponses.end()){mEvaluating=true;try{force=custom->second.solver->effort({q,rate,dt});}catch(...){mEvaluating=false;throw;}mEvaluating=false;}
        if(!std::isfinite(force))throw std::runtime_error("Custom joint response returned nonfinite effort");effort[i]=std::clamp(force,-*m.maxEffort,*m.maxEffort);
    }
    auto basis=orthonormal(freedom);mDiagnostics.rank=basis.size();JVec error{target.x-frame.x,target.y-frame.y,std::remainder(target.angle-frame.angle,2*std::acos(-1.0))};mDiagnostics.positionError=std::hypot(error[0],error[1]);mDiagnostics.angleError=error[2];
    std::vector<JVec> normals;for(int k=0;k<3;++k){JVec n{};n[k]=1;for(auto u:basis){double d=dot3(n,u);for(int r=0;r<3;++r)n[r]-=d*u[r];}for(auto u:normals){double d=dot3(n,u);for(int r=0;r<3;++r)n[r]-=d*u[r];}double len=length3(n);if(len>1e-7){for(auto& x:n)x/=len;normals.push_back(n);mRows.push_back({n,dot3(n,error),0});}}
    if(!j.empty()){auto w=projectedSolve(j,effort);for(auto& x:w)x*=dt;double scale=1,linear=std::hypot(w[0],w[1]),angular=std::abs(w[2]);if(linear>0)scale=std::min(scale,*physicalPath().attributes().maxForce*dt/linear);if(angular>0)scale=std::min(scale,*physicalPath().attributes().maxTorque*dt/angular);for(auto& x:w)x*=scale;applyWrench(w);}
}
void Joint::solveIteration(){if(physicalPath().attributes().nativeConstraint)return;if(!mA || !mB ||mSeconds<=0)return;auto a=mA->getState(),b=mB->getState();auto f=relativeFrame();double c=std::cos(a.rotation),s=std::sin(a.rotation);JVec velocity{c*(b.velocityX-a.velocityX)+s*(b.velocityY-a.velocityY)+f.y*a.angularVelocity,-s*(b.velocityX-a.velocityX)+c*(b.velocityY-a.velocityY)-f.x*a.angularVelocity,b.angularVelocity-a.angularVelocity};
    double ia=mA->getMode()==physicsBody_Dynamic?1/mA->mMass:0,ib=mB->getMode()==physicsBody_Dynamic?1/mB->mMass:0,ja=mA->getMode()==physicsBody_Dynamic?1/mA->mInertia:0,jb=mB->getMode()==physicsBody_Dynamic?1/mB->mInertia:0;
    if(mClosure){
        std::array<JVec,3> axes{JVec{1,0,0},JVec{0,1,0},JVec{0,0,1}};std::array<double,9> inverse{};
        for(int r=0;r<3;++r)for(int k=0;k<3;++k){double tr=axes[r][0]*f.y-axes[r][1]*f.x-axes[r][2],tk=axes[k][0]*f.y-axes[k][1]*f.x-axes[k][2];inverse[3*r+k]=(axes[r][0]*axes[k][0]+axes[r][1]*axes[k][1])*(ia+ib)+tr*tk*ja+axes[r][2]*axes[k][2]*jb;}
        JVec w{};mEvaluating=true;try{w=mClosure->impulse({f,physicalPath().evaluate(mCoordinates),velocity,inverse,mSeconds,&physicalPath(),&mCoordinates});}catch(...){mEvaluating=false;throw;}mEvaluating=false;for(double x:w)if(!std::isfinite(x))throw std::runtime_error("Custom closure returned nonfinite impulse");applyWrench(w);return;
    }
    for(auto& row:mRows){auto n=row.normal;double ta=n[0]*f.y-n[1]*f.x-n[2],effective=(n[0]*n[0]+n[1]*n[1])*(ia+ib)+ta*ta*ja+n[2]*n[2]*jb;if(effective<=0)continue;double impulse=-(dot3(n,velocity)+mCorrectionRate*row.error/mSeconds)/effective;
        if(row.unilateral)impulse=std::max(0.0,row.impulse+impulse)-row.impulse;
        JVec w{n[0]*impulse,n[1]*impulse,n[2]*impulse};row.impulse+=impulse*applyWrench(w);
        a=mA->getState();b=mB->getState();velocity={c*(b.velocityX-a.velocityX)+s*(b.velocityY-a.velocityY)+f.y*a.angularVelocity,-s*(b.velocityX-a.velocityX)+c*(b.velocityY-a.velocityY)-f.x*a.angularVelocity,b.angularVelocity-a.angularVelocity};}
}
void Joint::finishStep(double dt){
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(mNative && !mNative->stock.empty() && mDiagnostics.error.empty())mNative->sampleStock();
#endif
    mSolving=false;mNativeStepPending=false;if(!mDiagnostics.error.empty())throw std::runtime_error(mDiagnostics.error);if(dt<=0||!mA || !mB)return;mDiagnostics.force=std::hypot(mImpulseX,mImpulseY)/dt;auto anchor=*physicalPath().attributes().anchorB;double bx=anchor.x,by=anchor.y;if(physicalPath().attributes().slotB){auto slot=*physicalPath().attributes().slotB;auto it=std::find(physicalPath().coordinateIds().begin(),physicalPath().coordinateIds().end(),"slotB");double q=it==physicalPath().coordinateIds().end()?*slot.motion.minimum:mCoordinates[it-physicalPath().coordinateIds().begin()];bx+=slot.axisX*q;by+=slot.axisY*q;}double c=std::cos(relativeFrame().angle),s=std::sin(relativeFrame().angle),x=c*bx-s*by,y=s*bx+c*by;mDiagnostics.torque=std::abs(mImpulseAngle-(x*mImpulseY-y*mImpulseX))/dt;const auto& attrs=physicalPath().attributes();if(mPrimitive){mPrimitive->finishStep(dt);if(mPrimitive->mType==constraint_Ratchet)mRatchets[0]=mPrimitive->mValue3;const bool angular=int((*attrs.nativeConstraint)[0])>=constraint_RotarySpring;mDiagnostics.force=angular?0:mPrimitive->getForce();mDiagnostics.torque=angular?mPrimitive->getForce():0;}if((*attrs.breakForce>0&&mDiagnostics.force>*attrs.breakForce)||(*attrs.breakTorque>0&&mDiagnostics.torque>*attrs.breakTorque)){
        const bool torque=*attrs.breakTorque>0&&mDiagnostics.torque>*attrs.breakTorque;
        JointBreakInfo info{this,mA,mB,torque?1:0,mDiagnostics.force,mDiagnostics.torque,torque?*attrs.breakTorque:*attrs.breakForce};
        auto handler=std::move(mBreakHandler);addRef();const bool retainA=info.bodyA->refs>0,retainB=info.bodyB->refs>0;if(retainA)info.bodyA->addRef();if(retainB)info.bodyB->addRef();mBroken=true;disconnect();
        try{if(handler)handler(info);}catch(...){if(retainA)info.bodyA->release();if(retainB)info.bodyB->release();release();throw;}
        if(retainA)info.bodyA->release();if(retainB)info.bodyB->release();release();
    }}
std::vector<JointSolverInfo> JointSolvers::list()const{std::vector<JointSolverInfo> r{{"closure",mOwner.mClosureImplementation,true},{"ik",mOwner.mPath.solvers.implementation(),true}};for(auto id:mOwner.mPath.coordinateIds()){auto i=mOwner.mResponses.find(id);r.push_back({id,i==mOwner.mResponses.end()?"pdg.response.v1":i->second.implementation,false});}return r;}
JointSolvers& JointSolvers::setCorrectionRate(double v){mOwner.requireEditable();if(!std::isfinite(v)||v<0||v>1)throw std::invalid_argument("Correction rate must be in [0,1]");mOwner.mCorrectionRate=v;return *this;}
JointSolvers& JointSolvers::selectIK(const std::string& id){mOwner.requireEditable();mOwner.mPath.solvers.select(id);return *this;}
JointSolvers& JointSolvers::setIterations(int n){mOwner.requireEditable();if(n<1||n>256)throw std::invalid_argument("Joint iterations must be in [1,256]");mOwner.mIterations=n;return *this;}
JointSolvers& JointSolvers::setResponse(const std::string& coordinate,std::unique_ptr<JointResponseSolver> solver){mOwner.requireEditable();if(mOwner.mPath.attributes().getNativeConstraint())throw std::logic_error("Exact native constraints own their response solver");if(!solver||std::find(mOwner.mPath.coordinateIds().begin(),mOwner.mPath.coordinateIds().end(),coordinate)==mOwner.mPath.coordinateIds().end())throw std::invalid_argument("Invalid response coordinate");mOwner.mResponses[coordinate]={"runtime",{},std::move(solver)};return *this;}
void JointSolvers::registerClosure(const std::string& id,ClosureFactory factory){if(id.empty()||id=="pdg.path.v1"||!factory)throw std::invalid_argument("Invalid closure registration");std::lock_guard<std::mutex> lock(jointFactoryMutex());if(!jointClosureFactories().emplace(id,std::move(factory)).second)throw std::invalid_argument("Duplicate closure implementation");}
void JointSolvers::registerResponse(const std::string& id,Factory factory){if(id.empty()||id=="runtime"||id=="pdg.response.v1"||!factory)throw std::invalid_argument("Invalid joint response registration");std::lock_guard<std::mutex> lock(jointFactoryMutex());if(!jointFactories().emplace(id,std::move(factory)).second)throw std::invalid_argument("Duplicate joint response implementation");}
JointSolvers& JointSolvers::replace(const std::string& coordinate,const std::string& id,const std::vector<double>& parameters){mOwner.requireEditable();if(mOwner.mPath.attributes().getNativeConstraint())throw std::logic_error("Exact native constraints own their solver");if(coordinate=="closure"){
        ClosureFactory factory;{std::lock_guard<std::mutex> lock(jointFactoryMutex());auto it=jointClosureFactories().find(id);if(it==jointClosureFactories().end())throw std::invalid_argument("Unregistered closure implementation");factory=it->second;}
        auto solver=factory(parameters);if(!solver)throw std::invalid_argument("Null closure factory");mOwner.mClosure=std::move(solver);mOwner.mClosureImplementation=id;mOwner.mClosureParameters=parameters;return *this;
    }if(std::find(mOwner.mPath.coordinateIds().begin(),mOwner.mPath.coordinateIds().end(),coordinate)==mOwner.mPath.coordinateIds().end())throw std::invalid_argument("Unknown joint coordinate");Factory f;{std::lock_guard<std::mutex>lock(jointFactoryMutex());auto i=jointFactories().find(id);if(i==jointFactories().end())throw std::invalid_argument("Unregistered joint response implementation");f=i->second;}auto solver=f(parameters);if(!solver)throw std::invalid_argument("Joint response factory returned null");mOwner.mResponses[coordinate]={id,parameters,std::move(solver)};return *this;}
JointSolvers& JointSolvers::reset(const std::string& coordinate){mOwner.requireEditable();if(coordinate!="closure"&&coordinate!="ik"&&std::find(mOwner.mPath.coordinateIds().begin(),mOwner.mPath.coordinateIds().end(),coordinate)==mOwner.mPath.coordinateIds().end())throw std::invalid_argument("Unknown joint solver role");mOwner.mFailed=false;mOwner.mDiagnostics.error.clear();if(coordinate=="closure"){mOwner.mClosure.reset();mOwner.mClosureImplementation="pdg.path.v1";mOwner.mClosureParameters.clear();}else if(coordinate=="ik")mOwner.mPath.solvers.reset();else mOwner.mResponses.erase(coordinate);return *this;}
std::vector<double> Joint::encodeState()const {
    if(mSolving||mNativeStepPending||mFailed)throw std::runtime_error("Joint snapshots require a completed, successful solver step");
    if(mBreakHandler)throw std::runtime_error("Joint snapshots cannot save break handlers");
    std::vector<double> out{5,double(mCoordinates.size()),double(mRevision),mCorrectionRate,double(mIterations),mBroken?1.0:0.0};
    for(const auto& list:{mCoordinates,mVelocities,mRatchets})out.insert(out.end(),list.begin(),list.end());
    out.push_back(mResponses.size());
    auto text=[&](const std::string& v){out.push_back(v.size());for(unsigned char c:v)out.push_back(c);};
    auto values=[&](const std::vector<double>& v){out.push_back(v.size());for(double x:v){if(!std::isfinite(x))throw std::runtime_error("Nonfinite custom solver state");out.push_back(x);}};
    for(const auto& entry:mResponses){text(entry.first);text(entry.second.implementation);values(entry.second.parameters);values(entry.second.solver->saveState());}
    text(mPath.solvers.implementation());text(mClosureImplementation);
    if(mClosure){values(mClosureParameters);values(mClosure->saveState());}
    out.push_back(mJiggleRuntime.size());for(const auto& [coordinate,state]:mJiggleRuntime){text(coordinate);out.insert(out.end(),{state.desired,state.lagged,state.error,state.time,state.output,double(state.random)});}
    out.push_back(mRefinementActivity);
    return out;
}
void Joint::restoreState(const std::vector<double>& values){
    requireEditable();size_t index=0;auto real=[&](){if(index==values.size()||!std::isfinite(values[index]))throw std::invalid_argument("Invalid joint state");return values[index++];};
    auto integer=[&](uint64_t max){double v=real();if(v<0||v>double(max)||v!=std::floor(v))throw std::invalid_argument("Invalid joint state integer");return uint64_t(v);};
    auto format=integer(5);if(!format)throw std::invalid_argument("Unsupported joint state");auto count=integer(5);if(count!=mCoordinates.size())throw std::invalid_argument("Joint state coordinate mismatch");
    auto revision=integer(9007199254740991ULL);double correction=real();auto iterations=integer(256);if(correction<0||correction>1||!iterations)throw std::invalid_argument("Invalid joint solver state");
    const bool broken=format>=3?integer(1)!=0:false;
    if(broken && (mA || mB))throw std::invalid_argument("Broken state requires a detached connection");
    std::vector<double> q(count),v(count),r(count);for(auto* list:{&q,&v,&r})for(auto& x:*list)x=real();
    for(size_t i=0;i<count;++i)if(q[i]<*mPath.motions()[i].minimum||q[i]>*mPath.motions()[i].maximum)throw std::invalid_argument("Joint state exceeds bounds");
    auto text=[&](){auto n=integer(128);std::string s;while(n--)s+=char(integer(255));return s;};
    auto numbers=[&](){auto n=integer(4096);std::vector<double> v;while(n--)v.push_back(real());return v;};
    std::map<std::string,Response> responses;auto n=integer(count);while(n--){auto coordinate=text(),implementation=text();auto params=numbers(),state=numbers();JointSolvers::Factory factory;
        {std::lock_guard<std::mutex> lock(jointFactoryMutex());auto i=jointFactories().find(implementation);if(i==jointFactories().end())throw std::invalid_argument("Missing joint solver implementation");factory=i->second;}
        if(std::find(mPath.coordinateIds().begin(),mPath.coordinateIds().end(),coordinate)==mPath.coordinateIds().end()||responses.count(coordinate))throw std::invalid_argument("Invalid joint solver coordinate");
        auto solver=factory(params);if(!solver)throw std::invalid_argument("Null solver factory");solver->restoreState(state);responses.emplace(coordinate,Response{implementation,params,std::move(solver)});
    }
    JointIKSolvers ik;std::unique_ptr<JointClosureSolver> closure;std::string closureId="pdg.path.v1";std::vector<double> closureParams;
    if(format>=2){ik.select(text());closureId=text();if(closureId!="pdg.path.v1"){closureParams=numbers();auto state=numbers();JointSolvers::ClosureFactory factory;{std::lock_guard<std::mutex>lock(jointFactoryMutex());auto it=jointClosureFactories().find(closureId);if(it==jointClosureFactories().end())throw std::invalid_argument("Missing custom closure implementation");factory=it->second;}closure=factory(closureParams);if(!closure)throw std::invalid_argument("Null closure factory");closure->restoreState(state);}}
    std::map<std::string,JiggleRuntime> jiggle;
    if(format>=4){auto count=integer(mPath.coordinateIds().size());while(count--){auto coordinate=text();if(std::find(mPath.coordinateIds().begin(),mPath.coordinateIds().end(),coordinate)==mPath.coordinateIds().end())throw std::invalid_argument("Unknown jiggle state coordinate");JiggleRuntime state;state.desired=real();state.lagged=real();state.error=real();state.time=real();state.output=real();state.random=uint32_t(integer(4294967295ULL));if(state.time<0||state.time>=1048576.0||!jiggle.emplace(coordinate,state).second)throw std::invalid_argument("Invalid jiggle state");}}
    const double activity=format>=5?real():0;if(activity<0||activity>1)throw std::invalid_argument("Invalid joint refinement activity");
    if(index!=values.size())throw std::invalid_argument("Trailing joint state values");mRefinementActivity=activity;mJiggleRuntime=std::move(jiggle);resetPrimitive();mNative.reset();mCoordinates=std::move(q);mVelocities=std::move(v);mRatchets=std::move(r);mResponses=std::move(responses);mRevision=revision;mCorrectionRate=correction;mIterations=iterations;mPath.solvers=std::move(ik);mClosure=std::move(closure);mClosureImplementation=closureId;mClosureParameters=std::move(closureParams);mBroken=broken;if(broken)mPose=false;
}
std::vector<double> Joint::scriptCommand(int operation,const std::vector<double>& input){auto* self=this;
        std::vector<double> output;auto need=[&](size_t n){if(input.size()!=n)throw std::invalid_argument("Wrong joint argument count");};
        if(operation==0){need(0);output=self->getAttributes().encode();}
        else if(operation==1)self->updateAttributes(JointAttributes::decode(input));
        else if(operation==2)self->resetAttributes(JointAttributes::decode(input));
        else if(operation==3){need(0);auto s=self->getState();output={s.active?1.0:0.0,s.broken?1.0:0.0,double(s.revision),double(s.coordinates.size())};output.insert(output.end(),s.coordinates.begin(),s.coordinates.end());output.insert(output.end(),s.velocities.begin(),s.velocities.end());}
        else if(operation==4){need(0);auto d=self->getDiagnostics();output={d.positionError,d.angleError,d.force,d.torque,double(d.rank),d.saturated?1.0:0.0};for(unsigned char c:d.error)output.push_back(c);}
        else if(operation==5){need(6);JointIKOptions o;o.matchOrientation=input[3]!=0;o.tolerance=input[4];if(!std::isfinite(input[5])||input[5]<1||input[5]>10000||input[5]!=std::floor(input[5]))throw std::invalid_argument("Expected integer IK iterations");o.maxIterations=int(input[5]);auto r=self->solveIK({input[0],input[1],input[2]},o);output={r.frame.x,r.frame.y,r.frame.angle,r.positionError,r.angleError,r.converged?1.0:0.0,r.limited?1.0:0.0,double(r.iterations),double(r.rank)};output.insert(output.end(),r.coordinates.begin(),r.coordinates.end());}
        else if(operation==6){need(0);self->disconnect();}
        else if(operation==7){need(2);if(!std::isfinite(input[0])||input[0]<0||input[0]>1||!std::isfinite(input[1])||input[1]<1||input[1]>256||input[1]!=std::floor(input[1]))throw std::invalid_argument("Expected integer solver iterations");self->solvers.setCorrectionRate(input[0]).setIterations(int(input[1]));}
        else if(operation==8){need(0);auto list=self->solvers.list();output.push_back(list.size());for(const auto& item:list){for(const auto& text:{item.role,item.implementation}){output.push_back(text.size());for(unsigned char c:text)output.push_back(c);}output.push_back(item.required?1:0);}}
        else if(operation==10){size_t i=0;auto real=[&](){if(i==input.size()||std::isnan(input[i]))throw std::invalid_argument("Invalid IK chain packet");return input[i++];};auto integer=[&](size_t max){double n=real();if(!std::isfinite(n)||n<0||n>max||n!=std::floor(n))throw std::invalid_argument("Invalid IK chain count");return size_t(n);};
            JointFrame target{real(),real(),real()};JointIKOptions options;options.matchOrientation=integer(1)!=0;options.tolerance=real();options.maxIterations=integer(10000);auto count=integer(64);std::vector<JointAttributes> definitions;std::vector<std::vector<double>> seeds;
            for(size_t k=0;k<count;++k){auto n=integer(4096);std::vector<double> packet;while(n--)packet.push_back(real());definitions.push_back(JointAttributes::decode(packet));n=integer(5);packet.clear();while(n--)packet.push_back(real());seeds.push_back(packet);}if(i<input.size()){auto length=integer(128);options.implementation.clear();while(length--){auto c=integer(255);options.implementation+=char(c);}}if(i!=input.size())throw std::invalid_argument("Trailing IK chain values");auto root=self->getBodyA().getState();auto solved=solveJointChainIK(definitions,{root.x,root.y,root.rotation},target,options,seeds);auto r=solved.result;
            output={r.converged?1.0:0.0,r.limited?1.0:0.0,r.positionError,r.angleError,double(r.iterations),double(count)};
            for(size_t k=0;k<count;++k){auto f=solved.frames[k];output.insert(output.end(),{f.x,f.y,f.angle,double(solved.coordinates[k].size())});output.insert(output.end(),solved.coordinates[k].begin(),solved.coordinates[k].end());}
        }
        else if(operation==14){if(input.empty()||!std::isfinite(input[0])||input[0]<0||input[0]>128||input[0]!=std::floor(input[0])||input.size()!=size_t(input[0])+1)throw std::invalid_argument("Invalid chain solver name");std::string id;for(size_t i=1;i<input.size();++i){if(!std::isfinite(input[i])||input[i]<0||input[i]>255||input[i]!=std::floor(input[i]))throw std::invalid_argument("Invalid chain solver name");id+=char(input[i]);}JointIKSolvers::validateChainSolver(id);}
        else if(operation==12){need(1);if(input[0]==0)clearSlotA();else if(input[0]==1)clearSlotB();else throw std::invalid_argument("Invalid slot endpoint");}
        else if(operation==9){size_t i=0;auto text=[&](){if(i==input.size()||!std::isfinite(input[i])||input[i]<0||input[i]>128||input[i]!=std::floor(input[i]))throw std::invalid_argument("Invalid solver text");size_t n=input[i++];std::string s;while(n--){if(i==input.size()||!std::isfinite(input[i])||input[i]<0||input[i]>255||input[i]!=std::floor(input[i]))throw std::invalid_argument("Invalid solver text");s+=char(input[i++]);}return s;};auto role=text(),implementation=text();std::vector<double> parameters(input.begin()+i,input.end());if(role=="ik"){if(!parameters.empty())throw std::invalid_argument("Unexpected IK solver parameters");self->solvers.selectIK(implementation);}else self->solvers.replace(role,implementation,parameters);}
        else if(operation==15){need(0);self->resetJiggle();}
        else throw std::invalid_argument("Unknown joint command");
    return output;
}
namespace {
std::vector<Joint*> collectMechanicalJoints(const std::vector<PhysicsBody*>& bodies){std::set<PhysicsBody*> owners(bodies.begin(),bodies.end());std::set<Joint*> seen;std::vector<Joint*> result;for(auto* b:bodies)for(uint32_t i=0;i<b->getJointCount();++i){auto* j=&b->getJoint(i);if(owners.count(&j->getBodyA())&&owners.count(&j->getBodyB())&&seen.insert(j).second){j->addRef();result.push_back(j);}}return result;}
}
void PhysicsBody::finishNativeJoints(const std::vector<PhysicsBody*>& bodies,double seconds){auto joints=collectMechanicalJoints(bodies);for(auto* joint:joints){if(joint->mNative && joint->mNativeStepPending)try{joint->finishStep(seconds);}catch(const std::exception& error){joint->mSolving=false;joint->mNativeStepPending=false;joint->mFailed=true;joint->mDiagnostics.error=error.what();}joint->release();}}
void PhysicsBody::prepareJoints(const std::vector<PhysicsBody*>& bodies){auto joints=collectMechanicalJoints(bodies);try{for(auto* j:joints)j->prepareNative();}catch(...){for(auto* j:joints)j->release();throw;}for(auto* j:joints)j->release();}
void PhysicsBody::solveJoints(const std::vector<PhysicsBody*>& bodies,double seconds) {
    if(seconds==0)return;auto joints=collectMechanicalJoints(bodies);
    try {
        for(auto* joint:joints) {
#ifdef PDG_USE_CHIPMUNK_PHYSICS
            // Kinematic/static endpoints have no physical correction to solve.
            // Do not run the Basic closure solver for dormant Chipmunk joints.
            if(!joint->mNative && joint->mA->nativeBody() && joint->mB->nativeBody() &&
               joint->mA->getMode()!=physicsBody_Dynamic && joint->mB->getMode()!=physicsBody_Dynamic)continue;
#endif
            if(!joint->mNative){joint->beginStep(seconds);for(int i=0;i<joint->mIterations;++i)joint->solveIteration();}
            if(!joint->mNative || joint->mNativeStepPending)joint->finishStep(joint->mNative?joint->mSeconds:seconds);
        }
    }catch(...){for(auto* joint:joints){joint->mSolving=false;joint->mFailed=true;joint->release();}throw;}
    for(auto* joint:joints)joint->release();
}
} // namespace pdg
