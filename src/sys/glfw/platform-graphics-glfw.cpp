#include "../rig-profile.h"
// -----------------------------------------------
// platform-graphics-glfw.cpp
// 
// cross platform implementation of platform specific functions
// using GLFW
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

#include "pdg/sys/platform.h"
#include "pdg/sys/os.h"
#include "pdg/sys/graphicsmanager.h"

#include "pdg-lib.h"
#include "pdg-main.h"
#include "internals.h"
#include "internals-glfw.h"
#include "graphics-opengl.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#ifndef PDG_MAX_DISPLAYS
  #define PDG_MAX_DISPLAYS 32
#endif

GLFWvidmode gOriginalDisplayModes[PDG_MAX_DISPLAYS];

#ifdef __EMSCRIPTEN__
static GLFWwindow* sEmscriptenWindow = nullptr;
#endif

#ifdef PLATFORM_WIN32
#define GLFW_EXPOSE_NATIVE_WIN32
#define GLFW_EXPOSE_NATIVE_WGL
#include <GLFW/glfw3native.h>
#define WinAPI
#endif // PLATFORM_WIN32

namespace pdg {

extern PortImpl* gMainPort;
static bool sGlfwInitialized = false;

struct PrivateWindowInfoT {
	bool	isFullscreen;
	bool performanceUncapped = false;
};

#ifdef PLATFORM_WIN32
extern HWND gMainHWND;
HDC graphics_getPortDC(Port* port) {
	if (!port) return NULL;
	PortImpl* portimpl = dynamic_cast<PortImpl*>(port);
	if (portimpl && portimpl->mOffscreen) portimpl = portimpl->mOffscreen->contextPort;
	if (!portimpl || !portimpl->mPlatformWindowRef) return NULL;
	GLFWwindow* window = static_cast<GLFWwindow*>(portimpl->mPlatformWindowRef);
	HWND hwnd = glfwGetWin32Window(window);
	if (!hwnd) return NULL;
	HDC hdc = WinAPI::GetDC(hwnd);
	return hdc;
}
#endif // PLATFORM_WIN32

void extraWindowSetup(GLFWwindow* window) {
  #ifdef PLATFORM_WIN32
    if (!gMainHWND) {
		gMainHWND = glfwGetWin32Window(window);
	}
  #endif
}

void handle_windowclose_callback(GLFWwindow* window) {
	if (gMainPort) {
		GLFWwindow* mainWind = static_cast<GLFWwindow*>(gMainPort->mPlatformWindowRef);
		if (window == mainWind) {
			// Keep the live window available while an application makes save decisions.
			glfwSetWindowShouldClose(window, GLFW_FALSE);
			main_requestQuit();
		}
	}
	// TODO: do something about other windows being closed
}

void handle_framebuffersize_callback(GLFWwindow* window, int width, int height) {
	// new width and height in pixels of frame buffer
	if (gMainPort) {
		GLFWwindow* mainWind = static_cast<GLFWwindow*>(gMainPort->mPlatformWindowRef);
		if (window == mainWind) {
			// Framebuffer pixels can change when moving between displays without
			// changing the window's logical drawing or mouse coordinates.
			glfwGetWindowSize(window, &width, &height);
			main_handleLiveResize(width, height);
		}
	}
	// TODO: do something about other windows being resized
}


void platform_startDrawing(void* windRef) {
    graphics_flushText();
	auto* window = static_cast<GLFWwindow*>(windRef);
	glfwMakeContextCurrent(window);
  #ifndef __EMSCRIPTEN__
	// Apply to every context, including the initial window. Leaving even one
	// synchronized still throttles the whole multi-window render loop.
	auto* info = static_cast<PrivateWindowInfoT*>(glfwGetWindowUserPointer(window));
	if (info && !info->performanceUncapped && main_isPerformanceUncapped()) {
		glfwSwapInterval(0);
		info->performanceUncapped = true;
	}
  #endif
}

void platform_finishDrawing(void* windRef) {
    pdg::detail::RigProfile::Scope profile(pdg::detail::RigProfile::Swap);
	glfwSwapBuffers(static_cast<GLFWwindow*>(windRef));
}

int platform_getNumScreens(void) {
	#ifdef __EMSCRIPTEN__
	return 1;
	#else
	if (!glfwInitIfNeeded()) return 0;
	int count = 0;
	glfwGetMonitors(&count);
	return count;
	#endif
}

int platform_getPrimaryScreen() {
	return 0;
}

void platform_getScreenSize(long* outWidth, long* outHeight, int screenNum) {
	#ifdef __EMSCRIPTEN__
	*outWidth = EM_ASM_INT({ return Math.max(800, globalThis.screen ? screen.width : 800); });
	*outHeight = EM_ASM_INT({ return Math.max(600, globalThis.screen ? screen.height : 600); });
	return;
	#else
	if (!glfwInitIfNeeded()) { *outWidth = *outHeight = 0; return; }
	if (screenNum >= screenNum_PrimaryScreen && screenNum < platform_getNumScreens()) {
		GLFWmonitor* monitor = screenNumToGLFWmonitor(screenNum);
		const GLFWvidmode* mode = monitor ? glfwGetVideoMode(monitor) : nullptr;
		if (!mode) { *outWidth = *outHeight = 0; return; }
		*outWidth = mode->width;
		*outHeight = mode->height;
	} else {
		*outWidth = 0;
		*outHeight = 0;
	}
	#endif
}

void platform_getScreenBounds(long* outX, long* outY, long* outWidth, long* outHeight, int screenNum) {
	#ifdef __EMSCRIPTEN__
	*outX = 0;
	*outY = 0;
	platform_getScreenSize(outWidth, outHeight, screenNum);
	return;
	#else
	if (!glfwInitIfNeeded()) { *outX = *outY = *outWidth = *outHeight = 0; return; }
	if (screenNum >= screenNum_PrimaryScreen && screenNum < platform_getNumScreens()) {
		GLFWmonitor* monitor = screenNumToGLFWmonitor(screenNum);
		const GLFWvidmode* mode = monitor ? glfwGetVideoMode(monitor) : nullptr;
		if (!mode) { *outX = *outY = *outWidth = *outHeight = 0; return; }
		int x, y;
		glfwGetMonitorPos(monitor, &x, &y);
		*outX = (long)x;
		*outY = (long)y;
		*outWidth = mode->width;
		*outHeight = mode->height;
	} else {
		*outX = 0;
		*outY = 0;
		*outWidth = 0;
		*outHeight = 0;
	}
	#endif
}

void platform_getMaxWindowSize(long* outWidth, long* outHeight, int screenNum) {
	#ifdef __EMSCRIPTEN__
	platform_getScreenSize(outWidth, outHeight, screenNum);
	return;
	#endif
	long screenWidth, screenHeight;
	static bool measuredWindows = false;
	static long windFrameWidth = 0;
	static long windFrameHeight = 0;
	static long primaryDeltaWidth = 0;
	static long	primaryDeltaHeight = 0;
	platform_getScreenSize(&screenWidth, &screenHeight, screenNum);
	if (screenWidth <= 0 || screenHeight <= 0) { *outWidth = *outHeight = 0; return; }
	if (!measuredWindows) {
		// figure out how big our window frame is
		int winWidth, winHeight, contentWidth, contentHeight;
		GLFWwindow* window = glfwCreateWindow(64, 64, "test window", NULL, NULL);
		if (!window) { *outWidth = screenWidth; *outHeight = screenHeight; return; }
		measuredWindows = true;
		glfwGetWindowSize(window, &winWidth, &winHeight);
		glfwGetFramebufferSize(window, &contentWidth, &contentHeight);
		windFrameWidth = winWidth - contentWidth;
		windFrameHeight = winHeight - contentHeight;
		glfwDestroyWindow(window);
		// TODO: figure out how big the menu bar/dock and so forth on the primary screen are
	}
	*outWidth = screenWidth - windFrameWidth;
	*outHeight = screenHeight - windFrameHeight;
	// adjust for menu bar/dock
	if (screenNum == screenNum_PrimaryScreen 
	  || screenNumToGLFWmonitor(screenNum) == glfwGetPrimaryMonitor()) {
		*outWidth += primaryDeltaWidth;
		*outHeight += primaryDeltaHeight;
	}
}

void* platform_createOffscreenContext() {
    if (!glfwInitIfNeeded()) return nullptr;
#ifdef __EMSCRIPTEN__
    // The browser owns the host canvas; no additional DOM/window is created.
    if (sEmscriptenWindow) return sEmscriptenWindow;
    return platform_createWindow(1, 1, 0, 0, 32, "PDG");
#else
    glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
    GLFWwindow* window = glfwCreateWindow(1, 1, "", nullptr, nullptr);
    glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);
    if (window) {
        glfwMakeContextCurrent(window);
        auto* info = new PrivateWindowInfoT();
        info->isFullscreen = false;
        glfwSetWindowUserPointer(window, info);
    }
    return window;
#endif
}

