#include "pdg/sys/soundspatial.h"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <stdexcept>
#include "nlohmann/json.hpp"
namespace pdg {
namespace {
bool finitePoint(const Point& p) {return std::isfinite(p.x) && std::isfinite(p.y);}
double distance(const Point& a,const Point& b) {return std::hypot(double(a.x)-b.x,double(a.y)-b.y);}
}
void SoundSpatialProfile::validate() const {
    if (!finitePoint(listener) || !finitePoint(left) || !finitePoint(right) || !std::isfinite(orientation) ||
        !std::isfinite(unitsPerMeter) || unitsPerMeter<=0 || !std::isfinite(referenceDistance) || referenceDistance<0 ||
        !std::isfinite(maximumDistance) || maximumDistance<=referenceDistance ||
        !std::isfinite(panDistance) || panDistance<0 || !std::isfinite(dopplerStrength) || dopplerStrength<0 ||
        !std::isfinite(propagationSpeed) || propagationSpeed<=0 || !std::isfinite(maximumPitchRatio) || maximumPitchRatio<1 || maximumPitchRatio>4 ||
        !std::isfinite(smoothingSeconds) || smoothingSeconds<0 || (stereoPair && distance(left,right)==0))
        throw std::invalid_argument("invalid sound spatial profile");
}
Point SoundSpatialProfile::midpoint() const {return stereoPair?Point((double(left.x)+right.x)/2,(double(left.y)+right.y)/2):listener;}
SoundSpatialResult evaluateSoundSpatial(const SoundSpatialProfile& p,const Point& source,const Vector& sv,const Vector& lv,float manualPan,bool gain,bool pan,bool doppler) {
    p.validate();
    if (!finitePoint(source) || !std::isfinite(sv.x) || !std::isfinite(sv.y) || !std::isfinite(lv.x) || !std::isfinite(lv.y) || !std::isfinite(manualPan))
        throw std::invalid_argument("nonfinite spatial sound sample");
    const auto center=p.midpoint();
    const double dx=double(source.x)-center.x,dy=double(source.y)-center.y;
    double rx=std::cos(p.orientation),ry=std::sin(p.orientation);
    const double separation=p.stereoPair?distance(p.left,p.right):0;
    if (p.stereoPair) {rx=(double(p.right.x)-p.left.x)/separation;ry=(double(p.right.y)-p.left.y)/separation;}
    const double panMeters=p.panDistance>0?p.panDistance:p.stereoPair?separation/(2*p.unitsPerMeter):20;
    SoundSpatialResult result;
    result.pan=std::clamp(pan?float((dx*rx+dy*ry)/(panMeters*p.unitsPerMeter)):manualPan,-1.0f,1.0f);
    const double angle=(result.pan+1)*std::numbers::pi/4;
    auto attenuation=[&](const Point& listener) {
        return gain?std::clamp((p.maximumDistance-distance(source,listener)/p.unitsPerMeter)/(p.maximumDistance-p.referenceDistance),0.0,1.0):1;
    };
    result.left=float(std::cos(angle)*attenuation(p.stereoPair?p.left:p.listener));
    result.right=float(std::sin(angle)*attenuation(p.stereoPair?p.right:p.listener));
    const double radius=std::hypot(dx,dy);
    if (doppler && radius>1e-9 && p.dopplerStrength>0) {
        const double sourceRadial=(sv.x*dx+sv.y*dy)/(radius*p.unitsPerMeter)*p.dopplerStrength;
        const double listenerRadial=(lv.x*dx+lv.y*dy)/(radius*p.unitsPerMeter)*p.dopplerStrength;
        const double bound=p.propagationSpeed*0.9;
        const double ratio=(p.propagationSpeed+std::clamp(listenerRadial,-bound,bound))/(p.propagationSpeed+std::clamp(sourceRadial,-bound,bound));
        result.dopplerOctaves=float(std::log2(std::clamp(ratio,1/p.maximumPitchRatio,p.maximumPitchRatio)));
    }
    return result;
}

std::string SoundSpatialProfile::exportDefinition() const {
    validate();using J=nlohmann::json;
    return J{{"version",1},{"listener",{listener.x,listener.y}},{"left",{left.x,left.y}},{"right",{right.x,right.y}},
        {"stereoPair",stereoPair},{"unitsPerMeter",unitsPerMeter},{"orientation",orientation},
        {"referenceDistance",referenceDistance},{"maximumDistance",maximumDistance},{"panDistance",panDistance},
        {"dopplerStrength",dopplerStrength},{"propagationSpeed",propagationSpeed},{"maximumPitchRatio",maximumPitchRatio},{"smoothingSeconds",smoothingSeconds}}.dump();
}
SoundSpatialProfile SoundSpatialProfile::importDefinition(const std::string& json) {
    if(json.size()>16384)throw std::length_error("audio profile definition exceeds its byte limit");
    const auto value=nlohmann::json::parse(json);
    if(!value.is_object() || !value.at("version").is_number_integer() || value.at("version").get<int>()!=1)throw std::invalid_argument("unsupported audio profile definition version");
    SoundSpatialProfile profile;
    auto point=[&](const char* field){const auto& p=value.at(field);if(!p.is_array() || p.size()!=2 || !p[0].is_number() || !p[1].is_number())throw std::invalid_argument("invalid audio listener point");return Point(p[0].get<double>(),p[1].get<double>());};
    profile.listener=point("listener");profile.left=point("left");profile.right=point("right");profile.stereoPair=value.at("stereoPair").get<bool>();
    profile.unitsPerMeter=value.at("unitsPerMeter").get<double>();
    profile.orientation=value.at("orientation").get<double>();
    profile.referenceDistance=value.at("referenceDistance").get<double>();
    profile.maximumDistance=value.at("maximumDistance").get<double>();
    profile.panDistance=value.at("panDistance").get<double>();
    profile.dopplerStrength=value.at("dopplerStrength").get<double>();
    profile.propagationSpeed=value.at("propagationSpeed").get<double>();
    profile.maximumPitchRatio=value.at("maximumPitchRatio").get<double>();
    profile.smoothingSeconds=value.at("smoothingSeconds").get<double>();
    profile.validate();return profile;
}
}
