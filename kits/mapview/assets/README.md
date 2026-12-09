<!--! \page kit_mapview_assets Mapview geography and asset provenance -->

# Atlas geography

`world.json` contains land polygon rings, including holes, in longitude/latitude
degrees (longitude first). The two resolutions come from **Natural Earth v5.1.2**:

- [1:110m land](https://raw.githubusercontent.com/nvkelso/natural-earth-vector/v5.1.2/geojson/ne_110m_land.geojson), SHA-256 `9e0729ee253ca7d7a5c4ae9395fb1902264c5377c52e224d13dd85010e2835d9`.
- [1:50m land](https://raw.githubusercontent.com/nvkelso/natural-earth-vector/v5.1.2/geojson/ne_50m_land.geojson), SHA-256 `e874b27a51d146452be360cafb3cc50c86001074a67d534113e6534682f9826b`.

Natural Earth's [terms](https://www.naturalearthdata.com/about/terms-of-use/)
place its raster and vector data in the public domain. Natural Earth is a
collaboration of volunteers supported by NACIS. No external tile service,
API key, network fetch, or attribution overlay is required at runtime.

The preparation script removes feature properties/CRS metadata, flattens
MultiPolygons into polygons and rounds coordinates to five decimals. It retains
both outer and inner rings. Regenerate after downloading the pinned inputs:

```sh
node kits/mapview/tools/prepare-world.cjs /path/ne_110m_land.geojson /path/ne_50m_land.geojson
```

The engraved sea, coastal wash, mountain hachures, labels, compass rose and
cartouche are original code-drawn artwork in `src/atlas.js`. The appearance is
inspired by nineteenth-century atlases; it uses modern coastlines and selected
period place labels. It is not an archival map or a reconstruction of historical
borders, and includes no political boundary claims. The small mountain marks
are decorative, not terrain or elevation data.

## Historical London street detail

`london-1862.jpg` is the unaltered full-resolution scan from Wellcome Collection:

- John Dower, *London: Guide to the International Exhibition, 1862*, supplement
  to the *Illustrated London News*, 24 May 1862; Wellcome reference 40421i.
- [Primary catalogue and rights statement](https://wellcomecollection.org/works/gdsv79g7).
- [Original JPEG](https://iiif.wellcomecollection.org/image/V0018423/full/full/0/default.jpg)
  and [IIIF dimensions](https://iiif.wellcomecollection.org/image/V0018423/info.json).
- Public Domain Mark. Credit: Wellcome Collection. No runtime network access.
- 3244 × 2348 pixels, SHA-256
  `4446d943d7ac3605f6079ce6e76dbd0f65d35e0551f17f56bc400db3518f4f98`.

`london-1862.json` is the source of truth for six manually picked scan-pixel /
approximate geographic landmark pairs. The pixel-to-local-AE affine transform
and residuals are derived from these controls. The origin and projection use
the kit's spherical radius. Rebuild or check the fit from the repository root:

```sh
node kits/mapview/tools/georeference-london.cjs
node kits/mapview/tools/georeference-london.cjs --check
```

The fit RMS is 94.7 m and the maximum control residual is about 155 m. These
are training/control residuals, not independent positional accuracy. The scan
has folds, draft distortions and finite printed resolution; it is an authentic
historical detail example, not a precise current street network. The original image is kept intact as a tracing source; it is never loaded by the demo.

`london-1862-drawing.json` is a structured interpretation of the public-domain
sheet. It contains block primitives, paired road-edge lines, area outlines and
Unicode text labels. There are no glyph contours or raster patches. The source's
upper-right exhibition legend is explicitly excluded. The map date is 1862.
The drawing uses the same approximate source-pixel registration described above.

The source of truth for conversion is
`kits/mapview/profiles/london-1862.json`: source hash and dimensions,
crop/exclusions, configurable detection settings, selected source names and
placements, principal road centerlines/widths, generalized water/park outlines,
and optional reviewed overrides. Generated drawing JSON should be regenerated,
not hand edited. The original JPEG is retained unchanged for review and conversion.

[Map reader instructions](../tools/map-reader/README.md) cover installation in a
separate environment, regeneration, the interactive editor, applying the reader
to other maps, optional local OCR, and generic geographic registration. Python,
OpenCV and the OCR engines are development tools, not PDG runtime dependencies.

The reader fits rectangles/squares from detected urban regions, reserves a small
budget for simple irregular blocks, and detects parallel outer road segments.
London's names, principal roads, generalized Thames channel and parks are editable
source annotations. These features are approximate interpretations of the sheet;
the output is neither an exact transcription nor a survey/routable road database.
No modern street database was substituted. The former engraved-glyph trace is
replaced by this semantic drawing.
