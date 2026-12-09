<!--! \page kit_mapview Mapview kit -->

# Mapview kit

Experimental, reusable map camera and vector atlas renderer for PDG 1.3. The
overview is Mercator; zooming in smoothly blends into a camera-centered,
spherical azimuthal equidistant projection. The included original atlas style
uses parchment, coastal washes, engraved rules and mountain hachures over
bundled public-domain Natural Earth coastlines. It works offline.

Run from the PDG repository root:

```sh
./pdg kits/mapview/demo.js
```

The native demo uses PDG Ports, Polygons, Attributes, text and offscreen images.
A dependency-free browser preview uses the same camera, input, coastlines and
atlas code through a Canvas painter:

```sh
node kits/mapview/tools/preview.cjs /tmp/pdg-mapview.html
open /tmp/pdg-mapview.html
```

The browser preview is an inspection tool; it does not exercise PDG's browser
backend. No application framework, Flecs, Godot or AE session is required.

## Navigation

- Drag the map to grab/pan. Releasing a moving drag gives a short, decaying coast.
  A stationary click or cancelled gesture does not start inertia.
- Wheel/trackpad scroll zooms around the location under the cursor. Repeated
  wheel input accumulates into one smooth zoom target. Double-click zooms in.
- Shift + wheel pans; arrow keys pan; `+`/`-` zoom at the center; Home or `R`
  returns to the world. Escape closes the native demo.
- Two captured contacts pan and pinch around their centroid. Browser pointer
  capture and PDG touch contact IDs feed the same interaction controller.
- World, Europe, Pacific, High latitude, North Pole, South Pole and London 1862 presets exercise overview,
  blended, dateline, local and street-scale views. Presets switch immediately; ordinary wheel
  zoom animates. Resize retains the geographic center and zoom.

Coordinates under the pointer, a center scale bar and a projection gauge expose
what the camera is doing. The scale bar is the ground scale **at the center**.

`G` toggles the kilometre grid and `L` toggles the labeled latitude/longitude
graticule. These shortcuts help inspect the vector street artwork.
Grids begin enabled; changing them retains the camera position.

## Geographic and kilometre grids

Latitude/longitude lines have separate adaptive angular intervals and labels
with N/S/E/W suffixes. Intervals never go below **½°**; close views can therefore
contain no angular rules. The independent metric grid remains available. Their curves are sampled through the actual camera
projection. Equal angular cells are not square on the ground at high latitudes:
longitude intervals become shorter toward the poles. Curvature is visible at
regional scale and becomes almost straight locally; zoom does not make a
constant-degree grid into a kilometre grid.

Once 1 km is at least about 33 pixels, a separate WGS84 metric grid appears:
UTM from 80°S to 84°N, and UPS in the polar caps. Darker
lines are spaced by **1,000 projected metres**, with easting/northing labels and
a zone caption. At closer zoom, lighter **100 m** subdivisions are added. UTM
zone selection includes Norway/Svalbard exceptions; its zone and hemisphere are
shown explicitly. Polar views show UPS North or UPS South instead. Grid coordinates stay tied to geography as the camera pans.
These are standard projected metre squares, approximately 1 km on the ground;
UTM's scale factor and the camera's spherical Earth model introduce small ground
scale differences. They are not a survey-grade ellipsoidal measurement overlay.

`src/utm.js` and `src/ups.js` are independent of the camera projection. Its reference values and
the existing spherical AE transform are checked against **PROJ 9.8.1**, generated
using pyproj 3.8.0 outside the kit. PROJ/pyproj are not runtime dependencies.
The tests also check locally square kilometre cells at 51.5°, 75°, 78°, 85° and
89.99° and at both poles. UPS uses its standard 0.994 scale factor.

## London, 1862

