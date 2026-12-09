// Shared native rig control; imported clips are an optional pose source.
bool Sprite::supportsRigPhysics() {
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    return true;
#else
    return false;
#endif
}

Sprite& Sprite::setupRigPhysics(double totalMass, double unitsPerMeter) {
    if(recordOperation("setupRigPhysics", captureAnimationArguments(totalMass, unitsPerMeter))) return *this;
    if (AnimationPipeline::isInsideCallback()) throw std::logic_error("Physical rig changes must occur outside modifiers");
    if (!std::isfinite(totalMass) || totalMass <= 0 || !std::isfinite(unitsPerMeter) || unitsPerMeter <= 0)
        throw std::invalid_argument("Total mass and unitsPerMeter must be finite positive numbers");
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if (mLayer && mLayer->mUseChipmunkPhysics && cpSpaceIsLocked(mLayer->getSpace())) throw std::logic_error("Set up physical rigs outside collision callbacks");
    if (mRigPhysics) {
        if (!mRigPhysics->definition().generated || unitsPerMeter != mRigPhysicsUnitsPerMeter)
            throw std::logic_error("Disable the physical rig before changing its generation configuration");
        const auto& definitions = mRigPhysics->definition().bodies;
        if(mRigPhysicsMembers.size()!=definitions.size() ||
            std::any_of(mRigPhysicsParts.begin(),mRigPhysicsParts.end(),[this](auto* part){return !isRigPhysicsPartAttached(part);}))
            throw std::logic_error("Membership changed; use physics.setMass() or restore the original rig before repeating setup");
        long double originalTotal = 0; for (const auto& body : definitions) originalTotal += body.mass;
        std::vector<double> masses;
        for (const auto& body : definitions) masses.push_back(scaledPhysicalValue(totalMass,body.mass,double(originalTotal)));
        physics->configureAssemblyMasses(masses);
        return *this;
    }
    std::vector<std::string> diagnostics;
    auto definition = generateRigPhysicsDefinition(getAnimationPose(), spriterRootTransform(),
        totalMass, mRigPhysicsRootOverride, unitsPerMeter, diagnostics);
    setupRigPhysics(definition);
    mRigPhysicsUnitsPerMeter = unitsPerMeter;
    mRigPhysicsSetupWarnings = std::move(diagnostics);
    return *this;
#else
    throw std::logic_error("Physical animation is unavailable in this build");
#endif
}

AnimationBoneId Sprite::getRigPhysicsRoot() const {
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if (mRigPhysics) { const auto& def=mRigPhysics->definition();return def.bodies[def.rootBody].bone; }
#endif
    auto rig=getAnimationRig();if (!rig) throw std::logic_error("Enable an animation pose before selecting its physical root");
    return selectRigPhysicsRoot(*rig,mRigPhysicsRootOverride);
}

Sprite& Sprite::setRigPhysicsRoot(const char* name) {
    if(recordOperation("setRigPhysicsRoot", captureAnimationArguments(name))) return *this;
    auto rig=getAnimationRig();
    if (!rig || !name) throw std::invalid_argument("Physical root requires a bone in the enabled rig");
    const auto id=rig->findBone(name);
    if (id==animation_NoBone) throw std::invalid_argument("Unknown physical root bone");
    return setRigPhysicsRoot(id);
}

Sprite& Sprite::setRigPhysicsRoot(AnimationBoneId bone) {
    if(recordOperation("setRigPhysicsRoot", captureAnimationArguments(bone))) return *this;
    if (AnimationPipeline::isInsideCallback()) throw std::logic_error("Physical root changes must occur outside modifiers");
    auto rig=getAnimationRig();
    if (!rig || bone>=rig->getBoneCount()) throw std::invalid_argument("Unknown physical root bone");
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if (mRigPhysics) {
        if ((getSpace() && cpSpaceIsLocked(getSpace()))) throw std::logic_error("Change physical roots outside collision callbacks");
        const auto& def=mRigPhysics->definition();

        auto found=std::find_if(def.bodies.begin(),def.bodies.end(),[bone](const auto& body){return body.bone==bone;});
        if (found==def.bodies.end()) throw std::logic_error("Disable the rig before selecting a previously skipped bone as root");
        const auto index=uint32_t(found-def.bodies.begin());
        if(!mRigPhysics->isBodyAttached(index))throw std::logic_error("A detached component cannot be the physical root");
        mRigPhysics->setRootBody(index);physics->mAssemblyRoot=mRigPhysicsParts[index]->physics.operator->();
    }
#endif
    mRigPhysicsRootOverride=bone;return *this;
}

Sprite& Sprite::clearRigPhysicsRoot() {
    if(recordOperation("clearRigPhysicsRoot", captureAnimationArguments())) return *this;
    auto rig=getAnimationRig();if (!rig) throw std::logic_error("Enable an animation pose before selecting its physical root");
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(mRigPhysics)
        setRigPhysicsRoot(mRigPhysics->definition().bodies[selectRigPhysicsMemberRoot(mRigPhysicsMembers)].bone);
    else
#endif
        setRigPhysicsRoot(selectRigPhysicsRoot(*rig));
    mRigPhysicsRootOverride=animation_NoBone;return *this;
}

bool Sprite::hasRigPhysics() const {
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    return mRigPhysics!=nullptr;
#else
    return false;
#endif
}

