#include "pdg/sys/animated.h"
#include "pdg/sys/physicsbody.h"
#include <cmath>
#include <limits>
#include <stdexcept>
namespace pdg {
namespace {
struct PhysicsCommand {const char* name;size_t size;};
constexpr PhysicsCommand physicsCommands[]={
    {"setMode",1},
    {"setMass",1},
    {"setMomentOfInertia",1},
    {"setLinearDamping",1},
    {"setAngularDamping",1},
    {"setFriction",1},
    {"setRestitution",1},
    {"setVelocity",2},
    {"setSpeed",1},
    {"setVelocityInRadians",2},
    {"setAngularVelocity",1},
    {"teleport",3},
    {"applyImpulse",2},
    {"applyAngularImpulse",1},
    {"applyForce",4},
    {"applyTorque",3},
    {"addContinuousForce",2},
    {"addContinuousTorque",1},
    {"stopAllForces",0},
    {"stopMoving",0},
    {"stopSpinning",0},
    {"setDriveTarget",8},
    {"clearDrive",0},
    {"setBreakAngularSpeed",1},
};
void executePhysicsCommand(PhysicsBody& body,int operation,const std::vector<double>& v){
    if(operation<0||size_t(operation)>=std::size(physicsCommands))throw std::invalid_argument("Unknown physics script operation");
    const auto size=physicsCommands[operation].size;
    if(v.size()!=size && !(operation==12&&v.size()==4) && !(operation==14&&v.size()==6))throw std::invalid_argument("Wrong physics script argument count");
    for(double value:v)if(!std::isfinite(value))throw std::invalid_argument("Physics script arguments must be finite");
    auto integer=[](double value){if(value!=std::floor(value)||value<std::numeric_limits<int>::min()||value>std::numeric_limits<int>::max())throw std::invalid_argument("Expected an integer physics setting");return int(value);};
    switch(operation){
    case 0: body.setMode(integer(v[0]));break;
    case 1: body.setMass(v[0]);break;
    case 2: body.setMomentOfInertia(v[0]);break;
    case 3: body.setLinearDamping(v[0]);break;
    case 4: body.setAngularDamping(v[0]);break;
    case 5: body.setFriction(v[0]);break;
    case 6: body.setRestitution(v[0]);break;
    case 7: body.setVelocity(v[0],v[1]);break;
    case 8: body.setSpeed(v[0]);break;
    case 9: body.setVelocityInRadians(v[0],v[1]);break;
    case 10: body.setAngularVelocity(v[0]);break;
    case 11: body.teleport(Point(v[0],v[1]),v[2]);break;
    case 12: if(v.size()==4)body.applyImpulse(Vector(v[0],v[1]),Point(v[2],v[3]));else body.applyImpulse(Vector(v[0],v[1]));break;
    case 13: body.applyAngularImpulse(v[0]);break;
    case 14: if(v.size()==6)body.applyForce(Vector(v[0],v[1]),Point(v[4],v[5]),v[2],v[3]);else body.applyForce(Vector(v[0],v[1]),v[2],v[3]);break;
    case 15: body.applyTorque(v[0],v[1],v[2]);break;
    case 16: body.addContinuousForce(Vector(v[0],v[1]));break;
    case 17: body.addContinuousTorque(v[0]);break;
    case 18: body.stopAllForces();break;
    case 19: body.stopMoving();break;
    case 20: body.stopSpinning();break;
    case 21: body.setDriveTarget(Point(v[0],v[1]),v[2],v[3],v[4],v[5],v[6],integer(v[7]));break;
    case 22: body.clearDrive();break;
    case 23: body.setBreakAngularSpeed(v[0]);break;
    }
}
double physicsCommandDuration(int operation,const std::vector<double>& values){
    if(operation==14)return values.at(2)+values.at(3);
    if(operation==15)return values.at(1)+values.at(2);
    return 0;
}
const bool registeredPhysicsCommands=[](){
    for(size_t operation=0;operation<std::size(physicsCommands);++operation){
        registerAnimationOperation(std::string("@physics:")+physicsCommands[operation].name,
            [operation](AnimatedBase& target,const AnimationArguments& arguments){
                auto* body=target.scriptPhysicsBody();if(!body)return false;
                std::vector<double> values;for(const auto& argument:arguments)values.push_back(animationArgument<double>(argument));
                executePhysicsCommand(*body,int(operation),values);return true;
            },[operation](const AnimationArguments& arguments){
                std::vector<double> values;for(const auto& argument:arguments)values.push_back(animationArgument<double>(argument));
                return physicsCommandDuration(int(operation),values);
            });
    }
    return true;
}();
}
PhysicsScript::PhysicsScript(AnimationScript& recorder){recorder.addRef();mRecorder=std::shared_ptr<AnimationScript>(&recorder,[](AnimationScript* value){value->release();});}
PhysicsScript AnimationScript::getPhysics(){return PhysicsScript(*this);}
AnimationScript& AnimationScript::recordPhysicsCommand(int operation,const std::vector<double>& values){
    // Validate against a detached body without changing any playback owner.
    PhysicsBody validation;executePhysicsCommand(validation,operation,values);
    AnimationArguments arguments;for(double value:values)arguments.push_back(captureAnimationArgument(value));
    recordOperation(std::string("@physics:")+physicsCommands[operation].name,std::move(arguments));return *this;
}
}
