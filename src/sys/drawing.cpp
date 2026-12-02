// -----------------------------------------------
//  drawing.cpp
//
// Written by Ed Zavada, 2025
// Copyright (c) 2024, Dream Rock Studios, LLC
//
// Permission is hereby granted, free of charge, to any person obtaining a
// copy of this software and associated documentation files (the
// "Software"), to deal in the Software without restriction, including
// without limitation the rights to use, copy, modify, merge, publish,
// distribute, sublicense, and/or sell copies of the Software, and to permit
// persons to whom the Software is furnished to do so, subject to the
// following conditions:
//
// The above copyright notice and this permission notice shall be included
// in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
// OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
// MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
// NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
// DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
// OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
// USE OR OTHER DEALINGS IN THE SOFTWARE.
//
// -----------------------------------------------

#include "snapshot-codec.h"
#include "pdg/sys/drawing.h"
#include "pdg/sys/animated.h"
#include "pdg/sys/elementcontroller.h"
#include <set>
#include <limits>
#include "pdg/sys/scene.h"
#include "pdg/sys/port.h"
#include "pdg/sys/color.h"
#include "pdg/sys/spline.h"
#include "pdg/sys/polygon.h"
#include "pdg/sys/image.h"
#include "pdg/sys/imagestrip.h"
#include "pdg/sys/attributes.h"
#ifndef PDG_NO_GUI
#include "port-clip.h"
#endif

#include <algorithm>
#include <cmath>
#include <utility>
#include <stdexcept>
#include "drawing-snapshot.h"
#include "pdg/sys/font.h"
#ifndef PDG_NO_GUI
#include "pdg/sys/graphicsmanager.h"
#include "font-impl.h"
#endif
#include "pdg/sys/serializer.h"
#include "pdg/sys/deserializer.h"
#include "pdg/sys/iserializer.h"
#include "pdg/sys/ideserializer.h"
#include "pdg/sys/serializable.h"

namespace pdg {
static uint64 sSoundDefinitionRevision=0;
uint64 Drawing::soundDefinitionRevision(){return sSoundDefinitionRevision;}


// Forward declarations for classes used in element data structures
class Spline;
class Polygon;
class Image;
class ImageStrip;
class Drawing;

// Forward declarations for element data structures
struct Element;
struct LineElement;
struct SplineElement;
struct ArcElement;
struct QuadElement;
struct PolygonElement;
struct EllipseElement;
struct ImageElement;
struct ImageStripElement;
struct DrawingElement;

// Helper functions for bounds calculation
Rect getElementBounds(const Element* element, ElementType type);
bool isPointInElement(const Element* element, ElementType type, const Point& point);
float distanceToLineSegment(const Point& point, const Point& lineStart, const Point& lineEnd);
bool isPointInSpline(const SplineElement* splineEl, const Point& point);

// Common properties for all drawing elements
struct Element {
    // the attributes of the element
    Attributes attrs;
    std::shared_ptr<Attributes::LiveSample> live;
    std::shared_ptr<ElementController> animator;
    std::shared_ptr<ElementControllerBinding> controllerBinding;
    std::shared_ptr<void> identity = std::make_shared<char>();
    const Attributes& appearance() const { return live ? live->get() : attrs; }
    
    // Control points for editing (varies by element type)
    std::vector<Point> controlPoints;
    
    void resetAttributes(const Attributes& value) {
        Attributes sample(value);
        live.reset();
        attrs = sample;
    }
    Element(const Attributes& attrsData) { resetAttributes(attrsData); }
    virtual ~Element() { if(animator)animator->detachElement(); }
};

// Specific element data structures
struct LineElement : public Element {
    Point from;
    Point to;
    
    LineElement(const Point& fromPoint, const Point& toPoint, const Attributes& attrsData) : 
        Element(attrsData), from(fromPoint), to(toPoint) {
        // Control points are the two endpoints
        controlPoints.push_back(from);
        controlPoints.push_back(to);
    }
};

struct SplineElement : public Element {
    Spline spline;
    
    SplineElement(class Spline&& splineData, const Attributes& attrsData) : 
        Element(attrsData), spline(std::move(splineData)) {
        // Extract control points from spline data
        int pointCount = spline.getPointCount();
        for (int i = 0; i < pointCount; i++) {
            controlPoints.push_back(spline.getPoint(i));
        }
    }
};

struct ArcElement : public Element {
    Point center;
    float xRadius;
    float yRadius;
    float startAngle;
    float endAngle;

    ArcElement(const Point& centerPoint, float xRad, float yRad, float startAngleData, float endAngleData, const Attributes& attrsData) : 
        Element(attrsData), center(centerPoint), xRadius(xRad), yRadius(yRad), startAngle(startAngleData), endAngle(endAngleData) {
        // Control points are the center and the two angles
        controlPoints.push_back(center);
        controlPoints.push_back(Point(center.x + xRadius * cos(startAngle), center.y + yRadius * sin(startAngle)));
        controlPoints.push_back(Point(center.x + xRadius * cos(endAngle), center.y + yRadius * sin(endAngle)));
    }
};

struct QuadElement : public Element {
    Quad quad;
    
    QuadElement(const Quad& quadData, const Attributes& attrsData) : 
        Element(attrsData), quad(quadData) {
        // Control points are the four corners
        for (int i = 0; i < 4; i++) {
            controlPoints.push_back(quad.points[i]);
        }
    }
};

struct PolygonElement : public Element {
    Polygon polygon;
    
    PolygonElement(Polygon&& polygonData, const Attributes& attrsData) : 
        Element(attrsData), polygon(std::move(polygonData)) {
        // Control points are the polygon vertices
        for (size_t i=0;i<polygon.getPointCount();++i) controlPoints.push_back(polygon.getPoint(i));
    }
};

struct EllipseElement : public Element {
    Point center;
    float xRadius;
    float yRadius;
    
    EllipseElement(const Point& centerPoint, float xRad, float yRad, const Attributes& attrsData) : 
        Element(attrsData), center(centerPoint), xRadius(xRad), yRadius(yRad) {
        // Control points for oval: center and 4 cardinal points
        controlPoints.push_back(center);
        controlPoints.push_back(Point(center.x - xRadius, center.y)); // left
        controlPoints.push_back(Point(center.x + xRadius, center.y)); // right
        controlPoints.push_back(Point(center.x, center.y - yRadius)); // top
        controlPoints.push_back(Point(center.x, center.y + yRadius)); // bottom
    }
};

struct ImageElement : public Element {
    Rect rect;
    Image* image;
    int numFrames;
    int frameNumber;
    
