// Read actual native framebuffer pixels on both regular and Retina displays.
#import <AppKit/AppKit.h>
#import <objc/runtime.h>
#include "graphics-opengl.h"
#include "internals.h"
#include "glfw/internals-glfw.h"
#include "pdg-main.h"
#include "pdg/sys/initializer.h"
#include "pdg/sys/attributes.h"
#include "pdg/sys/image.h"
#include <iostream>
#include <cstring>
#include <cmath>
#include <stdexcept>
#include <vector>

namespace {
void expect(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}
using PixelFormatInitializer = id (*)(id, SEL, const NSOpenGLPixelFormatAttribute*);
PixelFormatInitializer originalPixelFormatInitializer = nullptr;
int rejectedAcceleratedFormats = 0;
id initializeWithoutHardware(id receiver, SEL selector, const NSOpenGLPixelFormatAttribute* attributes) {
    // GLFW requests acceleration first. Simulate a VM without that renderer,
    // then let AppKit create the actual software context used by the retry.
    if (attributes && attributes[0] == NSOpenGLPFAAccelerated) {
        ++rejectedAcceleratedFormats;
        [receiver release];
        return nil;
    }
    return originalPixelFormatInitializer(receiver, selector, attributes);
}
struct SoftwareRendererFixture {
    Method initializer = nullptr;
    explicit SoftwareRendererFixture(bool enabled) {
        if (!enabled) return;
        initializer = class_getInstanceMethod([NSOpenGLPixelFormat class], @selector(initWithAttributes:));
        expect(initializer != nullptr, "pixel format initializer available");
        originalPixelFormatInitializer = reinterpret_cast<PixelFormatInitializer>(
            method_setImplementation(initializer, reinterpret_cast<IMP>(initializeWithoutHardware)));
    }
    ~SoftwareRendererFixture() {
        if (initializer) method_setImplementation(initializer, reinterpret_cast<IMP>(originalPixelFormatInitializer));
    }
};
void checkOffscreenTargets() {
    using namespace pdg;
    auto& manager = GraphicsManager::instance();
    auto* a = manager.createOffscreenPort(pdg::Rect(32,32));
    auto* b = manager.createOffscreenPort(pdg::Rect(17,23));
    expect(a && b, "alternating offscreen targets created");
    auto fill = [](Port* port, Color color) {
        port->drawRect(port->getDrawingArea(), Attributes().fillColor(color).lineStyle(lineStyle_None));
    };
    a->setClipRect(pdg::Rect(2,3,12,14));
    fill(a,Color(1.f,0.f,0.f)); fill(b,Color(0.f,0.f,1.f)); fill(a,Color(0.f,128.0f/255,0.f));
    auto check = [](Port* port, Color color, pdg::Rect clip) {
        auto* image = Image::createImageFromOffscreenPort(port,true);
        expect(image != nullptr, "offscreen snapshot created");
        for (int y=0;y<port->getDrawingArea().height();++y) for (int x=0;x<port->getDrawingArea().width();++x) {
            const auto actual = image->getPixel(x,y);
            const bool inside = x>=clip.left && x<clip.right && y>=clip.top && y<clip.bottom;
            expect(std::abs(actual.red-(inside?color.red:0))<.025f &&
                std::abs(actual.green-(inside?color.green:0))<.025f &&
                std::abs(actual.blue-(inside?color.blue:0))<.025f &&
                std::abs(actual.alpha-(inside?1:0))<.025f,
                "alternating offscreen targets preserve every clipped pixel");
        }
        image->release();
    };
    check(a,Color(0.f,128.0f/255,0.f),pdg::Rect(2,3,12,14));
    check(b,Color(0.f,0.f,1.f),b->getDrawingArea());
    a->resetClipRect(); fill(a,Color(1.f,0.f,0.f));
    check(a,Color(1.f,0.f,0.f),a->getDrawingArea());
    manager.closeGraphicsPort(a); manager.closeGraphicsPort(b);
}
void checkWindow(NSPoint position, int scale, bool softwareRenderer) {
    using namespace pdg;
    auto& manager = GraphicsManager::instance();
    auto* port = static_cast<pdg::PortImpl*>(manager.createWindowPort(pdg::Rect(64, 48), "PDG placement test"));
    expect(port != nullptr, "PDG placement window created");
    platform_destroyWindow(port->mPlatformWindowRef);
    glfwWindowHint(GLFW_COCOA_RETINA_FRAMEBUFFER, GLFW_TRUE);
    auto* window = glfwCreateWindow(64, 48, "PDG placement test", nullptr, nullptr);
    expect(window != nullptr, "native window created");
    port->mPlatformWindowRef = window;
    glfwSetWindowPos(window, position.x, position.y);
    glfwShowWindow(window);
    glfwMakeContextCurrent(window);
    glfwPollEvents();
    const auto* renderer = glGetString(GL_RENDERER);
    std::cout << "OpenGL renderer: " << (renderer ? reinterpret_cast<const char*>(renderer) : "unavailable") << '\n';
    if (softwareRenderer) expect(renderer && std::strstr(reinterpret_cast<const char*>(renderer), "Software Renderer"),
        "hardware-unavailable retry uses Apple's actual software renderer");
    long width, height, drawableWidth, drawableHeight;
    platform_getWindowContentSize(window, &width, &height);
    platform_getWindowDrawableSize(window, &drawableWidth, &drawableHeight);
    expect(width == 64 && height == 48, "port content dimensions stay in window coordinates");
    handle_framebuffersize_callback(window, drawableWidth, drawableHeight);
    expect(port->getDrawingArea().width() == 64 && port->getDrawingArea().height() == 48,
        "framebuffer resize does not move logical drawing coordinates");
    graphics_startDrawing(port);
    GLint viewport[4]; glGetIntegerv(GL_VIEWPORT, viewport);
    expect(viewport[2] == drawableWidth && viewport[3] == drawableHeight, "viewport covers entire drawable");
    expect(drawableWidth == width * scale && drawableHeight == height * scale, "expected display backing scale exercised");
    auto pixels = [&] {
        graphics_flushText();
        std::vector<unsigned char> data(drawableWidth * drawableHeight * 4);
        glReadPixels(0, 0, drawableWidth, drawableHeight, GL_RGBA, GL_UNSIGNED_BYTE, data.data());
        return data;
    };
    Attributes red; red.fillColor(PDG_RED_COLOR).lineOpacity(0);
    std::vector<unsigned char> data;
    for (auto clip : {pdg::Rect(24, 18, 36, 28), pdg::Rect(24.5f, 18.5f, 36.5f, 28.5f)}) {
        graphics_startDrawing(port);
        port->setClipRect(clip);
        port->drawRect(pdg::Rect(20, 16, 40, 32), red);
        auto actual = pixels();
        for (int y = 0; y < drawableHeight; ++y) for (int x = 0; x < drawableWidth; ++x) {
            const float logicalX = (x + .5f) / scale;
            const float logicalY = (drawableHeight - y - .5f) / scale;
            const bool inside = logicalX >= clip.left && logicalX < clip.right
                && logicalY >= clip.top && logicalY < clip.bottom;
            if ((actual[(y * drawableWidth + x) * 4] > 200) != inside) {
                std::cerr << "Pixel " << x << ',' << y << " at scale " << scale
                    << ": red=" << int(actual[(y * drawableWidth + x) * 4])
                    << ", expected inside=" << inside << ", GL error=" << glGetError()
                    << ", clip=" << clip.left << ',' << clip.top << '-' << clip.right << ',' << clip.bottom << '\n';
            }
            expect((actual[(y * drawableWidth + x) * 4] > 200) == inside,
                "rectangle and fractional clip occupy requested framebuffer coordinates");
        }
        if (clip.left == 24) data = std::move(actual);
    }
    // Nonzero port origins must not introduce a second offset into clipping.
    port->setPortRects(pdg::Rect(10, 20, 74, 68));
    port->setClipRect(pdg::Rect(34, 38, 46, 48));
    graphics_startDrawing(port);
    port->drawRect(pdg::Rect(30, 36, 50, 52), red);
    expect(pixels() == data, "translated port origin preserves local drawing and clipping placement");
    port->setPortRects(pdg::Rect(64, 48));
    graphics_startDrawing(port);
    Attributes white; white.textSize(12).fillColor(PDG_WHITE_COLOR);
    port->drawText("MM", pdg::Point(20, 30), white);
    data = pixels();
    int count = 0;
    for (int y = 0; y < drawableHeight; ++y) for (int x = 0; x < drawableWidth; ++x) {
        if (data[(y * drawableWidth + x) * 4] > 80) {
            ++count;
            expect(x >= 19 * scale && x < 45 * scale && y >= 17 * scale && y < 34 * scale,
                "text appears around the requested baseline");
        }
    }
    expect(count > 20 * scale, "text rendered into requested region");
    auto* font = static_cast<pdg::FontImpl*>(port->getCurrentFont());
    auto* first = port->getTextFromCache("MM", 2, font, 12, 0);
    expect(first->atlas != nullptr, "short text uses an atlas page");
    port->drawText("Hi", pdg::Point(40, 30), white);
    auto* second = port->getTextFromCache("Hi", 2, font, 12, 0);
    expect(second->atlas == first->atlas, "different labels share a texture page");
    graphics_startDrawing(port);
    Attributes green; green.textSize(12).fillColor(PDG_GREEN_COLOR);
    Attributes blue; blue.fillColor(PDG_BLUE_COLOR).lineStyle(lineStyle_None);
    Attributes redText; redText.textSize(12).fillColor(PDG_RED_COLOR);
    port->drawText("MM", pdg::Point(20, 30), redText);
    port->drawRect(port->getDrawingArea(), blue);
    port->drawText("MM", pdg::Point(20, 30), green);
    data = pixels();
    int greenPixels = 0;
    for (size_t offset = 0; offset < data.size(); offset += 4) {
        expect(data[offset] == 0, "shape drawn after text covers the earlier label");
        greenPixels += data[offset + 1] > 80;
    }
    expect(greenPixels > 20 * scale, "text drawn after shape remains visible");
    // Numeric glyph reuse must keep alignment and remain close to the full
    // platform raster, including its fractional advances and antialiasing.
    for (const char* label : {"012345", "Score 123"}) {
        graphics_startDrawing(port);
        port->mDigitCacheEnabled = true;
        port->drawText(label, pdg::Point(4, 30), white);
        auto segmented = pixels();
        const int length = std::strlen(label);
        auto* numeric = port->getTextFromCache(label, length, font, 12, 0);
        expect(numeric->texture == 0, "new numeric label reuses glyph masks without allocating a whole raster");
        const int labelWidth = port->getTextWidth(label, 12, 0);
        const pdg::Rect bounds(4, 30 - std::ceil(font->getFontAscent(12)),
            4 + labelWidth, 30 + std::ceil(font->getFontDescent(12)));
        graphics_startDrawing(port);
        graphics_drawTextRaster(*port, label, length, pdg::Quad(bounds), 12, 0, PDG_WHITE_COLOR);
        auto reference = pixels();
        double error = 0;
        for (size_t offset = 0; offset < reference.size(); offset += 4)
            error += std::abs(int(reference[offset]) - int(segmented[offset]));
        expect(error / (255.0 * drawableWidth * drawableHeight) < .025,
            "numeric glyph masks retain platform raster placement and antialiasing");
        expect(port->getTextWidth(label, 12, 0) == labelWidth, "numeric reuse preserves exact measured width");
        expect(numeric->texture != 0, "repeated label can use a single whole-string raster");
    }
    port->mTextChurnFrames = 0;
    port->mTextLabelsDrawn = port->mNewTextLabels = 0;
    for (int frame = 0; frame < 4; ++frame) {
        graphics_startDrawing(port);
        expect(!port->mDigitCacheEnabled, "stable labels preserve original atlas allocation order");
        port->drawText("Stable 999", pdg::Point(4, 30), white);
    }
    port->mTextChurnFrames = 0;
    port->mTextLabelsDrawn = port->mNewTextLabels = 0;
    for (int frame = 0; frame < 3; ++frame) {
        graphics_startDrawing(port);
        const auto label = std::string("N ") + std::to_string(900 + frame);
        port->drawText(label.c_str(), pdg::Point(4, 30), white);
    }
    expect(port->mDigitCacheEnabled, "sustained changing labels enable digit reuse");
    expect(port->getTextFromCache("N 902", 5, font, 12, 0)->texture == 0,
        "changing counter uses existing glyph masks");
    for (int frame = 0; frame < 3; ++frame) {
        graphics_startDrawing(port);
        port->drawText("N 902", pdg::Point(4, 30), white);
    }
    expect(!port->mDigitCacheEnabled, "returning to stable labels disables digit segmentation");
    // Exercise GPU page eviction, rather than just synthetic LRU bookkeeping.
    Attributes large; large.textSize(32).textStyle(textStyle_Italic).fillColor(PDG_WHITE_COLOR);
    for (int i = 0; i < 5000; ++i) {
        const auto label = std::string("atlas ") + std::to_string(i);
        port->drawText(label.c_str(), pdg::Point(0, 35), large);
    }
    graphics_flushText();
    expect(port->mTextCache.bytes() <= 16 * 1024 * 1024 && port->mTextCache.count() <= 4096,
        "GPU text atlas stays within cache limits after changing thousands of labels");
    graphics_startDrawing(port);
    port->drawText("MM", pdg::Point(20, 30), white);
    data = pixels();
    count = 0;
    for (int y = 0; y < drawableHeight; ++y) for (int x = 0; x < drawableWidth; ++x) {
        if (data[(y * drawableWidth + x) * 4] > 80) {
            ++count;
            expect(x >= 19 * scale && x < 45 * scale && y >= 17 * scale && y < 34 * scale,
                "text placement survives atlas eviction and reupload");
        }
    }
    expect(count > 20 * scale, "evicted label renders correctly when reused");
    std::cout << "Placement passed at " << scale << "x (" << drawableWidth << "x" << drawableHeight << ")\n";
    manager.closeGraphicsPort(port);
    glfwDefaultWindowHints();
}
}
namespace pdg {
bool Initializer::allowHorizontalOrientation() throw() { return true; }
bool Initializer::allowVerticalOrientation() throw() { return true; }
const char* Initializer::getAppName(bool) throw() { return "PDG Placement Tests"; }
const char* Initializer::getMainResourceFileName() throw() { return nullptr; }
bool Initializer::installGlobalHandlers() throw() { return false; }
bool Initializer::getGraphicsEnvironmentDimensions(Rect, Rect, long& width, long& height, uint8& depth) throw() {
    width = height = 1; depth = 32; return false;
}
}
int main(int argc, char** argv) { @autoreleasepool {
    try {
        const bool softwareRenderer = argc == 2 && std::strcmp(argv[1], "--software-renderer") == 0;
        expect(argc == 1 || softwareRenderer, "usage: pdg-retina-placement-tests [--software-renderer]");
        SoftwareRendererFixture softwareFixture(softwareRenderer);
        glfwSetErrorCallback([](int code, const char* description) {
            std::cerr << "GLFW error " << code << ": " << description << '\n';
        });
        expect(pdg::main_initManagers() == 0, "managers initialized");
        checkOffscreenTargets();
        if (softwareRenderer) {
            auto& manager = pdg::GraphicsManager::instance();
            auto* surface = manager.createOffscreenPort(pdg::Rect(16, 16));
            expect(surface != nullptr, "offscreen framebuffer created without hardware acceleration");
            manager.closeGraphicsPort(surface);
        }
        bool testedRegular = false, testedRetina = false;
        const CGFloat desktopTop = NSMaxY([[NSScreen screens] firstObject].frame);
        for (NSScreen* screen in [NSScreen screens]) {
            const int scale = screen.backingScaleFactor;
            if ((scale == 1 && testedRegular) || (scale == 2 && testedRetina)) continue;
            expect(scale == 1 || scale == 2, "supported native display backing scale");
            // A low-resolution OpenGL hint does not turn a Retina display into
            // a 1x display: GLFW still reports its native backing dimensions.
            checkWindow(NSMakePoint(screen.frame.origin.x + 50, desktopTop - NSMaxY(screen.frame) + 100), scale, softwareRenderer);
            if (scale == 1) testedRegular = true;
            else testedRetina = true;
        }
        expect(testedRegular || testedRetina, "at least one display checked");
        if (softwareRenderer) expect(rejectedAcceleratedFormats > 0, "accelerated pixel format failure exercised");
        if (!testedRegular) std::cout << "No 1x display attached; 2x placement checked only\n";
        if (!testedRetina) std::cout << "No 2x Retina display attached; 1x placement checked only\n";
        return 0;
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
} }
