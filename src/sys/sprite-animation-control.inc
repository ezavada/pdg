// Included inside namespace pdg, with Spriter support enabled.
AnimationBoneId Sprite::rigPhysicsBone(const char* name) const {
    const auto rig=getAnimationRig();
    if(!rig || !name)throw std::invalid_argument("Expected an animation bone name");
    const auto bone=rig->findBone(name);
    if(bone==animation_NoBone)throw std::invalid_argument("Unknown animation bone");
    return bone;
}
#ifdef PDG_USE_CHIPMUNK_PHYSICS
RigPhysicsRig& Sprite::rigPhysicsControl() const {
    if(!mRigPhysics)throw std::logic_error("Sprite has no physical animation rig");
    return *mRigPhysics;
}
#endif
Sprite& Sprite::changeRigPhysicsMode(int mode,std::optional<AnimationBoneId> bone,bool descendants,
                                           double seconds,int direction,bool disabling) {
    if(AnimationPipeline::isInsideCallback())throw std::logic_error("Change physical control outside modifiers");
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    auto& rig=rigPhysicsControl();
    const auto selection=rig.select(bone,descendants);
    for(auto index:selection){auto* part=mRigPhysicsParts.at(index);auto claim=mIKPhysicsClaims.find(part->getId());if(claim!=mIKPhysicsClaims.end() && claim->second!=mIKPhysicsEditing)throw std::logic_error("Release the Part's IK physics control before changing rig control");}
    RigPhysicsRecovery request;request.bone=bone.value_or(animation_NoBone);
    request.includeDescendants=descendants;request.disabled=disabling;
    rig.setMode(mode,selection,seconds,direction,*mAnimationDesired,spriterRootTransform(),request);
    invalidateSpriterPose();
#else
    throw std::logic_error("Physical animation is unavailable in this build");
#endif
    return *this;
}
Sprite& Sprite::setRigPhysicsMode(int mode,double seconds,int direction) {
    if(recordOperation("setRigPhysicsMode", captureAnimationArguments(mode, seconds, direction))) return *this;
    return changeRigPhysicsMode(mode,{},false,seconds,direction);
}
Sprite& Sprite::setRigPhysicsMode(int mode,AnimationBoneId bone,bool descendants,double seconds,int direction) {
    if(recordOperation("setRigPhysicsMode", captureAnimationArguments(mode, bone, descendants, seconds, direction))) return *this;
    return changeRigPhysicsMode(mode,bone,descendants,seconds,direction);
}
Sprite& Sprite::setRigPhysicsMode(int mode,const char* bone,bool descendants,double seconds,int direction) {
    if(recordOperation("setRigPhysicsMode", captureAnimationArguments(mode, bone, descendants, seconds, direction))) return *this;
    return setRigPhysicsMode(mode,rigPhysicsBone(bone),descendants,seconds,direction);
}
int Sprite::getRigPhysicsMode() const {
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    auto& rig=rigPhysicsControl();return rig.getMode(rig.select({},false));
#else
    throw std::logic_error("Physical animation is unavailable in this build");
#endif
}
int Sprite::getRigPhysicsMode(AnimationBoneId bone,bool descendants) const {
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    auto& rig=rigPhysicsControl();return rig.getMode(rig.select(bone,descendants));
#else
    throw std::logic_error("Physical animation is unavailable in this build");
#endif
}
int Sprite::getRigPhysicsMode(const char* bone,bool descendants) const { return getRigPhysicsMode(rigPhysicsBone(bone),descendants); }
Sprite& Sprite::setRigPhysicsDriveSettings(const RigPhysicsDriveSettings& settings) {
    if(recordOperation("setRigPhysicsDriveSettings", captureAnimationArguments(settings))) return *this;
    if(AnimationPipeline::isInsideCallback())throw std::logic_error("Change physical control outside modifiers");
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    auto& rig=rigPhysicsControl();rig.setDriveSettings(settings,rig.select({},false));
#else
    throw std::logic_error("Physical animation is unavailable in this build");
#endif
    return *this;
}
Sprite& Sprite::setRigPhysicsDriveSettings(const RigPhysicsDriveSettings& settings,AnimationBoneId bone,bool descendants) {
    if(recordOperation("setRigPhysicsDriveSettings", captureAnimationArguments(settings, bone, descendants))) return *this;
    if(AnimationPipeline::isInsideCallback())throw std::logic_error("Change physical control outside modifiers");
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    auto& rig=rigPhysicsControl();rig.setDriveSettings(settings,rig.select(bone,descendants));
#else
    throw std::logic_error("Physical animation is unavailable in this build");
#endif
    return *this;
}
Sprite& Sprite::setRigPhysicsDriveSettings(const RigPhysicsDriveSettings& settings,const char* bone,bool descendants) {
    if(recordOperation("setRigPhysicsDriveSettings", captureAnimationArguments(settings, bone, descendants))) return *this;
    return setRigPhysicsDriveSettings(settings,rigPhysicsBone(bone),descendants);
}
std::optional<RigPhysicsDriveSettings> Sprite::getRigPhysicsDriveSettings(AnimationBoneId bone) const {
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    auto& rig=rigPhysicsControl();return rig.getDriveSettings(rig.select(bone,false).front());
#else
    throw std::logic_error("Physical animation is unavailable in this build");
#endif
}
std::optional<RigPhysicsDriveSettings> Sprite::getRigPhysicsDriveSettings(const char* bone) const {return getRigPhysicsDriveSettings(rigPhysicsBone(bone));}
void Sprite::removeRigPhysics(double seconds,int direction) {
    if(!std::isfinite(seconds)||seconds<0||direction<rotationDirection_AsSpecified||direction>rotationDirection_CounterClockwise)
        throw std::invalid_argument("Invalid recovery duration or direction");
    if(AnimationPipeline::isInsideCallback())throw std::logic_error("Change physical control outside modifiers");
    if(!hasRigPhysics())return;
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(seconds==0) {
        if((getSpace() && cpSpaceIsLocked(getSpace())))throw std::logic_error("Change physical control outside physics callbacks");
        for(auto* part:mRigPhysicsParts) {
            const auto& body=static_cast<PhysicsBody&>(part->physics);
            if((body.mDriveController && body.mDriveController!=mRigPhysics.get()) || (!body.mDriveController && body.mDrive.enabled))
                throw std::logic_error("Explicitly release manual or Part IK drives before disabling animation physics");
        }
        RigPhysicsRecovery request;request.disabled=true;request.bodies=mRigPhysics->select({},false);
        releaseRigPhysics();notifyRigPhysicsRecovery(request);return;
    }
#endif
    changeRigPhysicsMode(rigPhysics_Kinematic,{},false,seconds,direction,true);
}
void Sprite::notifyRigPhysicsRecovery(const RigPhysicsRecovery& recovery) {
    SpriteRigPhysicsRecoveryInfo info{};
    info.action=action_RigPhysicsRecoveryComplete;info.actingSprite=this;info.inLayer=mLayer;info.id=gNextSpriteEventId++;
    info.bone=recovery.bone;info.wholeRig=recovery.bone==animation_NoBone;info.includeDescendants=recovery.includeDescendants;
    info.mode=recovery.mode;info.bodyCount=recovery.bodies.size();info.disabled=recovery.disabled;
    const bool retained=refs>0;if(retained)addRef();
    struct Release{Sprite* sprite;~Release(){if(sprite)sprite->release();}} release{retained?this:nullptr};
    postEvent(eventType_SpriteAnimate,&info);
}
#ifdef PDG_USE_CHIPMUNK_PHYSICS
void Sprite::finishRigPhysics() {
    if(!mRigPhysics||!mAnimationDesired)return;
    const auto completed=mRigPhysics->finishStep(*mAnimationDesired,spriterRootTransform());
    for(const auto& recovery:completed)if(recovery.disabled){releaseRigPhysics();break;}
    for(const auto& recovery:completed)notifyRigPhysicsRecovery(recovery);
}
#endif

