<!--! \page kit_planets Planet and spherical moon texture kit -->

# Planet and spherical moon texture kit

`src/planet-textures.js` creates seeded, opaque, unlit 2:1 equirectangular maps using PDG `Port.drawRect` operations. The two styles are `realistic` (continuous material color, multiscale detail) and `anime` (discrete material regions and simplified detail). Both describe the same kind of world. No light direction, terminator, specular highlight, rim glow, cast shadow, crater wall shadow or emission is painted into a texture. Cel shading of illumination belongs to the sphere renderer; this kit supplies the anime material palette.

The realistic style is procedural artwork aiming at photographic material appearance, not a scientific reconstruction or a promise of photographic fidelity. Body presets are examples of appearances; they do not reproduce actual geography. This is an independently usable PDG art kit under `kits/planets`. Galactica integration is future work; the kit does not assign planets to game systems.

## Solar System appearances

NASA distinguishes rocky terrestrial planets, Jupiter/Saturn-like gas giants, and Uranus/Neptune-like ice giants. The visible atmosphere of an ice giant is different from an ice-covered solid body. [NASA planet categories](https://science.nasa.gov/exoplanets/planet-types/), [NASA ice giants](https://science.nasa.gov/missions/webb/examining-ice-giants-with-nasas-webb-telescope/).

| Generator ID | Natural reference | Painted features |
| --- | --- | --- |
| `barren` | Ceres; exposed rocky bodies | Mineral mottling, sparse impact deposits |
| `cratered` | Mercury, Moon, Callisto | Impact floors, symmetric ejecta, old terrain |
| `desert` | Mars | Rust-colored dust, dunes, impacts, polar frost |
| `earth-like` | Earth | Oceans, coasts, continents, vegetation, dry land, polar ice, clouds |
| `ammonia-clouds` | Jupiter, Saturn | Latitude bands, turbulent belts, oval storms |
| `ice-giant` | Uranus, Neptune | Muted blue/cyan atmosphere, bands, storms |
| `icy` | Pluto, Triton, icy spherical moons | Ice/volatile deposits, impacts, grooves |
| `subsurface-ocean` | Europa, Enceladus | Solid icy shell, fractures and deposits; the hidden ocean is not drawn |
| `volcanic` | Io | Frost/sulfur-bearing deposits and dark cooled flows |
| `venus-clouds` | Venus | Pale, low-contrast visible-light cloud tops |
| `titan-haze` | Titan | Ochre hydrocarbon haze with subdued variations |
| `methane-lakes` | Titan beneath its haze | Dark polar lakes, organic dunes, ice-rich ground |

Mars's dusty surface and polar ice support the desert appearance. Mercury has a solid crust above its iron-rich core; an “iron” alias therefore gives cratered rock, not exposed shiny metal. [NASA Mars](https://science.nasa.gov/mars/facts/), [NASA Mercury](https://science.nasa.gov/mercury/facts/).

Europa's fractures are exterior features of its icy shell; the existence of a subsurface ocean does not imply a blue surface ocean. Io is a volcanic moon with surface deposits and cooled lava, not a global molten planet. [NASA Europa](https://science.nasa.gov/mission/europa-clipper/why-europa-ingredients-for-life/), [NASA Io](https://science.nasa.gov/jupiter/jupiter-moons/io/facts/).

Venus's sulfuric-acid clouds and Titan's haze are atmosphere appearances. Titan's methane/ethane lakes are a separate surface mode; it is not drawn as a transparent blue methane globe. [NASA Venus](https://science.nasa.gov/venus/venus-facts/), [NASA Titan](https://science.nasa.gov/saturn/moons/titan/facts/).

## Reference catalog decisions and future work

The [Budassi catalog](https://pablocarlosbudassi.com/2021/02/planet-types.html) mixes informal visual descriptions, composition, mass, orbit, stages of evolution, hypothetical environments, artificial worlds, and stellar objects. It is an artistic reference, not the authority for scientific eligibility. The following groups account for its labels; related appearances share generators rather than inventing a different texture for each overlapping label.

| Catalog labels | Decision |
| --- | --- |
| Barren, crater, desert; terrestrial, silicate, iron; Earth analog, Earth-like, habitable; gas giant, ammonia clouds gas giant; ice giant, ice planet; ocean, subsurface ocean | Implement observed Solar System appearances, with the qualifications above. `ocean` selects Earth's mixed land/ocean appearance. |
| Methane | Implement only Titan's observed haze and lake terrain; defer the catalog's broader hypothetical environment. |
| Giant, dwarf, sub-Earth, mesoplanet, ringed, ellipsoid | Size/status/shape/decorations do not define material maps. Choose the underlying appearance explicitly. Rings require separate geometry. Spheroids use the map on the renderer's geometry; no irregular moon or toroidal shape generator. |
| Exoplanet, rogue, hot Jupiter, hot Neptune, ultra-hot Jupiter, ultra-hot Neptune, ultra-short period; super-Earth, super-Jupiter, super-Neptune, sub-Neptune, mini-Neptune, mini-Jupiter, puffy, super-puff | Later observed exoplanet coverage. These describe physical/orbital classes, not a unique visible surface. Require sourced material/atmosphere choices before adding presets. |
| Alkali metal clouds, cloudless, silicate clouds, water clouds gas giants | Later atmosphere models, with evidence for individual worlds evaluated separately. A detected species does not establish the artist's exact colors or cloud structure. |
| Ammonia, carbon, chlorine, fluorine, phosphorus, sulfur; coreless, chthonian, helium; eyeball, cold eyeball, hot eyeball; hycean; forest, jungle, mountain, swamp; superhabitable, mega-Earth, supermassive terrestrial | Deferred speculative/candidate environments or nonstandard labels. No generator claims these are established natural appearances. |
| Lava, protoplanet, planetesimal, disrupted | Later physical/evolutionary coverage, if compatible with the spherical-body scope. Io's local volcanism does not establish a whole molten surface. |
| Ecumenopolis, toroidal | Excluded artificial/speculative configurations. |
| Brown dwarf, sub-brown dwarf, ultra-cool dwarf | Excluded stellar/substellar or classification-boundary objects; outside this planet/moon material kit. |

“Deferred” does not mean a physical phenomenon is impossible or that a class has no observed members. NASA recognizes super-Earth and Neptune-like exoplanets, for example, but these classes do not specify appearance. Future work must distinguish a measured planetary class from an inferred composition and from a conjectured global environment. [NASA exoplanet classification](https://science.nasa.gov/exoplanets/planet-types/), [NASA gas giants and hot Jupiters](https://science.nasa.gov/exoplanets/gas-giant/).

Phobos, Deimos, small irregular moons, and artificial modifications are outside the kit. Presets include all eight planets, representative spherical moons, Ceres, Pluto, Charon, Eris and Makemake. Presets use representative generator parameters, not measured reconstructions or claims about every body's interior.

## Use in PDG

```js
// From a script at the PDG repository root:
const Planets = require('./kits/planets');
const texture = Planets.createTexture({
    preset: 'jupiter', seed: 'system-17/planet-2', style: 'anime',
    width: 512, height: 256
});
const attrs = new pdg.Attributes().texture(texture.image);
port.drawSphere(new pdg.Point(200, 180), 96, attrs);
// Keep the texture while the renderer uses it; release it when removing the body.
// Call attrs.delete() when appropriate on a backend with manual object disposal.
texture.dispose();
```

Select `type` instead of `preset` for a new world. Explicit options override presets. Inspect `Planets.TYPES` and `Planets.PRESETS` for supported IDs. `titan` is the hazy exterior; `titan-surface` is the unobscured surface. Ringed Saturn requires a separate ring renderer.

| Option | Default / limits |
| --- | --- |
| `seed` | `0`; string or safe integer, including zero. Numeric `42` and string `"42"` are distinct. |
| `style` | `realistic` or `anime` |
| `width`, `height` | Realistic: 1024 × 512; anime: 512 × 256. Explicit dimensions override these defaults; integer 16–2048 × 8–1024, exactly 2:1 |
| `colors` | Optional replacement `#RRGGBB` palette with the generator's original number of colors |
| `cloudCover` | 0.48; 0–1, Earth-like cloud density control, zero removes clouds |
| `oceanLevel` | 0.53; 0.2–0.8, Earth-like terrain threshold, not a percentage |
| `contrast` | 1; 0–1, atmosphere contrast |
| `bandFrequency` | 28; 4–64, atmosphere band frequency |
| `stormCount` | Anime Jupiter analog: seeded 0–4; other generators: 4, unless a preset overrides it. Integer 0–12; zero removes storms. |

Noise, craters and storms use unit-sphere coordinates. Sampling repeats at longitude boundaries and converges to one value per pole. Pixels sample texel centers: adjacent edge columns are neighboring longitudes, rather than duplicated columns. Textures have longitude wrapping enabled for sphere use. Material variation is albedo, not relief lighting; there are no normal, elevation, roughness or emission maps in version 1.

`createGenerator(options)` returns a frozen `descriptor`, `sampleRGB(u,v)` (three RGB8 values), and `draw(port, pdgBackend)`. `u` wraps; `v=0` is north, `v=1` is south. It can paint an existing matching offscreen Port at origin without allocating an image. `createTexture(options, pdgBackend)` returns `{image, descriptor, dispose}` and closes its temporary Port after making a copied image. `dispose()` is idempotent. A graphics-enabled runtime is required for PDG drawing; pure sampling works in ordinary Node. Browser PDG can be passed explicitly as the second argument.

Save the resolved descriptor, including `version`, seed and colors, alongside any generated body. The current algorithm is version 2; version 1 remains available through `version: 1`, preserving its sampled artwork and original 512 × 256 default. Version 2 enriches only the anime ammonia-cloud palette and storm treatment, and doubles realistic default dimensions. Future changes must retain saved versions or provide a migration. Recreating with `createTexture(savedDescriptor)` gives the same parameters within its saved algorithm version. Resolution does not change the sampled geography. The generator never touches `pdg.srand`, `pdg.rand`, or `Math.random`, so artwork cannot perturb gameplay randomness.

Generate once and cache by resolved descriptor; do not regenerate during draw events. Work scales with pixel count, octave count and feature count. Large textures can involve hundreds of thousands of drawing calls; use 256 × 128 for thumbnails and raise resolution only as needed. There is no implicit global image cache.

## Sphere texture dimensions

The pinned PDG v1.2.0 renderer does **not** require square textures. `ImageOpenGL::drawTexturedSphere` uses normalized sphere UV coordinates, and offscreen snapshots set buffer width and height to their actual surface dimensions independently. There is no square or power-of-two validation in this path. See the public source for [sphere rendering](https://github.com/ezavada/pdg/blob/v1.2.0/src/sys/image-opengl.cpp) and [the macOS file decoder](https://github.com/ezavada/pdg/blob/v1.2.0/src/sys/macosx/platform-image-macosx.mm).

The macOS file decoder rounds width and height separately to powers of two, whereas copied offscreen images are unpadded. Sphere rendering samples the full buffer, so file-loaded non-power-of-two maps can expose padded regions. Both defaults therefore use power-of-two dimensions while retaining the useful 2:1 map aspect ratio. No square resampling is needed. Explicit non-power-of-two dimensions are still permitted for generated offscreen maps.

A separate check on the pinned macOS runtime found blank offscreen sphere output for all three tested input dimensions: 64 × 64 (square power of two), 64 × 32 (rectangular power of two), and 48 × 24 (rectangular non-power of two). That is a sphere destination/rendering issue, not evidence for a square texture requirement. This kit's texture painting and readback pass; actual offscreen sphere output remains a PDG follow-up. The browser gallery projects spheres itself and is not a validation of PDG's offscreen sphere path.

Anime ammonia-cloud variants in version 2 use red, copper, cream and pale cloud regions. Storms have distinct concentric material colors and a larger leading oval, with no directional shading. Seeds can produce storm-free variants; set `stormCount` explicitly to force the desired count. The `jupiter` preset retains its six-storm setting; Saturn and ice-giant presets retain their existing settings.

## Verification and preview

Run these commands from the repository root. The Node tests and browser preview need no dependencies. Native checks require the repository's GUI-enabled `pdg` executable and a display. No Galactica launcher or checkout is required.

```sh
node kits/planets/tools/test-planet-textures.cjs
./pdg kits/planets/tools/test-planet-textures-pdg.js
node kits/planets/tools/preview-planet-textures.cjs /tmp/pdg-planet-textures.html
```

The Node checks cover all twelve types in both styles, distinct seeds and styles, longitude/pole continuity, resolution independence, rejected speculative IDs, complete opaque painting, and cleanup on success/failure. The PDG smoke check exercises actual offscreen texture painting, pixel readback, sphere API calls, and the two default texture resolutions with a graphics-enabled PDG runtime. API calls alone are not a pixel-level validation of sphere rendering. The browser gallery uses the same `draw` method with a minimal Canvas Port adapter and shows both raw maps and unlit sphere projections. It is a developer diagnostic with six-language controls, independent of any game's presentation UI. Gallery maps use 512 × 256 for realistic and 256 × 128 for anime, displaying the same twofold resolution difference at thumbnail scale.

Manually inspect several seeds at final rendering resolution, including rotation across the longitude boundary and pole views. True photographic fidelity and art direction remain visual acceptance criteria; invariant tests cannot establish them. Current maps combine clouds with Earth's surface, and do not model animated weather, atmospheric scattering, eclipses or rings.
