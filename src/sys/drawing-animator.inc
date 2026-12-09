// Element controllers share Drawing storage without retaining their owning Drawing.
struct ElementControllerBinding {
    Element* element = nullptr;
    ElementType type = type_Line;
    std::function<void()> invalidate;
};

namespace {
std::vector<Point> morphPoints(const Polygon& polygon) {
    std::vector<Point> points;
    if(polygon.getPointCount()<3 || polygon.getPointCount()>1000000)
        throw std::invalid_argument("Polygon morphs require between 3 and 1000000 points");
    for(size_t i=0;i<polygon.getPointCount();++i) {
        const auto point=polygon.getPoint(i);
        if(!std::isfinite(point.x) || !std::isfinite(point.y))
            throw std::invalid_argument("Polygon morph coordinates must be finite");
        points.push_back(point);
    }
    return points;
}
void morphFinite(const std::vector<Point>& points) {
    if(points.size()<3 || points.size()>1000000) throw std::runtime_error("Invalid morph point count");
    for(const auto& point:points)
        if(!std::isfinite(point.x) || !std::isfinite(point.y)) throw std::runtime_error("Invalid morph coordinates");
}
uint32 morphEncodePoints(const std::vector<Point>& points,ISerializer* writer,bool writing) {
    morphFinite(points);uint32 size=writer->sizeof_uint(points.size());
    if(writing)writer->serialize_uint(points.size());
    // Exact floats: collinear correspondence vertices are not lossy screen positions.
    for(const auto& point:points){if(writing){writer->serialize_f(point.x);writer->serialize_f(point.y);}size+=8;}
    return size;
}
std::vector<Point> morphDecodePoints(IDeserializer* reader) {
    const auto count=reader->deserialize_uint();
    if(count<3 || count>1000000)throw std::runtime_error("Invalid morph point count");
    std::vector<Point> points;points.reserve(count);
    for(unsigned i=0;i<count;++i){const float x=reader->deserialize_f(),y=reader->deserialize_f();points.emplace_back(x,y);}
    morphFinite(points);return points;
}
const bool registeredElementMorph=[] {
    IDeserializer::registerClass<ElementController>();
    registerAnimationValueCodec({typeid(std::shared_ptr<Polygon>),"polygon-morph-points-v1",
        [](const std::any& value,ISerializer* writer,bool writing) { return morphEncodePoints(morphPoints(*std::any_cast<const std::shared_ptr<Polygon>&>(value)),writer,writing); },
        [](IDeserializer* reader)->std::any{return std::make_shared<Polygon>(morphDecodePoints(reader));}});
    return true;
}();
}

