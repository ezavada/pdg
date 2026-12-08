Pixel Dust Game Engine Node Plugin
==================================

The Pixel Dust Game Engine (PDG) is an open source, professional quality 
2D game engine. It provides system independent abstractions of common 
elements needed by game developers. 

This is the node.js plugin portion of it for game servers. 


Features
--------
- integrated with Node.js
- high performance Javascript via Google's V8 engine
- event driven
- cross platform
- 2D OpenGL hardware accelerated graphics
- resource and file management
- user input handling
- timers
- networking
- sound
- animation including jQuery-like easing functions
- sprites
- work directly with Spriter files
- tile based maps
- physics support using Chipmunk Physics
- works with node inspector for Javascript debugging
- interactive Javascript console mode


Design Goals
------------

PDG is focused on making a broad array of capabilities available to developers 
regardless of the OS platform they are targeting. Currently it works on Mac OS X, 
Windows, and iOS. The server side Node.js plugin works on Linux and Mac OS X.

The PDG API is designed to make simple things easy to do, without adding undue 
complexity to more complicated problems.


Node Plugin
-----------

When building this package from pdg-devel, `VERSION` is the source of the npm
package version and native `process.versions.pdg` value. The source-copy scripts
stamp the staged `package.json` before packing, and node-gyp reads the staged
`VERSION` when compiling. `npm test` checks that all three agree.

The Windows repository helper creates an architecture-scoped `node-sdk` view
under the Node module build directory. It shares the source headers and cached
libraries, and regenerates the import library from the exact built `node.exe`.
This supplies node-gyp's expected layout without writing build outputs into the
Node source submodule or depending on intermediate files omitted from its cache.
Addon installation disables Node's inherited profile-guided optimization flags:
official Node's private profiling data is not distributed with its headers.
Windows addons resolve V8 platform functions through node-gyp's Node import
library, without requiring private static archives from a Node source build.

The node plugin version is aimed at game servers, so it leaves out the graphics
and sound systems. However, it still includes all the Sprite and Physics capabilities
for server side simulation.

On macOS, the native WebTransport build uses Node 26's macOS 13.5 deployment
target. If you build the addon for a different minimum macOS version, set
`MACOSX_DEPLOYMENT_TARGET` to that same version for the WebTransport build.

WebTransport uses PDG's shared nlohmann JSON header in `deps/nlohmann`.
Its dependency preparation downloads Picoquic and Picotls. WebTransport reuses
Node's OpenSSL headers and exported symbols without linking a second OpenSSL.
Set `PDG_WEBTRANSPORT_CRYPTO=mbedtls` to download and compile the Mbed TLS
fallback instead; the same choice controls source preparation and node-gyp.


Documentation
-------------

Man Pages are included, and more API documentation can be found at:

http://ezavada.com/pdg/javascript/html/
