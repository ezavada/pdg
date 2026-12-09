// -----------------------------------------------
// test.cpp
//
// Written by Ed Zavada, 2013
// Copyright (c) 2013, Dream Rock Studios, LLC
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

#include "pdg_project.h"

#include "test.h"
#include "pdg/framework.h"

#include <cstdio>
#include <string>

MyHandler* gMyHandler;

// =========================  initializers =============================
namespace pdg {

bool Initializer::allowHorizontalOrientation() throw() { return true; }
bool Initializer::allowVerticalOrientation() throw() { return true; }
const char* Initializer::getAppName(bool haveMainResourceFile) throw() { return "pdg"; }
const char* Initializer::getMainResourceFileName() throw() {return NULL;}

bool Initializer::installGlobalHandlers() throw() {
    gMyHandler = new MyHandler();
    pdg::EventManager::instance().addHandler(gMyHandler);
    return true;
}

bool Initializer::getGraphicsEnvironmentDimensions(Rect maxWindowDim, Rect maxFullScreenDim,
	long& ioWidth, long& ioHeight, uint8& ioDepth) throw()
{
  ioWidth = 640;
  ioHeight = 480;
  ioDepth = 32;
  return false;
}

} // end namespace pdg


const int  kWindowWidth  = 800;
const int  kWindowHeight =  600;
const bool kFullscreen   = false;

const int  kNumSprites         = 500; 
const int  kMaxSpriteMoveDelta =  300;

const char* gSpriteFilename = "yinyang.png";
const char* gEarthTextureFilename = "earthmap2.jpg";

const bool  gCollisions = true;

pdg::Color gBackgroundColor = PDG_CSS_MAROON_COLOR; 

pdg::Port* gPort;
pdg::SpriteLayer* gSpriteLayer;
pdg::Sprite* gMasterBallSprite;
pdg::Image* gBallImage;
pdg::Image* gEarthTextureImage;

int gCollisionCount = 0;

float gWorldRot = 0.0f;

void do_QuickTest();

void do_QuickTest() {

//    // timeMs: current time offset since start of animation,
//    // beginVal: beginning value at start of animation,
//    // change: complete change in value over entire animation,
//    // durationMs: duration for entire animation
//    // returns new value as of current time offset
//    // typedef float (*EasingFunc)(uint32 timeOffsetMs, float beginVal, float change, uint32 durationMs);
//
////    float linearTween(uint32 ut, float b, float c, uint32 ud);
////    float easeInOutQuad(uint32 ut, float b, float c, uint32 ud);
//
//    // broken (now fixed): easeInOutQuad easeOutCubic easeOutQuart easeOutQuint easeOutCirc easeOutBack
//    
//    pdg::OS::_DOUT("tm   line  io^2   o^3   o^4   o^5    oπ   obk");
//    for (int t = 0; t<=10; t++) {
//        float n0 = pdg::linearTween(t, 0.10, 1.0, 10);
//        float n1 = pdg::easeInOutQuad(t, 0.10, 1.0, 10);
//        float n2 = pdg::easeOutCubic(t, 0.10, 1.0, 10);
//        float n3 = pdg::easeOutQuart(t, 0.10, 1.0, 10);
//        float n4 = pdg::easeOutQuint(t, 0.10, 1.0, 10);
//        float n5 = pdg::easeOutCirc(t, 0.10, 1.0, 10);
//        float n6 = pdg::easeOutBack(t, 0.10, 1.0, 10);
//        pdg::OS::_DOUT("%02d:  %1.2f  %1.2f  %1.2f  %1.2f  %1.2f  %1.2f  %1.2f", t, n0, n1, n2, n3, n4, n5, n6);
//    }
//    pdg::OS::_DOUT("Done with quick tests");
//    exit(0);
}


///--------------------------------------------------------------------------------------
// main
///--------------------------------------------------------------------------------------