ElementController::ElementController() : mDetached(false) {}
ElementController::ElementController(const Attributes& attrs,const std::shared_ptr<ElementControllerBinding>& binding)
    : AnimatedAttributes<ElementController>(attrs),mElement(binding),mDetached(false) {
    if(binding->type==type_Polygon) {
        mCurrentPolygon=binding->element->controlPoints;
        mGeometry.emplace(0,Geometry{mCurrentPolygon,mCurrentPolygon});
    }
}
ISerializable* ElementController::CreateInstance(){return new ElementController();}
void ElementController::requirePolygon() const {
    if(mDetached)throw std::logic_error("The Drawing element has been removed");
    if(auto binding=mElement.lock();binding && binding->type!=type_Polygon)
        throw std::logic_error("Geometry morphing supports polygon elements only");
    if(mCurrentPolygon.empty())throw std::logic_error("Geometry morphing supports polygon elements only");
}
Polygon ElementController::getPolygon() const {requirePolygon();return Polygon(mCurrentPolygon);}
ElementController& ElementController::morph(const ElementRef& target,double seconds,EasingFunc easing) {
    if(target.type()!=type_Polygon)throw std::invalid_argument("Morph destination must be a polygon element");
    Polygon polygon(target.getControlPoints());return morph(polygon,seconds,easing);
}
ElementController& ElementController::morph(const ElementController& target,double seconds,EasingFunc easing) {
    auto polygon=target.getPolygon();return morph(polygon,seconds,easing);
}
ElementController& ElementController::morph(const Polygon& target,double seconds,EasingFunc easing) {
    requirePolygon();auto points=morphPoints(target);validateAnimationDuration(seconds);
    if(!easing)throw std::invalid_argument("Morph easing must be valid");
    if(points.size()!=mCurrentPolygon.size())throw std::invalid_argument("Morph point counts must match; call prepareMorph first");
    // Semantic commands preserve destination snapshots and capture the source at
    // actual activation, including sequence/repeat/rate/yoyo execution.
    if(seconds==0 && !isRecordingOperation() && !mAppendAnimation && !mDelaySeconds && !mScriptAcquiring){applyGeometry(points,0,easing);return *this;}
    const bool deferred=isRecordingOperation() || mAppendAnimation || mWaitPending || mDelaySeconds>0;
    if(deferred && recordOperation("morph",captureAnimationArguments(target,seconds,easing),true))return *this;
    applyGeometry(points,seconds,easing);return *this;
}
ElementController& ElementController::setPolygon(const Polygon& polygon) {
    requirePolygon();auto points=morphPoints(polygon);
    if(recordOperation("setPolygon",captureAnimationArguments(polygon)))return *this;
    validateImmediateOperation();
    cancelAnimation(&mGeometryProgress);
    applyGeometry(points,0,linearTween);return *this;
}
void ElementController::applyGeometry(const std::vector<Point>& points,double seconds,EasingFunc easing) {
    if(seconds && points.size()!=mCurrentPolygon.size())throw std::invalid_argument("Morph point counts changed before activation");
    pruneGeometry();
    while(mGeometry.contains(mNextGeometry)){if(++mNextGeometry>=16000000)mNextGeometry=1;}
    beginAnimationRequest();
    prepareAnimation(&mGeometryProgress);
    const auto id=mNextGeometry;
    if(++mNextGeometry>=16000000)mNextGeometry=1;
    mGeometry.emplace(id,Geometry{seconds?mCurrentPolygon:points,points});
    mGeometrySelector=static_cast<float>(id);mGeometryProgress=0;
    if(seconds==0)mGeometryProgress=1;
    else scheduleAnimation(&mGeometryProgress,1,seconds,easing);
    finishAnimationRequest();publishGeometry();
}
void ElementController::pruneGeometry() {
    const auto reachable=animationChannelSamples(&mGeometrySelector);
    std::set<unsigned> ids;
    for(float value:reachable)if(std::isfinite(value) && value>=0 && value==std::floor(value))ids.insert(static_cast<unsigned>(value));
    for(auto it=mGeometry.begin();it!=mGeometry.end();)if(!ids.contains(it->first))it=mGeometry.erase(it);else ++it;

}
void ElementController::publishGeometry() {
    if(mDetached || mCurrentPolygon.empty())return;
    if(mGeometrySelector==mPublishedGeometrySelector && mGeometryProgress==mPublishedGeometryProgress)return;
    if(!std::isfinite(mGeometrySelector) || mGeometrySelector<0 || mGeometrySelector!=std::floor(mGeometrySelector) ||
        !std::isfinite(mGeometryProgress))throw std::runtime_error("Invalid morph sample");
    const auto found=mGeometry.find(static_cast<unsigned>(mGeometrySelector));
    if(found==mGeometry.end())throw std::runtime_error("Missing retained polygon morph state");
    const auto& geometry=found->second;
    const double t=mGeometryProgress;
    bool changed=false;
    if(t==0 || t==1) {
        const auto& endpoint=t==0?geometry.from:geometry.to;
        changed=mCurrentPolygon!=endpoint;
        if(changed)mCurrentPolygon=endpoint;
    } else {
        changed=mCurrentPolygon.size()!=geometry.to.size();
        if(changed)mCurrentPolygon.resize(geometry.to.size());
        const auto* source=geometry.from.data();const auto* delta=geometry.delta.data();
        auto* output=mCurrentPolygon.data();
        for(size_t i=0;i<geometry.to.size();++i) {
            // Easing overshoot is supported; doubles prevent intermediate float overflow.
            const float x=source[i].x+delta[i][0]*t,y=source[i].y+delta[i][1]*t;
            if(!std::isfinite(x) || !std::isfinite(y))throw std::runtime_error("Morph easing produced nonfinite geometry");
            changed|=x!=output[i].x || y!=output[i].y;
            output[i].x=x;output[i].y=y;
        }
    }
    if(changed)if(auto binding=mElement.lock();binding && binding->element) {
        auto* polygon=static_cast<PolygonElement*>(binding->element);
        polygon->polygon.replacePoints(mCurrentPolygon);
        polygon->controlPoints=mCurrentPolygon;
        binding->invalidate();
    }
    mPublishedGeometrySelector=mGeometrySelector;mPublishedGeometryProgress=mGeometryProgress;
}
std::vector<const float*> ElementController::tweenFields() const {
    auto fields=AnimatedAttributesBase::tweenFields();fields.push_back(&mGeometrySelector);fields.push_back(&mGeometryProgress);return fields;
}
void ElementController::animationValuesChanged() {AnimatedAttributesBase::animationValuesChanged();publishGeometry();}
bool ElementController::animationChannelsConflict(float* a,float* b) const {
    const bool ga=a==&mGeometrySelector || a==&mGeometryProgress,gb=b==&mGeometrySelector || b==&mGeometryProgress;
    return (ga && gb) || AnimatedAttributesBase::animationChannelsConflict(a,b);
}
void ElementController::cancelAnimation(float* value) {
    AnimatedAttributesBase::cancelAnimation(value);
}
void ElementController::geometryEdited() {
    cancelAnimation(&mGeometryProgress);
    if(auto binding=mElement.lock();binding && binding->type==type_Polygon) {
        auto points=binding->element->controlPoints;
        applyGeometry(points,0,linearTween);
    }
}
void ElementController::detachElement(){mDetached=true;mElement.reset();cancelSchedule();}
void ElementController::resetElementAttributes(const Attributes& attrs){
    std::vector<Animation> geometry;
    for(const auto& track:mAnimations)if(track.value==&mGeometryProgress)geometry.push_back(track);
    const auto fields=tweenFields();
    for(size_t i=0;i+2<fields.size();++i)cancelAnimation(const_cast<float*>(fields[i]));
    assignAttributes(attrs);
    mAnimations.insert(mAnimations.end(),geometry.begin(),geometry.end());
}

