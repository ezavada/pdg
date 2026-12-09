#include "rig-profile.h"
#include "pdg/sys/bone.h"
#include "pdg/sys/sprite.h"
#include "pdg/sys/animationcontroller.h"
#include "spriter/pdg_spriter_pose.h"
#include <algorithm>
#include <numbers>
namespace pdg {
SpriterPoseAdapter::SpriterPoseAdapter(std::shared_ptr<const AnimationRigDefinition> rig)
    : mBase(rig), mFinal(rig) {}
Bone::Bone(Sprite* owner,std::shared_ptr<const AnimationRigDefinition> rig,AnimationBoneId id)
    :mOwner(owner),mRig(std::move(rig)),mId(id),mSample(mRig->getBone(id).reference) {
    mModes.fill(-1);
    mReferenceHeight=mRig->getBone(id).length;
    if(mReferenceHeight<=0) for(AnimationBoneId child=0;child<mRig->getBoneCount();++child)
        if(mRig->getBone(child).parent==id) mReferenceHeight=std::max(mReferenceHeight,std::hypot(mRig->getBone(child).reference.x,mRig->getBone(child).reference.y));
    mReferenceHeight=std::max(1.0,mReferenceHeight);mReferenceWidth=std::max(1.0,mReferenceHeight*.2);
    mWidth=mReferenceWidth;mHeight=mReferenceHeight;
    mCenterOffset=Offset(mSample.x,mSample.y);
    mLocation=Point(mSample.x,mSample.y);mFacing=mSample.rotation;mScaleX=mSample.scaleX;mScaleY=mSample.scaleY;
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    INIT_SCRIPT_OBJECT(mBoneScriptObj);
#endif
}
Joint* Bone::getJoint() const {
    validateScriptRead();auto* part=mOwner->findPart(getName());return part?part->getJoint():nullptr;
}
std::vector<Bone*> Bone::getChildren() const {
    validateScriptRead();std::vector<Bone*> out;
    for(AnimationBoneId id=0;id<mRig->getBoneCount();++id)if(mRig->getBone(id).parent==mId)out.push_back(mOwner->getBone(id));
    return out;
}
uint32 Bone::getSerializedSize(ISerializer*) const {throw std::logic_error("Bone controls are runtime handles and cannot be serialized");}
void Bone::serialize(ISerializer*) const {throw std::logic_error("Bone controls are runtime handles and cannot be serialized");}
void Bone::deserialize(IDeserializer*) {throw std::logic_error("Bone controls are runtime handles and cannot be deserialized");}
Bone::~Bone(){if(mLimit)mLimit->release();if(mJointLimit)mJointLimit->release();}
void Bone::synchronizeJointAttributes()const{
    if(!mOwner)return;auto* part=mOwner->findPart(mRig->getBone(mId).name);auto* joint=part?part->getJoint():nullptr;if(!joint)return;
    const BoneJointAttributes config(joint->getAttributes());auto* self=const_cast<Bone*>(this);
    self->mHasTwistLimits=config.getTwistLimitsEnabled().value_or(false);self->mTwistMinimum=config.getMinimumTwist().value_or(0);self->mTwistMaximum=config.getMaximumTwist().value_or(0);
    self->mTwistAssigned=config.getTwistChainEnabled().value_or(false)&&joint->isActive();self->mTwistWeight=config.getTwistWeight().value_or(1);self->mTwistStiffness=config.getTwistStiffness().value_or(1);self->mTwistBreakTorque=config.getTwistBreakTorque().value_or(0);
}
void Bone::validateScriptRead() const {AnimatedBase::validateScriptRead();if(!mOwner)throw std::logic_error("Bone belongs to an inactive rig");synchronizeJointAttributes();}
void Bone::validateTransformEdit() const {validateScriptRead();if(AnimationPipeline::isInsideCallback())throw std::logic_error("Edit Bone controls outside pose callbacks");}
void Bone::validateSampledRequest(std::initializer_list<ScriptValue> values,double seconds,EasingFunc easing,uint8 mode) const {
    validateTransformEdit();
    if(!std::isfinite(seconds)||seconds<0||!easing)throw std::invalid_argument("Bone durations must be finite nonnegative seconds with valid easing");
    for(const auto& value:values){
        if(!std::isfinite(value.target))throw std::invalid_argument("Bone targets must be finite");
#ifdef PDG_USE_CHIPMUNK_PHYSICS
        if(mOwner->mRigPhysics && (value.field==5 || value.field==6)) {
            const double base=value.field==5?mSample.scaleX:mSample.scaleY;
            const double target=mode==animationMode_Assign?value.target:mode==animationMode_Add?base+value.target:base*value.target;
            if(std::abs(target-base)>1e-7)throw std::logic_error("Disable animation physics before scaling a bone; use resize for its physical dimensions");
        }
#endif
        if(value.field==3 || value.field==4){const auto size=getSize();const double current=value.field==3?size.x:size.y;
            const double target=mode==animationMode_Assign?value.target:mode==animationMode_Add?current+value.target:current*value.target;
            if(target<0)throw std::invalid_argument("Bone dimensions must be nonnegative");}
    }
}
void Bone::invalidate(){mOwner=nullptr;cancelSchedule();}
void Bone::animationValuesChanged(){if(mInfluence==0){mModes.fill(-1);mFlipX=mFlipY=false;}if(mOwner)mOwner->invalidateSpriterPose();}
std::vector<const float*> Bone::tweenFields() const {auto fields=AnimatedBase::tweenFields();fields.push_back(&mInfluence);fields.push_back(&mTwist);return fields;}
bool Bone::prepareSampledAnimation(unsigned field,uint8 mode,float current) {
    validateTransformEdit();
    if(!isRecordingOperation() && !mAnimating)mOwner->getAnimationPose();
    if(field==animationChannel_BoneTwist){
        // Script series can start a successor before publishing its predecessor.
        // Use the scheduler's current value rather than reading the live field.
        const double requested=double(current)*mInfluence;
        const double displayed=mTwistAssigned?resolveTwist(this,current).requests[mId]:
            mHasTwistLimits && !mTwistBroken?std::clamp(requested,mTwistMinimum,mTwistMaximum):requested;
        if(mInfluence==0){mModes.fill(-1);mFlipX=mFlipY=false;mInfluence=1;}
        mTwist=displayed/mInfluence;
        return true;
    }
    if(field>=9){if(field<14)return prepareSampledAnimation(field==9?0:field==10?1:field==11?2:field==12?3:4,animationMode_Add,*(tweenFields()[field==9?0:field==10?1:field==11?2:field==12?3:4]));return false;}
    if(mInfluence==0){mModes.fill(-1);mFlipX=mFlipY=false;mInfluence=1;}
    auto fields=tweenFields();auto* value=const_cast<float*>(fields[field]);
    const int next=mode;
    if(mModes[field]==next && !(field==2 && next==animationMode_Assign))return false;
    double base=0;
    switch(field){case 0:base=mSample.x;break;case 1:base=mSample.y;break;case 2:base=mSample.rotation;break;
        case 3:base=mReferenceWidth;break;case 4:base=mReferenceHeight;break;case 5:base=mSample.scaleX;break;case 6:base=mSample.scaleY;break;case 7:base=mRig->getBone(mId).reference.x;break;case 8:base=mRig->getBone(mId).reference.y;break;}
    const bool factor=mode==animationMode_Multiply;
    const double controlled=mModes[field]<0?base:mModes[field]==0?current:mModes[field]==2?base*current:base+current;
    double displayed=base+(controlled-base)*mInfluence;
    if(field==2 && next==animationMode_Assign)if(auto limits=rotationLimits(mOwner->getAnimationPose())){
        const double middle=(limits->first+limits->second)*.5;
        displayed=std::clamp(middle+std::remainder(displayed-middle,2*std::numbers::pi),limits->first,limits->second);
    }
    *value=next==0?displayed:factor?(base==0?1:displayed/base):displayed-base;
    mModes[field]=next;
    return true;
}
void Bone::sample(const AnimationPose& pose){
    mSample=pose.getLocalTransform(mId);
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(mOwner->mRigPhysics && mGeometryRig!=mOwner->mRigPhysics.get()){
        const auto& definition=mOwner->mRigPhysics->definition();
        for(const auto& body:definition.bodies)if(body.bone==mId){
            const auto world=pose.getWorldTransform(mId,mOwner->spriterRootTransform());const double scale=std::abs(world.scaleX);
            if(scale>0){mReferenceWidth=2*body.radius/scale;mReferenceHeight=(body.length+2*body.radius)/scale;
                if(mModes[3]<0)mWidth=mReferenceWidth;
                if(mModes[4]<0)mHeight=mReferenceHeight;}
        }
        mGeometryRig=mOwner->mRigPhysics.get();
    }
#endif
}
void Bone::flipChanged(bool x,bool y){
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(mOwner && mOwner->mRigPhysics)throw std::logic_error("Disable animation physics before reflecting one bone; use Sprite flip for the physical assembly");
#endif
    if(x)mCenterOffset.x=-mCenterOffset.x;
    if(y)mCenterOffset.y=-mCenterOffset.y;
    animationValuesChanged();}
Offset Bone::getCenterOffset() const {
    validateScriptRead();const auto& r=mRig->getBone(mId).reference;
    const auto component=[&](unsigned i,double base,double value){if(mModes[i]<0)return base;const double target=mModes[i]==0?value:base+value;return base+(target-base)*mInfluence;};
    return Offset(component(7,r.x,mCenterOffset.x),component(8,r.y,mCenterOffset.y));
}
Rect Bone::getBoundingBox() const {return getRotatedBounds().getBounds();}
RotatedRect Bone::getRotatedBounds() const {
    const auto position=getLocation();const auto scale=getScale(),size=getSize();
    double axis=0,longest=0;
    for(AnimationBoneId child=0;child<mRig->getBoneCount();++child)if(mRig->getBone(child).parent==mId){const auto& r=mRig->getBone(child).reference;const double n=std::hypot(r.x,r.y);if(n>longest){longest=n;axis=std::atan2(r.y,r.x);}}
    Offset capsuleCenter;bool physical=false;
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(mOwner->mRigPhysics)for(const auto& body:mOwner->mRigPhysics->definition().bodies)if(body.bone==mId){axis=body.offsetRotation;capsuleCenter=Offset(body.offsetX,body.offsetY);physical=true;break;}
#endif
    const double angle=getRotation()+std::atan2(scale.y*std::sin(axis),scale.x*std::cos(axis));
    const double length=size.y*std::hypot(scale.x*std::cos(axis),scale.y*std::sin(axis));
    const double width=size.x*std::hypot(scale.x*std::sin(axis),scale.y*std::cos(axis));
    Point center(position.x+std::cos(angle)*length/2,position.y+std::sin(angle)*length/2);
    if(physical){const double rotation=getRotation(),c=std::cos(rotation),s=std::sin(rotation);center=Point(position.x+c*scale.x*capsuleCenter.x-s*scale.y*capsuleCenter.y,position.y+s*scale.x*capsuleCenter.x+c*scale.y*capsuleCenter.y);}
    Rect rect(width,length);rect.center(center);
    return RotatedRect(rect,angle-std::numbers::pi/2);
}
Point Bone::getLocation() const {validateScriptRead();const auto t=mOwner->getAnimationBoneTransform(getName().c_str());return Point(t.x,t.y);}
float Bone::getRotation() const {validateScriptRead();return mOwner->getAnimationBoneTransform(getName().c_str()).rotation;}
Offset Bone::getScale() const {validateScriptRead();const auto t=mOwner->getAnimationBoneTransform(getName().c_str());return Offset(t.scaleX,t.scaleY);}
Offset Bone::getSize() const {
    validateScriptRead();const double w=mModes[3]<0?mReferenceWidth:mModes[3]==0?mWidth:mModes[3]==2?mReferenceWidth*mWidth:mReferenceWidth+mWidth;
    const double h=mModes[4]<0?mReferenceHeight:mModes[4]==0?mHeight:mModes[4]==2?mReferenceHeight*mHeight:mReferenceHeight+mHeight;
    return Offset(mReferenceWidth+(w-mReferenceWidth)*mInfluence,mReferenceHeight+(h-mReferenceHeight)*mInfluence);
}
Bone& Bone::diminish(float influence,double seconds,EasingFunc easing){
    validateTransformEdit();if(!std::isfinite(influence)||influence<0||influence>1)throw std::invalid_argument("Bone influence must be between zero and one");
    if(recordScriptAnimation({{animationChannel_BaseCount,influence}},seconds,easing,animationMode_Assign,rotationDirection_AsSpecified,0,CLASSTAG_BONE))return *this;
    beginAnimationRequest();scheduleAnimation(&mInfluence,influence,seconds,easing);finishAnimationRequest();animationValuesChanged();return *this;
}
std::vector<Bone*> Bone::twistChain() const {
    synchronizeJointAttributes();
    std::vector<Bone*> chain{const_cast<Bone*>(this)};
    if(!mTwistAssigned)return chain;
    for(auto parent=mRig->getBone(mId).parent;parent!=animation_NoBone;parent=mRig->getBone(parent).parent){
        auto found=mOwner->mBones.find(parent);
        if(found==mOwner->mBones.end())break;found->second->synchronizeJointAttributes();if(!found->second->mTwistAssigned)break;
        chain.push_back(found->second.get());
    }
    return chain;
}
Bone::TwistState Bone::resolveTwist(const Bone* overrideBone,float overrideValue) const {
    const size_t count=mRig->getBoneCount();
    TwistState result{std::vector<double>(count),std::vector<double>(count),std::vector<double>(count)};
    std::vector<Bone*> controls;
    for(const auto& [id,control]:mOwner->mBones)if(control->isAttached()){
        auto* bone=control.get();bone->synchronizeJointAttributes();controls.push_back(bone);
        if(bone->mHasTwistLimits && !bone->mTwistBroken)result.angles[id]=std::clamp(0.0,bone->mTwistMinimum,bone->mTwistMaximum);
    }
    const auto depth=[&](const Bone* bone){size_t d=0;for(auto p=mRig->getBone(bone->mId).parent;p!=animation_NoBone;p=mRig->getBone(p).parent)++d;return d;};
    std::stable_sort(controls.begin(),controls.end(),[&](const auto* a,const auto* b){return depth(a)>depth(b);});
    // End-effector controls acquire available travel first. Sources at equal
    // depth have stable rig-ID order, independent of handle creation/query order.
    for(auto* source:controls){
        const auto id=source->mId;
        const double requested=double(source==overrideBone?overrideValue:source->mTwist)*source->mInfluence;
        if(!source->mTwistAssigned){
            result.angles[id]=source->mHasTwistLimits && !source->mTwistBroken?std::clamp(requested,source->mTwistMinimum,source->mTwistMaximum):requested;
            result.requests[id]=result.angles[id];result.torques[id]=source->mTwistTorque;continue;
        }
        const auto chain=source->twistChain();
        double remaining=requested;
        // Weighted water filling: saturated or locked joints leave the active
        // set; remaining angle is redistributed without accumulating samples.
        for(size_t pass=0;pass<chain.size() && std::abs(remaining)>1e-12;++pass){
            std::vector<double> weights(chain.size());double largest=0;
            for(size_t i=0;i<chain.size();++i){auto* joint=chain[i];const double angle=result.angles[joint->mId];
                const bool room=!joint->mHasTwistLimits || joint->mTwistBroken || (remaining>0?angle<joint->mTwistMaximum:angle>joint->mTwistMinimum);
                if(room){weights[i]=joint->mTwistWeight/joint->mTwistStiffness;largest=std::max(largest,weights[i]);}
            }
            if(largest==0)break;
            double total=0;for(auto& weight:weights){weight/=largest;total+=weight;}
            double used=0;
            for(size_t i=0;i<chain.size();++i)if(weights[i]>0){auto* joint=chain[i];auto& angle=result.angles[joint->mId];const double target=angle+remaining*(weights[i]/total);
                const double next=joint->mHasTwistLimits && !joint->mTwistBroken?std::clamp(target,joint->mTwistMinimum,joint->mTwistMaximum):target;
                used+=next-angle;angle=next;
            }
            remaining-=used;
        }
        result.requests[id]=requested-remaining;
        // Series joints transmit loading even when their angular range or IK
        // weight is zero. An unassigned parent is the reaction boundary.
        for(auto* joint:chain)result.torques[joint->mId]+=source->mTwistTorque;
    }
    for(auto* joint:controls)if(joint->mTwistAssigned){
        auto& angle=result.angles[joint->mId];
        const double torque=result.torques[joint->mId];
        angle+=torque/joint->mTwistStiffness;
        if(joint->mHasTwistLimits && !joint->mTwistBroken)angle=std::clamp(angle,joint->mTwistMinimum,joint->mTwistMaximum);
    }
    for(size_t i=0;i<count;++i)if(!std::isfinite(result.angles[i]) || !std::isfinite(result.torques[i]))throw std::invalid_argument("Twist chain result must be finite");
    return result;
}
float Bone::getTwist() const {
    validateScriptRead();
    if(mTwistAssigned)return resolveTwist().angles[mId];
    const double value=double(mTwist)*mInfluence;
    return mHasTwistLimits && !mTwistBroken?std::clamp(value,mTwistMinimum,mTwistMaximum):value;
}
Bone& Bone::setTwistChain(double weight,double stiffness){
    if(recordOperation("setTwistChain",captureAnimationArguments(weight,stiffness)))return *this;
    validateTransformEdit();
    if(!std::isfinite(weight)||weight<0||!std::isfinite(stiffness)||stiffness<=0||!std::isfinite(weight/stiffness)||!std::isfinite(1/stiffness))throw std::invalid_argument("Twist weight must be finite nonnegative and stiffness finite positive");
    if(auto* joint=getJoint())joint->updateAttributes(BoneJointAttributes().setTwistChain(weight,stiffness));
    mTwistWeight=weight;mTwistStiffness=stiffness;mTwistAssigned=true;animationValuesChanged();return *this;
}
Bone& Bone::clearTwistChain(){
    if(recordOperation("clearTwistChain",{}))return *this;
    validateTransformEdit();if(auto* joint=getJoint())joint->updateAttributes(BoneJointAttributes().clearTwistChain());mTwistAssigned=false;animationValuesChanged();return *this;
}
bool Bone::hasTwistChain() const {validateScriptRead();return mTwistAssigned;}
double Bone::getTwistWeight() const {validateScriptRead();return mTwistWeight;}
double Bone::getTwistStiffness() const {validateScriptRead();return mTwistStiffness;}
double Bone::getChainTwist() const {
    validateScriptRead();const auto state=resolveTwist();double angle=0;for(auto* joint:twistChain())angle+=state.angles[joint->mId];return angle;
}
Bone& Bone::twistTo(float radians,double seconds,EasingFunc easing){return animateTwist(radians,seconds,easing,false);}
Bone& Bone::twistBy(float radians,double seconds,EasingFunc easing){return animateTwist(radians,seconds,easing,true);}
Bone& Bone::animateTwist(float radians,double seconds,EasingFunc easing,bool relative){
    if(recordScriptAnimation({{animationChannel_BoneTwist,radians}},seconds,easing,relative?animationMode_Add:animationMode_Assign,rotationDirection_AsSpecified,0,CLASSTAG_BONE))return *this;
    beginAnimationRequest();
    Animation a(&mTwist,radians,easing,mDelaySeconds,seconds);
    a.chained=mAppendAnimation || relative;a.operation=mAnimationOperation;
    a.targetMode=relative?animationMode_Add:animationMode_Assign;
    prepareAnimation(&mTwist);
    if(!mAppendAnimation && seconds==0 && mDelaySeconds==0)mTwist=relative?mTwist+radians:radians;
    else mAnimations.push_back(a);
    finishAnimationRequest();animationValuesChanged();return *this;
}
Bone& Bone::setTwistLimits(double minimum,double maximum){
    if(recordOperation("setTwistLimits",captureAnimationArguments(minimum,maximum)))return *this;
    validateTransformEdit();
    if(!std::isfinite(minimum)||!std::isfinite(maximum)||maximum<minimum)throw std::invalid_argument("Invalid bone twist limits");
    if(auto* joint=getJoint())joint->updateAttributes(BoneJointAttributes().setTwistLimits(minimum,maximum));
    mTwistMinimum=minimum;mTwistMaximum=maximum;mHasTwistLimits=true;animationValuesChanged();return *this;
}
Bone& Bone::clearTwistLimits(){
    if(recordOperation("clearTwistLimits",{}))return *this;
    validateTransformEdit();if(auto* joint=getJoint())joint->updateAttributes(BoneJointAttributes().clearTwistLimits());mHasTwistLimits=false;animationValuesChanged();return *this;
}
bool Bone::hasTwistLimits() const {validateScriptRead();return mHasTwistLimits && !mTwistBroken;}
double Bone::getTwistMinAngle() const {validateScriptRead();return mTwistMinimum;}
double Bone::getTwistMaxAngle() const {validateScriptRead();return mTwistMaximum;}
Bone& Bone::setTwistBreakTorque(double torque){
    if(recordOperation("setTwistBreakTorque",captureAnimationArguments(torque)))return *this;
    validateTransformEdit();if(!std::isfinite(torque)||torque<0)throw std::invalid_argument("Twist break torque must be finite and nonnegative");
    if(auto* joint=getJoint())joint->updateAttributes(BoneJointAttributes().setTwistBreakTorque(torque));
    mTwistBreakTorque=torque;animationValuesChanged();return *this;
}
double Bone::getTwistBreakTorque() const {validateScriptRead();return mTwistBreakTorque;}
Bone& Bone::applyTwistTorque(double torque){
    if(recordOperation("applyTwistTorque",captureAnimationArguments(torque)))return *this;
    validateTransformEdit();if(!std::isfinite(torque))throw std::invalid_argument("Twist torque must be finite");
    const double previous=mTwistTorque;mTwistTorque=torque;
    if(mTwistAssigned){
        TwistState state;
        try {state=resolveTwist();}catch(...){mTwistTorque=previous;throw;}
        const auto chain=twistChain();
        // Animation policy: consume all available travel before permitting
        // failure, even when a weaker joint's threshold has already been exceeded.
        const bool exhausted=std::all_of(chain.begin(),chain.end(),[&](const Bone* joint){
            if(!joint->mHasTwistLimits || joint->mTwistBroken)return false;
            if(joint->mTwistMinimum==joint->mTwistMaximum)return true;
            const double load=state.torques[joint->mId],angle=state.angles[joint->mId];
            return load>0?angle>=joint->mTwistMaximum:load<0?angle<=joint->mTwistMinimum:false;
        });
        if(exhausted)for(auto* joint:chain)if(joint->mTwistBreakTorque>0 && std::abs(state.torques[joint->mId])>joint->mTwistBreakTorque)joint->mTwistBroken=true;
    } else if(mTwistBreakTorque>0 && std::abs(torque)>mTwistBreakTorque)mTwistBroken=true;
    animationValuesChanged();return *this;
}
double Bone::getTwistTorque() const {validateScriptRead();return mTwistAssigned?resolveTwist().torques[mId]:mTwistTorque;}
bool Bone::isTwistBroken() const {validateScriptRead();return mTwistBroken;}
Bone& Bone::resetTwistBreak(){
    if(recordOperation("resetTwistBreak",{}))return *this;
    validateTransformEdit();mTwistBroken=false;mTwistTorque=0;synchronizeJointAttributes();
    if(mInfluence>0){
        if(mTwistAssigned)mTwist=resolveTwist().requests[mId]/mInfluence;
        else if(mHasTwistLimits)mTwist=std::clamp(double(mTwist)*mInfluence,mTwistMinimum,mTwistMaximum)/mInfluence;
    }
    animationValuesChanged();return *this;
}
Bone& Bone::setIKLimits(double minimum,double maximum){
    if(recordOperation("setIKLimits",captureAnimationArguments(minimum,maximum)))return *this;
    validateTransformEdit();if(!std::isfinite(minimum)||!std::isfinite(maximum)||maximum<minimum||maximum-minimum>2*std::numbers::pi)throw std::invalid_argument("Invalid bone angle limits");
    clearIKLimits();if(auto* joint=getJoint()){double reference=0;for(const auto& segment:joint->getAttributes().getSegments())reference+=segment.frame.angle;joint->updateAttributes(BoneJointAttributes().setAngleLimits(minimum-reference,maximum-reference));mHasLimits=false;}else{mMinimum=minimum;mMaximum=maximum;mHasLimits=true;}animationValuesChanged();return *this;
}
Bone& Bone::setIKLimits(PhysicsConstraint& constraint){
    if(recordOperation("setIKLimits",captureAnimationArguments(constraint)))return *this;
    validateTransformEdit();if(!constraint.isActive()||constraint.getType()!=constraint_RotaryLimit)throw std::invalid_argument("Bone requires an active rotary limit");
    auto* part=mOwner->findPart(getName());
    auto parentId=mRig->getBone(mId).parent;Part* parent=nullptr;
    for(;parentId!=animation_NoBone;parentId=mRig->getBone(parentId).parent){parent=mOwner->findPart(mRig->getBone(parentId).name);if(parent && parent->physics!=PhysicsBody::NoPhysics)break;}
    PhysicsBody& parentBody=parentId==animation_NoBone?static_cast<PhysicsBody&>(mOwner->physics):static_cast<PhysicsBody&>(parent->physics);
    if(parentBody==PhysicsBody::NoPhysics || (&constraint.getBodyA()!=&parentBody && &constraint.getBodyB()!=&parentBody))throw std::invalid_argument("Rotary limit must connect this bone and its physical parent");
    if(!part || (part->physics!=constraint.getBodyA() && part->physics!=constraint.getBodyB()))throw std::invalid_argument("Rotary limit must connect this bone's physical Part");
    clearIKLimits();constraint.addRef();mLimit=&constraint;mHasLimits=true;animationValuesChanged();return *this;
}
std::vector<double> Bone::scriptJointAttributes(int operation,const std::vector<double>& values){if(operation==0){if(!values.empty())throw std::invalid_argument("Unexpected bone attribute arguments");return getJointAttributes().encodeLegacy();}if(operation==1){setJointAttributes(BoneJointAttributes::decodeLegacy(values));return {};}throw std::invalid_argument("Unknown bone attribute operation");}
BoneJointAttributes Bone::getJointAttributes()const{validateScriptRead();BoneJointAttributes a=getJoint()?BoneJointAttributes(getJoint()->getAttributes()):BoneJointAttributes();auto limits=rotationLimits(mOwner->getAnimationPose());if(limits && std::isfinite(limits->first) && std::isfinite(limits->second))a.setAngleLimits(limits->first,limits->second);else a.clearAngleLimits();a.twistLimitsEnabled=mHasTwistLimits;if(mHasTwistLimits){a.minimumTwist=mTwistMinimum;a.maximumTwist=mTwistMaximum;}a.twistChainEnabled=mTwistAssigned;a.twistWeight=mTwistWeight;a.twistStiffness=mTwistStiffness;a.twistBreakTorque=mTwistBreakTorque;return a;}
Bone& Bone::setJointAttributes(const BoneJointAttributes& patch){validateTransformEdit();patch.validate();if((mJointLimit||mLimit)&&(patch.getMinimumAngle()||patch.getMaximumAngle()))throw std::logic_error("Edit bound physical joint limits instead");const bool anglePatch=patch.getMinimumAngle()||patch.getMaximumAngle();auto next=getJointAttributes();if(anglePatch){if(patch.getAngleLimitsEnabled().value_or(false))next.setAngleLimits(*patch.getMinimumAngle(),*patch.getMaximumAngle());else next.clearAngleLimits();}
#define COPY_BONE(field) if(patch.field)next.field=patch.field;
    COPY_BONE(minimumTwist) COPY_BONE(maximumTwist)
    COPY_BONE(twistWeight) COPY_BONE(twistStiffness) COPY_BONE(twistBreakTorque)
    COPY_BONE(twistLimitsEnabled) COPY_BONE(twistChainEnabled)
#undef COPY_BONE
    next.validate();if(next.getAngleLimitsEnabled().value_or(false)&&(!next.getMinimumAngle()||!next.getMaximumAngle()))throw std::invalid_argument("Missing bone angle limits");if(next.twistLimitsEnabled.value_or(false)&&(!next.minimumTwist||!next.maximumTwist))throw std::invalid_argument("Missing twist limits");
    if(auto* joint=getJoint()){
        BoneJointAttributes update;update.minimumTwist=next.minimumTwist;update.maximumTwist=next.maximumTwist;update.twistLimitsEnabled=next.twistLimitsEnabled;update.twistChainEnabled=next.twistChainEnabled;update.twistWeight=next.twistWeight;update.twistStiffness=next.twistStiffness;update.twistBreakTorque=next.twistBreakTorque;
        if(anglePatch){double reference=0;for(const auto& segment:joint->getAttributes().getSegments())reference+=segment.frame.angle;if(next.getAngleLimitsEnabled().value_or(false))update.setAngleLimits(*next.getMinimumAngle()-reference,*next.getMaximumAngle()-reference);else update.clearAngleLimits();}
        joint->updateAttributes(update);mHasLimits=false;
    }
    if(anglePatch){mHasLimits=!getJoint()&&next.getAngleLimitsEnabled().value_or(false);mMinimum=next.getMinimumAngle().value_or(0);mMaximum=next.getMaximumAngle().value_or(0);}
    mHasTwistLimits=next.twistLimitsEnabled.value_or(false);mTwistMinimum=next.minimumTwist.value_or(0);mTwistMaximum=next.maximumTwist.value_or(0);
    mTwistAssigned=next.twistChainEnabled.value_or(false);mTwistWeight=*next.twistWeight;mTwistStiffness=*next.twistStiffness;mTwistBreakTorque=*next.twistBreakTorque;
    if(mHasTwistLimits&&!mTwistBroken)mTwist=std::clamp(double(mTwist),mTwistMinimum,mTwistMaximum);animationValuesChanged();return *this;
}
Bone& Bone::setIKJoint(Joint& joint){
    validateTransformEdit();if(!joint.isActive())throw std::invalid_argument("Bone requires an active mechanical hinge");joint.getPivotLimits();
    auto* part=mOwner->findPart(getName());if(!part || (&joint.getBodyA()!=&static_cast<PhysicsBody&>(part->physics) && &joint.getBodyB()!=&static_cast<PhysicsBody&>(part->physics)))throw std::invalid_argument("Joint must connect this bone's physical Part");
    auto parentId=mRig->getBone(mId).parent;Part* parent=nullptr;
    for(;parentId!=animation_NoBone;parentId=mRig->getBone(parentId).parent){parent=mOwner->findPart(mRig->getBone(parentId).name);if(parent && parent->physics!=PhysicsBody::NoPhysics)break;}
    PhysicsBody& parentBody=parentId==animation_NoBone?static_cast<PhysicsBody&>(mOwner->physics):static_cast<PhysicsBody&>(parent->physics);
    if(&joint.getBodyA()!=&parentBody && &joint.getBodyB()!=&parentBody)throw std::invalid_argument("Mechanical hinge must connect the bone's physical parent");
    joint.addRef();clearIKLimits();mJointLimit=&joint;mHasLimits=true;animationValuesChanged();return *this;
}
Bone& Bone::clearIKLimits(){if(recordOperation("clearIKLimits",{}))return *this;validateTransformEdit();if(mLimit)mLimit->release();mLimit=nullptr;if(mJointLimit)mJointLimit->release();mJointLimit=nullptr;if(auto* joint=getJoint())joint->updateAttributes(BoneJointAttributes().clearAngleLimits());mHasLimits=false;animationValuesChanged();return *this;}
bool Bone::hasIKLimits() const {validateScriptRead();return bool(rotationLimits(mOwner->getAnimationPose()));}
double Bone::getIKMinAngle() const {validateScriptRead();auto limits=rotationLimits(mOwner->getAnimationPose());return limits?limits->first:0;}
double Bone::getIKMaxAngle() const {validateScriptRead();auto limits=rotationLimits(mOwner->getAnimationPose());return limits?limits->second:0;}
std::optional<std::pair<double,double>> Bone::rotationLimits(const AnimationPose& pose) const {
    if(mHasLimits && !mLimit && !mJointLimit)return std::pair(mMinimum,mMaximum);
    Joint* sharedPhysical=nullptr;
    if(!mHasLimits && !mLimit && !mJointLimit)if(auto* joint=getJoint()) {
        if(joint->getBodyA()==PhysicsBody::NoPhysics || joint->hasBodyMapping()){try{auto limits=joint->getPivotLimits();if(std::isfinite(limits.first)||std::isfinite(limits.second))return limits;}catch(const std::invalid_argument&){return {};}}
        else if(joint->isActive())sharedPhysical=joint;
    }
    PhysicsConstraint* constraint=mLimit;Joint* mechanical=mJointLimit?mJointLimit:sharedPhysical;
    auto* child=mOwner->findPart(mRig->getBone(mId).name);
    if(!constraint && !mechanical && child && child->hasIKLimits()){
        if(child->mIKJoint){mechanical=child->mIKJoint;}
        else if(child->mIKConstraint){if(child->mIKConstraint->isActive())constraint=child->mIKConstraint;}
        else return std::pair(child->mIKMinAngle,child->mIKMaxAngle);
    }
    auto parentId=mRig->getBone(mId).parent;Part* parent=nullptr;
    for(;parentId!=animation_NoBone;parentId=mRig->getBone(parentId).parent){parent=mOwner->findPart(mRig->getBone(parentId).name);if(parent && parent->physics!=PhysicsBody::NoPhysics)break;}
    if(parentId==animation_NoBone)parent=nullptr;
    PhysicsBody& parentBody=parent?static_cast<PhysicsBody&>(parent->physics):static_cast<PhysicsBody&>(mOwner->physics);
    if(!constraint && !mechanical && child && parentBody!=PhysicsBody::NoPhysics)for(uint32_t i=0;i<child->physics.getConstraintCount();++i){auto& c=child->physics.getConstraint(i);if(c.getType()==constraint_RotaryLimit && (&c.getBodyA()==&parentBody || &c.getBodyB()==&parentBody)){constraint=&c;break;}}
    if(mechanical && !mechanical->isActive())throw std::logic_error("Bone IK joint is disconnected");
    if((constraint && constraint->isActive()) || mechanical){
        if(!child || parentBody==PhysicsBody::NoPhysics)throw std::logic_error("Bone rotary limit requires a physical parent");
        const bool forward=mechanical?(&mechanical->getBodyA()==&parentBody && &mechanical->getBodyB()==&static_cast<PhysicsBody&>(child->physics)):(&constraint->getBodyA()==&parentBody && &constraint->getBodyB()==&static_cast<PhysicsBody&>(child->physics));
        const bool reverse=mechanical?(&mechanical->getBodyB()==&parentBody && &mechanical->getBodyA()==&static_cast<PhysicsBody&>(child->physics)):(&constraint->getBodyB()==&parentBody && &constraint->getBodyA()==&static_cast<PhysicsBody&>(child->physics));
        if(!forward && !reverse)throw std::logic_error("Bone rotary limit must connect its parent");
        auto zero=pose.copy();auto local=zero.getLocalTransform(mId);local.rotation=0;zero.setLocalTransform(mId,local);
        const auto root=mOwner->spriterRootTransform();const auto a=parent?zero.getWorldTransform(parentId,root):root,b=zero.getWorldTransform(mId,root);
        const auto offset=[](const AnimationTransform& frame,double rotation){return std::atan2(frame.scaleY*std::sin(rotation),frame.scaleX*std::cos(rotation));};
        const double constant=std::remainder(b.rotation+offset(b,child->getRotation())-a.rotation-offset(a,parent?parent->getRotation():0),2*std::numbers::pi);
        const double sign=a.scaleX*a.scaleY<0?-1:1;
        const auto limits=mechanical?mechanical->getPivotLimits():std::pair(constraint->getMinAngle(),constraint->getMaxAngle());
        const double minimum=forward?limits.first:-limits.second,maximum=forward?limits.second:-limits.first;
        const double lo=(minimum-constant)/sign,hi=(maximum-constant)/sign;
        return std::pair(std::min(lo,hi),std::max(lo,hi));
    }
    for(const auto& [id,state]:mOwner->mAnimationIK){const auto& c=state->config;if(c.root==mId && c.rootMax-c.rootMin<2*std::numbers::pi)return std::pair(c.rootMin,c.rootMax);if(c.middle==mId && c.middleMax-c.middleMin<2*std::numbers::pi)return std::pair(c.middleMin,c.middleMax);}
    return {};
}
void Bone::apply(AnimationPose& pose,bool constraintsOnly){
    detail::RigProfile::Scope profile(detail::RigProfile::BoneApply);
    auto local=pose.getLocalTransform(mId);
    if(!constraintsOnly){
        // These fixed transform channels need no dynamically allocated tween list.
        const float* fields[]={&mLocation.x,&mLocation.y,&mFacing,nullptr,nullptr,&mScaleX,&mScaleY};
        double* components[]={&local.x,&local.y,&local.rotation,nullptr,nullptr,&local.scaleX,&local.scaleY};
        for(unsigned i=0;i<7;++i)if(components[i] && mModes[i]>=0){double& value=*components[i];const double controlled=mModes[i]==0?*fields[i]:mModes[i]==2?value*(*fields[i]):value+(*fields[i]);value+=(controlled-value)*mInfluence;}
        const auto& reference=mRig->getBone(mId).reference;
        if(mModes[7]>=0)local.x+=(mModes[7]==0?mCenterOffset.x-reference.x:mCenterOffset.x)*mInfluence;
        if(mModes[8]>=0)local.y+=(mModes[8]==0?mCenterOffset.y-reference.y:mCenterOffset.y)*mInfluence;
        if(mFlipX)local.scaleX*=1-2*mInfluence;
        if(mFlipY)local.scaleY*=1-2*mInfluence;
        const double width=mModes[3]<0?mReferenceWidth:mModes[3]==0?mWidth:mModes[3]==2?mReferenceWidth*mWidth:mReferenceWidth+mWidth;
        const double height=mModes[4]<0?mReferenceHeight:mModes[4]==0?mHeight:mModes[4]==2?mReferenceHeight*mHeight:mReferenceHeight+mHeight;
        if(width<0||height<0)throw std::invalid_argument("Bone dimensions must be nonnegative");
        // Imported bones can extend in any direction. Resize connections along
        // the reference longitudinal axis and its perpendicular, preserving
        // each child's sampled motion and size.
        double ax=1,ay=0;double longest=0;
        for(AnimationBoneId child=0;child<mRig->getBoneCount();++child)if(mRig->getBone(child).parent==mId){const auto& r=mRig->getBone(child).reference;const double n=std::hypot(r.x,r.y);if(n>longest){longest=n;ax=r.x/n;ay=r.y/n;}}
        const double sx=1+(width/mReferenceWidth-1)*mInfluence,sy=1+(height/mReferenceHeight-1)*mInfluence;
#ifdef PDG_USE_CHIPMUNK_PHYSICS
        if(mOwner->mRigPhysics){
            auto& rig=*mOwner->mRigPhysics;
            if(rig.resizeBone(mId,sx,sy))for(const auto& body:rig.definition().bodies)if(body.bone==mId)if(auto* part=mOwner->findPart(getName())){
                part->mLocation=Point(body.offsetX,body.offsetY);
                part->collider.setCapsule(Point(-body.length/2,0),Point(body.length/2,0),body.radius);
            }
        }
#endif
        for(AnimationBoneId child=0;child<mRig->getBoneCount();++child)if(mRig->getBone(child).parent==mId){auto t=pose.getLocalTransform(child);const double along=t.x*ax+t.y*ay,across=-t.x*ay+t.y*ax;t.x=along*sy*ax-across*sx*ay;t.y=along*sy*ay+across*sx*ax;pose.setLocalTransform(child,t);}
    }
    if(const auto limits=rotationLimits(pose)){
        const auto [lo,hi]=*limits;
        double angle=local.rotation;
        if(std::isfinite(lo) && std::isfinite(hi)) {
            const double middle=lo*.5+hi*.5;
            angle=middle+std::remainder(angle-middle,2*std::numbers::pi);
        }
        local.rotation=std::clamp(angle,lo,hi);
    }
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(constraintsOnly && mOwner->mRigPhysics){
        auto* part=mOwner->findPart(getName());auto* joint=getJoint();
        if(part && mOwner->isRigPhysicsPartAttached(part) && joint && joint->isActive() && joint->hasBodyMapping()){
            auto attributes=joint->getAttributes();
            // Physical mounts belong to the shared Joint. Animation can request
            // translation, but a hinge cannot stretch to satisfy that request.
            auto resizeAnchor=[&](AnimationBoneId bone,Point value){
                const auto& bodies=mOwner->mRigPhysics->definition().bodies;
                auto found=std::find_if(bodies.begin(),bodies.end(),[&](const auto& body){return body.bone==bone;});
                if(found==bodies.end())return value;
                const auto factors=mOwner->mRigPhysics->geometryFactors(found-bodies.begin());
                const double c=std::cos(found->offsetRotation),s=std::sin(found->offsetRotation);
                const double along=value.x*c+value.y*s,across=-value.x*s+value.y*c;
                return Point(along*factors.y*c-across*factors.x*s,along*factors.y*s+across*factors.x*c);
            };
            const auto parent=mRig->getBone(mId).parent;
            attributes.anchorA=resizeAnchor(parent,*attributes.anchorA);
            attributes.anchorB=resizeAnchor(mId,*attributes.anchorB);
            double reference=0,direction=1;size_t pivots=0;
            for(const auto& segment:attributes.segments){reference+=segment.frame.angle;if(segment.kind==joint_Pivot){direction=segment.axisX;++pivots;}}
            JointPath path(attributes);auto coordinates=path.initialCoordinates();
            if(pivots==1 && coordinates.size()==1)coordinates[0]=(local.rotation-reference)/direction;
            const auto frame=path.evaluate(coordinates);local.x=frame.x;local.y=frame.y;
        }
    }
#endif
    pose.setLocalTransform(mId,local);
}
#include "animation-operations-bone.inc"
}

