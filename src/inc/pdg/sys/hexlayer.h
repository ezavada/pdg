#ifndef PDG_HEXLAYER_H_INCLUDED
#define PDG_HEXLAYER_H_INCLUDED
#include "pdg/sys/spritelayer.h"
namespace pdg {
/** Camera-aware hex rendering projection. Games/kits own authoritative map data.
 * \warning Experimental and unstable; API and rendering behavior may change
 * without backward compatibility.
 */
class HexLayer : public SpriteLayer {
public:
    HexLayer(){configureHexGrid(true,16);}
#ifndef PDG_NO_GUI
    explicit HexLayer(Port* port):SpriteLayer(port){configureHexGrid(true,16);}
#endif
    uint32 getMyClassTag()const override{return 0xFFFFFF13;}
    uint32 getSerializedSize(ISerializer*)const override{throw std::logic_error("Save hex maps through the owning model");}
    void serialize(ISerializer*)const override{throw std::logic_error("Save hex maps through the owning model");}
    void deserialize(IDeserializer*)override{throw std::logic_error("Load hex maps through the owning model");}
};
HexLayer* createHexLayer();
#ifndef PDG_NO_GUI
HexLayer* createHexLayer(Port* port);
#endif
}
#endif
