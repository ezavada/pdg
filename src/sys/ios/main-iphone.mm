#include "pdg/sys/inputmanager.h"
// -----------------------------------------------
// main-iphone.m
// 
// iPhone implementation of main application entry point
//
// Written by Ed Zavada, 2010-2012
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


#include "pdg_project.h"
#include <bit>
#include <cstdint>

#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>

#define PDG_DECORATE_GLOBAL_TYPES
#include "pdg/sys/platform.h"
#import "pdg/sys/events.h"
#include "pdg/sys/graphicsmanager.h"

#import "pdg-main.h"
#include "pdg-lib.h"

#import <OpenGLES/ES1/gl.h>
#import "EAGLView.h"
#import "ES1Renderer.h"
#import "PdgAppDelegate.h"
#include "internals.h"

#define kAccelerometerUpdateFrequency    60.0


namespace {
struct IOSWindow {
    EAGLContext* context;
    long width, height;
};
PDGOpenGLView* screenView() {
    return [(PDGAppDelegate*)[UIApplication sharedApplication].delegate glView];
}
CGRect screenBounds() {
    PDGOpenGLView* view = screenView();
    return view ? view.bounds : [UIScreen mainScreen].bounds;
}
}

int main(int argc, char *argv[])
{
    pdg_LibSaveArgs(argc, (const char**)argv);
	int result = 0;
	bool noExit = pdg::main_getNoExitFromArgs(argc, (const char**) argv);
	do {
		if (result == 0) {
			result = UIApplicationMain(argc, argv, nil, NSStringFromClass([PDGAppDelegate class]));
			if (noExit && result == 0) {
				result = pdg::main_cleanup(&noExit); // cleanup without exit
			}
		}
	} while(noExit);
    pdg::main_cleanup(&noExit); // cleanup for complete shutdown and exit
	return result;
}


