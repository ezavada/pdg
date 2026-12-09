#include "pdg_project.h"
#include "pdg/sys/layergroup.h"
#include "pdg/sys/scene.h"
#include "pdg/sys/hexlayer.h"
#include "spritemanager.h"
#include <algorithm>
#include "pdg/sys/camera.h"
#include "pdg/sys/image.h"
#include "pdg/sys/events.h"
#include "pdg/sys/eventmanager.h"
namespace pdg {
void SpriteLayer::configureTileGrid(double w,double h,unsigned side){
    if(mGrid)mGrid->requireMutable();if(!std::isfinite(w)||!std::isfinite(h)||PDG_BASE_COORD_TYPE(w)<=0||PDG_BASE_COORD_TYPE(h)<=0||!std::isfinite(PDG_BASE_COORD_TYPE(w))||!std::isfinite(PDG_BASE_COORD_TYPE(h)))throw std::invalid_argument("Invalid tile size");
    auto next=std::make_unique<TileGrid>();next->encoding.setSheetSide(side);next->cellSize=Point(w,h);mGrid=std::move(next);
}
void SpriteLayer::configureHexGrid(bool pointy,double radius,unsigned side){
    if(mGrid)mGrid->requireMutable();auto next=std::make_unique<TileGrid>(true);next->layout=HexLayout(pointy,radius);next->encoding.setSheetSide(side);mGrid=std::move(next);
}
void SpriteLayer::setGridIndexShift(unsigned shift){if(!mGrid)throw std::logic_error("Configure grid first");mGrid->requireMutable();mGrid->encoding.setIndexShift(shift);}
void SpriteLayer::setGridOrigin(const Point& p){if(!mGrid)throw std::logic_error("Configure grid first");mGrid->requireMutable();if(!std::isfinite(p.x)||!std::isfinite(p.y))throw std::invalid_argument("Invalid grid origin");mGrid->origin=p;mGrid->layout.origin=p;}
void SpriteLayer::defineGridSheet(Image* image,int w,int h,unsigned side){if(!mGrid)throw std::logic_error("Configure grid first");mGrid->defineSheet(image,w,h,side);}
void SpriteLayer::setGridCell(int32_t q,int32_t r,uint32_t word){if(!mGrid)throw std::logic_error("Configure grid first");if(word>65535)throw std::out_of_range("Cell must be unsigned 16-bit");mGrid->setCell({q,r},uint16_t(word));}
int SpriteLayer::getGridCell(int32_t q,int32_t r)const{if(!mGrid)throw std::logic_error("Configure grid first");uint16_t word;return mGrid->cells.get({q,r},word)?int(word):-1;}
void SpriteLayer::clearGridCell(int32_t q,int32_t r){if(!mGrid)throw std::logic_error("Configure grid first");mGrid->eraseCell({q,r});}
void SpriteLayer::setGridAnimation(unsigned slot,const std::vector<TileGrid::Frame>& frames){if(!mGrid)throw std::logic_error("Configure grid first");mGrid->setAnimation(slot,frames);}
void SpriteLayer::clearGrid(){if(!mGrid)throw std::logic_error("Configure grid first");mGrid->requireMutable();mGrid->cells.chunks.clear();}
void SpriteLayer::loadGridChunk(int32_t q,int32_t r,const uint8_t* data,size_t size){
    if(!mGrid)throw std::logic_error("Configure grid first");mGrid->requireMutable();
    if(!data||size!=2176||q<-67108864||q>67108863||r<-67108864||r>67108863)throw std::invalid_argument("Invalid raw grid chunk");
    GridCells::Chunk next;for(unsigned i=0;i<1024;++i){next.occupied[i]=(data[i/8]>>(i%8))&1;next.words[i]=uint16_t(data[128+i*2])|(uint16_t(data[129+i*2])<<8);if(next.occupied[i]&&!mGrid->callbackOnly)mGrid->encoding.validate(next.words[i]);}
    HexCoord key{q,r};auto old=mGrid->cells.chunks.find(key);next.revision=old==mGrid->cells.chunks.end()?1:old->second.revision+1;
    if(next.occupied.none())mGrid->cells.chunks.erase(key);else mGrid->cells.chunks[key]=std::move(next);
}
void SpriteLayer::loadGridRegion(int32_t q,int32_t r,unsigned w,unsigned h,const std::vector<uint16_t>& words){
    if(!mGrid)throw std::logic_error("Configure grid first");mGrid->requireMutable();
    if(!w||!h||uint64_t(w)*h>1048576||uint64_t(w)*h!=words.size())throw std::invalid_argument("Invalid grid region size");
    HexCoord::checked(int64_t(q)+w-1);HexCoord::checked(int64_t(r)+h-1);
    for(auto word:words)if(!mGrid->callbackOnly)mGrid->encoding.validate(word);
    for(unsigned y=0;y<h;++y)for(unsigned x=0;x<w;++x)mGrid->cells.set({int32_t(int64_t(q)+x),int32_t(int64_t(r)+y)},words[y*w+x]);
}
Point SpriteLayer::gridToWorld(int32_t q,int32_t r)const{if(!mGrid)throw std::logic_error("Configure grid first");return mGrid->center({q,r});}
Point SpriteLayer::worldToGrid(const Point& world)const{if(!mGrid)throw std::logic_error("Configure grid first");auto c=mGrid->pick(world);return Point(c.q,c.r);}
void SpriteLayer::setDrawTileCallback(TileDrawCallback cb){if(!mGrid)throw std::logic_error("Configure grid first");mGrid->requireMutable();if(!cb){for(auto& [k,t]:mGrid->cells.chunks)for(unsigned i=0;i<1024;++i)if(t.occupied[i])mGrid->encoding.validate(t.words[i]);}mGrid->drawCallback=std::move(cb);mGrid->callbackOnly=bool(mGrid->drawCallback);}
void SpriteLayer::setGridCallbackPadding(double padding){if(!mGrid)throw std::logic_error("Configure grid first");mGrid->requireMutable();if(!std::isfinite(padding)||padding<0)throw std::invalid_argument("Callback padding must be finite and nonnegative");mGrid->callbackPadding=padding;}
void SpriteLayer::setPostDrawTileCallback(TileDrawCallback cb){if(!mGrid)throw std::logic_error("Configure grid first");mGrid->requireMutable();mGrid->postDrawCallback=std::move(cb);}
bool SpriteLayer::isGridCellCovered(HexCoord cell,const Rect& bounds)const{return mLayerGroup&&mLayerGroup->covers(this,cell,bounds);}
HexLayer* createHexLayer(){auto* l=new HexLayer();SpriteManager::instance().addLayer(l);return l;}
#ifndef PDG_NO_GUI
HexLayer* createHexLayer(Port* p){auto* l=new HexLayer(p);SpriteManager::instance().addLayer(l);return l;}
#endif
LayerGroup::~LayerGroup(){dispose();setCamera(nullptr);}
void LayerGroup::setCamera(Camera* camera){if(camera==mCamera)return;Scene::claimCamera(camera,mScene);if(camera)camera->attach();auto* old=mCamera;mCamera=camera;if(old){Scene::releaseCamera(old,mScene);old->detach();}}
void LayerGroup::forgetLayer(SpriteLayer* l){std::erase(mLayers,l);if(mScene)mScene->forgetLayerEntry(l);}
void LayerGroup::addLayer(SpriteLayer* l){
    if(!l)throw std::invalid_argument("Expected layer");if(l->mLayerGroup==this)return;if(l->mLayerGroup){if(!mScene||l->mLayerGroup->mScene!=mScene)throw std::logic_error("Remove layer from its group first");if(mScene->mAdvancing||mScene->mQuerying||mScene->mManager->mLayerUpdateDepth)throw std::logic_error("Reparent outside traversal");auto* old=l->mLayerGroup;old->forgetLayer(l);l->mLayerGroup=nullptr;}
    if(mScene&&(mScene->mAdvancing||mScene->mQuerying||mScene->mManager->mLayerUpdateDepth))throw std::logic_error("Change group membership outside traversal");
    if(!mScene&&l->mManager&&l->mManager->mScene)throw std::logic_error("Remove layer from scene before adding to detached group");
    if(mScene){mScene->addLayer(l);mScene->forgetLayerEntry(l);}
    else {
        if(l->mManager&&l->mManager->mLayerUpdateDepth)throw std::logic_error("Change group membership outside traversal");
#ifdef PDG_USE_CHIPMUNK_PHYSICS
        auto storage=mDetachedSpace?mDetachedSpace:std::shared_ptr<cpSpace>(cpSpaceNew(),cpSpaceFree);auto children=mLayers;children.push_back(l);
        SpriteLayer::movePhysicsLayers(children,storage.get());mDetachedSpace=storage;for(auto* child:children)child->mDetachedSpace=storage;
#endif
        if(l->mManager)l->mManager->removeLayer(l);
    }
    mLayers.push_back(l);l->mLayerGroup=this;if(mScene)mScene->rebuildLayerOrder();
}
void LayerGroup::moveLayer(SpriteLayer* l,unsigned index){if(!l||l->mLayerGroup!=this||index>=mLayers.size())throw std::invalid_argument("Invalid group child order");if(mScene&&(mScene->mAdvancing||mScene->mQuerying||mScene->mManager->mLayerUpdateDepth))throw std::logic_error("Reorder outside traversal");auto found=std::find(mLayers.begin(),mLayers.end(),l);mLayers.erase(found);mLayers.insert(mLayers.begin()+index,l);if(mScene)mScene->rebuildLayerOrder();}
void LayerGroup::removeLayer(SpriteLayer* l){
    if(!l||l->mLayerGroup!=this)throw std::invalid_argument("Layer is not in group");
    l->mLayerGroup=nullptr;try{if(mScene)mScene->removeLayer(l);
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    else {auto storage=std::shared_ptr<cpSpace>(cpSpaceNew(),cpSpaceFree);l->movePhysicsTo(storage.get());l->mDetachedSpace=storage;}
#endif
    }catch(...){l->mLayerGroup=this;throw;}forgetLayer(l);
}
void LayerGroup::disposeLayer(SpriteLayer* l){if(!l||l->mLayerGroup!=this)throw std::invalid_argument("Layer is not in group");l->mLayerGroup=nullptr;forgetLayer(l);SpriteManager::cleanupLayer(l);}
void LayerGroup::dispose(){if(mScene&&(mScene->mAdvancing||mScene->mQuerying||mScene->mManager->mLayerUpdateDepth))throw std::logic_error("Dispose groups outside traversal");while(!mLayers.empty())disposeLayer(mLayers.back());}
bool LayerGroup::covers(const SpriteLayer* below,HexCoord cell,const Rect& area)const{
#ifndef PDG_NO_GUI
    if(mHidden||!mCoverageEnabled)return false;
    // Unknown hooks/callbacks are barriers. Hex coverage uses matching polygons,
    // never an opaque rectangular bounding box.
    auto i=std::find(mLayers.begin(),mLayers.end(),below);if(i==mLayers.end())return false;
    auto* base=below->getTileGrid();if(!base||base->postDrawCallback||base->drawCallback)return false;
    if(EventManager::instance().hasHandlers(eventType_SpriteLayer)||(mScene&&mScene->hasHandlers(eventType_SpriteLayer)))return false;
    for(auto* l:mLayers)if(l->hasHandlers(eventType_SpriteLayer))return false;
    auto t=below->getViewTransform();
    for(++i;i!=mLayers.end();++i){auto* l=*i;auto* g=l->getTileGrid();if(const_cast<SpriteLayer*>(l)->isHidden())continue;
        if(!g||g->callbackOnly||g->postDrawCallback||!g->sheet)return false;
        if(g->sheet->getOpacity()!=255||!g->alphaCurrent())continue;
        if(l->getSpritePort()!=below->getSpritePort())continue;
        if(l->getEffectiveCamera()!=below->getEffectiveCamera())continue;
        auto v=l->getViewTransform();if(v.a!=t.a||v.b!=t.b||v.c!=t.c||v.d!=t.d||v.tx!=t.tx||v.ty!=t.ty)continue;
        if(auto* camera=l->getEffectiveCamera();camera&&(camera->isHidden()||camera->getOpacity()!=1))continue;
        if(base->hex||g->hex){
            // Identical hex footprints prove coverage without treating their
            // rectangular bounds as opaque. Mixed layouts/resolutions draw normally.
            if(!base->hex||!g->hex||base->layout.pointy!=g->layout.pointy||base->layout.radius!=g->layout.radius)continue;
            HexCoord top;try{top=g->pick(base->center(cell));}catch(const std::out_of_range&){continue;}
            if(base->layout.corners(cell)!=g->layout.corners(top))continue;
            uint16_t word;if(g->cells.get(top,word)&&g->alpha[g->frameIndex(g->encoding.index(word))]==TileGrid::Opaque)return true;
            continue;
        }
        HexCoord first,last;try{first=g->pick(Point(area.left,area.top));last=g->pick(Point(area.right-g->cellSize.x*.5,area.bottom-g->cellSize.y*.5));}catch(const std::out_of_range&){continue;}
        if(g->bounds(first).left!=area.left||g->bounds(first).top!=area.top||g->bounds(last).right!=area.right||g->bounds(last).bottom!=area.bottom)continue;
        int64_t width=int64_t(last.q)-first.q+1,height=int64_t(last.r)-first.r+1;if(width<=0||height<=0||width>4096||height>4096||width*height>4096)continue;
        bool opaque=true;for(int64_t r=first.r;opaque&&r<=last.r;++r)for(int64_t q=first.q;opaque&&q<=last.q;++q){uint16_t word;if(!g->cells.get({int32_t(q),int32_t(r)},word)||g->alpha[g->frameIndex(g->encoding.index(word))]!=TileGrid::Opaque)opaque=false;}
        if(opaque)return true;
    }
#endif
    return false;
}
}
