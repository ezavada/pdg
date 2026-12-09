// Articulated engine throughput, including animation publication, without drawing.
#include "pdg/sys/initializer.h"
#include "pdg/sys/sprite.h"
#include "pdg/sys/spritelayer.h"
#include "pdg/sys/animationphysics.h"
#include "pdg-main.h"
#include "spritemanager.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <vector>
namespace {
using Clock=std::chrono::steady_clock;
double milliseconds(Clock::time_point start){return std::chrono::duration<double,std::milli>(Clock::now()-start).count();}
struct Rig {pdg::Sprite* sprite;pdg::Sprite* axle;};
}
namespace pdg {
bool Initializer::allowHorizontalOrientation() throw() { return true; }
bool Initializer::allowVerticalOrientation() throw() { return true; }
const char *Initializer::getAppName(bool) throw() { return "PDG Rig Performance"; }
const char *Initializer::getMainResourceFileName() throw() { return nullptr; }
bool Initializer::installGlobalHandlers() throw() { return false; }
bool Initializer::getGraphicsEnvironmentDimensions(Rect, Rect, long &w, long &h, uint8 &d) throw() {
    w = h = 1;
    d = 32;
    return false;
}
} // namespace pdg
int main() {
    try {
        if(pdg::main_initManagers()!=0)throw std::runtime_error("Manager initialization failed");
        const auto path=(std::filesystem::path(__FILE__).parent_path()/"../../data/spriter-regression/arm.scml").lexically_normal().string();
        std::cout<<"rigs,parts,setup_ms,mean_step_ms,p95_step_ms,mode_switch_ms,flip_ms\n";
        for(int count:{1,10,50,100}) {
#ifdef PDG_NO_GUI
            auto* layer=pdg::createSpriteLayer();
#else
            auto* layer=pdg::createSpriteLayer(nullptr);
#endif
            layer->setUseChipmunkPhysics(true);layer->setGravity(981);layer->setDamping(1);
            std::vector<Rig> rigs;
            auto start=Clock::now();
            for(int n=0;n<count;++n) {
                auto* sprite=layer->createSpriteFromSpriterFile(path.c_str());
                sprite->pauseAnimation();sprite->enableAnimationPose("reference");sprite->setLocation(n*500,0);
                sprite->setupRigPhysics(30);
                for(const auto& name:sprite->getPartNames())sprite->findPart(name)->collider.setCollisionMask(0);
                auto* axle=layer->createSprite();axle->setLocation(n*500,0);axle->setupPhysicsBody().setMode(pdg::physicsBody_Kinematic);
                axle->physics.createJoint(sprite->findPart("shoulder")->physics,pdg::hingeJoint());
                sprite->physics.addContinuousTorque(300000);
                rigs.push_back({sprite,axle});
            }
            const double setup=milliseconds(start);
            auto tick=[&]{pdg::SpriteManager::getSingletonInstance()->stepRigPhysics(10);layer->animateLayer(10);};
            for(int i=0;i<50;++i)tick();
            std::vector<double> samples;
            for(int i=0;i<200;++i){start=Clock::now();tick();samples.push_back(milliseconds(start));}
            double sum=0;for(double ms:samples)sum+=ms;std::sort(samples.begin(),samples.end());
            start=Clock::now();
            for(auto r:rigs){r.sprite->physics.stopAllForces();r.sprite->setRigPhysicsDriveSettings({100000,100000,4,1},"shoulder");r.sprite->setRigPhysicsMode(pdg::rigPhysics_Driven,"shoulder",false,0);r.sprite->setRigPhysicsMode(pdg::rigPhysics_Dynamic,"shoulder",false,0);}
            const double switches=milliseconds(start);
            start=Clock::now();for(auto r:rigs){r.sprite->setFlipX(true);r.sprite->setFlipX(false);}
            const double flips=milliseconds(start);
            for(auto r:rigs)if(!std::isfinite(r.sprite->physics.getMomentOfInertia()+r.sprite->physics.getAngularMomentum()))throw std::runtime_error("Nonfinite assembly");
            std::cout<<count<<','<<count*3<<','<<setup<<','<<sum/samples.size()<<','<<samples[size_t(samples.size()*.95)]<<','<<switches<<','<<flips<<std::endl;
            pdg::cleanupLayer(layer);
        }
        return 0;
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
