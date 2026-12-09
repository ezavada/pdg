// -----------------------------------------------
// port.h
//
// graphics drawing port functionality
//
// Written by Ed Zavada, 2004-2012
// Copyright (c) 2012, Dream Rock Studios, LLC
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


#ifndef PDG_PORT_H_INCLUDED
#define PDG_PORT_H_INCLUDED

#ifndef PDG_NO_GUI

#include "pdg_project.h"
#include <memory>

#include "pdg/sys/global_types.h"
#include "pdg/sys/coordinates.h"
#include "pdg/sys/color.h"
#include "pdg/sys/image.h"
#include "pdg/sys/imagestrip.h"
#include "pdg/sys/font.h"
#include "pdg/sys/spline.h"
#include "pdg/sys/polygon.h"
#include "pdg/sys/renderer.h"
#include <unordered_set>

#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
#include "pdg_script_bindings.h"
#endif

namespace pdg {

//! \addtogroup Graphics
//! Collection of classes, types and constants that are used for drawing

class Image;
class ImageOpenGL;

// -----------------------------------------------------------------------------------
//! Graphics
//! A collection of static enumerations that are used when drawing
//! \ingroup Graphics
// -----------------------------------------------------------------------------------

//extended drawing, with line thickness and opacity
//thickness: width of line (0 - 255), 0 means no line



// -----------------------------------------------------------------------------------
//! Port
//! An area in which drawing is done, a viewport. This could be a full screen drawing
//! context or a window.
//! \ingroup Graphics
// -----------------------------------------------------------------------------------

class Camera;
class ScopedCameraDrawing;
class SpriteLayer;
class Sprite;

/// Drawing and setter operations return this port by reference for chaining.
class Port : public Renderer {
    friend class ScopedCameraDrawing;
    friend class ScopedOffscreenDrawing;
    friend class PortImpl;
    friend class Camera;
    mutable Camera* mCamera = nullptr;
    std::shared_ptr<Port*> mPointerLifetime = std::make_shared<Port*>(this);
    friend class SpriteLayer;
    friend class GraphicsManager;
    std::vector<SpriteLayer*> mLayers;
    friend class SpriteManager;
    friend void graphics_finishDrawing(Port*);
    std::vector<Camera*> mFrameCameras;
    Camera* mLayerDrawingCamera = nullptr;
    void queueCameraEffects(Camera*);
    void finishCameraEffects();
    Point mCameraAnchor;
    unsigned mScreenDrawingDepth = 0, mCameraDrawingDepth = 0;
    bool mCameraDrawingEnabled = true;
public:

    /// Port-owned camera, created lazily; its viewport always covers this Port.
    Camera* getCamera() const;
    /// Camera under a port-coordinate point, in front-to-back draw order.
    /// Each camera occurs once; index zero selects the frontmost. Hidden views,
    /// input-disabled layer groups and transition destinations are excluded.
    /// The port camera is the final fallback. Returns nullptr outside the Port
    /// or when index exceeds the matching views. Does not require a Sprite hit.
    Camera* getCameraAt(const Point& point, uint32 index = 0) const;
    /// Enumerate eligible Sprite hits through one camera, front to back.
    /// Point uses port coordinates; subscriptions and hover switches do not filter.
    /// Borrowed result, nullptr outside the view or when index is exhausted.
    Sprite* getSpriteAt(const Point& point, Camera* camera, uint32 index = 0) const;
    /// Anchor in port coordinates; initially (0,0). Does not change the camera.
    Port& setCameraAnchor(const Point& anchor) { mCameraAnchor = anchor; return *this; }
    Point getCameraAnchor() const { return mCameraAnchor; }
    glm::mat3 getCameraTransform();
    /// Convert through this port's camera, irrespective of drawing-enable state.
    Point worldToPort(const Point& point);
    /// Inverse camera conversion; excludes explicit layer cameras and parallax.
    Point portToWorld(const Point& point);
    /// Temporarily draw in port coordinates, for UI or already projected content.
    class ScreenDrawingScope {
        Port* mPort;
    public:
        explicit ScreenDrawingScope(Port* port) : mPort(port) { if(mPort) ++mPort->mScreenDrawingDepth; }
        explicit ScreenDrawingScope(Port& port) : ScreenDrawingScope(&port) {}
        ~ScreenDrawingScope() { if(mPort) --mPort->mScreenDrawingDepth; }
        ScreenDrawingScope(const ScreenDrawingScope&) = delete;
        ScreenDrawingScope& operator=(const ScreenDrawingScope&) = delete;
    };
    Port& setCameraDrawingEnabled(bool enabled) { mCameraDrawingEnabled = enabled; return *this; }
    bool getCameraDrawingEnabled() const { return mCameraDrawingEnabled; }
    bool isCameraDrawingEnabled() const { return mCameraDrawingEnabled && !mScreenDrawingDepth && !mCameraDrawingDepth; }

