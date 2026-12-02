#ifndef PDG_TILEGRID_H_INCLUDED
#define PDG_TILEGRID_H_INCLUDED
#include "pdg/sys/hexgrid.h"
#include "pdg/sys/spatialtransform.h"
#include <bitset>
#include <map>
#include <functional>
#include <memory>
namespace pdg {
class Image;class Port;class SpriteLayer;
struct TileEncoding {
    bool hex=false;unsigned indexBits=6,indexShift=0;
    TileEncoding(bool hex=false,unsigned sheetSide=8):hex(hex) { setSheetSide(sheetSide); }
    void setSheetSide(unsigned side) {
        if(side!=8&&side!=16&&side!=32&&side!=64)throw std::invalid_argument("Sheet side must be 8,16,32 or 64");
        unsigned bits=side==8?6:side==16?8:side==32?10:12;
        if(hex&&bits>11)throw std::invalid_argument("64x64 hex sheet needs 17 bits");indexBits=bits;indexShift=0;
    }
    void setIndexShift(unsigned shift){if(shift+uint64_t(indexBits)>(hex?11:12))throw std::invalid_argument("Index field overlaps transform bits");indexShift=shift;}
    unsigned index(uint16_t word)const{return (word>>indexShift)&((1u<<indexBits)-1);}
    unsigned user(uint16_t word)const{unsigned out=0,j=0;for(unsigned i=0;i<(hex?11u:12u);++i)if(i<indexShift||i>=indexShift+indexBits){out|=((word>>i)&1)<<j;++j;}return out;}
    unsigned rotation(uint16_t word)const{return (word>>(hex?11:12))&(hex?7:3);}
    void validate(uint16_t word)const{if(hex&&rotation(word)>5)throw std::invalid_argument("Hex rotation must be 0..5");}
};
// 32x32 axial parallelogram chunks contain no per-cell coordinates/pointers.
// Occupancy distinguishes a real word-zero tile from a hole. 2176 cell bytes/chunk plus revision/index overhead.
class GridCells {
public:
    struct Chunk {std::array<uint16_t,1024> words{};std::bitset<1024> occupied;uint64_t revision=0;};
    std::map<HexCoord,Chunk> chunks;
    static int32_t divide(int32_t v){return int32_t((int64_t(v)-(v<0?31:0))/32);}
    static HexCoord chunkKey(HexCoord c){return {divide(c.q),divide(c.r)};}
    static unsigned offset(HexCoord c){auto k=chunkKey(c);return unsigned(int64_t(c.q)-int64_t(k.q)*32)+32*unsigned(int64_t(c.r)-int64_t(k.r)*32);}
    bool get(HexCoord c,uint16_t& word)const{auto i=chunks.find(chunkKey(c));if(i==chunks.end()||!i->second.occupied[offset(c)])return false;word=i->second.words[offset(c)];return true;}
    void set(HexCoord c,uint16_t word){auto& t=chunks[chunkKey(c)];auto o=offset(c);t.words[o]=word;t.occupied.set(o);++t.revision;}
    void erase(HexCoord c){auto i=chunks.find(chunkKey(c));if(i==chunks.end())return;auto o=offset(c);i->second.occupied.reset(o);++i->second.revision;if(i->second.occupied.none())chunks.erase(i);}
};
struct TileDrawContext {
    uint16_t word;unsigned userData;HexCoord cell;Port* port;
    std::array<Point,6> corners;unsigned cornerCount;
    SpatialTransform view; // corners already in port coordinates
};
using TileDrawCallback=std::function<void(const TileDrawContext&)>;
class TileGrid {
public:
    enum Alpha {Transparent,Opaque,Mixed};
    GridCells cells;
    TileEncoding encoding;
    HexLayout layout;
    Point cellSize{32,32},origin;
    bool hex=false,callbackOnly=false;
    TileDrawCallback drawCallback,postDrawCallback;
    Image* sheet=nullptr;
    int sourceWidth=0,sourceHeight=0;
    std::vector<Alpha> alpha;
    uint64_t alphaRevision=0;uint8_t alphaOpacity=255;
    bool alphaCurrent() const;
    bool drawing=false;
    uint32_t drawnCells=0,coveredCells=0;
    double callbackPadding=0;
    struct Frame {uint16_t index;double seconds;};
    std::map<unsigned,std::vector<Frame>> animations;
    double elapsed=0;
    mutable double resolvedTime=std::numeric_limits<double>::quiet_NaN();
    mutable std::vector<unsigned> resolvedFrames;
    void setAnimation(unsigned slot,const std::vector<Frame>& frames){requireMutable();if(slot>=(1u<<encoding.indexBits)||frames.size()>4096)throw std::invalid_argument("Invalid tile animation");for(auto f:frames)if(f.index>=(1u<<encoding.indexBits)||!std::isfinite(f.seconds)||f.seconds<=0)throw std::invalid_argument("Invalid tile frame");if(frames.empty())animations.erase(slot);else animations[slot]=frames;resolvedTime=std::numeric_limits<double>::quiet_NaN();}
    unsigned frameIndex(unsigned slot)const{
        if(animations.empty())return slot;
        unsigned count=1u<<encoding.indexBits;
        if(resolvedTime!=elapsed||resolvedFrames.size()!=count){resolvedFrames.resize(count);for(unsigned i=0;i<count;++i)resolvedFrames[i]=i;
            for(auto& [index,frames]:animations){double duration=0;for(auto f:frames)duration+=f.seconds;double t=std::fmod(elapsed,duration);unsigned current=frames.back().index;for(auto f:frames){if(t<f.seconds){current=f.index;break;}t-=f.seconds;}resolvedFrames[index]=current;}resolvedTime=elapsed;
        }return resolvedFrames.at(slot);
    }
    TileGrid(bool hex=false):encoding(hex),hex(hex){}
    ~TileGrid();
    void requireMutable()const{if(drawing)throw std::logic_error("Change tile grid outside draw callbacks");}
    void defineSheet(Image* image,int width,int height,unsigned side);
    void setCell(HexCoord c,uint16_t word){requireMutable();if(!callbackOnly)encoding.validate(word);cells.set(c,word);}
    void eraseCell(HexCoord c){requireMutable();cells.erase(c);}
    Point center(HexCoord c)const{return hex?layout.center(c):Point(origin.x+(double(c.q)+.5)*cellSize.x,origin.y+(double(c.r)+.5)*cellSize.y);}
    HexCoord pick(Point world)const;
    Rect bounds(HexCoord c)const;
#ifndef PDG_NO_GUI
    void draw(SpriteLayer& layer,Port& port,const SpatialTransform& view);
#endif
};
}
#endif