void* platform_createWindow(long width, long height, long xPos, long yPos, int bpp, const char* title) {
	if (!glfwInitIfNeeded()) return nullptr;
	#ifdef __EMSCRIPTEN__
	if (sEmscriptenWindow) {
		glfwSetWindowSize(sEmscriptenWindow, width, height);
		glfwSetWindowTitle(sEmscriptenWindow, title ? title : "PDG");
		glfwMakeContextCurrent(sEmscriptenWindow);
		return sEmscriptenWindow;
	}
	#endif
	glfwWindowHint(GLFW_COCOA_RETINA_FRAMEBUFFER, GLFW_FALSE);
	GLFWwindow* window = glfwCreateWindow(width, height, title, NULL, NULL);
	if (!window) return NULL;
	glfwMakeContextCurrent(window);
	glfwSetWindowPos(window, xPos, yPos);
	PrivateWindowInfoT* winInfo = new PrivateWindowInfoT();
	winInfo->isFullscreen = false;
	glfwSetWindowUserPointer(window, winInfo);
	setupGlfwCallbacks(window);
	extraWindowSetup(window);
	glfwShowWindow(window);
	#ifdef __EMSCRIPTEN__
	sEmscriptenWindow = window;
	#endif
	return window;
}

int platform_getNumSupportedScreenModes(int screenNum) {
	if ((screenNum < screenNum_PrimaryScreen) || (screenNum >= platform_getNumScreens())) return 0;
	int count = 1;
	GLFWmonitor* monitor = screenNumToGLFWmonitor(screenNum);
	if (!monitor) return 0;
	glfwGetVideoModes(monitor, &count);
	return count;
}