    Port& drawVector(const Vector& v, const Attributes& attrs) { Renderer::drawVector(v, attrs); return *this; }
    Port& drawCircle(const Point& center, float radius, const Attributes& attrs) { Renderer::drawCircle(center, radius, attrs); return *this; }
    Port& drawRoundedRect(const Rect& rect, float radius, const Attributes& attrs) { Renderer::drawRoundedRect(rect, radius, attrs); return *this; }
    Port& drawBezier(const Point& from, const Point& control1, const Point& control2, const Point& to, const Attributes& attrs) { Renderer::drawBezier(from, control1, control2, to, attrs); return *this; }

    // Renderer interface implementation
    virtual Port& drawLine(const Point& from, const Point& to, const Attributes& attrs) override;
    virtual Port& drawRect(const Rect& rect, const Attributes& attrs) override;
    virtual Port& drawQuad(const Quad& quad, const Attributes& attrs) override;
    virtual Port& drawPolygon(const Polygon& polygon, const Attributes& attrs) override;
    virtual Port& drawSpline(const Spline& spline, const Attributes& attrs) override;
    virtual Port& drawEllipse(const Point& center, float xRadius, float yRadius, const Attributes& attrs) override;
    virtual Port& drawArc(const Point& center, float xRadius, float yRadius, float startAngle, float endAngle, const Attributes& attrs) override;

    // New Renderer interface methods
    virtual Port& drawImage(Image* img, const Point& loc, const Attributes& attrs) override;
    virtual Port& drawImage(Image* img, const Rect& rect, const Attributes& attrs) override;
    virtual Port& drawImage(Image* img, const Quad& quad, const Attributes& attrs) override;
    virtual Port& drawDrawing(const Drawing& drawing, const Point& loc, const Attributes& attrs) override;
    virtual Port& drawDrawing(const Drawing& drawing, const Rect& rect, const Attributes& attrs) override;
    virtual Port& drawText(const char* text, const Point& loc, const Attributes& attrs) override;
    virtual Port& drawText(const char* text, const Rect& rect, const Attributes& attrs) override;
    virtual Port& drawSphere(const Point& center, float radius, const Attributes& attrs) override;

    virtual Rect getDrawingArea();
    /// Current single clip in Port coordinates; defaults to the drawing area.
    Rect     getClipRect();
    /// Replace the clip, intersecting with the drawing area. Empty clips suppress all drawing.
    Port& setClipRect(const Rect& rect);
    /// Restore clipping to the full drawing area. There is no clip stack.
    Port& resetClipRect();
    /** Clear the current clip to an exact RGBA color (transparent by default).
     * Unlike drawing a translucent rectangle this replaces the pixels.
     */
    Port& clear(const Color& color = Color(0, 0, 0, 0));
    /** Set the coordinate at the top left of an offscreen surface and reset its clip.
     * Does not move pixels. Main/window ports reject this operation.
     */
    Port& setDrawingOrigin(const Point& origin);


    int      getTextWidth(const char* text, int size,
                            uint32 style = textStyle_Plain,
                            int len = -1);

	// returns the current font used to draw
	Font*    getCurrentFont(uint32 style = textStyle_Plain);

    // set the font used for this port
	// with no params it sets the font to the default font for the port, which is Arial
    Port& setFont(Font* font = 0);

    // set the name of the font used for a particular style of text in this port
    // does not affect what font is used for any other styles
	// passing nil for font resets the font for that style to the default font, which is Arial
    Port& setFontForStyle(Font* font, uint32 style);

    // set a factor by which all font sizes are enlarged or reduced
    // > 1.0 is enlarge, < 1.0 is reduce, 1.0 is no scaling
    Port& setFontScalingFactor(float scaleBy);

	// start tracking a particular area for mouse enter/leave events
	// when the mouse enters that area, a mouse enter event will be generated
	// when the mouse leaves that area, a mouse leave event will be generated
	// userData is passed back in the enter and leave events
	// returns a reference that can be used to stop the tracking
	int      startTrackingMouse(const Rect& rect, void* userData = 0);

	// stop tracking the mouse for a particular tracking rectangle
	Port& stopTrackingMouse(int trackingRef);

	Port& setCursor(Image* cursorImage, const Point& hotSpot);
	Image*      getCursor();
	Port& resetCursor();

#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
	SCRIPT_OBJECT_REF mPortScriptObj;
#endif

#ifndef PDG_INTERNAL_LIB
protected:
#endif
/// @cond INTERNAL
    Port(); // protected constructor, Ports can't be created directly
    virtual ~Port(); // protected destructor, Ports can't be deleted directly
    bool mClipChanged;
/// @endcond

private:
	// image drawing
	
    //! draws image at given location
	void     drawImage(Image* img, const Point& loc);
    //! draws image into a given rectangle, scaling as needed
	void     drawImage(Image* img, const Rect& r);
    //! draws image into a given rectangle, scaling as specified to fit, with optional clipping
	void     drawImage(Image* img, const Rect& r, FitType fitType, bool clipOverflow = false);
    //! draws image at given location, scaling if necessary to fit
	void     drawImage(Image* img, const RotatedRect& rr);
    //! draws image into a given quad-polygon, mapping each of the corners to the corresponding points
	void     drawImage(Image* img, const Quad& quad);	