bool 
MyHandler::handleEvent(pdg::EventEmitter* inEmitter, long inEventType, void* inEventData) throw() {
    if (inEventType == pdg::eventType_Startup) {
        do_QuickTest();
        do_Init();
        return true;
    }
    if (inEventType == pdg::eventType_SpriteLayer) {
        pdg::SpriteLayerInfo* sli = static_cast<pdg::SpriteLayerInfo*>(inEventData);
        if (sli->action == pdg::SpriteLayer::action_ErasePort) {
            return do_ErasePort();
        };
    }
    if (inEventType == pdg::eventType_NetConnect) {
        pdg::NetConnect* ni = static_cast<pdg::NetConnect*>(inEventData);
        if (ni->id < 0) {
            // this was a listener
        } else {
            
        }
       
    }
    if (inEventType == pdg::eventType_NetDisconnect) {
        pdg::NetDisconnect* ni = static_cast<pdg::NetDisconnect*>(inEventData);
        if (ni->id < 0) {
            // this was a listener
        } else {
            
        }
        
    }
    if (inEventType == pdg::eventType_NetData) {
        pdg::NetData* ni = static_cast<pdg::NetData*>(inEventData);
        if (ni->id < 0) {
            // this was a listener
        } else {
            
        }
        
    }
    if (inEventType == pdg::eventType_NetError) {
        pdg::NetError* ni = static_cast<pdg::NetError*>(inEventData);
        if (ni->id < 0) {
            // this was a listener
        } else {
            
        }
        
    }
    if (inEventType == pdg::eventType_PortDraw) {
        pdg::Offset lightOffset( (gWorldRot / 365.242)*40.0 + M_PI_2, 0 ); // remove *40.0 for correct day/year ratio
        pdg::Offset polarOffset(0, -23.5*M_PI/180.0 );
        pdg::Attributes earthAttrs;
        earthAttrs.texture(gEarthTextureImage).sphereRotation(gWorldRot)
            .polarOffset(polarOffset).lightOffset(lightOffset);
        gPort->drawSphere(gPort->getDrawingArea().centerPoint(), 300.0f, earthAttrs);
        gWorldRot -= (M_PI/180.0f)/4.0; // rotate counterclockwise
    }
    return false; // we didn't handle this
}

void Randomize();
void SetUpSpriteWorld();
pdg::Sprite&  CreateBallSprite();
void AddSprites();
void RunAnimation();
void CleanUp();


void do_Init()
{
    pdg::LogManager& logMgr = pdg::LogManager::instance();
 	logMgr.setLogLevel(10);
// 	logMgr.initialize("simple", logMgr.init_OverwriteExisting);

    Randomize();
    
    SetUpSpriteWorld();
                
    AddSprites();
    
    
//    RunAnimation();
//    CleanUp();
}

///--------------------------------------------------------------------------------------
//  Randomize
///--------------------------------------------------------------------------------------

void  Randomize() {
    pdg::OS::srand( pdg::OS::getMilliseconds() );
}

///--------------------------------------------------------------------------------------
//  SetUpSpriteWorld
///--------------------------------------------------------------------------------------

void  SetUpSpriteWorld() {

    pdg::GraphicsManager& gfx = pdg::GraphicsManager::instance();
#ifndef PDG_NO_NETWORK
    pdg::NetworkManager& net = pdg::NetworkManager::instance();
    
    net.createServerPort(4000);
#endif
        // Create the SpriteWorld
    gfx.setTargetFPS(50.0);

// don't do any of this, pdg_main already created it as a fullscreen window
//    if (kFullscreen) {
//    	console.dump(pdg.gfx.getCurrentScreenMode(0));
//    	pdg.gfx.setScreenMode(0, kWindowWidth, kWindowHeight, 32);
//		gPort = gfx.createFullScreenPort( pdg::Rect(kWindowWidth, kWindowHeight) );
//	} else {
//		gPort = gfx.createWindowPort( pdg::Rect(kWindowWidth, kWindowHeight), "PDG Simple Sprite Test" );
//	}
    gPort = gfx.getMainPort();

        // Create the Sprite Layers
	gSpriteLayer = pdg::createSpriteLayer(gPort);
    gSpriteLayer->setUseChipmunkPhysics();
	gPort->getCamera()->zoomTo(0.25f, 0.010);
    
    	// Set the background color
    gSpriteLayer->addHandler(gMyHandler, pdg::eventType_SpriteLayer);

    std::string spritePath = pdg::OS::getApplicationResourceDirectory();
    spritePath += "/";
    spritePath += gSpriteFilename;
	gBallImage = pdg::Image::createImageFromFile(spritePath.c_str());
    std::string earthPath = pdg::OS::getApplicationResourceDirectory();
    earthPath += "/";
    earthPath += gEarthTextureFilename;
    gEarthTextureImage = pdg::Image::createImageFromFile(earthPath.c_str());
}

