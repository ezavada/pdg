// Private iOS canvas placement, in drawable pixels with a top-left origin.
// Shared by presentation and touch input so scaling/rotation cannot drift.
#ifndef PDG_IOS_CANVAS_H
#define PDG_IOS_CANVAS_H

#include <math.h>

typedef struct {
    double x, y, width, height;
    double canvasWidth, canvasHeight;
    int rotated;
} PDGIOSCanvasLayout;

static inline PDGIOSCanvasLayout pdgIOSCanvasLayout(double width, double height,
    double drawableWidth, double drawableHeight,
    double left, double top, double right, double bottom) {
    PDGIOSCanvasLayout result = {0, 0, 0, 0, width, height, 0};
    double availableWidth = drawableWidth - left - right;
    double availableHeight = drawableHeight - top - bottom;
    if (width <= 0 || height <= 0 || availableWidth <= 0 || availableHeight <= 0) return result;
    double scale = fmin(availableWidth / width, availableHeight / height);
    double rotatedScale = fmin(availableWidth / height, availableHeight / width);
    result.rotated = rotatedScale > scale + 1e-9;
    if (result.rotated) scale = rotatedScale;
    result.width = floor((result.rotated ? height : width) * scale);
    result.height = floor((result.rotated ? width : height) * scale);
    result.x = left + floor((availableWidth - result.width) / 2);
    result.y = top + floor((availableHeight - result.height) / 2);
    return result;
}

static inline void pdgIOSCanvasPoint(PDGIOSCanvasLayout layout, double x, double y,
    double* canvasX, double* canvasY) {
    if (layout.width <= 0 || layout.height <= 0) { *canvasX = *canvasY = -1; return; }
    double u = (x - layout.x) / layout.width, v = (y - layout.y) / layout.height;
    *canvasX = (layout.rotated ? v : u) * layout.canvasWidth;
    *canvasY = (layout.rotated ? 1 - u : v) * layout.canvasHeight;
}

#ifdef __cplusplus
namespace pdg {
void platform_presentCanvas(void* window, unsigned texture, long width, long height);
}
#endif
#endif
