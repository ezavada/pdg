// Deliberately reduced physical representations for paths that stock two-body
// constraints cannot express exactly. No connector bodies or PDG closure rows.
// The authored JointPath remains unchanged for IK and attribute transport.
bool stockApproximate=false,stockApproximateRail=false;
double stockLinearRest=0,stockMinimum=0,stockMaximum=INFINITY;
int stockApproximateRank=3;
int stockConnectorFirst=-1,stockConnectorLast=-1;
double stockConnectorHeading=0,stockConnectorAngle=0,stockConnectorOffset=0;
double stockConnectorFirstSign=1,stockConnectorLastSign=1;

void configureApproximateStock() {
    auto& joint=*owner;const auto& path=joint.physicalPath();const auto& attributes=path.attributes();
    const auto definition=attributes.encode();std::array<JointResponseSolver*,5> responses{};
    for(size_t i=0;i<path.coordinateCount();++i){auto found=joint.mResponses.find(path.coordinateIds()[i]);if(found!=joint.mResponses.end())responses[i]=found->second.solver.get();}
    if(stockApproximate && !stock.empty() && stockDefinition==definition && stockResponses==responses)return;
    stock.clear();stockDefinition=definition;stockResponses=responses;stockApproximate=true;stockApproximateRail=false;
    stockAngularIndex=stockLinearIndex=-1;stockConnectorFirst=stockConnectorLast=-1;stockConnectorOffset=0;
    int angularCount=0,linearCount=0;
    std::vector<double> rest;
    for(size_t i=0;i<path.coordinateCount();++i) {
        const auto& motion=path.motions()[i];rest.push_back(std::clamp(*motion.rest,*motion.minimum,*motion.maximum));
        stockRestCoordinates[i]=rest.back();
        if(path.angularCoordinates()[i]){++angularCount;if(stockAngularIndex==-1)stockAngularIndex=int(i);}
        else{++linearCount;if(stockLinearIndex==-1)stockLinearIndex=int(i);}
    }
    stockAngular=angularCount>0;stockZero=path.evaluate(rest);stockDerivative={0,0,1};
    auto* ba=static_cast<cpBody*>(joint.mA->nativeBody());auto* bb=static_cast<cpBody*>(joint.mB->nativeBody());
    const auto derivatives=path.jacobian(rest);
    // Continue the saved coordinate branch rather than choosing a fresh turn
    // nearest the rest pose when native allocations are rebuilt.
    double previousAngle=0;
    for(size_t i=0;i<path.coordinateCount();++i)if(path.angularCoordinates()[i])
        previousAngle+=derivatives[i][2]*(joint.mCoordinates[i]-stockRestCoordinates[i]);
    stockLastAngle=bb->a-ba->a;
    stockAngleOffset=std::round((bb->a-ba->a-stockZero.angle-previousAngle)/(2*std::acos(-1.0)))*(2*std::acos(-1.0));
    stockAnchorA=cpv(attributes.anchorA->x,attributes.anchorA->y);stockAnchorB=cpv(attributes.anchorB->x,attributes.anchorB->y);
    double minimumAngle=0,maximumAngle=0;
    for(const auto& segment:attributes.segments) {
        minimumAngle+=segment.frame.angle;maximumAngle+=segment.frame.angle;
        if(segment.kind==joint_Pivot){double lo=segment.axisX* *segment.motion.minimum,hi=segment.axisX* *segment.motion.maximum;if(lo>hi)std::swap(lo,hi);minimumAngle+=lo;maximumAngle+=hi;}
    }
    stockMinimum=0;stockMaximum=0;
    for(const auto& segment:attributes.segments) {
        stockMaximum+=std::hypot(segment.frame.x,segment.frame.y);
        if(segment.kind==joint_Slide)stockMaximum+=std::max(std::abs(*segment.motion.minimum),std::abs(*segment.motion.maximum));
    }
    for(const auto& slot:{attributes.slotA,attributes.slotB})if(slot)
        stockMaximum+=std::max(std::abs(*slot->motion.minimum),std::abs(*slot->motion.maximum));

    // Match a two-pivot connector structurally, never by rank at the current
    // pose: a straight swivel is singular but must still be a pin/slide.
    int first=-1,last=-1;
    for(size_t i=0;i<path.coordinateCount();++i)if(path.angularCoordinates()[i]){if(first==-1)first=int(i);last=int(i);}
    bool pin=false;
    const bool slots=attributes.slotA.has_value()||attributes.slotB.has_value();
    if(angularCount==2 && linearCount<=1 && (!slots || (stockLinearIndex>=0 && attributes.slotA && !attributes.slotB && path.coordinateIds()[stockLinearIndex]=="slotA"))) {
        std::vector<double> zero(path.coordinateCount(),0);const auto frame=path.evaluate(zero);const auto j=path.jacobian(zero);
        auto center=[&](int index){return cpv(frame.x-j[index][1]/j[index][2],frame.y+j[index][0]/j[index][2]);};
        const auto a=center(first),b=center(last),delta=cpvsub(b,a);const double length=cpvlength(delta);
        const auto end=cpvunrotate(cpvsub(b,cpv(frame.x,frame.y)),cpvforangle(frame.angle));
        if(linearCount==0 && length>1e-8) {
            stockAnchorA=a;stockAnchorB=end;stockMinimum=stockMaximum=length;pin=true;stockConnectorFirst=first;stockConnectorLast=last;stockConnectorHeading=std::atan2(delta.y,delta.x);stockConnectorAngle=frame.angle;
        } else if(linearCount==1 && first<stockLinearIndex && stockLinearIndex<last) {
            const auto axis=cpv(j[stockLinearIndex][0],j[stockLinearIndex][1]);const auto& motion=path.motions()[stockLinearIndex];
            const double offset=cpvdot(delta,axis);
            if(std::abs(cpvcross(delta,axis))<1e-7 && offset+*motion.minimum>=0) {
                stockAnchorA=a;stockAnchorB=end;stockMinimum=offset+*motion.minimum;stockMaximum=offset+*motion.maximum;stockConnectorFirst=first;stockConnectorLast=last;stockConnectorHeading=std::atan2(axis.y,axis.x);stockConnectorAngle=frame.angle;stockConnectorOffset=offset;
            }
        } else if(attributes.slotA && path.coordinateIds()[stockLinearIndex]=="slotA" && length>1e-8) {
            const auto& slot=*attributes.slotA;const double mid=(*slot.motion.minimum+*slot.motion.maximum)/2,half=(*slot.motion.maximum-*slot.motion.minimum)/2;
            stockAnchorA=cpvadd(a,cpvmult(cpv(slot.axisX,slot.axisY),mid));stockAnchorB=end;
            stockMinimum=std::max(0.0,length-half);stockMaximum=length+half;
        }
    }
    // Parallel travel with a fixed orientation reduces to a single groove.
    // With pivots, require an invariant axis under every pivot as well.
    if(linearCount>0 && angularCount<=1) {
        auto axis=cpv(derivatives[stockLinearIndex][0],derivatives[stockLinearIndex][1]);
        bool parallel=cpvlength(axis)>.999;
        for(size_t i=0;i<path.coordinateCount();++i)if(!path.angularCoordinates()[i])
            parallel&=std::abs(cpvcross(axis,cpv(derivatives[i][0],derivatives[i][1])))<1e-7;
        if(angularCount==1) {
            auto turned=rest;turned[stockAngularIndex]+=.7;const auto rotated=path.jacobian(turned);
            for(size_t i=0;i<path.coordinateCount();++i)if(!path.angularCoordinates()[i])
                parallel&=std::hypot(rotated[i][0]-derivatives[i][0],rotated[i][1]-derivatives[i][1])<1e-7;
        }
        if(parallel) {
            stockApproximateRail=true;stockAxis=axis;stockMinimum=stockMaximum=0;
            std::vector<double> zero(path.coordinateCount(),0);const auto f=path.evaluate(zero);
            stockAnchorA=cpv(f.x,f.y);stockAnchorB=cpvzero;
            if(angularCount==1) {
                const auto d=path.jacobian(zero)[stockAngularIndex];
                stockAnchorA=cpv(f.x-d[1]/d[2],f.y+d[0]/d[2]);
                stockAnchorB=cpvunrotate(cpvsub(stockAnchorA,cpv(f.x,f.y)),cpvforangle(f.angle));
            }
            for(size_t i=0;i<path.coordinateCount();++i)if(!path.angularCoordinates()[i]) {
                const double sign=cpvdot(axis,cpv(derivatives[i][0],derivatives[i][1]));
                double lo=sign* *path.motions()[i].minimum,hi=sign* *path.motions()[i].maximum;if(lo>hi)std::swap(lo,hi);
                stockMinimum+=lo;stockMaximum+=hi;
            }
        }
    }
    const auto restPoint=cpvadd(cpv(stockZero.x,stockZero.y),cpvrotate(stockAnchorB,cpvforangle(stockZero.angle)));
    const auto restDelta=cpvsub(restPoint,stockAnchorA);
    if(!stockApproximateRail)stockAxis=cpvlength(restDelta)>1e-8?cpvnormalize(restDelta):cpv(1,0);
    stockLinearRest=stockApproximateRail?cpvdot(restDelta,stockAxis):cpvlength(restDelta);
    for(size_t i=0;i<path.coordinateCount();++i) {
        if(path.angularCoordinates()[i])stockResponseScale[i]=derivatives[i][2]/angularCount;
        else {
            const double projection=cpvdot(stockAxis,cpv(derivatives[i][0],derivatives[i][1]));
            stockResponseScale[i]=(projection<0?-1.0:1.0)/linearCount;
        }
    }
    if(stockApproximateRail) {
        const double lo=std::isfinite(stockMinimum)?stockMinimum:stockLinearRest-10000;
        const double hi=std::isfinite(stockMaximum)?stockMaximum:stockLinearRest+10000;
        appendStock(cpGrooveJointNew(ba,bb,cpvadd(stockAnchorA,cpvmult(stockAxis,lo)),cpvadd(stockAnchorA,cpvmult(stockAxis,hi)),stockAnchorB));
        stockApproximateRank=stockAngular?2:1;
    } else if(pin) {
        appendStock(cpPinJointNew(ba,bb,stockAnchorA,stockAnchorB));cpPinJointSetDist(stock.front()->constraint,stockMinimum);stockApproximateRank=2;
    } else if(stockMaximum==0) {
        appendStock(cpPivotJointNew2(ba,bb,stockAnchorA,stockAnchorB));stockApproximateRank=stockAngular?1:0;
    } else {
        appendStock(cpSlideJointNew(ba,bb,stockAnchorA,stockAnchorB,stockMinimum,stockMaximum));stockApproximateRank=stockAngular?3:2;
    }
    if(!stockAngular)appendStock(cpGearJointNew(ba,bb,minimumAngle+stockAngleOffset,1));
    else if(std::isfinite(minimumAngle)||std::isfinite(maximumAngle))appendStock(cpRotaryLimitJointNew(ba,bb,minimumAngle+stockAngleOffset,maximumAngle+stockAngleOffset));
    if(stockConnectorFirst!=-1) {
        stockConnectorFirstSign=derivatives[stockConnectorFirst][2];stockConnectorLastSign=derivatives[stockConnectorLast][2];
        for(int index:{stockConnectorFirst,stockConnectorLast}) {
            const bool reversed=index==stockConnectorLast;const auto& motion=path.motions()[index];
            const double sign=derivatives[index][2]*(reversed?-1:1);
            const double reference=reversed?stockConnectorHeading+std::acos(-1.0)-stockConnectorAngle:stockConnectorHeading;
            if(std::isfinite(*motion.maximum) && std::isfinite(*motion.minimum) && *motion.maximum-*motion.minimum>=2*std::acos(-1.0))continue;
            for(bool lower:{true,false})if(std::isfinite(lower?*motion.minimum:*motion.maximum)) {
                appendStock(cpSlideJointNew(reversed?bb:ba,reversed?ba:bb,reversed?stockAnchorB:stockAnchorA,reversed?stockAnchorA:stockAnchorB,0,INFINITY));
                auto& child=*stock.back();child.stopCoordinate=index;child.lowerStop=lower;child.reversedStop=reversed;child.stopReference=reference;child.stopSign=sign;
            }
        }
    }
    addStockResponses();
}
void sampleApproximateStock() {
    auto& joint=*owner;const auto& path=joint.physicalPath();const auto frame=joint.relativeFrame();
    const auto attached=cpBodyWorldToLocal(bodyA,cpBodyLocalToWorld(bodyB,stockAnchorB));const auto delta=cpvsub(attached,stockAnchorA);
    const double distance=stockApproximateRail?cpvdot(delta,stockAxis):cpvlength(delta);
    if(!stockApproximateRail && cpvlength(delta)>1e-8)stockAxis=cpvnormalize(delta);
    const auto world=cpBodyLocalToWorld(bodyB,stockAnchorB);
    const auto relative=cpvsub(cpBodyGetVelocityAtWorldPoint(bodyB,world),cpBodyGetVelocityAtWorldPoint(bodyA,world));
    const double speed=cpvdot(cpvunrotate(relative,cpvforangle(bodyA->a)),stockAxis);
    const double connectorPrevious=stockConnectorFirst!=-1?joint.mCoordinates[stockConnectorFirst]:0;
    for(size_t i=0;i<path.coordinateCount();++i) {
        const auto& motion=path.motions()[i];const bool angular=path.angularCoordinates()[i];
        const double error=angular?frame.angle-stockZero.angle-stockAngleOffset:distance-stockLinearRest;
        joint.mCoordinates[i]=std::clamp(stockRestCoordinates[i]+stockResponseScale[i]*error,*motion.minimum,*motion.maximum);
        joint.mVelocities[i]=stockResponseScale[i]*(angular?bodyB->w-bodyA->w:speed);
    }
    if(stockConnectorFirst!=-1) {
        const auto direction=cpvsub(attached,stockAnchorA);
        const double firstSign=stockConnectorFirstSign,lastSign=stockConnectorLastSign;
        if(cpvlength(direction)>1e-8) {
            const double angle=std::atan2(direction.y,direction.x);
            const double previous=connectorPrevious;
            const double q=previous+std::remainder(angle-stockConnectorHeading-firstSign*previous,2*std::acos(-1.0))/firstSign;
            const auto& a=path.motions()[stockConnectorFirst];joint.mCoordinates[stockConnectorFirst]=std::clamp(q,*a.minimum,*a.maximum);
            const double headingSpeed=cpvcross(direction,cpvunrotate(relative,cpvforangle(bodyA->a)))/cpvlengthsq(direction);
            joint.mVelocities[stockConnectorFirst]=headingSpeed/firstSign;
            joint.mVelocities[stockConnectorLast]=(bodyB->w-bodyA->w-headingSpeed)/lastSign;
            const auto& b=path.motions()[stockConnectorLast];const double qb=(frame.angle-stockConnectorAngle-stockAngleOffset-firstSign*q)/lastSign;
            joint.mCoordinates[stockConnectorLast]=std::clamp(qb,*b.minimum,*b.maximum);
        }
        if(stockLinearIndex!=-1){const auto& motion=path.motions()[stockLinearIndex];joint.mCoordinates[stockLinearIndex]=std::clamp(distance-stockConnectorOffset,*motion.minimum,*motion.maximum);}
    }
    for(const auto& child:stock)if(child->role==StockRatchet)
        joint.mRatchets[child->coordinate]=stockRestCoordinates[child->coordinate]+stockResponseScale[child->coordinate]*(cpRatchetJointGetAngle(child->constraint)-stockZero.angle-stockAngleOffset);
    joint.mDiagnostics.rank=stockApproximateRank;
    const auto expected=path.evaluate(joint.mCoordinates);
    joint.mDiagnostics.positionError=std::hypot(frame.x-expected.x,frame.y-expected.y);
    joint.mDiagnostics.angleError=std::remainder(frame.angle-expected.angle,2*std::acos(-1.0));
}
void prepareApproximateStops() {
    auto& joint=*owner;const auto& path=joint.physicalPath();double lo=stockMinimum,hi=stockMaximum;
    for(size_t i=0;i<path.coordinateCount();++i)if(!path.angularCoordinates()[i] && *path.motions()[i].ratchetStep!=0) {
        const auto& motion=path.motions()[i];const double step=*motion.ratchetStep,phase=*motion.ratchetPhase,q=joint.mCoordinates[i];
        if(step>0)joint.mRatchets[i]=std::max(joint.mRatchets[i],phase+std::floor((q-phase)/step)*step);
        else joint.mRatchets[i]=std::min(joint.mRatchets[i],phase+std::ceil((q-phase)/(-step))*(-step));
        const double stop=stockPhysicalTarget(i,joint.mRatchets[i]);
        if(step*stockResponseScale[i]>0)lo=std::max(lo,stop);else hi=std::min(hi,stop);
    }
    if(lo>hi){const double middle=(lo+hi)/2;lo=hi=middle;}
    auto* constraint=stock.front()->constraint;
    if(cpConstraintIsSlideJoint(constraint)) {auto* slide=reinterpret_cast<cpSlideJoint*>(constraint);slide->min=std::max(0.0,lo);slide->max=std::max(slide->min,hi);}
    else if(cpConstraintIsGrooveJoint(constraint)) {
        const auto attached=cpBodyWorldToLocal(bodyA,cpBodyLocalToWorld(bodyB,stockAnchorB));const double q=cpvdot(cpvsub(attached,stockAnchorA),stockAxis);
        const double span=std::max(10000.0,4*(std::abs(q)+cpvlength(bodyB->v)*joint.mSeconds+1));
        if(!std::isfinite(lo))lo=q-span;if(!std::isfinite(hi))hi=q+span;
        // A latched rail can have zero remaining travel. Give its native groove
        // a negligible length to retain a defined normal and bilateral stop.
        if(hi-lo<1e-9)hi=lo+1e-9;
        auto* groove=reinterpret_cast<cpGrooveJoint*>(constraint);
        groove->grv_a=cpvadd(stockAnchorA,cpvmult(stockAxis,lo));groove->grv_b=cpvadd(stockAnchorA,cpvmult(stockAxis,hi));
    }
}

