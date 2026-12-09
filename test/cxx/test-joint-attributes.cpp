#include "pdg/sys/jointattributes.h"
#include <cmath>
#include <numbers>
#include <iostream>
#include <stdexcept>
using namespace pdg;
static void expect(bool v,const char* why){if(!v)throw std::runtime_error(why);}
static void near(double a,double b){expect(std::abs(a-b)<1e-5,"Incorrect path transform");}
int main(){try{
    bool nativeRejected=false;try{solveJointChainIK({chipmunk::pivotJoint(Point(),Point())},{},{1,0,0});}catch(const std::logic_error&){nativeRejected=true;}expect(nativeRejected,"Mechanical chain IK rejects exact native primitives");
    JointAttributes pendingJiggle;pendingJiggle.setJiggle(JiggleAttributes().setLag(.15)).addPivot("elbow");
    near(*pendingJiggle.getJiggle()->getLag(),.15);
    auto resolvedJiggle=JointAttributes::decode(pendingJiggle.encode()).resolved();near(*resolvedJiggle.getJiggle("elbow")->getLag(),.15);
    auto swivelJiggle=swivelJoint(2).resolved().patched(JointAttributes().setJiggle(JiggleAttributes().setTremor(.02,4)));
    near(*swivelJiggle.getJiggle("pivotA")->getTremor(),.02);expect(!swivelJiggle.getJiggle("pivotB"),"Primary jiggle preserves the second pivot");
    auto slidingJiggle=slideJoint(Vector(1,0)).resolved().patched(JointAttributes().setJiggle(JiggleAttributes().setLag(.2)));
    near(*slidingJiggle.getJiggle("slide")->getLag(),.2);
    JointAttributes hinge;hinge.addPivot("hinge").setAnchorA(Point(1,0)).setAnchorB(Point(1,0));
    JointPath path(hinge);auto f=path.evaluate({-std::acos(-1.0)/4});near(f.x,1-std::sqrt(.5));near(f.y,std::sqrt(.5));
    JointAttributes slot;slot.addPivot("hinge").setAnchorA(Point(2,1)).setSlotA(Vector(0,2),3);
    JointPath tracked(slot);auto t=tracked.evaluate({3,0});near(t.x,2);near(t.y,4);
    // Check exact derivatives against independent finite differences through
    // offset anchors, slots, fixed segments and rotated frames.
    auto checkDerivatives=[](const JointPath& differentiated,const std::vector<double>& position) {
        auto derivatives=differentiated.jacobian(position);
        for(size_t i=0;i<position.size();++i) {
            auto left=position,right=position;left[i]-=1e-6;right[i]+=1e-6;
            auto low=differentiated.evaluate(left),high=differentiated.evaluate(right);
            near(derivatives[i][0],(high.x-low.x)/2e-6);
            near(derivatives[i][1],(high.y-low.y)/2e-6);
            near(derivatives[i][2],(high.angle-low.angle)/2e-6);
        }
    };
    JointAttributes mixed;mixed.setAnchorA(Point(2,-3)).setAnchorB(Point(-1,2))
        .setSlotA(Vector(2,1),4).addPivot("first").addSlide("slide",Vector(1,2),SlideAttributes(),Point(1,2),.3)
        .addPivot("last",PivotMotionAttributes(),-1).setSlotB(Vector(-1,3),5);
    checkDerivatives(JointPath(mixed),{.7,.8,1.3,-.5,2});
    JointAttributes fixed;fixed.addPivot("fixed",PivotMotionAttributes().setLimits(.4,.4))
        .addFixed("between",Point(.5,-1),.2).addPivot("moving").setAnchorB(Point(1,2));
    checkDerivatives(JointPath(fixed),{-.5});
    auto encoded=slot.encode();auto restored=JointAttributes::decode(encoded);expect(restored.encode()==encoded,"Attribute codec roundtrip");
    auto bad=encoded;bad.push_back(0);bool threw=false;try{JointAttributes::decode(bad);}catch(...){threw=true;}expect(threw,"Trailing packet rejected");
    JointAttributes telescope;telescope.addPivot("a").addSlide("length",Vector(1,0),SlideAttributes().setLimits(1,5).setPosition(2)).addPivot("b");
    JointPath free(telescope);auto ik=free.solveIK({0,3,0});expect(ik.converged,"Mixed slide/pivot IK reaches target");near(ik.frame.x,0);near(ik.frame.y,3);near(ik.frame.angle,0);
    JointAttributes first,second;first.addPivot("root",PivotMotionAttributes().setPosition(.2)).setAnchorB(Point(-2,0));second.addPivot("tip",PivotMotionAttributes().setPosition(-.4)).setAnchorB(Point(-2,0));
    JointIKOptions chainOptions;chainOptions.matchOrientation=false;chainOptions.maxIterations=128;auto chain=solveJointChainIK({first,second},{},{2,2,0},chainOptions);expect(chain.result.converged && chain.frames.size()==2,"Multi-joint IK reaches target");
    JointIKSolvers::registerSolver("test.seed",[](const JointPath&,const JointFrame&,const JointIKOptions&,const std::vector<double>& seed){JointIKResult r;r.coordinates=seed;return r;});free.solvers.select("test.seed");auto custom=free.solveIK({2,0,0},{},{0,2,0});expect(custom.converged,"Custom IK solver result validated");free.solvers.reset();
    auto limited=free.solveIK({10,0,0});expect(!limited.converged && limited.limited,"Unreachable target reports limit");
    JointAttributes patch;patch.setSegmentAttributes("hinge",PivotMotionAttributes().setDamping(4));auto updated=hinge.resolved().patched(patch);near(*updated.getSegments()[0].motion.getDamping(),4);expect(!hinge.getSegments()[0].motion.getDamping(),"Preset copy isolation");
    auto segmentCopy=updated.getSegments();segmentCopy[0].motion.setDamping(99);
    near(*updated.getSegments()[0].motion.getDamping(),4);
    auto slotCopy=slot.getSlotA();slotCopy->motion.setDamping(99);
    expect(!slot.getSlotA()->motion.getDamping(),"Slot getter returns an independent copy");
    BoneJointAttributes bone;bone.setTwistChain(2,3).setAngleLimits(-.5,.5);
    near(*bone.getMinimumAngle(),-.5);near(*bone.getTwistWeight(),2);
    BoneJointAttributes authored(hingeJoint(Point(2,0),Point(-1,0)));
    authored.setTwistChain(2,3).setTwistLimits(-.2,.3).setAngleLimits(-.4,.7);
    auto typed=JointAttributes::decode(authored.encode());
    expect(typed.isBoneAttributes(),"Base codec preserves bone attribute identity");
    auto typedBone=BoneJointAttributes(typed);
    near(*typedBone.getTwistWeight(),2);near(*typedBone.getMinimumTwist(),-.2);
    near(JointPath(typed).evaluate({0}).x,3);
    auto genericPatch=typed.resolved().patched(JointAttributes().setAngleLimits(-.1,.1));
    near(*BoneJointAttributes(genericPatch).getMinimumAngle(),-.1);
    near(*BoneJointAttributes(genericPatch).getTwistWeight(),2);
    expect(!SlideAttributes().getDamping(),"Getter preserves unspecified value");
    expect(!JointAttributes().getAngleLimitsEnabled(),"Fresh angular patch is unspecified");
    auto common=swivelJoint(3);common.setAngleLimits(-8,9);
    near(*common.getMinimumAngle(),-8);expect(*common.getAngleLimitsEnabled(),"Named pivot limits enabled");
    common.clearAngleLimits();expect(!*common.getAngleLimitsEnabled(),"Named pivot limits cleared");
    PivotMotionAttributes secondaryMotion;secondaryMotion.setLimits(-.2,.3);
    JointAttributes customPath;customPath.addPivot("shoulder").addFixed("arm",Point(3,0)).addPivot("wrist",secondaryMotion);
    customPath.setAngleLimits(-.4,.5);near(*customPath.getMinimumAngle(),-.4);near(*customPath.getSegments()[2].motion.getMaximum(),.3);
    auto primaryPatch=JointAttributes::decode(JointAttributes().setAngleLimits(-.6,.7).encode());
    auto primaryUpdated=customPath.resolved().patched(primaryPatch);near(*primaryUpdated.getMaximumAngle(),.7);near(*primaryUpdated.getSegments()[2].motion.getMaximum(),.3);
    primaryUpdated=primaryUpdated.patched(JointAttributes().clearAngleLimits());expect(!*primaryUpdated.getAngleLimitsEnabled(),"Unnamed patch clears only primary pivot");near(*primaryUpdated.getSegments()[2].motion.getMinimum(),-.2);
    auto pending=JointAttributes::decode(primaryPatch.encode());pending.addPivot("elbow");expect(pending.getSegments().size()==1,"Pending primary tuning joins newly authored pivot");near(*pending.getMinimumAngle(),-.6);pending.validate();
    threw=false;try{fixedJoint().setAngleLimits(-1,1);}catch(...){threw=true;}expect(threw,"No-pivot attributes reject angle tuning");
    threw=false;try{fixedJoint().resolved().patched(primaryPatch);}catch(...){threw=true;}expect(threw,"No-pivot joints reject angular patches");
    auto legacy=BoneJointAttributes::decodeLegacy(bone.encodeLegacy());near(*legacy.getMinimumAngle(),-.5);near(*legacy.getTwistWeight(),2);
    bone.clearAngleLimits();legacy=BoneJointAttributes::decodeLegacy(bone.encodeLegacy());expect(!*legacy.getAngleLimitsEnabled(),"Legacy codec preserves explicit clearing");
    auto cleared=JointAttributes::decode(bone.encode());expect(!*cleared.getAngleLimitsEnabled(),"Modern codec preserves clearing");
    BoneJointAttributes unwrapped(hingeJoint());unwrapped.setAngleLimits(-8,9);unwrapped.validate();
    near(*JointAttributes::decode(unwrapped.encode()).getMaximumAngle(),9);
    JointAttributes invalid;invalid.addSlide("x",Vector(1,0)).addFixed("y",Point());threw=false;try{invalid.validate();}catch(...){threw=true;}expect(threw,"Adjacent slides rejected");
    auto named=hingeJoint(Point(2,0),Point(-3,0),PivotMotionAttributes().setLimits(-.2,.4));
    near(JointPath(named).evaluate({0}).x,5);
    auto namedPatch=JointAttributes().setAngleLimits(-.1,.1);
    near(*named.resolved().patched(namedPatch).getSegments()[0].motion.getMinimum(),-.1);
    auto swivel=swivelJoint(3);near(JointPath(swivel).evaluate({0,0}).x,3);
    auto arm=armJoint(Point(3,0));auto armFrame=JointPath(arm).evaluate({std::numbers::pi/2});near(armFrame.x,0);near(armFrame.y,3);near(armFrame.angle,std::numbers::pi/2);
    auto groove=grooveJoint(Point(1,2),Vector(0,2),4);auto grooveFrame=JointPath(groove).evaluate({4,0});near(grooveFrame.x,1);near(grooveFrame.y,6);
    threw=false;try{swivelJoint(0);}catch(...){threw=true;}expect(threw,"Zero connector rejected");
    threw=false;try{slideSwivelJoint(SlideAttributes().setLimits(0,4));}catch(...){threw=true;}expect(threw,"Collapsed telescopic connector rejected");
    std::cout<<"Joint attributes and mixed-coordinate IK passed\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
