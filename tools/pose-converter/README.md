# Local illustration to PDG Drawing converter

This tool converts monochrome line-and-shade illustrations, including the peer
`v5-pose-library/dist/assets` collection, into editable PDG polygon drawings.
ImageMagick decodes the source locally; OpenCV separates ink, infers the figure
silhouette, removes ink from tone measurements, and traces polygons. No image
generation service is used and no source image is modified.

## Setup and conversion

Install ImageMagick 7 with your platform's package manager. Create an isolated
Python environment and install the two image analysis dependencies:

```sh
python3 -m venv build/pose-converter/venv
build/pose-converter/venv/bin/pip install -r tools/pose-converter/requirements.txt
```

On Windows, use `build/pose-converter/venv/Scripts/python.exe` and `pip.exe`.

Enable the optional native encoder in your existing PDG CMake build directory:

```sh
cmake -S . -B build/darwin/arm64/pdg -DPDG_BUILD_DRAWING_CONVERTER=ON
cmake --build build/darwin/arm64/pdg --target pdg-encode-drawing --parallel
build/pose-converter/venv/bin/python tools/pose-converter/convert.py \
  ../v5-pose-library/dist/assets \
  --output build/pose-converter/v5 \
  --encoder build/darwin/arm64/pdg/src/pdg-encode-drawing
```

Use your configured CMake directory and encoder executable location on other
platforms. The encoder also supports a PDG headless library build; decoding and
export do not open a graphics window. Without `--encoder`, the converter writes
the portable JSON drawing stream and SVGs only. `--preview` adds transparent PNG
previews; `--limit 5` is useful for tuning; `--recursive` preserves input directory
structure. PNG, JPEG, WebP, TIFF and BMP inputs are accepted; only the first frame
of multi-frame files is converted, with EXIF orientation applied.

Each source produces:

| File | Contents |
| --- | --- |
| `name.pdgdrawing` | Native `serializeDrawing()` stream, when an encoder is supplied |
| `name.drawing.json` | Portable versioned drawing stream for JS/native tooling, source hash, original canvas and extraction settings |
| `name.svg` | Combined vector preview with transparent exterior |
| `name.ink.svg` | Ink alone, with transparent interior and exterior |
| `name.png` | Optional combined PNG preview |
| `manifest.json` | Batch successes, polygon counts, canvas sizes and failures |

Native streams contain actual PDG `Drawing` polygon elements, not raster images
or SVG resources. Every native export is loaded again and checked for identical
element ordering, point coordinates, fill colors and absent strokes. The native
stream uses the existing PDG Drawing snapshot version and class tag; compatible
PDG runtimes must include Drawing snapshot support. JSON is a separate portable
format and is reconstructed by the JS loader below.

## Run the viewer

From the repository root:

```sh
tools/pose-converter/view
# Open a different converted directory or one drawing:
tools/pose-converter/view build/pose-converter/sample
tools/pose-converter/view build/pose-converter/sample/t-pose-000-v5-tank-yoga-shaded.drawing.json
```

The launcher works from any directory and defaults to this checkout's
`build/pose-converter/v5`. It uses the built `pdg` runtime; set `PDG_RUNTIME` to
select another GUI-enabled executable. On Windows use
`tools/pose-converter/view.ps1` with the same arguments.

The viewer reloads the JSON drawings into PDG and renders ink alone on the left
and the combined ink plus three cel tones on the right, using the same canvas
coordinates. Left/Right browse poses, B cycles backgrounds to inspect transparent
holes, and Escape quits. It discovers drawings in subdirectories too.
Click **Edit in Skrybble** or press **E** to open the current drawing directly in
Skrybble, with its editable polygons and original canvas. The viewer stays open.
It uses the viewer's PDG runtime and the sibling `skrybble` checkout; set
`SKRYBBLE_DIR` if Skrybble is installed elsewhere.

`--smoke` renders three frames and exits. For a check without opening a window:

```sh
tools/node tools/pose-converter/viewer.js --check
```

## Layering and extraction controls