#ifdef PDG_USE_CHIPMUNK_PHYSICS
JointAttributes Sprite::mappedRigJointAttributes(RigPhysicsRig& rig,AnimationBoneId child,AnimationBoneId parent,const AnimationPose& desired,const JointAttributes& source)const{
    if(source.nativeConstraint || source.slotA || source.slotB)throw std::invalid_argument("Rig connections require a hinge or fixed mechanical path");
    size_t pivots=0;for(const auto& segment:source.segments){if(segment.kind==joint_Pivot)++pivots;else if(!segment.fixed)throw std::invalid_argument("Rig body mapping cannot attach slide travel");}if(pivots>1)throw std::invalid_argument("Rig body mapping requires one rotational coordinate");
    const auto& definition=rig.definition();auto index=[&](AnimationBoneId bone){auto it=std::find_if(definition.bodies.begin(),definition.bodies.end(),[&](const auto& b){return b.bone==bone;});if(it==definition.bodies.end())throw std::logic_error("Rig joint body was removed");return size_t(it-definition.bodies.begin());};
    const auto a=index(parent),b=index(child);
    const auto frame=[&](size_t i){const auto& body=definition.bodies[i];const auto scales=rig.bodyScales(i);const double beta=std::atan2(scales.second*std::sin(body.offsetRotation),scales.first*std::cos(body.offsetRotation)),c=std::cos(beta),s=std::sin(beta),x=scales.first*body.offsetX,y=scales.second*body.offsetY;return AnimationTransform{-c*x-s*y,s*x-c*y,-beta,scales.first,scales.second};};
    auto frameA=frame(a);const auto frameB=frame(b);std::vector<AnimationBoneId> skipped;
    for(auto bone=desired.getRig()->getBone(child).parent;bone!=parent;bone=desired.getRig()->getBone(bone).parent){if(bone==animation_NoBone)throw std::logic_error("Rig joint does not follow its bone hierarchy");skipped.push_back(bone);}for(auto it=skipped.rbegin();it!=skipped.rend();++it)frameA=AnimationTransform::compose(frameA,desired.getLocalTransform(*it));
    auto mapped=source;const auto transform=[](const AnimationTransform& frame,const Point& p){const auto world=AnimationTransform::compose(frame,{p.x,p.y});return Point(world.x,world.y);};const auto resized=[&](size_t i,const Point& point){const auto factors=rig.geometryFactors(i);const double c=std::cos(definition.bodies[i].offsetRotation),s=std::sin(definition.bodies[i].offsetRotation),along=point.x*c+point.y*s,across=-point.x*s+point.y*c;return Point(along*factors.y*c-across*factors.x*s,along*factors.y*s+across*factors.x*c);};mapped.anchorA=transform(frameA,skipped.empty()?resized(a,*source.anchorA):*source.anchorA);mapped.anchorB=transform(frameB,resized(b,*source.anchorB));
    const double sign=frameA.scaleX*frameA.scaleY<0?-1:1,c=std::cos(frameB.rotation),s=std::sin(frameB.rotation);bool first=true;
    for(auto& segment:mapped.segments){const double x=frameA.scaleX*segment.frame.x,y=frameA.scaleY*segment.frame.y;segment.frame.x=c*x-s*y;segment.frame.y=s*x+c*y;segment.frame.angle=sign*segment.frame.angle+(first?frameA.rotation-frameB.rotation:0);first=false;if(segment.kind==joint_Pivot)segment.axisX*=sign;}
    return mapped;
}
#endif

void Sprite::setupRigPhysics(const RigPhysicsDefinition& definition) {
    if(AnimationPipeline::isInsideCallback())throw std::logic_error("Physical rig changes must occur outside modifiers");
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(!mLayer || !mLayer->mUseChipmunkPhysics || !mAnimationPoseAdapter)throw std::logic_error("Physical animation requires an enabled pose and physics layer");
    if(mRigPhysics)throw std::logic_error("Disable the current physical rig before replacing it");
    if (mAttachmentPart) throw std::logic_error("Detach the mounted Sprite before creating a physical rig");
    {
        long double total = 0;
        for (const auto& body : definition.bodies) {
            total += body.mass;
            const Point start(-body.length/2,0), end(body.length/2,0);
            if (!std::isfinite(start.x) || !std::isfinite(end.x) || (definition.generated && start == end))
                throw std::invalid_argument("Physical capsule endpoints are not representable");
        }
        if (!std::isfinite(double(total)) || total <= 0)
            throw std::invalid_argument("Assembly total mass is not representable");
    }
    int joints=0;if(mBody)cpBodyEachConstraint(mBody,[](cpBody*,cpConstraint*,void* data){++*static_cast<int*>(data);},&joints);
    if(joints || physics.getConstraintCount())throw std::logic_error("Detach Sprite root joints before assigning physical root ownership");
    const auto pose=getAnimationPose();const auto velocity=physics.getVelocity();
    auto rig=std::make_unique<RigPhysicsRig>(mLayer->getSpace(),definition,pose,spriterRootTransform(),velocity.x,velocity.y,physics.getAngularVelocity(),true);
    auto desired=std::make_unique<AnimationPose>(pose);
    std::vector<Part*> parts;
    std::vector<std::unique_ptr<PhysicsBody>> bodies;
    parts.reserve(definition.bodies.size());bodies.reserve(definition.bodies.size());
    for (size_t i=0; i<definition.bodies.size(); ++i) {
        const auto& def=definition.bodies[i];
        auto* part=findPart(pose.getRig()->getBone(def.bone).name);
        if (part && (part->physics != PhysicsBody::NoPhysics || part->collider != Collider::NoCollider || part->getBoneId()!=def.bone ||
            part->mParent || part->mBinding!=rigObject_None || part->mSocket!=animation_NoSocket ||
            (!part->mRigGenerated && (part->mLocation!=Point(def.offsetX,def.offsetY) || part->mFacing!=float(def.offsetRotation))) ||
            part->mScaleX!=1 || part->mScaleY!=1 || part->mFlipX || part->mFlipY))
            throw std::logic_error("Physical rig Part name conflicts with an existing Part: " + pose.getRig()->getBone(def.bone).name);
        parts.push_back(part);
        const double moment=definition.generated ? cpBodyGetMoment(rig->body(i)) : cpMomentForSegment(def.mass,cpv(-def.length/2,0),cpv(def.length/2,0),def.radius);
        auto body=std::make_unique<PhysicsBody>(def.mass,moment);
        const auto state=rig->getBodyState(i);
        body->setMode(def.mode==rigBody_Kinematic?physicsBody_Kinematic:physicsBody_Dynamic);
        body->teleport(Point(state.x,state.y),state.rotation);
        body->setVelocity(state.velocityX,state.velocityY).setAngularVelocity(state.angularVelocity);
        body->setFriction(def.friction).setRestitution(def.elasticity);
        body->attachSolver(rig->createBodySolver(i,[this] { invalidateSpriterPose(); }));
        bodies.push_back(std::move(body));
    }
    {
        if(!definition.generated)for (const auto& joint : definition.joints) {
            const double aSign=definition.generated?1:rig->bodyReflection(joint.parent);
            const double bSign=definition.generated?1:rig->bodyReflection(joint.child);
            auto& link=bodies[joint.parent]->createPivotJoint(*bodies[joint.child],
                Point(joint.parentX,aSign*joint.parentY),Point(joint.childX,bSign*joint.childY));
            link.setMaxForce(joint.maxForce).setCollideBodies(joint.collide);
            if (!definition.generated) bodies[joint.parent]->createRotaryLimit(*bodies[joint.child],
                aSign<0?-joint.maxAngle:joint.minAngle,aSign<0?-joint.minAngle:joint.maxAngle)
                .setMaxForce(joint.maxForce).setCollideBodies(joint.collide);
        }
    }
    std::vector<PhysicsBody*> assembly;
    { assembly.reserve(bodies.size());for (auto& body : bodies) assembly.push_back(body.get()); }
    // Validate and allocate before modifying caller-owned associations.
    std::vector<Joint*> activated;activated.reserve(definition.joints.size());
    std::vector<PartId> created;created.reserve(parts.size());
    std::map<Part*,Part*> members;
    try {
        for (size_t i=0; i<parts.size(); ++i) if (!parts[i]) {
            const auto& def=definition.bodies[i];
            auto* part=createPart(pose.getRig()->getBone(def.bone).name);
            created.push_back(part->getId());parts[i]=part;
            part->bindToBone(def.bone);
            part->setLocation(Point(def.offsetX,def.offsetY));part->setRotation(def.offsetRotation);
        }
        {
            for(auto* part:parts)members.emplace(part,nullptr);
            for(auto* part:parts)for(auto ancestor=pose.getRig()->getBone(part->getBoneId()).parent;ancestor!=animation_NoBone;ancestor=pose.getRig()->getBone(ancestor).parent) {
                auto found=std::find_if(parts.begin(),parts.end(),[ancestor](Part* p){return p->getBoneId()==ancestor;});
                if(found!=parts.end()){members.at(part)=*found;break;}
            }
        }
        if (physics == PhysicsBody::NoPhysics) setupPhysicsBody();
        else if (!mBody) initCpBody();
        for (size_t i=0;i<parts.size();++i) {
            const auto& def=definition.bodies[i];
            auto& shape=parts[i]->setupCollider();
            if(def.length>0)shape.setCapsule(Point(-def.length/2,0),Point(def.length/2,0),def.radius);
            else shape.setCircle(def.radius);
            shape.setGroup(definition.selfCollisions ? 0 : iid).setCategory(def.categories).setCollisionMask(def.mask);
        }
        if(definition.generated)for(const auto& connection:definition.joints){auto* part=parts[connection.child];auto* joint=part->getJoint();if(!joint || !joint->isActive())continue;auto mapping=rigJointMapping(*rig,definition.bodies[connection.child].bone,definition.bodies[connection.parent].bone,pose);joint->attachMappedBodies(*bodies[connection.parent],*bodies[connection.child],std::move(mapping));activated.push_back(joint);}
    } catch (...) {for(auto* joint:activated)joint->detachBodies();for (auto id:created) removePart(id); throw; }
    for (size_t i=0; i<parts.size(); ++i) {
        const auto& definitionBody=definition.bodies[i];
        if(parts[i]->mRigGenerated) {parts[i]->mLocation=Point(definitionBody.offsetX,definitionBody.offsetY);parts[i]->mFacing=definitionBody.offsetRotation;}
        parts[i]->initializeRigPhysicsBody(*bodies[i]);bodies[i].release();
    }
    mRigPhysicsParts=std::move(parts);
    mRigPhysicsMembers=std::move(members);
    rig->owner=this;
    mAnimationSavedBodyType=cpBodyGetType(mBody);mAnimationSavedMass=cpBodyGetMass(mBody);mAnimationSavedMoment=cpBodyGetMoment(mBody);
    if(mCollideShape){mAnimationSavedFilter=cpShapeGetFilter(mCollideShape);cpShapeSetFilter(mCollideShape,CP_SHAPE_FILTER_NONE);}
    physics.setMode(physicsBody_Kinematic);cpBodySetVelocity(mBody,cpvzero);cpBodySetAngularVelocity(mBody,0);
    {
        physics->mAssemblyBodies=std::move(assembly);
        physics->mAssemblyRoot=physics->mAssemblyBodies[definition.rootBody];
        for (auto* body : physics->mAssemblyBodies) body->mAssemblyOwner=physics.operator->();
        collider->syncNative(nullptr);
    }
    mAnimationDesired=std::move(desired);mRigPhysics=std::move(rig);
    std::vector<PhysicsBody*> controlBodies;
    for(auto* part:mRigPhysicsParts)controlBodies.push_back(part->physics.operator->());
    mRigPhysics->attachBodies(controlBodies);
    mRigPhysics->frameChanged(spriterRootTransform());
    for(auto& [id,bone]:mBones)bone->sample(*mAnimationDesired);
    for(size_t i=0;i<mRigPhysicsParts.size();++i) {
        const auto bone=definition.bodies[i].bone;
        mRigPhysicsParts[i]->physics->mCoordinateMode=[this,bone](int mode) {
            if(mode==physicsBody_Static)throw std::invalid_argument("Mapped animation bodies cannot be Static");
            setRigPhysicsMode(mode==physicsBody_Dynamic?rigPhysics_Dynamic:rigPhysics_Kinematic,bone);
        };
    }
#else
    throw std::logic_error("Physical animation is unavailable in this build");
#endif
}

