#ifndef PDG_GEAR_H_INCLUDED
#define PDG_GEAR_H_INCLUDED
#include "pdg/sys/animated.h"
#include <memory>
#include <optional>
#include <limits>
namespace pdg {
enum GearMode { gear_Auto=0, gear_Animated=1, gear_Physical=2 };
struct GearAttributes {
    std::optional<double> ratio, phase, maxTorque;
    std::optional<int> mode;
};
/** Retained rotation coupling. Dispose explicitly to release its endpoints. */
class Gear : public RefCountedObj {
public:
    Gear(AnimatedBase& source, AnimatedBase& target, const GearAttributes& attributes = {});
    ~Gear() override;
    GearAttributes getAttributes() const;
    Gear& updateAttributes(const GearAttributes& patch);
    Gear& resetAttributes(const GearAttributes& attributes);
    bool isActive() const;
    std::string getError() const;
    void dispose();
    /// @cond INTERNAL
    void retainEndpointLease(std::shared_ptr<void> lease, std::function<bool(bool,bool)> usable = {});
    std::vector<double> scriptControl(int operation, const std::vector<double>& values);
    /// @endcond
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    SCRIPT_OBJECT_REF mGearScriptObj;
#endif
private:
    struct State;
    std::shared_ptr<void> mEndpointLease;
    std::shared_ptr<State> mState;
};
/// Returned heap object belongs to the caller; retain/release or delete it.
Gear* gear(AnimatedBase& source, AnimatedBase& target, const GearAttributes& attributes = {});
Gear* gearFromParameters(AnimatedBase* source, AnimatedBase* target, double ratio, double phase, double maxTorque, int mode, bool capturePhase);
}
#endif
