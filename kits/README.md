<!--! \page game_kits Game kits -->

# Game kits

The public PDG 1.3 source repository includes five reusable JavaScript or
TypeScript kits. They build on the engine rather than adding native C++ API
classes. Their APIs and asset/storage formats are experimental and may change.

| Kit | What it provides | Runtime and entry point |
| --- | --- | --- |
| <span class="kit-name">[Tilegrid](tilegrid/README.md)</span> | Binary square/hex terrain transitions, symmetry lookup, autotiling and artist templates | TypeScript source; compile before loading `kits/tilegrid/dist/tilegrid/src/transitions.js` and `autotile.js`. Pure computation works in Node. |
| <span class="kit-name">[Hexgrid](hexgrid/README.md)</span> | Sparse axial cell storage, HXM1 persistence and bulk native-layer upload | TypeScript source; compile before loading `kits/hexgrid/dist/hexgrid/src/map.js`. Storage works in Node; upload needs a configured PDG HexLayer. |
| <span class="kit-name">[Planets](planets/README.md)</span> | Seeded, unlit planet/moon material textures and saved generator descriptors | CommonJS: `require('./kits/planets')`. Sampling works in Node; painting textures needs a graphics-enabled PDG runtime. |
| <span class="kit-name">[Mapview](mapview/README.md)</span> | A map camera, interaction controller, vector atlas and historical-map reader | CommonJS: `require('./kits/mapview')`. Camera/math work in Node; the native demo needs graphics. A separate Canvas preview is included. |
| <span class="kit-name">[Lip-sync](lipsync/README.md)</span> | Phoneme timing, configurable character mouths, four visual styles and an IPA pose reference | CommonJS submodules, including `kits/lipsync/src/track.js` and `src/mouths.js`. The inspector needs native PDG graphics and sound. |

## Obtaining and loading the kits

Use the public repository's `kits/` directory. Desktop/browser engine archives
and the `pdg` npm engine package do not automatically install these source kits.
The kit package manifests are private workspace manifests, not published npm
packages. Paths below assume a script saved at the repository root; a relative
`require()` is resolved from the script's directory, not the shell's directory.

For the two TypeScript kits, install the locked documentation/compiler tooling
once, then build the kit you use:

```sh
npm ci --prefix tools/typescript
npm run build --prefix kits/tilegrid
npm run build --prefix kits/hexgrid
```

Both builds compile the shared tilegrid/hexgrid sources. Each has its own
`dist/` directory; the guides show the correct emitted paths. These are separate
modules, not properties on `pdg`. For TypeScript applications, the kit sources
export their own types; the engine's `types/` declarations do not declare a kit API.

The JavaScript kits use CommonJS and can be loaded without a kit build. Browser
applications need to bundle or adapt those modules and supply a compatible PDG
backend where the kit supports one. The included Node checks and Canvas previews
are not evidence that every graphical kit runs on every PDG host.

## First use and checks

Start with the linked guide for the kit's setup, examples, options and cleanup.
These checks run without opening a native PDG window:

```sh
npm test --prefix kits/tilegrid
npm run check --prefix kits/hexgrid
npm test --prefix kits/planets
npm test --prefix kits/mapview
npm test --prefix kits/lipsync
```

For the interactive native demos, run these commands from the repository root
with a graphics-enabled `pdg` executable. Lip-sync also requires sound:

```sh
./pdg kits/mapview/demo.js
./pdg kits/lipsync/demo.js
```

The lip-sync guide's JavaScript reuse snippets are intended for a script inside
`kits/lipsync/`; change their relative imports when putting them elsewhere.
Its bundled speech timing is estimated, not forced alignment. The map reader's
Python/OCR dependencies are optional conversion tools, not map runtime requirements.
Planet textures are material maps; rings, terrain geometry and atmospheric effects
are outside the kit. Tile/hex templates describe binary transitions, not every
multi-material junction.

## Reference material

Mapview includes [geographic provenance](mapview/assets/README.md) and a
[map-reader guide](mapview/tools/map-reader/README.md).
The lip-sync source directory includes the browser/print IPA pose chart, CSV and
JSON mappings, original IPA chart, individual pose images and asset provenance.
The documentation archive also bundles those reference assets for offline use.

<!--!
\htmlonly[block]
<p><a href="../../kits/lipsync/ipa-viseme-chart.html">Open the offline IPA pose chart</a>,
<a href="../../kits/lipsync/ipa-viseme-chart.pdf">printable PDF</a>, or
<a href="../../kits/lipsync/ipa-viseme-map.csv">CSV pose mapping</a>.</p>
\endhtmlonly
-->
