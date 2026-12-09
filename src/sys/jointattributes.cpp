#include "rig-profile.h"
#include "pdg/sys/jointattributes.h"
#include <algorithm>
#include <cmath>
#include <set>
#include <map>
#include <mutex>
#include <stdexcept>

namespace pdg {
namespace {
void jointFinite(double v) { if (!std::isfinite(v)) throw std::invalid_argument("Joint value must be finite"); }
void jointPositive(double v, bool unlimited = false) {
    if (std::isnan(v) || v < 0 || (!unlimited && !std::isfinite(v))) throw std::invalid_argument("Joint value must be nonnegative");
}
void jointPoint(const Point& p) { jointFinite(p.x); jointFinite(p.y); }
JointSlot makeSlot(const Vector& axis, double length) {
    jointPoint(axis); jointPositive(length);
    const double n = std::hypot(axis.x, axis.y);
    if (n == 0) throw std::invalid_argument("Slot direction must be nonzero");
    JointSlot s; s.axisX = axis.x/n; s.axisY = axis.y/n; s.length = length;
    s.motion.setLimits(0, length).setPosition(0); return s;
}
JointFrame compose(JointFrame a, JointFrame b) {
    const double c=std::cos(a.angle),s=std::sin(a.angle);
    return {a.x+c*b.x-s*b.y,a.y+s*b.x+c*b.y,a.angle+b.angle};
}
bool solve3(double a[3][3], double b[3], double x[3]) {
    for(int k=0;k<3;++k) {
        int p=k; for(int i=k+1;i<3;++i) if(std::abs(a[i][k])>std::abs(a[p][k])) p=i;
        if(std::abs(a[p][k])<1e-18) return false;
        for(int j=0;j<3;++j) std::swap(a[p][j],a[k][j]); std::swap(b[p],b[k]);
        const double d=a[k][k]; for(int j=k;j<3;++j) a[k][j]/=d; b[k]/=d;
        for(int i=0;i<3;++i) if(i!=k) {const double f=a[i][k];for(int j=k;j<3;++j)a[i][j]-=f*a[k][j];b[i]-=f*b[k];}
    }
    for(int i=0;i<3;++i)x[i]=b[i]; return true;
}
}
JiggleAttributes& JiggleAttributes::setLag(double value){jointPositive(value);lag=value;enabled=true;return *this;}
JiggleAttributes& JiggleAttributes::setTremor(double amplitude,double frequency){jointPositive(amplitude);jointPositive(frequency);tremor=amplitude;tremorFrequency=frequency;enabled=true;return *this;}
JiggleAttributes& JiggleAttributes::setImprecision(double amplitude,double rate){jointPositive(amplitude);jointPositive(rate);imprecision=amplitude;correctionRate=rate;enabled=true;return *this;}
JiggleAttributes& JiggleAttributes::setCorrectionRate(double value){jointPositive(value);correctionRate=value;return *this;}
JiggleAttributes& JiggleAttributes::setSeed(uint32_t value){seed=value;return *this;}
void JiggleAttributes::validate()const{for(auto value:{lag,tremor,tremorFrequency,imprecision,correctionRate})if(value)jointPositive(*value);if(seed && (!std::isfinite(*seed)||*seed<0||*seed>4294967295.0||*seed!=std::floor(*seed)))throw std::invalid_argument("Invalid jiggle seed");}
void JiggleAttributes::apply(const JiggleAttributes& patch){patch.validate();
#define FIELD(f) if(patch.f)f=patch.f;
    FIELD(lag) FIELD(tremor) FIELD(tremorFrequency) FIELD(imprecision) FIELD(correctionRate) FIELD(seed) FIELD(enabled)
#undef FIELD
}
JiggleAttributes JiggleAttributes::resolved()const{validate();auto result=*this;if(!result.lag)result.lag=0;if(!result.tremor)result.tremor=0;if(!result.tremorFrequency)result.tremorFrequency=8;if(!result.imprecision)result.imprecision=0;if(!result.correctionRate)result.correctionRate=4;if(!result.seed)result.seed=1;if(!result.enabled)result.enabled=false;return result;}
const JointSegment* JointAttributes::primaryMotion()const{
    for(const auto& segment:segments)if(segment.kind==joint_Pivot)return &segment;
    for(const auto& segment:segments)if(segment.kind==joint_Slide&&!segment.fixed)return &segment;
    return nullptr;
}
void JointAttributes::resolvePrimaryJiggle(){
    auto pending=jiggle.find("@primaryMotion");if(pending==jiggle.end())return;
    const auto* motion=primaryMotion();if(!motion)throw std::invalid_argument("Joint has no motion for jiggle");
    auto settings=pending->second;
    if(auto explicitSettings=jiggle.find(motion->id);explicitSettings!=jiggle.end())settings.apply(explicitSettings->second);
    jiggle.erase(pending);jiggle[motion->id]=settings;
}
JointAttributes& JointAttributes::setJiggle(const JiggleAttributes& settings,const std::string& coordinate){
    settings.validate();std::string selected=coordinate;
    if(selected.empty()){
        if(const auto* motion=primaryMotion())selected=motion->id;
        else if(nativeConstraint||std::any_of(segments.begin(),segments.end(),[](const auto& segment){return segment.kind>=0;}))throw std::invalid_argument("Joint has no motion for jiggle");
        else selected="@primaryMotion";
    }
    if(selected.size()>128||selected.find(char(0))!=std::string::npos)throw std::invalid_argument("Invalid jiggle coordinate");
    jiggle[selected].apply(settings);return *this;
}
std::optional<JiggleAttributes> JointAttributes::getJiggle(const std::string& coordinate)const{
    std::string selected=coordinate;std::optional<JiggleAttributes> result;
    if(selected.empty()){
        if(auto pending=jiggle.find("@primaryMotion");pending!=jiggle.end())result=pending->second;
        const auto* motion=primaryMotion();selected=motion?motion->id:"@primaryMotion";
    }
    if(auto found=jiggle.find(selected);found!=jiggle.end()){if(result)result->apply(found->second);else result=found->second;}
    return result;
}
JointMotionAttributes& JointMotionAttributes::setLimits(double a,double b) {jointFinite(a);jointFinite(b);if(a>b)throw std::invalid_argument("Unordered joint limits");minimum=a;maximum=b;return *this;}
JointMotionAttributes& JointMotionAttributes::clearLimits(){minimum=-INFINITY;maximum=INFINITY;return *this;}
JointMotionAttributes& JointMotionAttributes::setPosition(double v){jointFinite(v);initial=v;return *this;}
JointMotionAttributes& JointMotionAttributes::setSpring(double r,double k,double d){jointFinite(r);jointPositive(k);jointPositive(d);rest=r;stiffness=k;damping=d;return *this;}
JointMotionAttributes& JointMotionAttributes::disableSpring(){stiffness=0;return *this;}
JointMotionAttributes& JointMotionAttributes::setDamping(double v){jointPositive(v);damping=v;return *this;}
JointMotionAttributes& JointMotionAttributes::setFriction(double v){jointPositive(v);friction=v;return *this;}
JointMotionAttributes& JointMotionAttributes::setMotor(double v,double effort){jointFinite(v);jointPositive(effort);speed=v;motorEffort=effort;return *this;}
JointMotionAttributes& JointMotionAttributes::disableMotor(){motorEffort=0;return *this;}
JointMotionAttributes& JointMotionAttributes::setMaxEffort(double v){jointPositive(v,true);maxEffort=v;return *this;}
JointMotionAttributes& JointMotionAttributes::setRatchet(double s,double p){jointFinite(s);jointFinite(p);if(s==0)throw std::invalid_argument("Ratchet step must be nonzero");ratchetStep=s;ratchetPhase=p;return *this;}
JointMotionAttributes& JointMotionAttributes::disableRatchet(){ratchetStep=0;return *this;}
void JointMotionAttributes::validate(bool pivot) const {
    for(auto v:{initial,rest,speed,ratchetStep,ratchetPhase})if(v)jointFinite(*v);
    for(auto v:{stiffness,damping,friction})if(v)jointPositive(*v);
    if(maxEffort)jointPositive(*maxEffort,true);if(motorEffort)jointPositive(*motorEffort);
    if(pivot && speed && ratchetStep && motorEffort && *motorEffort>0 && *speed * *ratchetStep<0)throw std::invalid_argument("Motor drives against ratchet direction");
    if(minimum && (std::isnan(*minimum)||*minimum==INFINITY))throw std::invalid_argument("Invalid joint minimum");
    if(maximum && (std::isnan(*maximum)||*maximum==-INFINITY))throw std::invalid_argument("Invalid joint maximum");
    if(minimum && maximum && *minimum>*maximum)throw std::invalid_argument("Unordered joint limits");
    if(!pivot && ratchetStep && *ratchetStep!=0)throw std::invalid_argument("Ratchet requires a pivot");
    if(initial && ((minimum && *initial<*minimum)||(maximum && *initial>*maximum)))throw std::invalid_argument("Initial coordinate outside limits");
}
void JointMotionAttributes::apply(const JointMotionAttributes& p) {
#define FIELD(f) if(p.f)f=p.f;
    FIELD(minimum) FIELD(maximum) FIELD(initial) FIELD(rest) FIELD(stiffness) FIELD(damping)
    FIELD(friction) FIELD(speed) FIELD(maxEffort) FIELD(motorEffort) FIELD(ratchetStep) FIELD(ratchetPhase)
#undef FIELD
}
JointMotionAttributes JointMotionAttributes::resolved(bool fixed) const {
    auto r=*this;
    if(!r.minimum)r.minimum=fixed?0:-INFINITY;if(!r.maximum)r.maximum=fixed?0:INFINITY;
    if(!r.initial)r.initial=std::clamp(0.0,*r.minimum,*r.maximum);
    if(!r.rest)r.rest=*r.initial;if(!r.stiffness)r.stiffness=0;if(!r.damping)r.damping=0;
    if(!r.friction)r.friction=0;if(!r.maxEffort)r.maxEffort=INFINITY;if(!r.motorEffort)r.motorEffort=0;
    if(!r.ratchetStep)r.ratchetStep=0;if(!r.ratchetPhase)r.ratchetPhase=0;return r;
}
JointAttributes& JointAttributes::addFixed(const std::string& id,const Point& p,double angle){jointPoint(p);jointFinite(angle);JointSegment s;s.id=id;s.fixed=true;s.frame={p.x,p.y,angle};s.motion.setLimits(0,0).setPosition(0);segments.push_back(s);return *this;}
JointAttributes& JointAttributes::addSlide(const std::string& id,const Vector& axis,const SlideAttributes& m,const Point& origin,double angle){auto slot=makeSlot(axis,0);jointPoint(origin);jointFinite(angle);JointSegment s;s.id=id;s.frame={origin.x,origin.y,angle};s.axisX=slot.axisX;s.axisY=slot.axisY;s.motion=m;segments.push_back(s);return *this;}
JointAttributes& JointAttributes::addPivot(const std::string& id,const PivotMotionAttributes& m,double angle){jointFinite(angle);JointSegment s;s.id=id;s.kind=joint_Pivot;s.frame.angle=angle;s.motion=m;
    if(!primaryPivot() || primaryPivot()->kind==-1){auto pending=std::find_if(segments.begin(),segments.end(),[](const auto& old){return old.id=="@primaryPivot";});if(pending!=segments.end()){s.motion=pending->motion;s.motion.apply(m);segments.erase(pending);}}
    segments.push_back(s);return *this;}
JointAttributes& JointAttributes::setAnchorA(const Point& p){jointPoint(p);anchorA=p;return *this;}
JointAttributes& JointAttributes::setAnchorB(const Point& p){jointPoint(p);anchorB=p;return *this;}
JointAttributes& JointAttributes::setSlotA(const Vector& axis,double length){slotA=makeSlot(axis,length);return *this;}
JointAttributes& JointAttributes::setSlotB(const Vector& axis,double length){slotB=makeSlot(axis,length);return *this;}
JointAttributes& JointAttributes::clearSlotA(){slotA.reset();return *this;}
JointAttributes& JointAttributes::clearSlotB(){slotB.reset();return *this;}
JointAttributes& JointAttributes::setSlotAttributesA(const SlideAttributes& m){if(!slotA)return setSegmentAttributes("slotA",m);slotA->motion.apply(m);if(slotA->motion.minimum==-INFINITY&&slotA->motion.maximum==INFINITY){slotA->motion.minimum=0;slotA->motion.maximum=slotA->length;}return *this;}
JointAttributes& JointAttributes::setSlotAttributesB(const SlideAttributes& m){if(!slotB)return setSegmentAttributes("slotB",m);slotB->motion.apply(m);if(slotB->motion.minimum==-INFINITY&&slotB->motion.maximum==INFINITY){slotB->motion.minimum=0;slotB->motion.maximum=slotB->length;}return *this;}
JointAttributes& JointAttributes::setSegmentAttributes(const std::string& id,const JointMotionAttributes& m){for(auto& existing:segments)if(existing.id==id){existing.motion.apply(m);return *this;}JointSegment s;s.id=id;s.kind=-1;s.motion=m;segments.push_back(s);return *this;}
#define SETTER(name,field,unlimited) JointAttributes& JointAttributes::name(double v){jointPositive(v,unlimited);field=v;return *this;}
SETTER(setBreakForce,breakForce,false) SETTER(setBreakTorque,breakTorque,false)
SETTER(setMaxForce,maxForce,true) SETTER(setMaxTorque,maxTorque,true)
#undef SETTER
JointAttributes& JointAttributes::setCollideBodies(bool v){collideBodies=v;return *this;}
void JointAttributes::validate(bool creation) const {
    if(boneAttributes)BoneJointAttributes(*this).validate();
    for(const auto& [coordinate,settings]:jiggle){settings.validate();if(creation){auto found=std::find_if(segments.begin(),segments.end(),[&](const auto& segment){return (coordinate=="@primaryMotion"?&segment==primaryMotion():segment.id==coordinate)&&!segment.fixed;});if(found==segments.end()&&!(coordinate=="slotA"&&slotA)&&!(coordinate=="slotB"&&slotB))throw std::invalid_argument("Unknown jiggle coordinate");if(nativeConstraint)throw std::invalid_argument("Exact Chipmunk primitives do not have desired-motion coordinates");}}
    if(nativeConstraint) {
        const auto& n=*nativeConstraint;
        if(n.size()!=10 || n[0]!=std::floor(n[0]) || n[0]<1 || n[0]>10)throw std::invalid_argument("Invalid native constraint packet");
        for(double v:n)jointFinite(v);
        const int t=int(n[0]);
        if(t==5 && n[7]<0)throw std::invalid_argument("Negative constraint distance");
        if((t==2 || t==7) && n[7]>n[8])throw std::invalid_argument("Unordered native limits");
        if(t==2 && n[7]<0)throw std::invalid_argument("Negative slide distance");
        if(t==4 && n[1]==n[5] && n[2]==n[6])throw std::invalid_argument("Degenerate groove");
        if((t==5 || t==6) && (n[8]<0 || n[9]<0))throw std::invalid_argument("Negative spring response");
        if((t==8 || t==9) && n[7]==0)throw std::invalid_argument("Zero native interval or ratio");
    }
    if(creation && (segments.empty() || segments.size()>5))throw std::invalid_argument("Joint path requires one to five segments");
    std::set<std::string> ids;int previous=-1,pivots=0;
    for(const auto& s:segments) {
        if(s.id.empty()||s.id.size()>128||s.id.find(char(0))!=std::string::npos||s.id=="closure"||s.id=="ik"||s.id=="@primaryMotion"||(s.id=="@primaryPivot"&&s.kind!=-1)||(creation && (s.id=="slotA"||s.id=="slotB"))||!ids.insert(s.id).second)throw std::invalid_argument("Invalid or duplicate joint segment ID");
        if(creation && (s.kind<0 || s.kind>1 || s.kind==previous))throw std::invalid_argument("Joint path must alternate slides and pivots");
        if(s.kind==joint_Pivot){if((s.axisX!=1 && s.axisX!=-1)||s.axisY!=0)throw std::invalid_argument("Invalid pivot direction");++pivots;}previous=s.kind;
        jointFinite(s.frame.x);jointFinite(s.frame.y);jointFinite(s.frame.angle);
        if(s.kind==joint_Slide && std::abs(std::hypot(s.axisX,s.axisY)-1)>1e-6)throw std::invalid_argument("Slide axis must be normalized");
        s.motion.validate(s.kind!=joint_Slide);
        if(s.fixed && (!s.motion.minimum || !s.motion.maximum || *s.motion.minimum!=0 || *s.motion.maximum!=0))throw std::invalid_argument("Fixed slide cannot acquire travel");
    }
    if(creation && pivots>2)throw std::invalid_argument("Joint path supports at most two pivots");
    if(anchorA)jointPoint(*anchorA);if(anchorB)jointPoint(*anchorB);
    for(auto slot:{slotA,slotB})if(slot) {
        jointPositive(slot->length);if(std::abs(std::hypot(slot->axisX,slot->axisY)-1)>1e-6)throw std::invalid_argument("Slot axis must be normalized");
        slot->motion.validate(false);auto m=slot->motion.resolved();
        if(*m.minimum<0 || *m.maximum>slot->length)throw std::invalid_argument("Slot limits exceed track");
    }
    if(creation && ((slotA && slotA->length>0 && segments.front().kind!=joint_Pivot)||(slotB && slotB->length>0 && segments.back().kind!=joint_Pivot)))throw std::invalid_argument("Endpoint slots must adjoin a pivot");
    for(auto v:{breakForce,breakTorque})if(v)jointPositive(*v);
    for(auto v:{maxForce,maxTorque})if(v)jointPositive(*v,true);
}
// Empty angle patches carry a reserved target until applied to a concrete path.
// Complete definitions and runtime state keep limits only on the actual pivot.
const JointSegment* JointAttributes::primaryPivot()const {
    for(const auto& segment:segments)if(segment.kind==joint_Pivot)return &segment;
    for(const auto& segment:segments)if(segment.kind==-1&&segment.id=="@primaryPivot")return &segment;
    return nullptr;
}
JointAttributes& JointAttributes::setPrimaryPivotAttributes(const JointMotionAttributes& motion){
    if(const auto* pivot=primaryPivot())return setSegmentAttributes(pivot->id,motion);
    if(nativeConstraint || std::any_of(segments.begin(),segments.end(),[](const auto& segment){return segment.kind>=0;}))throw std::logic_error("Joint has no angular pivot");
    return setSegmentAttributes("@primaryPivot",motion);
}
JointAttributes& JointAttributes::setAngleLimits(double minimum,double maximum) {
    return setPrimaryPivotAttributes(PivotMotionAttributes().setLimits(minimum,maximum));
}
JointAttributes fixedJoint(const Point& offset,double angle) { return JointAttributes().addFixed("fixed",offset,angle); }
JointAttributes slideJoint(const Vector& axis,const SlideAttributes& motion,const Point& origin,double angle) { return JointAttributes().addSlide("slide",axis,motion,origin,angle); }
JointAttributes hingeJoint(const Point& a,const Point& b,const PivotMotionAttributes& motion,double angle) { return JointAttributes().addPivot("hinge",motion,angle).setAnchorA(a).setAnchorB(b); }
JointAttributes armJoint(const Point& arm,const PivotMotionAttributes& motion,const Point& a,double angle) { return JointAttributes().addPivot("hinge",motion).addFixed("arm",arm,angle).setAnchorA(a); }
JointAttributes grooveJoint(const Point& start,const Vector& axis,double length,const Point& b,const SlideAttributes& travel,const PivotMotionAttributes& motion) { return hingeJoint(start,b,motion).setSlotA(axis,length).setSlotAttributesA(travel); }
JointAttributes swivelJoint(double length,const Point& a,const Point& b,const PivotMotionAttributes& ma,const PivotMotionAttributes& mb) { jointFinite(length);if(length<=0)throw std::invalid_argument("Swivel length must be positive");return JointAttributes().addPivot("pivotA",ma).addFixed("connector",Point(length,0)).addPivot("pivotB",mb).setAnchorA(a).setAnchorB(b); }
JointAttributes slideSwivelJoint(const SlideAttributes& extension,const Point& a,const Point& b,const PivotMotionAttributes& ma,const PivotMotionAttributes& mb) { if(!extension.getMinimum() || *extension.getMinimum()<=0)throw std::invalid_argument("Swivel extension needs a positive minimum");return JointAttributes().addPivot("pivotA",ma).addSlide("extension",Vector(1,0),extension).addPivot("pivotB",mb).setAnchorA(a).setAnchorB(b); }
JointAttributes grooveSwivelJoint(double length,const Point& start,const Vector& axis,double track,const Point& b,const SlideAttributes& travel,const PivotMotionAttributes& ma,const PivotMotionAttributes& mb) { return swivelJoint(length,start,b,ma,mb).setSlotA(axis,track).setSlotAttributesA(travel); }
JointAttributes JointAttributes::resolved() const {
    detail::RigProfile::Scope profile(detail::RigProfile::AttributeResolve);
    validate();auto r=*this;r.resolvePrimaryJiggle();
    if(!r.anchorA)r.anchorA=Point();if(!r.anchorB)r.anchorB=Point();
    if(!r.breakForce)r.breakForce=0;if(!r.breakTorque)r.breakTorque=0;
    if(!r.maxForce)r.maxForce=INFINITY;if(!r.maxTorque)r.maxTorque=INFINITY;
    if(!r.collideBodies)r.collideBodies=false;
    for(auto& s:r.segments)s.motion=s.motion.resolved(s.fixed);
    if(r.slotA)r.slotA->motion=r.slotA->motion.resolved();if(r.slotB)r.slotB->motion=r.slotB->motion.resolved();
    if(r.boneAttributes){if(!r.twistLimitsEnabled)r.twistLimitsEnabled=false;if(!r.twistChainEnabled)r.twistChainEnabled=false;if(!r.twistWeight)r.twistWeight=1;if(!r.twistStiffness)r.twistStiffness=1;if(!r.twistBreakTorque)r.twistBreakTorque=0;}
    for(auto& [coordinate,settings]:r.jiggle)settings=settings.resolved();
    r.validate();return r;
}
JointAttributes JointAttributes::patched(const JointAttributes& p) const {
    p.validate(false);auto r=*this;
    if(p.anchorA||p.anchorB||p.slotA||p.slotB)throw std::invalid_argument("Attachment edits require resetAttributes");
    for(const auto& s:p.segments) {
        if(s.id=="slotA"||s.id=="slotB") {auto& slot=s.id=="slotA"?r.slotA:r.slotB;if(!slot||s.kind!=-1||s.motion.initial)throw std::invalid_argument("Invalid slot tuning patch");slot->motion.apply(s.motion);if(slot->motion.minimum==-INFINITY&&slot->motion.maximum==INFINITY){slot->motion.minimum=0;slot->motion.maximum=slot->length;}const auto initial=slot->motion.initial;slot->motion.initial.reset();slot->motion.validate(false);slot->motion.initial=std::clamp(initial.value_or(0),*slot->motion.minimum,*slot->motion.maximum);continue;}
        auto i=std::find_if(r.segments.begin(),r.segments.end(),[&](const auto& old){return s.id=="@primaryPivot"?old.kind==joint_Pivot:old.id==s.id;});
        if(i==r.segments.end() || s.kind!=-1 || s.motion.initial)throw std::invalid_argument("Tuning patch cannot change path or initial state");
        i->motion.apply(s.motion);
        // Validate the new limits independently of creation's initial value.
        const auto initial=i->motion.initial;i->motion.initial.reset();
        i->motion.validate(i->kind==joint_Pivot);
        i->motion.initial=std::clamp(initial.value_or(0),i->motion.minimum.value_or(-INFINITY),i->motion.maximum.value_or(INFINITY));
    }
#define FIELD(f) if(p.f)r.f=p.f;
    FIELD(minimumTwist) FIELD(maximumTwist) FIELD(twistLimitsEnabled) FIELD(twistChainEnabled) FIELD(twistWeight) FIELD(twistStiffness) FIELD(twistBreakTorque) FIELD(nativeConstraint) FIELD(breakForce) FIELD(breakTorque) FIELD(maxForce) FIELD(maxTorque) FIELD(collideBodies)
#undef FIELD
    if(p.boneAttributes)r.boneAttributes=true;
    for(const auto& [coordinate,settings]:p.jiggle){
        const auto* primary=coordinate=="@primaryMotion"?r.primaryMotion():nullptr;
        if(coordinate=="@primaryMotion"&&!primary)throw std::invalid_argument("Joint has no motion for jiggle");
        r.jiggle[primary?primary->id:coordinate].apply(settings);
    }
    r.validate();return r;
}

std::vector<double> JointAttributes::encode() const {
    std::vector<double> v{5};
    auto optional=[&](std::optional<double> x){v.push_back(x?1:0);if(x)v.push_back(*x);};
    auto point=[&](std::optional<Point> x){v.push_back(x?1:0);if(x){v.push_back(x->x);v.push_back(x->y);}};
    auto motion=[&](const JointMotionAttributes& m){for(auto x:{m.minimum,m.maximum,m.initial,m.rest,m.stiffness,m.damping,m.friction,m.speed,m.maxEffort,m.ratchetStep,m.ratchetPhase,m.motorEffort})optional(x);};
    point(anchorA);point(anchorB);
    for(auto s:{slotA,slotB}){v.push_back(s?1:0);if(s){v.insert(v.end(),{s->axisX,s->axisY,s->length});motion(s->motion);}}
    for(auto x:{breakForce,breakTorque,maxForce,maxTorque})optional(x);
    optional(collideBodies?std::optional<double>(*collideBodies?1:0):std::nullopt);
    v.push_back(segments.size());
    for(auto s:segments){v.push_back(s.id.size());for(unsigned char c:s.id)v.push_back(c);v.insert(v.end(),{double(s.kind),s.frame.x,s.frame.y,s.frame.angle,s.axisX,s.axisY,s.fixed?1.0:0.0});motion(s.motion);}
    v.push_back(nativeConstraint?1:0);if(nativeConstraint)v.insert(v.end(),nativeConstraint->begin(),nativeConstraint->end());v.push_back(boneAttributes?1:0);if(boneAttributes){for(auto x:{std::optional<double>{},std::optional<double>{},minimumTwist,maximumTwist,twistWeight,twistStiffness,twistBreakTorque})optional(x);for(auto flag:{std::optional<bool>{},twistLimitsEnabled,twistChainEnabled})optional(flag?std::optional<double>(*flag?1:0):std::nullopt);}
    v.push_back(jiggle.size());for(const auto& [coordinate,settings]:jiggle){v.push_back(coordinate.size());for(unsigned char c:coordinate)v.push_back(c);for(auto value:{settings.lag,settings.tremor,settings.tremorFrequency,settings.imprecision,settings.correctionRate,settings.seed})optional(value);optional(settings.enabled?std::optional<double>(*settings.enabled?1:0):std::nullopt);}
    return v;
}
static void importLegacyAngles(JointAttributes&,std::optional<double>,std::optional<double>,std::optional<bool>);
JointAttributes JointAttributes::decode(const std::vector<double>& v) {
    size_t p=0;auto number=[&](){if(p==v.size()||std::isnan(v[p]))throw std::invalid_argument("Invalid joint packet");return v[p++];};
    auto integer=[&](int min,int max){auto n=number();if(!std::isfinite(n)||n!=std::floor(n)||n<min||n>max)throw std::invalid_argument("Invalid joint packet integer");return int(n);};
    auto optional=[&]()->std::optional<double>{if(!integer(0,1))return {};return number();};
    auto point=[&]()->std::optional<Point>{if(!integer(0,1))return {};double x=number(),y=number();jointFinite(x);jointFinite(y);return Point(x,y);};
    int version=integer(1,5);
    auto motion=[&](){JointMotionAttributes m;m.minimum=optional();m.maximum=optional();m.initial=optional();m.rest=optional();m.stiffness=optional();m.damping=optional();m.friction=optional();m.speed=optional();m.maxEffort=optional();m.ratchetStep=optional();m.ratchetPhase=optional();if(version>=2)m.motorEffort=optional();return m;};
    JointAttributes a;a.anchorA=point();a.anchorB=point();
    for(auto* s:{&a.slotA,&a.slotB})if(integer(0,1)){JointSlot t;t.axisX=number();t.axisY=number();t.length=number();t.motion=motion();*s=t;}
    a.breakForce=optional();a.breakTorque=optional();a.maxForce=optional();a.maxTorque=optional();auto c=optional();if(c){if(*c!=0&&*c!=1)throw std::invalid_argument("Invalid collision flag");a.collideBodies=*c==1;}
    int n=integer(0,5);for(int i=0;i<n;++i){JointSegment s;int bytes=integer(1,128);for(int k=0;k<bytes;++k)s.id+=char(integer(0,255));s.kind=integer(-1,1);s.frame={number(),number(),number()};s.axisX=number();s.axisY=number();s.fixed=integer(0,1);s.motion=motion();a.segments.push_back(s);}
    if(version>=3 && integer(0,1)){std::vector<double> packet;for(int i=0;i<10;++i)packet.push_back(number());a.nativeConstraint=std::move(packet);}
    if(version>=4 && integer(0,1)){a.boneAttributes=true;auto minimumAngle=optional(),maximumAngle=optional();std::optional<bool> angleLimitsEnabled;a.minimumTwist=optional();a.maximumTwist=optional();a.twistWeight=optional();a.twistStiffness=optional();a.twistBreakTorque=optional();for(auto* flag:{&angleLimitsEnabled,&a.twistLimitsEnabled,&a.twistChainEnabled}){auto value=optional();if(value){if(*value!=0&&*value!=1)throw std::invalid_argument("Invalid bone attribute boolean");*flag=*value!=0;}}importLegacyAngles(a,minimumAngle,maximumAngle,angleLimitsEnabled);}
    if(version>=5){auto count=integer(0,5);while(count--){std::string coordinate;auto length=integer(1,128);while(length--)coordinate+=char(integer(0,255));JiggleAttributes settings;settings.lag=optional();settings.tremor=optional();settings.tremorFrequency=optional();settings.imprecision=optional();settings.correctionRate=optional();settings.seed=optional();auto flag=optional();if(flag){if(*flag!=0&&*flag!=1)throw std::invalid_argument("Invalid jiggle enabled flag");settings.enabled=*flag!=0;}if(!a.jiggle.emplace(coordinate,settings).second)throw std::invalid_argument("Duplicate jiggle coordinate");}}
    if(p!=v.size())throw std::invalid_argument("Trailing joint packet values");a.validate(false);return a;
}

std::optional<double> JointAttributes::getMinimumAngle()const{const auto* pivot=primaryPivot();return pivot?pivot->motion.getMinimum():std::nullopt;}
std::optional<double> JointAttributes::getMaximumAngle()const{const auto* pivot=primaryPivot();return pivot?pivot->motion.getMaximum():std::nullopt;}
std::optional<bool> JointAttributes::getAngleLimitsEnabled()const{auto lo=getMinimumAngle(),hi=getMaximumAngle();if(!lo&&!hi)return {};return (lo&&std::isfinite(*lo))||(hi&&std::isfinite(*hi));}
JointAttributes& JointAttributes::clearAngleLimits(){return setPrimaryPivotAttributes(PivotMotionAttributes().clearLimits());}
// Versions 1 and 4 carried a second set of bone angular fields. Import only
// when the canonical coordinate has no bounds; modern packets use segments.
static void importLegacyAngles(JointAttributes& a,std::optional<double> lo,std::optional<double> hi,std::optional<bool> enabled){
    if(a.getMinimumAngle()||a.getMaximumAngle())return;
    if(enabled&&!*enabled)a.clearAngleLimits();
    else if(lo&&hi)a.setAngleLimits(*lo,*hi);
    else if(lo||hi||enabled.value_or(false))throw std::invalid_argument("Missing bone angle limits");
}
BoneJointAttributes& BoneJointAttributes::setTwistLimits(double lo,double hi){JointMotionAttributes().setLimits(lo,hi);minimumTwist=lo;maximumTwist=hi;twistLimitsEnabled=true;return *this;}
BoneJointAttributes& BoneJointAttributes::clearTwistLimits(){twistLimitsEnabled=false;return *this;}
BoneJointAttributes& BoneJointAttributes::setTwistChain(double weight,double stiffness){jointPositive(weight);jointFinite(stiffness);if(stiffness<=0||!std::isfinite(weight/stiffness)||!std::isfinite(1/stiffness))throw std::invalid_argument("Invalid twist chain stiffness");twistWeight=weight;twistStiffness=stiffness;twistChainEnabled=true;return *this;}
BoneJointAttributes& BoneJointAttributes::clearTwistChain(){twistChainEnabled=false;return *this;}
BoneJointAttributes& BoneJointAttributes::setTwistBreakTorque(double torque){jointPositive(torque);twistBreakTorque=torque;return *this;}
void BoneJointAttributes::validate()const{for(auto v:{minimumTwist,maximumTwist})if(v){jointFinite(*v);if(std::abs(*v)>std::numeric_limits<float>::max())throw std::invalid_argument("Bone limit exceeds pose precision");}
    if(minimumTwist && maximumTwist && *minimumTwist>*maximumTwist)throw std::invalid_argument("Invalid twist limits");
    if(twistWeight)jointPositive(*twistWeight);if(twistStiffness){jointFinite(*twistStiffness);if(*twistStiffness<=0||!std::isfinite(1/ *twistStiffness))throw std::invalid_argument("Invalid twist stiffness");}if(twistBreakTorque)jointPositive(*twistBreakTorque);
    if(twistWeight && twistStiffness && !std::isfinite(*twistWeight / *twistStiffness))throw std::invalid_argument("Invalid twist weighting");
}
std::vector<double> BoneJointAttributes::encode()const{return JointAttributes::encode();}
std::vector<double> BoneJointAttributes::encodeLegacy()const{std::vector<double> out{1};auto value=[&](std::optional<double> v){out.push_back(v?1:0);if(v)out.push_back(*v);};for(auto v:{getAngleLimitsEnabled().value_or(false)?getMinimumAngle():std::nullopt,getAngleLimitsEnabled().value_or(false)?getMaximumAngle():std::nullopt,minimumTwist,maximumTwist,twistWeight,twistStiffness,twistBreakTorque})value(v);for(auto b:{getAngleLimitsEnabled(),twistLimitsEnabled,twistChainEnabled})value(b?std::optional<double>(*b?1:0):std::nullopt);return out;}
BoneJointAttributes BoneJointAttributes::decode(const std::vector<double>& values){if(!values.empty()&&values[0]==1)return decodeLegacy(values);auto a=JointAttributes::decode(values);return BoneJointAttributes(a);}
BoneJointAttributes BoneJointAttributes::decodeLegacy(const std::vector<double>& values){size_t i=0;auto value=[&]()->std::optional<double>{if(i==values.size()||(values[i]!=0&&values[i]!=1))throw std::invalid_argument("Invalid bone attribute packet");if(!values[i++])return {};if(i==values.size()||!std::isfinite(values[i]))throw std::invalid_argument("Invalid bone attribute value");return values[i++];};if(values.empty()||values[i++]!=1)throw std::invalid_argument("Invalid bone attribute version");BoneJointAttributes a;auto minimumAngle=value(),maximumAngle=value();std::optional<bool> angleLimitsEnabled;a.minimumTwist=value();a.maximumTwist=value();a.twistWeight=value();a.twistStiffness=value();a.twistBreakTorque=value();for(auto* b:{&angleLimitsEnabled,&a.twistLimitsEnabled,&a.twistChainEnabled}){auto v=value();if(v){if(*v!=0&&*v!=1)throw std::invalid_argument("Invalid bone attribute flag");*b=*v==1;}}if(i!=values.size())throw std::invalid_argument("Trailing bone attribute data");importLegacyAngles(a,minimumAngle,maximumAngle,angleLimitsEnabled);a.validate();return a;}

JointPath::JointPath(const JointAttributes& a):mAttributes(a.resolved()) {
    auto append=[&](const std::string& id,JointMotionAttributes m,bool angular){if(*m.minimum!=*m.maximum){mIds.push_back(id);mMotions.push_back(m);mAngular.push_back(angular);}};
    if(mAttributes.slotA)append("slotA",mAttributes.slotA->motion,false);
    for(const auto& s:mAttributes.segments)append(s.id,s.motion,s.kind==joint_Pivot);
    if(mAttributes.slotB)append("slotB",mAttributes.slotB->motion,false);
}
std::vector<double> JointPath::initialCoordinates() const {std::vector<double> q;for(const auto& m:mMotions)q.push_back(*m.initial);return q;}
JointFrame JointPath::evaluate(const std::vector<double>& q) const {
    if(q.size()!=coordinateCount())throw std::invalid_argument("Incorrect joint coordinate count");
    for(auto v:q)jointFinite(v);
    size_t index=0;auto value=[&](const JointMotionAttributes& m){return *m.minimum==*m.maximum?*m.minimum:q[index++];};
    auto a=*mAttributes.anchorA,b=*mAttributes.anchorB;double bx=b.x,by=b.y;JointFrame f{a.x,a.y,0};
    if(mAttributes.slotA){const auto& s=*mAttributes.slotA;const double v=value(s.motion);f.x+=s.axisX*v;f.y+=s.axisY*v;}
    for(const auto& s:mAttributes.segments){const double v=value(s.motion);auto t=s.frame;if(s.kind==joint_Pivot)t.angle+=s.axisX*v;else{t.x+=s.axisX*v;t.y+=s.axisY*v;}f=compose(f,t);}
    if(mAttributes.slotB){const auto& s=*mAttributes.slotB;const double v=value(s.motion);bx+=s.axisX*v;by+=s.axisY*v;}
    auto result=compose(f,{-bx,-by,0});jointFinite(result.x);jointFinite(result.y);jointFinite(result.angle);return result;
}
std::vector<std::array<double,3>> JointPath::jacobian(const std::vector<double>& q) const {
    const auto endpoint=evaluate(q); // Validate input and include the B anchor/slot.
    std::vector<std::array<double,3>> j(q.size());
    size_t index=0;
    auto value=[&](const JointMotionAttributes& motion) {
        return *motion.minimum==*motion.maximum?*motion.minimum:q[index++];
    };
    auto a=*mAttributes.anchorA;
    JointFrame frame{a.x,a.y,0};
    if(mAttributes.slotA) {
        const auto& slot=*mAttributes.slotA;const size_t column=index;const double v=value(slot.motion);
        if(index!=column)j[column]={slot.axisX,slot.axisY,0};
        frame.x+=slot.axisX*v;frame.y+=slot.axisY*v;
    }
    for(const auto& segment:mAttributes.segments) {
        const size_t column=index;const double v=value(segment.motion);
        auto local=segment.frame;
        const double c=std::cos(frame.angle),s=std::sin(frame.angle);
        if(segment.kind==joint_Pivot) {
            if(index!=column)j[column]={frame.x+c*local.x-s*local.y,
                                      frame.y+s*local.x+c*local.y,segment.axisX};
            local.angle+=segment.axisX*v;
        } else {
            if(index!=column)j[column]={c*segment.axisX-s*segment.axisY,
                                      s*segment.axisX+c*segment.axisY,0};
            local.x+=segment.axisX*v;local.y+=segment.axisY*v;
        }
        frame=compose(frame,local);
    }
    if(mAttributes.slotB) {
        const auto& slot=*mAttributes.slotB;const size_t column=index;value(slot.motion);
        const double c=std::cos(frame.angle),s=std::sin(frame.angle);
        if(index!=column)j[column]={-c*slot.axisX+s*slot.axisY,-s*slot.axisX-c*slot.axisY,0};
    }
    // A pivot's derivative is the perpendicular radius from its center to the
    // final endpoint. Slides contribute their axis in the parent's frame.
    for(auto& column:j)if(column[2]!=0) {
        const double x=column[0],y=column[1],axis=column[2];
        column[0]=-axis*(endpoint.y-y);column[1]=axis*(endpoint.x-x);
    }
    return j;
}
namespace {
std::map<std::string,JointIKSolvers::Solver>& jointIKRegistry(){static std::map<std::string,JointIKSolvers::Solver> registry;return registry;}
std::map<std::string,JointIKSolvers::ChainSolver>& jointChainRegistry(){static std::map<std::string,JointIKSolvers::ChainSolver> registry;return registry;}
std::mutex& jointIKMutex(){static std::mutex mutex;return mutex;}
}
void JointIKSolvers::registerSolver(const std::string& id,Solver solver){if(id.empty()||id=="pdg.dls.v1"||!solver)throw std::invalid_argument("Invalid IK solver registration");std::lock_guard<std::mutex>lock(jointIKMutex());if(!jointIKRegistry().emplace(id,std::move(solver)).second)throw std::invalid_argument("Duplicate IK solver registration");}
void JointIKSolvers::registerChainSolver(const std::string& id,ChainSolver solver){if(id.empty()||id=="pdg.dls.v1"||!solver)throw std::invalid_argument("Invalid chain solver registration");std::lock_guard<std::mutex>lock(jointIKMutex());if(!jointChainRegistry().emplace(id,std::move(solver)).second)throw std::invalid_argument("Duplicate chain solver registration");}
void JointIKSolvers::validateChainSolver(const std::string& id){if(id!="pdg.dls.v1"){std::lock_guard<std::mutex>lock(jointIKMutex());if(!jointChainRegistry().count(id))throw std::invalid_argument("Unregistered chain IK implementation");}}
JointIKSolvers& JointIKSolvers::select(const std::string& id){if(id!="pdg.dls.v1"){std::lock_guard<std::mutex>lock(jointIKMutex());if(!jointIKRegistry().count(id))throw std::invalid_argument("Unregistered IK solver");}mImplementation=id;return *this;}
JointIKSolvers& JointIKSolvers::reset(){mImplementation="pdg.dls.v1";return *this;}
JointIKResult JointPath::solveIK(const JointFrame& target,const JointIKOptions& options,const std::vector<double>& seed) const {
    detail::RigProfile::Scope profile(detail::RigProfile::PathIK);
    jointFinite(target.x);jointFinite(target.y);jointFinite(target.angle);
    if(options.maxIterations<1||options.maxIterations>10000||!std::isfinite(options.tolerance)||options.tolerance<=0||!std::isfinite(options.regularization)||options.regularization<=0)throw std::invalid_argument("Invalid joint IK options");
    if(solvers.mImplementation!="pdg.dls.v1") {
        JointIKSolvers::Solver solver;{std::lock_guard<std::mutex>lock(jointIKMutex());solver=jointIKRegistry().at(solvers.mImplementation);}
        auto result=solver(*this,target,options,seed);
        result.frame=evaluate(result.coordinates);
        for(size_t i=0;i<result.coordinates.size();++i)if(result.coordinates[i]<*mMotions[i].minimum||result.coordinates[i]>*mMotions[i].maximum)throw std::runtime_error("Custom IK solver exceeded joint limits");
        result.positionError=std::hypot(target.x-result.frame.x,target.y-result.frame.y);result.angleError=target.angle-result.frame.angle;
        result.converged=result.positionError<=options.tolerance && (!options.matchOrientation||std::abs(result.angleError)<=options.tolerance);return result;
    }
    JointIKResult result;result.coordinates=seed.empty()?initialCoordinates():seed;evaluate(result.coordinates);
    auto& q=result.coordinates;for(size_t i=0;i<q.size();++i)q[i]=std::clamp(q[i],*mMotions[i].minimum,*mMotions[i].maximum);
    for(int k=0;k<options.maxIterations;++k){result.frame=evaluate(q);double e[3]={target.x-result.frame.x,target.y-result.frame.y,options.matchOrientation?target.angle-result.frame.angle:0};
        result.positionError=std::hypot(e[0],e[1]);result.angleError=target.angle-result.frame.angle;result.iterations=k;
        if(result.positionError<=options.tolerance && (!options.matchOrientation||std::abs(e[2])<=options.tolerance)){result.converged=true;break;}
        auto j=jacobian(q);double a[3][3]{};for(auto col:j){if(!options.matchOrientation)col[2]=0;for(int r=0;r<3;++r)for(int c=0;c<3;++c)a[r][c]+=col[r]*col[c];}
        for(int r=0;r<3;++r)a[r][r]+=options.regularization;double x[3]{};if(!solve3(a,e,x))break;
        double norm=0;std::vector<double> dq(q.size());for(size_t i=0;i<q.size();++i){dq[i]=j[i][0]*x[0]+j[i][1]*x[1]+(options.matchOrientation?j[i][2]*x[2]:0);norm=std::max(norm,std::abs(dq[i]));}
        const double scale=norm>1?1/norm:1;bool moved=false;
        for(size_t i=0;i<q.size();++i){const double candidate=q[i]+scale*dq[i],next=std::clamp(candidate,*mMotions[i].minimum,*mMotions[i].maximum);result.limited|=next!=candidate;moved|=std::abs(next-q[i])>1e-12;q[i]=next;}if(!moved)break;
    }
    result.frame=evaluate(q);result.positionError=std::hypot(target.x-result.frame.x,target.y-result.frame.y);result.angleError=target.angle-result.frame.angle;
    result.converged=result.positionError<=options.tolerance && (!options.matchOrientation||std::abs(result.angleError)<=options.tolerance);
    auto j=jacobian(q);std::vector<std::array<double,3>> basis;
    for(auto v:j){for(auto b:basis){double dot=v[0]*b[0]+v[1]*b[1]+v[2]*b[2];for(int r=0;r<3;++r)v[r]-=dot*b[r];}double n=std::hypot(std::hypot(v[0],v[1]),v[2]);if(n>1e-7){for(auto& x:v)x/=n;basis.push_back(v);}}result.rank=basis.size();return result;
}
JointChainIKResult solveJointChainIK(const std::vector<JointAttributes>& definitions,const JointFrame& root,const JointFrame& target,const JointIKOptions& options,const std::vector<std::vector<double>>& seed){
    if(definitions.empty()||definitions.size()>64||(!seed.empty()&&seed.size()!=definitions.size()))throw std::invalid_argument("Invalid joint IK chain");
    for(const auto& definition:definitions)if(definition.getNativeConstraint())throw std::logic_error("Exact Chipmunk primitives do not expose mechanical IK geometry");
    jointFinite(root.x);jointFinite(root.y);jointFinite(root.angle);jointFinite(target.x);jointFinite(target.y);jointFinite(target.angle);
    if(options.maxIterations<1||options.maxIterations>10000||!std::isfinite(options.tolerance)||options.tolerance<=0||!std::isfinite(options.regularization)||options.regularization<=0)throw std::invalid_argument("Invalid chain IK options");
    std::vector<JointPath> paths;std::vector<JointMotionAttributes> motions;std::vector<size_t> offsets;std::vector<double> q;
    for(size_t i=0;i<definitions.size();++i){paths.emplace_back(definitions[i]);offsets.push_back(q.size());auto values=seed.empty()?paths.back().initialCoordinates():seed[i];paths.back().evaluate(values);q.insert(q.end(),values.begin(),values.end());const auto& m=paths.back().motions();motions.insert(motions.end(),m.begin(),m.end());}
    auto evaluate=[&](const std::vector<double>& v,std::vector<JointFrame>* frames=nullptr){JointFrame f=root;for(size_t i=0;i<paths.size();++i){std::vector<double> local(v.begin()+offsets[i],v.begin()+offsets[i]+paths[i].coordinateCount());f=compose(f,paths[i].evaluate(local));jointFinite(f.x);jointFinite(f.y);jointFinite(f.angle);if(frames)frames->push_back(f);}return f;};
    if(options.implementation!="pdg.dls.v1"){
        JointIKSolvers::ChainSolver solver;{std::lock_guard<std::mutex>lock(jointIKMutex());auto it=jointChainRegistry().find(options.implementation);if(it==jointChainRegistry().end())throw std::invalid_argument("Unregistered chain IK implementation");solver=it->second;}
        auto result=solver(definitions,root,target,options,seed);if(result.coordinates.size()!=paths.size())throw std::runtime_error("Custom chain IK returned wrong path count");std::vector<double> flat;
        for(size_t i=0;i<paths.size();++i){paths[i].evaluate(result.coordinates[i]);for(size_t k=0;k<result.coordinates[i].size();++k){double v=result.coordinates[i][k];const auto& m=paths[i].motions()[k];if(v<*m.getMinimum()||v>*m.getMaximum())throw std::runtime_error("Custom chain IK exceeded limits");flat.push_back(v);}}
        result.frames.clear();result.result.frame=evaluate(flat,&result.frames);result.result.coordinates=flat;result.result.positionError=std::hypot(target.x-result.result.frame.x,target.y-result.result.frame.y);result.result.angleError=target.angle-result.result.frame.angle;
        result.result.converged=result.result.positionError<=options.tolerance&&(!options.matchOrientation||std::abs(result.result.angleError)<=options.tolerance);return result;
    }
    for(size_t i=0;i<q.size();++i)q[i]=std::clamp(q[i],*motions[i].getMinimum(),*motions[i].getMaximum());
    JointChainIKResult out;
    for(int iteration=0;iteration<options.maxIterations;++iteration){auto f=evaluate(q);double error[3]={target.x-f.x,target.y-f.y,options.matchOrientation?target.angle-f.angle:0};out.result.iterations=iteration;
        if(std::hypot(error[0],error[1])<=options.tolerance && (!options.matchOrientation||std::abs(error[2])<=options.tolerance))break;
        std::vector<std::array<double,3>> j;for(size_t i=0;i<q.size();++i){auto lo=q,hi=q;double h=1e-5*(1+std::abs(q[i]));lo[i]-=h;hi[i]+=h;auto a=evaluate(lo),b=evaluate(hi);j.push_back({(b.x-a.x)/(2*h),(b.y-a.y)/(2*h),options.matchOrientation?(b.angle-a.angle)/(2*h):0});}
        double a[3][3]{};for(auto v:j)for(int r=0;r<3;++r)for(int c=0;c<3;++c)a[r][c]+=v[r]*v[c];for(int r=0;r<3;++r)a[r][r]+=options.regularization;double x[3]{};if(!solve3(a,error,x))break;
        std::vector<double> dq(q.size());double norm=0;for(size_t i=0;i<q.size();++i){dq[i]=j[i][0]*x[0]+j[i][1]*x[1]+j[i][2]*x[2];norm=std::max(norm,std::abs(dq[i]));}double scale=norm>1?1/norm:1;bool moved=false;
        for(size_t i=0;i<q.size();++i){double candidate=q[i]+dq[i]*scale,next=std::clamp(candidate,*motions[i].getMinimum(),*motions[i].getMaximum());out.result.limited|=next!=candidate;moved|=std::abs(next-q[i])>1e-12;q[i]=next;}if(!moved)break;
    }
    out.result.frame=evaluate(q,&out.frames);out.result.coordinates=q;out.result.positionError=std::hypot(target.x-out.result.frame.x,target.y-out.result.frame.y);out.result.angleError=target.angle-out.result.frame.angle;
    out.result.converged=out.result.positionError<=options.tolerance && (!options.matchOrientation||std::abs(out.result.angleError)<=options.tolerance);
    std::vector<std::array<double,3>> basis;for(size_t i=0;i<q.size();++i){auto lo=q,hi=q;double h=1e-5*(1+std::abs(q[i]));lo[i]-=h;hi[i]+=h;auto a=evaluate(lo),b=evaluate(hi);std::array<double,3> v{(b.x-a.x)/(2*h),(b.y-a.y)/(2*h),(b.angle-a.angle)/(2*h)};for(auto u:basis){double d=v[0]*u[0]+v[1]*u[1]+v[2]*u[2];for(int k=0;k<3;++k)v[k]-=d*u[k];}double n=std::hypot(std::hypot(v[0],v[1]),v[2]);if(n>1e-7){for(auto& x:v)x/=n;basis.push_back(v);}}out.result.rank=basis.size();
    for(size_t i=0;i<paths.size();++i)out.coordinates.emplace_back(q.begin()+offsets[i],q.begin()+offsets[i]+paths[i].coordinateCount());return out;
}
} // namespace pdg

