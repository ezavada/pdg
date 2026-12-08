# PDG changes to bundled GLFW

`glfw/src/nsgl_context.m` has a marked PDG change: if an accelerated pixel format
is unavailable for a legacy OpenGL context (version 2 or earlier), retry with
Apple's software renderer and the same framebuffer attributes. Accelerated
renderers remain the first choice. This supports macOS virtual machines and
hosted release runners without requiring a GPU; it does not add software support
for OpenGL core profiles.

The native `pdg-retina-placement-software` test simulates unavailable hardware,
then checks real software-rendered pixels, clipping, text and cache behavior.
GLFW's upstream license is in `glfw/LICENSE.md`.
