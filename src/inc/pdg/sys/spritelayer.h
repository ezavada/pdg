// -----------------------------------------------
// spritelayer.h
// 
// sprite functionality
//
// Written by Ed Zavada, 2009-2012
// Copyright (c) 2012, Dream Rock Studios, LLC
//
// Permission is hereby granted, free of charge, to any person obtaining a
// copy of this software and associated documentation files (the
// "Software"), to deal in the Software without restriction, including
// without limitation the rights to use, copy, modify, merge, publish,
// distribute, sublicense, and/or sell copies of the Software, and to permit
// persons to whom the Software is furnished to do so, subject to the
// following conditions:
//
// The above copyright notice and this permission notice shall be included
// in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
// OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
// MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
// NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
// DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
// OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
// USE OR OTHER DEALINGS IN THE SOFTWARE.
//
// -----------------------------------------------


#ifndef PDG_SPRITELAYER_H_INCLUDED
#define PDG_SPRITELAYER_H_INCLUDED

#include "pdg_project.h"

#include "pdg/sys/camera.h"
#include "pdg/sys/eventemitter.h"
#include "pdg/sys/serializable.h"
#include "pdg/sys/os.h"

#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
#include "pdg_script_bindings.h"
#endif

#ifdef PDG_USE_CHIPMUNK_PHYSICS
#include "chipmunk/chipmunk_private.h"
#endif

#ifdef PDG_SPRITER_SUPPORT
#include "spriter/pdg_spriter.h"
#include "spriterengine/model/spritermodel.h"
#endif

#include <vector>
#include "pdg/sys/tilegrid.h"
#include <set>

namespace pdg {
class ParticleTrail;
class Troupe;
class CollisionWorld;
class Collider;
class Particle;
class ParticleEmitter;

#ifndef PDG_NO_GUI
class Port;
#endif
class Sprite;
class SpriteLayer;
class SpriteManager;
class Scene;
class LayerGroup;
class TimerManager;

/// @cond INTERNAL
/// @endcond

// flags for SpriteLayer::setSerializationFlags()
enum {
	ser_Positions = 	1 << 0,  // just position, rotation, frame number
	ser_ZOrder =		1 << 1,  // Z-Order of sprites within layer
	ser_Sizes =			1 << 2,  // layer world bounds and sprite sizes
	ser_Animations = 	1 << 3,  // animation settings in effect
	ser_Motion = 		1 << 4,  // motion settings in effect
	ser_Forces = 		1 << 5,  // physics forces in effect
	ser_Physics = 		1 << 6,  // physics settings (mass, friction, etc)
	ser_LayerDraw =		1 << 7,  // explicit camera and parallax settings
	ser_ImageRefs =		1 << 8,  // references to recreate images
	ser_SCMLRefs =		1 << 9,  // references to SCML data
	ser_HelperRefs = 	1 << 10, // references to helper object
	ser_ImageData = 	1 << 11, // send the images
	ser_SCMLData =		1 << 12, // send the SCML data
	ser_HelperObjs = 	1 << 13, // send the helper objects (which must be serializable)
	ser_InitialData =   1 << 14, // send whatever is needed to initialize everything
	ser_Micro =	ser_Positions | ser_ZOrder,
	ser_Update = ser_Micro | ser_Sizes | ser_Animations | ser_Motion | ser_Forces | ser_Physics,
	ser_Full = ser_Update | ser_LayerDraw | ser_ImageRefs | ser_SCMLRefs | ser_HelperRefs | ser_InitialData
};

// -----------------------------------------------------------------------------------
// Sprite Layer
// Used to create and track collections of sprites
// -----------------------------------------------------------------------------------

class SpriteLayer : public EventEmitter, public Serializable<SpriteLayer>
{
friend class Sprite;
    /// @cond INTERNAL
    friend class PhysicsGraphSnapshot;
    /// @endcond
friend class Part;
friend class Particle;
friend class ParticleEmitter;
friend class SpriteManager;
friend class Port;
friend class Scene;
friend class LayerGroup;
    LayerGroup* mLayerGroup=nullptr;
    std::unique_ptr<TileGrid> mGrid;
    SpriteManager* mManager = nullptr;
    ms_time mDetachedClock = 0;
    bool mClockDetached = false;
    ms_time animationMilliseconds() const;
    void rebaseFadeClock(ms_time oldTime, ms_time newTime);
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    std::shared_ptr<cpSpace> mDetachedSpace;
    static void movePhysicsLayers(const std::vector<SpriteLayer*>& layers,cpSpace* destination);
    void movePhysicsTo(cpSpace* space);
#endif
friend class Camera;
    std::vector<Particle*> mParticles, mParticleStep;
    std::vector<ParticleEmitter*> mParticleEmitters;
    uint32 mMaxParticles = 10000;
    std::vector<std::unique_ptr<ParticleTrail>> mParticleTrails;
    void retireParticleTrail(std::unique_ptr<ParticleTrail> trail);

