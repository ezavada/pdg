#ifndef PDG_ELEMENT_CONTROLLER_H_INCLUDED
#define PDG_ELEMENT_CONTROLLER_H_INCLUDED

#include "pdg/sys/animatedattributes.h"
#include "pdg/sys/polygon.h"
#include <array>
#include <map>

namespace pdg {
class ElementRef;
class DrawingImpl;
struct ElementControllerBinding;

/** One element's geometry, appearance and transform scheduler.
 * Obtain the canonical borrowed controller from ElementRef::getAnimator().
 * The Drawing owns it; retain it before outliving the Drawing. Reordering keeps
 * the binding; removal invalidates geometry operations and stops its schedule.
 * Polygon coordinates are local, before the element's attribute transform.
 * Drawing snapshots capture artwork; controller snapshots also retain schedules.
 */
class ElementController : public AnimatedAttributes<ElementController> {
public:
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    SCRIPT_OBJECT_REF mElementControllerScriptObj{};
#endif
    uint32 getMyClassTag() const override { return CLASSTAG_ELEMENT_CONTROLLER; }
    uint32 getSerializedSize(ISerializer*) const override;
    void serialize(ISerializer*) const override;
    void deserialize(IDeserializer*) override;
    static ISerializable* CreateInstance();

    /// Detached copy of the current polygon; throws for other element types.
    Polygon getPolygon() const;
    /// Replace geometry immediately, cancelling only its geometry channel.
    ElementController& setPolygon(const Polygon& polygon);
    /// Snapshot the destination now; capture the source when this operation starts.
    /// Corresponding point counts/order must match. Concave polygons are supported.
    ElementController& morph(const Polygon& target, double seconds, EasingFunc easing = easeInOutQuad);
    Self& morph(const ElementRef& target, double seconds, EasingFunc easing = easeInOutQuad);
    Self& morph(const ElementController& target, double seconds, EasingFunc easing = easeInOutQuad);

    /// @cond INTERNAL
    void geometryEdited();
    void detachElement();
    void resetElementAttributes(const Attributes&);
    /// @endcond
protected:
    std::vector<const float*> tweenFields() const override;
    void animationValuesChanged() override;
    void cancelAnimation(float*) override;
    bool animationChannelsConflict(float*,float*) const override;
    uint32 scriptClassTag() const override { return CLASSTAG_ELEMENT_CONTROLLER; }
private:
    friend class ElementRef;
    friend class DrawingImpl;
    friend class IDeserializer;
    ElementController();
    ElementController(const Attributes&, const std::shared_ptr<ElementControllerBinding>&);
    struct Geometry {
        std::vector<Point> from,to;
        // Computed once per activation, including restored endpoint records.
        // Double deltas also handle the full finite float coordinate range.
        std::vector<std::array<double,2>> delta;
        Geometry(std::vector<Point> source,std::vector<Point> target)
            : from(std::move(source)),to(std::move(target)),delta(to.size()) {
            for(size_t i=0;i<to.size();++i)
                delta[i]={double(to[i].x)-from[i].x,double(to[i].y)-from[i].y};
        }
    };
    std::weak_ptr<ElementControllerBinding> mElement;
    bool mDetached = true;
    float mGeometrySelector = 0, mGeometryProgress = 0;
    float mPublishedGeometrySelector = -1, mPublishedGeometryProgress = 0;
    unsigned mNextGeometry = 1;
    std::map<unsigned,Geometry> mGeometry;
    std::vector<Point> mCurrentPolygon;
    void requirePolygon() const;
    void publishGeometry();
    void pruneGeometry();
    void applyGeometry(const std::vector<Point>& target,double seconds,EasingFunc easing);
};

struct MorphPreparationOptions {
    std::vector<std::vector<unsigned>> landmarks;
    unsigned maxPoints = 4096;
};
/// Establish a common cyclic point layout, inserting points without changing outlines.
/// Landmark indices identify corresponding features in each input polygon.
/// Without landmarks, winding and starting points are aligned geometrically.
std::vector<Polygon> prepareMorph(const std::vector<const Polygon*>& polygons,
    const MorphPreparationOptions& options = {});
}
#endif
