// PDG request lifecycle; optional desktop integration delivers real X11 close events.
#include "graphics-opengl.h"
#include "glfw/internals-glfw.h"
#if defined(PLATFORM_UNIX) && !defined(__APPLE__)
#define GLFW_EXPOSE_NATIVE_X11
#include <GLFW/glfw3native.h>
#include <X11/Xlib.h>
#endif
#include "pdg-main.h"
#include "pdg-lib.h"
#include "pdg/sys/initializer.h"
#include "pdg/sys/eventmanager.h"
#include "pdg/sys/events.h"
#include "pdg/sys/ieventhandler.h"
#include "pdg/sys/sound.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <thread>
namespace pdg {
bool Initializer::allowHorizontalOrientation() throw() { return true; }
bool Initializer::allowVerticalOrientation() throw() { return true; }
const char* Initializer::getAppName(bool) throw() { return "PDG Quit Request Tests"; }
const char* Initializer::getMainResourceFileName() throw() { return nullptr; }
bool Initializer::installGlobalHandlers() throw() { return false; }
bool Initializer::getGraphicsEnvironmentDimensions(Rect, Rect, long& w, long& h, uint8& depth) throw() {
    w = h = 1; depth = 32; return false;
}
}

namespace {
void expect(bool value, const char* message) { if (!value) throw std::runtime_error(message); }
struct Handler : pdg::IEventHandler {
    int requests=0, shutdowns=0;
    bool handle=true, accept=false, nestedRejected=true, payloadValid=true;
    bool handleEvent(pdg::EventEmitter*, long type, void* data) noexcept override {
        if(type==pdg::eventType_Shutdown) { ++shutdowns; return false; }
        if(type!=pdg::eventType_QuitRequest) return false;
        ++requests; payloadValid=payloadValid && data==nullptr;
        nestedRejected=nestedRejected && !pdg::main_requestQuit();
        if(accept) pdg_LibQuit();
        return handle;
    }
};
}
int main(int argc,char** argv) {
    try {
        const std::string mode=argc>1?argv[1]:"unhandled";
        const char* desktop = std::getenv("PDG_TEST_DESKTOP_EVENTS");
        const bool nativeClose = desktop && std::strcmp(desktop, "1") == 0;
        bool nativeCloseVerified = false;
        if(mode=="window") {
            glfwSetErrorCallback([](int code, const char* description) {
                std::cerr << "GLFW error " << code << ": " << description << '\n';
            });
            if(!glfwInit()){std::cout<<"No graphics display; run window test under xvfb-run\n";return 77;}
            int count=0;glfwGetMonitors(&count);if(!count){std::cout<<"No connected graphics display\n";return 77;}
        }
        expect(pdg::main_initManagers()==0,"managers initialized");
#ifndef PDG_NO_SOUND
        pdg::SoundManager::instance().setMute(true);
#endif
        auto& events=pdg::EventManager::instance();Handler handler;
        events.addHandler(&handler,pdg::eventType_QuitRequest);
        events.addHandler(&handler,pdg::eventType_Shutdown);
        GLFWwindow* window=nullptr;
        if(mode=="window") {
            auto* port=static_cast<pdg::PortImpl*>(pdg::GraphicsManager::instance().createWindowPort(pdg::Rect(160,100),"PDG Quit Request Tests"));
            expect(port,"test window created");window=static_cast<GLFWwindow*>(port->mPlatformWindowRef);
            const auto* renderer=glGetString(GL_RENDERER);
            std::cout<<"OpenGL renderer: "<<(renderer?reinterpret_cast<const char*>(renderer):"unavailable")<<'\n';
        }
        const auto request=[&] {
            if(!window)return pdg::main_requestQuit();
            if (!nativeClose) {
                const bool quitting = pdg::main_requestQuit();
                expect(!glfwWindowShouldClose(window), "deferred PDG request preserves live window");
                return quitting;
            }
#if defined(PLATFORM_UNIX) && !defined(__APPLE__)
            if (glfwGetPlatform() == GLFW_PLATFORM_X11) {
                auto* xDisplay=glfwGetX11Display();const auto xWindow=glfwGetX11Window(window);
                expect(xDisplay && xWindow, "active X11 backend supplies native window");
                XEvent event={};event.xclient.type=ClientMessage;event.xclient.window=xWindow;
                event.xclient.message_type=XInternAtom(xDisplay,"WM_PROTOCOLS",False);event.xclient.format=32;
                event.xclient.data.l[0]=XInternAtom(xDisplay,"WM_DELETE_WINDOW",False);
                const int previous=handler.requests;expect(XSendEvent(xDisplay,xWindow,False,NoEventMask,&event),"OS close message sent");XFlush(xDisplay);
                for(int i=0;i<50 && handler.requests==previous;++i){glfwPollEvents();std::this_thread::sleep_for(std::chrono::milliseconds(10));}
                expect(handler.requests==previous+1,"real window close reached application handler");
                nativeCloseVerified = true;
            } else
#endif
            {
                // Verify the registered PDG close callback even when this backend
                // offers no supported native close-event injection for the fixture.
                auto callback=glfwSetWindowCloseCallback(window,nullptr);glfwSetWindowCloseCallback(window,callback);
                expect(callback,"main window close callback installed");glfwSetWindowShouldClose(window,GLFW_TRUE);callback(window);
            }
            expect(!glfwWindowShouldClose(window),"deferred close preserves usable live window");
            return pdg_LibIsQuitting();
        };
        expect(!request(),"handled request defers shutdown");
        expect(!pdg_LibIsQuitting() && handler.shutdowns==0,"deferred app remains alive");
        expect(!request(),"cancelled request allows another request");
        expect(handler.requests==2 && handler.payloadValid && handler.nestedRejected,"request event payload and recursion guard");
        if(mode=="explicit" || mode=="window") {
            pdg_LibQuit();
            expect(handler.requests==2,"explicit acceptance bypasses request dispatch");
        }else if(mode=="inside-handler") {
            handler.accept=true;
            expect(pdg::main_requestQuit(),"synchronous handler acceptance returns quitting");
            expect(handler.requests==3,"handler receives final request once");
        }else {
            handler.handle=false;
            expect(pdg::main_requestQuit(),"unhandled request uses default shutdown");
            expect(handler.requests==3,"declining handler receives final request once");
        }
        expect(pdg_LibIsQuitting() && handler.shutdowns==1,"accepted exit emits one shutdown");
        expect(pdg::main_requestQuit() && handler.shutdowns==1,"already quitting does not dispatch again");
        std::cout<<"PASS quit request deferral, cancellation, repeat, recursion guard and "<<mode<<" acceptance\n";
        if (window && nativeClose && !nativeCloseVerified) {
            std::cout << "PASS registered close callback; SKIP OS close delivery: requires an X11 session\n";
            return 77;
        }
        if (window && !nativeClose) std::cout << "OS close delivery not requested (PDG_TEST_DESKTOP_EVENTS=1 enables it)\n";
        return 0;
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