    //! draws single frame of multiframe image at given location
	void     drawImage(ImageStrip* img, int frame, const Point& loc);
    //! draws single frame of multiframe image into a given rectangle, scaling as needed
	void     drawImage(ImageStrip* img, int frame, const Rect& r);
    //! draws single frame of multiframe image into a given rectangle, scaling as specified to fit, with optional clipping
	void     drawImage(ImageStrip* img, int frame, const Rect& r, FitType fitType, bool clipOverflow = false);
    //! draws single frame of multiframe image at given location, scaling if necessary to fit
	void     drawImage(ImageStrip* img, int frame, const RotatedRect& rr);
    //! draws single frame of multiframe image into a given quad-polygon, mapping each of the corners to the corresponding points
	void     drawImage(ImageStrip* img, int frame, const Quad& quad);	

	// texture drawing


//! draws image as texture filling given area, replicating as needed to fill entire area (deprecated)
   void    drawTexture(Image* img, const Rect& r); // Deprecated
   //! draws single frame of multiframe image as texture filling given area, replicating as needed to fill entire area (deprecated)
   void    drawTexture(ImageStrip* img, int frame, const Rect& r); // Deprecated
   //! draws image as texture wrapped around a sphere (deprecated)
   void    drawTexturedSphere(Image* img, const Point& loc, float radius, float rotation = 0.0f, const Offset& polarOffsetRadians = Offset(0,0), const Offset& lightOffsetRadians = Offset(0,0), const Color& ambientLight = Color(0.5f, 0.5f, 0.5f, 1.0f));
   //! draws single frame of multiframe image as texture wrapped around a sphere (deprecated)
   void    drawTexturedSphere(ImageStrip* img, int frame, const Point& loc, float radius, float rotation = 0.0f, const Offset& polarOffsetRadians = Offset(0,0), const Offset& lightOffsetRadians = Offset(0,0), const Color& ambientLight = Color(0.5f, 0.5f, 0.5f, 1.0f));
   //! draws a solid colored sphere with 3D lighting
   void    drawColoredSphere(const Color& color, const Point& loc, float radius, float rotation = 0.0f, const Offset& polarOffsetRadians = Offset(0,0), const Offset& lightOffsetRadians = Offset(0,0), const Color& ambientLight = Color(0.5f, 0.5f, 0.5f, 1.0f));

   //! draws texture on a polygon with proper texture coordinate mapping (deprecated)
   void    drawTexturedPolygon(Image* img, const Polygon& polygon, const Rect& bounds, const glm::mat3& transform, FitType fitType = fit_Fill);
   void    drawTexturedPolygonImpl(Image* img, const Polygon& polygon, const Rect& bounds,
                                  const glm::mat3& transform, FitType fitType, const glm::mat3& fitting);

   // text drawing and measurement

   // private (deprecated) methods
   void     drawText(const char* text, const Point& loc, int size,
                           uint32 style = textStyle_Plain,
                           Color rgba = PDG_BLACK_COLOR);

    // private (deprecated) methods
   void	 drawText(const char* text, const Rect& r, int size,
                           uint32 style = textStyle_Plain,
                           Color rgba = PDG_BLACK_COLOR);
   void	 drawText(const char* text, const RotatedRect& rr, int size,
                           uint32 style = textStyle_Plain,
                           Color rgba = PDG_BLACK_COLOR);
   void	 drawText(const char* text, const Quad& quad, int size,
                           uint32 style = textStyle_Plain,
                           Color rgba = PDG_BLACK_COLOR);


private:
    friend class ImageOpenGL;
    // Non-owning links let retained images outlive their last drawing port.
    std::unordered_set<ImageOpenGL*> mLinkedImages;
};

inline void
Port::drawImage(Image* img, const Rect& r) {
	drawImage(img, (const Quad)r);
}

inline void 
Port::drawImage(Image* img, const RotatedRect& rr) {
	drawImage(img, (const Quad)rr);
}

inline void
Port::drawImage(ImageStrip* img, int frame, const Rect& r) {
	drawImage(img, frame, (const Quad)r);
}

inline void 
Port::drawImage(ImageStrip* img, int frame, const RotatedRect& rr) {
	drawImage(img, frame, (const Quad)rr);
}

inline void 
Port::drawText(const char* text, const Rect& r, int size, uint32 style, Color rgba) {
	drawText(text, (const Quad)r, size, style, rgba);
}

inline void 
Port::drawText(const char* text, const RotatedRect& rr, int size, uint32 style, Color rgba) {
	drawText(text, (const Quad)rr, size, style, rgba);
}


} // end namespace pdg

#endif // PDG_NO_GUI

#endif // PDG_PORT_H_INCLUDED