void prepareStockSectors() {
    const auto& path=owner->physicalPath();
    for(const auto& child:stock)if(child->stopCoordinate!=-1) {
        auto* slide=reinterpret_cast<cpSlideJoint*>(child->constraint);const auto& motion=path.motions()[child->stopCoordinate];
        const auto center=child->reversedStop?stockAnchorB:stockAnchorA,point=child->reversedStop?stockAnchorA:stockAnchorB;
        const auto local=cpBodyWorldToLocal(slide->constraint.a,cpBodyLocalToWorld(slide->constraint.b,point));
        const double radius=cpvdist(local,center),boundary=child->lowerStop?*motion.minimum:*motion.maximum;
        const double q=owner->mCoordinates[child->stopCoordinate];
        const bool nearby=child->lowerStop?q-boundary<std::acos(-1.0):boundary-q<std::acos(-1.0);
        if(radius<1e-8 || !nearby){slide->min=0;slide->max=INFINITY;continue;}
        const auto direction=cpvforangle(child->stopReference+child->stopSign*boundary);
        const auto normal=cpvmult(cpvperp(direction),(child->lowerStop?1.0:-1.0)*(child->stopSign>0?1.0:-1.0));
        // A fixed-radius connector gives an exact angular half-plane on its
        // circle. With extension, a distant center approximates that half-plane
        // while allowing radial travel; its coupling is O(radius / distance).
        const double reach=cpConstraintIsPinJoint(stock.front()->constraint)?radius:std::max(1.0,radius)*10000;
        slide->anchorA=cpvadd(center,cpvmult(normal,reach));slide->anchorB=point;
        slide->min=0;slide->max=std::hypot(reach,radius);
    }
}
