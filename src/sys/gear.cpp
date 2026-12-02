#include "pdg/sys/gear.h"
#include "pdg/sys/sprite.h"
#include "pdg/sys/part.h"
#include "pdg/sys/particle.h"
#include "pdg/sys/bone.h"
#include <cmath>
#include <algorithm>
#include <vector>
#include <unordered_map>
namespace pdg {
namespace {
PhysicsBody* gearBody(AnimatedBase* object) {
    if(auto* p=dynamic_cast<Part*>(object))return p->physics.isPresent()?p->physics.operator->():nullptr;
    if(auto* p=dynamic_cast<Particle*>(object))return p->physics.isPresent()?p->physics.operator->():nullptr;
    if(auto* s=dynamic_cast<Sprite*>(object)) {
#ifdef PDG_SPRITER_SUPPORT
        if(s->hasRigPhysics()) {auto rig=s->getAnimationRig();auto* root=s->findPart(rig->getBone(s->getRigPhysicsRoot()).name);return root && root->physics.isPresent()?root->physics.operator->():nullptr;}
#endif
        return s->physics.isPresent()?s->physics.operator->():nullptr;
    }
#ifdef PDG_SPRITER_SUPPORT
    if(auto* bone=dynamic_cast<Bone*>(object)) {
        auto* sprite=bone->getSprite();auto* part=sprite?sprite->findPart(bone->getName()):nullptr;
        return part && part->physics.isPresent()?part->physics.operator->():nullptr;
    }
#endif
    return nullptr;
}
bool gearAttached(AnimatedBase* object) {
    if(auto* p=dynamic_cast<Part*>(object))return p->isAttached();
    if(auto* p=dynamic_cast<Particle*>(object))return p->isAlive();
#ifdef PDG_SPRITER_SUPPORT
    if(auto* p=dynamic_cast<Bone*>(object))return p->isAttached();
#endif
    return true;
}
void gearValidate(const GearAttributes& a) {
    if(a.ratio && (!std::isfinite(*a.ratio)||!*a.ratio))throw std::invalid_argument("Gear ratio must be finite and nonzero");
    if(a.phase && !std::isfinite(*a.phase))throw std::invalid_argument("Gear phase must be finite radians");
    if(a.maxTorque && (std::isnan(*a.maxTorque)||*a.maxTorque<0))throw std::invalid_argument("Gear torque must be nonnegative");
    if(a.mode && (*a.mode<gear_Auto||*a.mode>gear_Physical))throw std::invalid_argument("Invalid gear mode");
}
}
struct Gear::State : std::enable_shared_from_this<State> {
    AnimatedBase *source,*target;
    bool retainSource=false,retainTarget=false,active=true;
    GearAttributes attributes;
    std::string error;
    std::function<bool(bool,bool)> usable;
    bool endpointsUsable() const { return !usable || usable(!retainSource,!retainTarget); }
    PhysicsConstraint* constraint=nullptr;
    struct Helper : IAnimationHelper {
        std::weak_ptr<State> state;
        explicit Helper(const std::shared_ptr<State>& value):state(value){}
        ~Helper() override {if(auto s=state.lock()){if(s->sourceHelper==this)s->sourceHelper=nullptr;if(s->targetHelper==this)s->targetHelper=nullptr;if(!s->constraint){s->active=false;if(s->error.empty())s->error="Gear animation helpers were removed";}}}
        bool animate(AnimatedBase*,double) override {
            auto s=state.lock();if(!s || !s->active)return false;
            try {
                s->apply();return s->active;
            }catch(const std::exception& e){s->error=e.what();s->active=false;return false;}
        }
    };
    Helper *sourceHelper=nullptr,*targetHelper=nullptr;
    void apply() {
        std::unordered_map<AnimatedBase*,std::vector<std::shared_ptr<State>>> followers;
        for(auto weak:registry())if(auto p=weak.lock())if(p->active && *p->attributes.mode==gear_Animated)followers[p->source].push_back(p);
        std::vector<std::shared_ptr<State>> pending{shared_from_this()};
        for(size_t i=0;i<pending.size();++i) {
            auto p=pending[i];if(!p->active)continue;
            try {
                if(!p->endpointsUsable())throw std::logic_error("Gear endpoint was deleted");
                if(!gearAttached(p->source)||!gearAttached(p->target))throw std::logic_error("Gear endpoint is detached");
                const double angle=*p->attributes.ratio*p->source->getRotation()+*p->attributes.phase;
                if(!std::isfinite(angle)||std::abs(angle)>std::numeric_limits<float>::max())throw std::runtime_error("Gear angle is not representable");
                p->target->setRotation(float(angle));
                if(p->active)for(auto next:followers[p->target])pending.push_back(next);
            }catch(const std::exception& e){if(p.get()==this)throw;p->error=e.what();p->active=false;}
        }
    }
    static std::vector<std::weak_ptr<State>>& registry(){static std::vector<std::weak_ptr<State>> value;return value;}
    State(AnimatedBase& a,AnimatedBase& b):source(&a),target(&b) {
        retainSource=a.refs>0;retainTarget=b.refs>0;if(retainSource)a.addRef();if(retainTarget)b.addRef();
    }
    ~State(){
        auto remove=[](AnimatedBase* endpoint,Helper* helper) {if(!helper)return;for(auto it=endpoint->mHelpers.begin();it!=endpoint->mHelpers.end();++it)if((*it)->helper==helper){(*it)->active=false;endpoint->mHelpers.erase(it);return;}};
        remove(source,sourceHelper);remove(target,targetHelper);
        if(constraint){constraint->disconnect();constraint->release();}
        if(retainTarget)target->release();if(retainSource)source->release();
    }
    static std::shared_ptr<State> create(AnimatedBase& a,AnimatedBase& b,GearAttributes attrs,const State* previous=nullptr) {
        if(&a==&b)throw std::invalid_argument("Gear endpoints must be distinct");gearValidate(attrs);
        if(!gearAttached(&a)||!gearAttached(&b))throw std::invalid_argument("Gear endpoints must be attached");
        auto* ba=gearBody(&a);auto* bb=gearBody(&b);
        int mode=attrs.mode.value_or(gear_Auto);
        if(mode==gear_Auto)mode=ba&&bb?gear_Physical:gear_Animated;
        auto& entries=registry();std::vector<std::shared_ptr<State>> live;
        for(auto it=entries.begin();it!=entries.end();) {auto p=it->lock();if(!p){it=entries.erase(it);continue;}if(p.get()!=previous && p->active)live.push_back(p);++it;}
        if(mode==gear_Physical)for(auto p:live)if(*p->attributes.mode==gear_Physical && ((p->source==&a&&p->target==&b)||(p->source==&b&&p->target==&a)))throw std::invalid_argument("Duplicate physical gear");
        if(mode==gear_Animated)for(auto p:live)if(*p->attributes.mode==gear_Animated && p->target==&b)throw std::invalid_argument("Gear target already has a driver");
        auto* ancestor=&a;
        for(size_t i=0;mode==gear_Animated && i<=live.size();++i){if(ancestor==&b)throw std::invalid_argument("Gear coupling cycle");auto found=std::find_if(live.begin(),live.end(),[&](auto p){return *p->attributes.mode==gear_Animated && p->target==ancestor;});if(found==live.end())break;ancestor=(*found)->source;}
        auto state=std::make_shared<State>(a,b);
        const double ratio=attrs.ratio.value_or(1), torque=attrs.maxTorque.value_or(INFINITY);
        if(mode==gear_Physical && ba && bb && (ba==bb || (ba->nativeBody() && ba->nativeBody()==bb->nativeBody())))throw std::invalid_argument("Gear endpoints refer to the same body");
        if(mode==gear_Physical && (!ba||!bb))throw std::invalid_argument("Physical gear requires two bodies");
        bool desiredBone=false;
#ifdef PDG_SPRITER_SUPPORT
        desiredBone=dynamic_cast<Bone*>(&b)!=nullptr;
#endif
        if(mode==gear_Animated && bb && !desiredBone)throw std::invalid_argument("Animated gear cannot overwrite a physical body; use its Bone desired pose or two physical endpoints");
        const double angleA=mode==gear_Physical?ba->getState().rotation:a.getRotation();
        const double angleB=mode==gear_Physical?bb->getState().rotation:b.getRotation();
        const double phase=attrs.phase.value_or(angleB-ratio*angleA);
        if(!std::isfinite(phase))throw std::invalid_argument("Gear phase is not representable");
        if(mode==gear_Physical && (!std::isfinite(1/ratio)||!std::isfinite(phase/ratio)||!std::isfinite((1/ratio)*(1/ratio))))throw std::invalid_argument("Physical gear ratio is not representable");
        if(mode==gear_Physical && ba->getMode()!=physicsBody_Dynamic && bb->getMode()!=physicsBody_Dynamic)throw std::invalid_argument("Physical gear needs a dynamic body");
        state->attributes.ratio=ratio;state->attributes.phase=phase;state->attributes.maxTorque=torque;state->attributes.mode=mode;
        if(mode==gear_Physical){auto& c=ba->createGear(*bb,1/ratio,phase/ratio);c.addRef();state->constraint=&c;c.setMaxForce(torque).setCollideBodies(true);}
        else {
            auto install=[&](AnimatedBase& endpoint) {auto* helper=new Helper(state);helper->addRef();try{endpoint.addAnimationHelper(helper);}catch(...){helper->release();throw;}helper->release();return helper;};
            state->sourceHelper=install(a);state->targetHelper=install(b);
        }
        entries.push_back(state);return state;
    }
};
Gear::Gear(AnimatedBase& a,AnimatedBase& b,const GearAttributes& attrs):mState(State::create(a,b,attrs)) {
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    INIT_SCRIPT_OBJECT(mGearScriptObj);
#endif
}
Gear::~Gear()=default;
GearAttributes Gear::getAttributes()const{if(!mState)throw std::logic_error("Gear is disposed");return mState->attributes;}
Gear& Gear::updateAttributes(const GearAttributes& patch){gearValidate(patch);auto a=getAttributes();if(patch.ratio)a.ratio=patch.ratio;if(patch.phase)a.phase=patch.phase;if(patch.maxTorque)a.maxTorque=patch.maxTorque;if(patch.mode)a.mode=patch.mode;return resetAttributes(a);}
Gear& Gear::resetAttributes(const GearAttributes& attrs){if(!mState)throw std::logic_error("Gear is disposed");if(!mState->endpointsUsable())throw std::logic_error("Gear endpoint was deleted");auto next=State::create(*mState->source,*mState->target,attrs,mState.get());next->usable=mState->usable;mState->active=false;mState=std::move(next);return *this;}
bool Gear::isActive()const{return mState && mState->active && mState->endpointsUsable() && gearAttached(mState->source) && gearAttached(mState->target) && (!mState->constraint || mState->constraint->isActive());}
std::string Gear::getError()const{if(mState && !mState->endpointsUsable())return "Gear endpoint was deleted";return mState?(mState->constraint && !mState->constraint->isActive()?"Physical gear is disconnected":mState->error):std::string();}
void Gear::retainEndpointLease(std::shared_ptr<void> lease,std::function<bool(bool,bool)> usable){mEndpointLease=std::move(lease);if(mState)mState->usable=std::move(usable);}
void Gear::dispose(){if(mState)mState->active=false;mState.reset();mEndpointLease.reset();}
Gear* gear(AnimatedBase& a,AnimatedBase& b,const GearAttributes& attrs){return new Gear(a,b,attrs);}
Gear* gearFromParameters(AnimatedBase* a,AnimatedBase* b,double ratio,double phase,double torque,int mode,bool capture) {
    if(!a||!b)throw std::invalid_argument("Expected two Animated endpoints");
    GearAttributes attrs;attrs.ratio=ratio;if(!capture)attrs.phase=phase;attrs.maxTorque=torque;attrs.mode=mode;return gear(*a,*b,attrs);
}
std::vector<double> Gear::scriptControl(int operation,const std::vector<double>& values) {
    if(operation==0){if(!values.empty())throw std::invalid_argument("Unexpected gear values");auto a=getAttributes();return {*a.ratio,*a.phase,*a.maxTorque,double(*a.mode)};}
    if(operation!=1 && operation!=2)throw std::invalid_argument("Unknown gear operation");
    if(values.size()!=8)throw std::invalid_argument("Invalid gear attribute packet");
    GearAttributes a;for(unsigned i=0;i<4;++i){double flag=values[2*i];if(flag!=0 && flag!=1)throw std::invalid_argument("Invalid gear attribute flag");if(!flag)continue;double v=values[2*i+1];if(i==0)a.ratio=v;else if(i==1)a.phase=v;else if(i==2)a.maxTorque=v;else{if(!std::isfinite(v)||v!=std::floor(v)||v<0||v>2)throw std::invalid_argument("Invalid gear mode");a.mode=int(v);}}
    if(operation==1)updateAttributes(a);else resetAttributes(a);return {};
}

}