void Sprite::releaseRigPhysics() {
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(!mRigPhysics)return;
    // GC can destroy an unrelated, rigless Sprite during a script modifier.
    // Only an actual physical rig teardown mutates the animation/physics state.
    if(AnimationPipeline::isInsideCallback())throw std::logic_error("Physical rig changes must occur outside modifiers");
    if((getSpace() && cpSpaceIsLocked(getSpace()))){
        // Retain this Sprite until its pending teardown can safely change root type.
        struct Request{Sprite* sprite;};auto* request=new Request{this};addRef();
        cpSpaceAddPostStepCallback(getSpace(),[](cpSpace*,void* key,void*){auto* r=static_cast<Request*>(key);r->sprite->releaseRigPhysics();r->sprite->release();delete r;},request,nullptr);return;
    }
    try{publishRigPhysics();}catch(const std::exception& error){mAnimationRigError=error.what();}
    const auto state=mRigPhysics->getBodyState(mRigPhysics->definition().rootBody);
    const double total=physics.getMass();
    // Returning to different geometry keeps the explicitly configured single
    // body's inertia. Do not pretend its value is a pose-independent rig inertia.
    const double inertia=physics->mInertia;
    physics->mAssemblyRoot=nullptr;physics->mAssemblyBodies.clear();
    for(const auto& member:mRigPhysicsMembers)member.first->physics->mAssemblyOwner=nullptr;
    mRigPhysicsMembers.clear();
    for(auto* part:mParts)if(part->mIKControl)part->mIKControl->mSavedModes.clear();mIKPhysicsClaims.clear();
    mRigPhysics->releaseControls();
    // Borrowed solver references must detach before rig storage is destroyed.
    for (auto* part : mRigPhysicsParts) {
        part->mRigPhysicsBody = false;
        part->physics->mAssemblyOwner=nullptr;
        part->removeCollider();part->removePhysicsBody();
    }
    mRigPhysicsParts.clear();
    for(auto& [id,bone]:mBones)bone->mGeometryRig=nullptr;
    mRigPhysics.reset();mAnimationDesired.reset();
    physics->configureMass(total,inertia);
    physics.setMode(mAnimationSavedBodyType==CP_BODY_TYPE_DYNAMIC?physicsBody_Dynamic:mAnimationSavedBodyType==CP_BODY_TYPE_STATIC?physicsBody_Static:physicsBody_Kinematic);
    physics.setVelocity(state.velocityX,state.velocityY).setAngularVelocity(state.angularVelocity);
    if(mBody){
        cpBodySetVelocity(mBody,cpv(state.velocityX,state.velocityY));cpBodySetAngularVelocity(mBody,state.angularVelocity);
        if(mCollideShape)cpShapeSetFilter(mCollideShape,mAnimationSavedFilter);
    }
    if(mAnimationPoseAdapter)mAnimationPoseAdapter->recover(0);
    invalidateSpriterPose();
#endif
}

