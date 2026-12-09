#include "../../src/sys/ios/ios-canvas.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <utility>

static void near(double actual, double expected) { assert(std::abs(actual - expected) < 1e-6); }

int main() {
    // Modern phone and tablet backing pixels, landscape and portrait canvases.
    for (auto size : {std::pair{2622., 1206.}, std::pair{2420., 1668.}}) {
        for (auto canvas : {std::pair{960., 640.}, std::pair{800., 600.}, std::pair{640., 960.}}) {
            auto layout = pdgIOSCanvasLayout(canvas.first, canvas.second, size.first, size.second, 80, 0, 80, 40);
            assert(layout.rotated == (canvas.first < canvas.second));
            assert(layout.x >= 80 && layout.y >= 0);
            assert(layout.x + layout.width <= size.first - 80);
            assert(layout.y + layout.height <= size.second - 40);
            assert(std::abs(layout.x + layout.width / 2 - size.first / 2) <= .5);
            assert(std::abs(layout.y + layout.height / 2 - (size.second - 40) / 2) <= .5);
            double ratio = layout.rotated ? canvas.second / canvas.first : canvas.first / canvas.second;
            assert(std::abs(layout.width - layout.height * ratio) <= ratio + 1);
            for (auto uv : {std::pair{0., 0.}, std::pair{1., 0.}, std::pair{0., 1.}, std::pair{1., 1.}, std::pair{.5, .5}}) {
                double x, y;
                double u = layout.rotated ? 1 - uv.second : uv.first;
                double v = layout.rotated ? uv.first : uv.second;
                pdgIOSCanvasPoint(layout, layout.x + u * layout.width, layout.y + v * layout.height, &x, &y);
                near(x, uv.first * canvas.first); near(y, uv.second * canvas.second);
            }
        }
    }
    auto portrait = pdgIOSCanvasLayout(960, 640, 1206, 2622, 0, 80, 0, 40);
    assert(portrait.rotated);
    auto square = pdgIOSCanvasLayout(640, 640, 1000, 1000, 0, 0, 0, 0);
    assert(!square.rotated);
    double x, y;
    pdgIOSCanvasPoint(square, -10, 1010, &x, &y);
    assert(x < 0 && y > 640); // Preserve outside coordinates for pointer capture/drags.
    auto empty = pdgIOSCanvasLayout(0, 640, 0, 0, 0, 0, 0, 0);
    pdgIOSCanvasPoint(empty, 0, 0, &x, &y); near(x, -1); near(y, -1);
    std::cout << "PASS iOS canvas fit, rotation, centering and inverse touch transform\n";
}
