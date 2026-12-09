#ifndef PDG_JOINT_ATTRIBUTES_H_INCLUDED
#define PDG_JOINT_ATTRIBUTES_H_INCLUDED

#include "pdg/sys/coordinates.h"
#include <array>
#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace pdg {

/// A double-precision planar frame. Angles are clockwise radians.
struct JointFrame { double x = 0, y = 0, angle = 0; };
enum JointSegmentKind { joint_Slide = 0, joint_Pivot = 1 };

/** Copied desired-motion effects. Durations are seconds; amplitudes use the
 * selected coordinate's units (radians for pivots, world units for slides).
 */
class JiggleAttributes {
    friend class JointAttributes;
    friend class Joint;
    std::optional<double> lag,tremor,tremorFrequency,imprecision,correctionRate,seed;
    std::optional<bool> enabled;
public:
    JiggleAttributes()=default;
    JiggleAttributes(const JiggleAttributes& source)=default;
    JiggleAttributes& operator=(const JiggleAttributes& source)=default;
    JiggleAttributes& setLag(double seconds);
    JiggleAttributes& setTremor(double amplitude,double frequency=8);
    JiggleAttributes& setImprecision(double amplitude,double correctionRate=4);
    JiggleAttributes& setCorrectionRate(double perSecond);
    JiggleAttributes& setSeed(uint32_t value);
    JiggleAttributes& setEnabled(bool value){enabled=value;return *this;}
    std::optional<double> getLag()const{return lag;}
    std::optional<double> getTremor()const{return tremor;}
    std::optional<double> getTremorFrequency()const{return tremorFrequency;}
    std::optional<double> getImprecision()const{return imprecision;}
    std::optional<double> getCorrectionRate()const{return correctionRate;}
    std::optional<double> getSeed()const{return seed;}
    std::optional<bool> getEnabled()const{return enabled;}
    /// @cond INTERNAL
    void validate()const;
    void apply(const JiggleAttributes& patch);
    JiggleAttributes resolved()const;
    /// @endcond
};

/** Copied, partial settings for one distance or angle coordinate.
 * Distances use world units, angles radians, and durations seconds.
 * Spring and motor budgets use force for slides and torque for pivots.
 */
class JointMotionAttributes {
private:
    std::optional<double> minimum, maximum, initial, rest, stiffness, damping,
        friction, speed, maxEffort, motorEffort, ratchetStep, ratchetPhase;
    friend class Joint;
    friend class JointPath;
    friend class JointAttributes;
    friend class Bone;
    friend class Part;
    friend class Sprite;
    friend class PhysicsGraphSnapshot;
    friend class PhysicsBody;
public:
    std::optional<double> getMinimum() const { return minimum; }
    std::optional<double> getMaximum() const { return maximum; }
    std::optional<double> getPosition() const { return initial; }
    std::optional<double> getRestPosition() const { return rest; }
    std::optional<double> getStiffness() const { return stiffness; }
    std::optional<double> getDamping() const { return damping; }
    std::optional<double> getFriction() const { return friction; }
    std::optional<double> getMotorSpeed() const { return speed; }
    std::optional<double> getMaxEffort() const { return maxEffort; }
    std::optional<double> getRatchetStep() const { return ratchetStep; }
    std::optional<double> getRatchetPhase() const { return ratchetPhase; }
    std::optional<double> getMotorEffort() const { return motorEffort; }
    JointMotionAttributes& setLimits(double min, double max);
    JointMotionAttributes& clearLimits();
    JointMotionAttributes& setPosition(double value);
    JointMotionAttributes& setSpring(double restPosition, double springStiffness, double viscousDamping);
    JointMotionAttributes& disableSpring();
    JointMotionAttributes& setDamping(double value);
    JointMotionAttributes& setFriction(double value);
    JointMotionAttributes& setMotor(double targetSpeed, double effort);
    JointMotionAttributes& disableMotor();
    JointMotionAttributes& setMaxEffort(double effort);
    JointMotionAttributes& setRatchet(double signedStep, double phase = 0);
    JointMotionAttributes& disableRatchet();
    void validate(bool pivot) const;
    void apply(const JointMotionAttributes& patch);
    JointMotionAttributes resolved(bool fixed = false) const;
};
using SlideAttributes = JointMotionAttributes;
using PivotMotionAttributes = JointMotionAttributes;

