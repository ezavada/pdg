// PDG focus requests and lifecycle, with optional desktop focus transfers.
#include "graphics-opengl.h"
#include "glfw/internals-glfw.h"
#include "pdg-main.h"
#include "pdg/sys/initializer.h"
#include "pdg/sys/sound.h"
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <thread>

namespace pdg {
bool Initializer::allowHorizontalOrientation() throw() { return true; }
bool Initializer::allowVerticalOrientation() throw() { return true; }
const char* Initializer::getAppName(bool) throw() { return "PDG Focus Tests"; }
const char* Initializer::getMainResourceFileName() throw() { return nullptr; }
bool Initializer::installGlobalHandlers() throw() { return false; }
bool Initializer::getGraphicsEnvironmentDimensions(Rect, Rect, long& w, long& h, uint8& depth) throw() {
    w = h = 1; depth = 32; return false;
}
}
namespace {
void expect(bool value, const char* message) { if (!value) throw std::runtime_error(message); }
int uninitializedCalls = 0;
bool waitForFocus(GLFWwindow* window) {
    for (int i = 0; i < 50; ++i) {
        glfwPollEvents();
        if (glfwGetWindowAttrib(window, GLFW_FOCUSED)) return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    return false;
}
}
int main() {
    try {
        expect(pdg::main_initManagers() == 0, "managers initialized");
        // Force initialization failure independently of the actual desktop.
        glfwSetErrorCallback([](int code, const char*) {
            if (code == GLFW_NOT_INITIALIZED) ++uninitializedCalls;
        });
        glfwInitHint(GLFW_PLATFORM, -1);
        expect(!pdg::glfwInitIfNeeded(), "failed initialization is reported");
        expect(!pdg::glfwInitIfNeeded(), "failed initialization is retried");
        auto& gfx = pdg::GraphicsManager::instance();
        expect(gfx.getNumScreens() == 0, "failed initialization has no screens");
        pdg::Rect maxWindow;
        auto mode = gfx.getCurrentScreenMode(pdg::screenNum_PrimaryScreen, &maxWindow);
        expect(mode.width == 0 && mode.height == 0 && mode.bpp == 0, "unavailable screen mode is empty");
        expect(gfx.getNumSupportedScreenModes() == 0, "no video modes without initialization");
        expect(!gfx.createWindowPort(pdg::Rect(120,80)), "failed window creation returns null");
        expect(!gfx.createFullScreenPort(pdg::Rect(120,80)), "failed fullscreen creation returns null");
        expect(!gfx.getMainPort() && gfx.getAllActivePorts().empty(), "failed factories leave no registered ports");
        expect(uninitializedCalls == 0, "failure paths avoid GLFW calls requiring initialization");
        glfwInitHint(GLFW_PLATFORM, GLFW_ANY_PLATFORM);
        glfwSetErrorCallback([](int code, const char* description) {
            std::cerr << "GLFW error " << code << ": " << description << '\n';
        });
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
    if (!glfwInit()) { std::cout << "No graphics display; run under xvfb-run\n"; return 77; }
    int monitorCount = 0;
    glfwGetMonitors(&monitorCount);
    if (!monitorCount) { std::cout << "No connected graphics display; focus transitions unverified\n"; return 77; }
    try {
#ifndef PDG_NO_SOUND
        pdg::SoundManager::instance().setMute(true);
#endif
        auto& gfx = pdg::GraphicsManager::instance();
        gfx.closeAllGraphicsPorts();
        expect(!gfx.isApplicationFocused(), "no ports must be unfocused");
        expect(!gfx.requestWindowFocus(), "no main window rejects focus request");
        auto* surface = gfx.createOffscreenPort(pdg::Rect(16,16));
        expect(surface, "offscreen surface created");
        const auto* renderer = glGetString(GL_RENDERER);
        std::cout << "OpenGL renderer: " << (renderer ? reinterpret_cast<const char*>(renderer) : "unavailable") << '\n';
        expect(!gfx.requestWindowFocus(surface), "offscreen port rejects focus request");
        expect(!gfx.isApplicationFocused(), "offscreen-only graphics must be unfocused");
        auto* first = static_cast<pdg::PortImpl*>(gfx.createWindowPort(pdg::Rect(120,80), "PDG first focus window"));
        auto* second = static_cast<pdg::PortImpl*>(gfx.createWindowPort(pdg::Rect(120,80), "PDG second focus window"));
        expect(first && second, "two application windows created");
        const auto checkFocus = [&] {
            glfwPollEvents();
            const bool actual = glfwGetWindowAttrib(static_cast<GLFWwindow*>(first->mPlatformWindowRef), GLFW_FOCUSED)
                || glfwGetWindowAttrib(static_cast<GLFWwindow*>(second->mPlatformWindowRef), GLFW_FOCUSED);
            expect(gfx.isApplicationFocused() == actual, "PDG reports actual focus, including denied activation");
        };
        expect(gfx.requestWindowFocus(), "default main-window focus request issued");
        checkFocus();
        expect(gfx.requestWindowFocus(second), "second-window focus request issued");
        checkFocus();
        const char* desktop = std::getenv("PDG_TEST_DESKTOP_EVENTS");
        bool transfersVerified = false;
        if (desktop && std::strcmp(desktop, "1") == 0) {
            auto* foreign = glfwCreateWindow(120,80,"Foreign focus window",nullptr,nullptr);
            expect(foreign, "foreign window created");
            // This window deliberately belongs to no PDG port. Only this external
            // focus transition needs native control.
            glfwShowWindow(foreign);
            glfwFocusWindow(foreign);
            if (waitForFocus(foreign)) {
                expect(!gfx.isApplicationFocused(), "foreign focus does not count as application focus");
                expect(gfx.requestWindowFocus(first), "application focus request issued");
                if (waitForFocus(static_cast<GLFWwindow*>(first->mPlatformWindowRef))) {
                    expect(gfx.isApplicationFocused(), "application regains focus");
                    expect(gfx.requestWindowFocus(second), "second application focus request issued");
                    transfersVerified = waitForFocus(static_cast<GLFWwindow*>(second->mPlatformWindowRef));
                    if (transfersVerified) expect(gfx.isApplicationFocused(), "another application window counts");
                }
            }
            glfwDestroyWindow(foreign);
        }
        gfx.closeGraphicsPort(first);
        expect(gfx.requestWindowFocus(second), "remaining window accepts focus request");
        glfwPollEvents();
        expect(gfx.isApplicationFocused() == (glfwGetWindowAttrib(static_cast<GLFWwindow*>(second->mPlatformWindowRef), GLFW_FOCUSED) == GLFW_TRUE),
            "remaining window reports actual focus after another port closes");
        gfx.closeGraphicsPort(second);
        expect(!gfx.isApplicationFocused(), "closing the last window excludes remaining offscreen surfaces");
        gfx.closeGraphicsPort(surface);
        expect(!gfx.requestWindowFocus(), "closing last window removes default focus target");
        expect(!gfx.isApplicationFocused(), "closed graphics remain unfocused");
        pdg::glfwCleanup();
        expect(pdg::glfwInitIfNeeded(), "GLFW can initialize again after cleanup");
        auto* reopened = gfx.createWindowPort(pdg::Rect(120,80), "PDG reopened window");
        expect(reopened, "window creation succeeds after cleanup and reinitialization");
        gfx.closeGraphicsPort(reopened);
        std::cout << "PASS initialization failure, retry, failed factories and reinitialization\n";
        std::cout << "PASS PDG focus requests, actual focus reporting, multiple windows and offscreen lifecycle\n";
        if (desktop && std::strcmp(desktop, "1") == 0) {
            if (!transfersVerified) {
                std::cout << "SKIP desktop focus transfers: desktop denied or delayed activation\n";
                return 77;
            }
            std::cout << "PASS desktop foreign/application focus transfers\n";
        } else {
            std::cout << "Desktop focus transfers not requested (PDG_TEST_DESKTOP_EVENTS=1 enables them)\n";
        }
        return 0;
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