    uint32_t mQueryBits = 1;
    bool mParticlesPrepared = false;
    void advanceParticles(double seconds);
    void finishParticles(double seconds);
    std::unique_ptr<CollisionWorld> mCollisionWorld;
    bool allowsColliderWorld(const void* other) const;
    void prepareColliders(void* space);
    void solveColliders(double seconds);
public:
    // Optional modern grid projection shared by TileLayer and HexLayer.
    void configureTileGrid(double width,double height,unsigned sheetSide=8);
    void configureHexGrid(bool pointy,double radius,unsigned sheetSide=8);
    void setGridIndexShift(unsigned shift);
    void setGridOrigin(const Point& origin);
    void defineGridSheet(Image* image,int sourceWidth,int sourceHeight,unsigned side=8);
    void setGridCell(int32_t q,int32_t r,uint32_t word);
    int getGridCell(int32_t q,int32_t r) const; // -1 means absent; zero is a real cell
    void clearGridCell(int32_t q,int32_t r);
    void clearGrid();
    void setGridAnimation(unsigned slot,const std::vector<TileGrid::Frame>& frames);
    void loadGridChunk(int32_t chunkQ,int32_t chunkR,const uint8_t* bytes,size_t size);
    void loadGridRegion(int32_t q,int32_t r,unsigned width,unsigned height,const std::vector<uint16_t>& words);
    Point gridToWorld(int32_t q,int32_t r) const;
    Point worldToGrid(const Point& world) const;
    void setDrawTileCallback(TileDrawCallback callback);
    void setPostDrawTileCallback(TileDrawCallback callback);
    void setGridCallbackPadding(double worldUnits);
    uint32_t getGridDrawnCount()const{return mGrid?mGrid->drawnCells:0;}
    uint32_t getGridCoveredCount()const{return mGrid?mGrid->coveredCells:0;}
    const TileGrid* getTileGrid() const {return mGrid.get();}
    LayerGroup* getLayerGroup() const {return mLayerGroup;}
    bool isGridCellCovered(HexCoord cell,const Rect& bounds) const;
    /// Runtime scene-query groups; independent of draw order/contact masks; not serialized.
    void setQueryBits(uint32_t bits) { mQueryBits = bits; }
    uint32_t getQueryBits() const { return mQueryBits; }
    /// @cond INTERNAL
    void collectQueryColliders(std::vector<Collider*>& colliders) const;
    /// @endcond
    /** Create a layer-owned particle; null when the particle budget is full. */
    Particle* createParticle();
    void addParticle(Particle* particle);
    void removeParticle(Particle* particle);
    void removeAllParticles();
    uint32 getParticleTrailCount() const;
    uint32 getParticleCount() const { return static_cast<uint32>(mParticles.size()); }
    Particle* getNthParticle(uint32 index) const;
    SpriteLayer& setMaxParticles(uint32 count) { mMaxParticles = count; return *this; }
    uint32 getMaxParticles() const { return mMaxParticles; }
    ParticleEmitter* createParticleEmitter();
    void removeParticleEmitter(ParticleEmitter* emitter);
    void removeAllParticleEmitters();
    
    uint32 getMyClassTag() const override { return CLASSTAG_SPRITE_LAYER; }
    uint32 getSerializedSize(ISerializer*) const override;
    void serialize(ISerializer*) const override;
    void deserialize(IDeserializer*) override;
	void setSerializationFlags(uint32 flags);

	enum {
		addSprites = true,		// add sprites for all entities when initializing from SCML
		dontAddSprites = false,	// don't add sprites when initializing from SCML, just load entity definitions

		// actions for SprintLayerInfo
		action_ErasePort = 40,			// before any layers are drawn, before port is erased, return handled if you erase it yourself
		action_PreDrawLayer = 41,		// before each layer is drawn
		action_PostDrawLayer = 42,		// after each layer is drawn
		action_DrawPortComplete = 43,	// after all layers are drawn, but before any animations are considered