#ifdef PDG_USE_CHIPMUNK_PHYSICS
void Sprite::prepareRigPhysics(double elapsed){
    detail::RigProfile::Scope profile(detail::RigProfile::RigPrepare);
    if(!mRigPhysics || !mAnimationPoseAdapter || !mAnimationDesired)return;
    mRigPhysics->prepare(*mAnimationDesired,spriterRootTransform(),double(elapsed)/1000.0);
}
#endif

#ifdef PDG_USE_CHIPMUNK_PHYSICS
void Sprite::publishRigPhysics(){
    detail::RigProfile::Scope profile(detail::RigProfile::Publish);
    if(!mRigPhysics || !mAnimationDesired || !mAnimationPoseAdapter)return;
    const auto root=mRigPhysics->followingRoot(*mAnimationDesired,spriterRootTransform());
    // Passive root transfer moves the Sprite frame to the simulated root. It
    // never moves a dynamic segment to an animation target.
    mLocation.x=root.x;mLocation.y=root.y;
    if(mBody){cpBodySetPosition(mBody,cpv(mLocation.x+mCenterOffset.x,mLocation.y+mCenterOffset.y));cpBodySetVelocity(mBody,cpvzero);cpBodySetAngularVelocity(mBody,0);}
    syncSpriterRoot();
    mRigPhysics->publishedRoot(root);
    mAnimationPoseAdapter->publish(mRigPhysics->publish(*mAnimationDesired,root),root);
    mSpriterPoseDirty=false;mColliderBoundsValid=false;mSpriterCollisionBoxCacheValid=false;updateAttachedSprites();
}
#endif

void Sprite::disableAnimationPose() {
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(mRigPhysics && (getSpace() && cpSpaceIsLocked(getSpace())))
        throw std::logic_error("Disable animation poses outside locked physics callbacks");
#endif
    if (AnimationPipeline::isInsideCallback()) throw std::logic_error("Rig replacement is not allowed inside a modifier");
    detachRigView();
    releaseRigPhysics();
    for(auto* part:mParts)if(part->hasCurrentRig() && part->mConnection)part->mConnection->disconnect();
    clearBoneControls();
    mAnimationPipeline.reset();
    mAnimationIK.clear();mAnimationFABRIK.clear();mAnimationJiggle.clear();
    mAnimationDrawings.clear();
    mAnimationPoseAdapter.reset();
	for (auto* part : mParts) part->unbindFromBone();
	mAnimationRigSchema.reset(); mAnimationRigError.clear();
    mAnimationDebugDraw = animationDebug_None;
    invalidateSpriterPose(); refreshSpriterPose();
}

bool Sprite::isAnimationPoseEnabled() const { return mAnimationPoseAdapter != nullptr; }

std::string Sprite::getAnimationRigError() const { return mAnimationRigError; }

std::shared_ptr<const AnimationRigDefinition> Sprite::getAnimationRig() const {
    return mAnimationPoseAdapter ? mAnimationPoseAdapter->pose().getRig() : nullptr;
}

AnimationPose Sprite::getAnimationPose() const {
    if (mAnimationPipeline && mAnimationPipeline->isEvaluating()) throw std::logic_error("Use the borrowed pose view inside a modifier");
    refreshSpriterPose();
    if (!mAnimationPoseAdapter) throw std::logic_error("Animation pose is not enabled: " + mAnimationRigError);
    return mAnimationPoseAdapter->pose().copy();
}

std::vector<std::string> Sprite::getAnimationBoneNames() const {
    std::vector<std::string> names;
    const auto rig = getAnimationRig();
    if (rig) for (AnimationBoneId id = 0; id < rig->getBoneCount(); ++id) names.push_back(rig->getBone(id).name);
    return names;
}

void Sprite::clearBoneControls(){mOrderedBoneControls.reset();for(auto& [id,bone]:mBones)bone->invalidate();mBones.clear();}

Bone* Sprite::getBone(const char* name){auto rig=getAnimationRig();if(!rig)throw std::logic_error("Enable an animation pose first");return getBone(rig->findBone(name?name:""));}

Bone* Sprite::getBone(AnimationBoneId id){
    auto rig=getAnimationRig();if(!rig)throw std::logic_error("Enable an animation pose first");rig->getBone(id);
    auto& bone=mBones[id];
    if(bone && bone->mRig!=rig){mOrderedBoneControls.reset();bone->invalidate();bone.reset();}
    if(!bone){
        mOrderedBoneControls.reset();
        auto* value=new Bone(this,rig,id);value->addRef();
        bone=std::shared_ptr<Bone>(value,[](Bone* b){b->release();});
        value->sample(getAnimationPose());
    }
    return bone.get();
}

std::shared_ptr<const Sprite::OrderedBoneControls> Sprite::orderedBoneControls(
        const std::shared_ptr<const AnimationRigDefinition>& rig) const {
    if(mOrderedBoneControls && mOrderedBoneControls->rig==rig)return mOrderedBoneControls;
    auto ordered=std::make_shared<OrderedBoneControls>();
    ordered->rig=rig;ordered->bones.reserve(mBones.size());
    for(const auto& [id,bone]:mBones) {
        if(!bone)continue;
        if(bone->mRig!=rig){bone->invalidate();continue;}
        ordered->bones.push_back(bone);
    }
    const auto depth=[&rig](AnimationBoneId id){unsigned n=0;for(auto p=rig->getBone(id).parent;p!=animation_NoBone;p=rig->getBone(p).parent)++n;return n;};
    std::stable_sort(ordered->bones.begin(),ordered->bones.end(),[&](const auto& a,const auto& b){return depth(a->mId)<depth(b->mId);});
    mOrderedBoneControls=std::move(ordered);
    return mOrderedBoneControls;
}

std::vector<std::string> Sprite::getRigObjectNames() const {
    std::vector<std::string> names;
    const auto rig = getAnimationRig();
    if (rig) for (RigObjectId id = 0; id < rig->getRigObjectCount(); ++id) names.push_back(rig->getRigObject(id).name);
    return names;
}

AnimationTransform Sprite::getAnimationBoneTransform(const char* name, int space) const {
    const auto pose = getAnimationPose();
    const auto id = pose.getRig()->findBone(name ? name : "");
    if (space == animationSpace_Local) return pose.getLocalTransform(id);
    if (space == animationSpace_Rig) return pose.getGlobalTransform(id);
    if (space == animationSpace_World) return pose.getWorldTransform(id, spriterRootTransform());
    throw std::invalid_argument("Invalid animation coordinate space");
}