    ImageElement(const Rect& rectData, const Image& imageData, int frame, const Attributes& attrsData) : 
        Element(attrsData), rect(rectData), image(const_cast<Image*>(&imageData)), numFrames(1), frameNumber(frame) {
        image->addRef();
        // Control points are the four corners of the rect
        controlPoints.push_back(rect.leftTop());
        controlPoints.push_back(rect.rightTop());
        controlPoints.push_back(rect.rightBottom());
        controlPoints.push_back(rect.leftBottom());
    }

    ~ImageElement() override {
        image->release();
    }
};

struct DrawingElement : public Element {
    Rect rect;
    std::shared_ptr<Drawing> drawing;
    
    DrawingElement(const Rect& rectData, const Drawing& drawingData, const Attributes& attrsData) : 
        Element(attrsData), rect(rectData), drawing(drawingData.share()) {
        // Control points are the four corners of the rect
        controlPoints.push_back(rect.leftTop());
        controlPoints.push_back(rect.rightTop());
        controlPoints.push_back(rect.rightBottom());
        controlPoints.push_back(rect.leftBottom());
    }
};

struct SoundElement : Element {
    SoundEmitterDefinition definition;
    explicit SoundElement(const SoundEmitterDefinition& config):Element(Attributes()),definition(config){++sSoundDefinitionRevision;controlPoints.emplace_back(config.x,config.y);}
};
struct TextElement : public Element {
    std::string text;
    Rect rect;
    static std::string checkedText(const char* value) {
        if (!value || std::strlen(value)>1048576) throw std::invalid_argument("Drawing text must be a string of at most 1 MiB");
        return value;
    }
    TextElement(const char* value,const Rect& box,const Attributes& attributes)
        : Element(attributes),text(checkedText(value)),rect(box) {
        for(float v:{box.left,box.top,box.right,box.bottom})
            if(!std::isfinite(v)) throw std::invalid_argument("Text rectangle must be finite");
        if(box.right<box.left || box.bottom<box.top) throw std::invalid_argument("Text rectangle must be ordered");
        controlPoints={box.leftTop(),box.rightTop(),box.rightBottom(),box.leftBottom()};
    }
};

// ================================
// Helper functions for bounds calculation and hit detection
// ================================

Rect getElementBounds(const Element* element, ElementType type) {
    if (!element) return Rect();
    
    switch (type) {
        case type_Line: {
            const LineElement* lineEl = static_cast<const LineElement*>(element);
            float minX = std::min(lineEl->from.x, lineEl->to.x);
            float maxX = std::max(lineEl->from.x, lineEl->to.x);
            float minY = std::min(lineEl->from.y, lineEl->to.y);
            float maxY = std::max(lineEl->from.y, lineEl->to.y);
            return Rect(minX, minY, maxX, maxY);
        }
        case type_Quad:
        case type_Rect: {
            const QuadElement* quadEl = static_cast<const QuadElement*>(element);
            return quadEl->quad.getBounds();
        }
        case type_Arc: {
            const auto* arc = static_cast<const ArcElement*>(element);
            return Rect(arc->center.x - arc->xRadius, arc->center.y - arc->yRadius,
                        arc->center.x + arc->xRadius, arc->center.y + arc->yRadius);
        }
        case type_Ellipse: {
            const EllipseElement* ellipseEl = static_cast<const EllipseElement*>(element);
            return Rect(ellipseEl->center.x - ellipseEl->xRadius, 
                       ellipseEl->center.y - ellipseEl->yRadius,
                       ellipseEl->center.x + ellipseEl->xRadius,
                       ellipseEl->center.y + ellipseEl->yRadius);
        }
        case type_Polygon: {
            const PolygonElement* polyEl = static_cast<const PolygonElement*>(element);
            return polyEl->polygon.getBounds();
        }
        case type_Spline: {
            const SplineElement* splineEl = static_cast<const SplineElement*>(element);
            return splineEl->spline.getBounds();
        }
        case type_ImageStrip:
        case type_Image: {
            const ImageElement* imgEl = static_cast<const ImageElement*>(element);
            return imgEl->rect;
        }
        case type_Text: return static_cast<const TextElement*>(element)->rect;
        case type_Drawing: {
            const DrawingElement* drawEl = static_cast<const DrawingElement*>(element);
            return drawEl->rect;
        }
        default:
            return Rect();
    }
}

bool isPointInElement(const Element* element, ElementType type, const Point& point) {
    if (!element) return false;
    
    switch (type) {
        case type_Line: {
            const LineElement* lineEl = static_cast<const LineElement*>(element);
            // Calculate distance from point to line segment
            float distance = distanceToLineSegment(point, lineEl->from, lineEl->to);
            
            // Consider line thickness for hit detection
            // Use a reasonable hit tolerance (could be made configurable)
            float hitTolerance = 2.0f; // 2 pixels base tolerance
            
            // If the line has thickness specified in attributes, use that
            if (lineEl->appearance().getLineThickness() > 0) {
                hitTolerance = std::max(hitTolerance, lineEl->appearance().getLineThickness() / 2.0f);
            }
            
            return distance <= hitTolerance;
        }
        case type_Quad:
        case type_Rect: {
            const QuadElement* quadEl = static_cast<const QuadElement*>(element);
            return quadEl->quad.contains(point);
        }
        case type_Arc: {
            return getElementBounds(element, type).contains(point);
        }
        case type_Ellipse: {
            const EllipseElement* ellipseEl = static_cast<const EllipseElement*>(element);
            float dx = point.x - ellipseEl->center.x;
            float dy = point.y - ellipseEl->center.y;
            return (dx * dx) / (ellipseEl->xRadius * ellipseEl->xRadius) + 
                   (dy * dy) / (ellipseEl->yRadius * ellipseEl->yRadius) <= 1.0f;
        }
        case type_Polygon: {
            const PolygonElement* polyEl = static_cast<const PolygonElement*>(element);
            return polyEl->polygon.contains(point);
        }
        case type_Spline: {
            const SplineElement* splineEl = static_cast<const SplineElement*>(element);
            return isPointInSpline(splineEl, point);
        }
        case type_Image:
        case type_Text:
        case type_Drawing: {
            // For images and drawings, use the rect bounds
            Rect bounds = getElementBounds(element, type);
            return bounds.contains(point);
        }
        default:
            return false;
    }
}

float distanceToLineSegment(const Point& point, const Point& lineStart, const Point& lineEnd) {
    // Calculate the distance from a point to a line segment
    // Using the formula for distance from point to line segment
    
    float A = point.x - lineStart.x;
    float B = point.y - lineStart.y;
    float C = lineEnd.x - lineStart.x;
    float D = lineEnd.y - lineStart.y;
    
    float dot = A * C + B * D;
    float lenSq = C * C + D * D;
    
    if (lenSq == 0) {
        // Line segment is actually a point
        return sqrt(A * A + B * B);
    }
    
    float param = dot / lenSq;
    
    float xx, yy;
    
    if (param < 0) {
        // Closest point is lineStart
        xx = lineStart.x;
        yy = lineStart.y;
    } else if (param > 1) {
        // Closest point is lineEnd
        xx = lineEnd.x;
        yy = lineEnd.y;
    } else {
        // Closest point is on the line segment
        xx = lineStart.x + param * C;
        yy = lineStart.y + param * D;
    }
    
    float dx = point.x - xx;
    float dy = point.y - yy;
    return sqrt(dx * dx + dy * dy);
}

bool isPointInSpline(const SplineElement* splineEl, const Point& point) {
    if (!splineEl) return false;
    
    const Spline& spline = splineEl->spline;
    float maxU = spline.getMaxU();
    int segmentCount = (int)maxU;
    if (segmentCount == 0) return false;
    
    // First, do a quick bounds check for elimination
    Rect bounds = getElementBounds(static_cast<const Element*>(splineEl), type_Spline);
    if (!bounds.contains(point)) {
        return false;
    }
    
    // Consider line thickness for hit detection
    float hitTolerance = 2.0f; // 2 pixels base tolerance
    
    // If the spline has thickness specified in attributes, use that
    if (splineEl->appearance().getLineThickness() > 0) {
        hitTolerance = std::max(hitTolerance, splineEl->appearance().getLineThickness() / 2.0f);
    }
    
    // Sample points along each segment and check distance to line segments
    const int samplesPerSegment = 10; // Number of sample points per segment
    
    for (int segment = 0; segment < segmentCount; segment++) {
        float segmentStart = (float)segment;
        float segmentEnd = (float)(segment + 1);
        
        // Sample points along this segment
        for (int i = 0; i < samplesPerSegment; i++) {
            float u1 = segmentStart + (float)i / (float)samplesPerSegment;
            float u2 = segmentStart + (float)(i + 1) / (float)samplesPerSegment;
            
            // Clamp to valid range
            if (u2 > segmentEnd) u2 = segmentEnd;
            
            Point p1 = spline.getFirstOrder(u1);
            Point p2 = spline.getFirstOrder(u2);
            
            // Check distance from point to this line segment
            float distance = distanceToLineSegment(point, p1, p2);
            if (distance <= hitTolerance) {
                return true;
            }
        }
    }
    
    return false;
}

// ================================
// DrawingImpl methods
// ================================

class DrawingImpl : public Drawing {
public:
    ElementRef* addLine(const Point& from, const Point& to, const Attributes& attrs) override;
    ElementRef* addSpline(Spline&& spline, const Attributes& attrs) override;
    ElementRef* addRect(const Rect& rect, const Attributes& attrs) override;
    ElementRef* addQuad(const Quad& quad, const Attributes& attrs) override;
    ElementRef* addPolygon(Polygon&& polygon, const Attributes& attrs) override;
    ElementRef* addEllipse(const Point& center, float xRadius, float yRadius, const Attributes& attrs) override;
    ElementRef* addArc(const Point& center, float xRadius, float yRadius, float startAngle, float endAngle, const Attributes& attrs) override;