struct JointSegment {
    std::string id;
    int kind = joint_Slide;
    JointFrame frame;
    double axisX = 1, axisY = 0;
    bool fixed = false;
    JointMotionAttributes motion;
};
struct JointSlot {
    double axisX = 1, axisY = 0, length = 0;
    JointMotionAttributes motion;
};

/** An ordered slide/pivot path plus optional body-local endpoint attachments.
 * Creation copies this definition; updateAttributes applies a partial tuning patch.
 * Fixed offsets and slots are never interpreted as world-space coordinates.
 */
class JointAttributes {
protected:
    bool boneAttributes=false;
    std::optional<double> minimumTwist,maximumTwist,
        twistWeight,twistStiffness,twistBreakTorque;
    std::optional<bool> twistLimitsEnabled,twistChainEnabled;
private:
    std::vector<JointSegment> segments;
    const JointSegment* primaryPivot() const;
    const JointSegment* primaryMotion() const;
    void resolvePrimaryJiggle();
    JointAttributes& setPrimaryPivotAttributes(const JointMotionAttributes& motion);
    std::optional<std::vector<double>> nativeConstraint;
    std::optional<Point> anchorA, anchorB;
    std::optional<JointSlot> slotA, slotB;
    std::optional<double> breakForce, breakTorque, maxForce, maxTorque;
    std::optional<bool> collideBodies;
    std::map<std::string,JiggleAttributes> jiggle;
    friend class Joint;
    friend class JointPath;
    friend class Bone;
    friend class Part;
    friend class Sprite;
    friend class PhysicsGraphSnapshot;
    friend class PhysicsBody;
public:
    /// @cond INTERNAL
    /// Exact Chipmunk primitive packet; use the chipmunk factories.
    JointAttributes& setNativeConstraint(int type, const std::vector<double>& parameters);
    std::optional<std::vector<double>> getNativeConstraint() const { return nativeConstraint; }
    /// @endcond
    JointAttributes& setJiggle(const JiggleAttributes& settings,const std::string& coordinate="");
    std::optional<JiggleAttributes> getJiggle(const std::string& coordinate="")const;
    bool isBoneAttributes() const {return boneAttributes;}
    std::vector<JointSegment> getSegments() const { return segments; }
    std::optional<Point> getAnchorA() const { return anchorA; }
    std::optional<Point> getAnchorB() const { return anchorB; }
    std::optional<JointSlot> getSlotA() const { return slotA; }
    std::optional<JointSlot> getSlotB() const { return slotB; }
    std::optional<double> getBreakForce() const { return breakForce; }
    std::optional<double> getBreakTorque() const { return breakTorque; }
    std::optional<double> getMaxForce() const { return maxForce; }
    std::optional<double> getMaxTorque() const { return maxTorque; }
    std::optional<bool> getCollideBodies() const { return collideBodies; }
    JointAttributes& addFixed(const std::string& id, const Point& offset, double frameAngle = 0);
    JointAttributes& addSlide(const std::string& id, const Vector& axis, const SlideAttributes& motion = {}, const Point& origin = Point(), double frameAngle = 0);
    JointAttributes& addPivot(const std::string& id, const PivotMotionAttributes& motion = {}, double referenceAngle = 0);
    JointAttributes& setAnchorA(const Point& point);
    JointAttributes& setAnchorB(const Point& point);
    JointAttributes& setSlotA(const Vector& direction, double length);
    JointAttributes& setSlotB(const Vector& direction, double length);
    JointAttributes& clearSlotA();
    JointAttributes& clearSlotB();
    JointAttributes& setSlotAttributesA(const SlideAttributes& motion);
    JointAttributes& setSlotAttributesB(const SlideAttributes& motion);
    JointAttributes& setSegmentAttributes(const std::string& id, const JointMotionAttributes& motion);
    JointAttributes& setBreakForce(double value);
    JointAttributes& setBreakTorque(double value);
    JointAttributes& setMaxForce(double value);
    JointAttributes& setMaxTorque(double value);
    JointAttributes& setCollideBodies(bool value);
    JointAttributes& setAngleLimits(double minimum, double maximum);
    JointAttributes& clearAngleLimits();
    std::optional<double> getMinimumAngle() const;
    std::optional<double> getMaximumAngle() const;
    std::optional<bool> getAngleLimitsEnabled() const;
    void validate(bool creation = true) const;
    JointAttributes resolved() const;
    JointAttributes patched(const JointAttributes& patch) const;
    /// Versioned transport used by bindings and snapshots; segment IDs are UTF-8 bytes.
    std::vector<double> encode() const;
    static JointAttributes decode(const std::vector<double>& values);
};