namespace pdg {
    

//CGContextRef graphics_getCurrentCGContextRef() {
//	CGContextRef theContextRef = UIGraphicsGetCurrentContext();
//	return theContextRef;
//}
//
void platform_setHardwareCursorVisible(bool inVisible) {
}

void platform_setHardwareBusyCursor() {
}

void platform_setHardwareNormalCursor() {
}

void platform_startDrawing(void* windRef) {
    [EAGLContext setCurrentContext:windRef ? static_cast<IOSWindow*>(windRef)->context : gCurrContext];
}

void platform_finishDrawing(void* windRef) {
    [gCurrContext presentRenderbuffer:GL_RENDERBUFFER_OES];
}

void platform_presentCanvas(void* windRef, unsigned texture, long width, long height) {
    platform_startDrawing(windRef);
    [screenView() presentCanvasTexture:texture width:width height:height];
}

void platform_getScreenSize(long* outWidth, long* outHeight, int screenNum) {
    CGRect rect = screenBounds();
    *outWidth = rect.size.width;
    *outHeight = rect.size.height;
}

void platform_getScreenBounds(long* outX, long* outY, long* outWidth, long* outHeight, int screenNum) {
    *outX = *outY = 0;
    platform_getScreenSize(outWidth, outHeight, screenNum);
}

// iOS windows are logical canvases. Display modes do not constrain their size.
Rect graphics_getScreenRectForPortSize(long width, long height, int, bool) {
    return width > 0 && height > 0 ? Rect(width, height) : Rect();
}

void platform_getMaxWindowSize(long* outWidth, long* outHeight, int screenNum) {
	platform_getScreenSize(outWidth, outHeight, screenNum); // no difference between windowed and full screen on iPhone/iPad
}

int platform_getNumScreens(void) {
    // right now we are ignoring TV out screen
    return 1;
}

int platform_getCurrentScreenDepth(int screenNum) {
    if (screenNum == 0 || screenNum == pdg::screenNum_PrimaryScreen) {
        return 32;
    } else {
        return 0;
    }
}

void platform_switchScreenResolution(int screenNum, long width, long height, int bpp) {
    // meaningless on iPhone/iPad (except perhaps on TV out screen)
}

void* platform_createOffscreenContext() {
    EAGLContext* context = gCurrContext ? [gCurrContext retain]
        : [[EAGLContext alloc] initWithAPI:kEAGLRenderingAPIOpenGLES1];
    [EAGLContext setCurrentContext:context];
    return new IOSWindow{context, 1, 1};
}

void* platform_createWindow(long width, long height, long x, long y, int bpp, const char* title) {
    if (!gCurrContext || width <= 0 || height <= 0) return nullptr;
    [EAGLContext setCurrentContext:gCurrContext];
    return new IOSWindow{[gCurrContext retain], width, height};
}

void* platform_createFullscreenWindow(long width, long height, int bpp, int screenNum) {
    return platform_createWindow(width, height, 0, 0, bpp, "");
}

bool platform_isWindowFocused(void* windRef) {
    return [[UIApplication sharedApplication] applicationState] == UIApplicationStateActive;
}

bool platform_requestWindowFocus(void*) {
    // iOS controls application activation; an app cannot foreground itself.
    return false;
}

bool platform_isFullScreen(void* windRef) {
	// always full screen
	return true;
}

void platform_destroyWindow(void* windRef) {
    if (windRef) {
        auto* window = static_cast<IOSWindow*>(windRef);
        EAGLContext* context = window->context;
        if (context != gCurrContext && [EAGLContext currentContext] == context)
            [EAGLContext setCurrentContext:nil];
        [context release];
        delete window;
    }
}

void platform_resizeWindow(void* windRef, long width, long height, bool fullscreen) {
    if (auto* window = static_cast<IOSWindow*>(windRef); window && width > 0 && height > 0) {
        window->width = width;
        window->height = height;
    }
}

void platform_captureScreen(int screenNum) {
	// Hide status bar to capture full screen
	[[UIApplication sharedApplication] setStatusBarHidden:YES withAnimation:UIStatusBarAnimationNone];
}

void platform_releaseScreen(int screenNum) {
	// Show status bar when releasing screen
	[[UIApplication sharedApplication] setStatusBarHidden:NO withAnimation:UIStatusBarAnimationNone];
}

int platform_closestScreenTo(long width, long height, int bpp) {
	// there is only one screen, it is always the closest
	return 0;
}

int platform_getPrimaryScreen() {
	// there is only one screen, it is always the primary
	return 0;
}

int platform_getWindowScreen(void* windRef) {
	// there is only one screen, the window must be in it
	return 0;
}

void platform_getWindowContentSize(void* windRef, long* outWidth, long* outHeight) {
    const auto* window = static_cast<IOSWindow*>(windRef);
    *outWidth = window ? window->width : 0;
    *outHeight = window ? window->height : 0;
}

void platform_getWindowDrawableSize(void*, long* outWidth, long* outHeight) {
    CGSize size = [screenView() drawableSize];
    *outWidth = size.width;
    *outHeight = size.height;
}

bool platform_closestScreenMode(int screenNum, long* ioWidth, long* ioHeight, int* ioBpp) {
    *ioBpp = 32;
    return *ioWidth > 0 && *ioHeight > 0;
}

void platform_getWindowPosition(void* windRef, long* outXPos, long* outYPos) {
	*outXPos = 0;
	*outYPos = 0;
}

int platform_getNumSupportedScreenModes(int screenNum) {
	return 2;  // portrait and landscape
}

void platform_getNthSupportedScreenMode(int screenNum, int n, long* outWidth, long* outHeight, int* outBpp) {
	CGRect rect = screenBounds();
    if (n == 1) {
		// landscape, swap height and width
        *outWidth = fmax(rect.size.width, rect.size.height);
        *outHeight = fmin(rect.size.width, rect.size.height);
	} else {
        *outWidth = fmin(rect.size.width, rect.size.height);
        *outHeight = fmax(rect.size.width, rect.size.height);
	}
	*outBpp = 32;
}

void platform_setWindowPosition(void* windRef, long xPos, long yPos) {
	// always fullscreen
}


// ---------------------------------

void platform_initImageData(unsigned char* imageData, long imageDataLen, unsigned char** outDataPtr, long* outWidth, long* outHeight, long* outBufferWidth, long* outBufferHeight, long* outBufferPitch, int* outFormat) {

	UIImage* image = 0;
	void* tmpImageData = 0;
	*outWidth = 0;
	*outHeight = 0;
	*outBufferWidth = 0;
	*outBufferHeight = 0;
	*outBufferPitch = 0; 
	*outDataPtr = 0;
	*outFormat = GL_RGB;
	
	@try {
		
		NSData *data = [NSData dataWithBytesNoCopy:imageData length:imageDataLen];
		image = [[UIImage alloc] initWithData:data];
		CGColorSpaceRef colorSpace = CGColorSpaceCreateDeviceRGB();

		size_t width   = CGImageGetWidth(image.CGImage);
		size_t height  = CGImageGetHeight(image.CGImage);
		size_t pitch   = CGImageGetBytesPerRow(image.CGImage);
		int bpp        = (int)CGImageGetBitsPerPixel(image.CGImage);
		
        const auto bufferWidth = static_cast<std::int64_t>(width);
        const auto bufferHeight = static_cast<std::int64_t>(height);
        if (bufferWidth < 0 || bufferHeight < 0 || bufferWidth > (1LL << 30) || bufferHeight > (1LL << 30)) {
            CGColorSpaceRelease(colorSpace);
            [image release];
            return;
        }

		// see if we have an alpha channel
//		CGImageAlphaInfo alphaInfo = CGImageGetAlphaInfo(image.CGImage);
		bool hasAlpha = true; //((alphaInfo != kCGImageAlphaNone) && (alphaInfo != kCGImageAlphaNoneSkipLast) && (alphaInfo != kCGImageAlphaNoneSkipFirst));

		// now draw the image once into a a CGContext
		// recalc the pitch and for the intermediate bitmap buffer
		int numComponents = hasAlpha ? 4 : 3;
		pitch = ((width * 4 * numComponents) + 3) / 4;
		bpp = numComponents * 8;
		tmpImageData = malloc( height * pitch);
		CGContextRef context = CGBitmapContextCreate( tmpImageData, width, height, 8, pitch, colorSpace, 
					hasAlpha ? (kCGImageAlphaPremultipliedLast | kCGBitmapByteOrder32Big) : (kCGImageAlphaNone | kCGBitmapByteOrder32Big) );
		CGColorSpaceRelease( colorSpace );
		CGContextClearRect( context, CGRectMake( 0, 0, width, height ) );
		CGContextTranslateCTM( context, 0, height - height );
		CGContextDrawImage( context, CGRectMake( 0, 0, width, height ), image.CGImage );
	

		size_t glBufferWidth = std::bit_ceil(static_cast<unsigned>(bufferWidth));
		size_t glBufferHeight = std::bit_ceil(static_cast<unsigned>(bufferHeight));
		size_t glBufferPitch = ((glBufferWidth * bpp/2) + 3) / 4;
		
		*outDataPtr = (unsigned char*) malloc(glBufferPitch * glBufferHeight);
		// copy the image bitmap data line by line into the new malloc'd buffer
		unsigned char* dst = *outDataPtr;
		unsigned char* src = (unsigned char*) tmpImageData;
		for (int i = 0; i<height; i++) {
			memcpy(dst, src, pitch);
			memset(dst + pitch, 0, glBufferPitch - pitch); // clear the remaining part of the buffer
			dst += glBufferPitch;
			src += pitch;
		}
//		memcpy(dst, src, glBufferPitch * glBufferHeight);

		*outWidth = width;
		*outHeight = height;
		*outBufferWidth = glBufferWidth;
		*outBufferHeight = glBufferHeight;
		*outBufferPitch = glBufferPitch; 
		
		if (hasAlpha)  {
			*outFormat = GL_RGBA;
		}
	}
	@catch (NSException *exception) {
		if (outDataPtr) {
			free(*outDataPtr);
			outDataPtr = 0;
		}
	}
	if (tmpImageData) {
		free(tmpImageData);
		tmpImageData = 0;
	}
	if (image) {
		[image retain];
//		[image release];
//		image = 0;
	}
}
    
void platform_getDeviceOrientation(float* outRoll, float* outPitch, float* outYaw, bool absolute) {
    *outPitch = 0.0f;
    *outRoll = 0.0f;
    *outYaw = 0.0f;
}


} // end namespace pdg

