#include "pdg/sys/hexgrid.h"
#include "pdg/sys/tilegrid.h"
#include <iostream>
#include <stdexcept>
#include <climits>
using namespace pdg;
#define CHECK(x) do{if(!(x))throw std::runtime_error(#x);}while(0)
int main(){
 for(bool pointy:{false,true})for(int q=-100;q<=100;q+=7)for(int r=-100;r<=100;r+=9){HexCoord c{q,r};HexLayout layout(pointy,23,Point(17,-31));CHECK(layout.pick(layout.center(c))==c);auto corners=layout.corners(c);for(unsigned d=0;d<6;++d){auto a=layout.center(c),b=layout.center(c.neighbor(d));CHECK(std::abs((corners[d].x+corners[(d+1)%6].x)/2-(a.x+b.x)/2)<.001);CHECK(std::abs((corners[d].y+corners[(d+1)%6].y)/2-(a.y+b.y)/2)<.001);}for(bool columns:{false,true})for(bool even:{false,true}){auto o=c.toOffset(columns,even);CHECK(HexCoord::fromOffset(o.q,o.r,columns,even)==c);}for(unsigned d=0;d<6;++d)CHECK(c.neighbor(d).neighbor((d+3)%6)==c);}
 HexCoord c{0,0};CHECK(c.range(3).size()==37);CHECK(c.range(3,true).size()==18);auto line=c.line({4,-7});CHECK(line.size()==8);for(size_t i=1;i<line.size();++i)CHECK(line[i-1].distance(line[i])==1);
 for(bool hex:{false,true})for(unsigned side:{8u,16u,32u,64u}){if(hex&&side==64)continue;TileEncoding e(hex,side);for(unsigned v=0;v<65536;++v){CHECK(e.index(v)<side*side);CHECK(e.user(v)<(1u<<((hex?11:12)-e.indexBits)));CHECK(e.rotation(v)==((v>>(hex?11:12))&(hex?7:3)));}}
 TileEncoding shifted(true,8);shifted.setIndexShift(2);CHECK(shifted.index(0x7ff)==63);CHECK(shifted.user(0x7ff)==31);
 GridCells grid;for(auto coord:{HexCoord{-1,-1},HexCoord{-32,-33},HexCoord{INT32_MIN,INT32_MAX}}){grid.set(coord,0);uint16_t value=7;CHECK(grid.get(coord,value)&&value==0);grid.set(coord,65535);CHECK(grid.get(coord,value)&&value==65535);grid.erase(coord);CHECK(!grid.get(coord,value));}CHECK(grid.chunks.empty());
 bool rejected=false;try{TileEncoding e(true,64);}catch(const std::invalid_argument&){rejected=true;}CHECK(rejected);
 std::cout<<"PASS: C++ hex geometry, offsets, encoding and chunk boundaries\n";
}