The London preset opens a semantic drawing read from John Dower's street map,
published in the *Illustrated London News*, 24 May **1862**. The original Wellcome
scan remains the conversion source. The demo loads structured drawing JSON:
mostly rectangles and squares for blocks, a few simple irregular polygons,
parallel road-edge polylines and positioned native text for selected street,
river, park, district and landmark names. The exhibition title/legend, scale and
compass in the source's upper-right corner are omitted. The main chart title
uses the sheet date; a local London view reads **London · 1862**.

Only the Thames area uses selected Bézier segments for its bends. Blocks and
roads use straight segments. PDG draws polygons, lines and `Port.drawText` with
rotated Attributes; labels are not traced glyph outlines. The browser inspection
painter uses the same geometry/text. Neither runtime loads the source JPEG.

The reusable [map reader](tools/map-reader/README.md) detects urban blocks and
outer parallel road segments, applies an editable recipe, and produces a local
source-comparison editor. It supports adding/moving shapes and text, editing
feature JSON, and saving a recipe for regeneration or exporting a drawing.
London's selected names, principal roads, generalized river and parks are explicit
source annotations. Optional OCR produces review candidates; small historical
lettering is not reliably recovered automatically. The drawing remains a
cartographic generalization.

Detail appears from zoom 8; London opens at 14 and the camera allows zoom 15.
Use `G`/`L` for an unobstructed view. Run the reader, inspect its output and apply
it to other scans using the commands in its README.
The affine geographic placement uses six manually picked landmarks. Its RMS
fit residual is **94.7 m**, with the largest control residual about 155 m.
That describes agreement with these controls, not independently verified street
accuracy. Historic drafting, scan distortion and approximate picks remain.
The measuring grid has its own WGS84 reference; it does not certify distances
printed on this historical sheet. Full provenance, control points and a repeatable
fit command are in [assets/README.md](assets/README.md).

## Reuse

```js
const {MapCamera, Atlas, MapInteraction} = require('./kits/mapview');
const world = require('./kits/mapview/assets/world.json');
const {createPDGPainter} = require('./kits/mapview/src/pdg-painter');

const camera = new MapCamera({width: 1000, height: 700});
const atlas = new Atlas(world);
const input = new MapInteraction(camera);
const painter = createPDGPainter(pdg, port);
// On updates: camera.tick(elapsedMilliseconds).
// In this Port's draw event (viewport dimensions must match):
atlas.draw(painter, camera);
const symbolPoint = camera.project({lon: 2.35, lat: 48.86});
const pickedLocation = camera.unproject({x: 500, y: 350});
// Release adapter-owned attributes/font when disposing the view:
// painter.dispose();
```

`MapCamera`, `MapInteraction`, projection math and geometry have no PDG dependency.
All times passed to input and `tick` are milliseconds from the same monotonic
clock. Geographic coordinates are degrees, screen coordinates are viewport-local
pixels. Call `setViewport(width,height)` on resize and `setView({lon,lat},zoom)`
for a direct camera move. `project()` returns `null` at the ambiguous antipode;
`unproject()` returns `null` outside the supported geographic domain. Picking
longitudes may be unwrapped; `projection.wrap()` normalizes them for storage.

`Atlas.draw(painter,camera)` accepts a small painter interface (`rect`, `polygon`,
`line`, `circle`, `text`, `viewport`); the supplied PDG painter implements it.
`line` optionally accepts opacity as its fourth argument. `MapDrawing` accepts
a geographic registration descriptor and a `pdg.map-drawing/1` object; supply the
instance as `detailLayer`. It uses `polygon`, `line`, `rect`, and `text`. Text takes
an optional eighth argument, rotation in radians; optional `measureText` improves
label collision handling. The native and browser painters implement both.
The atlas draws detail labels after the measuring grid. No Python, OCR engine,
source scan or tracing library is required at runtime.
Options `graticule:false` and `metricGrid:false`
hide the respective grids. Repaint cached images when those options change.
`viewport` clips and translates temporarily, restoring both on return. The native
demo caches the map as an offscreen image until `camera.revision` changes,
keeping idle redraws cheap. Camera fields should be changed through methods so
geometry/image caches are invalidated.

