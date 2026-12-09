#include "rig-profile.h"
#include "pdg/sys/ik.h"
#include "pdg/sys/sprite.h"
#include "pdg/sys/bone.h"
#include "pdg/sys/serializer.h"
#include "pdg/sys/deserializer.h"
#include <cmath>
#include <algorithm>
#include <set>
#include <limits>
#include "pdg/sys/events.h"
#ifdef PDG_USE_CHIPMUNK_PHYSICS
#include "chipmunk/chipmunk.h"
#endif
namespace pdg {
// Process-lifetime sentinel: script handles may outlive VM shutdown.
IKTarget& IKTarget::NoIK=*new IKTarget();
IKTarget::IKTarget(Part* owner):mOwner(owner) {
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    INIT_SCRIPT_OBJECT(mIKTargetScriptObj);
#endif
    if(!owner)return;
    const auto frame=owner->getTransform(partSpace_World);
    mLocation=Point(frame.tx,frame.ty);mFacing=std::atan2(frame.b,frame.a);
    if(owner->getBoneId()!=boneId_None){auto t=owner->getSprite()->getAnimationBoneTransform(owner->getName().c_str(),animationSpace_World);mLocation=Point(t.x,t.y);mFacing=t.rotation;}
}
bool IKTarget::isPresent() const {
    if(!mOwner || !mOwner->mSprite)return false;
    for(const auto& c:mOwner->mSprite->mIKControllers){auto chain=c->getChain();auto it=std::find(chain.begin(),chain.end(),mOwner);if(it!=chain.end() && it!=chain.begin())return true;}
    return false;
}
AnimatedBase* Part::resolveScriptTarget(const std::string& selector){if(selector!="@ik")return nullptr;auto& endpoint=readIK();return endpoint.isPresent()?&endpoint:nullptr;}
AnimatedBase* Sprite::resolveScriptTarget(const std::string& selector){
    if(selector.starts_with("@part:"))return findPart(selector.substr(6));
    if(selector.starts_with("@partIK:"))if(auto* part=findPart(selector.substr(8))){auto& endpoint=part->readIK();return endpoint.isPresent()?&endpoint:nullptr;}
    return nullptr;
}
pdg::IKTarget& Part::readIK()const {
    if(!mSprite)return pdg::IKTarget::NoIK;
    bool present=false;
    for(const auto& c:mSprite->mIKControllers){auto chain=c->getChain();auto i=std::find(chain.begin(),chain.end(),this);if(i!=chain.end() && i!=chain.begin()){present=true;break;}}
    if(!present)return pdg::IKTarget::NoIK;
    if(!mIKControl){auto value=std::unique_ptr<pdg::IKTarget>(new pdg::IKTarget(const_cast<Part*>(this)));value->addRef();mIKControl=value.release();}
    if(auto target=mSprite->mIKChainTargets.find(mId);target!=mSprite->mIKChainTargets.end()&&!mIKControl->mActive){mIKControl->mLocation=target->second.target;mIKControl->mSpace=target->second.space;mIKControl->mActive=true;}
    return *mIKControl;
}
IKTarget& IKTargetRef::get() const {return mOwner.readIK();}
void IKTarget::invalidate(){restoreControl(0);cancelSchedule();mOwner=nullptr;mActive=false;}
void IKTarget::publish(bool selectShortest){
    if(!isPresent()||mPublishing)return;
    mPublishing=true;struct Reset{bool& value;~Reset(){value=false;}}reset{mPublishing};
    auto* sprite=mOwner->mSprite;auto current=sprite->mIKChainTargets.find(mOwner->getId());
    if(!selectShortest&&current!=sprite->mIKChainTargets.end())sprite->setIKChainTarget(*current->second.controller,*mOwner,mLocation,mSpace);
    else sprite->setIKPartTarget(*mOwner,mLocation,mSpace);
    mActive=true;
    auto& task=mOwner->mSprite->mIKChainTargets.at(mOwner->getId());
    if(mOrientation)task.orientation=mFacing;
}
void IKTarget::activate(bool orientation){if(!isPresent()||isRecordingOperation())return;mOrientation|=orientation;publish(true);}
void IKTarget::checkEvents(double seconds){
    if(!isPresent()||!mActive||seconds<=0)return;
    auto* sprite=mOwner->mSprite;if(!sprite->hasHandlers(eventType_SpriteAnimate))return;
    auto entry=sprite->mIKChainTargets.find(mOwner->getId());if(entry==sprite->mIKChainTargets.end()||!entry->second.worldTarget)return;
    const auto task=entry->second;const auto result=task.result;
    auto frame=mOwner->getTransform(partSpace_World);Point actual(frame.tx,frame.ty);
    if(mOwner->getBoneId()!=boneId_None){auto t=sprite->getAnimationBoneTransform(mOwner->getName().c_str(),animationSpace_World);actual=Point(t.x,t.y);}
    const double error=std::hypot(actual.x-task.worldTarget->x,actual.y-task.worldTarget->y),tolerance=task.controller->mOptions.tolerance;
    const bool arrived=error<=tolerance && std::abs(orientationError())<=tolerance;
    if(error>=mLastError-std::max(1e-6,tolerance*.1))mStallSeconds+=seconds;else mStallSeconds=0;
    mLastError=error;bool contact=false;
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    if(!arrived && mStallSeconds>=.25){const auto chain=task.controller->getChain();for(size_t i=0;i<task.count;++i)if(auto* body=static_cast<cpBody*>(chain[i]->physics->nativeBody())){
        cpBodyEachArbiter(body,[](cpBody*,cpArbiter* arbiter,void* data){cpShape *a,*b;cpArbiterGetShapes(arbiter,&a,&b);if(cpArbiterGetCount(arbiter)>0&&!cpShapeGetSensor(a)&&!cpShapeGetSensor(b))*static_cast<bool*>(data)=true;},&contact);
    }}
#endif
    const bool obstructed=!arrived && (result.limited||result.blocked||contact);
    const int action=arrived&&!mArrived?Sprite::action_IKTargetReached:obstructed&&!mObstructed?Sprite::action_IKTargetObstructed:0;
    mArrived=arrived;mObstructed=obstructed;if(!action)return;
    SpriteIKTargetInfo event{};event.action=action;event.actingSprite=sprite;event.inLayer=sprite->mLayer;event.id=gNextSpriteEventId++;
    event.partId=mOwner->getId();event.targetX=task.worldTarget->x;event.targetY=task.worldTarget->y;event.positionError=error;
    event.reason=arrived?0:result.limited?1:result.blocked?2:3;
    sprite->postEvent(eventType_SpriteAnimate,&event);
}
bool IKTarget::prepareSampledAnimation(unsigned channel,uint8,float){
    if(channel==animationChannel_LocationX||channel==animationChannel_LocationY)activate();
    else if(channel==animationChannel_Facing)activate(true);
    return false;
}
void IKTarget::animationValuesChanged(){if(mActive)publish();}
void IKTarget::locationChanged(const Offset&){publish();}
void IKTarget::rotationChanged(float){mOrientation=true;publish();}
bool IKTarget::animate(double seconds){addRef();struct Lease{IKTarget* value;~Lease(){value->release();}}lease{this};if(!isPresent()){cancelSchedule();return false;}const bool changed=AnimatedBase::animate(seconds);if(mActive)publish();return changed;}
SpatialTransform IKTarget::targetFrame(int space)const{
    if(space==partSpace_World)return {};
    auto* sprite=mOwner->mSprite;if(space==partSpace_Sprite)return sprite->partRootTransform();
    std::vector<Part*> selection;
    for(auto* c:sprite->getIKControllers()){auto chain=c->getChain();auto end=std::find(chain.begin()+1,chain.end(),mOwner);if(end!=chain.end() && (selection.empty()||size_t(end-chain.begin()+1)<selection.size()))selection.assign(chain.begin(),end+1);}
    if(selection.empty())throw std::logic_error("IK endpoint has no registered chain");
    auto* root=selection.front();
    if(root->getBoneId()!=boneId_None){const auto rig=sprite->getAnimationRig();auto id=rig->getBone(root->getBoneId()).parent;if(id==animation_NoBone)return sprite->partRootTransform();auto t=sprite->getAnimationBoneTransform(rig->getBone(id).name.c_str(),animationSpace_World);return SpatialTransform::fromTRS(t.x,t.y,t.rotation,t.scaleX,t.scaleY);}
    return root->physicsFrame();
}
double IKTarget::orientationError()const{
    if(!isPresent()||!mOrientation)return 0;
    auto world=mOwner->getTransform(partSpace_World);double actual=std::atan2(world.b,world.a);
    if(mOwner->getBoneId()!=boneId_None)actual=mOwner->mSprite->getAnimationBoneTransform(mOwner->getName().c_str(),animationSpace_World).rotation;
    auto frame=targetFrame(mSpace);const double sign=frame.a*frame.d-frame.b*frame.c<0?-1:1;
    return std::remainder((actual-std::atan2(frame.b,frame.a))/sign-mFacing,2*std::acos(-1.0));
}
std::string IKTarget::getError()const{return isPresent()?mOwner->mIKError:std::string();}
bool IKTarget::isTargetReached()const{
    if(!isPresent()||!mOwner->isIKTargetReached())return false;
    auto it=mOwner->mSprite->mIKChainTargets.find(mOwner->getId());
    return it!=mOwner->mSprite->mIKChainTargets.end() && std::abs(orientationError())<=it->second.controller->mOptions.tolerance;
}
IKTarget& IKTarget::setSpace(int space){
    if(recordOperation("setSpace",captureAnimationArguments(space)))return *this;
    if(space<0||space>2)throw std::invalid_argument("Invalid IK target space");
    if(!isPresent()||space==mSpace)return *this;
    if(hasScheduledAnimations())throw std::logic_error("Change IK space before scheduling target motion");
    // Coordinate changes preserve the endpoint's world pose.
    auto transform=mOwner->getTransform(partSpace_World);
    Point p(transform.tx,transform.ty);double rotation=std::atan2(transform.b,transform.a);
    if(mOwner->getBoneId()!=boneId_None){auto t=mOwner->mSprite->getAnimationBoneTransform(mOwner->getName().c_str(),animationSpace_World);p=Point(t.x,t.y);rotation=t.rotation;}
    if(space!=partSpace_World){auto frame=targetFrame(space);p=frame.inverse().transformPoint(p);const double sign=frame.a*frame.d-frame.b*frame.c<0?-1:1;rotation=(rotation-std::atan2(frame.b,frame.a))/sign;}
    mSpace=space;mLocation=p;mFacing=rotation;if(mActive)publish();return *this;
}
IKTarget& IKTarget::clearTarget(double recoverySeconds){if(recordOperation("clearTarget",captureAnimationArguments(recoverySeconds)))return *this;if(!std::isfinite(recoverySeconds)||recoverySeconds<0)throw std::invalid_argument("Invalid IK recovery duration");if(!isPresent())return *this;if(mOwner->mSprite->mIKChainSolving)throw std::logic_error("Edit IK targets outside solver callbacks");cancelSchedule();mOwner->mSprite->mIKChainTargets.erase(mOwner->getId());mOwner->mIKError.clear();
    mOwner->mSprite->invalidateSpriterPose();
    restoreControl(recoverySeconds);mActive=mOrientation=mArrived=mObstructed=false;mStallSeconds=0;mLastError=std::numeric_limits<double>::infinity();return *this;}
void IKTarget::restoreControl(double seconds){
    if(!mOwner||!mOwner->mSprite){mSavedModes.clear();return;}
    auto* sprite=mOwner->mSprite;
    auto* previous=sprite->mIKPhysicsEditing;sprite->mIKPhysicsEditing=this;struct Edit{IKTarget*& field;IKTarget* previous;~Edit(){field=previous;}}edit{sprite->mIKPhysicsEditing,previous};
    const auto saved=std::move(mSavedModes);mSavedModes.clear();
    for(auto [id,mode]:saved){auto claim=sprite->mIKPhysicsClaims.find(id);if(claim==sprite->mIKPhysicsClaims.end()||claim->second!=this)continue;sprite->mIKPhysicsClaims.erase(claim);
        if(auto* part=sprite->getPart(id);part && sprite->isRigPhysicsPartAttached(part))sprite->changeRigPhysicsMode(mode,part->getBoneId(),false,seconds,rotationDirection_Shortest,false);
    }
}
IKTarget& IKTarget::setPhysicsMode(int mode,double seconds){
    if(recordOperation("setPhysicsMode",captureAnimationArguments(mode,seconds)))return *this;
    if(!isPresent())return *this;
    if(!std::isfinite(seconds)||seconds<0)throw std::invalid_argument("Invalid IK recovery duration");
#if defined(PDG_USE_CHIPMUNK_PHYSICS)
    auto* sprite=mOwner->mSprite;if(!sprite->hasRigPhysics())throw std::logic_error("Set up rig physics before selecting an IK physics mode");
    if(mode<rigPhysics_Kinematic || mode>rigPhysics_Driven)throw std::invalid_argument("Invalid IK physics mode");
    std::vector<Part*> selection;
    for(auto* controller:sprite->getIKControllers()){auto chain=controller->getChain();auto end=std::find(chain.begin()+1,chain.end(),mOwner);if(end!=chain.end() && (selection.empty()||size_t(end-chain.begin()+1)<selection.size()))selection.assign(chain.begin(),end+1);}
    for(auto* p:selection)if(sprite->isRigPhysicsPartAttached(p)){
        auto claim=sprite->mIKPhysicsClaims.find(p->getId());if(claim!=sprite->mIKPhysicsClaims.end()&&claim->second!=this)throw std::logic_error("Physical IK control overlaps another endpoint's control");
    }
    auto* previous=sprite->mIKPhysicsEditing;sprite->mIKPhysicsEditing=this;struct Edit{IKTarget*& field;IKTarget* previous;~Edit(){field=previous;}}edit{sprite->mIKPhysicsEditing,previous};
    for(auto* p:selection)if(sprite->isRigPhysicsPartAttached(p)){
        if(mode==rigPhysics_Driven && !sprite->getRigPhysicsDriveSettings(p->getBoneId())){
            RigPhysicsDriveSettings settings;const double omega=2*std::acos(-1.0)*settings.frequency;
            const auto index=sprite->rigPhysicsControl().select(p->getBoneId(),false).front();
            const auto& geometry=sprite->rigPhysicsControl().definition().bodies[index];
            const double length=std::max({.001,geometry.length,2*geometry.radius});
            settings.maxForce=p->physics.getMass()*length*omega*omega;settings.maxTorque=p->physics.getMomentOfInertia()*omega*omega;
            sprite->rigPhysicsControl().setDriveSettings(settings,sprite->rigPhysicsControl().select(p->getBoneId(),false));
        }
        if(!mSavedModes.count(p->getId()))mSavedModes.emplace(p->getId(),sprite->rigPhysicsControl().getDestinationMode(sprite->rigPhysicsControl().select(p->getBoneId(),false).front()));
        sprite->mIKPhysicsClaims[p->getId()]=this;
        sprite->changeRigPhysicsMode(mode,p->getBoneId(),false,seconds,rotationDirection_Shortest,false);
    }
    return *this;
#else
    throw std::logic_error("Physical rig IK is unavailable in this build");
#endif
}
namespace {
void decomposeIKFrame(const SpatialTransform& frame,Point& point,float& angle,Offset& scale){
    const double x=std::hypot(frame.a,frame.b),det=frame.a*frame.d-frame.b*frame.c;
    if(!std::isfinite(x+det)||x==0||det==0)throw std::invalid_argument("IK requires a nonsingular parent frame");
    const double y=det/x;if(std::abs(std::abs(y)-x)>1e-5*x||std::abs(frame.a*frame.c+frame.b*frame.d)>1e-5*x*x)throw std::invalid_argument("IK requires uniform scale without shear");
    point=Point(frame.tx,frame.ty);angle=std::atan2(frame.b,frame.a);scale=Offset(x,y);
}
void validateIKOptions(const IKOptions& o){if(!std::isfinite(o.tolerance)||o.tolerance<=0||o.maxIterations<1||o.maxIterations>256||o.bendDirection<-1||o.bendDirection>1)throw std::invalid_argument("Invalid IK solver options");}
void validateIKInput(const IKInput& input){
    validateIKOptions(input.options);const auto n=input.transforms.size();
    if(n<2||n>256||input.minimum.size()!=n-1||input.maximum.size()!=n-1||!std::isfinite(input.target.x)||!std::isfinite(input.target.y))throw std::invalid_argument("Invalid IK input");
    for(size_t i=0;i+1<n;++i)if(!std::isfinite(input.minimum[i])||!std::isfinite(input.maximum[i])||input.minimum[i]>input.maximum[i])throw std::invalid_argument("Invalid IK limits");
    auto frame=[](const AnimationTransform& t){if(!std::isfinite(t.x+t.y+t.rotation+t.scaleX+t.scaleY)||!t.scaleX||!t.scaleY)throw std::invalid_argument("Invalid IK transform");};frame(input.parent);for(const auto& t:input.transforms)frame(t);
}
}
IKOutput solverFABRIK(const IKInput& input){
    validateIKInput(input);std::vector<AnimationBone> bones;AnimationFABRIK c;
    for(size_t i=0;i<input.transforms.size();++i){bones.push_back({std::to_string(i),i?AnimationBoneId(i-1):animation_NoBone,input.transforms[i],0});c.chain.push_back(i);}
    auto pose=AnimationPose(AnimationRigDefinition::create(std::move(bones)));
    c.bendDirection=input.options.bendDirection?input.options.bendDirection:(input.transforms.size()>2 && input.transforms[1].rotation<0?-1:1);
    c.targetX=input.target.x;c.targetY=input.target.y;c.space=animationSpace_World;c.minimum=input.minimum;c.maximum=input.maximum;for(size_t i=0;i<c.minimum.size();++i)if(c.maximum[i]-c.minimum[i]>2*std::acos(-1.0)){double center=std::clamp(input.transforms[i].rotation,c.minimum[i],c.maximum[i]);c.minimum[i]=std::max(c.minimum[i],center-std::acos(-1.0));c.maximum[i]=std::min(c.maximum[i],center+std::acos(-1.0));}c.maxIterations=input.options.maxIterations;c.tolerance=input.options.tolerance*.25;
    if(input.transforms.size()==3){
        const auto& root=input.transforms[0];const auto& middle=input.transforms[1];const auto& tip=input.transforms[2];
        const double alpha=std::atan2(middle.y*root.scaleY,middle.x*root.scaleX);
        const double beta=std::atan2(tip.y*root.scaleY*middle.scaleY,tip.x*root.scaleX*middle.scaleX);
        const double sign=root.scaleX*root.scaleY<0?-1:1,turn=2*std::acos(-1.0);
        const double straight=(alpha-beta)/sign;
        const double center=straight+std::round((std::clamp(middle.rotation,c.minimum[1],c.maximum[1])-straight)/turn)*turn;
        int direction=input.options.bendDirection?input.options.bendDirection:(std::remainder(middle.rotation-straight,turn)<0?-1:1);
        double lo=direction>0?center:center-std::acos(-1.0),hi=lo+std::acos(-1.0);
        if(std::min(c.maximum[1],hi)-std::max(c.minimum[1],lo)<1e-10){
            const double otherLo=direction<0?center:center-std::acos(-1.0),otherHi=otherLo+std::acos(-1.0);
            if(std::min(c.maximum[1],otherHi)-std::max(c.minimum[1],otherLo)>1e-10){direction=-direction;lo=otherLo;hi=otherHi;}
        }
        c.bendDirection=direction;
        if(std::max(c.minimum[1],lo)<=std::min(c.maximum[1],hi)){
            c.minimum[1]=std::max(c.minimum[1],lo);c.maximum[1]=std::min(c.maximum[1],hi);
            auto seed=pose.getLocalTransform(1);
            const auto start=pose.getWorldTransform(0,input.parent),joint=pose.getWorldTransform(1,input.parent);
            const double bend=direction*(start.scaleX*start.scaleY<0?-1:1);
            const double side=(input.target.x-start.x)*(joint.y-start.y)-(input.target.y-start.y)*(joint.x-start.x);
            if(seed.rotation<c.minimum[1]||seed.rotation>c.maximum[1]||std::abs(seed.rotation-center)<.01||side*bend>=0){
                const double heading=std::atan2(input.target.y-start.y,input.target.x-start.x);
                auto base=pose.getLocalTransform(0);base.rotation+=std::remainder(heading-bend*.35-std::atan2(joint.y-start.y,joint.x-start.x),turn)*(input.parent.scaleX*input.parent.scaleY<0?-1:1);
                base.rotation=std::clamp(base.rotation,c.minimum[0],c.maximum[0]);pose.setLocalTransform(0,base);
                seed.rotation=std::clamp(center+direction*.2,c.minimum[1],c.maximum[1]);pose.setLocalTransform(1,seed);
            }
        }
    }
    auto r=solveAnimationFABRIK(pose,c,input.parent);IKOutput out;out.iterations=r.iterations;for(size_t i=0;i+1<input.transforms.size();++i)out.rotations.push_back(pose.getLocalTransform(i).rotation);return out;
}
IKOutput solverCCDIK(const IKInput& input) {
    validateIKInput(input);
    auto local=input.transforms;
    const size_t joints=local.size()-1;
    const double turn=2*std::acos(-1.0);
    for(size_t i=0;i<joints;++i) local[i].rotation=std::clamp(local[i].rotation,input.minimum[i],input.maximum[i]);
    std::vector<AnimationTransform> world(local.size());
    auto forward=[&] {
        for(size_t i=0;i<local.size();++i) world[i]=AnimationTransform::compose(i?world[i-1]:input.parent,local[i]);
    };
    auto error=[&] {return std::hypot(world.back().x-input.target.x,world.back().y-input.target.y);};
    forward();
    IKOutput output;
    auto best=local; double bestError=error();
    for(int iteration=0;iteration<input.options.maxIterations && bestError>input.options.tolerance;++iteration) {
        const double before=error();
        for(size_t cursor=joints;cursor>0;--cursor) {
            const size_t joint=cursor-1;
            const double ax=world.back().x-world[joint].x, ay=world.back().y-world[joint].y;
            const double bx=input.target.x-world[joint].x, by=input.target.y-world[joint].y;
            if(std::hypot(ax,ay)<1e-12 || std::hypot(bx,by)<1e-12) continue;
            const auto& parent=joint?world[joint-1]:input.parent;
            const double sign=parent.scaleX*parent.scaleY<0?-1:1;
            const double delta=std::atan2(ax*by-ay*bx,ax*bx+ay*by)*sign;
            // Choose the equivalent legal angle nearest the incoming rotation.
            double candidate=local[joint].rotation+delta;
            const double lo=input.minimum[joint],hi=input.maximum[joint];
            const double lowTurn=std::ceil((lo-candidate)/turn), highTurn=std::floor((hi-candidate)/turn);
            if(lowTurn<=highTurn) candidate+=std::clamp(0.0,lowTurn,highTurn)*turn;
            else candidate=std::abs(std::remainder(lo-candidate,turn))<std::abs(std::remainder(hi-candidate,turn))?lo:hi;
            local[joint].rotation=std::clamp(candidate,lo,hi);
            forward();
        }
        output.iterations=iteration+1;
        const double current=error();
        if(current<bestError){bestError=current;best=local;}
        if(current<=input.options.tolerance) break;
        // Collinear chains need a deterministic bend to escape a stationary pose.
        if(std::abs(before-current)<1e-12 && iteration==0 && joints>1) {
            const int direction=input.options.bendDirection?input.options.bendDirection:(input.transforms[1].rotation<0?-1:1);
            local[1].rotation=std::clamp(local[1].rotation+direction*.1,input.minimum[1],input.maximum[1]);
            forward();
        }
    }
    for(size_t i=0;i<joints;++i) output.rotations.push_back(best[i].rotation);
    return output;
}
std::vector<double> encodeIKInput(const IKInput& input){validateIKInput(input);std::vector<double> out{2,double(input.transforms.size()),input.target.x,input.target.y,input.options.tolerance,double(input.options.maxIterations),double(input.options.bendDirection)};auto frame=[&](const AnimationTransform& t){out.insert(out.end(),{t.x,t.y,t.rotation,t.scaleX,t.scaleY});};frame(input.parent);for(const auto& t:input.transforms)frame(t);out.insert(out.end(),input.minimum.begin(),input.minimum.end());out.insert(out.end(),input.maximum.begin(),input.maximum.end());return out;}
IKInput decodeIKInput(const std::vector<double>& values){size_t i=0;auto number=[&](){if(i==values.size()||!std::isfinite(values[i]))throw std::invalid_argument("Invalid IK packet");return values[i++];};auto integer=[&](int lo,int hi){double n=number();if(n!=std::floor(n)||n<lo||n>hi)throw std::invalid_argument("Invalid IK integer");return int(n);};const int version=integer(1,2);const int count=integer(2,256);IKInput input;input.target.x=number();input.target.y=number();input.options.tolerance=number();input.options.maxIterations=integer(1,256);if(version>=2)input.options.bendDirection=integer(-1,1);auto frame=[&](){AnimationTransform t;t.x=number();t.y=number();t.rotation=number();t.scaleX=number();t.scaleY=number();return t;};input.parent=frame();while(input.transforms.size()<size_t(count))input.transforms.push_back(frame());for(int k=1;k<count;++k)input.minimum.push_back(number());for(int k=1;k<count;++k)input.maximum.push_back(number());if(i!=values.size())throw std::invalid_argument("Trailing IK data");validateIKInput(input);return input;}
std::vector<double> encodeIKOutput(const IKOutput& output){std::vector<double> out{double(output.iterations)};out.insert(out.end(),output.rotations.begin(),output.rotations.end());return out;}
IKOutput decodeIKOutput(const std::vector<double>& values){if(values.empty()||!std::isfinite(values[0])||values[0]!=std::floor(values[0])||values[0]<0||values[0]>256)throw std::invalid_argument("Invalid IK solver result");IKOutput out;out.iterations=int(values[0]);for(size_t i=1;i<values.size();++i){if(!std::isfinite(values[i]))throw std::invalid_argument("Nonfinite IK solver rotation");out.rotations.push_back(values[i]);}return out;}
IKController::IKController(Sprite& owner,const std::vector<Part*>& chain,IKSolver solver,const IKOptions& options):mOwner(&owner),mParts(chain),mSolver(std::move(solver)),mOptions(options){
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    INIT_SCRIPT_OBJECT(mIKControllerScriptObj);
#endif
    for(auto* part:mParts)part->addRef();
}
IKController::~IKController(){for(auto* part:mParts)part->release();}
IKResult IKController::getResult()const{
    auto result=mResult;
    if(mOwner&&!mOwner->mIKChainSolving&&mLastWorldTarget) {
        try {
            auto* tip=mOwner->getPart(mLastTip);if(!tip){result.reached=false;return result;}
            Point actual;
            if(tip->getBoneId()!=boneId_None && mOwner->isAnimationPoseEnabled()) {
                const auto pose=mOwner->getAnimationPose();
                const auto frame=pose.getWorldTransform(tip->getBoneId(),mOwner->spriterRootTransform());
                actual=Point(frame.x,frame.y);
            } else
            {const auto frame=tip->getTransform(partSpace_World);actual=Point(frame.tx,frame.ty);}
            result.actualError=std::hypot(actual.x-mLastWorldTarget->x,actual.y-mLastWorldTarget->y);
            result.reached=mError.empty()&&result.actualError<=mOptions.tolerance;
        } catch(...) {result.reached=false;}
    }
    return result;
}
std::vector<Part*> IKController::getChain()const{return mParts;}
IKResult IKController::solve(){if(!mOwner)throw std::logic_error("IK controller is disposed");if(mOwner->mIKChainSolving)throw std::logic_error("IK solving cannot recurse");
    if(mParts.front()->getBoneId()!=boneId_None){mOwner->invalidateSpriterPose();mOwner->getAnimationPose();}
    else {mOwner->solveIKControllers(0);}
    mOwner->applyJointJiggle(0);return getResult();}
IKController& IKController::setTarget(const Point& target,int space){if(mEvaluating)throw std::logic_error("Edit IK outside its solver callback");if(!mOwner)throw std::logic_error("IK controller is disposed");mOwner->setIKChainTarget(*this,*mParts.back(),target,space);return *this;}
IKController& IKController::clearTarget(double recoverySeconds){
    if(mEvaluating)throw std::logic_error("Edit IK outside its solver callback");
    if(!mOwner)throw std::logic_error("IK controller is disposed");
    if(!std::isfinite(recoverySeconds)||recoverySeconds<0)throw std::invalid_argument("Invalid IK recovery duration");
    auto it=mOwner->mIKChainTargets.find(mParts.back()->getId());
    if(it!=mOwner->mIKChainTargets.end()&&it->second.controller==this)mParts.back()->ik.get().clearTarget(recoverySeconds);
    return *this;
}
IKController& IKController::setInfluence(double influence){if(mEvaluating)throw std::logic_error("Edit IK outside its solver callback");if(!std::isfinite(influence)||influence<0||influence>1)throw std::invalid_argument("IK influence must be in [0,1]");mInfluence=influence;
    if(mOwner)mOwner->invalidateSpriterPose();
    return *this;}
IKController& IKController::setEnabled(bool enabled){if(mEvaluating)throw std::logic_error("Edit IK outside its solver callback");mEnabled=enabled;
    if(mOwner)mOwner->invalidateSpriterPose();
    return *this;}
void IKController::dispose(){if(mEvaluating)throw std::logic_error("Dispose IK outside its solver callback");if(mOwner)mOwner->removeIKController(*this);}
std::vector<double> IKController::scriptControl(int operation,const std::vector<double>& values){auto need=[&](size_t n){if(values.size()!=n)throw std::invalid_argument("Wrong IK controller argument count");};switch(operation){case 0:need(0);{auto r=getResult();return {r.positionError,double(r.iterations),double(r.reached),double(r.limited),double(r.blocked),r.actualError};}case 1:need(3);if(values[2]!=std::floor(values[2]))throw std::invalid_argument("Invalid IK target space");setTarget(Point(values[0],values[1]),int(values[2]));break;case 2:if(values.empty())clearTarget();else{need(1);clearTarget(values[0]);}break;case 3:need(1);setInfluence(values[0]);break;case 4:need(1);if(values[0]!=0&&values[0]!=1)throw std::invalid_argument("Invalid enabled flag");setEnabled(values[0]!=0);break;case 5:need(0);return {double(isEnabled()),mInfluence};case 7:need(0);solve();return scriptControl(0,{});case 6:need(0);{std::vector<double> out;for(auto* p:mParts)out.push_back(p->getId());return out;}default:throw std::invalid_argument("Unknown IK controller operation");}return {};}
IKController* Sprite::createIK(const std::vector<Part*>& chain,IKSolver solver,const IKOptions& options){
    validateIKOptions(options);if(mIKChainSolving||AnimationPipeline::isInsideCallback())throw std::logic_error("Register IK outside solver callbacks");if(!solver||chain.size()<2||chain.size()>256)throw std::invalid_argument("IK needs a solver and a root-to-tip chain");
    std::set<Part*> seen;bool rig=false;
    for(size_t i=0;i<chain.size();++i){auto* part=chain[i];if(!part||part->mSprite!=this||!seen.insert(part).second||(i&&part->getParentPart()!=chain[i-1]))throw std::invalid_argument("IK requires distinct contiguous Parts in one Sprite");if(i==0)rig=part->hasCurrentRig();if(part->hasCurrentRig()!=rig || (rig && part->getBoneId()==boneId_None))throw std::invalid_argument("IK cannot mix rig and independent Parts");if(part->mIKTarget||part->mFABRIK||part->mProceduralOwner)throw std::logic_error("Clear legacy controllers before registering IK");if(i+1<chain.size()&&part->getJoint()){if(!part->getJoint()->isActive())throw std::invalid_argument("IK needs active shared Joints");part->getJoint()->getPivotLimits();}}
    for(const auto& current:mIKControllers)if(current->mParts==chain)throw std::invalid_argument("Duplicate ordered IK chain");
    auto* controller=new IKController(*this,chain,std::move(solver),options);controller->addRef();std::shared_ptr<IKController> retained(controller,[](IKController* c){c->release();});mIKControllers.push_back(std::move(retained));
    if(rig)invalidateSpriterPose();
    return controller;
}
void Sprite::removeIKController(IKController& controller){
    std::vector<PartId> targets;for(const auto& [id,target]:mIKChainTargets)if(target.controller==&controller)targets.push_back(id);
    for(auto id:targets){auto* part=getPart(id);if(part&&part->mIKControl)part->mIKControl->clearTarget(0);else mIKChainTargets.erase(id);}
    controller.mOwner=nullptr;controller.mSolver={};for(auto* p:controller.mParts)p->release();controller.mParts.clear();
    invalidateSpriterPose();
    mIKControllers.erase(std::remove_if(mIKControllers.begin(),mIKControllers.end(),[&](auto c){return c.get()==&controller;}),mIKControllers.end());
    for(auto* part:mParts)if(part->mIKControl && !part->mIKControl->isPresent()){part->mIKControl->invalidate();part->mIKControl->release();part->mIKControl=nullptr;}
}
void Sprite::setIKChainTarget(IKController& controller,Part& tip,const Point& target,int space){if(mIKChainSolving)throw std::logic_error("Edit IK targets outside solver callbacks");if(!std::isfinite(target.x)||!std::isfinite(target.y)||space<0||space>2)throw std::invalid_argument("Invalid IK target or space");if(tip.mSprite!=this||controller.mOwner!=this)throw std::invalid_argument("IK target belongs to another Sprite");auto it=std::find(controller.mParts.begin()+1,controller.mParts.end(),&tip);if(it==controller.mParts.end())throw std::invalid_argument("IK target must be a non-root Part of its chain");controller.mResult={};controller.mLastWorldTarget.reset();mIKChainTargets[tip.getId()]={&controller,size_t(it-controller.mParts.begin()+1),target,space,{},std::nullopt,std::nullopt};
    if(auto* control=tip.mIKControl;control && !control->mPublishing){control->cancelSchedule();control->mLocation=target;control->mSpace=space;control->mActive=true;control->mOrientation=false;}
    invalidateSpriterPose();
}
void Sprite::setIKPartTarget(Part& tip,const Point& target,int space){IKController* selected=nullptr;size_t count=257;for(auto controller:mIKControllers){auto it=std::find(controller->mParts.begin()+1,controller->mParts.end(),&tip);if(it!=controller->mParts.end()&&size_t(it-controller->mParts.begin()+1)<count){selected=controller.get();count=it-controller->mParts.begin()+1;}}if(!selected)throw std::logic_error("Part has no registered IK chain; call Sprite.createIK first");setIKChainTarget(*selected,tip,target,space);}
void Sprite::solveIKControllers(double seconds,AnimationPose* rigPose,const AnimationTransform* rigRoot){
    detail::RigProfile::Scope profile(detail::RigProfile::IK);
    if(mIKChainSolving)throw std::logic_error("IK solving cannot recurse");const bool retained=refs>0;if(retained)addRef();struct OwnerLease{Sprite* owner;bool retained;~OwnerLease(){if(retained)owner->release();}}ownerLease{this,retained};mIKChainSolving=true;struct Finish{bool& flag;~Finish(){flag=false;}}finish{mIKChainSolving};
    const auto retainedControllers=mIKControllers;
    std::vector<std::pair<PartId,IKChainTarget>> targets(mIKChainTargets.begin(),mIKChainTargets.end());std::stable_sort(targets.begin(),targets.end(),[](auto a,auto b){return a.second.count<b.second.count;});std::set<PartId> locked;
    for(auto [tip,task]:targets){auto& controller=*task.controller;if(controller.mOwner!=this||!controller.mEnabled||controller.mInfluence==0)continue;const auto& all=controller.mParts;const bool rig=all.front()->hasCurrentRig();if(rig!=bool(rigPose))continue;
        try {
            std::vector<Part*> parts(all.begin(),all.begin()+task.count);for(size_t i=0;i<parts.size();++i)if(parts[i]->mSprite!=this||(i&&parts[i]->getParentPart()!=parts[i-1]))throw std::logic_error("IK chain was detached or reparented");for(size_t i=0;i+1<parts.size();++i)if(parts[i]->getJoint()&&!parts[i]->getJoint()->isActive())throw std::logic_error("IK chain has a disconnected Joint");IKInput input;input.options=controller.mOptions;
            if(rig){auto parent=rigPose->getRig()->getBone(parts.front()->mBone).parent;input.parent=parent==animation_NoBone?*rigRoot:rigPose->getWorldTransform(parent,*rigRoot);for(auto* part:parts)input.transforms.push_back(rigPose->getLocalTransform(part->mBone));}
            else {auto frame=parts.front()->physicsFrame();pdg::Point p;float angle;Offset scale;decomposeIKFrame(frame,p,angle,scale);input.parent={p.x,p.y,angle,scale.x,scale.y};for(auto* part:parts){auto frame=part->getTransform(partSpace_Local);pdg::Point p;float angle;Offset scale;decomposeIKFrame(frame,p,angle,scale);input.transforms.push_back({p.x,p.y,angle,scale.x,scale.y});}}
            AnimationTransform target;target.x=task.target.x;target.y=task.target.y;target.rotation=task.orientation.value_or(0);if(task.space!=partSpace_World){AnimationTransform spriteFrame;auto spatial=partRootTransform();Point point;float rotation;Offset scale;decomposeIKFrame(spatial,point,rotation,scale);spriteFrame={point.x,point.y,rotation,scale.x,scale.y};const auto frame=task.space==partSpace_Sprite?(rig?*rigRoot:spriteFrame):input.parent;target=AnimationTransform::compose(frame,target);}input.target=Point(target.x,target.y);
            std::vector<bool> authoredMinimum,authoredMaximum;
            bool hasLocked=false;for(size_t i=0;i+1<parts.size();++i){bool lower=false,upper=false;const double angle=input.transforms[i].rotation;double lo=angle-std::acos(-1.0),hi=angle+std::acos(-1.0);if(auto* joint=parts[i]->getJoint()){auto limits=joint->getPivotLimits();double offset=rig?0:angle-parts[i]->getRotation();if(std::isfinite(limits.first)){lo=limits.first+offset;lower=true;}if(std::isfinite(limits.second)){hi=limits.second+offset;upper=true;}}if(locked.count(parts[i]->getId())){lo=hi=angle;hasLocked=true;lower=upper=false;}authoredMinimum.push_back(lower);authoredMaximum.push_back(upper);input.minimum.push_back(lo);input.maximum.push_back(hi);}
            validateIKInput(input);controller.mEvaluating=true;IKOutput output;try{output=controller.mSolver(input);}catch(...){controller.mEvaluating=false;throw;}controller.mEvaluating=false;if(output.rotations.size()+1!=parts.size()||output.iterations<0||output.iterations>256)throw std::invalid_argument("IK solver returned a wrong-size result");for(size_t i=0;i+1<parts.size();++i){auto* part=parts[i];if(part->mSprite!=this||(i&&part->getParentPart()!=parts[i-1]))throw std::logic_error("IK chain changed during its solver callback");if(!rig && part->physics!=PhysicsBody::NoPhysics && part->physics.getMode()==physicsBody_Dynamic && !part->physics.isDriveEnabled())throw std::logic_error("Dynamic IK requires configured physical drive budgets");}
            auto applied=input.transforms;bool limited=false;
            for(size_t i=0;i<output.rotations.size();++i){if(!std::isfinite(output.rotations[i]))throw std::invalid_argument("IK solver returned a nonfinite rotation");double desired=input.transforms[i].rotation+std::remainder(output.rotations[i]-input.transforms[i].rotation,2*std::acos(-1.0))*controller.mInfluence;desired+=std::round((std::clamp(desired,input.minimum[i],input.maximum[i])-desired)/(2*std::acos(-1.0)))*(2*std::acos(-1.0));double bounded=std::clamp(desired,input.minimum[i],input.maximum[i]);limited|=std::abs(bounded-desired)>1e-9;applied[i].rotation=bounded;}
            if(task.orientation){
                auto parent=input.parent;for(size_t i=0;i+1<applied.size();++i)parent=AnimationTransform::compose(parent,applied[i]);
                const double sign=parent.scaleX*parent.scaleY<0?-1:1;
                auto& endpoint=applied.back();double desired=endpoint.rotation+std::remainder((target.rotation-parent.rotation)/sign-endpoint.rotation,2*std::acos(-1.0))*controller.mInfluence;
                if(auto* joint=parts.back()->getJoint()){auto limits=joint->getPivotLimits();if(std::isfinite(limits.first)&&std::isfinite(limits.second))desired+=std::round((std::clamp(desired,limits.first,limits.second)-desired)/(2*std::acos(-1.0)))*(2*std::acos(-1.0));double bounded=std::clamp(desired,limits.first,limits.second);limited|=std::abs(bounded-desired)>1e-9;desired=bounded;}
                endpoint.rotation=desired;
            }
            auto frame=input.parent;std::vector<AnimationTransform> world;for(const auto& t:applied){frame=AnimationTransform::compose(frame,t);world.push_back(frame);}
            for(size_t i=0;i<parts.size()-(task.orientation?0:1);++i){auto* part=parts[i];if(locked.count(part->getId()))continue;const bool previousApplying=part->mApplyingProcedural;part->mApplyingProcedural=true;struct Applying{bool& value;bool previous;~Applying(){value=previous;}}applying{part->mApplyingProcedural,previousApplying};if(rig){auto local=rigPose->getLocalTransform(part->mBone);local.rotation=applied[i].rotation;rigPose->setLocalTransform(part->mBone,local);}else if(part->physics!=PhysicsBody::NoPhysics && part->physics.getMode()==physicsBody_Dynamic){auto drive=part->physics.getDriveState();if(!drive.enabled)throw std::logic_error("Dynamic IK requires configured physical drive budgets");part->physics.setDriveTarget(Point(world[i].x,world[i].y),world[i].rotation,drive.maxForce,drive.maxTorque,drive.frequency,drive.dampingRatio);}else part->setRotation(float(part->getRotation()+applied[i].rotation-input.transforms[i].rotation));}
            for(size_t i=0;i<parts.size()-(task.orientation?0:1);++i)locked.insert(parts[i]->getId());const double error=std::hypot(world.back().x-input.target.x,world.back().y-input.target.y);if(error>input.options.tolerance)for(size_t i=0;i<output.rotations.size();++i)
                limited|=(authoredMinimum[i]&&std::abs(applied[i].rotation-input.minimum[i])<1e-6)||(authoredMaximum[i]&&std::abs(applied[i].rotation-input.maximum[i])<1e-6);
            controller.mResult={error,output.iterations,error<=input.options.tolerance,limited,hasLocked&&error>input.options.tolerance};controller.mError.clear();auto entry=mIKChainTargets.find(tip);if(entry!=mIKChainTargets.end()){entry->second.result=controller.mResult;entry->second.worldTarget=input.target;}controller.mLastWorldTarget=input.target;controller.mLastTip=tip;parts.back()->mIKError.clear();
        }catch(const std::exception& e){controller.mError=e.what();controller.mResult.reached=false;auto entry=mIKChainTargets.find(tip);if(entry!=mIKChainTargets.end()){entry->second.result.reached=false;if(auto* p=getPart(tip))p->mIKError=e.what();}}
    }
}
}
namespace pdg {
std::vector<IKController*> Sprite::getIKControllers()const{std::vector<IKController*> out;for(auto controller:mIKControllers)out.push_back(controller.get());return out;}
uint32_t Sprite::ikSnapshotSize(ISerializer* writer)const{
    if(mIKChainSolving)throw std::logic_error("Save IK outside solver callbacks");uint32_t size=writer->sizeof_uint(mIKControllers.size());
    for(auto c:mIKControllers){auto builtin=c->mSolver.target<IKOutput(*)(const IKInput&)>();if(!builtin||(*builtin!=solverFABRIK && *builtin!=solverCCDIK))throw std::runtime_error("Custom IK solvers cannot be saved; dispose the controller first");size+=1+writer->sizeof_uint(c->mParts.size())+16+writer->sizeof_uint(c->mOptions.maxIterations)+4+writer->sizeof_bool(c->mEnabled);for(auto* part:c->mParts){if(part->mSprite!=this)throw std::runtime_error("Detached IK chains cannot be saved");size+=writer->sizeof_uint(part->getId());}}
    size+=writer->sizeof_uint(mIKChainTargets.size());for(const auto& [id,t]:mIKChainTargets){auto found=std::find_if(mIKControllers.begin(),mIKControllers.end(),[&](auto c){return c.get()==t.controller;});if(found==mIKControllers.end())throw std::runtime_error("Unregistered IK target");size+=writer->sizeof_uint(found-mIKControllers.begin())+writer->sizeof_uint(t.count)+17;}
    uint32_t controls=0;for(auto* p:mParts)if(p->mIKControl && p->mIKControl->isPresent()){
        ++controls;size+=writer->sizeof_uint(p->getId())+3+p->mIKControl->AnimatedBase::getSerializedSize(writer)+writer->sizeof_uint(p->mIKControl->mSavedModes.size());
        for(auto [id,mode]:p->mIKControl->mSavedModes)size+=writer->sizeof_uint(id)+writer->sizeof_uint(mode);
    }
    return size+writer->sizeof_uint(controls);
}
void Sprite::serializeIK(ISerializer* writer)const{ikSnapshotSize(writer);writer->serialize_uint(mIKControllers.size());for(auto c:mIKControllers){writer->serialize_1u(*c->mSolver.target<IKOutput(*)(const IKInput&)>()==solverCCDIK?1:0);writer->serialize_uint(c->mParts.size());for(auto* part:c->mParts)writer->serialize_uint(part->getId());writer->serialize_d(c->mOptions.tolerance);writer->serialize_uint(c->mOptions.maxIterations);writer->serialize_4(c->mOptions.bendDirection);writer->serialize_d(c->mInfluence);writer->serialize_bool(c->mEnabled);}writer->serialize_uint(mIKChainTargets.size());for(const auto& [id,t]:mIKChainTargets){auto found=std::find_if(mIKControllers.begin(),mIKControllers.end(),[&](auto c){return c.get()==t.controller;});writer->serialize_uint(found-mIKControllers.begin());writer->serialize_uint(t.count);writer->serialize_d(t.target.x);writer->serialize_d(t.target.y);writer->serialize_1u(t.space);}
    uint32_t controls=0;for(auto* p:mParts)if(p->mIKControl && p->mIKControl->isPresent())++controls;
    writer->serialize_uint(controls);
    for(auto* p:mParts)if(p->mIKControl && p->mIKControl->isPresent()){
        auto& c=*p->mIKControl;writer->serialize_uint(p->getId());writer->serialize_1u(c.mSpace);
        writer->serialize_bool(c.mActive);writer->serialize_bool(c.mOrientation);c.AnimatedBase::serialize(writer);writer->serialize_uint(c.mSavedModes.size());for(auto [id,mode]:c.mSavedModes){writer->serialize_uint(id);writer->serialize_uint(mode);}
    }
}
void Sprite::deserializeIK(IDeserializer* reader,bool endpointControls,bool solverIdentity){
    struct Chain{std::vector<Part*> parts;IKOptions options;double influence;bool enabled;unsigned solver=0;};struct Target{uint32_t chain,count;Point target;int space;};std::vector<Chain> chains;std::vector<Target> targets;auto finite=[&](){double x=reader->deserialize_d();if(!std::isfinite(x))throw std::runtime_error("Nonfinite IK snapshot value");return x;};const auto count=reader->deserialize_uint();if(count>4096)throw std::runtime_error("Invalid IK snapshot chain count");
    for(uint32_t i=0;i<count;++i){Chain c;if(solverIdentity){c.solver=reader->deserialize_1u();if(c.solver>1)throw std::runtime_error("Invalid IK solver identity");}const auto n=reader->deserialize_uint();if(n<2||n>256)throw std::runtime_error("Invalid IK snapshot chain length");for(uint32_t j=0;j<n;++j){auto* part=getPart(reader->deserialize_uint());if(!part||(j&&part->getParentPart()!=c.parts.back())||std::find(c.parts.begin(),c.parts.end(),part)!=c.parts.end())throw std::runtime_error("Invalid IK snapshot topology");c.parts.push_back(part);}for(const auto& old:chains)if(old.parts==c.parts)throw std::runtime_error("Duplicate IK snapshot chain");c.options.tolerance=finite();auto iterations=reader->deserialize_uint();if(iterations<1||iterations>256)throw std::runtime_error("Invalid IK snapshot iterations");c.options.maxIterations=iterations;if(endpointControls)c.options.bendDirection=reader->deserialize_4();validateIKOptions(c.options);c.influence=finite();if(c.influence<0||c.influence>1)throw std::runtime_error("Invalid IK snapshot influence");c.enabled=reader->deserialize_bool();chains.push_back(std::move(c));}
    const auto n=reader->deserialize_uint();if(n>mParts.size())throw std::runtime_error("Invalid IK snapshot target count");std::set<Part*> tips;for(uint32_t i=0;i<n;++i){Target t;t.chain=reader->deserialize_uint();t.count=reader->deserialize_uint();if(t.chain>=chains.size()||t.count<2||t.count>chains[t.chain].parts.size()||!tips.insert(chains[t.chain].parts[t.count-1]).second)throw std::runtime_error("Invalid IK snapshot target prefix");const double x=finite(),y=finite();t.target=Point(x,y);t.space=reader->deserialize_1u();if(t.space>2)throw std::runtime_error("Invalid IK snapshot target space");targets.push_back(t);}
    std::vector<IKController*> restored;for(const auto& c:chains){auto* controller=createIK(c.parts,c.solver?solverCCDIK:solverFABRIK,c.options);controller->setInfluence(c.influence).setEnabled(c.enabled);restored.push_back(controller);}for(const auto& t:targets)setIKChainTarget(*restored[t.chain],*chains[t.chain].parts[t.count-1],t.target,t.space);
    if(endpointControls){
        const auto count=reader->deserialize_uint();if(count>mParts.size())throw std::runtime_error("Invalid IK endpoint count");
        std::set<PartId> seen;
        for(uint32_t i=0;i<count;++i){auto id=reader->deserialize_uint();auto* part=getPart(id);if(!part||!seen.insert(id).second)throw std::runtime_error("Invalid IK endpoint Part");
            auto& control=part->readIK();if(!control.isPresent())throw std::runtime_error("IK endpoint has no registered chain");
            control.mSpace=reader->deserialize_1u();if(control.mSpace>2)throw std::runtime_error("Invalid IK endpoint space");
            control.mActive=reader->deserialize_bool();control.mOrientation=reader->deserialize_bool();control.AnimatedBase::deserialize(reader);
            const auto modes=reader->deserialize_uint();if(modes>mParts.size())throw std::runtime_error("Invalid IK physical control count");
            for(uint32_t j=0;j<modes;++j){auto id=reader->deserialize_uint();auto mode=reader->deserialize_uint();auto* member=getPart(id);if(!member||mode>rigPhysics_Driven||mIKPhysicsClaims.count(id))throw std::runtime_error("Invalid IK physical ownership");control.mSavedModes.emplace(id,mode);mIKPhysicsClaims[id]=&control;}
            if(control.mActive)control.publish();
        }
    }
}
}

