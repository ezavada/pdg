#include <pdg/sys/serializer.h>
#include <pdg/sys/deserializer.h>
#include <pdg/sys/scene.h>
#include <pdg/sys/sprite.h>
#include <pdg/sys/initializer.h>
#include <iostream>
#include <stdexcept>

namespace pdg {
bool Initializer::allowHorizontalOrientation() noexcept { return true; }
bool Initializer::allowVerticalOrientation() noexcept { return true; }
const char* Initializer::getAppName(bool) noexcept { return "Independent consumer"; }
const char* Initializer::getMainResourceFileName() noexcept { return nullptr; }
bool Initializer::installGlobalHandlers() noexcept { return false; }
bool Initializer::getGraphicsEnvironmentDimensions(Rect, Rect, long& w, long& h, uint8& d) noexcept {
    w = h = 1; d = 32; return false;
}
}

struct ConsumerSprite : pdg::Sprite {};

int main() {
    pdg::Serializer writer;
    writer.serialize_uint(42);
    writer.serialize_str("external C++20 consumer");
    pdg::Deserializer reader;
    reader.setDataCopy(writer.getDataPtr(), static_cast<uint32>(writer.getDataSize()));
    if (reader.deserialize_uint() != 42) throw std::runtime_error("integer roundtrip");
    char text[64]{};
    reader.deserialize_str(text, sizeof(text));
    if (std::string(text) != "external C++20 consumer") throw std::runtime_error("string roundtrip");
    pdg::Scene scene;
    scene.setManual(true);
    scene.advance(0.25);
    if (scene.getSimulationTime() != 0.25) throw std::runtime_error("scene clock");
    ConsumerSprite sprite;
    sprite.moveTo(pdg::Point(12, 34), 0);
    if (sprite.getLocation().x != 12) throw std::runtime_error("sprite location");
    std::cout << "PASS: independent C++20 consumer\n";
}