		action_AnimationStart = 44,		// before any animation is run for a particular animation cycle
		action_PreAnimateLayer = 45,	// before animation is run on any of the objects in a particular layer
		action_PostAnimateLayer = 46,	// after animation is run on any of the object in a particular layer
		action_AnimationComplete = 47,	// after animation is run on all the objects in a layer for a particular animation cycle
		
		action_FadeInComplete = 49,		// a fade done with fadeIn has finished
		action_FadeOutComplete = 50		// a fade done with fadeOut has finished
	};

    /** \brief Attach a shared animated view.
     * \param camera Retained camera, or nullptr to inherit the current port camera.
     * Layer visibility, fades, simulation pause, bounds and gravity are independent.
     */
    void setCamera(Camera* camera);
    /// Borrowed explicit camera; nullptr means inherit the port's camera.
    Camera* getCamera() const { return mCamera; }
    /// Borrowed explicit or inherited camera; nullptr means identity view.
    Camera* getEffectiveCamera() const;
    /** \brief Set per-layer parallax for the effective camera.
     * \param movementRatio Finite factor applied to camera location; default 1.
     * \param zoomRatio Finite exponent applied to camera zoom; default 1.
     * Zero ignores that component. Rotation, scale, reflection and pivot still apply.
     */
    void setCameraParallax(float movementRatio = 1, float zoomRatio = 1);
    void setWorldBounds(const Rect& bounds);
    Rect getWorldBounds() const { return mWorldBounds; }
#ifndef PDG_NO_GUI
    SpatialTransform getViewTransform() const;
#endif
	
	// this is the port that the sprites in this layer will render into
    // multiple layers can render into same port creating, drawn in order of creation
  #ifndef PDG_NO_GUI
    Port*           getSpritePort() const;
    virtual void    setSpritePort(Port* port);
  #endif

    // start and stop animating all sprites. 
	// If animations are stopped you won't get any simulation, action or collison events for the entire layer
    virtual void	startAnimations();
    virtual void	stopAnimations();

    // hide and show (make the layer visible or invisible within the port)
	// if the layer is hidden it will not get any mouseover or click events
    virtual void	hide();
    virtual void	show();
	virtual bool	isHidden();
	virtual void	fadeIn(double durationSeconds, EasingFunc easing = linearTween);  // fadeInComplete notification when done
	virtual void	fadeOut(double durationSeconds, EasingFunc easing = linearTween);  // fadeOutComplete notification when done
	
	// arrange layers
	virtual void	moveBehind(SpriteLayer* layer);
	virtual void	moveInFrontOf(SpriteLayer* layer);
	void 			moveToFront();
	void 			moveToBack();
	int				getZOrder();

	// find, add and remove sprites from the layer
	virtual Sprite*	findSprite(long id); 	// find a sprite in the layer by id. Be sure to addRef() the sprite if you hang onto the reference
	virtual Sprite* getNthSprite(int index); 	// get the nth sprite in the layer by z-order, 0 is the one furthest back
	virtual int		getSpriteZOrder(Sprite* sprite); // z-order 0 is furthest back, increment from there
	virtual bool	isSpriteBehind(Sprite* sprite, Sprite* otherSprite); // does otherSprite have higher z-order than sprite?
	virtual bool	hasSprite(Sprite* sprite);  // see if a sprite is in this layer
	virtual void	addSprite(Sprite* newSprite);
	virtual void	addSpriteInFrontOf(Sprite* newSprite, Sprite* targetSprite);
	virtual void	removeSprite(Sprite* oldSprite); // will delete if no longer referenced
	virtual void	removeAllSprites(); // completely empty out the layer

	// turn on or off collisions of objects within this layer
    // individual sprites in the layer still won't collide if their collisions are turned off
	virtual void	enableCollisions();
	virtual void	disableCollisions();

	// collide objects in this layer against items in another layer
	// pass true for deferEvents to have the collision events added to the event queue rather than processed immediately
    virtual void    enableCollisionsWithLayer(SpriteLayer* otherLayer);
    virtual void    disableCollisionsWithLayer(SpriteLayer* otherLayer);

	// create sprites in the layer
    Troupe* createTroupe();
    /// @cond INTERNAL
    friend class Troupe;
    std::vector<Troupe*> mTroupes;
    /// @endcond
	virtual Sprite* createSprite();
	virtual Sprite* cloneSprite(const Sprite* originalSprite);
	
