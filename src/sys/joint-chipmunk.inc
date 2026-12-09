// Stock Chipmunk constraint composition. Included inside Joint::Native.
// The containing constraint participates once in each world pass. Its children
// use Chipmunk's own pre-step, warm-start and impulse functions, without path
// fitting or a nested PDG iteration loop.
enum StockRole { StockGeometry,StockSpring,StockMotor,StockFriction,StockRatchet,StockCustom };
struct StockConstraint {
    cpConstraint* constraint=nullptr;
    JVec savedImpulse{};
    StockRole role=StockGeometry;
    int coordinate=-1;
    Native* host=nullptr;
    double applied=0;
    int stopCoordinate=-1;
    bool lowerStop=false,reversedStop=false;
    double stopReference=0,stopSign=1;
    explicit StockConstraint(cpConstraint* value):constraint(value){}
    ~StockConstraint(){cpConstraintFree(constraint);}
};
std::vector<std::unique_ptr<StockConstraint>> stock;
std::vector<double> stockDefinition;
JointFrame stockZero;
JVec stockDerivative{};
cpVect stockAnchorA=cpvzero,stockAnchorB=cpvzero;
double stockAngleOffset=0,stockLastAngle=0;
bool stockAngular=false;
int stockAngularIndex=-1,stockLinearIndex=-1;
cpVect stockAxis=cpvzero,stockRotationA=cpv(1,0);
std::array<double,5> stockResponseImpulse{},stockResponseScale{},stockRestCoordinates{};
std::array<JointResponseSolver*,5> stockResponses{};

