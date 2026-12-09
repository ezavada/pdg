#ifndef PDG_ANIMATION_PHYSICS_H_INCLUDED
#define PDG_ANIMATION_PHYSICS_H_INCLUDED
#include "pdg_project.h"
#include <numbers>
#include "pdg/sys/animationpose.h"
#include "pdg/sys/physicsbody.h"
#include <functional>
#include <optional>
#ifdef PDG_USE_CHIPMUNK_PHYSICS
#include "chipmunk/chipmunk_private.h"
#endif
namespace pdg {

/** \addtogroup RigPhysics
 * Animation physics requires Chipmunk. Basic is intentionally not an animation-rig backend.
 * @{
 */
enum RigPhysicsMode : int {
    rigPhysics_Kinematic = 0, rigPhysics_Dynamic = 1,
    rigPhysics_Driven = 2, rigPhysics_Mixed = 3
};
struct RigPhysicsDriveSettings {
    double maxForce = 0, maxTorque = 0, frequency = 4, dampingRatio = 1;
    int direction = rotationDirection_Shortest;
};
/// @cond INTERNAL
struct RigPhysicsRecovery {
    AnimationBoneId bone = animation_NoBone; // noBone denotes whole selection in event payload only
    bool includeDescendants = false, disabled = false;
    int mode = rigPhysics_Kinematic;
    std::vector<uint32_t> bodies;
};
/// @endcond
enum RigPhysicsBodyMode : int { rigBody_Dynamic = 0, rigBody_Kinematic = 1 };
enum RigPhysicsRootMode : int { rigRoot_Fixed = 0, rigRoot_Follow = 1 };
// Version 1: rigid capsule shapes. All dimensions are layer units, mass is the
// application's mass unit, angles are radians, velocities are units/second.
struct RigPhysicsBody {
    AnimationBoneId bone = animation_NoBone;
    int mode = rigBody_Dynamic;
    double mass = 1, length = 1, radius = 0.5;
    double offsetX = 0, offsetY = 0, offsetRotation = 0;
    double friction = 0.7, elasticity = 0;
    uint32_t categories = 0xffffffffu, mask = 0xffffffffu;
};
struct RigPhysicsJoint {
    uint32_t parent = 0, child = 0; // indices into bodies, not bone IDs
    double parentX = 0, parentY = 0, childX = 0, childY = 0;
    double minAngle = -std::numbers::pi, maxAngle = std::numbers::pi;
    double maxForce = 1e6;
    bool collide = false;
};
struct RigPhysicsDefinition {
    uint32_t version = 1;
    int rootMode = rigRoot_Fixed;
    uint32_t rootBody = 0;
    bool selfCollisions = false;
    std::vector<RigPhysicsBody> bodies;
    std::vector<RigPhysicsJoint> joints;
    /// @cond INTERNAL
    bool generated = false; // geometry inference/coordinate convention, independent of ownership
    /// @endcond
};
RigPhysicsDefinition decodeRigPhysicsDefinition(const std::vector<double> &values);
/// @cond INTERNAL
AnimationBoneId selectRigPhysicsRoot(const AnimationRigDefinition& rig, AnimationBoneId requested = animation_NoBone);
RigPhysicsDefinition generateRigPhysicsDefinition(const AnimationPose& current,
    const AnimationTransform& root, double totalMass, AnimationBoneId requestedRoot,
    double unitsPerMeter, std::vector<std::string>& diagnostics);
/// @endcond
#ifdef PDG_USE_CHIPMUNK_PHYSICS
// Caller keeps space alive. Destruction in a locked space schedules removal at
// its post-step boundary. No dependence on Sprite, GUI, scripting or Spriter.
class RigPhysicsRig {
  public:
    RigPhysicsRig(cpSpace *space, const RigPhysicsDefinition &definition,
                        const AnimationPose &pose, const AnimationTransform &root,
                        double velocityX = 0, double velocityY = 0, double angularVelocity = 0);
    ~RigPhysicsRig();
    RigPhysicsRig(const RigPhysicsRig &) = delete;
    RigPhysicsRig &operator=(const RigPhysicsRig &) = delete;
    void prepare(const AnimationPose &desired, const AnimationTransform &root, double deltaSeconds);
    AnimationPose publish(const AnimationPose &desired, const AnimationTransform &root) const;
    AnimationTransform followingRoot(const AnimationPose &desired,
                                     const AnimationTransform &root) const;
    const RigPhysicsDefinition &definition() const {
        return mDefinition;
    }
    /// @cond INTERNAL
    RigPhysicsRig(cpSpace *space, const RigPhysicsDefinition &definition,
                        const AnimationPose &pose, const AnimationTransform &root,
                        double velocityX, double velocityY, double angularVelocity, bool sharedComponents);
    PhysicsBodyState getBodyState(uint32_t index) const;
    std::unique_ptr<PhysicsBody::Solver> createBodySolver(uint32_t index, std::function<void()> moved);
    cpBody *body(uint32_t index) const;
    static RigPhysicsRig *find(cpBody *body);
    uint32_t bodyIndex(cpBody *body) const;
    void setRootBody(uint32_t index);
    void attachBodies(const std::vector<PhysicsBody*>& bodies);
    void releaseControls();
    bool isBodyAttached(uint32_t index) const;
    void validateMembershipChange(const std::vector<bool>& attached) const;
    void setMembership(const std::vector<bool>& attached, uint32_t root);
    void removeDetachedBodies(const std::vector<uint32_t>& indices);
    std::vector<uint32_t> select(std::optional<AnimationBoneId> bone, bool descendants) const;
    int getMode(const std::vector<uint32_t>& selection) const;
    int getDestinationMode(uint32_t index) const;
    void setRootMode(int mode);
    void setMode(int mode, const std::vector<uint32_t>& selection, double seconds, int direction,
        const AnimationPose& desired, const AnimationTransform& root, RigPhysicsRecovery request);
    void setDriveSettings(const RigPhysicsDriveSettings&, const std::vector<uint32_t>&);
    std::optional<RigPhysicsDriveSettings> getDriveSettings(uint32_t index) const;
    std::vector<RigPhysicsRecovery> finishStep(const AnimationPose&, const AnimationTransform&);
    void publishedRoot(const AnimationTransform& root);
    void frameChanged(const AnimationTransform& root);
    void reflect(const AnimationTransform& root, bool flipX, bool flipY,
                 const std::vector<PhysicsBody*>& members);
    double bodyReflection(uint32_t index) const;
    std::pair<double,double> bodyScales(uint32_t index) const;
    Offset geometryFactors(uint32_t index) const;
    bool resizeBone(AnimationBoneId bone,double widthFactor,double heightFactor);
    void moveToSpace(cpSpace* space);
    void adoptMovedSpace(cpSpace* space);
    uint32 snapshotRecord(ISerializer* writer, bool emit) const;
    static std::unique_ptr<RigPhysicsRig> restoreSnapshot(IDeserializer* reader,
        const AnimationPose& desired, const AnimationTransform& root, const std::vector<PhysicsBody*>& bodies,
        std::function<void()> moved);
    void *owner = nullptr; // optional engine adapter; never stored in Chipmunk user data
    /// @endcond
  private:
    struct Storage;
    std::unique_ptr<Storage> mStorage;
    RigPhysicsDefinition mDefinition;
    std::vector<RigPhysicsBody> mGeometryReference;
    struct GeometryJoint { std::shared_ptr<PhysicsConstraint> constraint; Point a,b; };
    std::vector<GeometryJoint> mGeometryJoints;
    std::vector<Offset> mGeometryFactors;
    std::shared_ptr<const AnimationRigDefinition> mRig;
    std::vector<AnimationBoneId> mOrder;
    struct Control;
    std::unique_ptr<Control> mControl;
    AnimationTransform targetFrame(uint32_t index, const AnimationPose&, const AnimationTransform&) const;
    void configureMode(uint32_t index, int mode);
    void prepareControls(const AnimationPose&, const AnimationTransform&, double);
    void validatePose(const AnimationPose &pose, const AnimationTransform &root) const;
};
#endif
/** @} */

} // namespace pdg
#endif