bool do_ErasePort() {
    static char s[256];
    pdg::Rect portRect = gPort->getDrawingArea();
//    pdg::Attributes backgroundAttrs;
//    backgroundAttrs.fillColor(gBackgroundColor);
//    gPort->drawRect(portRect, backgroundAttrs);
    std::string fps = "FPS: ";
    std::snprintf(s, sizeof(s), "%i", (int)pdg::GraphicsManager::instance().getFPS());
    fps += s;
    pdg::Attributes fpsAttrs;
    fpsAttrs.textSize(14).fillColor(PDG_BLACK_COLOR);
    pdg::Point where(9, 19);
    gPort->drawText(fps.c_str(), where, fpsAttrs);
    where.x += 2;
    gPort->drawText(fps.c_str(), where, fpsAttrs);
    where.y += 2;
    gPort->drawText(fps.c_str(), where, fpsAttrs);
    where.x -= 2;
    gPort->drawText(fps.c_str(), where, fpsAttrs);
    where.x += 1;
    where.y -= 1;
    fpsAttrs.fillColor(PDG_WHITE_COLOR);
    gPort->drawText(fps.c_str(), where, fpsAttrs);
    return true; // completely handled
}



// a helper object that keeps an animated object within bounds and causes it to 
// bounce if it goes out of bounds

 bool 
 BoundsHelper::animate(pdg::AnimatedBase* whatP, double deltaSeconds) {
     pdg::AnimatedBase& what = *whatP;
     pdg::Rect boundsRect = gPort->getDrawingArea();
	 boundsRect.scale(4.0);
	 pdg::Rect spriteRect = what.getBoundingBox();
     auto* sprite = dynamic_cast<pdg::Sprite*>(whatP);
     const auto motion=what.getMovement();
     pdg::Vector moveVector = sprite && (sprite->physics != pdg::PhysicsBody::NoPhysics) ? sprite->physics.getVelocity() : pdg::Vector(motion.x,motion.y);
	if (boundsRect.right < spriteRect.right && moveVector.x > 0) {
		// reverse direction of horizontal movement
		moveVector.x = -moveVector.x;
		if(sprite && (sprite->physics != pdg::PhysicsBody::NoPhysics)) sprite->physics.setVelocity(moveVector); else what.setMovement(moveVector);
	} else if (boundsRect.left > spriteRect.left && moveVector.x < 0) {
		// reverse direction of horizontal movement
		moveVector.x = -moveVector.x;
		if(sprite && (sprite->physics != pdg::PhysicsBody::NoPhysics)) sprite->physics.setVelocity(moveVector); else what.setMovement(moveVector);
	}
	if (boundsRect.bottom < spriteRect.bottom && moveVector.y > 0) {
		// reverse direction of vertical movement
		moveVector.y = -moveVector.y;
		if(sprite && (sprite->physics != pdg::PhysicsBody::NoPhysics)) sprite->physics.setVelocity(moveVector); else what.setMovement(moveVector);
	} else if (boundsRect.top > spriteRect.top && moveVector.y < 0) {
		// reverse direction of vertical movement
		moveVector.y = -moveVector.y;
		if(sprite && (sprite->physics != pdg::PhysicsBody::NoPhysics)) sprite->physics.setVelocity(moveVector); else what.setMovement(moveVector);
	}
	return true; // keep helping
}

bool 
MyDrawHelper::draw(pdg::Sprite* sprite, pdg::Port* port) {
    pdg::RotatedRect bounds = sprite->getRotatedBounds();
    pdg::RotatedRect r = sprite->getLayer()->layerToPort(bounds);
    pdg::Attributes fillAttrs;
    fillAttrs.fillColor(PDG_BLACK_COLOR);
    port->drawRect(r, fillAttrs);
    
    pdg::Attributes frameAttrs;
    frameAttrs.lineColor(PDG_WHITE_COLOR);
    frameAttrs.lineThickness(1.0f);
    port->drawRect(r, frameAttrs);
    return false; // don't let sprite draw itself (ignored for post draw)
}



