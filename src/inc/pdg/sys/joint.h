#ifndef PDG_JOINT_H_INCLUDED
#define PDG_JOINT_H_INCLUDED
#include "pdg/sys/jointattributes.h"
#include "pdg/sys/refcounted.h"
#include <functional>
#include <map>
#include <memory>
#include <stdexcept>
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
#include "pdg_script_bindings.h"
#endif
namespace pdg {
class PhysicsBody;
class PhysicsConstraint;
class Joint;
struct JointBreakInfo {
    Joint* joint=nullptr;
    PhysicsBody* bodyA=nullptr;
    PhysicsBody* bodyB=nullptr;
    int reason=0; // 0 force, 1 torque
    double force=0,torque=0,threshold=0;
};
struct JointCoordinateSample { double position=0, velocity=0, seconds=0; };
/** Custom force/torque response. Does not replace mandatory path closure. */
class JointResponseSolver {
public:
    virtual ~JointResponseSolver() = default;
    virtual double effort(const JointCoordinateSample&) = 0;
    virtual std::vector<double> saveState() const { throw std::logic_error("Custom joint solver is not portable"); }
    virtual void restoreState(const std::vector<double>&) { throw std::logic_error("Custom joint solver is not portable"); }
};
struct JointClosureSample {
    JointFrame relative, admissible;
    std::array<double,3> velocity;
    std::array<double,9> inverseMass;
    double seconds=0;
    const JointPath* path=nullptr;
    const std::vector<double>* coordinates=nullptr;
};
/** Native constraint extension: returns an impulse in the relative frame.
 * Implementations must enforce the declared path, not change its freedoms.
 */
class JointClosureSolver : public JointResponseSolver {
public:
    double effort(const JointCoordinateSample&) final { throw std::logic_error("Closure solver requires a closure sample"); }
    virtual std::array<double,3> impulse(const JointClosureSample&) = 0;
};
struct JointSolverInfo { std::string role, implementation; bool required=false; };
struct JointDiagnostics { double positionError=0, angleError=0, force=0, torque=0; int rank=0; bool saturated=false; std::string error; };
struct JointState { std::vector<double> coordinates, velocities; bool active=false, broken=false; uint64_t revision=0; };

/** Auxiliary facade; the world's body backend continues to own integration. */
class JointSolvers {
public:
    using Factory=std::function<std::unique_ptr<JointResponseSolver>(const std::vector<double>&)>;
    using ClosureFactory=std::function<std::unique_ptr<JointClosureSolver>(const std::vector<double>&)>;
    std::vector<JointSolverInfo> list() const;
    JointSolvers& setCorrectionRate(double value);
    JointSolvers& setIterations(int count);
    JointSolvers& selectIK(const std::string& implementation);
    JointSolvers& replace(const std::string& coordinate,const std::string& implementation,const std::vector<double>& parameters = {});
    JointSolvers& reset(const std::string& coordinate);
    JointSolvers& setResponse(const std::string& coordinate,std::unique_ptr<JointResponseSolver> solver);
    static void registerResponse(const std::string& implementation,Factory factory);
    static void registerClosure(const std::string& implementation,ClosureFactory factory);
private:
    friend class Joint;
    explicit JointSolvers(Joint& owner):mOwner(owner){}
    Joint& mOwner;
};

/** Retainable two-body mechanical connection. Attributes are copied.
 * Active endpoints retain it; retained detached handles never reconnect implicitly.
 */
class Joint : public RefCountedObj {
public:
    // Internal bridge for legacy native-constraint teardown.
    static bool disconnectOwnedNativeConstraint(void* constraint);
    JointSolvers solvers;
    explicit Joint(const JointAttributes& attributes);
    ~Joint() override;
    Joint& attachBodies(PhysicsBody& a, PhysicsBody& b);
    void detachBodies();
    PhysicsBody& getBodyA() const;
    PhysicsBody& getBodyB() const;
    bool isActive() const { return mPose || (mA && mB); }
    bool isBroken() const { return mBroken; }
    JointAttributes getAttributes() const { return mPath.attributes(); }
    Joint& updateAttributes(const JointAttributes& patch);
    Joint& resetAttributes(const JointAttributes& definition);
    Joint& resetJiggle();
    Joint& setLag(double seconds) { return updateAttributes(JointAttributes().setJiggle(JiggleAttributes().setLag(seconds))); }
    Joint& setTremor(double amplitude,double frequency=8) { return updateAttributes(JointAttributes().setJiggle(JiggleAttributes().setTremor(amplitude,frequency))); }
    Joint& setImprecision(double amplitude,double correctionRate=4) { return updateAttributes(JointAttributes().setJiggle(JiggleAttributes().setImprecision(amplitude,correctionRate))); }
    Joint& setCorrectionRate(double perSecond) { return updateAttributes(JointAttributes().setJiggle(JiggleAttributes().setCorrectionRate(perSecond))); }
    Joint& setJiggleSeed(uint32_t seed) { return updateAttributes(JointAttributes().setJiggle(JiggleAttributes().setSeed(seed))); }
    Joint& setJiggleEnabled(bool enabled) { return updateAttributes(JointAttributes().setJiggle(JiggleAttributes().setEnabled(enabled))); }
    Joint& clearSlotA();
    Joint& clearSlotB();
    Joint& onBreak(std::function<void(const JointBreakInfo&)> handler);
    JointState getState() const;
    JointDiagnostics getDiagnostics() const { return mDiagnostics; }
#ifndef PDG_INTERNAL_LIB
private:
#endif
    /// @cond INTERNAL
    JointIKResult solveIK(const JointFrame& relativeTarget,const JointIKOptions& options = {}) const;
    /// @endcond
public:
    /// Pure hinge limits in body-relative radians; rejects mixed-motion paths.
    std::pair<double,double> getPivotLimits() const;
    /// Portable state. Runtime-only custom responses reject serialization.
    std::vector<double> encodeState() const;
    void restoreState(const std::vector<double>& values);
    void disconnect();
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    SCRIPT_OBJECT_REF mJointScriptObj;
#endif
#ifndef PDG_INTERNAL_LIB
private:
#endif
    /// @cond INTERNAL
    void* nativeChipmunkConstraint(uint32_t index=0) const;
    /// @endcond
public:
    /// @cond INTERNAL
    Joint& attachMappedBodies(PhysicsBody& a,PhysicsBody& b,std::function<JointAttributes(const JointAttributes&)> mapping);
    double filterDesired(const std::string& coordinate,double desired,double seconds);
    bool hasJiggle()const;
    double filterDesiredAngle(double desired,double seconds);
    void retargetDesiredAngle(double desired);
    std::optional<double> savedDesiredAngle()const;
    void refreshMappedPath();
    void freezeBodyMapping();
    void reflectFrozenBodyFrame();
    bool hasBodyMapping() const {return bool(mBodyMapping);}
    bool isPoseConnection() const {return mPose;}
    uint64_t attributeRevision() const {return mRevision;}
    std::vector<double> scriptCommand(int operation,const std::vector<double>& input);
    void prepareNative();
    void beginStep(double seconds);
    void solveIteration();
    void finishStep(double seconds);
    /// @endcond
private:
    friend class PhysicsBody;
    friend class JointSolvers;
    friend class PhysicsGraphSnapshot;
    Joint(PhysicsBody& a,PhysicsBody& b,const JointAttributes& attributes);
    PhysicsBody *mA=nullptr,*mB=nullptr;
    bool mPose=false,mNativeStepPending=false;
    JointPath mPath;
    std::optional<JointPath> mMappedPath;
    std::function<JointAttributes(const JointAttributes&)> mBodyMapping;
    const JointPath& physicalPath() const {return mMappedPath?*mMappedPath:mPath;}
    std::vector<double> mCoordinates,mVelocities,mRatchets;
    struct JiggleRuntime {double desired=0,lagged=0,error=0,time=0,output=0;uint32_t random=1;};
    std::map<std::string,JiggleRuntime> mJiggleRuntime;
    std::vector<double> mSpringTargets;
    JointDiagnostics mDiagnostics;
    bool mBroken=false,mSolving=false,mFailed=false,mEvaluating=false;
    uint64_t mRevision=1;
    double mCorrectionRate=.2,mSeconds=0,mImpulseX=0,mImpulseY=0,mImpulseAngle=0;
    int mIterations=12;
    double mRefinementActivity=0;
    struct Row { std::array<double,3> normal; double error=0,impulse=0; bool unilateral=false; };
    std::vector<Row> mRows;
    struct Response { std::string implementation;std::vector<double> parameters;std::unique_ptr<JointResponseSolver> solver; };
    std::map<std::string,Response> mResponses;
    std::unique_ptr<JointClosureSolver> mClosure;
    std::string mClosureImplementation="pdg.path.v1";
    std::vector<double> mClosureParameters;
    std::function<void(const JointBreakInfo&)> mBreakHandler;
    struct Native;
    std::unique_ptr<Native> mNative;
    PhysicsConstraint* mPrimitive=nullptr;
    void resetPrimitive();
    double applyWrench(const std::array<double,3>& wrench);
    JointFrame relativeFrame() const;
    void requireEditable() const;
};
} // namespace pdg
#endif