AnimationTransform Sprite::getRigObjectTransform(const char* name, int space) const {
    const auto pose = getAnimationPose();
    const auto id = pose.getRig()->findRigObject(name ? name : "");
    if (space == animationSpace_Local) return pose.getRigObjectLocalTransform(id);
    if (space == animationSpace_Rig) return pose.getRigObjectTransform(id);
    if (space == animationSpace_World) return pose.getWorldRigObjectTransform(id, spriterRootTransform());
    throw std::invalid_argument("Invalid animation coordinate space");
}

void Sprite::setAnimationBoneTransform(const char* name, const AnimationTransform& transform) {
    const auto pose = getAnimationPose();
    const auto id = pose.getRig()->findBone(name ? name : "");
    mAnimationPoseAdapter->setBoneOverride(id, transform, spriterRootTransform());
    invalidateSpriterPose(); refreshSpriterPose();
}

void Sprite::clearAnimationBoneTransforms() {
    if (AnimationPipeline::isInsideCallback()) throw std::logic_error("Use the borrowed pose view inside a modifier");
    if (!mAnimationPoseAdapter) return;
    mAnimationPoseAdapter->clearBoneOverrides();
    invalidateSpriterPose(); refreshSpriterPose();
}

void Sprite::publishSpriterPose(double deltaSeconds,double boneSeconds) const {
    if (!mAnimationPoseAdapter) return;
    try {
        const auto controls=[this,seconds=boneSeconds<0?deltaSeconds:boneSeconds](AnimationPose& pose,bool final){
            detail::RigProfile::Scope profile(detail::RigProfile::NativePose);
            // Hold an immutable snapshot: callbacks may invalidate the cache
            // or replace controls while this pass is still using its Bones.
            const auto ordered=orderedBoneControls(pose.getRig());
            for(const auto& bone:ordered->bones)if(bone->isAttached()) {
                if(!final){bone->sample(pose);if(seconds>0)bone->animate(seconds);}
                if(bone->isAttached())bone->apply(pose,final);
            }
        };
        if(mAnimationPipeline)mAnimationPipeline->mNativeConstraints=[this,controls](AnimationPose& pose,const AnimationModifierContext& context){
            // IK must solve the mounting geometry the physical rig can realize.
            controls(pose,true);
            const_cast<Sprite*>(this)->solveIKControllers(context.simulationDeltaSeconds,&pose,&context.root);
            const_cast<Sprite*>(this)->applyJointJiggle(context.simulationDeltaSeconds,&pose);
            // Post-constraint callbacks observe a mechanically valid desired
            // pose; the final pass also bounds edits made by those callbacks.
            controls(pose,true);
        };
        mAnimationPoseAdapter->evaluate(mIsBlending ? mBlendTargetName : "", mBlendProgress, spriterRootTransform(), mAnimationPipeline.get(), deltaSeconds,controls,boneSeconds<0?deltaSeconds:boneSeconds);
#ifdef PDG_USE_CHIPMUNK_PHYSICS
        if(mRigPhysics && mAnimationDesired)*mAnimationDesired=mAnimationPoseAdapter->pose().copy();
#endif
    }
    catch (const std::exception& error) {
        mAnimationRigError = error.what();
#ifdef PDG_USE_CHIPMUNK_PHYSICS
        if(mRigPhysics)const_cast<Sprite*>(this)->releaseRigPhysics();
#endif
        const_cast<Sprite*>(this)->mAnimationDrawings.clear();
        const_cast<Sprite*>(this)->clearBoneControls();
        const_cast<Sprite*>(this)->detachRigView();
        mAnimationPoseAdapter.reset();
    for (auto* part : mParts) part->unbindFromBone();
        mAnimationPipeline.reset();
    mAnimationIK.clear();mAnimationFABRIK.clear();mAnimationJiggle.clear();
        mAnimationDebugDraw = animationDebug_None;
        // Restore the normal evaluator path after a failed publication.
#ifdef PDG_SPRITER_SUPPORT
        if (mEntityInstance && mIsBlending) mEntityInstance->blend(mBlendProgress, mEntityInstance->getTimeRatio());
        else if(mEntityInstance)mEntityInstance->reprocessCurrentTime();
#endif
    }
}

#include "sprite-animation-control.inc"

#include "sprite-animation-membership.inc"

#ifdef PDG_USE_CHIPMUNK_PHYSICS
std::function<JointAttributes(const JointAttributes&)> Sprite::rigJointMapping(RigPhysicsRig& rig,AnimationBoneId child,AnimationBoneId parent,const AnimationPose& desired){auto* captured=&rig;auto initial=std::make_shared<AnimationPose>(desired.copy());return [this,captured,child,parent,initial](const JointAttributes& source){const auto& pose=mRigPhysics.get()==captured&&mAnimationDesired?*mAnimationDesired:*initial;return mappedRigJointAttributes(*captured,child,parent,pose,source);};}
#endif

AnimationTransform Sprite::spriterRootTransform() const {
    return {mLocation.x, mLocation.y, mFacing, (hasProceduralRig()?(mFlipX?-1:1):mEntityScaleX) * mScaleX, (hasProceduralRig()?(mFlipY?-1:1):mEntityScaleY) * mScaleY, mOpacity};
}