The map kit deliberately has no replication or force model. Future blue/green/red
symbols, labels and hit tests should use `camera.project()`/`unproject()` over
the same camera, fed by a separate authorized client-state adapter. A Flecs
world or an ordinary unit store can sit behind that interface. Selection and
order gestures can be layered over `MapInteraction`; there is no force placement,
tree, admin UI, simulation or server connection in this kit.

## Projection contract and limits

Zoom is logarithmic: one unit doubles pixel scale. Defaults are 0–15; the blend
uses smoothstep from zoom 1.5 to 4.5. These are constructor options
`minZoom`, `maxZoom`, `blendStart`, `blendEnd`. The blend has zero slope at both
ends. Both the forward transform and numerical inverse use the blended
projection, rather than crossfading two images.

Mercator coordinates are centered on the camera. AE coordinates are scaled by
`sec(min(abs(centerLatitude),80°))` before interpolation. This matches Mercator's
local derivative through 80° and keeps scale finite at the poles. At full AE the camera's `metersPerPixel` converts
distance from the center into spherical great-circle distance. AE preserves
distance and bearing **from its center**, not all distances/areas throughout
the map; it is not an equal-area projection. See [PROJ's AE reference](https://proj.org/en/stable/operations/projections/aeqd.html).

The Earth radius is 6,371,008.8 m. This is a spherical viewing prototype, not an
ellipsoidal geodesic or surveying tool. Mercator's geographic cutoff is
±85.05112878° and its camera centers stop at ±80°. During the zoom transition,
the camera latitude limit opens smoothly to **±90°**. Full AE includes the actual
poles and supports dragging through them; physical tangent-plane camera updates
avoid the longitude singularity. A reference meridian stabilizes orientation
within the polar caps, so the compass is marked POLAR at the pole. The scale bar
continues to show center ground scale. Zooming back to Mercator moves the center
back inside its valid domain; an exact pole cannot stay under an off-center cursor
in that overview. The ambiguous antipode is excluded. Longitude wraps; clipped
copies of land cross the dateline. At the overview, the one-world chart is
letterboxed horizontally where necessary. Input pauses and giant frame gaps
are bounded to avoid a large animation jump.

Coastlines switch from 1:110m to 1:50m above zoom 2. Their geographic fidelity
does not increase beyond that. London is the first higher-detail area; other
places retain simplified coastlines at deep zoom. Later tile/vector layers can
use the same camera. Mountain glyphs are suppressed if their entire footprint
and stroke margin do not lie on land, including beside narrow bays and lakes.
There is no terrain, satellite imagery, spatial picking index, user-controlled bearing
rotation or camera tilt in this first version. Mountain marks disappear at zoom 4.

## Verification

```sh
node kits/mapview/test/mapview.cjs
node kits/mapview/test/review.cjs
./pdg kits/mapview/demo.js --smoke
# Also save native pixel readbacks outside the repository:
./pdg kits/mapview/demo.js --smoke --capture=/tmp/pdg-mapview-native
```

The 22 camera/renderer checks cover known Mercator values, AE radial distances/bearings,
thousands of forward/inverse round trips, cursor anchoring throughout the blend,
wrapped drag anchors, bounded inertia, wheel accumulation, pinch, keyboard,
clipping, real coastlines, resize, invalid configuration and bounded native attribute caching.
Editor checks cover manual blocks, detected-feature overrides and road-edge bounds. The native smoke
test renders all seven presets plus northern and polar kilometre-grid views into actual
PDG offscreen Ports, checks readback pixels, and exercises the demo's
zoom/pan/reset path. Reader checks cover reproduction of the London drawing, omitted legend regions,
blocks outside water/parks, use on a second synthetic map and persisted edits.
Native smoke checks exercise semantic blocks, paired road lines and embedded text. Physical mouse/trackpad
feel and real-device touch remain manual acceptance checks.

Source and license provenance for geography: [assets/README.md](assets/README.md).
