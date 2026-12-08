<!--! \page kit_map_reader Mapview map reader -->

# Map reader

An editable, offline conversion pipeline for historical map scans. It emits a
small drawing vocabulary that PDG renders directly: rotated rectangles/squares,
a few simple polygons, pairs of road-edge polylines, selected area curves, and
positioned text strings. It does not turn printed letters into contour artwork.

The London recipe is for John Dower's **1862** sheet. Its upper-right exhibition
title, legend, scale and compass are excluded. The date drives the main map title.

## Run the London conversion

The reader is a development tool; its Python packages are not runtime dependencies
of the PDG demo or the standalone preview. Use Python **3.9–3.12** and a separate
environment. On this Mac, `/usr/bin/python3` provides a compatible Python:

```sh
/usr/bin/python3 -m venv /tmp/pdg-map-reader-env
/tmp/pdg-map-reader-env/bin/pip install -r kits/mapview/tools/map-reader/requirements.txt
/tmp/pdg-map-reader-env/bin/python kits/mapview/tools/map-reader/read-map.py convert \
  kits/mapview/profiles/london-1862.json \
  --out kits/mapview/assets/london-1862-drawing.json \
  --review /tmp/pdg-map-reader.html
open /tmp/pdg-map-reader.html
```

The recipe and source scan, not the output drawing, are the source of truth.
The converter checks the scan's dimensions and SHA-256. It prints counts by
primitive type, so a parameter change can be compared with the previous result.
`--review` is optional and produces a single offline HTML file containing the
source comparison and editable interpreted drawing.

## How the reader works

1. Crop the sheet and mask exclusion polygons. Legend lettering is never sent to
   the block or road detector.
2. Normalize paper/fold shading, blur fine engraving, and find dark urban regions.
   Distance peaks seed a watershed so neighbouring blocks can be separated.
3. Fit oriented rectangles, recognize near-squares, and inset them to preserve
   street gaps. A configurable budget permits a few valid, low-vertex irregular
   polygons. Further inset passes reduce overlapping fitted blocks. Water, parks
   and excluded regions cannot contain output blocks.
4. Outside dense urban blocks, pair approximately parallel Hough line segments.
   Require a plausible separation, overlap and bright road interior. Emit two
   joined offset polylines. Explicit source annotations cover principal streets
   and bridges and can be changed in the recipe.
5. Use reviewed area outlines for parks/water and selected source names as real
   text objects. Only explicitly curved areas can emit Bézier commands, and only
   for gentle bends; straight sections stay line segments.
6. Apply saved removals and feature overrides, regenerate road edges and bounds,
   and write `pdg.map-drawing/1` JSON. Runtime rendering needs no scan or OCR engine.

This is assisted reconstruction. Raster segmentation cannot reliably distinguish
every letter, hatch, road, railway or building in a low-resolution engraving.
Automatically detected blocks/outer road segments are proposals. London's
principal road paths, generalized Thames channel, parks and selected names are
editable source annotations, not automatically inferred semantic facts. Their
registration inherits the scan's approximate landmark fit. The drawing is a
cartographic generalization, not a street survey or a routable road graph.

## Review and edit

- Use the **Source** slider to compare the source scan with the drawing. Wheel
  zooms; drag empty space or Shift-drag to pan.
- Click a feature to edit its JSON. Text strings, angle, size, width, position,
  rectangle dimensions and polygon vertices remain editable. Drag selected
  features to reposition them. **Make rectangle** changes a selected block to an
  axis-aligned rectangle; its angle can then be edited.
- **Add text** takes one click. New roads, rectangles and exclusions take two
  clicks. A road's editable `points` can contain further bends; the converter
  regenerates both edges from the centerline and width.
- **Save recipe** preserves labels, annotations, additions, removals and overrides.
  Save it at the original profile location so relative source/registration paths
  resolve, then rerun `convert` to repeat detection. Detector settings are edited
  in the recipe's `reader` object.