// ===================================

@implementation PDGOpenGLView
- (void)inputDidResignActive:(NSNotification*)notification {
    pdg::InputManager::getSingletonInstance()->cancel("suspended");
    pdg::main_cancelPointerInput();
}


- (void)touchesBegan:(NSSet *)touches withEvent:(UIEvent *)event {
	int btnIndex = 0;
	// check against all touches so that we can keep consistent "button" numbers
	// the first finger down represents button 0 (left click), the second button 1 (right click), etc..
    for (UITouch *touch in [event allTouches]) {
        if (touch.phase == UITouchPhaseBegan) {
			CGPoint location = [self canvasPoint:[touch locationInView:self]];
            pdg::main_handleMouse(pdg::mouseEventType_MouseDown, location.x, location.y, btnIndex, 0, 0, 0, 0, reinterpret_cast<uintptr_t>(touch), true);
        }
		btnIndex++;
    }
}

- (void)touchesMoved:(NSSet *)touches withEvent:(UIEvent *)event {
	int btnIndex = 0;
    for (UITouch *touch in [event allTouches]) {
        if (touch.phase == UITouchPhaseMoved) {
			CGPoint location = [self canvasPoint:[touch locationInView:self]];
            pdg::main_handleMouse(pdg::mouseEventType_MouseMoved, location.x, location.y, btnIndex, 0, 0, 0, 0, reinterpret_cast<uintptr_t>(touch), true);
		}
		btnIndex++;
    }
}

