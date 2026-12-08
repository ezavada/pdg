# PDG with TypeScript

TypeScript is a supported PDG application language. Compile applications to
JavaScript and run them with the same native, Node, browser or iOS host used by
JavaScript applications. Engine declarations come from the source-owned IDL;
the separate TypeScript MVC framework lives beside the C++ and JavaScript peers.
Direct execution of `.ts` files is not required.

## Build and check

```sh
npm ci --prefix tools/typescript --ignore-scripts
npm run build --prefix tools/typescript
npm test --prefix tools/typescript
npm run docs --prefix tools/typescript
```

Documentation generation needs Doxygen and Python 3. On Windows, the Python
command defaults to `python`; elsewhere it defaults to `python3`. Override it
with `PDG_DOCS_PYTHON` when needed.

The locked tooling workspace includes Acorn for parsing interface metadata.
These checks and documentation builds do not require the Node source submodule.

The build produces:

- `types/index.d.ts`: the captured desktop GUI development inventory.
- `types/{native,node,browser,ios}/`: release declarations and coverage reports.
- `types/inventories/`: compact captures of exports and instance/static members.
- `build/typescript/mvc-app`: compiled MVC modules, declarations and source maps.
- `build/typescript/{native,node,browser,ios}`: relocatable runtime distributions.
- `build/typescript/package`: the development declaration/MVC distribution.
- `docs/typescript/html`: the TypeDoc reference, from the documentation command.

There are two API profiles: **headless** and **GUI**. Runtime captures select the
currently available subset of a profile, including prototype members and event
payloads. Node is headless; native desktop, browser and iOS are GUI hosts.
Browser and iOS provide network clients, without NetServer. Differences in
current backend support remain visible in coverage reports rather than becoming
permanent new public profiles. Only native/Node declarations require Node types;
browser/iOS declarations and MVC consumers compile without them.

## Engine imports and release packages

The Node release package supplies automatic root types and the existing runtime
entry point:

```ts
import pdg = require('pdg');
const position = new pdg.Point(32, 48);
```

Its manifest declares the pinned Node type dependency. Existing deep runtime
imports remain available; `pdg/lib/pdg` also has a declaration entry. Node packages
exclude the compiled TypeScript MVC implementation.

Native and browser release archives include `types/`, `mvc-app/`, and `examples/`.
Map the existing engine import to the declarations beside the runtime:

```json
{
  "compilerOptions": {
    "target": "ES2022",
    "module": "CommonJS",
    "strict": true,
    "paths": { "pdg": ["./types/index.d.ts"] },
    "outDir": "./build/my-game"
  }
}
```

Adjust paths relative to the project's tsconfig. In a checkout select
`types/native/index.d.ts`, `types/node/index.d.ts`, `types/browser/index.d.ts` or
`types/ios/index.d.ts`. A compiler mapping changes type resolution; it does not
rewrite runtime imports. Native/Node consumers using a standalone mapping must
install `@types/node`; packaged manifests declare that dependency.

Desktop release staging captures the staged executable's actual inventory.
The shared release staging tool is also available for iOS app resources:

```sh
node tools/typescript/stage.js ios /path/to/app/resources
```

The iOS test app copies built TypeScript modules and its iOS declarations into
`typescript/` when TypeScript has been built. Its repeatable launcher is below.
The distribution root is type-only; load the engine through its real host.

Host development utilities are an explicit augmentation, separate from the
portable engine contract:

```ts
import 'pdg/types/host';
import pdg = require('pdg');
pdg.openConsole();
```

Use the corresponding `host` entry beside standalone declarations for native
applications. The augmentation has an empty JavaScript entry, so a side-effect
import is safe. Browser/iOS augmentations provide no host debugging utilities.

Native C++ base parameters use `NativeInstance<T>` to accept derived wrappers.
A host can expose fewer methods on a derived JavaScript prototype than on its
C++ base; this does not prevent passing that wrapper to a native base parameter.
Concrete instance declarations continue to expose only their captured members.

## MVC and executable examples

Initialize a graphical PDG runtime before loading MVC modules. Headless loading
fails with a specific error. Import individual classes from the compiled directory:

```ts
import { Application } from './mvc-app/Application';
import { Controller } from './mvc-app/Controller';
import { Button } from './mvc-app/Button';
```

The barrel retains namespaces such as `framework.View.View`. Views extend
AnimatedAttributes; fluent animation calls preserve the concrete subclass.
Controllers register views with `addView(view, id)`, advance animation during
PortDraw, and release subscriptions and views in `destroy()`. Durations use
seconds. The controls include Unicode editing, selection, clipboard shortcuts,
undo/redo and animated caret blinking alongside buttons, lists, scrolling views,
popup menus, dialogs and modal/touch controllers.

The [executable screen](examples/runtime-screen.ts) returns a screen with an
idempotent `dispose()` that releases its controller and application subscriptions.
The [animation example](examples/animation.ts) and all TypeScript examples compile
under the strict consumer checks.

Run the compiled screen with a native release:

```sh
pdg examples/runtime-screen-main.js
```