  #ifdef PDG_SPRITER_SUPPORT
	// Spriter file support
	
	// create a sprite from a Spriter file, optionally specifying which entity if there are several
	virtual Sprite* createSpriteFromSpriterFile(const char* inFileName, const char* inEntityName = 0);
	// create a sprite from an entity that was previously loaded
	// this only works for layers created via createSpriteLayerFromSpriterFile
	virtual Sprite* createSpriteFromSpriterEntity(const char* inEntityName);
	
	// Character map management
	void applyCharacterMapToAll(const char* mapName);
	void removeCharacterMapFromAll(const char* mapName);
	
	// Event system (basic, triggers only)
	void enableSpriterEvents(bool enable = true);
  #endif // PDG_SPRITER_SUPPORT

  #ifndef PDG_NO_GUI
    // coordinate conversions through the effective camera
    virtual Point           layerToPort(const Point& p) const;
    virtual Offset          layerToPort(const Offset& p) const;
    virtual Vector          layerToPort(const Vector& p) const;
    virtual RotatedRect     layerToPort(const Rect& r) const;
    virtual RotatedRect     layerToPort(const RotatedRect& r) const;
    virtual Quad            layerToPort(const Quad& q) const;

    virtual Point           portToLayer(const Point& p) const;
    virtual Offset          portToLayer(const Offset& p) const;
    virtual Vector          portToLayer(const Vector& p) const;
    virtual RotatedRect     portToLayer(const Rect& r) const;
    virtual RotatedRect     portToLayer(const RotatedRect& r) const;
    virtual Quad            portToLayer(const Quad& q) const;
  #endif // ! PDG_NO_GUI

    // fetch a sprite layer by id
    static SpriteLayer* getLayer(long id);
    
	long layerId;

  #ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
	SCRIPT_OBJECT_REF mSpriteLayerScriptObj;
  #endif

  #ifdef PDG_USE_CHIPMUNK_PHYSICS
	void		setUseChipmunkPhysics(bool useIt = true);	// do we actually use chipmunk for the sprites in this layer?
	void		setStaticLayer(bool isStatic = true);		// if true, create all sprites for this layer as static (see Chipmunk docs)
    cpSpace*    getSpace();

    // continual force
    void        setGravity(float gravity); // applies to all layers, pulls everything downward

    // continual damping effect of movement. Identical to calling
    // setMoveFriction() and setSpinFriction() on every sprite in every layer
    void        setDamping(float damping); // applies to all layers
  #endif

#ifndef PDG_INTERNAL_LIB
protected:
#endif
    void removeSpriteImpl(Sprite* sprite,bool transferring);
/// @cond CXX

    void validateInitialSnapshot() const;
    void readSerializedState(IDeserializer* deserializer, uint32 flags);
    void adoptInitialSnapshot(SpriteLayer& staged);
    uint32 mountSnapshotSize(ISerializer*) const;
    void serializeMounts(ISerializer*) const;
    void deserializeMounts(IDeserializer*);

	Sprite*	findSpriteByInternalId(uint32 iid) const; 	// find a sprite in the layer by internal id.
    static std::vector<Sprite*> attachmentGroup(Sprite* root);
    void insertSprite(Sprite* sprite, Sprite* after);
    void unlinkSprite(Sprite* sprite);
    void reorderSprite(Sprite* sprite, Sprite* after);
	void quickSwapSprites(Sprite* s1, Sprite* s2);  // swap z-order of two sprites already in layer

  #ifndef PDG_NO_GUI
	SpriteLayer(Port* port);
  #endif
    SpriteLayer();
    virtual ~SpriteLayer();

  #ifndef PDG_NO_GUI
	// layer drawing
	virtual void drawLayer();
  #endif // ! PDG_NO_GUI

	virtual void animateLayer(double msElapsed);

    // do collision between layers

	// sprite action notifications
	// normally these notifications will be enqueued to be handled at the end of the event loop,
	// but you can pass true to sendImmediately to have the notifications directly posted to the event handlers
	void notifyAnimationAction(int action, Sprite* actingSprite, bool sendImmediately = false);

	// sprite collision notifications
	void notifyCollisionAction(int action, Sprite* actingSprite, Vector normal, Vector impulse, float force, float kineticEnergy, 
      #ifdef PDG_USE_CHIPMUNK_PHYSICS
		cpArbiter* arbiter, 
	 #endif // PDG_USE_CHIPMUNK_PHYSICS
	#ifdef PDG_SPRITER_SUPPORT
		const char* collisionName,
		const char* withCollisionName,
		bool isFirstContact,
	#endif // PDG_SPRITER_SUPPORT
		Sprite* targetSprite = 0, bool sendImmediately = false);

