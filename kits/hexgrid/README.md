<!--! \page kit_hexgrid Hex grid storage and transition kit -->

# Hex grid storage and transition kit

**Status: experimental / unstable.** Native packed tile and hex layers, shared grid composition, and these kit APIs and storage formats may change without backward compatibility.

## First use

From the repository root, install the shared compiler tooling once and build:

```sh
npm ci --prefix tools/typescript
npm run build --prefix kits/hexgrid
```

Save this as a JavaScript file at the repository root and run it with Node:

```js
const {HexMap} = require('./kits/hexgrid/dist/hexgrid/src/map');
const map = new HexMap();
map.set(-1, 2, 0); // Occupied cell with word zero; it is not a hole.
map.set(0, 2, 17);
const bytes = map.save();
const restored = HexMap.load(bytes);
console.log(restored.get(-1, 2)); // 0
console.log(restored.get(1, 2));  // undefined: a hole
```

`restored.upload(layer)` clears and repopulates an existing, configured native
HexLayer. Configure its layout, cell size and sheet encoding before uploading.
The saved cell stream does not configure artwork or create a layer.

## Storage and native projection

Native PDG supplies HexCoord/HexLayout and HexLayer rendering. This TypeScript kit
owns map cells and persistence without importing PDG or initializing graphics.
`HexMap` uses signed axial q/r coordinates, sparse 32x32 chunks, Uint16Array words
and a 128-byte occupancy mask. Word zero is an occupied cell; missing cells are holes.
Game metadata and sheet/layout configuration belong in the application's map envelope.

`HexMap.save()` writes a versioned HXM1 little-endian cell stream. Each chunk chooses
the smallest of raw (2176 bytes), sparse (4 bytes per occupied cell), or RLE (6 bytes
per run of equal consecutive occupied words). A full uniform chunk needs 6 payload
bytes plus its 16-byte descriptor. RLE preserves holes rather than filling gaps.
The file header is 8 bytes; q/r in descriptors address chunks, not individual cells.
The raw representation maps directly to native chunk storage with no per-cell pointers.

`HexMap.upload(layer)` replaces the native projection through one bulk upload per
chunk, including occupancy. Individual chunks validate before replacement; whole-map
upload is not transactional. `rawChunks()` exposes independent upload snapshots.

Loading validates chunk coordinates, lengths, codecs, duplicate chunks, overlapping
runs and reserved fields. Transform validity depends on the layer encoding and is
checked by native uploads; callback-only words remain opaque. Loading never rerolls
or regenerates cell contents. Resource references, random seeds and generator versions
should be stored by the owning map envelope, not inferred from cell words.

`transitions.ts` reexports the shared [transition template kit](../tilegrid/README.md).
It covers all 64 binary hex neighbor masks, with optional reuse reducing artwork to
14 rotated variants or 13 rotated/reflected variants. Both flat and pointy reflection
conventions match native rendering. Compose terrain types and details in LayerGroup
instead of enumerating every combined tile. Square/hex overlay grids need not share
cell dimensions; conservative native coverage currently optimizes aligned square
layers and matching hex footprints; mixed-resolution hex coverage awaits a
more general containment path.

Run `npm run check` here or `npm test` for shared packing and transition verification.
The first implementation includes storage/templates and the native projection; seeded
preset generation, a full editor and Tiled conversion remain separate work in the plans.