/** Mechanical attributes with copied longitudinal twist tuning for a Bone.
 * @ingroup Physics
 */
class BoneJointAttributes : public JointAttributes {
private:
    friend class Joint;
    friend class JointPath;
    friend class JointAttributes;
    friend class Bone;
    friend class Part;
    friend class Sprite;
    friend class PhysicsGraphSnapshot;
    friend class PhysicsBody;
public:
    BoneJointAttributes() {boneAttributes=true;}
    explicit BoneJointAttributes(const JointAttributes& source):JointAttributes(source){boneAttributes=true;}
    std::optional<double> getMinimumTwist() const { return minimumTwist; }
    std::optional<double> getMaximumTwist() const { return maximumTwist; }
    std::optional<double> getTwistWeight() const { return twistWeight; }
    std::optional<double> getTwistStiffness() const { return twistStiffness; }
    std::optional<double> getTwistBreakTorque() const { return twistBreakTorque; }
    std::optional<bool> getTwistLimitsEnabled() const { return twistLimitsEnabled; }
    std::optional<bool> getTwistChainEnabled() const { return twistChainEnabled; }
    BoneJointAttributes& setTwistLimits(double minimum,double maximum);
    BoneJointAttributes& clearTwistLimits();
    BoneJointAttributes& setTwistChain(double weight=1,double stiffness=1);
    BoneJointAttributes& clearTwistChain();
    BoneJointAttributes& setTwistBreakTorque(double torque);
    void validate() const;
    std::vector<double> encode() const;
    static BoneJointAttributes decode(const std::vector<double>& values);
    /// @cond INTERNAL
    std::vector<double> encodeLegacy() const;
    static BoneJointAttributes decodeLegacy(const std::vector<double>& values);
    /// @endcond
};


/// Named mechanical presets. Anchors are body-local; lengths use world units.
JointAttributes fixedJoint(const Point& offset = Point(), double angle = 0);
JointAttributes slideJoint(const Vector& axis, const SlideAttributes& motion = {}, const Point& origin = Point(), double angle = 0);
JointAttributes hingeJoint(const Point& anchorA = Point(), const Point& anchorB = Point(), const PivotMotionAttributes& motion = {}, double referenceAngle = 0);
JointAttributes armJoint(const Point& arm, const PivotMotionAttributes& motion = {}, const Point& anchorA = Point(), double mountingAngle = 0);
JointAttributes grooveJoint(const Point& start, const Vector& direction, double length, const Point& anchorB = Point(), const SlideAttributes& travel = {}, const PivotMotionAttributes& motion = {});
JointAttributes swivelJoint(double length, const Point& anchorA = Point(), const Point& anchorB = Point(), const PivotMotionAttributes& motionA = {}, const PivotMotionAttributes& motionB = {});
JointAttributes slideSwivelJoint(const SlideAttributes& extension, const Point& anchorA = Point(), const Point& anchorB = Point(), const PivotMotionAttributes& motionA = {}, const PivotMotionAttributes& motionB = {});
JointAttributes grooveSwivelJoint(double connectorLength, const Point& start, const Vector& direction, double trackLength, const Point& anchorB = Point(), const SlideAttributes& travel = {}, const PivotMotionAttributes& motionA = {}, const PivotMotionAttributes& motionB = {});