For a browser release, serve the archive over HTTP and open
`examples/browser-screen.html`. It loads `libpdg.js`, then the compiled
`mvc-app/browser.js` CommonJS bundle after PDG is ready. The bundle exposes
`PDGTypeScriptMVC` and `PDGTypeScriptExamples`; it requires no Node globals.
In a checkout, the same page is in `build/typescript/browser/examples/`; pass
`?runtime=/build/wasm/wasm32/libpdg.js` when serving the repository root.
Add `&automated=1` to run the example's input/cleanup smoke check.

On iOS, after building TypeScript:

```sh
./test/ios --typescript-screen
```

The launcher loads `typescript/examples/runtime-screen-main` from the app bundle
through the existing JavaScriptCore module loader after initializing PDG.

## Game kits

The public source repository also includes experimental TypeScript tilegrid and
hexgrid kits and CommonJS planets, mapview and lip-sync kits. Start with
`kits/README.md` in a source checkout or the
{@link !game_kits | Game kits catalog} in the bundled
reference. The catalog links the complete guides and lists compiler commands,
module paths and runtime requirements. Kits export their own APIs; they are not
part of the engine declaration package or installed by the `pdg` npm package.

## Runtime and package verification

```sh
PDG_MVC_MODULE="$PWD/build/typescript/mvc-app" ./test/unit typescript_contracts mvc-app mvc_animation mvc_typescript
PDG_MVC_MODULE=typescript ./test/unit --web --no-build --automated typescript_contracts mvc-app mvc_animation mvc_typescript
SIMCTL_CHILD_PDG_MVC_MODULE=../typescript/mvc-app ./test/ios typescript_contracts mvc-app mvc_animation mvc_typescript
npm run test:package --prefix tools/typescript
```

The last command needs a built Node addon and its matching Node executable
(`tools/node`, or `PDG_NODE`). It packs an actual npm tarball, unpacks it outside
the repository, checks automatic root/deep type resolution, and loads the real
addon. `npm test` independently checks strict external consumers for all four
runtime distributions, rejecting unavailable GUI/server/host APIs and checking
external type dependencies. Behavioral tests cover input, focus, modal dialogs,
scrolling, animation, drawing, resize notification and cleanup. Compilation and
behavioral results are distinct from visual review; inspect the screen in each
host when reviewing appearance.

To refresh availability after a backend changes, capture metadata with that host
and turn it into a compact manifest:

```sh
pdg tools/typescript/capture.js /tmp/native-inventory.json
node tools/typescript/profiles.js --capture /tmp/native-inventory.json
npm run build --prefix tools/typescript
```

`typescript_contracts` exposes the browser inventory in its HTML result and can
emit an iOS inventory in numbered log chunks with
`SIMCTL_CHILD_PDG_TYPESCRIPT_CAPTURE=1`. Source metadata, manifests and emitted
coverage distinguish unavailable APIs from incomplete contracts; incomplete
contracts fail closed rather than becoming `any`.

## Documentation

TypeDoc imports Doxygen XML descriptions, parameter/return prose, examples,
behavioral notes and ownership warnings. Inherited methods use their authored
base descriptions. Overload identity includes parameter names and types;
ambiguous matches fail, and missing matches are recorded in
`build/typescript/docs/prose-coverage.json`. Methods without authored extended
prose keep their IDL comments. Record types, aliases and unions are grouped under
**Structured Data Types**. C++ and JavaScript Doxygen remain independent references,
and `tools/build-docs.sh` packages all three sites.

## Binary data

Binary script interfaces use `Uint8Array` (the generated `ByteArray` alias),
including Node `Buffer` subclasses. JavaScript strings remain text; they are
not accepted by `serialize_mem()`, `sizeof_mem()`, `setDataPtr()`,
`loadMapData()`, or `binaryDump()` as byte containers.

```ts
const writer = new pdg.Serializer();
writer.serialize_mem(new Uint8Array([0, 128, 255]));
const packet = writer.getDataPtr().getData();
const reader = new pdg.Deserializer();
reader.setDataPtr(packet);
const payload: Uint8Array = reader.deserialize_mem().getData();
```

`MemBlock.getData()` and `getBytes()` return independent copies.
`ResourceManager.getResource()` returns an owned Uint8Array or `false`.
`Deserializer.setDataPtr(array)` takes an owned snapshot of the array's visible
bytes; later source changes do not affect the reader. Passing a MemBlock instead
retains the borrowing behavior: keep its owner alive and storage unchanged.
Array offsets and lengths are honored. Detached/shared arrays are unsupported;
use an ordinary attached Uint8Array for these operations.

Existing binary-string callers must supply bytes explicitly. Decode resource
bytes as UTF-8 only when consuming a text resource, rather than using a string
to transport binary data. `MemBlock.toBuffer()` has been removed. When a Node API
requires a Buffer, share the owned snapshot to avoid an additional payload copy:

```ts
const bytes = block.getData();
const buffer = Buffer.from(bytes.buffer, bytes.byteOffset, bytes.byteLength);
```

The shorter `Buffer.from(block.getData())` copies the full payload **twice**:
once into the Uint8Array and again into the Buffer. It uses additional memory
and copy time. The shared-view form copies only once; mutations are shared
between `bytes` and `buffer`, while the original MemBlock remains unchanged.