void platform_getNthSupportedScreenMode(int screenNum, int n, long* outWidth, long* outHeight, int* outBpp) {
	*outWidth = 0;
	*outHeight = 0;
	*outBpp = 0;
	if ((screenNum < screenNum_PrimaryScreen) || (screenNum >= platform_getNumScreens())) return;
	if (n < 0) return;
	int count = 1;
	GLFWmonitor* monitor = screenNumToGLFWmonitor(screenNum);
	if (!monitor) return;
	const GLFWvidmode* modes = glfwGetVideoModes(monitor, &count);
	if (!modes || n >= count) return;
	*outWidth = modes[n].width;
	*outHeight = modes[n].height;
	*outBpp = bppFromGLFWvidmode(&modes[n]);
}


bool platform_closestScreenMode(int screenNum, long* ioWidth, long* ioHeight, int* ioBpp) {
	long width = *ioWidth;
	long height = *ioHeight;
	int bpp = *ioBpp;
	int count = 1;
	GLFWmonitor* monitor = screenNumToGLFWmonitor(screenNum);
	if (!monitor) return false;
	const GLFWvidmode* modeList = glfwGetVideoModes(monitor, &count);
	if (!modeList) return false;

    int highestRank = 0;
    
    int* ranking = (int*)malloc(count * sizeof(int));
    
    bool equalOrBetter = false;
    for (int i = 0; i < count; i++) {
    	const GLFWvidmode* mode = &modeList[i];
        int d = bppFromGLFWvidmode(mode);
        long h = mode->height;
        long w = mode->width;
        if (w == width && h == height && d == bpp) {
			*ioWidth = w;
			*ioHeight = h;
			*ioBpp = d;
            free(ranking);
            return true; // exact match!!
        }
        // rank display mode: exact dimensions best, greater size and depth 
        // are better than reduced, dimensions more important
        // than depth
        ranking[i] = 0;
        ranking[i] += (w==width) ? 100 : ((w > width) ? 50 : 0);
        ranking[i] += (h==height) ? 100 : ((h > height) ? 50 : 0);
        ranking[i] += (d==bpp) ? 20 : ((d > bpp) ? 10 : 0);
        if (ranking[i] > highestRank) {
            highestRank = ranking[i];
			*ioWidth = w;
			*ioHeight = h;
			*ioBpp = d;
			equalOrBetter = ( (w>=width) && (h>=height) && (d>=bpp) );
        }
    }
    free(ranking);
	return equalOrBetter;
}