Sprite& Sprite::setRigPhysicsRootMode(int mode){
    if(recordOperation("setRigPhysicsRootMode",captureAnimationArguments(mode)))return *this;
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    rigPhysicsControl().setRootMode(mode);invalidateSpriterPose();return *this;
#else
    throw std::logic_error("Physical animation is unavailable in this build");
#endif
}
int Sprite::getRigPhysicsRootMode()const{
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    return rigPhysicsControl().definition().rootMode;
#else
    throw std::logic_error("Physical animation is unavailable in this build");
#endif
}

AnimationBoneId Sprite::animationBoneReference(Bone* bone) const {
    if(!bone || !bone->isAttached() || bone->getSprite()!=this)throw std::invalid_argument("Bone must belong to this Sprite's current rig");
    return bone->getId();
}
AnimationBoneId Sprite::animationBoneReference(Part* part) const {
    if(!part || part->getSprite()!=this || part->getBoneId()==boneId_None)throw std::invalid_argument("Part must be bound to a bone in this Sprite's current rig");
    return part->getBoneId();
}
Sprite& Sprite::setRigPhysicsRoot(Bone* bone) { return setRigPhysicsRoot(animationBoneReference(bone)); }
Sprite& Sprite::setRigPhysicsRoot(Part* bone) { return setRigPhysicsRoot(animationBoneReference(bone)); }
Sprite& Sprite::setRigPhysicsMode(int mode, Bone* bone, bool includeDescendants, double recoveryTime, int direction) { return setRigPhysicsMode(mode, animationBoneReference(bone), includeDescendants, recoveryTime, direction); }
Sprite& Sprite::setRigPhysicsMode(int mode, Part* bone, bool includeDescendants, double recoveryTime, int direction) { return setRigPhysicsMode(mode, animationBoneReference(bone), includeDescendants, recoveryTime, direction); }
int Sprite::getRigPhysicsMode(Bone* bone, bool includeDescendants) const { return getRigPhysicsMode(animationBoneReference(bone), includeDescendants); }
int Sprite::getRigPhysicsMode(Part* bone, bool includeDescendants) const { return getRigPhysicsMode(animationBoneReference(bone), includeDescendants); }
Sprite& Sprite::setRigPhysicsDriveSettings(const RigPhysicsDriveSettings& settings, Bone* bone, bool includeDescendants) { return setRigPhysicsDriveSettings(settings, animationBoneReference(bone), includeDescendants); }
Sprite& Sprite::setRigPhysicsDriveSettings(const RigPhysicsDriveSettings& settings, Part* bone, bool includeDescendants) { return setRigPhysicsDriveSettings(settings, animationBoneReference(bone), includeDescendants); }
std::optional<RigPhysicsDriveSettings> Sprite::getRigPhysicsDriveSettings(Bone* bone) const { return getRigPhysicsDriveSettings(animationBoneReference(bone)); }
std::optional<RigPhysicsDriveSettings> Sprite::getRigPhysicsDriveSettings(Part* bone) const { return getRigPhysicsDriveSettings(animationBoneReference(bone)); }
Bone* Sprite::getBone(Bone* bone) { return getBone(animationBoneReference(bone)); }
Bone* Sprite::getBone(Part* bone) { return getBone(animationBoneReference(bone)); }
AnimationTransform Sprite::getAnimationBoneTransform(Bone* bone, int space) const { return getAnimationBoneTransform(getAnimationRig()->getBone(animationBoneReference(bone)).name.c_str(), space); }
AnimationTransform Sprite::getAnimationBoneTransform(Part* bone, int space) const { return getAnimationBoneTransform(getAnimationRig()->getBone(animationBoneReference(bone)).name.c_str(), space); }
void Sprite::setAnimationBoneTransform(Bone* bone, const AnimationTransform& transform) { setAnimationBoneTransform(getAnimationRig()->getBone(animationBoneReference(bone)).name.c_str(), transform); }
void Sprite::setAnimationBoneTransform(Part* bone, const AnimationTransform& transform) { setAnimationBoneTransform(getAnimationRig()->getBone(animationBoneReference(bone)).name.c_str(), transform); }
IKController* Sprite::createIK(const std::vector<Bone*>& chain,IKSolver solver,const IKOptions& options){
    std::vector<Part*> parts;parts.reserve(chain.size());
    for(auto* bone:chain)parts.push_back(findPart(getAnimationRig()->getBone(animationBoneReference(bone)).name));
    return createIK(parts,std::move(solver),options);
}
