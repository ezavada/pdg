// Turn the converter's polygon exchange records into PDG's native Drawing stream.
#include "pdg/sys/drawing.h"
#include "pdg/sys/serializer.h"
#include "pdg/sys/deserializer.h"
#include "pdg/sys/initializer.h"
#include "drawing-snapshot.h"
#include <cmath>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

// This offline tool never initializes graphics or installs app event handlers.
namespace pdg {
bool Initializer::allowHorizontalOrientation() throw() { return true; }
bool Initializer::allowVerticalOrientation() throw() { return true; }
const char* Initializer::getAppName(bool) throw() { return "PDG drawing encoder"; }
const char* Initializer::getMainResourceFileName() throw() { return nullptr; }
bool Initializer::installGlobalHandlers() throw() { return false; }
bool Initializer::getGraphicsEnvironmentDimensions(Rect, Rect, long& width, long& height, uint8& depth) throw() {
    width = height = 1; depth = 32; return false;
}
}

int main(int argc, char** argv) {
    try {
        if (argc != 3) throw std::runtime_error("Usage: pdg-encode-drawing geometry.txt output.pdgdrawing");
        std::ifstream input(argv[1]);
        std::string magic;
        unsigned version = 0, count = 0;
        input >> magic >> version >> count;
        if (!input || magic != "PDG_POLYGONS" || version != 1 || count > 1000000)
            throw std::runtime_error("Invalid polygon exchange header");
        std::unique_ptr<pdg::Drawing> drawing(pdg::Drawing::create());
        for (unsigned i = 0; i < count; ++i) {
            unsigned r, g, b, size;
            input >> r >> g >> b >> size;
            if (!input || r > 255 || g > 255 || b > 255 || size < 3 || size > 1000000)
                throw std::runtime_error("Invalid polygon exchange record");
            std::vector<pdg::Point> points;
            points.reserve(size);
            for (unsigned p = 0; p < size; ++p) {
                float x, y;
                input >> x >> y;
                if (!input || !std::isfinite(x) || !std::isfinite(y))
                    throw std::runtime_error("Invalid polygon coordinate");
                points.emplace_back(x, y);
            }
            pdg::Attributes attrs;
            attrs.fillColor(pdg::Color(r / 255.f, g / 255.f, b / 255.f))
                .fillOpacity(1).lineStyle(pdg::lineStyle_None);
            std::unique_ptr<pdg::ElementRef> element(drawing->addPolygon(pdg::Polygon(points), attrs));
        }
        input >> std::ws;
        if (!input.eof()) throw std::runtime_error("Trailing polygon exchange data");
        pdg::Serializer writer;
        pdg::serializeDrawing(drawing.get(), &writer);
        // Every export must survive the actual native loader before it is saved.
        pdg::Deserializer reader;
        reader.setDataCopy(writer.getDataPtr(), writer.getDataSize());
        auto restored = pdg::deserializeDrawing(&reader);
        if (!restored || restored->getElementCount() != drawing->getElementCount())
            throw std::runtime_error("Drawing round trip changed the element count");
        for (size_t i = 0; i < restored->getElementCount(); ++i) {
            std::unique_ptr<pdg::ElementRef> original(drawing->getElement(i));
            std::unique_ptr<pdg::ElementRef> loaded(restored->getElement(i));
            if (original->type() != loaded->type() || original->getControlPoints() != loaded->getControlPoints())
                throw std::runtime_error("Drawing round trip changed geometry");
            pdg::Attributes a, b;
            original->getAttributes(a); loaded->getAttributes(b);
            if (a.getFillColor() != b.getFillColor() || b.getLineStyle() != pdg::lineStyle_None)
                throw std::runtime_error("Drawing round trip changed appearance");
        }
        std::ofstream output(argv[2], std::ios::binary);
        output.write(reinterpret_cast<const char*>(writer.getDataPtr()), writer.getDataSize());
        output.close();
        if (!output) throw std::runtime_error("Cannot write Drawing stream");
        std::cout << count << " polygons, " << writer.getDataSize() << " bytes, native round trip passed\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
