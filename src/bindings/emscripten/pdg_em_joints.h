#ifndef PDG_EM_JOINTS_H_INCLUDED
#define PDG_EM_JOINTS_H_INCLUDED
#include "pdg/sys/joint.h"
#include "pdg/sys/ik.h"
#include "pdg/sys/bone.h"
#include "pdg/sys/physicsbody.h"
#include <emscripten/val.h>
namespace pdg {
inline std::vector<double> browserJointValues(const emscripten::val& value){
    if(!emscripten::val::global("Array").call<bool>("isArray",value))throw std::invalid_argument("Expected joint array");
    auto count=value["length"].as<unsigned>();if(count>50000)throw std::invalid_argument("Joint array too long");std::vector<double> values;
    for(unsigned i=0;i<count;++i){auto v=value[i];if(v.typeOf().as<std::string>()!="number")throw std::invalid_argument("Expected joint number");values.push_back(v.as<double>());}return values;
}
inline emscripten::val browserJointCommand(Joint& joint,double operation,const emscripten::val& value){return browserPartCall([&]{if(!std::isfinite(operation)||operation<0||operation>100||operation!=std::floor(operation))throw std::invalid_argument("Invalid joint operation");auto values=joint.scriptCommand(int(operation),browserJointValues(value));auto result=emscripten::val::array();for(unsigned i=0;i<values.size();++i)result.set(i,values[i]);return result;});}
inline std::shared_ptr<Joint> browserCreateJoint(PhysicsBody& body,PhysicsBody& other,const emscripten::val& values){return browserPartCall([&]{return browserRetain(&body.createJoint(other,JointAttributes::decode(browserJointValues(values))));});}
struct BrowserJointResponse:JointResponseSolver {
    emscripten::val callback;
    explicit BrowserJointResponse(emscripten::val value):callback(value){}
    double effort(const JointCoordinateSample& sample)override{auto result=callback(sample.position,sample.velocity,sample.seconds);if(result.typeOf().as<std::string>()!="number")throw std::runtime_error("Joint response must return a synchronous number");return result.as<double>();}
};
inline void browserJointResponse(Joint& joint,const std::string& coordinate,const emscripten::val& callback){browserPartCall([&]{if(callback.isUndefined())joint.solvers.reset(coordinate);else{if(callback.typeOf().as<std::string>()!="function")throw std::invalid_argument("Expected joint response callback");joint.solvers.setResponse(coordinate,std::make_unique<BrowserJointResponse>(callback));}});}
inline void browserJointBreakHandler(Joint& joint,const emscripten::val& callback){browserPartCall([&]{if(callback.isUndefined())joint.onBreak({});else{if(callback.typeOf().as<std::string>()!="function")throw std::invalid_argument("Expected break callback");auto saved=std::make_shared<BrowserJointResponse>(callback);joint.onBreak([saved](const JointBreakInfo& info){double result=saved->effort({double(info.reason),info.force,info.torque});if(!std::isfinite(result))throw std::runtime_error("Joint break callback failed");});}});}

#ifdef PDG_SPRITER_SUPPORT
inline emscripten::val browserBoneJointAttributes(Bone& bone,int operation,const emscripten::val& input){return browserPartCall([&]{auto values=bone.scriptJointAttributes(operation,browserJointValues(input));auto result=emscripten::val::array();for(unsigned i=0;i<values.size();++i)result.set(i,values[i]);return result;});}
#endif

inline emscripten::val browserGearControl(Gear& gear,double operation,const emscripten::val& value){return browserPartCall([&]{if(!std::isfinite(operation)||operation<0||operation>2||operation!=std::floor(operation))throw std::invalid_argument("Invalid gear operation");auto values=gear.scriptControl(int(operation),browserJointValues(value));auto result=emscripten::val::array();for(unsigned i=0;i<values.size();++i)result.set(i,values[i]);return result;});}
inline std::shared_ptr<Gear> browserGearFactory(const emscripten::val& source,const emscripten::val& target,double ratio,double phase,double torque,int mode,bool capture) {
    return browserPartCall([&] {auto* a=source.as<AnimatedBase*>(emscripten::allow_raw_pointers());auto* b=target.as<AnimatedBase*>(emscripten::allow_raw_pointers());auto* result=gearFromParameters(a,b,ratio,phase,torque,mode,capture);result->addRef();std::shared_ptr<Gear> handle(result,[](Gear* p){p->release();});auto lease=std::make_shared<std::pair<emscripten::val,emscripten::val>>(source,target);result->retainEndpointLease(lease,[lease](bool a,bool b){return !(a && lease->first.call<bool>("isDeleted")) && !(b && lease->second.call<bool>("isDeleted"));});return handle;});
}

inline emscripten::val browserIKNumbers(const std::vector<double>& values){auto out=emscripten::val::array();for(unsigned i=0;i<values.size();++i)out.set(i,values[i]);return out;}
inline emscripten::val browserIKBuiltin(const emscripten::val& values){return browserPartCall([&]{return browserIKNumbers(encodeIKOutput(solverFABRIK(decodeIKInput(browserJointValues(values)))));});}
inline emscripten::val browserCCDIKBuiltin(const emscripten::val& values){return browserPartCall([&]{return browserIKNumbers(encodeIKOutput(solverCCDIK(decodeIKInput(browserJointValues(values)))));});}
inline emscripten::val browserIKControl(IKController& controller,double operation,const emscripten::val& values){return browserPartCall([&]{if(!std::isfinite(operation)||operation!=std::floor(operation)||operation<0||operation>7)throw std::invalid_argument("Invalid IK operation");return browserIKNumbers(controller.scriptControl(int(operation),browserJointValues(values)));});}
inline std::shared_ptr<IKController> browserCreateIK(Sprite& sprite,const emscripten::val& values,const emscripten::val& callback,int builtin){return browserPartCall([&]{auto packet=browserJointValues(values);if(packet.size()<5)throw std::invalid_argument("IK requires options and two Parts");IKOptions options;options.tolerance=packet[0];if(!std::isfinite(packet[1])||packet[1]!=std::floor(packet[1])||packet[1]<1||packet[1]>256)throw std::invalid_argument("Invalid IK iterations");options.maxIterations=int(packet[1]);if(!std::isfinite(packet[2])||packet[2]!=std::floor(packet[2])||std::abs(packet[2])>1)throw std::invalid_argument("Invalid IK bend direction");options.bendDirection=int(packet[2]);std::vector<Part*> parts;for(size_t i=3;i<packet.size();++i){if(!std::isfinite(packet[i])||packet[i]!=std::floor(packet[i])||packet[i]<0||packet[i]>4294967295.0)throw std::invalid_argument("Invalid IK Part");auto* p=sprite.getPart(PartId(packet[i]));if(!p)throw std::invalid_argument("Unknown IK Part");parts.push_back(p);}if(builtin<0||builtin>2)throw std::invalid_argument("Invalid IK solver identity");IKSolver solver=builtin==2?solverCCDIK:solverFABRIK;if(!builtin){if(callback.typeOf().as<std::string>()!="function")throw std::invalid_argument("Expected IK solver callback");auto saved=std::make_shared<emscripten::val>(callback);solver=[saved](const IKInput& input){
    auto response=(*saved)(browserIKNumbers(encodeIKInput(input)));
    if(!response["error"].isUndefined())throw std::runtime_error(response["error"].as<std::string>());
    return decodeIKOutput(browserJointValues(response["value"]));
};}return browserRetain(sprite.createIK(parts,std::move(solver),options));});}
inline uint32_t browserIKCount(Sprite& sprite){return sprite.getIKControllers().size();}
inline std::shared_ptr<IKController> browserIKAt(Sprite& sprite,uint32_t index){return browserPartCall([&]{auto controllers=sprite.getIKControllers();if(index>=controllers.size())throw std::out_of_range("IK controller index");return browserRetain(controllers[index]);});}
inline void browserPartIKTarget(Part& part,const Point& target,int space){browserPartCall([&]{part.setIKTarget(target,space);});}
}
#endif