namespace pdg {
JointAttributes& JointAttributes::setNativeConstraint(int type,const std::vector<double>& parameters) {
    if(parameters.size()!=9)throw std::invalid_argument("Native constraint needs nine parameters");
    auto candidate=*this;candidate.nativeConstraint=std::vector<double>{double(type)};
    candidate.nativeConstraint->insert(candidate.nativeConstraint->end(),parameters.begin(),parameters.end());
    candidate.validate(false);nativeConstraint=std::move(candidate.nativeConstraint);return *this;
}
namespace chipmunk {
namespace {
JointAttributes primitive(int type,const Point& a={},const Point& b={},const Point& groove={},double x=0,double y=0,double z=0) {
    // An exact primitive owns its closure; this unconstrained frame is only the
    // common value container. It is deliberately not an IK geometry contract.
    auto attrs=JointAttributes().addSlide("x",Vector(1,0)).addPivot("angle").addSlide("y",Vector(0,1));
    return attrs.setNativeConstraint(type,{double(a.x),double(a.y),double(b.x),double(b.y),double(groove.x),double(groove.y),x,y,z});
}
}
JointAttributes pinJoint(const Point& a,const Point& b){return primitive(1,a,b,{},-1);}
JointAttributes slideJoint(const Point& a,const Point& b,double lo,double hi){return primitive(2,a,b,{},lo,hi);}
JointAttributes pivotJoint(const Point& a,const Point& b){return primitive(3,a,b);}
JointAttributes grooveJoint(const Point& a,const Point& end,const Point& b){return primitive(4,a,b,end);}
JointAttributes springJoint(const Point& a,const Point& b,double rest,double k,double d){return primitive(5,a,b,{},rest,k,d);}
JointAttributes rotarySpring(double rest,double k,double d){return primitive(6,{},{},{},rest,k,d);}
JointAttributes rotaryLimit(double lo,double hi){return primitive(7,{},{},{},lo,hi);}
JointAttributes ratchet(double step,double phase){return primitive(8,{},{},{},step,phase);}
JointAttributes gear(double ratio,double phase){return primitive(9,{},{},{},ratio,phase);}
JointAttributes motor(double speed,double torque){return primitive(10,{},{},{},speed).setMaxTorque(torque);}
}
}