bool Sprite::hasProceduralRig() const {
    return mAnimationPoseAdapter && mAnimationPoseAdapter->isProcedural();
}
Sprite& Sprite::createRig() {
    if(mEntityInstance)throw std::logic_error("Create procedural rigs on a Sprite without an imported entity");
    if(isAnimationPoseEnabled())throw std::logic_error("Remove the existing rig before creating a procedural rig");
    replaceProceduralRig(AnimationRigDefinition::create({}));
    return *this;
}
void Sprite::replaceProceduralRig(std::shared_ptr<const AnimationRigDefinition> rig) {
    if(AnimationPipeline::isInsideCallback())throw std::logic_error("Edit rig topology outside animation callbacks");
    if(hasRigPhysics())throw std::logic_error("Remove rig physics before editing the skeleton");
    if(mAnimationPoseAdapter && !hasProceduralRig())throw std::logic_error("Cannot edit imported rig topology");
    std::vector<std::pair<Part*,std::string>> bindings;
    std::map<std::string,JointAttributes> preservedJoints;
    const auto oldRig=getAnimationRig();
    for(auto* part:mParts)if(part->hasCurrentRig() && part->mBone!=boneId_None){
        const auto& old=oldRig->getBone(part->mBone);bindings.emplace_back(part,old.name);
        const auto next=rig->findBone(old.name);
        if(next!=animation_NoBone && part->mConnection){
            const auto& replacement=rig->getBone(next);
            const auto parentName=[](const auto& r,AnimationBoneId id){return id==animation_NoBone?std::string():r->getBone(id).name;};
            const auto& a=old.reference;const auto& b=replacement.reference;
            if(parentName(oldRig,old.parent)==parentName(rig,replacement.parent) && a.x==b.x && a.y==b.y && a.rotation==b.rotation)
                preservedJoints.emplace(part->getName(),part->mConnection->getAttributes());
        }
    }
    // Construct and validate all definitions before changing the live graph.
    auto adapter=std::make_unique<SpriterPoseAdapter>(rig);
    for(AnimationBoneId i=0;!mRestoringAnimationRig && i<rig->getBoneCount();++i)if(auto* part=findPart(rig->getBone(i).name)) {
        if(part->physics.isPresent() || part->mParent)throw std::logic_error("Bone name conflicts with a physical or parented Part");
    }
    const auto controllers=mIKControllers;
    for(const auto& controller:controllers)controller->dispose();
    for(auto* part:mParts)if(part->hasCurrentRig())part->unbindFromBone();
    clearBoneControls();
    mAnimationPoseAdapter=std::move(adapter);
    mAnimationPipeline=std::make_shared<AnimationPipeline>();
    mAnimationIK.clear();mAnimationFABRIK.clear();mAnimationJiggle.clear();
    mAnimationRigError.clear();
    for(AnimationBoneId i=0;!mRestoringAnimationRig && i<rig->getBoneCount();++i){
        const auto& definition=rig->getBone(i);
        auto* part=findPart(definition.name);if(!part)part=createPart(definition.name);
        part->bindToBone(i);part->mRigGenerated=true;
    }
    if(!mRestoringAnimationRig)for(const auto& [part,name]:bindings){const auto id=rig->findBone(name);if(id!=animation_NoBone)part->bindToBone(id);}
    for(const auto& [name,attributes]:preservedJoints)if(auto* part=findPart(name);part && part->mConnection)part->mConnection->resetAttributes(attributes);
    invalidateSpriterPose();refreshSpriterPose();
}
// Compatibility helpers forward definition editing to the public rig asset.
Bone* Sprite::createBone(const std::string& name,Bone* parent,const AnimationTransform& reference,double length){
    if(!hasProceduralRig())throw std::logic_error("Create a procedural rig first");
    if(parent)animationBoneReference(parent);
    const std::string parentName=parent?parent->getName():std::string();
    getRig().createBone(name,parentName,reference,length);return getBone(name.c_str());
}
void Sprite::setBoneDefinition(const std::string& name,Bone* parent,const AnimationTransform& reference,double length){
    if(!hasProceduralRig())throw std::logic_error("No procedural rig");
    if(parent)animationBoneReference(parent);
    const std::string parentName=parent?parent->getName():std::string();
    getRig().setBoneDefinition(name,parentName,reference,length);
}
void Sprite::removeBone(const std::string& name,bool descendants){
    if(!hasProceduralRig())throw std::logic_error("No procedural rig");
    getRig().removeBone(name,descendants);
}
void Sprite::advanceProceduralRig(double seconds){
    if(!hasProceduralRig())return;
    publishSpriterPose(seconds,seconds);
    mSpriterPoseDirty=false;
    if(!mAnimationRigError.empty())throw std::runtime_error(mAnimationRigError);
}
Sprite* Sprite::createRigAsset() const {
    if(!hasProceduralRig())throw std::logic_error("Only procedural rigs can be exported as native rig assets");
    auto* value=new Sprite();value->addRef();
    std::unique_ptr<Sprite,void(*)(Sprite*)> owned(value,[](Sprite* s){s->release();});
    value->replaceProceduralRig(getAnimationRig());
    for(const auto* source:mParts){
        auto* part=value->findPart(source->getName());if(!part)part=value->createPart(source->getName());
        part->mLocation=source->mLocation;part->mFacing=source->mFacing;
        part->mScaleX=source->mScaleX;part->mScaleY=source->mScaleY;part->mFlipX=source->mFlipX;part->mFlipY=source->mFlipY;
        part->mWidth=source->mWidth;part->mHeight=source->mHeight;part->mCenterOffset=source->mCenterOffset;
        if(source->mDrawing)part->setDrawing(*source->mDrawing);
        if(source->hasCurrentRig() && !source->mRigGenerated)part->bindToBone(source->getBoneId());
    }
    for(const auto* source:mParts){auto* part=value->findPart(source->getName());
        if(source->mParent)part->setParentPart(value->findPart(source->mParent->getName()));
        if(source->mConnection && part->mConnection)part->mConnection->resetAttributes(source->mConnection->getAttributes());
    }
    value->invalidateSpriterPose();value->refreshSpriterPose();
    return owned.release();
}
#ifndef PDG_SPRITER_SUPPORT
void Sprite::invalidateSpriterPose() const {mSpriterPoseDirty=true;}
void Sprite::syncSpriterRoot()const{}
void Sprite::updateAttachedSprites()const{}
void Sprite::refreshSpriterPose()const{
    if(mSpriterPoseDirty && mAnimationPoseAdapter && !(mAnimationPipeline && mAnimationPipeline->isEvaluating())){
        publishSpriterPose();mSpriterPoseDirty=false;
    }
}
#endif

bool Sprite::isAnimationTransitioning() const {return mAnimationPoseAdapter && mAnimationPoseAdapter->isTransitioning();}

double Sprite::getAnimationTransitionProgress() const {return mAnimationPoseAdapter?mAnimationPoseAdapter->transitionProgress():0;}

AnimationModifierId Sprite::addAnimationModifier(AnimationPipeline::Modifier callback, int stage, int order) {
    if (!mAnimationPoseAdapter || !mAnimationPipeline) throw std::logic_error("Enable animation pose before registering modifiers");
    const auto id = mAnimationPipeline->addModifier(std::move(callback), stage, order);
    invalidateSpriterPose(); return id;
}

void Sprite::removeAnimationModifier(AnimationModifierId id) {
    if (mAnimationPipeline) {
        if(auto ik=mAnimationIK.find(id);ik!=mAnimationIK.end()&&ik->second->jiggle) {
            for(auto j=mAnimationJiggle.begin();j!=mAnimationJiggle.end();)if(j->second==ik->second->jiggle){mAnimationPipeline->removeModifier(j->first);j=mAnimationJiggle.erase(j);}else ++j;
        }
        if(auto j=mAnimationJiggle.find(id);j!=mAnimationJiggle.end()&&j->second->config.mode==jiggleMode_IKTarget) {auto ik=mAnimationIK.find(j->second->config.ik);if(ik!=mAnimationIK.end())ik->second->jiggle.reset();}
        mAnimationIK.erase(id);mAnimationFABRIK.erase(id);mAnimationJiggle.erase(id);mAnimationPipeline->removeModifier(id); invalidateSpriterPose(); }
}

