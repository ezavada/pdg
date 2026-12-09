#ifndef PDG_EM_GRID_H
#define PDG_EM_GRID_H
#include "pdg/sys/layergroup.h"
#include "pdg/sys/scene.h"
#include "pdg/sys/spritelayer.h"
#include <emscripten/bind.h>
#include <vector>
namespace pdg {
// @pdg-adapter {"name":"browser.animatedValueRegister","value":{"symbol":"pdg::browserRegisterAnimatedValue","header":"src/bindings/emscripten/pdg_em_grid.h"}}
inline void browserRegisterAnimatedValue(AnimatedBase& owner,const std::string& name,emscripten::val getter,emscripten::val setter) {
    browserPartCall([&] {
        if(getter.typeOf().as<std::string>()!="function" || setter.typeOf().as<std::string>()!="function") throw std::invalid_argument("Expected property callbacks");
        owner.registerAnimatedValue(name,[getter] {
            auto result=getter();
            if(result.typeOf().as<std::string>()!="number") throw std::runtime_error("Animated property getter must return a number");
            return result.as<float>();
        },[setter](float value) {
            auto result=setter(value);
            if(!result.isUndefined() && !result.isNull()) throw std::runtime_error("Animated property setter must return undefined");
        });
    });
}
inline uintptr_t browserLayerGroupIdentity(const LayerGroup& group) {return reinterpret_cast<uintptr_t>(&group);}
// Byte uploads preserve view offsets and copy into native storage for this call.
inline std::vector<uint8_t> browserGridBytes(const emscripten::val& data,size_t maximum) {
    using emscripten::val;
    if(!data.instanceof(val::global("Uint8Array")))throw std::invalid_argument("Expected Uint8Array");
    auto buffer=data["buffer"],shared=val::global("SharedArrayBuffer");
    if(!shared.isUndefined() && buffer.instanceof(shared))throw std::invalid_argument("Shared byte arrays are not supported");
    auto view=val::global("Uint8Array").new_(buffer,data["byteOffset"],data["byteLength"]);
    auto size=view["byteLength"].as<size_t>();if(size>maximum)throw std::invalid_argument("Grid byte upload exceeds limit");
    std::vector<uint8_t> bytes(size);
    if(size)val(emscripten::typed_memory_view(size,bytes.data())).call<void>("set",view);
    return bytes;
}
// @pdg-adapter {"name":"pdg.createHexLayer","value":{"symbol":"pdg::browserCreateHexLayer","header":"src/bindings/emscripten/pdg_em_grid.h","allow_raw_pointers":true}}
inline SpriteLayer* browserCreateHexLayer(emscripten::val port) {
    return browserPartCall([&]{return createHexLayer(port.isNull() || port.isUndefined()?nullptr:port.as<Port*>(emscripten::allow_raw_pointers()));});
}
// @pdg-adapter {"name":"Scene.removeLayerGroup","value":{"symbol":"pdg::browserSceneRemoveLayerGroup","header":"src/bindings/emscripten/pdg_em_grid.h","allow_raw_pointers":true}}
inline void browserSceneRemoveLayerGroup(Scene& scene,LayerGroup* group) {
    browserPartCall([&]{scene.removeLayerGroup(group);group->release();});
}
// @pdg-adapter {"name":"SpriteLayer.loadGridChunk","value":{"symbol":"pdg::browserLoadGridChunk","header":"src/bindings/emscripten/pdg_em_grid.h"}}
inline void browserLoadGridChunk(SpriteLayer& layer,int32_t q,int32_t r,emscripten::val data) {
    browserPartCall([&]{auto bytes=browserGridBytes(data,2176);layer.loadGridChunk(q,r,bytes.data(),bytes.size());});
}
// @pdg-adapter {"name":"SpriteLayer.loadGridRegion","value":{"symbol":"pdg::browserLoadGridRegion","header":"src/bindings/emscripten/pdg_em_grid.h"}}
inline void browserLoadGridRegion(SpriteLayer& layer,int32_t q,int32_t r,uint32_t width,uint32_t height,emscripten::val data) {
    browserPartCall([&]{
        const uint64_t count=uint64_t(width)*height;if(count>1048576)throw std::invalid_argument("Grid region exceeds limit");
        auto bytes=browserGridBytes(data,2097152);if(bytes.size()!=count*2)throw std::invalid_argument("Grid region byte length mismatch");
        std::vector<uint16_t> words(count);for(size_t i=0;i<count;++i)words[i]=uint16_t(bytes[2*i])|(uint16_t(bytes[2*i+1])<<8);
        layer.loadGridRegion(q,r,width,height,words);
    });
}
// @pdg-adapter {"name":"SpriteLayer.setGridAnimation","value":{"symbol":"pdg::browserSetGridAnimation","header":"src/bindings/emscripten/pdg_em_grid.h"}}
inline void browserSetGridAnimation(SpriteLayer& layer,uint32_t slot,emscripten::val data) {
    browserPartCall([&]{
        auto bytes=browserGridBytes(data,16384);if(bytes.size()%4)throw std::invalid_argument("Invalid animation bytes");
        std::vector<TileGrid::Frame> frames;
        for(size_t i=0;i<bytes.size();i+=4)frames.push_back({uint16_t(uint16_t(bytes[i])|(uint16_t(bytes[i+1])<<8)),(uint16_t(bytes[i+2])|(uint16_t(bytes[i+3])<<8))/1000.});
        layer.setGridAnimation(slot,frames);
    });
}
inline TileDrawCallback browserTileDrawCallback(const emscripten::val& callback) {
    using emscripten::val;
    if(callback.isNull() || callback.isUndefined())return {};
    if(callback.typeOf().as<std::string>()!="function")throw std::invalid_argument("Expected a tile draw callback");
    return [callback](const TileDrawContext& info){
        auto event=val::object();event.set("word",info.word);event.set("userData",info.userData);
        event.set("q",info.cell.q);event.set("r",info.cell.r);
        auto ports=val::module_property("_emscriptenPortsById");
        auto port=info.port&&!ports.isUndefined()?ports.call<val>("get",reinterpret_cast<uintptr_t>(info.port)):val::null();
        event.set("port",port.isUndefined()?val::null():port);
        auto corners=val::array();
        for(unsigned i=0;i<info.cornerCount;++i){auto point=val::object();point.set("x",info.corners[i].x);point.set("y",info.corners[i].y);corners.set(i,point);}
        event.set("corners",corners);
        auto result=callback(event);
        if(!result.isNull() && !result.isUndefined() && result["then"].typeOf().as<std::string>()=="function")
            throw std::invalid_argument("Tile draw callbacks must complete synchronously");
    };
}
// @pdg-adapter {"name":"SpriteLayer.setDrawTileCallback","value":{"symbol":"pdg::browserSetDrawTileCallback","header":"src/bindings/emscripten/pdg_em_grid.h"}}
inline void browserSetDrawTileCallback(SpriteLayer& layer,emscripten::val callback) {
    browserPartCall([&]{layer.setDrawTileCallback(browserTileDrawCallback(callback));});
}
// @pdg-adapter {"name":"SpriteLayer.setPostDrawTileCallback","value":{"symbol":"pdg::browserSetPostDrawTileCallback","header":"src/bindings/emscripten/pdg_em_grid.h"}}
inline void browserSetPostDrawTileCallback(SpriteLayer& layer,emscripten::val callback) {
    browserPartCall([&]{layer.setPostDrawTileCallback(browserTileDrawCallback(callback));});
}
}
#endif