- **Save drawing** exports current geometry directly, useful for immediate PDG
  review. Use the recipe for edits that must survive regeneration. Detection IDs
  derive from geometry; changing source/detection settings can change IDs and
  requires reviewing earlier overrides.

## Start another map

```sh
/tmp/pdg-map-reader-env/bin/python kits/mapview/tools/map-reader/read-map.py init \
  /path/to/another-map.png --profile /path/to/another-map.json \
  --title 'Another town' --date 1844
/tmp/pdg-map-reader-env/bin/python kits/mapview/tools/map-reader/read-map.py convert \
  /path/to/another-map.json --out /path/to/another-map-drawing.json \
  --review /tmp/another-map-reader.html
```

Supported image decoding comes from OpenCV. The review page embeds JPEG/PNG/WebP
sources directly and makes a PNG preview for other decodable formats, including
TIFF. The original source is unchanged.

Set the crop, exclusions, thresholds, block sizes and road criteria for the new
sheet. Add/correct text and named areas in the review editor. The default detector
is tuned to London's gray block hatching; other drawing styles need different
settings. All settings are in `defaults.json` / the recipe, while the stages are
plain functions in `read-map.py` and `geometry.py`.

## Optional text recognition

OCR is a separate **candidate** step. It never publishes guessed names. The
London drawing uses explicit source-name annotations because whole-sheet OCR
failed to recover the small street lettering reliably. Exclusion/crop masks also
remove OCR candidates from the discarded legend and margins.

On macOS with Xcode command-line tools, Apple Vision runs on-device:

```sh
/tmp/pdg-map-reader-env/bin/python kits/mapview/tools/map-reader/read-map.py ocr \
  kits/mapview/profiles/london-1862.json --backend vision --out /tmp/london-text.json
```

For another platform, install the Tesseract CLI separately and use
`--backend tesseract`. Import the candidates JSON in the review page; confirm a
candidate against the scan before using its text, then correct its placement.
Neither OCR engine is needed for ordinary recipe regeneration or for PDG.

## Drawing and geographic registration

A drawing uses source-pixel coordinates, with x right and y down:

| Collection | Geometry |
| --- | --- |
| `blocks` | `kind`, `center`, `size`, `angle` for rectangles/squares; `points` for all shapes |
| `roads` | Editable centerline `points`, `width`, and two generated `edges` arrays; optional `bridge` |
| `areas` | Reviewed `points`; generated `M/L/C/Z` commands for water/park fills |
| `labels` | Unicode `text`, `position`, angle in degrees, source `size`, kind, priority, minimum zoom |
| `exclude` | Closed exclusion polygon points and reason |

Rectangles and polygons also have conservative bounds for runtime culling.
`date`, `title`, `credit`, source checksum and summary statistics travel with the
output. `MapDrawing` in `src/map-drawing.js` applies the registration, culls and
projects geometry, samples the selected curves and draws text through the painter.
The PDG painter uses `Port.drawText` and rotated Attributes for labels. No glyph
outline paths, raster tiles or image decoder are used by that layer.

To put a new drawing on the geographic map, supply a registration descriptor with
an origin and at least three non-collinear scan-pixel / geographic control pairs.
`assets/london-1862.json` illustrates the descriptor. Fit or check any descriptor:

```sh
node kits/mapview/tools/map-reader/register.cjs /path/registration.json
node kits/mapview/tools/map-reader/register.cjs /path/registration.json --check
```

The fitter assumes a local map in spherical azimuthal equidistant space. Global
charts can require a different registration transform.

Pass that descriptor and the drawing to `new MapDrawing(registration,drawing)`.
Keep enough independent controls to assess positional accuracy; fitted residuals
alone do not measure map accuracy.

## Checks

```sh
/tmp/pdg-map-reader-env/bin/python kits/mapview/tools/map-reader/test_reader.py
node kits/mapview/test/mapview.cjs
node kits/mapview/test/review.cjs
./pdg kits/mapview/demo.js --smoke
```

Reader checks include a different synthetic scan initialized through the CLI,
automatically detected parallel roads, source integrity, saved corrections,
London regeneration, exclusions and the absence of blocks in water/parks.
