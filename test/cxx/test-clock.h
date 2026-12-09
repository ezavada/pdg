#pragma once

#include "pdg/sys/animated.h"
#include "pdg/sys/physicsbody.h"

namespace pdg_test {

// Isolated scheduler/solver tests exercise one component without a Scene.
// Forming these member pointers in a derived class preserves the production
// API's protected clock entry points and works with ordinary base instances.
struct AnimationClock : pdg::AnimatedBase {
    static bool advance(pdg::AnimatedBase& value, double seconds) {
        return (value.*&AnimationClock::animate)(seconds);
    }
};

struct PhysicsClock : pdg::PhysicsBody {
    static void advance(pdg::PhysicsBody& value, double seconds) {
        (value.*&PhysicsClock::step)(seconds);
    }
};

}