- (void)touchesEnded:(NSSet *)touches withEvent:(UIEvent *)event {
	int btnIndex = 0;
    for (UITouch *touch in [event allTouches]) {
        if (touch.phase == UITouchPhaseEnded) {
			CGPoint location = [self canvasPoint:[touch locationInView:self]];
            pdg::main_handleMouse(pdg::mouseEventType_MouseUp, location.x, location.y, btnIndex, 0, 0, 0, 0, reinterpret_cast<uintptr_t>(touch), true);
		}
		btnIndex++;
    }
}

- (void)touchesCancelled:(NSSet *)touches withEvent:(UIEvent *)event {
	int btnIndex = 0;
    for (UITouch *touch in [event allTouches]) {
        if (touch.phase == UITouchPhaseCancelled) {
			// when cancelled, we generate a mouseup that is off the screen, so it should be outside any 
			// controls or active items we have
			pdg::main_handleMouse(pdg::mouseEventType_MouseUp, -1, -1, btnIndex, 0, 0, 0, 0, reinterpret_cast<uintptr_t>(touch), true, true);
		}
		btnIndex++;
    }
}

- (void)motionBegan:(UIEventSubtype)motion withEvent:(UIEvent *)event
{
}

- (void)motionEnded:(UIEventSubtype)motion withEvent:(UIEvent *)event
{
}

- (void)motionCancelled:(UIEventSubtype)motion withEvent:(UIEvent *)event
{
	// do something when motion ends. Currently this is only a shake gesture
}

- (void)accelerometer:(UIAccelerometer *)accelerometer didAccelerate:(UIAcceleration *)acceleration
{
	// do something when accelerometer detects changes
}

- (void)setupAccelerometer
{
	// setup for orientation events
	[[NSNotificationCenter defaultCenter] addObserver:self selector:@selector(inputDidResignActive:) name:UIApplicationWillResignActiveNotification object:nil];
    pdg::main_setInitialScreenState(pdg::screenPos_Normal, true);

	// setup for other accelerometer events
	[[UIAccelerometer sharedAccelerometer] setUpdateInterval:1.0 / kAccelerometerUpdateFrequency];
	[[UIAccelerometer sharedAccelerometer] setDelegate:self];
	
}

@end