bool configureStock() {
    auto& joint=*owner;
    const auto& path=joint.physicalPath();
    if(joint.mClosure || path.coordinateCount()>2)return false;
    int angular=-1,linear=-1;
    for(size_t i=0;i<path.coordinateCount();++i) {
        const auto& motion=path.motions()[i];
        if(!path.angularCoordinates()[i] && *motion.ratchetStep)return false;
        auto& index=path.angularCoordinates()[i]?angular:linear;
        if(index!=-1)return false;index=int(i);
    }
    std::vector<double> zero(path.coordinateCount(),0);
    const auto derivatives=path.jacobian(zero);
    // A groove is fixed in one endpoint's frame. A slide following a free
    // pivot rotates with that pivot and requires a different composition.
    if(angular!=-1 && linear!=-1) {
        auto rotated=zero;rotated[angular]=.7;
        const auto axis=path.jacobian(rotated)[linear];
        for(int i=0;i<3;++i)if(std::abs(axis[i]-derivatives[linear][i])>1e-8)return false;
    }
    // A single free pivot plus fixed transforms is a pivot between two
    // analytically derived body-local anchors. Fixed motions are already folded
    // into evaluate(). Negative axes (reflected rigs) retain their sign.
    const auto definition=path.attributes().encode();
    std::array<JointResponseSolver*,5> responses{};
    for(size_t i=0;i<path.coordinateCount();++i){auto found=joint.mResponses.find(path.coordinateIds()[i]);if(found!=joint.mResponses.end())responses[i]=found->second.solver.get();}
    if(!stock.empty() && stockDefinition==definition && stockResponses==responses)return true;
    stockResponses=responses;stockApproximate=false;
    stock.clear();stockDefinition=definition;
    stockAngularIndex=angular;stockLinearIndex=linear;
    stockZero=path.evaluate(zero);
    stockAngular=angular!=-1;
    for(size_t i=0;i<zero.size();++i)stockResponseScale[i]=path.angularCoordinates()[i]?derivatives[i][2]:1;
    if(linear!=-1)stockAxis=cpv(derivatives[linear][0],derivatives[linear][1]);
    auto* ba=static_cast<cpBody*>(joint.mA->nativeBody());
    auto* bb=static_cast<cpBody*>(joint.mB->nativeBody());
    stockLastAngle=bb->a-ba->a;
    const double previous=angular==-1?0:joint.mCoordinates[angular]*derivatives[angular][2];
    stockAngleOffset=std::round((bb->a-ba->a-stockZero.angle-previous)/(2*std::acos(-1.0)))*(2*std::acos(-1.0));
    stockAnchorA=cpv(stockZero.x,stockZero.y);stockAnchorB=cpvzero;
    if(stockAngular) {
        stockDerivative=derivatives[angular];
        const double sign=stockDerivative[2];
        stockAnchorA=cpv(stockZero.x-stockDerivative[1]/sign,stockZero.y+stockDerivative[0]/sign);
        stockAnchorB=cpvunrotate(cpvsub(stockAnchorA,cpv(stockZero.x,stockZero.y)),cpvforangle(stockZero.angle));
    }
    if(linear!=-1) {
        const auto& motion=path.motions()[linear];
        const double lo=std::isfinite(*motion.minimum)?*motion.minimum:-10000;
        const double hi=std::isfinite(*motion.maximum)?*motion.maximum:10000;
        appendStock(cpGrooveJointNew(ba,bb,cpvadd(stockAnchorA,cpvmult(stockAxis,lo)),cpvadd(stockAnchorA,cpvmult(stockAxis,hi)),stockAnchorB));
    } else appendStock(cpPivotJointNew2(ba,bb,stockAnchorA,stockAnchorB));
    if(stockAngular) {
        const auto& motion=path.motions()[angular];
        double lo=stockZero.angle+stockAngleOffset+stockDerivative[2]* *motion.minimum;
        double hi=stockZero.angle+stockAngleOffset+stockDerivative[2]* *motion.maximum;
        if(lo>hi)std::swap(lo,hi);
        if(std::isfinite(lo)||std::isfinite(hi))appendStock(cpRotaryLimitJointNew(ba,bb,lo,hi));
    } else appendStock(cpGearJointNew(ba,bb,stockZero.angle+stockAngleOffset,1));
    addStockResponses();return true;
}
void appendStock(cpConstraint* constraint,StockRole role=StockGeometry,int coordinate=-1) {
    auto child=std::make_unique<StockConstraint>(constraint);child->role=role;child->coordinate=coordinate;child->host=this;
    cpConstraintSetUserData(constraint,child.get());stock.push_back(std::move(child));
}
double stockPhysicalTarget(size_t index,double coordinate)const {
    const bool angular=owner->physicalPath().angularCoordinates()[index];
    const double reference=stockApproximate?(angular?stockZero.angle+stockAngleOffset:stockLinearRest):(angular?stockZero.angle+stockAngleOffset:0);
    return reference+(coordinate-(stockApproximate?stockRestCoordinates[index]:0))/stockResponseScale[index];
}
void addStockResponses() {
    const auto& path=owner->physicalPath();
    auto* ba=static_cast<cpBody*>(owner->mA->nativeBody());auto* bb=static_cast<cpBody*>(owner->mB->nativeBody());
    for(size_t i=0;i<path.coordinateCount();++i) {
        const auto& motion=path.motions()[i];const bool pivot=path.angularCoordinates()[i];const double scale=stockResponseScale[i];
        const auto makeSpring=[&](double k,double d){return pivot?cpDampedRotarySpringNew(ba,bb,0,k,d):
            cpDampedSpringNew(ba,bb,stockAnchorA,stockAnchorB,0,k,d);};
        if(stockResponses[i] || *motion.stiffness || *motion.damping) {
            auto* constraint=makeSpring(*motion.stiffness*scale*scale,*motion.damping*scale*scale);
            appendStock(constraint,stockResponses[i]?StockCustom:StockSpring,int(i));
            if(stockResponses[i]) {
                if(pivot)cpDampedRotarySpringSetSpringTorqueFunc(constraint,[](cpConstraint* c,cpFloat){auto* child=static_cast<StockConstraint*>(cpConstraintGetUserData(c));return child->host->customStockEffort(child->coordinate)*child->host->stockResponseScale[child->coordinate];});
                else cpDampedSpringSetSpringForceFunc(constraint,[](cpConstraint* c,cpFloat){auto* child=static_cast<StockConstraint*>(cpConstraintGetUserData(c));return child->host->customStockEffort(child->coordinate)*child->host->stockResponseScale[child->coordinate];});
            }
        }
        if(stockResponses[i])continue;
        if(*motion.motorEffort>0)appendStock(pivot?cpSimpleMotorNew(ba,bb,-*motion.speed/scale):makeSpring(0,0),StockMotor,int(i));
        if(*motion.friction>0)appendStock(pivot?cpSimpleMotorNew(ba,bb,0):makeSpring(0,0),StockFriction,int(i));
        if(pivot && *motion.ratchetStep) {
            appendStock(cpRatchetJointNew(ba,bb,stockPhysicalTarget(i,*motion.ratchetPhase),*motion.ratchetStep/scale),StockRatchet,int(i));
            cpRatchetJointSetAngle(stock.back()->constraint,stockPhysicalTarget(i,owner->mRatchets[i]));
        }
    }
}
double customStockEffort(int coordinate) {
    auto& joint=*owner;auto response=joint.mResponses.find(joint.physicalPath().coordinateIds()[coordinate]);
    if(response==joint.mResponses.end())return 0;
    joint.mEvaluating=true;double effort;
    try{effort=response->second.solver->effort({joint.mCoordinates[coordinate],joint.mVelocities[coordinate],joint.mSeconds});}
    catch(...){joint.mEvaluating=false;throw;}joint.mEvaluating=false;
    if(!std::isfinite(effort))throw std::runtime_error("Custom joint response returned nonfinite effort");return effort;
}