void Sprite::clearAnimationModifiers() {
    mAnimationIK.clear();mAnimationFABRIK.clear();mAnimationJiggle.clear();
    if (mAnimationPipeline) { mAnimationPipeline->clearModifiers();mAnimationIK.clear();mAnimationFABRIK.clear();mAnimationJiggle.clear(); invalidateSpriterPose(); }
}

std::string Sprite::getAnimationModifierError(AnimationModifierId id) const {
    if (!mAnimationPipeline) throw std::logic_error("Animation pose is disabled");
    return mAnimationPipeline->getModifierError(id);
}

void Sprite::setAnimationSource(int source) {
    if (!mAnimationPipeline) throw std::logic_error("Enable animation pose before selecting a source");
    mAnimationPipeline->setSource(source); invalidateSpriterPose();
}

int Sprite::getAnimationSource() const { return mAnimationPipeline ? mAnimationPipeline->getSource() : animationSource_Clip; }

bool Sprite::isAnimationDrawingSupported() const {
#ifdef PDG_NO_GUI
    return false;
#else
    return true;
#endif
}

void Sprite::setAnimationDebugDraw(int flags) {
    if (flags < animationDebug_None || flags > animationDebug_All)
        throw std::invalid_argument("Unknown animationDebug flag bits");
    if (flags && (!isAnimationDrawingSupported() || !mAnimationPoseAdapter))
        throw std::logic_error("Animation debug drawing requires GUI support and an enabled pose");
    mAnimationDebugDraw = flags;
}

int Sprite::getAnimationDebugDraw() const { return mAnimationDebugDraw; }

void Sprite::drawAnimationDebug() const {
#ifndef PDG_NO_GUI
    if (!mAnimationDebugDraw || !mAnimationPoseAdapter || !mLayer) return;
    Port* port = mLayer->getSpritePort();
    if (!port) return;
    Port::ScreenDrawingScope screenDrawing(*port);
    const auto& pose = mAnimationPoseAdapter->pose();
    const auto& rig = pose.getRig();
    const auto root = spriterRootTransform();
    const auto point = [&](const AnimationTransform& transform) {
        return mLayer->layerToPort(Point(transform.x, transform.y));
    };
    const auto attributes = [](const Color& color, double alpha) {
        return Attributes().lineColor(color).lineThickness(1).lineOpacity(alpha)
            .lineStyle(lineStyle_Solid).fillOpacity(0);
    };
    const auto cross = [&](const Point& center, const Attributes& style) {
        // Markers and line width are explicitly in port pixels.
        port->drawLine(Point(center.x - 3, center.y), Point(center.x + 3, center.y), style);
        port->drawLine(Point(center.x, center.y - 3), Point(center.x, center.y + 3), style);
    };
    if (mAnimationDebugDraw & animationDebug_Bones) {
#ifdef PDG_USE_CHIPMUNK_PHYSICS
        std::vector<PhysicsBody*> boneBodies(rig->getBoneCount(), nullptr);
        for (auto* part : mRigPhysicsParts)
            boneBodies[part->getBoneId()] = part->physics.operator->();
        const auto connectedToParent = [&](AnimationBoneId id) {
            auto* body = boneBodies[id];
            if (!body) return true;
            auto parent = rig->getBone(id).parent;
            // Generated rigs skip helper bones that have no physical length.
            while (parent != animation_NoBone && !boneBodies[parent])
                parent = rig->getBone(parent).parent;
            if (parent == animation_NoBone) return true;
            for(auto* part:mRigPhysicsParts)if(part->getBoneId()==id) {
                const auto* joint=part->getJoint();
                if(joint && joint->isActive() && &joint->getBodyA()!=&PhysicsBody::NoPhysics &&
                    ((&joint->getBodyA()==boneBodies[parent] && &joint->getBodyB()==body) ||
                     (&joint->getBodyB()==boneBodies[parent] && &joint->getBodyA()==body)))return true;
            }
            for (uint32_t i = 0; i < body->getConstraintCount(); ++i) {
                const auto& joint = body->getConstraint(i);
                // Angular-only constraints do not hold the bones together.
                if (!joint.isActive() || joint.getType() < constraint_Pin ||
                    joint.getType() > constraint_Spring) continue;
                if (&joint.getBodyA() == boneBodies[parent] ||
                    &joint.getBodyB() == boneBodies[parent]) return true;
            }
            return false;
        };
#endif
        for (AnimationBoneId id = 0; id < rig->getBoneCount(); ++id) {
            const auto& bone = rig->getBone(id);
            const auto world = pose.getWorldTransform(id, root);
            const auto style = attributes(Color(0.1f, 1.0f, 0.2f), world.alpha);
            const auto origin = point(world);
            if (bone.parent != animation_NoBone
#ifdef PDG_USE_CHIPMUNK_PHYSICS
                && connectedToParent(id)
#endif
            )
                port->drawLine(point(pose.getWorldTransform(bone.parent, root)), origin, style);
            cross(origin, style);
            if(const auto control=mBones.find(id);control!=mBones.end()) {
                // An end-on dial projects an axial rotation into the debug view.
                const auto& handle=*control->second;
                const double twist=handle.getTwist();
                const auto dial=attributes(handle.isTwistBroken()?Color(1.0f,0.2f,0.1f):Color(0.2f,0.7f,1.0f),world.alpha);
                if(handle.hasTwistChain() || handle.hasTwistLimits() || handle.isTwistBroken() || twist!=0)
                    port->drawLine(origin,Point(origin.x+7*std::cos(twist),origin.y+7*std::sin(twist)),dial);
            }
            if (bone.length > 0) {
                AnimationTransform tip; tip.x = bone.length;
                port->drawLine(origin, point(AnimationTransform::compose(world, tip)), style);
            }
        }
    }
    if (mAnimationDebugDraw & animationDebug_Sockets) {
        for (AnimationSocketId id = 0; id < rig->getSocketCount(); ++id) {
            const auto world = pose.getWorldSocketTransform(id, root);
            const auto style = attributes(Color(0.2f, 0.6f, 1.0f), world.alpha);
            const auto origin = point(world);
            cross(origin, style);
            AnimationTransform tip; tip.x = 8;
            port->drawLine(origin, point(AnimationTransform::compose(world, tip)), style);
        }
    }
#ifdef PDG_SPRITER_SUPPORT
    if (mAnimationDebugDraw & animationDebug_Boxes) {
        for (RigObjectId id = 0; id < rig->getRigObjectCount(); ++id) {
            const auto& binding = rig->getRigObject(id);
            if (binding.kind != rigObject_Box || !isSpriterCollisionActive(binding.name.c_str())) continue;
            const auto world = pose.getWorldRigObjectTransform(id, root);
            port->drawQuad(mLayer->layerToPort(getSpriterCollisionBox(binding.name.c_str()).getQuad()),
                attributes(Color(1.0f, 0.5f, 0.1f), world.alpha));
        }
    }
#endif
#endif
}