    ElementRef* addImage(const Rect& rect, const Image& image, const Attributes& attrs) override;
    ElementRef* addImageStrip(const Rect& rect, const ImageStrip& imageStrip, const Attributes& attrs) override;
    ElementRef* addText(const char*,const Rect&,const Attributes&) override;
    TextElement& textElement(size_t index) const {
        if(index>=elements.size() || elements[index].first!=type_Text) throw std::logic_error("Element is not text");
        return *static_cast<TextElement*>(elements[index].second);
    }
    ElementRef* addDrawing(const Rect& rect, const Drawing& drawing, const Attributes& attrs) override;
    ElementRef* addSoundEmitter(const SoundEmitterDefinition&) override;
    void collectAnimated(std::vector<AnimatedBase*>&) const override;
    void collectSoundEmitters(std::vector<DrawingSoundOccurrence>&) const override;
    void collectSounds(std::vector<DrawingSoundOccurrence>&,std::vector<std::shared_ptr<void>>&,const glm::mat3&,unsigned) const;
    void validateSoundName(const std::string& name,const Element* except=nullptr) const;

    size_t getElementCount() const override;
    ElementRef* getElement(size_t index) const override;
    ElementRef* getElementHitBy(const Point& point) const override;  // returns the index of the element hit by the point, or -1 if no element is hit

    // Geometric operations
    Rect getBounds() const override;
    Point centerPoint() const override;
    bool empty() const override;
    bool getImageFrame(Image*& image, Rect& pixels, Quad& destination) const override;

    std::shared_ptr<Drawing> share() const override;
  #ifndef PDG_NO_GUI 
    // drawing operations
    void drawTransformed(Port*, const Attributes&, bool) const override;
    void draw(Port* port) override;
    void draw(Port* port, const Rect& rect) override;
    void draw(Port* port, const Quad& quad) override;
    void draw(Port* port, const RotatedRect& rr) override;
  #endif // PDG_NO_GUI

    ElementType getElementType(size_t index) const;

    const std::vector<Point>& getElementControlPoints(size_t index) const;
    const Point& getElementControlPoint(size_t index, size_t controlPointIndex) const;
    void changeElementControlPointPosition(size_t index, size_t controlPointIndex, const Point& controlPoint);

    void moveElement(size_t index, size_t newIndex);
    void removeElement(size_t index);

    void clearElements();

    void getAttributes(size_t index, Attributes& attrs) const;
    void resetAttributes(size_t index, const Attributes& attrs);