#ifndef PDG_SPRITER_SUPPORT
namespace pdg {
void SpriterPoseAdapter::evaluate(const std::string&,double,const AnimationTransform& root,AnimationPipeline* pipeline,double seconds,const std::function<void(AnimationPose&,bool)>& controls,double simulationSeconds){
    auto final=pipeline?pipeline->evaluate(mBase,root,seconds,mOverrides,controls,simulationSeconds):mBase.copy();
    if(!pipeline)for(const auto& [id,t]:mOverrides)final.setLocalTransform(id,t);
    publish(std::move(final),root);
}
void SpriterPoseAdapter::validateWorld(const AnimationPose& pose,const AnimationTransform& root)const{
    for(AnimationBoneId i=0;i<pose.getRig()->getBoneCount();++i)pose.getWorldTransform(i,root);
}
void SpriterPoseAdapter::publish(AnimationPose pose,const AnimationTransform& root){
    if(pose.getRig()!=mBase.getRig())throw std::invalid_argument("Pose belongs to another rig");validateWorld(pose,root);mFinal=std::move(pose);
}
void SpriterPoseAdapter::setBoneOverride(AnimationBoneId id,const AnimationTransform& t,const AnimationTransform& root){
    auto pose=mFinal.copy();pose.setLocalTransform(id,t);validateWorld(pose,root);mOverrides[id]=t;
}
void SpriterPoseAdapter::clearBoneOverrides(){mOverrides.clear();}
void SpriterPoseAdapter::cancelTransition(){mTransitionActive=false;mTransitionCompleted=false;mTransitionSnapshot.reset();}
void SpriterPoseAdapter::recover(double seconds){if(seconds<=0)cancelTransition();else{mTransitionSnapshot=std::make_unique<AnimationPose>(mFinal.copy());mTransitionDuration=seconds;mTransitionElapsed=0;mTransitionActive=true;}}
}
#endif
