// -----------------------------------------------
//  drawing.h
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

#ifndef PDG_DRAWING_H_INCLUDED
#define PDG_DRAWING_H_INCLUDED

#include "pdg_project.h"

#include "pdg/sys/coordinates.h"
#include "pdg/sys/global_types.h"
#include "pdg/sys/color.h"
#include "pdg/sys/spline.h"
#include "pdg/sys/polygon.h"
#include "pdg/sys/image.h"
#include "pdg/sys/imagestrip.h"
#include "pdg/sys/port.h"
#include "pdg/sys/attributes.h"

#include <vector>
#include <utility>
#include <memory>

#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
#include "pdg_script_bindings.h"
#endif

#include "pdg/sys/sounddefinition.h"
namespace pdg {

    class Drawing;
    class AnimatedBase;
    class Scene;
    class ElementController;

    enum ElementType {
        type_Line = 1,
        type_Spline,
        type_Arc,
        type_Rect,
        type_Quad,
        type_Polygon,
        type_Ellipse,
        type_Image,
        type_ImageStrip,
        type_Drawing,  // a drawing can contain other drawings
        type_Text,
        type_SoundEmitter,
    };

    class ElementRef {
      #ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
        friend class ElementRefWrap;
        friend class DrawingWrap;
      #endif // PDG_COMPILING_FOR_SCRIPT_BINDINGS
     public:

        ElementType type() const;
        /// Canonical borrowed controller, created lazily from current effective attributes.
        ElementController* getAnimator() const;

        // control points vary by element type
        // points are in Drawing's coordinate system
        const std::vector<Point>& getControlPoints() const;   // all the control points for the element
        const Point& getControlPoint(int controlPointIndex) const;
        void changeControlPoint(int controlPointIndex, const Point& controlPoint);

        /// Borrow the owned UTF-8 text; throws for non-text or removed elements.
        const char* getText() const;
        /// Copy replacement UTF-8 text without changing layout or styling.
        void setText(const char* text);
        SoundEmitterDefinition getSoundEmitterDefinition() const;
        void setSoundEmitterDefinition(const SoundEmitterDefinition& definition);

        void getAttributes(Attributes& attrs) const;
        void resetAttributes(const Attributes& attrs);
        /// Use current values from attrs on every replay, bounds query and hit test.
        /// Part attachment supplies a Scene clock; unattached sources use Scene::addAnimated().
        /// Source destruction freezes its last sample.
        void setLiveAttributes(const Attributes& attrs);
        /// Freeze the current sample and stop following its source.
        void clearLiveAttributes();
        bool hasLiveAttributes() const;

        void moveForward();
        void moveBackward();
        void moveToFront();
        void moveToBack();

        void remove();

        ElementRef(Drawing* drawing, uint32_t index);
        virtual ~ElementRef() {
        #ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
          #ifndef PDG_NO_GUI
            CleanupElementRefScriptObject(mElementRefScriptObj);
          #endif
        #endif
        }

      protected:
        std::shared_ptr<Drawing> drawing;
        size_t resolveIndex() const;
        std::weak_ptr<void> identity;
      public:
      #ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
        SCRIPT_OBJECT_REF mElementRefScriptObj;
      #endif // PDG_COMPILING_FOR_SCRIPT_BINDINGS
    };

    class Drawing {
      #ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
        friend class DrawingWrap;
      #endif // PDG_COMPILING_FOR_SCRIPT_BINDINGS
    public:
        static Drawing* create();
        /// @cond INTERNAL
        static uint64 soundDefinitionRevision();
        /// @endcond
        // An owning handle to the same editable contents, independent of this wrapper's lifetime.
        virtual std::shared_ptr<Drawing> share() const = 0;

        virtual ~Drawing() {
        #ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
          #ifndef PDG_NO_GUI
            CleanupDrawingScriptObject(mDrawingScriptObj);
          #endif
        #endif
        }

		    // Add operations to the drawing. Returns the index of the added element.
		    virtual ElementRef* addLine(const Point& from, const Point& to, const Attributes& attrs) = 0;
        virtual ElementRef* addSpline(Spline&& spline, const Attributes& attrs) = 0;
        virtual ElementRef* addArc(const Point& center, float xRadius, float yRadius, float startAngle, float endAngle, const Attributes& attrs) = 0;
        virtual ElementRef* addRect(const Rect& rect, const Attributes& attrs) = 0;
        virtual ElementRef* addQuad(const Quad& quad, const Attributes& attrs) = 0;
        virtual ElementRef* addPolygon(Polygon&& polygon, const Attributes& attrs) = 0;
        virtual ElementRef* addEllipse(const Point& center, float xRadius, float yRadius, const Attributes& attrs) = 0;

        virtual ElementRef* addImage(const Rect& rect, const Image& image, const Attributes& attrs) = 0;
        virtual ElementRef* addImageStrip(const Rect& rect, const ImageStrip& imageStrip, const Attributes& attrs) = 0;
        /// Add owned UTF-8 text laid out in a local rectangle using text attributes.
        virtual ElementRef* addText(const char* text, const Rect& rect, const Attributes& attrs) = 0;

        virtual ElementRef* addSoundEmitter(const SoundEmitterDefinition& definition)=0;
#ifndef PDG_NO_SOUND
        AnimatedBase* createSoundInstance(Scene* scene=nullptr) const;
#endif
        virtual ElementRef* addDrawing(const Rect& rect, const Drawing& drawing, const Attributes& attrs) = 0;

		    virtual size_t getElementCount() const = 0;
        virtual ElementRef* getElement(size_t index) const = 0;
        virtual ElementRef* getElementHitBy(const Point& point) const = 0;  // returns the index of the element hit by the point, or -1 if no element is hit
		
		// Geometric operations
		virtual Rect getBounds() const = 0;
		virtual Point centerPoint() const = 0;
		virtual bool empty() const = 0;
        /// @cond INTERNAL
        // Single-image artwork adapter; borrowed image, source pixels and local quad.
        virtual void collectAnimated(std::vector<AnimatedBase*>& targets) const = 0;
        virtual void collectSoundEmitters(std::vector<DrawingSoundOccurrence>& result) const=0;
        virtual bool getImageFrame(Image*& image, Rect& pixels, Quad& destination) const { return false; }
        /// @endcond

        glm::mat3 destinationTransform(const Quad& destination) const;
    #ifndef PDG_NO_GUI
        // Replay with parent attributes. Local strokes scale by sqrt(abs(det(transform)));
        // otherwise thickness is in port pixels. Element attributes remain unchanged.
        virtual void drawTransformed(Port* port, const Attributes& parent, bool localStrokes = false) const = 0;
        // Map bounds into a finite affine parallelogram; degenerate source axes retain unit scale.

    protected:
        /// @cond INTERNAL
        // Internal replay entry points; applications use Port::drawDrawing().
        virtual void draw(Port* port) = 0;
        virtual void draw(Port* port, const Rect& rect) = 0;
        virtual void draw(Port* port, const Quad& quad) = 0;
        virtual void draw(Port* port, const RotatedRect& rr) = 0;
        /// @endcond
    public:
    #endif // PDG_NO_GUI

  #ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    SCRIPT_OBJECT_REF mDrawingScriptObj;
  #endif
    protected:
        // Constructors
        Drawing() {
        #ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
          INIT_SCRIPT_OBJECT(mDrawingScriptObj);
        #endif
        }
	};
	
} // end namespace pdg

#endif // PDG_DRAWING_H_INCLUDED
