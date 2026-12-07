#include "pdg_project.h"
#include "pdg/sys/tilegrid.h"
#include "pdg/sys/image.h"
#include "image-impl.h"
#include "pdg/sys/spritelayer.h"
#ifndef PDG_NO_GUI
#include "pdg/sys/port.h"
#include "pdg/sys/camera.h"
#include "image-opengl.h"
#include "graphics-opengl.h"
#include "include-opengl.h"
#endif
namespace pdg {
TileGrid::~TileGrid(){if(sheet)sheet->release();}
void TileGrid::defineSheet(Image* image,int w,int h,unsigned side){
    requireMutable();auto next=encoding;next.setSheetSide(side);
    auto pot=[](int n){return n>0&&(n&(n-1))==0;};
    if(!image||!pot(w)||!pot(h)||int64_t(w)*side!=image->getWidth()||int64_t(h)*side!=image->getHeight())throw std::invalid_argument("Sheet must contain the declared square index grid of power-of-two source tiles");
    if(static_cast<ImageImpl*>(image)->mSuperImage)throw std::invalid_argument("Grid sheets require a whole image rather than a subimage");
    for(auto& [key,chunk]:cells.chunks)for(unsigned i=0;i<1024;++i)if(chunk.occupied[i]&&!callbackOnly)next.validate(chunk.words[i]);
    for(auto& [slot,frames]:animations){if(slot>=(1u<<next.indexBits))throw std::invalid_argument("Sheet encoding cannot represent existing animation");for(auto f:frames)if(f.index>=(1u<<next.indexBits))throw std::invalid_argument("Sheet encoding cannot represent existing frame");}
    image->retainAlpha();std::vector<Alpha> types(side*side);
    for(unsigned i=0;i<side*side;++i){bool zero=true,solid=true;for(int y=0;y<h;++y)for(int x=0;x<w;++x){auto a=image->getAlphaValue((i%side)*w+x,(i/side)*h+y);zero&=a==0;solid&=a==255;}types[i]=zero?Transparent:solid?Opaque:Mixed;}
    image->addRef();if(sheet)sheet->release();sheet=image;sourceWidth=w;sourceHeight=h;encoding=next;alpha=std::move(types);alphaRevision=static_cast<ImageImpl*>(image)->mContentRevision;alphaOpacity=image->getOpacity();sheet->setEdgeClamping(true);
}
bool TileGrid::alphaCurrent()const{
    if(!sheet||static_cast<ImageImpl*>(sheet)->mContentRevision!=alphaRevision||sheet->getOpacity()!=alphaOpacity)return false;
#ifndef PDG_NO_GUI
    if(static_cast<ImageOpenGL*>(sheet)->mOffscreen)return false; // live surfaces cannot prove future coverage
#endif
    const int64_t side=int64_t(1)<<(encoding.indexBits/2);
    return sheet->getWidth()==int64_t(sourceWidth)*side&&sheet->getHeight()==int64_t(sourceHeight)*side;
}
HexCoord TileGrid::pick(Point p)const{
    if(hex)return layout.pick(p);
    double x=std::floor((p.x-origin.x)/cellSize.x),y=std::floor((p.y-origin.y)/cellSize.y);
    if(!std::isfinite(x)||!std::isfinite(y)||x<INT32_MIN||x>INT32_MAX||y<INT32_MIN||y>INT32_MAX)throw std::out_of_range("Grid coordinate overflow");
    return {int32_t(x),int32_t(y)};
}
Rect TileGrid::bounds(HexCoord c)const{
    auto p=center(c);double w=hex?layout.radius*(layout.pointy?std::sqrt(3.):2):cellSize.x,h=hex?layout.radius*(layout.pointy?2:std::sqrt(3.)):cellSize.y;
    return Rect(p.x-w/2,p.y-h/2,p.x+w/2,p.y+h/2);
}
#ifndef PDG_NO_GUI
void TileGrid::draw(SpriteLayer& layer,Port& port,const SpatialTransform& view){
    if(drawing)throw std::logic_error("Recursive tile draw");drawing=true;
    ScopedOffscreenDrawing offscreenDrawing(&port);
    struct Reset{bool& value;~Reset(){value=false;}}reset{drawing};
    drawnCells=coveredCells=0;
    const auto clip=port.getClipRect();if(clip.empty())return;
    Quad visible(clip);auto inverse=view.inverse();for(auto& p:visible.points)p=inverse.transformPoint(p);auto world=visible.getBounds();if(drawCallback||postDrawCallback){world.left-=callbackPadding;world.top-=callbackPadding;world.right+=callbackPadding;world.bottom+=callbackPadding;}
    // Clip fractional coordinates before narrowing: a distant view outside the
    // int32 map domain simply sees no cells, rather than throwing in rendering.
    double q0=INFINITY,r0=INFINITY,q1=-INFINITY,r1=-INFINITY;bool finite=true;
    Quad candidates(world);
    for(auto p:candidates.points){if(!std::isfinite(p.x)||!std::isfinite(p.y)){finite=false;break;}auto f=hex?layout.fractional(p):std::array<double,2>{(double(p.x)-origin.x)/cellSize.x,(double(p.y)-origin.y)/cellSize.y};q0=std::min(q0,f[0]);r0=std::min(r0,f[1]);q1=std::max(q1,f[0]);r1=std::max(r1,f[1]);}
    if(finite&&(q0>double(INT32_MAX)+2||r0>double(INT32_MAX)+2||q1<double(INT32_MIN)-2||r1<double(INT32_MIN)-2))return;
    auto chunkIndex=[](double v){return int32_t(std::clamp(std::floor(v/32),-67108864.,67108863.));};
    HexCoord minChunk=finite?HexCoord{chunkIndex(q0-2),chunkIndex(r0-2)}:HexCoord{-67108864,-67108864};
    HexCoord maxChunk=finite?HexCoord{chunkIndex(q1+2),chunkIndex(r1+2)}:HexCoord{67108863,67108863};
    Port* previousPort=nullptr;
    if(sheet)previousPort=sheet->setPort(&port);
    struct RestoreSheetPort{Image* image;Port* port;~RestoreSheetPort(){if(image)image->setPort(port);}} restoreSheetPort{sheet,previousPort};
    struct Batch {bool open=false;~Batch(){if(open)glEnd();}void finish(){if(open){glEnd();open=false;}}} batch;
    std::array<double,6> cosine{},sine{};for(unsigned i=0;i<(hex?6u:4u);++i){double angle=-i*3.141592653589793/(hex?3:2);cosine[i]=std::cos(angle);sine[i]=std::sin(angle);}
    auto invoke=[&](const TileDrawCallback& callback,const TileDrawContext& context){
        const auto savedClip=port.getClipRect();const bool cameraEnabled=port.getCameraDrawingEnabled();
        struct RestoreCallbackState{Port& port;Rect clip;bool camera;~RestoreCallbackState(){port.setClipRect(clip);port.setCameraDrawingEnabled(camera);}}restore{port,savedClip,cameraEnabled};
        callback(context);
    };
    auto begin=[&](){if(batch.open)return;auto* image=static_cast<ImageOpenGL*>(sheet);static_cast<PortImpl&>(port).setOpenGLModesForDrawing(true,blendMode_Normal,image->usesPremultipliedAlpha());image->bindTexture(GL_NEAREST);float opacity=(layer.getEffectiveCamera()?layer.getEffectiveCamera()->getOpacity():1)*sheet->getOpacity()/255.f;float rgb=image->usesPremultipliedAlpha()?opacity:1;glColor4f(rgb,rgb,rgb,opacity);glBegin(GL_TRIANGLES);batch.open=true;};
    for(auto iterator=cells.chunks.lower_bound({minChunk.q,INT32_MIN});iterator!=cells.chunks.end()&&iterator->first.q<=maxChunk.q;++iterator){auto& key=iterator->first;auto& chunk=iterator->second;
        if(key.q<minChunk.q||key.q>maxChunk.q||key.r<minChunk.r||key.r>maxChunk.r)continue;
        for(unsigned o=0;o<1024;++o){if(!chunk.occupied[o])continue;
            HexCoord c{int32_t(int64_t(key.q)*32+o%32),int32_t(int64_t(key.r)*32+o/32)};
            auto b=bounds(c);if(!std::isfinite(b.left)||!std::isfinite(b.top)||!std::isfinite(b.right)||!std::isfinite(b.bottom)||b.intersection(world).empty())continue;
            const auto word=chunk.words[o];TileDrawContext context{word,!callbackOnly&&postDrawCallback?encoding.user(word):0,c,&port,{},hex?6u:4u,view};
            if(hex)context.corners=layout.corners(c);else{Quad quad(b);for(unsigned i=0;i<4;++i)context.corners[i]=quad.points[i];}
            bool valid=true;for(unsigned i=0;i<context.cornerCount;++i){context.corners[i]=view.transformPoint(context.corners[i]);valid&=std::isfinite(context.corners[i].x)&&std::isfinite(context.corners[i].y);}if(!valid)continue;
            if(callbackOnly){if(drawCallback)invoke(drawCallback,context);continue;}
            auto index=frameIndex(encoding.index(word));
            bool covered=layer.isGridCellCovered(c,b);if(covered)++coveredCells;
            if(sheet&&!covered&&(!alphaCurrent()||alpha[index]!=Transparent)){
                ++drawnCells;begin();
                unsigned side=1u<<(encoding.indexBits/2),rotation=encoding.rotation(word);const double co=cosine[rotation],si=sine[rotation];
                auto uv=[&](Point p){auto local=inverse.transformPoint(p);double x=(local.x-(double(b.left)+b.right)/2)/b.width(),y=(local.y-(double(b.top)+b.bottom)/2)/b.height();
                    if(hex){x*=b.width();y*=b.height();double rx=x*co-y*si,ry=x*si+y*co;x=rx/b.width();y=ry/b.height();}
                    else{double rx=x*co-y*si,ry=x*si+y*co;x=rx;y=ry;}
                    if(word&0x8000)x=-x;if(word&0x4000)y=-y;
                    double px=(index%side)*sourceWidth+.5+(x+.5)*(sourceWidth-1),py=(index/side)*sourceHeight+.5+(y+.5)*(sourceHeight-1);
                    glTexCoord2f(px/sheet->getWidth(),py/sheet->getHeight());glVertex2f(p.x,p.y);
                };
                for(unsigned i=1;i+1<context.cornerCount;++i){uv(context.corners[0]);uv(context.corners[i]);uv(context.corners[i+1]);}
            }
            // Never suppress application callbacks based on inferred coverage.
            if(postDrawCallback){batch.finish();glDisable(GL_TEXTURE_2D);invoke(postDrawCallback,context);}
        }
    }
    batch.finish();glDisable(GL_TEXTURE_2D);
}
#endif
}
