<!--! \page kit_tilegrid Tile grid transition kit -->

# Tile grid transition kit

**Status: experimental / unstable.** Native packed tile and hex layers, shared grid composition, and these kit APIs and storage formats may change without backward compatibility.

Binary terrain transitions for composited PDG layers. Use a coarse ocean/background
layer, a finer coastline overlay and separate terrain-detail layers in one native
LayerGroup. Source artwork size and world cell size are independent. Avoid baking
all terrain/detail combinations into one catalog.

## First use

From the repository root, install the shared compiler tooling once and build:

```sh
npm ci --prefix tools/typescript
npm run build --prefix kits/tilegrid
```

Save this as a JavaScript file at the repository root and run it with Node:

```js
const {createTransitionTemplate} = require('./kits/tilegrid/dist/tilegrid/src/transitions');
const {autotile} = require('./kits/tilegrid/dist/tilegrid/src/autotile');
const template = createTransitionTemplate('square-blob', 'rotation-flip');
const cells = autotile([
    {q: 0, r: 0, userData: 3},
    {q: 1, r: 0, userData: 3}
], template);
console.log(cells); // Two {q, r, word} records; userData survives in the word.
```

To display these words, configure a native TileLayer with the matching 8x8 sheet
encoding and rasterized template artwork, then pass each record to
`layer.setGridCell(q, r, word)`. Computation alone needs no PDG runtime.

## Templates and verification

Run `npm test` here to compile and exhaustively check mask transforms, shared edges
and hex-map packing. Run `npm run templates` to write SVG sheets, labeled artist
guides and JSON lookup tables to `/private/tmp/pdg-transition-templates` (or pass an
output directory directly to `node tools/templates.cjs`). Generated files and `dist`
are build artifacts. The kit uses the compiler in `tools/typescript`.

| Template | No transforms | Rotation | Flips | Rotation and flips |
|---|---:|---:|---:|---:|
| Square edge ports | 16 | 6 | 9 | 6 |
| Square blob with concave corners | 47 | 15 | 20 | 14 |
| Hex neighbor transitions | 64 | 14 | 24 | 13 |

`autotile(cells, template)` computes neighbor masks for a foreground overlay and
produces cell words while preserving supplied user data. Edits should retile the
changed cell and its neighbors; terrain layers remain independently composited.

All templates fit the default 8x8 index grid. JSON `lookup[mask].word` contains the
slot plus native high rotation/flip bits. OR application data into the remaining
middle bits. Rotation/reflection reuse is optional: directional lighting, lettering
and asymmetric textures should use the full sheet. Hex templates support both flat
and pointy layouts with orientation-specific reflection tables.

Square edge bits run clockwise E,S,W,N. Blob bits run E,SE,S,SW,W,NW,N,NE;
diagonals only count when both adjoining side neighbors match. Hex bits use native
axial directions `(1,0),(0,1),(-1,1),(-1,0),(0,-1),(1,-1)`.

The central cell is the foreground terrain; mask bits indicate matching neighbors.
Sheets are transparent overlays with rounded interior contours and shared boundary
coverage intervals. Artist replacements must preserve those intervals. Square edge
mode fixes corners to background; use the 47-slot blob template to fill uniform
regions without artificial vertex holes. Hex corner coverage uses the three terrain
cells meeting at a vertex. These are exhaustive **binary** cases; multiple terrain
materials, roads/rivers and elevation transitions should compose separate overlays
or define additional template families. Neighbor masks alone do not describe every
possible multi-material junction.

`*-sheet.svg` contains artwork only; `*-guide.svg` includes labels and seam guides.
Rasterize a sheet at its declared power-of-two source size before passing its image
to `defineGridSheet()`. The kit does not add a runtime SVG renderer. Source tile
rectangles are independent of the hex's world proportions; hex sheets use the
normalized native hex source rectangle. Unused sheet slots are transparent.