    DrawingImpl();
    virtual ~DrawingImpl();

    struct Storage : public Serializable<Storage> {
        uint32 getMyClassTag() const override { return CLASSTAG_DRAWING_CONTENT; }
        uint32 getSerializedSize(ISerializer* writer) const override;
        void serialize(ISerializer* writer) const override;
        void deserialize(IDeserializer* reader) override;
        bool loading = false;
        std::vector<std::pair<ElementType, Element*>> elements;
        Rect bounds;
        bool dirty = true;
        ~Storage() { for (auto& item : elements) delete item.second; }
    };
    explicit DrawingImpl(std::shared_ptr<Storage> data)
        : storage(std::move(data)), elements(storage->elements),
          mCachedBounds(storage->bounds), mBoundsDirty(storage->dirty) {}
    bool contains(const DrawingImpl& other) const;
    // Each factory/script/native handle has its own wrapper but shares these mutable contents.
    // References keep existing element operations attached to the shared bounds cache as well.
    std::shared_ptr<Storage> storage;
    std::vector<std::pair<ElementType, Element*>>& elements;
    Rect& mCachedBounds;
    bool& mBoundsDirty;
    void invalidateBounds() const { mBoundsDirty = true; }
};

#include "drawing-snapshot.inc"
#include "drawing-animator.inc"
#include "polygon-morph.inc"

#ifndef PDG_NO_GUI
void Serializer::serializeDrawing(const Drawing* drawing) {
    pdg::serializeDrawing(drawing, this);
}
Drawing* Deserializer::deserializeDrawing() {
    auto drawing = pdg::deserializeDrawing(this);
    if (!drawing) return nullptr;
    return new DrawingImpl(static_cast<DrawingImpl*>(drawing.get())->storage);
}
#endif

Drawing* Drawing::create() {
    return new DrawingImpl();
}

// Drawing class implementation
DrawingImpl::DrawingImpl() : DrawingImpl(DrawingSnapshot::newStorage()) {}
DrawingImpl::~DrawingImpl() = default;
std::shared_ptr<Drawing> DrawingImpl::share() const {
    return std::make_shared<DrawingImpl>(storage);
}
bool DrawingImpl::contains(const DrawingImpl& other) const {
    if (storage == other.storage) return true;
    for (const auto& item : elements)
        if (item.first == type_Drawing &&
            static_cast<const DrawingImpl&>(*static_cast<DrawingElement*>(item.second)->drawing).contains(other))
            return true;
    return false;
}
ElementRef::ElementRef(Drawing* owner, uint32_t elementIndex)
    : drawing(owner->share()) {
    auto* impl = static_cast<DrawingImpl*>(drawing.get());
    if (elementIndex < impl->elements.size()) identity = impl->elements[elementIndex].second->identity;
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    INIT_SCRIPT_OBJECT(mElementRefScriptObj);
#endif
}

// Add methods for each element type
void DrawingImpl::validateSoundName(const std::string& name,const Element* except) const {
    for(const auto& [type,element]:elements)if(type==type_SoundEmitter && element!=except && static_cast<SoundElement*>(element)->definition.name==name)throw std::invalid_argument("duplicate Drawing sound name");
}
ElementRef* DrawingImpl::addSoundEmitter(const SoundEmitterDefinition& definition){
    definition.validate();validateSoundName(definition.name);
    if(elements.size()>=1000000)throw std::length_error("Drawing element budget exceeded");
    elements.emplace_back(type_SoundEmitter,new SoundElement(definition));return new ElementRef(this,elements.size()-1);
}
SoundEmitterDefinition ElementRef::getSoundEmitterDefinition() const {
    auto* impl=static_cast<DrawingImpl*>(drawing.get());const auto index=resolveIndex();
    if(impl->getElementType(index)!=type_SoundEmitter)throw std::logic_error("Element is not a sound emitter");
    auto* element=static_cast<SoundElement*>(impl->elements[index].second);auto definition=element->definition;definition.x=element->controlPoints[0].x;definition.y=element->controlPoints[0].y;return definition;
}
void ElementRef::setSoundEmitterDefinition(const SoundEmitterDefinition& definition){
    definition.validate();auto* impl=static_cast<DrawingImpl*>(drawing.get());const auto index=resolveIndex();
    if(impl->getElementType(index)!=type_SoundEmitter)throw std::logic_error("Element is not a sound emitter");
    auto* element=static_cast<SoundElement*>(impl->elements[index].second);impl->validateSoundName(definition.name,element);
    element->definition=definition;element->controlPoints[0]=Point(definition.x,definition.y);
}
void DrawingImpl::collectSoundEmitters(std::vector<DrawingSoundOccurrence>& result) const {
    std::vector<std::shared_ptr<void>> path{storage};collectSounds(result,path,glm::mat3(1),0);
}
void DrawingImpl::collectSounds(std::vector<DrawingSoundOccurrence>& result,std::vector<std::shared_ptr<void>>& path,const glm::mat3& parent,unsigned depth) const {
    if(depth>64 || result.size()>4096)throw std::length_error("Drawing sound graph budget exceeded");
    for(const auto& [type,element]:elements){
        const auto matrix=parent*element->appearance().getTransform();
        if(type==type_SoundEmitter){
            auto definition=static_cast<SoundElement*>(element)->definition;definition.x=element->controlPoints[0].x;definition.y=element->controlPoints[0].y;definition.validate();
            const auto point=matrix*glm::vec3(definition.x,definition.y,1);if(!std::isfinite(point.x) || !std::isfinite(point.y))throw std::runtime_error("nonfinite Drawing sound transform");
            if(result.size()>=4096)throw std::length_error("Drawing sound graph budget exceeded");
            path.push_back(element->identity);result.push_back({path,definition,Point(point.x,point.y)});path.pop_back();
        }else if(type==type_Drawing){
            const auto* nested=static_cast<DrawingElement*>(element);path.push_back(element->identity);
            // Match nested visual placement, including rotation/shear/reflection.
            static_cast<const DrawingImpl*>(nested->drawing.get())->collectSounds(result,path,matrix*nested->drawing->destinationTransform(Quad(nested->rect)),depth+1);path.pop_back();
        }
    }
}
ElementRef* DrawingImpl::addLine(const Point& from, const Point& to, const Attributes& attrs) {
    LineElement* element = new LineElement(from, to, attrs);
    elements.push_back(std::make_pair(type_Line, element));
    invalidateBounds();
    return new ElementRef(this, elements.size() - 1);
}

ElementRef* DrawingImpl::addSpline(Spline&& spline, const Attributes& attrs) {
    SplineElement* element = new SplineElement(std::move(spline), attrs);
    elements.push_back(std::make_pair(type_Spline, element));
    invalidateBounds();
    return new ElementRef(this, elements.size() - 1);
}

ElementRef* DrawingImpl::addRect(const Rect& rect, const Attributes& attrs) {
    QuadElement* element = new QuadElement(Quad(rect), attrs);
    elements.push_back(std::make_pair(type_Rect, element));
    invalidateBounds();
    return new ElementRef(this, elements.size() - 1);
}

ElementRef* DrawingImpl::addQuad(const Quad& quad, const Attributes& attrs) {
    QuadElement* element = new QuadElement(quad, attrs);
    elements.push_back(std::make_pair(type_Quad, element));
    invalidateBounds();
    return new ElementRef(this, elements.size() - 1);
}

ElementRef* DrawingImpl::addArc(const Point& center, float xRadius, float yRadius, float startAngle, float endAngle, const Attributes& attrs) {
    ArcElement* element = new ArcElement(center, xRadius, yRadius, startAngle, endAngle, attrs);
    elements.push_back(std::make_pair(type_Arc, element));
    invalidateBounds();
    return new ElementRef(this, elements.size() - 1);
}

ElementRef* DrawingImpl::addEllipse(const Point& center, float xRadius, float yRadius, const Attributes& attrs) {
    EllipseElement* element = new EllipseElement(center, xRadius, yRadius, attrs);
    elements.push_back(std::make_pair(type_Ellipse, element));
    invalidateBounds();
    return new ElementRef(this, elements.size() - 1);
}

ElementRef* DrawingImpl::addPolygon(Polygon&& polygon, const Attributes& attrs) {
    PolygonElement* element = new PolygonElement(std::move(polygon), attrs);
    elements.push_back(std::make_pair(type_Polygon, element));
    invalidateBounds();
    return new ElementRef(this, elements.size() - 1);
}


ElementRef* DrawingImpl::addImage(const Rect& rect, const Image& image, const Attributes& attrs) {
    ImageElement* element = new ImageElement(rect, image, 0, attrs);
    elements.push_back(std::make_pair(type_Image, element));
    invalidateBounds();
    return new ElementRef(this, elements.size() - 1);
}

ElementRef*  DrawingImpl::addImageStrip(const Rect& rect, const ImageStrip& imageStrip, const Attributes& attrs) {
    ImageElement* element = new ImageElement(rect, dynamic_cast<const Image&>(imageStrip), 0, attrs);
    elements.push_back(std::make_pair(type_ImageStrip, element));
    invalidateBounds();
    return new ElementRef(this, elements.size() - 1);
}

ElementRef* DrawingImpl::addText(const char* text,const Rect& rect,const Attributes& attrs) {
    auto element=std::make_unique<TextElement>(text,rect,attrs);
    elements.emplace_back(type_Text,element.get());element.release();invalidateBounds();
    return new ElementRef(this,elements.size()-1);
}

ElementRef* DrawingImpl::addDrawing(const Rect& rect, const Drawing& drawing, const Attributes& attrs) {
    const auto* child = dynamic_cast<const DrawingImpl*>(&drawing);
    if (!child || child->contains(*this))
        throw std::invalid_argument("Nested drawings must not contain cycles");
    DrawingElement* element = new DrawingElement(rect, drawing, attrs);
    elements.push_back(std::make_pair(type_Drawing, element));
    try { Scene::refreshAnimationOwners(); }catch(...) {elements.pop_back();delete element;throw;}
    invalidateBounds();
    return new ElementRef(this, elements.size() - 1);
}


ElementRef* DrawingImpl::getElementHitBy(const Point& point) const {
    // Check elements from back to front (last added is on top)
    for (int i = elements.size() - 1; i >= 0; i--) {
        ElementType type = elements[i].first;
        Element* element = static_cast<Element*>(elements[i].second);
        
        if (!element) continue;
        
        // Check if point is within the element
        const auto& matrix = element->appearance().getTransform();
        if (std::abs(glm::determinant(matrix)) < 1e-12f) continue;
        const auto local = glm::inverse(matrix) * glm::vec3(point.x, point.y, 1);
        if (isPointInElement(element, type, Point(local.x, local.y))) {
            return new ElementRef(const_cast<DrawingImpl*>(this), i);
        }
    }

    return nullptr;
}

size_t DrawingImpl::getElementCount() const {
    return elements.size();
}

ElementRef* DrawingImpl::getElement(size_t index) const {
    if (index >= elements.size()) {
        throw std::out_of_range("Drawing::getElement: index out of range");
    }
    return new ElementRef(const_cast<DrawingImpl*>(this), index);
}

ElementType DrawingImpl::getElementType(size_t index) const {
    if (index >= elements.size()) return static_cast<ElementType>(0);
    return elements[index].first;
}

const std::vector<Point>& DrawingImpl::getElementControlPoints(size_t index) const {
    static std::vector<Point> emptyPoints;
    if (index >= elements.size()) return emptyPoints;
    
    Element* element = static_cast<Element*>(elements[index].second);
    if (element) {
        return element->controlPoints;
    }
    return emptyPoints;
}

const Point& DrawingImpl::getElementControlPoint(size_t index, size_t controlPointIndex) const {
    if (index >= elements.size()) {
        throw std::out_of_range("Drawing::getElementControlPoint: element index out of range");
    }
    
    Element* element = static_cast<Element*>(elements[index].second);
    if (!element) {
        throw std::out_of_range("Drawing::getElementControlPoint: element is null");
    }
    
    if (controlPointIndex >= element->controlPoints.size()) {
        throw std::out_of_range("Drawing::getElementControlPoint: control point index out of range");
    }
    
    return element->controlPoints[controlPointIndex];
}

void DrawingImpl::changeElementControlPointPosition(size_t index, size_t controlPointIndex, const Point& controlPoint) {
    if (index >= elements.size()) return;
    
    Element* element = static_cast<Element*>(elements[index].second);
    if (element && controlPointIndex < element->controlPoints.size()) {
        if(!std::isfinite(controlPoint.x) || !std::isfinite(controlPoint.y))throw std::invalid_argument("Control points must be finite");
        element->controlPoints[controlPointIndex] = controlPoint;
        invalidateBounds();
        
        // Update the actual element data based on type
        ElementType type = elements[index].first;
        switch (type) {
            case type_Line: {
                LineElement* lineElement = static_cast<LineElement*>(element);
                if (controlPointIndex == 0) lineElement->from = controlPoint;
                else if (controlPointIndex == 1) lineElement->to = controlPoint;
                break;
            }
            case type_Rect:
            case type_Quad: {
                QuadElement* quadElement = static_cast<QuadElement*>(element);
                if (controlPointIndex < 4) {
                    quadElement->quad.points[controlPointIndex] = controlPoint;
                }
                break;
            }
            case type_Ellipse: {
                EllipseElement* ellipseElement = static_cast<EllipseElement*>(element);
                if (controlPointIndex == 0) {
                    // Moving center point
                    Point offset = controlPoint - ellipseElement->center;
                    ellipseElement->center = controlPoint;
                    // Update other control points
                    for (size_t i = 1; i < element->controlPoints.size(); i++) {
                        element->controlPoints[i] += offset;
                    }
                } else if (controlPointIndex >= 1 && controlPointIndex <= 4) {
                    // Moving a radius point
                    if(!std::isfinite(controlPoint.x) || !std::isfinite(controlPoint.y))throw std::invalid_argument("Control points must be finite");
        element->controlPoints[controlPointIndex] = controlPoint;
                    // Recalculate radii
                    float leftDist = fabs(controlPoint.x - ellipseElement->center.x);
                    float rightDist = fabs(controlPoint.x - ellipseElement->center.x);
                    float topDist = fabs(controlPoint.y - ellipseElement->center.y);
                    float bottomDist = fabs(controlPoint.y - ellipseElement->center.y);
                    
                    if (controlPointIndex == 1 || controlPointIndex == 2) {
                        ellipseElement->xRadius = std::max(leftDist, rightDist);
                    }
                    if (controlPointIndex == 3 || controlPointIndex == 4) {
                        ellipseElement->yRadius = std::max(topDist, bottomDist);
                    }
                }
                break;
            }
            case type_Image:
            case type_ImageStrip:
            case type_Text:
            case type_Drawing: {
                auto& rect = type == type_Text ? static_cast<TextElement*>(element)->rect : type == type_Drawing ? static_cast<DrawingElement*>(element)->rect
                                                  : static_cast<ImageElement*>(element)->rect;
                if (controlPointIndex == 0 || controlPointIndex == 3) rect.left = controlPoint.x;
                else rect.right = controlPoint.x;
                if (controlPointIndex == 0 || controlPointIndex == 1) rect.top = controlPoint.y;
                else rect.bottom = controlPoint.y;
                element->controlPoints = {rect.leftTop(),rect.rightTop(),rect.rightBottom(),rect.leftBottom()};
                break;
            }
            case type_Spline: {
                static_cast<SplineElement*>(element)->spline.setPoint(static_cast<int>(controlPointIndex),controlPoint);
                break;
            }
            case type_Polygon: {
                static_cast<PolygonElement*>(element)->polygon.setPoint(controlPointIndex,controlPoint);
                if(element->animator)element->animator->geometryEdited();
                break;
            }
            default:
                break;
        }
    }
}

void DrawingImpl::moveElement(size_t index, size_t newIndex) {
    if (index >= elements.size() || newIndex >= elements.size()) return;
    
    auto element = elements[index];
    elements.erase(elements.begin() + index);
    elements.insert(elements.begin() + newIndex, element);
    // Note: Moving elements doesn't change bounds, so no invalidation needed
}

void DrawingImpl::removeElement(size_t index) {
    if (index >= elements.size()) return;
    
    // Delete the element data
    delete static_cast<Element*>(elements[index].second);
    elements.erase(elements.begin() + index);
    invalidateBounds();
    Scene::refreshAnimationOwners();
}

void DrawingImpl::clearElements() {
    for (auto& element : elements) {
        delete static_cast<Element*>(element.second);
    }
    elements.clear();
    invalidateBounds();
}

void DrawingImpl::getAttributes(size_t index, Attributes& attrs) const {
    if (index >= elements.size()) return;
    attrs = static_cast<Element*>(elements[index].second)->appearance();
}

void DrawingImpl::resetAttributes(size_t index, const Attributes& attrs) {
    if (index >= elements.size()) return;
    auto* element=elements[index].second;
    if(element->animator) {
        element->animator->resetElementAttributes(attrs);
        element->live=element->animator->liveSample();
    } else element->resetAttributes(attrs);
    Scene::refreshAnimationOwners();
    invalidateBounds();
}

Rect DrawingImpl::getBounds() const {
    if (elements.empty()) {
        mCachedBounds = Rect();
        mBoundsDirty = false;
        return mCachedBounds;
    }
    
    // Return cached bounds if they're still valid
    if (!mBoundsDirty && std::none_of(elements.begin(), elements.end(), [](const auto& e) { return bool(e.second->live); })) {
        return mCachedBounds;
    }
    
    // Recalculate bounds
    Rect bounds;
    bool first = true;
    
    for (const auto& element : elements) {
        if(element.first==type_SoundEmitter)continue;
        Rect elementBounds = getElementBounds(static_cast<Element*>(element.second), element.first);
        const auto& matrix = element.second->appearance().getTransform();
        Quad corners(elementBounds);
        bool firstCorner = true;
        for (auto& point : corners.points) {
            const auto v = matrix * glm::vec3(point.x, point.y, 1);
            if (firstCorner) { elementBounds = Rect(v.x, v.y, v.x, v.y); firstCorner = false; }
            else { elementBounds.left = std::min(elementBounds.left, v.x); elementBounds.right = std::max(elementBounds.right, v.x);
                   elementBounds.top = std::min(elementBounds.top, v.y); elementBounds.bottom = std::max(elementBounds.bottom, v.y); }
        }
        if (first) {
            bounds = elementBounds;
            first = false;
        } else {
            bounds.left = std::min(bounds.left, elementBounds.left);
            bounds.top = std::min(bounds.top, elementBounds.top);
            bounds.right = std::max(bounds.right, elementBounds.right);
            bounds.bottom = std::max(bounds.bottom, elementBounds.bottom);
        }
    }
    
    // Cache the result
    mCachedBounds = bounds;
    mBoundsDirty = false;
    
    return bounds;
}

bool DrawingImpl::getImageFrame(Image*& image, Rect& pixels, Quad& destination) const {
    if (elements.size()!=1 || (elements[0].first!=type_Image && elements[0].first!=type_ImageStrip)) return false;
    const auto* element=static_cast<const ImageElement*>(elements[0].second);
    if(element->appearance().getFitType()!=fit_Fill) return false;
    image=element->image;
    auto* strip=dynamic_cast<ImageStrip*>(image);
    const int frames=strip ? std::max(1,strip->getNumFrames()) : 1;
    const int requested=element->appearance().getFrame();
    const int frame=requested>=0 && requested<frames ? requested : 0;
    const float width=image->getWidth(); // ImageStrip exposes one frame's width.
    pixels=Rect(frame*width,0,(frame+1)*width,image->getHeight());
    for(int i=0;i<4;++i) {
        const auto p=Quad(element->rect).points[i];
        const auto v=element->appearance().getTransform()*glm::vec3(p.x,p.y,1);
        destination.points[i]=Point(v.x,v.y);
    }
    return true;
}

Point DrawingImpl::centerPoint() const {
    return getBounds().centerPoint();
}

bool DrawingImpl::empty() const {
    return elements.empty();
}

glm::mat3 Drawing::destinationTransform(const Quad& destination) const {
    for (const auto& point : destination.points)
        if (!std::isfinite(point.x) || !std::isfinite(point.y))
            throw std::invalid_argument("Drawing destination must be finite");
    const auto& p = destination.points;
    const float tolerance = 1e-4f * std::max({1.0f,std::abs(p[0].x),std::abs(p[0].y),std::abs(p[2].x),std::abs(p[2].y)});
    if (std::abs(p[0].x+p[2].x-p[1].x-p[3].x)>tolerance ||
        std::abs(p[0].y+p[2].y-p[1].y-p[3].y)>tolerance)
        throw std::invalid_argument("Drawing destination must be an affine parallelogram");
    const Rect bounds = getBounds();
    const float width = bounds.width() == 0 ? 1 : bounds.width();
    const float height = bounds.height() == 0 ? 1 : bounds.height();
    glm::mat3 matrix(1);
    matrix[0] = glm::vec3((destination.points[1].x-destination.points[0].x)/width,
                          (destination.points[1].y-destination.points[0].y)/width, 0);
    matrix[1] = glm::vec3((destination.points[3].x-destination.points[0].x)/height,
                          (destination.points[3].y-destination.points[0].y)/height, 0);
    if (bounds.width() == 0) matrix[0] = glm::vec3(1,0,0);
    if (bounds.height() == 0) matrix[1] = glm::vec3(0,1,0);
    matrix[2] = glm::vec3(destination.points[0].x, destination.points[0].y, 1)
                - matrix[0]*bounds.left - matrix[1]*bounds.top;
    return matrix;
}
#ifndef PDG_NO_GUI
void DrawingImpl::draw(Port* port) { drawTransformed(port, Attributes(), false); }
void DrawingImpl::drawTransformed(Port* port, const Attributes& parent, bool localStrokes) const {
    if (!port) return;
    ScopedPortClip clip(port, getBounds(), parent);
    for (const auto& element : elements) {
        auto* elementData = element.second;
        Attributes attrs(elementData->appearance());
        attrs.setTransform(parent.getTransform() * attrs.getTransform());
        attrs.lineOpacity(attrs.getLineOpacity() * parent.getLineOpacity());
        attrs.fillOpacity(attrs.getFillOpacity() * parent.getFillOpacity());
        if (parent.getBlendMode() != blendMode_Normal) attrs.blendMode(parent.getBlendMode());
        if (localStrokes && element.first != type_Drawing) {
            const auto& m = attrs.getTransform();
            attrs.lineThickness(attrs.getLineThickness() * std::sqrt(std::abs(m[0][0]*m[1][1]-m[1][0]*m[0][1])));
        }
        switch (element.first) {
            case type_Line: {
                LineElement* lineElement = static_cast<LineElement*>(elementData);
                port->drawLine(lineElement->from, lineElement->to, attrs);
                break;
            }
            case type_Spline: {
                SplineElement* splineElement = static_cast<SplineElement*>(elementData);
                port->drawSpline(splineElement->spline, attrs);
                break;
            }
            case type_Rect:
            case type_Quad: {
                QuadElement* quadElement = static_cast<QuadElement*>(elementData);
                port->drawQuad(quadElement->quad, attrs);
                break;
            }
            case type_Arc: {
                ArcElement* arcElement = static_cast<ArcElement*>(elementData);
                port->drawArc(arcElement->center, arcElement->xRadius, arcElement->yRadius, arcElement->startAngle, arcElement->endAngle, attrs);
                break;
            }
            case type_Polygon: {
                PolygonElement* polygonElement = static_cast<PolygonElement*>(elementData);
                port->drawPolygon(polygonElement->polygon, attrs);
                break;
            }
            case type_Ellipse: {
                EllipseElement* ellipseElement = static_cast<EllipseElement*>(elementData);
                port->drawEllipse(ellipseElement->center, ellipseElement->xRadius, ellipseElement->yRadius, attrs);
                break;
            }
            case type_ImageStrip:
        case type_Image: {
                ImageElement* imageElement = static_cast<ImageElement*>(elementData);
                if (imageElement->image) {
                    port->drawImage(imageElement->image, imageElement->rect, attrs);
                }
                break;
            }
            case type_Text: {
                const auto* text=static_cast<TextElement*>(elementData);
                port->drawText(text->text.c_str(),text->rect,attrs);break;
            }
            case type_SoundEmitter: break; // Visual replay never owns or advances audio.
            case type_Drawing: {
                DrawingElement* drawingElement = static_cast<DrawingElement*>(elementData);
                attrs.setTransform(attrs.getTransform() * drawingElement->drawing->destinationTransform(Quad(drawingElement->rect)));
                drawingElement->drawing->drawTransformed(port, attrs, localStrokes);
                break;
            }
        }
    }
}

void DrawingImpl::draw(Port* port, const Rect& rect) { draw(port, Quad(rect)); }
void DrawingImpl::draw(Port* port, const Quad& quad) {
    Attributes attrs; attrs.setTransform(destinationTransform(quad));
    drawTransformed(port, attrs, false);
}
void DrawingImpl::draw(Port* port, const RotatedRect& rr) { draw(port, rr.getQuad()); }

#endif // PDG_NO_GUI

// ================================
// ElementRef methods
// ================================

ElementController* ElementRef::getAnimator() const {
    auto* impl=static_cast<DrawingImpl*>(drawing.get());const auto index=resolveIndex();
    if(index>=impl->elements.size())throw std::logic_error("The Drawing element has been removed");
    auto* element=impl->elements[index].second;
    if(!element->animator){
        auto binding=std::make_shared<ElementControllerBinding>();binding->element=element;binding->type=impl->elements[index].first;
        std::weak_ptr<DrawingImpl::Storage> storage=impl->storage;
        binding->invalidate=[storage]{if(auto owner=storage.lock())owner->dirty=true;};
        auto* controller=new ElementController(element->appearance(),binding);controller->addRef();
        element->controllerBinding=binding;
        element->animator=std::shared_ptr<ElementController>(controller,[](auto* value){value->release();});
        const auto previous=element->live;element->live=controller->liveSample();
        try{Scene::refreshAnimationOwners();}catch(...){element->live=previous;element->animator.reset();element->controllerBinding.reset();throw;}
        impl->invalidateBounds();
    }
    return element->animator.get();
}
size_t ElementRef::resolveIndex() const {
    auto* impl = static_cast<DrawingImpl*>(drawing.get());
    const auto id = identity.lock();
    for (size_t i = 0; id && i < impl->elements.size(); ++i)
        if (impl->elements[i].second->identity == id) return i;
    return impl->elements.size();
}
void DrawingImpl::collectAnimated(std::vector<AnimatedBase*>& targets) const {
    // A shared nested Drawing can occur more than once; visit its storage once.
    std::vector<const DrawingImpl*> pending{this}, visited;
    while(!pending.empty()) {
        auto* current=pending.back();pending.pop_back();
        if(std::find(visited.begin(),visited.end(),current)!=visited.end())continue;
        visited.push_back(current);
        for(const auto& [type,element]:current->elements) {
            if(element->animator)targets.push_back(element->animator.get());
            if(element->live && element->live->source)
                if(auto* animated=dynamic_cast<const AnimatedBase*>(element->live->source))
                    targets.push_back(const_cast<AnimatedBase*>(animated));
            if(type==type_Drawing)pending.push_back(static_cast<const DrawingImpl*>(static_cast<DrawingElement*>(element)->drawing.get()));
        }
    }
}
void ElementRef::setLiveAttributes(const Attributes& attrs) {
    auto* impl = static_cast<DrawingImpl*>(drawing.get());
    const auto index = resolveIndex();
    if (index < impl->elements.size()) {
        if(impl->elements[index].second->animator && static_cast<const Attributes*>(impl->elements[index].second->animator.get())!=&attrs)
            throw std::logic_error("ElementRef.animator owns these attributes; edit the animator instead of replacing its live source");
        const auto sample = attrs.liveSample();
        auto* element=impl->elements[index].second;
        auto previous=element->live;
        element->live = sample;
        try { Scene::refreshAnimationOwners(); }
        catch(...) { element->live=previous; throw; }
        element->attrs=Attributes();
        impl->invalidateBounds();
    }
}
void ElementRef::clearLiveAttributes() {
    auto* impl=static_cast<DrawingImpl*>(drawing.get());const auto index=resolveIndex();
    if(index<impl->elements.size() && impl->elements[index].second->animator)
        throw std::logic_error("ElementRef.animator owns these attributes; cancel or edit the animator instead of detaching it");
    if (!hasLiveAttributes()) return;
    Attributes sample; getAttributes(sample); resetAttributes(sample);
}
bool ElementRef::hasLiveAttributes() const {
    auto* impl = static_cast<DrawingImpl*>(drawing.get());
    const auto index = resolveIndex();
    return index < impl->elements.size() && bool(impl->elements[index].second->live);
}
ElementType ElementRef::type() const {
    return static_cast<DrawingImpl*>(drawing.get())->getElementType(resolveIndex());
}
const std::vector<Point>& ElementRef::getControlPoints() const {
    return static_cast<DrawingImpl*>(drawing.get())->getElementControlPoints(resolveIndex());
}
void ElementRef::getAttributes(Attributes& attrs) const {
    static_cast<DrawingImpl*>(drawing.get())->getAttributes(resolveIndex(), attrs);
}
void ElementRef::resetAttributes(const Attributes& attrs) {
    static_cast<DrawingImpl*>(drawing.get())->resetAttributes(resolveIndex(), attrs);
}
const Point& ElementRef::getControlPoint(int controlPointIndex) const {
    return static_cast<DrawingImpl*>(drawing.get())->getElementControlPoint(resolveIndex(), controlPointIndex);
}
void ElementRef::changeControlPoint(int controlPointIndex, const Point& controlPoint) {
    static_cast<DrawingImpl*>(drawing.get())->changeElementControlPointPosition(resolveIndex(), controlPointIndex, controlPoint);
}
void ElementRef::moveForward() {
    static_cast<DrawingImpl*>(drawing.get())->moveElement(resolveIndex(), resolveIndex() + 1);
}
void ElementRef::moveBackward() {
    static_cast<DrawingImpl*>(drawing.get())->moveElement(resolveIndex(), resolveIndex() - 1);
}
void ElementRef::moveToFront() {
    static_cast<DrawingImpl*>(drawing.get())->moveElement(resolveIndex(), static_cast<DrawingImpl*>(drawing.get())->getElementCount() - 1);
}
void ElementRef::moveToBack() {
    static_cast<DrawingImpl*>(drawing.get())->moveElement(resolveIndex(), 0);
}
void ElementRef::remove() {
    static_cast<DrawingImpl*>(drawing.get())->removeElement(resolveIndex());
}

} // end namespace pdg

namespace pdg {
const char* ElementRef::getText() const {
    return static_cast<DrawingImpl*>(drawing.get())->textElement(resolveIndex()).text.c_str();
}
void ElementRef::setText(const char* value) {
    auto& element=static_cast<DrawingImpl*>(drawing.get())->textElement(resolveIndex());
    element.text=TextElement::checkedText(value);
}
}