uint32 ElementController::getSerializedSize(ISerializer* writer) const {
    uint32 size=1;
    size+=DrawingSnapshot::attributesSize(Attributes(*this),writer);
    size+=writer->sizeof_bool(!mCurrentPolygon.empty())+4;
    if(!mCurrentPolygon.empty())size+=morphEncodePoints(mCurrentPolygon,writer,false);
    size+=writer->sizeof_uint(mGeometry.size());
    for(const auto& [id,geometry]:mGeometry)size+=writer->sizeof_uint(id)+morphEncodePoints(geometry.from,writer,false)+morphEncodePoints(geometry.to,writer,false);
    size+=9+writer->sizeof_uint(mAttributeStarts.size())+writer->sizeof_uint(mAnimations.size())+8*mAnimations.size();
    size+=53*mAttributeStarts.size();
    return size+AnimatedBase::getSerializedSize(writer);
}
void ElementController::serialize(ISerializer* writer) const {
    if(mDetached)throw std::runtime_error("Cannot save a removed element controller");
    writer->serialize_1u(1);DrawingSnapshot::writeAttributes(Attributes(*this),writer);
    writer->serialize_bool(!mCurrentPolygon.empty());if(!mCurrentPolygon.empty())morphEncodePoints(mCurrentPolygon,writer,true);
    writer->serialize_uint(mGeometry.size());writer->serialize_4u(mNextGeometry);
    for(const auto& [id,geometry]:mGeometry){writer->serialize_uint(id);morphEncodePoints(geometry.from,writer,true);morphEncodePoints(geometry.to,writer,true);}
    writer->serialize_1u((mMatrixActive?1:0)|(mFramesActive?2:0));writer->serialize_4(mFirstFrame);writer->serialize_4(mLastFrame);
    writer->serialize_uint(mAttributeStarts.size());
    for(const auto& [operation,start]:mAttributeStarts){writer->serialize_8u(operation);writer->serialize_1u(start.kind);writer->serialize_4(start.first);writer->serialize_4(start.last);for(int c=0;c<3;++c)for(int r=0;r<3;++r)writer->serialize_f(start.matrix[c][r]);}
    writer->serialize_uint(mAnimations.size());for(const auto& track:mAnimations)writer->serialize_8u(track.operation);
    AnimatedBase::serialize(writer);
}
void ElementController::deserialize(IDeserializer* reader) {
    if(mDetached)throw std::runtime_error("Cannot restore a removed element controller");
    if(reader->deserialize_1u()!=1)throw std::runtime_error("Unsupported element controller snapshot");
    Attributes attrs;auto texture=DrawingSnapshot::readAttributes(attrs,reader,6);
    auto points=reader->deserialize_bool()?morphDecodePoints(reader):std::vector<Point>{};
    if(auto binding=mElement.lock();binding && (binding->type==type_Polygon)!=!points.empty())throw std::runtime_error("Controller snapshot geometry type differs");
    const auto count=reader->deserialize_uint(),next=reader->deserialize_4u();
    if(count>100000 || !next || next>=16000000)throw std::runtime_error("Invalid retained morph state count");
    std::map<unsigned,Geometry> geometries;
    for(unsigned i=0;i<count;++i){const auto id=reader->deserialize_uint();auto from=morphDecodePoints(reader),to=morphDecodePoints(reader);
        if(id>=16000000 || from.size()!=to.size() || !geometries.emplace(id,Geometry{std::move(from),std::move(to)}).second)throw std::runtime_error("Invalid retained morph state");}
    const auto flags=reader->deserialize_1u();const auto first=reader->deserialize_4(),last=reader->deserialize_4();
    const auto startCount=reader->deserialize_uint();if(flags>3 || startCount>1000000)throw std::runtime_error("Invalid attribute animation snapshot");
    std::map<uint64,AttributeStart> starts;
    for(unsigned i=0;i<startCount;++i){const auto operation=reader->deserialize_8u();const auto kind=reader->deserialize_1u();
        if(kind>AttributeStart::Skew)throw std::runtime_error("Invalid attribute animation start");
        AttributeStart start(static_cast<AttributeStart::Kind>(kind));start.first=reader->deserialize_4();start.last=reader->deserialize_4();
        for(int c=0;c<3;++c)for(int r=0;r<3;++r){start.matrix[c][r]=reader->deserialize_f();if(!std::isfinite(start.matrix[c][r]))throw std::runtime_error("Invalid attribute animation matrix");}
        if(!starts.emplace(operation,start).second)throw std::runtime_error("Duplicate attribute animation start");}
    const auto operationCount=reader->deserialize_uint();if(operationCount>1000000)throw std::runtime_error("Too many attribute tracks");
    std::vector<uint64> operations;for(unsigned i=0;i<operationCount;++i)operations.push_back(reader->deserialize_8u());
    assignAttributes(attrs);mCurrentPolygon=std::move(points);mGeometry=std::move(geometries);mNextGeometry=next;
    mPublishedGeometrySelector=-1;
    mMatrixActive=flags&1;mFramesActive=flags&2;mFirstFrame=first;mLastFrame=last;
    struct Restoring{bool& value;bool before;explicit Restoring(bool& flag):value(flag),before(flag){value=true;}~Restoring(){value=before;}} restoring(mAnimating);
    AnimatedBase::deserialize(reader);
    if(operations.size()!=mAnimations.size())throw std::runtime_error("Attribute track state differs from schedule");
    for(size_t i=0;i<operations.size();++i){mAnimations[i].operation=operations[i];mAnimationOperation=std::max(mAnimationOperation,operations[i]);}
    mAttributeStarts=std::move(starts);
    if(auto binding=mElement.lock();binding && binding->type==type_Polygon) {
        auto* polygon=static_cast<PolygonElement*>(binding->element);polygon->polygon.replacePoints(mCurrentPolygon);polygon->controlPoints=mCurrentPolygon;binding->invalidate();
    }
}

#include "animation-operations-elementcontroller.inc"