struct StockVelocity {cpVect a,b;double wa,wb;};
StockVelocity stockVelocity()const{return {bodyA->v,bodyB->v,bodyA->w,bodyB->w};}
// Accounting/capping adapts the impulses produced by stock Chipmunk. It does
// not calculate a replacement constraint impulse. Capture both endpoints so
// diagnostics remain valid when either endpoint is static.
double accountStock(const StockVelocity& before,StockConstraint* response=nullptr) {
    auto& joint=*owner;
    cpVect force;double torque;
    if(bodyB->m_inv>0) {
        force=cpvmult(cpvsub(bodyB->v,before.b),bodyB->m);
        torque=(bodyB->w-before.wb)*bodyB->i;
    } else {
        force=cpvmult(cpvsub(before.a,bodyA->v),bodyA->m);
        torque=(before.wa-bodyA->w)*bodyA->i-cpvcross(cpvsub(bodyB->p,bodyA->p),force);
    }
    for(double value:{force.x,force.y,torque})if(!std::isfinite(value))throw std::overflow_error("Joint impulse exceeds finite body state");
    const auto local=cpvunrotate(force,stockRotationA);
    const JVec wrench{local.x,local.y,torque};

    double scale=wrenchScale(wrench,{joint.mImpulseX,joint.mImpulseY,joint.mImpulseAngle},anchorX,anchorY,forceCap,torqueCap);
    double responseEffort=0;
    if(response && response->role!=StockRatchet) {
        const auto& motion=joint.physicalPath().motions()[response->coordinate];
        responseEffort=joint.physicalPath().angularCoordinates()[response->coordinate]?torque:cpvdot(local,stockAxis);
        const double responseScale=std::abs(stockResponseScale[response->coordinate]);
        auto cap=[&](double accumulated,double maximum){return wrenchScale({0,0,responseEffort},{0,0,accumulated},0,0,INFINITY,maximum*joint.mSeconds);};
        scale=std::min(scale,cap(stockResponseImpulse[response->coordinate],*motion.maxEffort*responseScale));
        if(response->role==StockMotor)scale=std::min(scale,cap(response->applied,*motion.motorEffort*responseScale));
        if(response->role==StockFriction)scale=std::min(scale,cap(response->applied,*motion.friction*responseScale));
        stockResponseImpulse[response->coordinate]+=responseEffort*scale;response->applied+=responseEffort*scale;
    }
    joint.mDiagnostics.saturated|=scale<1;
    if(scale<1) {
        bodyA->v=cpvlerp(before.a,bodyA->v,scale);bodyB->v=cpvlerp(before.b,bodyB->v,scale);
        bodyA->w=before.wa+(bodyA->w-before.wa)*scale;bodyB->w=before.wb+(bodyB->w-before.wb)*scale;
    }
    joint.mImpulseX+=wrench[0]*scale;joint.mImpulseY+=wrench[1]*scale;joint.mImpulseAngle+=wrench[2]*scale;
    return scale;
}
void sampleStock() {
    if(stockApproximate){sampleApproximateStock();return;}
    auto& joint=*owner;const auto frame=joint.relativeFrame();
    joint.mDiagnostics.rank=int(joint.physicalPath().coordinateCount());
    if(stockAngular) {
        const auto& motion=joint.physicalPath().motions()[stockAngularIndex];
        const double q=(frame.angle-stockZero.angle-stockAngleOffset)/stockDerivative[2];
        joint.mCoordinates[stockAngularIndex]=std::clamp(q,*motion.minimum,*motion.maximum);
        joint.mVelocities[stockAngularIndex]=(bodyB->w-bodyA->w)/stockDerivative[2];
    }
    if(stockLinearIndex!=-1) {
        const auto& motion=joint.physicalPath().motions()[stockLinearIndex];
        const auto attached=cpBodyWorldToLocal(bodyA,cpBodyLocalToWorld(bodyB,stockAnchorB));
        const double q=cpvdot(cpvsub(attached,stockAnchorA),stockAxis);
        joint.mCoordinates[stockLinearIndex]=std::clamp(q,*motion.minimum,*motion.maximum);
        const auto world=cpBodyLocalToWorld(bodyB,stockAnchorB);
        const auto relative=cpvsub(cpBodyGetVelocityAtWorldPoint(bodyB,world),cpBodyGetVelocityAtWorldPoint(bodyA,world));
        joint.mVelocities[stockLinearIndex]=cpvdot(cpvunrotate(relative,cpvforangle(bodyA->a)),stockAxis);
    }
    for(const auto& child:stock)if(child->role==StockRatchet)
        joint.mRatchets[child->coordinate]=(cpRatchetJointGetAngle(child->constraint)-stockZero.angle-stockAngleOffset)*stockResponseScale[child->coordinate];
    const auto expected=joint.physicalPath().evaluate(joint.mCoordinates);
    joint.mDiagnostics.positionError=std::hypot(frame.x-expected.x,frame.y-expected.y);
    joint.mDiagnostics.angleError=std::remainder(frame.angle-expected.angle,2*std::acos(-1.0));
}
void preStock(double seconds) {
    auto& joint=*owner;detail::RigProfile::Scope profile(detail::RigProfile::JointPrepare);
    detail::RigProfile::add(detail::RigProfile::JointPrepares);
    joint.mSeconds=seconds;joint.mSolving=true;joint.mImpulseX=joint.mImpulseY=joint.mImpulseAngle=0;joint.mDiagnostics={};
    bodyA=static_cast<cpBody*>(joint.mA->nativeBody());bodyB=static_cast<cpBody*>(joint.mB->nativeBody());
    const double currentAngle=bodyB->a-bodyA->a;
    const double turn=2*std::acos(-1.0),shift=std::round((currentAngle-stockLastAngle)/turn)*turn;
    stockLastAngle=currentAngle;
    if(shift!=0){stockAngleOffset+=shift;for(const auto& child:stock){auto* c=child->constraint;
        if(cpConstraintIsRotaryLimitJoint(c)){auto* v=reinterpret_cast<cpRotaryLimitJoint*>(c);v->min+=shift;v->max+=shift;}
        else if(cpConstraintIsGearJoint(c))reinterpret_cast<cpGearJoint*>(c)->phase+=shift;
        else if(cpConstraintIsRatchetJoint(c)){auto* v=reinterpret_cast<cpRatchetJoint*>(c);v->angle+=shift;v->phase+=shift;}
    }}
    stockRotationA=cpvforangle(bodyA->a);
    const auto& attributes=joint.physicalPath().attributes();const auto authoredAnchor=*attributes.anchorB;
    const auto anchor=cpvrotate(cpv(authoredAnchor.x,authoredAnchor.y),cpvforangle(bodyB->a-bodyA->a));
    anchorX=anchor.x;anchorY=anchor.y;forceCap=*attributes.maxForce*seconds;torqueCap=*attributes.maxTorque*seconds;
    // Preserve the public correction fraction per substep. Chipmunk expresses
    // its bias as error remaining after one second, so convert at the actual dt.
    value->base.errorBias=std::pow(1-joint.mCorrectionRate,1/seconds);
    joint.mRefinementActivity=0;
    sampleStock();
    stockResponseImpulse.fill(0);
    for(const auto& child:stock)child->applied=0;
    if(!stockApproximate && stockLinearIndex!=-1) {
        const auto& motion=joint.physicalPath().motions()[stockLinearIndex];
        if(!std::isfinite(*motion.minimum)||!std::isfinite(*motion.maximum)) {
            // Represent an unbounded rail by a moving, collinear groove window.
            // Its ends stay beyond the current coordinate and predicted travel;
            // changing the window does not change the rail's normal constraint.
            const auto attached=cpBodyWorldToLocal(bodyA,cpBodyLocalToWorld(bodyB,stockAnchorB));
            const double q=cpvdot(cpvsub(attached,stockAnchorA),stockAxis);
            const double span=std::max(10000.0,4*(std::abs(q)+std::abs(joint.mVelocities[stockLinearIndex])*seconds+1));
            const double lo=std::isfinite(*motion.minimum)?*motion.minimum:q-span;
            const double hi=std::isfinite(*motion.maximum)?*motion.maximum:q+span;
            auto* groove=reinterpret_cast<cpGrooveJoint*>(stock.front()->constraint);
            groove->grv_a=cpvadd(stockAnchorA,cpvmult(stockAxis,lo));groove->grv_b=cpvadd(stockAnchorA,cpvmult(stockAxis,hi));
        }
    }
    if(stockApproximate){prepareApproximateStops();prepareStockSectors();}
    for(const auto& child:stock) {
        auto* constraint=child->constraint;
        constraint->errorBias=value->base.errorBias;
        // Chipmunk uses a zero bias as its inactive-limit sentinel. Retain a
        // negligible bias for an enabled stop when correction is disabled, so
        // its native unilateral impulse still blocks outward velocity.
        if(cpConstraintIsRotaryLimitJoint(constraint) && constraint->errorBias==1)
            constraint->errorBias=1-1e-12;
        // Native vector pivots enforce a resultant cap; angular limits have a
        // separate cap. accountStock additionally preserves their shared wrench.
        constraint->maxForce=(cpConstraintIsPivotJoint(constraint)||cpConstraintIsGrooveJoint(constraint)||cpConstraintIsPinJoint(constraint)||cpConstraintIsSlideJoint(constraint))?*joint.physicalPath().attributes().maxForce:*joint.physicalPath().attributes().maxTorque;
        const auto before=stockVelocity();
        if(child->coordinate!=-1 && child->role!=StockRatchet) {
            const auto& motion=joint.physicalPath().motions()[child->coordinate];
            const double responseScale=std::abs(stockResponseScale[child->coordinate]);
            constraint->maxForce=std::min(*motion.maxEffort*responseScale,*joint.physicalPath().attributes().maxTorque);
            if(child->role==StockMotor)constraint->maxForce=std::min(constraint->maxForce,*motion.motorEffort*responseScale);
            if(child->role==StockFriction)constraint->maxForce=std::min(constraint->maxForce,*motion.friction*responseScale);
            if(cpConstraintIsDampedRotarySpring(constraint)) {
                auto* spring=reinterpret_cast<cpDampedRotarySpring*>(constraint);
                double rest=*motion.rest;
                if(child->role==StockSpring && !joint.mPose && *motion.stiffness>0)rest=joint.filterDesired(joint.physicalPath().coordinateIds()[child->coordinate],rest,seconds);
                spring->restAngle=-stockPhysicalTarget(child->coordinate,rest);
                if(child->role==StockCustom)spring->stiffness=spring->damping=0;
                spring->jAcc=0;
            } else if(cpConstraintIsDampedSpring(constraint)) {
                auto* spring=reinterpret_cast<cpDampedSpring*>(constraint);
                double rest=*motion.rest;
                if(child->role==StockSpring && !joint.mPose && *motion.stiffness>0)rest=joint.filterDesired(joint.physicalPath().coordinateIds()[child->coordinate],rest,seconds);
                const double target=stockPhysicalTarget(child->coordinate,rest);
                if(stockApproximate && !stockApproximateRail) {
                    const auto worldA=cpBodyLocalToWorld(bodyA,stockAnchorA),worldB=cpBodyLocalToWorld(bodyB,stockAnchorB);
                    const double offset=cpvdist(worldA,worldB)<1e-6?1e-6:0;
                    spring->anchorA=cpvsub(stockAnchorA,cpvmult(stockAxis,offset));spring->restLength=std::max(0.0,target)+offset;
                } else {
                    const double offset=10000+std::abs(joint.mCoordinates[child->coordinate])+std::abs(target);
                    spring->anchorA=cpvsub(stockAnchorA,cpvmult(stockAxis,offset));spring->restLength=offset+target;
                }
                if(child->role==StockCustom)spring->stiffness=spring->damping=0;
                spring->jAcc=0;
            }
        }
        child->savedImpulse=stockImpulse(constraint);
        constraint->klass->preStep(constraint,seconds);
        if(child->role!=StockGeometry && child->role!=StockRatchet) {
            limitStockChild(*child,accountStock(before,child.get()),false);
            if(cpConstraintIsDampedSpring(constraint) && (child->role==StockMotor || child->role==StockFriction)) {
                // Chipmunk's radial damper supplies the scalar effective-mass
                // velocity solve. A collinear distant anchor gives signed rail
                // travel; its target velocity makes this a bounded rail motor.
                auto* spring=reinterpret_cast<cpDampedSpring*>(constraint);
                spring->v_coef=1;spring->target_vrn=child->role==StockMotor?*joint.physicalPath().motions()[child->coordinate].speed/stockResponseScale[child->coordinate]:0;
            }
        }
    }
}
// Keep Chipmunk's cached accumulators consistent with any aggregate cap.
// These are native pivot/gear/limit accumulators, not PDG constraint rows.
JVec stockImpulse(cpConstraint* c)const {
    if(cpConstraintIsPivotJoint(c)){auto v=reinterpret_cast<cpPivotJoint*>(c)->jAcc;return {v.x,v.y,0};}
    if(cpConstraintIsGrooveJoint(c)){auto v=reinterpret_cast<cpGrooveJoint*>(c)->jAcc;return {v.x,v.y,0};}
    if(cpConstraintIsPinJoint(c))return {0,0,reinterpret_cast<cpPinJoint*>(c)->jnAcc};
    if(cpConstraintIsSlideJoint(c))return {0,0,reinterpret_cast<cpSlideJoint*>(c)->jnAcc};
    if(cpConstraintIsGearJoint(c))return {0,0,reinterpret_cast<cpGearJoint*>(c)->jAcc};
    if(cpConstraintIsSimpleMotor(c))return {0,0,reinterpret_cast<cpSimpleMotor*>(c)->jAcc};
    if(cpConstraintIsRatchetJoint(c))return {0,0,reinterpret_cast<cpRatchetJoint*>(c)->jAcc};
    if(cpConstraintIsDampedSpring(c))return {0,0,reinterpret_cast<cpDampedSpring*>(c)->jAcc};
    if(cpConstraintIsDampedRotarySpring(c))return {0,0,reinterpret_cast<cpDampedRotarySpring*>(c)->jAcc};
    return {0,0,reinterpret_cast<cpRotaryLimitJoint*>(c)->jAcc};
}
void setStockImpulse(cpConstraint* c,const JVec& impulse) {
    if(cpConstraintIsPivotJoint(c))reinterpret_cast<cpPivotJoint*>(c)->jAcc=cpv(impulse[0],impulse[1]);
    else if(cpConstraintIsGrooveJoint(c))reinterpret_cast<cpGrooveJoint*>(c)->jAcc=cpv(impulse[0],impulse[1]);
    else if(cpConstraintIsPinJoint(c))reinterpret_cast<cpPinJoint*>(c)->jnAcc=impulse[2];
    else if(cpConstraintIsSlideJoint(c))reinterpret_cast<cpSlideJoint*>(c)->jnAcc=impulse[2];
    else if(cpConstraintIsGearJoint(c))reinterpret_cast<cpGearJoint*>(c)->jAcc=impulse[2];
    else if(cpConstraintIsSimpleMotor(c))reinterpret_cast<cpSimpleMotor*>(c)->jAcc=impulse[2];
    else if(cpConstraintIsRatchetJoint(c))reinterpret_cast<cpRatchetJoint*>(c)->jAcc=impulse[2];
    else if(cpConstraintIsDampedSpring(c))reinterpret_cast<cpDampedSpring*>(c)->jAcc=impulse[2];
    else if(cpConstraintIsDampedRotarySpring(c))reinterpret_cast<cpDampedRotarySpring*>(c)->jAcc=impulse[2];
    else reinterpret_cast<cpRotaryLimitJoint*>(c)->jAcc=impulse[2];
}
void limitStockChild(StockConstraint& child,double scale,bool cached) {
    if(scale==1)return;auto impulse=stockImpulse(child.constraint);
    for(size_t i=0;i<3;++i)impulse[i]=cached?impulse[i]*scale:child.savedImpulse[i]+(impulse[i]-child.savedImpulse[i])*scale;
    setStockImpulse(child.constraint,impulse);
}
void cachedStock(double coefficient) {
    const auto before=stockVelocity();
    for(const auto& child:stock)if(child->role==StockGeometry || child->role==StockRatchet)
        child->constraint->klass->applyCachedImpulse(child->constraint,coefficient);
    const double scale=accountStock(before);
    for(const auto& child:stock)if(child->role==StockGeometry || child->role==StockRatchet)limitStockChild(*child,scale,true);
    for(const auto& child:stock)if(child->role!=StockGeometry && child->role!=StockRatchet) {
        const auto previous=stockVelocity();child->constraint->klass->applyCachedImpulse(child->constraint,coefficient);
        limitStockChild(*child,accountStock(previous,child.get()),true);
    }
}
void solveStock(double seconds) {
    detail::RigProfile::Scope profile(detail::RigProfile::JointSolve);
    detail::RigProfile::add(detail::RigProfile::JointCalls);
    const auto before=stockVelocity();
    for(const auto& child:stock)if(child->role==StockGeometry || child->role==StockRatchet) {
        child->savedImpulse=stockImpulse(child->constraint);
        child->constraint->klass->applyImpulse(child->constraint,seconds);
        const double cap=child->constraint->maxForce*seconds;
        if(std::isfinite(cap) && cpConstraintGetImpulse(child->constraint)>=cap-1e-12)owner->mDiagnostics.saturated=true;
    }
    const double scale=accountStock(before);
    for(const auto& child:stock)if(child->role==StockGeometry || child->role==StockRatchet)limitStockChild(*child,scale,false);
    for(const auto& child:stock)if(child->role!=StockGeometry && child->role!=StockRatchet) {
        const auto previous=stockVelocity();child->savedImpulse=stockImpulse(child->constraint);
        child->constraint->klass->applyImpulse(child->constraint,seconds);
        limitStockChild(*child,accountStock(previous,child.get()),false);
    }
}

#include "joint-chipmunk-approx.inc"