#ifdef PDG_USE_CHIPMUNK_PHYSICS
inline constexpr int chipmunkIncluded=1;
#else
inline constexpr int chipmunkIncluded=0;
#endif
namespace chipmunk {
JointAttributes pinJoint(const Point& a, const Point& b);
JointAttributes slideJoint(const Point& a, const Point& b, double minimum, double maximum);
JointAttributes pivotJoint(const Point& a, const Point& b);
JointAttributes grooveJoint(const Point& start, const Point& end, const Point& b);
JointAttributes springJoint(const Point& a, const Point& b, double restLength, double stiffness, double damping);
JointAttributes rotarySpring(double restAngle, double stiffness, double damping);
JointAttributes rotaryLimit(double minimum, double maximum);
JointAttributes ratchet(double interval, double phase = 0);
JointAttributes gear(double ratio, double phase = 0);
JointAttributes motor(double speed, double maxTorque);
}

struct JointIKOptions {
    int maxIterations = 64;
    double tolerance = 1e-6, regularization = 1e-8;
    bool matchOrientation = true;
    std::string implementation="pdg.dls.v1";
};
struct JointIKResult {
    std::vector<double> coordinates;
    JointFrame frame;
    double positionError = 0, angleError = 0;
    int iterations = 0, rank = 0;
    bool converged = false, limited = false;
};

class JointPath;
struct JointChainIKResult;
/** Independent IK algorithm selection. Registrations are process resources. */
class JointIKSolvers {
public:
    using Solver=std::function<JointIKResult(const JointPath&,const JointFrame&,const JointIKOptions&,const std::vector<double>&)>;
    using ChainSolver=std::function<JointChainIKResult(const std::vector<JointAttributes>&,const JointFrame&,const JointFrame&,const JointIKOptions&,const std::vector<std::vector<double>>&)>;
    JointIKSolvers& select(const std::string& implementation);
    JointIKSolvers& reset();
    std::string implementation() const { return mImplementation; }
    static void registerSolver(const std::string& implementation,Solver solver);
    static void registerChainSolver(const std::string& implementation,ChainSolver solver);
    static void validateChainSolver(const std::string& implementation);
private:
    friend class JointPath;
    std::string mImplementation="pdg.dls.v1";
};

/** Shared geometry contract for physics and IK, independent of bodies and GUI.
 * Coordinates include active endpoint slots and unlocked path segments.
 */
class JointPath {
public:
    JointIKSolvers solvers;
    explicit JointPath(const JointAttributes& attributes);
    const JointAttributes& attributes() const { return mAttributes; }
    size_t coordinateCount() const { return mMotions.size(); }
    const std::vector<JointMotionAttributes>& motions() const { return mMotions; }
    const std::vector<bool>& angularCoordinates() const { return mAngular; }
    const std::vector<std::string>& coordinateIds() const { return mIds; }
    std::vector<double> initialCoordinates() const;
    JointFrame evaluate(const std::vector<double>& coordinates) const;
    std::vector<std::array<double, 3>> jacobian(const std::vector<double>& coordinates) const;
    JointIKResult solveIK(const JointFrame& target, const JointIKOptions& options = {}, const std::vector<double>& seed = {}) const;
private:
    JointAttributes mAttributes;
    std::vector<JointMotionAttributes> mMotions;
    std::vector<bool> mAngular;
    std::vector<std::string> mIds;
};

struct JointChainIKResult {
    JointIKResult result;
    std::vector<std::vector<double>> coordinates;
    std::vector<JointFrame> frames;
};
/** Solve a chain of real endpoint relationships, without writing body transforms. */
JointChainIKResult solveJointChainIK(const std::vector<JointAttributes>& definitions,
    const JointFrame& root,const JointFrame& target,const JointIKOptions& options = {},
    const std::vector<std::vector<double>>& seed = {});
} // namespace pdg
#endif