namespace pdg {
void Sprite::applyJointJiggle(double seconds,AnimationPose* rigPose){
    detail::RigProfile::Scope profile(detail::RigProfile::Jiggle);
    // Most hierarchies have no joint jiggle; avoid copying and sorting them.
    // Inspect live settings so edits and newly added Parts take effect immediately.
    if(std::none_of(mParts.begin(),mParts.end(),[](const Part* part){
        const auto* joint=part->getJoint();
        return joint && joint->isActive() && joint->hasJiggle();
    }))return;
    for(auto* part:orderedParts()){
        auto* joint=part->getJoint();if(!joint||!joint->isActive()||!joint->hasJiggle())continue;
        if(bool(rigPose)!=part->hasCurrentRig())continue;
        if(rigPose){auto transform=rigPose->getLocalTransform(part->mBone);transform.rotation=joint->filterDesiredAngle(transform.rotation,seconds);rigPose->setLocalTransform(part->mBone,transform);continue;}
        if(part->physics!=PhysicsBody::NoPhysics && part->physics.getMode()==physicsBody_Dynamic){
            if(!part->physics.isDriveEnabled())continue;
            auto drive=part->physics.getDriveState();auto frame=part->physicsFrame();auto inverse=frame.inverse();
            const double sign=part->getScale().x*(part->isFlippedX()?-1:1)<0?-1:1;
            const double worldX=std::cos(drive.rotation),worldY=std::sin(drive.rotation);
            double desired=std::atan2(inverse.b*worldX+inverse.d*worldY,inverse.a*worldX+inverse.c*worldY);
            if(sign<0)desired+=std::acos(-1.0);
            desired=joint->filterDesiredAngle(desired,seconds);
            const double x=std::cos(desired)*sign,y=std::sin(desired)*sign;
            const double angle=std::atan2(frame.b*x+frame.d*y,frame.a*x+frame.c*y);
            part->physics.setDriveTarget(Point(drive.x,drive.y),angle,drive.maxForce,drive.maxTorque,drive.frequency,drive.dampingRatio);
        }else{
            const bool previous=part->mApplyingProcedural;part->mApplyingProcedural=true;
            try{part->setRotation(float(joint->filterDesiredAngle(part->getRotation(),seconds)));}catch(...){part->mApplyingProcedural=previous;throw;}
            part->mApplyingProcedural=previous;
        }
    }
}
}

namespace pdg {
#include "animation-operations-iktarget.inc"
}
