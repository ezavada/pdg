#ifndef PDG_LAYERGROUP_H_INCLUDED
#define PDG_LAYERGROUP_H_INCLUDED
#include "pdg/sys/refcounted.h"
#include "pdg/sys/spritelayer.h"
namespace pdg {
class Scene;
/** Ordered, non-nested terrain composition boundary. Scene owns simulation. */
class LayerGroup : public RefCountedObj {
    friend class Scene;
    Scene* mScene=nullptr;
    std::vector<SpriteLayer*> mLayers;
    bool mHidden=false,mInputEnabled=true,mCoverageEnabled=true;
    Camera* mCamera=nullptr;
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    std::shared_ptr<cpSpace> mDetachedSpace;
#endif
public:
    LayerGroup(){
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
        INIT_SCRIPT_OBJECT(mLayerGroupScriptObj);
#endif
    }
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    SCRIPT_OBJECT_REF mLayerGroupScriptObj;
#endif
    ~LayerGroup() override;
    void addLayer(SpriteLayer* layer);
    void moveLayer(SpriteLayer* layer,unsigned index);
    void removeLayer(SpriteLayer* layer);
    void disposeLayer(SpriteLayer* layer);
    void dispose();
    int getLayerCount()const{return int(mLayers.size());}
    SpriteLayer* getLayer(int i)const{return i<0||i>=getLayerCount()?nullptr:mLayers[i];}
    Scene* getScene()const{return mScene;}
    void setCamera(Camera* camera);
    Camera* getCamera()const{return mCamera;}
    void setCoverageEnabled(bool enabled){mCoverageEnabled=enabled;}
    bool isCoverageEnabled()const{return mCoverageEnabled;}
    void setInputEnabled(bool enabled){mInputEnabled=enabled;}
    bool isInputEnabled()const{return mInputEnabled;}
    void hide(){mHidden=true;}
    void show(){mHidden=false;}
    bool isHidden()const{return mHidden;}
    void forgetLayer(SpriteLayer* layer);
    bool covers(const SpriteLayer* below,HexCoord cell,const Rect& bounds)const;
};
}
#endif
