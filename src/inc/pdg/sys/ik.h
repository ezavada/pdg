#ifndef PDG_IK_H_INCLUDED
#define PDG_IK_H_INCLUDED
#include "pdg/sys/animationcontroller.h"
#include "pdg/sys/refcounted.h"
#include "pdg/sys/coordinates.h"
#include "pdg/sys/animated.h"
#include "pdg/sys/spatialtransform.h"
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
#include "pdg_script_bindings.h"
#endif
#include <functional>
#include <optional>
namespace pdg {
class Sprite;class Part;
/** Animated desired endpoint owned by a Part. World coordinates are the default.
 * Obtain through Part::ik; querying never registers a chain. NoIK is inert.
 */
class IKTarget : public Animated<IKTarget> {
    friend class Part;
    friend class Sprite;
    explicit IKTarget(Part* owner=nullptr);
    Part* mOwner=nullptr;
    int mSpace=2;
    std::map<uint32_t,int> mSavedModes;
    void restoreControl(double recoverySeconds);
    bool mActive=false,mOrientation=false,mPublishing=false;
    bool mArrived=false,mObstructed=false;
    double mLastError=std::numeric_limits<double>::infinity(),mStallSeconds=0;
    void publish(bool selectShortest=false);
    SpatialTransform targetFrame(int space) const;
    void invalidate();
protected:
    void locationChanged(const Offset&) override;
    void rotationChanged(float) override;
    bool prepareSampledAnimation(unsigned channel,uint8 mode,float value) override;
    void animationValuesChanged() override;
public:
    static IKTarget& NoIK;
    void addRef()const noexcept override {if(this!=&NoIK)RefCountedObj::addRef();}
    void release()const noexcept override {if(this!=&NoIK)RefCountedObj::release();}
    bool isPresent() const;
    bool hasTarget() const { return isPresent() && mActive; }
    bool isTargetReached() const;
    std::string getError() const;
    int getSpace() const {return mSpace;}
    IKTarget& setSpace(int space);
    IKTarget& clearTarget(double recoverySeconds=.5);
    IKTarget& setPhysicsMode(int mode,double recoverySeconds=0);
#ifndef PDG_INTERNAL_LIB
protected:
#endif
    /// @cond INTERNAL
    bool animate(double seconds) override;
    /// @endcond
public:
    uint32 getSerializedSize(ISerializer*) const override {throw std::logic_error("Save IK endpoint controls through their owning Sprite");}
    void serialize(ISerializer*) const override {throw std::logic_error("Save IK endpoint controls through their owning Sprite");}
    void deserialize(IDeserializer*) override {throw std::logic_error("Restore IK endpoint controls through their owning Sprite");}
    /// @cond INTERNAL
    ISerializable* snapshotAnimationOwner() const override {throw std::logic_error("Save IK endpoint references through their owning Sprite");}
    /// @endcond
    /// @cond INTERNAL
    Part* animationPart() const {return mOwner;}
    void activate(bool orientation=false);
    void checkEvents(double seconds);
    double orientationError() const;
    /// @endcond
    // Optional controls never manufacture IK registrations.
    template<class... A> IKTarget& moveTo(A&&... a){if(isPresent()){Animated<IKTarget>::moveTo(std::forward<A>(a)...);activate(false);}return *this;}
    template<class... A> IKTarget& moveBy(A&&... a){if(isPresent()){Animated<IKTarget>::moveBy(std::forward<A>(a)...);activate(false);}return *this;}
    template<class... A> IKTarget& setLocation(A&&... a){if(isPresent()){Animated<IKTarget>::setLocation(std::forward<A>(a)...);activate(false);}return *this;}
    template<class... A> IKTarget& rotateTo(A&&... a){if(isPresent()){Animated<IKTarget>::rotateTo(std::forward<A>(a)...);activate(true);}return *this;}
    template<class... A> IKTarget& rotateBy(A&&... a){if(isPresent()){Animated<IKTarget>::rotateBy(std::forward<A>(a)...);activate(true);}return *this;}
    template<class... A> IKTarget& setRotation(A&&... a){if(isPresent()){Animated<IKTarget>::setRotation(std::forward<A>(a)...);activate(true);}return *this;}
    IKTarget& playScript(const std::string& name){if(isPresent()){Animated<IKTarget>::playScript(name);activate();}return *this;}
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    SCRIPT_OBJECT_REF mIKTargetScriptObj;
#endif
};
/** Read-only association following a Part's current registered IK membership. */
class IKTargetRef {
    friend class Part;
    Part& mOwner;
    explicit IKTargetRef(Part& owner):mOwner(owner){}
public:
    IKTargetRef(const IKTargetRef&)=delete;
    IKTargetRef& operator=(const IKTargetRef&)=delete;
    IKTarget& get() const;
    operator IKTarget&()const{return get();}
    IKTarget* operator->()const{return &get();}
    bool isPresent()const{return get().isPresent();}
    bool hasTarget()const{return get().hasTarget();}
    bool isTargetReached()const{return get().isTargetReached();}
    std::string getError()const{return get().getError();}
    int getSpace()const{return get().getSpace();}
    template<class... A> IKTarget& setLocation(A&&... a)const{return get().setLocation(std::forward<A>(a)...);}
    template<class... A> IKTarget& moveTo(A&&... a)const{return get().moveTo(std::forward<A>(a)...);}
    template<class... A> IKTarget& moveBy(A&&... a)const{return get().moveBy(std::forward<A>(a)...);}
    template<class... A> IKTarget& rotateTo(A&&... a)const{return get().rotateTo(std::forward<A>(a)...);}
    template<class... A> IKTarget& rotateBy(A&&... a)const{return get().rotateBy(std::forward<A>(a)...);}
    IKTarget& setSpace(int space)const{return get().setSpace(space);}
    IKTarget& clearTarget(double seconds=.5)const{return get().clearTarget(seconds);}
    IKTarget& setPhysicsMode(int mode,double seconds=0)const{return get().setPhysicsMode(mode,seconds);}
    IKTarget& playScript(const std::string& name)const{return get().playScript(name);}
};
struct IKOptions { double tolerance=.01; int maxIterations=64; int bendDirection=0; };
/** Copied root-to-tip chain in a world-space parent frame. Rotations are local
 * clockwise radians. The endpoint's rotation is not solved. */
struct IKInput {
    std::vector<AnimationTransform> transforms;
    AnimationTransform parent;
    Point target;
    std::vector<double> minimum,maximum;
    IKOptions options;
};
struct IKOutput { std::vector<double> rotations; int iterations=0; };
using IKSolver=std::function<IKOutput(const IKInput&)>;
IKOutput solverFABRIK(const IKInput& input);
/** Cyclic coordinate descent, tip to root. bendDirection biases a straight seed. */
IKOutput solverCCDIK(const IKInput& input);
struct IKResult { double positionError=0; int iterations=0; bool reached=false,limited=false,blocked=false; double actualError=0; };
/** Retained registered chain. Sprite owns the registration until dispose().
 * @ingroup Physics
 */
class IKController:public RefCountedObj {
    friend class IKTarget;
    friend class Sprite;
    friend class Part;
public:
    ~IKController() override;
    IKController& setTarget(const Point& target,int space=2);
    IKController& clearTarget(double recoverySeconds=.5);
    IKController& setInfluence(double influence);
    double getInfluence() const {return mInfluence;}
    IKController& setEnabled(bool enabled);
    bool isEnabled() const {return mOwner && mEnabled;}
    bool isPresent() const {return mOwner!=nullptr;}
    IKResult solve();
    IKResult getResult() const;
    std::string getError() const {return mError;}
    std::vector<Part*> getChain() const;
    void dispose();
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    SCRIPT_OBJECT_REF mIKControllerScriptObj;
#endif
    /// @cond INTERNAL
    std::vector<double> scriptControl(int operation,const std::vector<double>& values);
    /// @endcond
private:
    IKController(Sprite& owner,const std::vector<Part*>& chain,IKSolver solver,const IKOptions& options);
    Sprite* mOwner;
    std::vector<Part*> mParts;
    IKSolver mSolver;
    IKOptions mOptions;
    double mInfluence=1;
    bool mEnabled=true,mEvaluating=false;
    IKResult mResult;
    std::optional<Point> mLastWorldTarget;
    uint32_t mLastTip=0;
    std::string mError;
};
/// @cond INTERNAL
std::vector<double> encodeIKInput(const IKInput&);
IKInput decodeIKInput(const std::vector<double>&);
std::vector<double> encodeIKOutput(const IKOutput&);
IKOutput decodeIKOutput(const std::vector<double>&);
/// @endcond
}
#endif