int platform_closestScreenTo(long width, long height, int bpp) {
    if (bpp == 0) bpp = 32;
    int numScreens = platform_getNumScreens();
    int ranking[PDG_MAX_DISPLAYS];
    int highestRankedScreen = screenNum_PrimaryScreen; // worst case is we just use main screen
    int highestRank = 0;
    for (int i = 0; i <  numScreens; i++) {
        long h, w;
        platform_getScreenSize(&w, &h, i);
        int d = platform_getCurrentScreenDepth(i);
        if (w == width && h == height && d == bpp) {
            return i; // exact match!!
        }
        // rank screen: exact dimensions best, reducing size and depth 
        // are better than increasing them, dimensions more important
        // than depth
        ranking[i] = 0;
        ranking[i] += (w==width) ? 100 : ((w > width) ? 50 : 0);
        ranking[i] += (h==height) ? 100 : ((h > height) ? 50 : 0);
        ranking[i] += (d==bpp) ? 20 : ((d > bpp) ? 10 : 0);
        if (ranking[i] > highestRank) {
            highestRankedScreen = i;
            highestRank = ranking[i];
        }
    }
    return highestRankedScreen;
}

void platform_switchScreenResolution(int screenNum, long width, long height, int bpp) {
// handled automatically by creating fullscreen window
}

void* platform_createFullscreenWindow(long width, long height, int bpp, int screenNum) {
	if (!glfwInitIfNeeded()) return nullptr;
	if (screenNum < screenNum_PrimaryScreen || screenNum >= platform_getNumScreens()) {
		screenNum = screenNum_PrimaryScreen;
	}
    if (bpp == 0) bpp = platform_getCurrentScreenDepth(screenNum);
	GLFWmonitor* monitor = screenNumToGLFWmonitor(screenNum);
	if (!monitor) return nullptr;
	GLFWwindow* window = glfwCreateWindow(width, height, "PDG", monitor, NULL);
	if (!window) return nullptr;
	PrivateWindowInfoT* winInfo = new PrivateWindowInfoT();
	winInfo->isFullscreen = true;
	glfwSetWindowUserPointer(window, winInfo);
	setupGlfwCallbacks(window);
	extraWindowSetup(window);
	glfwShowWindow(window);
	return window;
}

void platform_destroyWindow(void* windRef) {
	#ifdef __EMSCRIPTEN__
	// Emscripten's GLFW port supports one window for the lifetime of the page.
	// Keep its canvas/context alive so sequential PDG ports can reuse it.
	return;
	#else
	GLFWwindow* window = static_cast<GLFWwindow*>(windRef);
	PrivateWindowInfoT* winInfo = (PrivateWindowInfoT*)glfwGetWindowUserPointer(window);
	delete winInfo;
	glfwSetWindowUserPointer(window, 0);
	glfwDestroyWindow(window);
	#endif
}

void platform_resizeWindow(void* windRef, long width, long height, bool fullscreen) {
    GLFWwindow* window = static_cast<GLFWwindow*>(windRef);
    auto* winInfo = static_cast<PrivateWindowInfoT*>(glfwGetWindowUserPointer(window));
#ifdef __EMSCRIPTEN__
    // Browser fullscreen uses the DOM API; GLFW's browser monitor API cannot
    // synchronously report or initiate a user-gesture fullscreen transition.
    glfwSetWindowSize(window, width, height);
#else
    const bool wasFullscreen = glfwGetWindowMonitor(window) != nullptr;
    if (wasFullscreen != fullscreen) {
        int x = 0, y = 0;
        glfwGetWindowPos(window, &x, &y);
        GLFWmonitor* monitor = fullscreen ? screenNumToGLFWmonitor(platform_getWindowScreen(windRef)) : nullptr;
        glfwSetWindowMonitor(window, monitor, fullscreen ? 0 : x, fullscreen ? 0 : y,
            width, height, GLFW_DONT_CARE);
        // A fullscreen window can auto-minimize when it loses focus. Leaving
        // fullscreen must restore it before its drawable size is usable again.
        if (!fullscreen && glfwGetWindowAttrib(window, GLFW_ICONIFIED)) {
            glfwRestoreWindow(window);
            glfwSetWindowSize(window, width, height);
        }
    } else {
        glfwSetWindowSize(window, width, height);
    }
    winInfo->isFullscreen = glfwGetWindowMonitor(window) != nullptr;
#endif
}

int platform_getWindowScreen(void* windRef) {
	GLFWwindow* window = static_cast<GLFWwindow*>(windRef);
	return 0;
}