bool 
MyCollisionHandler::handleEvent(pdg::EventEmitter* inEmitter, long inEventType, void* inEventData) throw() {
    if (inEventType == pdg::eventType_SpriteCollide) {
        pdg::SpriteCollideInfo* sci = static_cast<pdg::SpriteCollideInfo*>(inEventData);
        gCollisionCount++;
    }
    return true;
}
/*

bool  WallCollideFunc() {
	return true;
}
 
*/

///--------------------------------------------------------------------------------------
//  CreateBallSprite - load the master ball sprite and prepare it for cloning later
///--------------------------------------------------------------------------------------

pdg::Sprite&  CreateBallSprite() {
    pdg::Sprite& ballSprite = *gSpriteLayer->createSprite();
	ballSprite.addFramesImage(gBallImage);
	ballSprite.setSize(gBallImage->width, gBallImage->height);
	float ballRadius = gBallImage->width/2;
	ballSprite.setupCollider().setCircle( ballRadius );

	ballSprite.addHandler(new MyCollisionHandler(), pdg::eventType_SpriteCollide);
// 	ballSprite.onCollideWall(WallCollideFunc);
    ballSprite.collider.setCollisionFilter([](const pdg::Collider&,const pdg::Collider&){return true;});

    static BoundsHelper* sBoundsHelper = new BoundsHelper();
	ballSprite.addAnimationHelper(sBoundsHelper);

	return ballSprite;
}


///--------------------------------------------------------------------------------------
//  AddSprites - clone the master sprite, and add the clones to the SpriteWorld
///--------------------------------------------------------------------------------------

void AddSprites() {
    for (int spriteNum = 0; spriteNum < kNumSprites; spriteNum++) {
        pdg::Sprite& newSprite = CreateBallSprite();
		newSprite.spriteId = spriteNum;
        pdg::Point screenCenter = pdg::Rect(gPort->getDrawingArea()).scale(4.0).centerPoint();

		long max_x = screenCenter.x - gBallImage->width/2;
		long max_y = screenCenter.y - gBallImage->height/2;
        pdg::Point loc( pdg::OS::rand() % max_x * 2, pdg::OS::rand() % max_y * 2);
        newSprite.setLocation(loc);

        if (gCollisions) {
        newSprite.setupFrameCollider();
        } else {
        newSprite.collider.setEnabled(false);
        }

        pdg::Vector v;
        do {	// make sure we get movement in both axis
            v.x = pdg::OS::rand() % (kMaxSpriteMoveDelta*2+1) - kMaxSpriteMoveDelta;
            v.y = pdg::OS::rand() % (kMaxSpriteMoveDelta*2+1) - kMaxSpriteMoveDelta;
			newSprite.setupPhysicsBody().setVelocity(v);
        } while (v.x == 0 || v.y == 0);
    }
    pdg::Sprite& newSprite = CreateBallSprite();
    newSprite.setLocation(gPort->getDrawingArea().centerPoint());
    newSprite.grow(2.0);
    newSprite.setupPhysicsBody(10, 10);
    
    
    MyDrawHelper* myHelper = new MyDrawHelper;

    newSprite.physics.setVelocity(10.0, 10.0);
	if (gCollisions) {
		newSprite.setupFrameCollider(pdg::frameCollider_Bounds);
	} else {
		newSprite.collider.setEnabled(false);
	}
    newSprite.physics.applyAngularImpulse(5000.0);
	newSprite.setDrawHelper(myHelper);

}


///--------------------------------------------------------------------------------------
//  RunAnimation
///--------------------------------------------------------------------------------------

void RunAnimation() { 
}


///--------------------------------------------------------------------------------------
//  CleanUp - This function is not really necessary, since the system will dispose
//  everything automatically when the program quits.
///--------------------------------------------------------------------------------------

void CleanUp() {
}