Element order is light silhouette, midtone, shadow, then ink. This yields exactly
three cel-shading fill colors plus the ink color. Tone masks are cumulative and
clipped to the same silhouette, so outlines cover their edges and no independently
cropped layers can drift. Ink is filled polygon geometry that preserves varying
stroke thickness. Holes use doubled zero-area bridges and even-odd tessellation,
so they stay transparent over any background. All points remain in the original
image coordinate system, including original margins, with half-pixel precision.
The JSON canvas preserves the full image dimensions; `Drawing.getBounds()` returns
the artwork bounds, which may exclude those margins.

Defaults are tuned for dark ink and faint gray shading on a white page:

```sh
python tools/pose-converter/convert.py image.png --output drawings \
  --background-threshold 245 --ink-threshold 110 --ink-contrast 45 \
  --tones 245 225 --tolerance 0.5 \
  --palette '#ffffff' '#dedede' '#b0b0b0' '#202020' --preview
```

`--tones MID DARK` selects luminance boundaries, not output colors. Lowering
`--background-threshold` rejects more faint page noise. `--ink-threshold` finds
very dark marks; `--ink-contrast` also finds thin locally dark strokes. Increase
`--minimum-area` to remove more specks, or decrease `--tolerance` for more detailed
polygons. `--close-size` is an odd pixel kernel used to seal small outline gaps;
use `1` to disable closing when small openings must remain visible.

The extraction is configurable image analysis, not semantic anatomy recognition.
Faint strokes can resemble shade boundaries, dark filled materials can resemble
ink, and open silhouettes can lose white interior areas. Text, labels and other
illustrations can also be extracted; crop or mask such content before conversion.
The tool does not correct the pose/proportion differences noted in the source
library's `review.json`. Inspect vector previews and tune thresholds for a new
illustration style before converting a large collection.

## Reload in JavaScript

Ship `load-drawing.js` and the JSON stream with the app. No image tooling is needed
at runtime. The loader accepts a JSON string or an already parsed record:

```js
const pdg = require('pdg');
const fs = require('fs');
const { loadDrawing } = require('./load-drawing');
const drawing = loadDrawing(pdg, fs.readFileSync('pose.drawing.json', 'utf8'));
// In your draw handler:
port.drawDrawing(drawing, drawing.getBounds(), new pdg.Attributes());
```

For browser/embedded JS, load the helper as a script and call
`loadPolygonDrawing(pdg, jsonText)`. JSON `layers` also lets tooling recolor tones,
inspect polygon counts, or create separate ink/shading drawings before loading.

## Reload the native stream in C++

Link against PDG and include its existing Drawing snapshot declarations
(`src/sys/drawing-snapshot.h`; currently an internal header). Keep the returned
shared drawing handle alive while it is used:

```cpp
#include "pdg/sys/deserializer.h"
#include "pdg/sys/drawing.h"
#include "drawing-snapshot.h"
#include <fstream>
#include <iterator>
#include <vector>

std::ifstream file("pose.pdgdrawing", std::ios::binary);
std::vector<char> bytes((std::istreambuf_iterator<char>(file)), {});
pdg::Deserializer reader;
reader.setDataCopy(bytes.data(), bytes.size());
auto drawing = pdg::deserializeDrawing(&reader);
// Inside the application's draw handler:
port->drawDrawing(*drawing, drawing->getBounds(), pdg::Attributes());
```

Use `setDataCopy()` for vector/string buffers. The older pointer constructor and
`setDataPtr()` take ownership of a malloc buffer; passing a vector's data pointer
to them can cause a double free. The encoder uses `setDataCopy()` and exercises
its destruction as part of each native round trip.

## Targeted verification

```sh
python tools/pose-converter/test_converter.py
node --test tools/pose-converter/test_loader.js
# With a locally built PDG Node module available:
PDG_TEST_NATIVE=1 tools/node --test tools/pose-converter/test_loader.js
```

The Python tests check transparent holes and nested islands, thin ink, tone
alignment, alpha, all-edge exterior flooding, speck removal and output naming.
Native serialization checks execute on every converted image. Preview generation
checks extraction/vectorization; it is not a substitute for checking a PDG app's
rendering at its intended display scale.