void platform_getWindowContentSize(void* windRef, long* outWidth, long* outHeight) {
	GLFWwindow* window = static_cast<GLFWwindow*>(windRef);
	int width = 0, height = 0;
	glfwGetWindowSize(window, &width, &height);
	*outWidth = width;
	*outHeight = height;
}

void platform_getWindowDrawableSize(void* windRef, long* outWidth, long* outHeight) {
	GLFWwindow* window = static_cast<GLFWwindow*>(windRef);
	int width = 0;
	int height = 0;
	glfwGetFramebufferSize(window, &width, &height);
	*outWidth = width;
	*outHeight = height;
}

void platform_getWindowPosition(void* windRef, long* outXPos, long* outYPos) {
	GLFWwindow* window = static_cast<GLFWwindow*>(windRef);
	int xpos;
	int ypos;
	glfwGetWindowPos(window, &xpos, &ypos);
	*outXPos = xpos;
	*outYPos = ypos;
}

void platform_setWindowPosition(void* windRef, long xPos, long yPos) {
	GLFWwindow* window = static_cast<GLFWwindow*>(windRef);
	glfwSetWindowPos(window, xPos, yPos);
}

void platform_setHardwareCursorVisible(bool inVisible) {
	if (gMainPort && gMainPort->mPlatformWindowRef) {
		GLFWwindow* window = static_cast<GLFWwindow*>(gMainPort->mPlatformWindowRef);
		glfwSetInputMode(window, GLFW_CURSOR, inVisible ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_HIDDEN);
	}
}

bool platform_isWindowFocused(void* windRef) {
    if (!windRef) return false;
#ifdef __EMSCRIPTEN__
    return EM_ASM_INT({ return !document.hidden && document.hasFocus(); }) != 0;
#else
    return glfwGetWindowAttrib(static_cast<GLFWwindow*>(windRef), GLFW_FOCUSED) == GLFW_TRUE;
#endif
}

bool platform_requestWindowFocus(void* windRef) {
    if (!windRef) return false;
#ifdef __EMSCRIPTEN__
    EM_ASM({ window.focus(); });
#else
    glfwFocusWindow(static_cast<GLFWwindow*>(windRef));
#endif
    return true;
}

bool platform_isFullScreen(void* windRef) {
	GLFWwindow* window = static_cast<GLFWwindow*>(windRef);
	PrivateWindowInfoT* winInfo = (PrivateWindowInfoT*)glfwGetWindowUserPointer(window);
	return winInfo->isFullscreen;
}

int platform_getCurrentScreenDepth(int screenNum) {
	#ifdef __EMSCRIPTEN__
	return 32;
	#else
	if (!glfwInitIfNeeded()) return 0;
	if (screenNum >= screenNum_PrimaryScreen && screenNum < platform_getNumScreens()) {
		GLFWmonitor* monitor = screenNumToGLFWmonitor(screenNum);
		// The primary-screen sentinel is valid even when no monitor is available.
		if (!monitor) return 0;
		const GLFWvidmode* mode = glfwGetVideoMode(monitor);
		return mode ? bppFromGLFWvidmode(mode) : 0;
	} else {
		return 0;
	}
	#endif
}

void platform_captureScreen(int screenNum) {
	// glfw doesn't have a separate step to capture the screen
}

void platform_releaseScreen(int screenNum) {
}

bool glfwInitIfNeeded() {
    if (!sGlfwInitialized) {
        if (!glfwInit()) return false;
        glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
        sGlfwInitialized = true;
    }
    return true;
}

void glfwCleanup() {
    glfwTerminate();
    sGlfwInitialized = false;
#ifdef __EMSCRIPTEN__
    sEmscriptenWindow = nullptr;
#endif
}

int bppFromGLFWvidmode(const GLFWvidmode* mode) {
	int bits = mode->redBits + mode->greenBits + mode->blueBits;
	if (bits <= 16) {
		return 16;
	} else {
		return 32;
	}
}

GLFWmonitor* screenNumToGLFWmonitor(int screenNum) {
	if (!glfwInitIfNeeded()) return nullptr;
	if (screenNum < 0) {
		return glfwGetPrimaryMonitor();
	} else {
		int count = 0;
		GLFWmonitor** monitorList = glfwGetMonitors(&count);
		if (screenNum >= count) {
			return glfwGetPrimaryMonitor();
		} else {
			return monitorList[screenNum];
		}
	}
}

} // end namespace pdg
