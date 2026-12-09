Pixel Dust Game Engine (PDG)
============================

PDG is an open source 2D game engine. It provides graphics, animation, physics,
input, resources and networking across platforms for games written in C++ or
JavaScript. TypeScript applications compile to
JavaScript using the generated engine declarations and optional TypeScript MVC
framework.

Version **1.3.0** supports native desktop applications, headless servers, iOS,
and Emscripten/WebAssembly browser applications. See the
[v1.3.0 release notes](docs/RELEASE_NOTES_1.3.md) for new features and breaking
API and snapshot changes, and [GitHub releases](https://github.com/ezavada/pdg/releases)
for runtime bundles.

Features
--------

- **C++ and JavaScript runtimes:** C++20 APIs, V8 scripting integrated with
  Node.js v26.13.1, a headless Node addon, Node inspector debugging and an
  interactive JavaScript console. Browser and iOS scripting use their own
  runtime integrations.
- **Cross-platform rendering:** hardware-accelerated 2D OpenGL graphics on
  macOS, Windows and Linux, plus iOS and WebAssembly browser builds. Drawing
  artwork supports editable text, paths, linear/radial gradients, animated
  attributes, clipping and offscreen surfaces.
- **Scenes and timing:** independent scenes with owned layers, physics worlds,
  timers and subscriptions; pause, time scaling, fixed-step simulation,
  optional render interpolation and manual advancement.
- **Animated cameras:** shared views, viewports, parallax, target following,
  smoothing, deadzones, look-ahead, pixel snapping and world/view conversions.
  Camera effects include zoom, flashes, fades, cuts, subject matching, wipes,
  luminance transitions and whip pans.
- **Sprites and tile maps:** composable Sprite-owned Parts, attachments, artwork
  and colliders, plus repeating tile maps rendered through the camera transform.
  Experimental packed square/hex grids add sparse chunks and composited layers.
- **Skeletal animation:** [Spriter](https://brashmonkey.com/spriter-pro/) SCML
  playback, editable poses, blending, live Bone controls and IK. Procedural
  FABRIK solves longer chains; jiggle adds chain springs or filtered IK targets.
- **Animation composition:** easing, reusable named scripts, parallel and
  sequential groups, conditions, repeats, yoyo, marks, events and playback
  controls. Troupes coordinate multiple targets with optional staggered starts.
- **Physics and queries:** [Chipmunk](https://chipmunk-physics.net/) bodies,
  constraints, articulated Parts and physical animation rigs, including
  kinematic, dynamic and driven control. Scene raycasts, sweeps, nearest-point
  and overlap queries also work on bodyless colliders and paused scenes.
- **Particles:** template-based emitters, bursts, continuous emission, lifetimes,
  optional physics and configurable ribbon trails.
- **Networking:** native TCP/UDP, WebSocket and WebTransport through the
  JavaScript interfaces, with transport selection, reliable/datagram delivery,
  TLS for secure web transports and configurable limits. An optional C++
  networking library interoperates with the same protocol; iOS provides clients.
- **Resources and snapshots:** file/resource management, owned binary byte
  arrays, serialization and supported Sprite/Layer snapshots with shared
  artwork, animation resources, Parts and physics state.
- **Application services:** input, events, timers, logging and sound on supported
  targets, plus MVC views, controllers, controls, dialogs and themes in C++,
  JavaScript and a separate TypeScript implementation.
- **Input actions:** contexts, rebinding, camera-aware pointer picking and
  input-stream recording/replay.
- **Sound:** independent playback voices, hierarchical groups, animated emitters,
  duration-preserving pitch, scene listeners, spatial attenuation/pan/Doppler,
  and sound definitions in shared Drawings. Sound controls support C++ and
  JavaScript animation chains and recorded scripts; public sound times use seconds.
- **Development tools:** generated TypeScript declarations, TypeDoc and Doxygen
  references, examples, interactive demos, native/Node/browser tests, rig checks
  and performance benchmarks.

Capabilities vary by build: headless builds omit graphics, the Node addon is
headless by default. Linux sound uses OpenAL and FFmpeg; select
`PDG_SOUND=AUTO|ON|OFF` with CMake or `--sound=auto|on|off` with configure.
Sound-free GUI builds preserve Drawing sound definitions without playing them.
Spriter animation
and Chipmunk physics can be disabled separately; physical animation rigs require
both. See the [testing guide](test/README.md) and
[TypeScript guide](docs/typescript/README.md) for runtime-specific workflows.

Build requirements
------------------

PDG requires a C++20 compiler and standard library, including `std::format`.
The iOS application requires **iOS 16.3 or later**; both Debug and Release
configurations use that deployment target. Use an Xcode toolchain with C++20
library support when building the iOS project.

The `deps/node` submodule pins Node.js **v26.13.1**. After updating the checkout,
run `git submodule update --init --recursive`, `./configure`, and `make pdg pdg-node`
(Windows: `configure.ps1` followed by `make pdg` and
`make pdg-node`). Node builds record their source version so a version
change triggers a rebuild of the cached runtime and libraries. Node builds
accept Python 3.10 through 3.15 and explicitly enable Temporal, requiring
Rust and Cargo 1.86 or newer. Linux requires GCC 13.2+ or Clang 19.1+ and
`libatomic`; macOS requires Xcode 16.4+. Windows requires Visual Studio 2022
17.14+ or Visual Studio 2026, its Clang/LLVM tools, and the Windows 11 SDK.
On macOS, use an upstream Rust toolchain from [rustup](https://rustup.rs/)
when targeting older macOS releases; a Homebrew Rust standard library may require
the macOS version it was built on. The Node addon requires Node 26+ and must be
rebuilt after changing Node majors.
For an 8 GiB Docker VM, limit Node, C++ and addon build parallelism:

```sh
PDG_NODE_BUILD_JOBS=2 make node
make -j3 pdg
PDG_NODE_GYP_JOBS=2 make pdg-node
```

Native release CI restores compiled Node/V8 builds before configuration and saves
verified builds before PDG compilation and tests. Caches are isolated by the Node
source revision, runner OS/architecture, compiler/SDK, Rust toolchain, build helpers
and flags.
See [the CI Node cache](.github/actions/node-build/README.md) for contents, cold
build limits and cache sharing between branches/tags.

`make pdg-node` builds and installs the local addon. For a release version update,
run `tools/version-update.sh MAJOR.MINOR.PATCH` (requires Python 3), then regenerate
documentation and rebuild the release artifacts.

Documentation
-------------

Read the [v1.3.0 release notes](docs/RELEASE_NOTES_1.3.md) for new features and
upgrade guidance since v1.2.0. The [v1.2.0 release notes](docs/RELEASE_NOTES_1.2.md)
cover the preceding release. The
[v1.1.1 release notes](docs/RELEASE_NOTES_1.1.1.md) cover fixes since v1.1.0. The [v1.1.0 release notes](docs/RELEASE_NOTES_1.1.md) cover features,
changes from v1.0, and API migration guidance.

For unit tests, rig regressions, tooling checks, visual pages, and interactive
demos, see the [testing guide](test/README.md): `test/unit`, `test/rigs`,
`test/tools`, `test/ui`, and `test/demo`
(with `.sh` and `.ps1` launchers).

The [TypeScript guide](docs/typescript/README.md) covers generated engine declarations,
the separate TypeScript MVC implementation, build commands, and deferred IDL contracts.

Documentation (HTML and Man pages) are included in the docs directory, or as a [separate download](https://github.com/ezavada/pdg/releases/download/v1.3.0/pdg-docs-v1.3.0.zip).

To regenerate the documentation locally, run `make docs` after `./configure` (or run
`./tools/build-docs.sh` directly). This runs TypeDoc for the TypeScript reference and Doxygen for the C++ HTML, JavaScript
HTML, and JavaScript manual pages, then packages the results into a ZIP archive.
Missing Doxygen and Graphviz tools are installed automatically on supported systems.

The regenerated pages replace `docs/cxx/html/`, `docs/javascript/html/`, and
`docs/javascript/man/`, and `docs/typescript/html/`, so existing local bookmarks show the current API. These
are generated directories; keep documentation edits in the source headers and
`.dox` files. The complete site is also available at
`artifacts/docs/site/pdg-docs-v<VERSION>/index.html`, where `<VERSION>` is the value
in the root `VERSION` file. The archive and SHA-256 checksum are in
`artifacts/docs/`, and Doxygen progress and warning logs are in
`artifacts/docs/work/`. Use `./tools/build-docs.sh --no-local-copy` when only the
artifact site and archive are needed.

JavaScript documentation uses the declarations in `docs/javascript/pdg-js.h`.
After API changes, build the current runtime with `make pdg`, then run
`./tools/build-docs.sh --refresh-api` to refresh those declarations from the runtime
before regenerating and packaging the documentation.

To audit class coverage on both Topics pages after generation, run
`node tools/check-missing-docs.js --topics artifacts/docs/site/pdg-docs-v<VERSION>`.
The check verifies topic membership and links for every indexed class and structure,
checks the JavaScript class index against the generated API inventory, and verifies
that every public event type appears in Events.

Design Goals
------------

PDG provides engine and runtime capabilities across macOS, Windows, Linux,
iOS and WebAssembly browsers, with graphical and headless builds. Platform
services and runtime APIs may vary slightly depend on the selected build.

The PDG API is designed to make simple things easy to do, without adding undue 
complexity to more complicated problems.

History
-------

PDG was originally developed in 2003 by Ed Zavada of Pixel Dust Games for use in Catan Online. It was later updated by Dream Rock Studios for use in their game
Parthenon. Those updates included OpenGL hardware acceleration, a sprite engine, and iOS support. In 2012 it was further updated with Chipmunk physics, Javascript
bindings, and then made open source under the MIT license.

Usage assumptions
-----------------

PDG can be used as:

- a C++20 SDK for native applications;
- a JavaScript runtime for desktop applications, with runtime bundles available
  through [GitHub releases](https://github.com/ezavada/pdg/releases);
- a Node.js addon for headless/server-side programming;
- an Emscripten/WebAssembly runtime for browser applications;
- an iOS application integration with JavaScriptCore scripting;
- a TypeScript development workflow using generated declarations and compiled
  JavaScript, including the separate TypeScript MVC framework.

TypeScript release packages include declarations matched to native, Node, browser
and iOS availability, with automatic Node package types. Graphical distributions
include the separate compiled TypeScript MVC framework. See the
[TypeScript guide](docs/typescript/README.md) for setup and limitations. Other
language bindings can use the C++ API and existing bindings as a starting point.

Roles and Responsibilities
--------------------------

The desktop JavaScript runtime integrates Node.js facilities for file I/O,
encryption, process management and debugging. Multiplayer servers can use the
headless Node addon; clients can use native applications, iOS or the browser
runtime. PDG's networking interfaces provide compatible messages across supported
transports. Browser and iOS applications use the services supplied by those
platforms rather than the full Node.js environment.

In most cases PDG does not duplicate functionality already in Node.js. There are, however a few notable exceptions:

- **Timers**: PDG provides its own TimerManager, which greatly improves on the functionality available through standard Javascript/Node.js.  
- **Events**: PDG has its own event system, and does not relay events through Node.js's EventEmitter. That would be easy to add at an application level if desired.
- **Logging**: PDG has a LogManager that writes time-stamped log entries with runtime configurable logging levels.

What's missing?
---------------

PDG still has gaps in authoring tools and specialized runtime support:

- An integrated tile-map editor.
- Dedicated isometric tile layers and completion of the experimental grid APIs.
- Fluid simulation and gravitational-attraction layers.
- An Android port.
- Spriter SCON/JSON loading, atlas loading and authored soundline playback.
- Sound occlusion, reverb and audio capture.

Some existing features also have limits. Portable snapshots reject runtime
callbacks and active camera transitions, and do not save every animation/physics
configuration. Consult the
[v1.3.0 migration notes](docs/RELEASE_NOTES_1.3.md#compatibility-and-migration) and
[TypeScript guide](docs/typescript/README.md) before relying on those contracts.

Examples, demos and automated tests are included in the repository. Start with
[test/README.md](test/README.md) and the
[TypeScript examples](docs/typescript/examples).

Game Kits
---------

The public source repository includes five experimental reusable kits:
[tile transitions](kits/tilegrid/README.md), [hex-map storage](kits/hexgrid/README.md),
[planet textures](kits/planets/README.md), [vector atlas maps](kits/mapview/README.md),
and [lip-sync](kits/lipsync/README.md). Start with the
[Game kits catalog](kits/README.md) for setup, module paths, runtime requirements
and checks. The complete guides are included in the generated API documentation.

These JavaScript/TypeScript modules build on PDG's engine APIs. Their APIs and
formats are experimental; they are not installed automatically with an engine
binary or the `pdg` npm package. Game-specific AI, rules, pathfinding and other
higher-level systems remain application concerns.


Building From Source
--------------------

Configure feature switches accept `auto`, `on`, or `off`, defaulting to `auto`:
`--sound`, `--graphics`, `--node`, `--ios`, `--chipmunk`, `--spriter`,
`--bindings-gen`, `--docs-gen`, `--bcpp`, `--glfw`, `--jsc`, `--pure-js`,
`--webtransport`, and `--xcode`. For example, `./configure --graphics=off --sound=off`
selects a headless build. Windows uses the corresponding PowerShell parameters,
for example `-Graphics OFF -BindingsGen ON`. Windows also exposes `-Simd` for
bundled JPEG SIMD support; AUTO disables it when NASM is unavailable.

`on` requires the feature's dependencies and rejects configuration if they remain
unavailable. `auto` disables unavailable features. Configure offers missing
package/source installation with an explicit confirmation; `--skip-install`
(Windows: `-SkipInstall`) skips installation without prompting. Noninteractive
POSIX configuration does not offer installation. The summary includes disabled
features, dependency links and available installation commands. Explicitly
invoking a disabled make target reports its reason and the configure option needed
to enable it.

On macOS, `--jsc=auto` excludes the legacy bundled JavaScriptCore source build.
The current iOS project links the SDK JavaScriptCore framework and does not
need that build. `--jsc=on` explicitly enables the historical bundled engine.
Xcode output formatting uses the configured Python 3 interpreter.

C++ Pretty Print (`bcpp`) builds on demand through `make bcpp` or
`make js-interfaces` (Windows: `make -Target bcpp` / `js-interfaces`). Configure
checks its source or cached executable without compiling it. Its architecture
cache survives `make clean`; `make superclean` removes it.

The Node addon and all its native dependencies, including WebTransport, build
through node-gyp. The install helper fetches pinned WebTransport source and applies
build-local compatibility patches; it does not invoke CMake. Source approved by
configure is reused when packaging the addon. `PDG_WEBTRANSPORT_SOURCES` can point
to offline pinned checkouts named `picoquic`, `picotls`, `mbedtls`, and `cjson`.
The embedded Node runtime and standalone C++ application have separate targets.

Note that PDG builds Node.js from source, which takes some time. However, it
should only do this for the first build -- even `make clean` won't remove the
cached Node build.

Building the Node addon, TypeScript MVC framework, or release packages also
requires the repository's local TypeScript compiler (`tsc`). After cloning,
with Node.js and npm available, run this from the repository root on any platform:

```sh
npm ci --prefix tools/typescript --ignore-scripts
```

This installs the pinned TypeScript 5.9.3 compiler and its companion tools.
Node packaging and TypeScript documentation builds also install this locked
tooling workspace automatically when its packages are missing or outdated.
The build scripts invoke this local compiler; a global `tsc` installation is
unnecessary. See the [TypeScript guide](docs/typescript/README.md) for build and
test commands.

**Windows**:

Install Git, CMake 3.16 or later, Python in the supported range above, and a
Visual Studio C++ toolchain with C++20 standard-library support. In a developer
PowerShell session:

```powershell
git -c core.longpaths=true clone --recurse-submodules git@github.com:ezavada/pdg.git pdg
cd pdg
.\configure.ps1
.\make pdg
.\test\unit.ps1
.\test\ui.ps1
.\test\demo.ps1
```

The Windows clone command enables Git's long-path handling for Node's vendored
Rust files. Use `git -c core.longpaths=true submodule update --init --recursive`
if an existing checkout needs its submodules populated under a long parent path.

**macOS**:

Install Git, CMake 3.16 or later, Python in the supported range above, and Xcode
with its command-line tools and C++20 standard-library support. In Terminal:

```sh
git clone --recurse-submodules git@github.com:ezavada/pdg.git pdg
cd pdg
./configure
make pdg
./test/unit
./test/ui
./test/demo
```

**Linux**:

Install Git, CMake, Python and a C++20 toolchain with the standard-library support
listed above. Graphical builds also need OpenGL/GLU, FreeType, Fontconfig, JPEG
and GLFW's X11/Wayland development dependencies; `./configure` checks the build
setup.

For sound support on Ubuntu 24.04, install the OpenAL and FFmpeg development
packages:

```sh
sudo apt update
sudo apt install libopenal-dev pkg-config \
    libavformat-dev libavcodec-dev libavutil-dev libswresample-dev
```

Sound defaults to `AUTO`: a graphical Linux build enables sound when both OpenAL
and the required FFmpeg development libraries are found. If either is missing,
`AUTO` builds without sound. Use `./configure --sound=on` to require sound and
fail configuration when its dependencies are missing; the flag is optional for
a graphical build with the packages above installed. Headless Linux builds
disable sound in `AUTO` mode. PDG requires FFmpeg 5 or later; Ubuntu 22.04's
standard FFmpeg packages are too old.

For the multilingual font fallback test on Ubuntu (including WSL), install
the Noto core and CJK fonts and refresh the font cache:

```sh
sudo apt install fonts-noto-core fonts-noto-cjk
fc-cache -f
```

The `pdg-unix-font` test skips when fonts covering Japanese, Chinese, Korean,
or Thai are missing. After building, rerun it from the repository root with
`./test/unit cpp:pdg-unix-font`; this test does not require a graphics display
or Xvfb.

Normal window tests use the current desktop and its default rendering driver;
no software-rendering override or `xvfb-run` is needed. Optional desktop-event
checks run in the same test applications with `PDG_TEST_DESKTOP_EVENTS=1`.
See [the test runner guide](test/README.md) for unattended X11 integration runs.

```sh
git clone --recurse-submodules git@github.com:ezavada/pdg.git pdg
cd pdg
./configure
make pdg
./test/unit
./test/ui
./test/demo
```

Run graphical tests in a desktop session, or use Xvfb for automated Linux checks.
For Emscripten browser builds and iOS, follow the platform commands in the
[testing guide](test/README.md).

For an existing checkout, initialize dependencies with
`git submodule update --init --recursive`. Build the Node addon with `make pdg-node`
(Windows: `.\make pdg-node`) before running `test/unit --node` or
`test/rigs`. See the [testing guide](test/README.md) for browser, iOS, headless,
performance, and tooling checks.