AnimationDrawableId Sprite::addAnimationDrawable(const AnimationDrawableOptions& options, const Drawing& drawing) {
    auto retained = drawing.share();
    const auto id=addAnimationDrawable(options, [retained](AnimationDrawingContext) { return retained; });
    mAnimationDrawings.find(id)->constantDrawing=retained;
    return id;
}

AnimationDrawableId Sprite::addAnimationDrawable(const AnimationDrawableOptions& options,AnimationDrawings::Callback callback){
    auto rig=getAnimationRig();if(!rig)throw std::logic_error("Enable animation pose before registering drawing callbacks");
    return mAnimationDrawings.add(options,std::move(callback),*rig);
}

void Sprite::removeAnimationDrawable(AnimationDrawableId id){mAnimationDrawings.remove(id);}

void Sprite::clearAnimationDrawables(){mAnimationDrawings.clear();}

void Sprite::setAnimationDrawableEnabled(AnimationDrawableId id,bool enabled){mAnimationDrawings.setEnabled(id,enabled);}

std::string Sprite::getAnimationDrawableError(AnimationDrawableId id)const{return mAnimationDrawings.error(id);}

AnimationDrawBounds Sprite::getAnimationDrawBounds()const{
    const auto pose = getAnimationPose();
    AnimationDrawBounds bounds;
#ifndef PDG_NO_GUI
    const auto root = spriterRootTransform();
    bool havePoint=false;bounds.uncullable=mAnimationDebugDraw!=animationDebug_None;
    auto include=[&](const Point& p){if(!havePoint){bounds.left=bounds.right=p.x;bounds.top=bounds.bottom=p.y;havePoint=true;}else{bounds.left=std::min(bounds.left,double(p.x));bounds.right=std::max(bounds.right,double(p.x));bounds.top=std::min(bounds.top,double(p.y));bounds.bottom=std::max(bounds.bottom,double(p.y));}};
    auto quadFor=[&](const AnimationTransform& t,const AnimationDrawBounds& b){Quad q(Rect(b.left,b.top,b.right,b.bottom));for(auto& p:q.points){const double x=p.x*t.scaleX,y=p.y*t.scaleY,c=std::cos(t.rotation),s=std::sin(t.rotation);p=Point(t.x+c*x-s*y,t.y+s*x+c*y);}return q;};
#ifdef PDG_SPRITER_SUPPORT
    for(RigObjectId id=0;id<pose.getRig()->getRigObjectCount();++id){const auto& binding=pose.getRig()->getRigObject(id);if(binding.kind!=rigObject_Image)continue;
        auto* object=mEntityInstance->objectIfExistsOnCurrentFrame(binding.name);auto* image=object?dynamic_cast<PDGImageFile*>(object->getImage()):nullptr;
        if(!image||!image->getPDGImage()){bounds.uncullable=true;continue;}
        const auto imageBounds=image->getPDGImage()->getImageBounds();const auto pivot=object->getPivot();
        const auto q=quadFor(pose.getWorldRigObjectTransform(id,root),{-pivot.x*imageBounds.width(),-pivot.y*imageBounds.height(),(1-pivot.x)*imageBounds.width(),(1-pivot.y)*imageBounds.height(),false});
        for(const auto& point:q.points)include(point);
    }
#endif
    for(const auto& option:mAnimationDrawings.options()){
        bounds.uncullable=bounds.uncullable||option.bounds.uncullable;
        const auto q=quadFor(pose.getWorldTransform(option.bone,root),option.bounds);for(const auto& point:q.points)include(point);
    }
    if(!havePoint)bounds.uncullable=true;
#endif
    return bounds;
}

void Sprite::drawAnimationArt(){
#ifndef PDG_NO_GUI
    if(!mLayer || !mLayer->getSpritePort() || !mAnimationPoseAdapter)return;
    if(mAnimationDrawings.empty()){
#ifdef PDG_SPRITER_SUPPORT
        if(mEntityInstance)mEntityInstance->render();
#endif
        return;
    }
    auto* port=mLayer->getSpritePort(); Port::ScreenDrawingScope screenDrawing(*port); const auto pose=mAnimationPoseAdapter->pose().copy();const auto root=spriterRootTransform();
    mAnimationDrawings.beginFrame();
    struct EndFrame{AnimationDrawings& drawings;~EndFrame(){drawings.endFrame();}} frame{mAnimationDrawings};
    auto render=[&](int placement,const std::string& slot){
        const auto commands=mAnimationDrawings.collect(placement,slot,pose,root);
        for(const auto& command:commands){if(!mAnimationDrawings.isEnabled(command.drawable))continue;
            try{
                auto point=[&](double x,double y){const auto& t=command.world;const double c=std::cos(t.rotation),s=std::sin(t.rotation);return mLayer->layerToPort(Point(t.x+x*t.scaleX*c-y*t.scaleY*s,t.y+x*t.scaleX*s+y*t.scaleY*c));};
                const auto origin=point(0,0), x=point(1,0), y=point(0,1);
                glm::mat3 matrix(1);
                matrix[0]=glm::vec3(x.x-origin.x,x.y-origin.y,0);
                matrix[1]=glm::vec3(y.x-origin.x,y.y-origin.y,0);
                matrix[2]=glm::vec3(origin.x,origin.y,1);
                Attributes attributes;
                attributes.setTransform(matrix).lineOpacity(command.world.alpha).fillOpacity(command.world.alpha);
                command.drawing->drawTransformed(port,attributes,command.strokeSpace==animationStroke_Local);
            }catch(const std::exception& error){mAnimationDrawings.fail(command.drawable,error.what());}
            catch(...){mAnimationDrawings.fail(command.drawable,"Animation drawing failed");}
        }
    };
    render(animationDraw_BeforeAll,"");
#ifdef PDG_SPRITER_SUPPORT
    auto* order=mEntityInstance?mEntityInstance->getZOrder():nullptr;if(order)for(auto* object:*order){
        std::string slot;
        for(RigObjectId id=0;id<pose.getRig()->getRigObjectCount();++id){const auto& b=pose.getRig()->getRigObject(id);if(b.kind==rigObject_Image&&mEntityInstance->getObjectInstance(b.name)==object){slot=b.name;break;}}
        if(!slot.empty())render(animationDraw_BeforeSlot,slot);
        if(!slot.empty())render(animationDraw_ReplaceSlot,slot);
        bool replaced=false;for(const auto& option:mAnimationDrawings.options())if(option.placement==animationDraw_ReplaceSlot&&option.slot==slot)replaced=true;
        if(!replaced)object->render();
        if(!slot.empty())render(animationDraw_AfterSlot,slot);
    }
#endif
    render(animationDraw_AfterAll,"");
#endif
}

#include "animationrig.inc"