  #ifndef PDG_NO_GUI
	void wantMouseOverEvents();
    /// Explicit layer hover gate, disabled by default. Sprites must also opt in.
    void setHoverEnabled(bool enabled = true) { mHoverEnabled = enabled; }
    bool getHoverEnabled() const { return mHoverEnabled; }
	void checkIfMouseOverEventsStillWanted();
	void wantClickEvents();
	void checkIfClickEventsStillWanted();
  #endif // ! PDG_NO_GUI

  #ifndef PDG_NO_GUI
    Port* mPort;

  #endif

	bool mHidden;
	bool mAnimating;
	bool mDoCollisions;
	bool mWantsMouseOver;
    bool mHoverEnabled = false;
	bool mWantsClicks;
	ms_time mDoneFadingInAt = 0;
	ms_time mDoneFadingOutAt = 0;

  #ifdef PDG_USE_CHIPMUNK_PHYSICS
    float mGravity;

	bool mUseChipmunkPhysics;
	bool mIsStaticLayer;
  #endif

  #ifdef PDG_SPRITER_SUPPORT
	std::list<std::pair<std::string, std::shared_ptr<SpriterEngine::SpriterModel>>> mModels;
  #endif

	SpriteLayer* mNextLayer;
	SpriteLayer* mPrevLayer;
	Sprite* mFirstSprite;
	Sprite* mLastSprite;

    std::vector<SpriteLayer*> mCollideLayers;
    
    Camera* mCamera = nullptr;
    Rect mWorldBounds;
    float mCameraMoveRatio = 1, mCameraZoomRatio = 1;
#ifndef PDG_NO_GUI
#endif

	// caching of frequently used expensive calculations
	

	
	uint32 mSerFlags;
	
	uint32 iid;

/// @endcond
};

inline void 
SpriteLayer::moveToFront() { 
    moveInFrontOf(0); 
}

inline void 
SpriteLayer::moveToBack() { 
    moveBehind(0); 
}

#ifndef PDG_NO_GUI
inline Vector
SpriteLayer::layerToPort(const Vector& v) const {
    return layerToPort(Offset(v));
}

inline Vector
SpriteLayer::portToLayer(const Vector& v) const {
    return portToLayer(Offset(v));
}

inline Port*   
SpriteLayer::getSpritePort() const {
    return mPort;
}    
#endif

#ifdef PDG_USE_CHIPMUNK_PHYSICS
inline void
SpriteLayer::setStaticLayer(bool isStatic) {
	DEBUG_ASSERT(mFirstSprite == 0, "SpriteLayer::setStaticLayer() must be called before any sprites are added to this layer");
    mIsStaticLayer = isStatic;
}

inline void
SpriteLayer::setUseChipmunkPhysics(bool useIt) {
	if (useIt != mUseChipmunkPhysics && !mParticles.empty())
        throw std::logic_error("Configure layer physics before adding particles");
	DEBUG_ASSERT(mFirstSprite == 0, "SpriteLayer::setUseChipmunkPhysics() must be called before any sprites are added to this layer");
    mUseChipmunkPhysics = useIt;
}
#endif // PDG_USE_CHIPMUNK_PHYSICS

// create a Sprite Layer object
// will use main port if none given
SpriteLayer* createSpriteLayer();
#ifndef PDG_NO_GUI
SpriteLayer* createSpriteLayer(Port* port = 0);
#endif // !PDG_NO_GUI

// create a sprite layer from a Spriter file
// if addSprites is true, every entity in the SCML file will have a sprite created for it
// and added to the layer.
// will use main port if none given
#ifdef PDG_SPRITER_SUPPORT
  SpriteLayer* createSpriteLayerFromSpriterFile(
	const char* layerSpriterFile, 
	bool addSprites = true
   #ifndef PDG_NO_GUI
    , Port* port = 0
   #endif // !PDG_NO_GUI
  );
#endif // PDG_SPRITER_SUPPORT

// delete a sprite layer (or tile layer), release all sprites in it, and remove it from the sprite manager
void cleanupLayer(SpriteLayer* layer);
	

} // end namespace pdg

#endif // PDG_SPRITELAYER_H_INCLUDED
