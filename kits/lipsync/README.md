<!--! \page kit_lipsync Lip-sync kit -->

# PDG lip-sync kit

**Status: experimental, version 0.1.0. Requires native PDG 1.3.0.**
The kit provides configurable animated mouths, a Kokoro/Misaki phoneme inspector,
and an IPA pose reference. Its API and artwork formats may change. Bundled
speech timing is estimated; use supplied boundaries and a listening review for
dialogue that needs accurate alignment. The inspector requires graphics and sound;
the parser and geometry checks also run under ordinary Node.js.

Open the [interactive IPA pose chart](ipa-viseme-chart.html), or use the
[printable IPA pose chart (PDF)](ipa-viseme-chart.pdf).
The chart pairs each shared mouth pose with all the IPA symbols that use it.
Front, 45-degree and side views have matching pose IDs.

## Contents

- [`IPA_chart_2020.svg`](IPA_chart_2020.svg): supplied phonetic inventory, retained unchanged.
- [`ipa-viseme-chart.html`](ipa-viseme-chart.html): browser reference and print layout.
- [`ipa-viseme-chart.pdf`](ipa-viseme-chart.pdf): printable version of the browser chart.
- [`ipa-viseme-map.json`](ipa-viseme-map.json): segments, pose image paths, modifiers, prosody and motion rules.
- [`ipa-viseme-map.csv`](ipa-viseme-map.csv): flat segment lookup for spreadsheets or asset pipelines.
- `mouth-atlas-{front,45deg,side}.png`: the three original artwork atlases.
- [`atlas-layout.json`](atlas-layout.json): reviewed pixel rectangles for each pose in each atlas.
- [`poses/P01-front.png`](poses/P01-front.png), etc.: individual reusable images; 12 poses, three angles each.
- [`artwork-prompts.json`](artwork-prompts.json): image generation prompts and provenance.
- [`asset-provenance.json`](asset-provenance.json): asset license scopes, recording hashes and retained generation information.
- `build-chart.py`: source of truth for the mappings and generated HTML, JSON and CSV.
- `package-atlas.cjs`: exports the atlas cells as individual PNGs (requires `sharp`).

## Reuse

Each atlas has four columns and three rows, with P01-P12 in reading order.
The individual PNGs are standalone files exported directly from the atlas cells.
Reuse one pose image for every sound assigned to it, or use atlas UV coordinates
directly. No image is duplicated per phoneme.

Use the pixel rectangles in `atlas-layout.json` (top-left origin). The generated
artwork has unequal row gutters; dividing the atlas into exact thirds vertically
would expose neighboring artwork. Normalize x/width by the atlas width and
y/height by its height when your renderer needs UV coordinates.
The artwork has a white background and surrounding skin; it is a reference
asset, not a transparent lip overlay.

Regenerate the structured outputs with:

```sh
python3 kits/lipsync/build-chart.py
```

After replacing any artwork atlas, first run `node kits/lipsync/package-atlas.cjs`
in an environment where the `sharp` Node package is available.

The PDF is a print export of the HTML (A4, backgrounds enabled, browser headers
and footers disabled). Regenerating the script does not regenerate the artwork
or PDF. Use the HTML's Print button to export the PDF again after mapping edits.

## Interpretation

The inventory covers all 107 base segment symbols in the supplied IPA chart,
plus its four ejective examples. It separately handles the chart's diacritics,
suprasegmentals, tones, tie bars and sample sequences. Combinations and modified
sounds form an open-ended set; apply those rules compositionally.

This is an authored **animation approximation**, not an official IPA viseme
standard or a claim that grouped sounds are pronounced identically. External
mouth shapes also depend on the speaker and adjacent sounds. P08 is a contextual
fallback for many internally articulated consonants, not a requirement to open
the mouth to the illustrated aperture every time. Several vowels share a pose
family but need different jaw-height settings. Lip compression/protrusion and
tongue gestures may need additional rig controls; the notes identify these cases.

Trills, taps, clicks, stops, releases, affricates and glides need motion.
Voicing, nasality and hidden tongue/throat gestures often need no new lip image.
The oblique and side views are external references, not anatomical cutaways.

## Sources

- [Supplied IPA chart](IPA_chart_2020.svg) (the reference inventory).
- [International Phonetic Association chart archive](https://www.internationalphoneticassociation.org/content/ipa-chart-archive).
- [Official interactive IPA chart](https://www.internationalphoneticassociation.org/IPAcharts/IPA_charts_EI/IPA_charts_EI.html).

The supplied IPA chart is copyright the International Phonetic Association,
distributed under [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/).
The generated mouth illustrations and the practical pose grouping are newly
authored materials; the IPA does not endorse this mapping. Mouth art was made
with the built-in imagegen tool; exact prompts are in `artwork-prompts.json`.

Kit-authored code, pose mappings, mouth artwork and contributed speech samples
use the PDG repository license (`LICENSE` at the repository or documentation
archive root). The supplied IPA chart retains
its separate CC BY-SA 4.0 license and attribution above.
`asset-provenance.json` identifies each recording and its phoneme input by SHA-256.
The original recordings were contributed as Kokoro output; their exact model
revision, voice IDs and synthesis settings were not retained. Those fields are
explicitly `null`, rather than guessed from the voice or assumed to be defaults.

## Interactive PDG player

From the repository root, run:

```sh
./pdg kits/lipsync/demo.js
# Or: npm start --prefix kits/lipsync
./pdg kits/lipsync/demo.js --sample=uk-female --silent
./pdg kits/lipsync/demo.js --speed=0.5  # slow audio and mouth playback together
./pdg kits/lipsync/demo.js --mouth=anime
./pdg kits/lipsync/demo.js --mouth=anime --transition=tween --speed=0.5
./pdg kits/lipsync/demo.js --mouth=drawn --transition=tween --speed=0.5
./pdg kits/lipsync/demo.js --mouth=drawn --transition=step
./pdg kits/lipsync/demo.js --teeth  # inspect the canonical dental reference
```

Requires the PDG 1.3 graphics- and sound-enabled runtime. Rebuild stale native
binaries with `make pdg` after configuring the repository. This is a native PDG
application: drawing, images, keyboard/mouse input and audio use the engine.
No browser, audio server, synthesis model or additional npm dependencies are needed.

The sample buttons (or keys **1**, **2**, **3**) select US female, US male or UK
female. Each recording has its own duration and waveform-derived timing track.
All three mouth views use a PDG-drawn mouth rig with the same 12 pose IDs as
the reference chart.

The **Drawn**, **Realistic**, **Cartoon**, and **Anime** buttons select the mouth renderer;
**V** cycles them without changing the phoneme, playback position or audio.
Drawn is the default. `--mouth=drawn`, `--mouth=realistic`, `--mouth=cartoon`,
or `--mouth=anime` selects the initial style.

The **Stepped / Dissolve / Tween** selector is independent of the mouth style.
**T** cycles the supported transitions and each style remembers its selection.
Drawn and Anime default to **Tween**, with **Stepped** available for direct comparison.
Realistic and Cartoon retain **Dissolve** by default and also support **Stepped**;
both also support component-based **Tween** transitions.
Unavailable choices are dimmed. `--transition=step`, `--transition=dissolve`, or
`--transition=tween` chooses the starting mode when supported by the selected style.

| Control | Action |
| --- | --- |
| Space / Play | Play or pause from the current position. Play at the end starts over. |
| Left / Right / Previous / Next | Pause and step through phonemes and closed-lip rests, including the audio endpoints. |
| Option–Right (Alt–Right) | Preview the chosen transition from the visible mouth to the next phoneme or rest over one second, then hold. |
| Phoneme tiles | Select and hold that phoneme; the strip follows the current position. |
| G / Gesture | Pause on a compound phoneme and cycle its component gestures. |
| M / Audio | Toggle the recording during playback without stopping the visual clock. |
| Speed slider / [ / ] | Click or drag for any speed from 0.5x to 2x; brackets adjust by 0.05x. |
| Waveform | Click or drag to seek; seeking during playback continues from the new position. |
| R / Restart | Stop and select the first phoneme. |
| J | Toggle the fixed upper-jaw guide in all three views. |
| C | Toggle component colors and landmark guides, including hidden geometry. |
| V / Style buttons | Select Drawn, Realistic, Cartoon or Anime mouths. |
| T / Transition buttons | Select Stepped, Dissolve or Tween; supported choices depend on the mouth style. |
| D | Inspect canonical teeth in Drawn, Realistic or Anime. |
| Escape | Close the player. |

A held phoneme stays still until stepped or played. A diphthong or affricate is
one step with two ordered gestures; G inspects those gestures individually.
Arrow navigation also stops at the beginning of every detected pause and at
the exact start and end of the clip. Rests hold the base closed-lip P01 form.
Another arrow crosses the gap to the adjacent speech portion; Left reverses
the same sequence. If an estimated phoneme spans a pause, both speech portions
remain reachable under the original phoneme number, using the gesture active
at that portion's start. A held rest displays its time range and highlights
that range on the waveform. Phoneme tiles continue to select by phoneme number.
Selecting another recording stops playback and selects its first phoneme.
The player starts paused, with audio enabled; `--silent` starts with audio off.
The native sound resource is started directly so pause, mute and seeks control
that same voice. The transport uses a monotonic media clock rather than counting
rendered frames. Audio-device scheduling latency is not measured or compensated.

Animation advances through a manual PDG Scene using original recording time.
Every crossed phoneme/compound-gesture boundary is processed, including fast
frames that span several gestures. Tween transitions take at most 70 ms of media
time, capped at 55% of the gesture duration so the target pose has time to hold.
The speed slider changes both sound and transitions once. Pausing freezes the
current in-between; stepping and gesture selection show exact authored forms.
Seeking snaps to the pose at the new time and resumes from there when playing.

**Option–Right** (**Alt–Right** on other keyboards) pauses speech and previews
one transition using the selected mode. Tween and Dissolve take one real second;
Stepped stays instantaneous. It starts from the current visible shape, including
a paused in-between or a selected compound gesture, and holds the next inspection
stop when finished, including closed-lip rests. Repeating the shortcut starts the following
transition from the visible in-between; keyboard auto-repeat is ignored.
Audio stops for this visual inspection, and the speed slider stays unchanged.
Play, seeking, normal stepping, or changing styles/modes ends the preview.

Speed changes keep the current position, pause state and selected phoneme.
The chosen speed applies to audible and silent playback and survives recording
and mouth-style changes. Timestamps and waveform positions always refer to the
original recording. `--speed=1.234` (or any value from 0.5 to 2) sets the
initial rate; the default is 1x. The slider is continuous, with no snapping to presets. Its readout shows
three decimal places; the selected rate is passed to PDG without rounding.

`src/audio-rate.js` uses PDG's native `Sound.setPlaybackRate()` on the original
recordings. The engine preserves voice pitch while changing tempo. Live rate
changes retain the same controllable voice; seeks use the original recording's
seconds. No temporary audio files or pitch compensation are needed. Output
buffering and the tempo processor can add latency during rate changes.

The demo drives its media clock explicitly, so sounds keep the default
`followAnimClock = false`. Sounds used by PDG animation sequences can opt in with
`setFollowAnimClock(true)` to follow their animation clock's speed as well.

### Creating a character mouth

`src/mouths.js` exports `createMouth(options)`. Each call creates an independent
character with six persistent components: `upperLip`, `lowerLip`, `tongue`,
`upperTeeth`, `lowerTeeth`, and `mouthCavity`. Settings apply to every pose and
all three views. The returned `options` are validated, copied and deeply frozen;
create another instance to change a character's construction settings.

`cornerLift` and `cornerAsymmetry` provide a fixed expression across speech
poses. There is currently no separate animated expression channel or emotion
blending layer; the wide P07 speech pose is not a smile control.

```js
const {createMouth} = require('./src/mouths');
const mouth = createMouth({
    style: 'drawn',
    widthScale: 0.9,
    upperLip: {fullness: 1.25},
    lowerLip: {asset: 'anime', fullness: 0.85},
    upperTeeth: {
        toothHeightScale: 0.8,
        teeth: {'upper.right.lateralIncisor': {visible: false}}
    },
    tongue: {thProtrusionScale: 0.2}
});
const scene = new pdg.Scene();
scene.setManual(true);
const rig = mouth.createRig(pdg, scene, 'front');
rig.setPose('P07');
rig.setPose('P03', 0.07);
scene.advance(0.035);
rig.draw(port, {x: 0, y: 0, width: 340, height: 254});
// When the character is no longer needed:
mouth.dispose();
scene.dispose();
```

Try the included character in the player, then use **C**, **D**, and
**Alt/Option–Right** to inspect its parts, teeth and transitions:

```sh
./pdg kits/lipsync/demo.js --mouth-options=kits/lipsync/examples/character-mouth.json
```

`--mouth=anime` (or another style) overrides the file's initial `style`.
Switching styles retains the file's character settings. Every component's `asset`
can independently select `drawn`, `anime`, `cartoon`, or `realistic`; omitted
assets follow the mouth's style. These are compatible built-in component presets,
not paths to arbitrary images. Drawn uses the authored per-pose lip profiles
and three-tone paint regions.
Realistic retains the original illustrated paint, mapped onto the moving parts,
including the tongue and canonical dental arches. Component construction and
occlusion can differ from the original composite; the fine paint is preserved.

Multipliers default to `1`, offsets to `0`, and `visible` to `true`, except where
specified below. Mouth-cavity highlights default to `0`. Distances use the registered mouth's head coordinates before
uniform viewport fitting. Rotation uses radians. Left/right tooth names refer
to the character's anatomical sides; the right side is the near side in the
supplied profile camera.

| Location | Controls | Meaning |
| --- | --- | --- |
| Mouth | `style`, `widthScale` | Overall preset and character width, including dental spacing and geometry. |
| Mouth | `cornerLift`, `cornerAsymmetry` | Positive corner lift raises the corners; positive asymmetry lowers the right side of the drawn contour. |
| Mouth | `restingGap` | Neutral opening during rests only. Spoken P01 closures still seal. |
| Either lip | `fullness`, `projection` | Thickness outward from the inner lip edge, and forward projection. Shared corner and closure landmarks stay joined. |
| Upper lip | `cupidBowDepth`, `cupidBowWidth` | Shape the central dip. |
| Lower lip | `centerRoundness` | Adjust the central bulge. |
| Either tooth row | `archWidthScale` | Spread or compress tooth positions without resizing each tooth. |
| Either tooth row | `toothWidthScale`, `toothHeightScale` | Resize teeth independently of their spacing. |
| Either tooth row | `verticalOffset`, `depthOffset`, `visible` | Position or omit the row. Depth projects horizontally in oblique/profile views. |
| Either tooth row | `teeth[id]` | Per-tooth `visible`, `widthScale`, `heightScale`, `offset: {x, y}`, and `rotation`. |
| Tongue | `widthScale`, `lengthScale`, `thicknessScale` | Underlying proportions. Width is seen in front/oblique views, length in profile and the frontal tongue surface. |
| Tongue | `restHeight`, `restDepth` | Positive values raise/retract the resting tongue. |
| Tongue | `thProtrusionScale` | Extra TH extension; default **0.35**. `0` keeps it inside; `1` uses the full extension. Other gestures retain their proportions. |
| Tongue | `tipLiftScale` | Gain on the raised-tongue gesture. |
| `articulation` | `jawOpenScale`, `lipRoundScale`, `lipSpreadScale`, `lipProtrusionScale` | Character-specific gains on the shared speech gestures. |
| Every component | `asset`, `visible` | Select its preset or hide all its paint. |
| Every component | `baseColor`, `shadowColor`, `highlightColor`, `shadowStrength`, `highlightStrength` | Colors use `#rrggbb`; shading strengths range from `0` to `1`. |
| Every component | `outlineColor`, `outlineWidth` | Ink appearance; width defaults to `1.15` for Anime assets and `0` otherwise. |

`TOOTH_IDS` exports all accepted IDs: `upper` or `lower`, followed by `left` or
`right`, then `centralIncisor`, `lateralIncisor`, `canine`, `firstPremolar`,
`secondPremolar`, `firstMolar`, `secondMolar`, or `thirdMolar`. Hiding a tooth
hides its base, shadow, highlight and outline. It leaves a gap without
renumbering or shifting adjacent teeth. Far-side teeth occluded in profile keep
the same IDs as their front and oblique counterparts. Tooth boundaries are a
procedural subdivision of the registered arch, rather than new anatomical
tracings of individual source teeth.

### Component geometry and animation

`src/mouth-components.js` prepares surfaces from the registered apertures.
The upper and lower lips have separate inner/outer contour strips with fixed
corner and center landmarks. Drawn and Realistic use each pose's own full lip
profile, including its width outside the aperture. Drawn shadows and highlights
come from the authored paint regions, sampled in persistent surface columns.
Their boundaries morph with the pose while staying within their owning part.
Anime and Cartoon retain their procedural material patches.

`src/realistic/component-paint.js` maps sections of the original twice-size
illustrations onto the live component meshes. Detailed paint blends on those
meshes during a tween, including interrupted transitions. It is also used for
held poses and dissolves. Canonical dental paint is cropped separately for each
rigid tooth; hiding teeth or the tongue removes their paint from every pass.
Realistic color and shading controls recolor the original tonal detail. Texture
sections and dental crops are cached before playback. Hidden tongue geometry
remains complete behind the lip occlusion masks. The tongue normally draws
behind both tooth rows; TH and L expose its blade ahead of the lower teeth. The projecting TH tip belongs to the same tongue
component and has its own foreground pass.

The upper dental geometry remains fixed in head space. The lower row follows
one rigid jaw transform. Teeth are resized at construction and are never
morphed during speech. Masks reveal the complete dental/tongue geometry through
the aperture, and a live silhouette supplies transparent alpha outside the mouth.
Actual black lip/ink colors and the mouth interior remain opaque. Viewport fitting
uses an explicit head-frame transform, independent of changing geometry bounds;
oversized parts are clipped to the requested viewport without moving the head.

`src/mouth-rig.js` creates retained PDG elements and native animation controllers.
Each view has 20 morphing features and one rigid jaw controller. Views using
Realistic surface assets also retain twelve native paint-weight controllers.
Runtime interpolation uses PDG's `ElementController.morph()` and the shared
media clock.
Held poses, stepped playback and tweening use this same component renderer.
Realistic and Cartoon retain Dissolve as their default and also support Tween;
Drawn and Anime default to Tween. Dissolve composites cached rasterizations of
the same component poses.

### Compositing and lifetime

`mouth.draw()` and `rig.draw()` preserve the caller's background and clip. Draw
the face first, then the mouth into its viewport. Stepped poses, live tweens and
weighted dissolves all preserve transparent surrounds; dissolves combine both
premultiplied color and alpha. The inspector paints its own black panels.
Original atlas PNGs remain reference illustrations with white backgrounds.

Live rigs reuse offscreen color/mask surfaces sized to the requested viewport.
Their full-frame intermediate images disable artificial edge shrinking to keep
the authored geometry aligned. Use `rig.draw()` to apply the silhouette;
`rig.drawing` and the component handles expose the intermediate authoring
geometry. `rig.draw(port, bounds, guides, opacity)` accepts a final opacity from
`0` to `1`, defaulting to `1`. `rig.snapshot()` returns an independent transparent
Image, optionally taking pixel `width, height` (defaults `340, 254`).

Call `rig.dispose()` to remove one rig from its Scene and release its surfaces
and retained artwork. Call `mouth.dispose()` to dispose every rig/cache owned by
a character. Both are idempotent and also work after the Scene has been disposed;
they leave a caller-owned Scene alive. Disposed mouths/rigs reject further
drawing and pose changes. Create a new mouth to use that character again.
`MouthMotion.dispose()` closes its own rigs and Scenes, leaving the mouth owned
by the caller. Prefer independent `createMouth()` instances for game characters;
`mouths.load()` supplies shared inspection presets.

Illustrated paint is cached under weak character-configuration keys, so dropped
characters do not accumulate palettes in a runtime-global cache. Explicit mouth
disposal releases that character's cache immediately. Dissolve snapshots retain
only the current viewport size and are replaced on resize.

`rig.components.upperLip.elements.get('base')` gives the retained base element;
`shadow` and `highlight` expose its vector shading. Realistic's illustrated paint
follows the base mesh and uses the construction color/shading controls.
Equivalent groups exist for all six components. Tooth feature keys include
their full ID, for example
`upper.right.centralIncisor.base`. `rig.controllers` contains the animated
features, and `mouth.prepareGeometry(angle)` exposes their CPU-side surfaces,
material coordinates and pose targets for inspection. `rig.draw()` accepts
`{jaw: true, components: true, landmarks: true}` as its third argument to inspect
live geometry during a transition. In a dissolve, guides show its dominant pose.

### Reference artwork and regeneration

The original reference renderers and generated assets remain under
`src/drawn`, `src/anime`, `src/realistic`, and `src/cartoon`. Their static
`createDrawing()`/`draw()` helpers retain the authored appearance for comparison;
use `createMouth()` or `mouths.load()` for the configurable component renderer.
The Drawn/Anime `createRig()` adapters also use the component rig.

`src/realistic/mouth-teeth.json` supplies the registered canonical arches.
`src/realistic/mouth-traces.json.gz` records detailed illustrated contours and
source-image hashes. `src/drawn/mouth-shapes.json` supplies the registered
apertures and full lip reference profiles; `src/anime/mouth-shapes.json` supplies
thin lip reference profiles. Drawn's detailed per-pose paint regions supply
component shading targets; Realistic's contours supply the illustrated surface
and dental paint.

Regenerate reference assets from their source inputs in this order:

```sh
# Build-time Python packages; they are not runtime dependencies.
python3 -m pip install -r kits/lipsync/tools/reconstruct-requirements.txt
python3 kits/lipsync/tools/reconstruct-mouths.py
python3 kits/lipsync/tools/build-drawn.py
python3 kits/lipsync/tools/build-anime.py
npm test --prefix kits/lipsync
```

The generators record source hashes and deterministic geometry. No image
service or speech model is involved in reconstruction or playback.

### Kokoro notation and timing

The supplied strings are Kokoro/Misaki English notation, which mixes IPA with
custom tokens. `A I O Q W Y` expand to `eɪ aɪ oʊ əʊ aʊ ɔɪ`; `T` is the legacy
alveolar tap `ɾ`; `ʤ` and `ʧ` combine stop/fricative gestures. `ᵊ` is a muted
schwa, while `ᵻ` is mapped to the close/unrounded family as an approximation.
The parser keeps these as single inspectable phonemes and looks up their
component poses in `ipa-viseme-map.json`. It also accepts the inventory's
English base segments, tied pairs, stress, length and nasalization; other
unsupported symbols produce an error. It is not a general parser for every
modifier or non-English IPA sequence in the reference chart.

There **are relative timing hints** in the text: `ˈ`/`ˌ` stress, `ː`/`ˑ` length,
the muted schwa and punctuation. These are used, together with sound class,
to weight durations. The current authored heuristic multiplies long/half-long
phones by 1.65/1.3 and primary/secondary-stressed vowel nuclei by 1.3/1.12;
these ratios are animation choices, not Kokoro's measured predictions. Affricates
and diphthongs split their interval into ordered gestures. Whitespace does not
insert a rest pose. Sustained low-energy regions in the recording identify
candidate pauses; nearby punctuation anchors phrase boundaries. The weighted
phones fill the remaining speech time for each phrase. Detected pauses use P01.
Low-energy speech can be mistaken for silence and timing can drift within a
phrase. The Realistic poses dissolve over 35 ms during playback. Stepping
holds the exact selected pose. The renderer does not infer hidden tongue motion.

The default track is explicitly **estimated**, not forced alignment. The text
contains no absolute onset/duration values. Kokoro predicts durations separately
from phonemes, voice style and speed, and exposes them as `pred_dur`. Its current
pipeline uses 40 duration frames per second; input boundary tokens, stress,
spaces and punctuation also consume model tokens, so those raw duration entries
must be converted to phoneme intervals carefully. Retaining the original
synthesis output is the preferred way to supply a more accurate track; no
speech is regenerated or changed by this demo.

Sources checked for the adapter:

- [Misaki English phonemes](https://github.com/hexgrad/misaki/blob/main/EN_PHONES.md)
- [Kokoro pipeline: legacy T mapping and duration timestamp conversion](https://github.com/hexgrad/kokoro/blob/main/kokoro/pipeline.py)
- [Kokoro model: separate audio and pred_dur output](https://github.com/hexgrad/kokoro/blob/main/kokoro/model.py)

To supply explicit boundaries, put `<recording-stem>.timing.json` beside its WAV,
for example `test-ipa-female.timing.json`. Format:

```json
{
  "version": 1,
  "phones": [
    {"raw": "k", "start": 0.285, "end": 0.335},
    {"raw": "ə", "start": 0.335, "end": 0.420}
  ]
}
```

This excerpt illustrates the format; a real file must contain every parsed
phoneme, in order, with matching `raw` values (including any length mark), finite
nonoverlapping intervals in seconds, and an end no later than the recording.
Gaps become rests. The US files parse to 275 phonemes and the UK file to 273;
recording lengths are respectively 24.775 s (US female), 21.3 s (US male), and
22.9 s (UK female). The player validates sidecars and labels supplied boundaries
separately. The label does not assert that those boundaries have been validated
against speech.

### Verification

```sh
npm test --prefix kits/lipsync
./pdg kits/lipsync/demo.js --smoke
# Optional native-rendered PPM preview, written outside the repository:
./pdg kits/lipsync/demo.js --smoke --capture=/private/tmp/lipsync-preview.ppm
```

The Node checks exercise real sample parsing/timing, relative notation, RIFF
chunks, silence, explicit boundary validation and clock/transport behavior.
The finite native smoke check renders all four component presets and all 36
Drawn, 36 Realistic and 36 Anime mouth pose/view combinations, starts all three supplied recordings and checks stepping, seeks,
pause, audio toggles, compound gestures and the dental reference view. Pixel
readback verifies black backgrounds around every mouth and fixed exposed
upper incisors across jaw openings. Node checks also verify Drawn's palette,
shape and vertex budgets, silhouette preservation, and consistent shape slots.
Native tween checks render 54 intermediate views each for Drawn and Anime,
checking immutable upper geometry, rigid lower jaws, black surrounds, paused
geometry, seeks, rests inside estimated phoneme spans and independent style rigs.
Component checks cover all 144 pose pairs in all three views for all four presets,
including shading attachment, component swaps, customization and rest closures.
Native component checks sample all 144 pairs in three views at three intermediate
times and verify real tooth gaps and matching held/step/tween rendering.
Source-art pixel comparisons cover all 72 Drawn/Realistic pose/view pairs,
checking authored Drawn tones and retained Realistic detail. Native checks also
cover painted interrupted/paused morphs, Realistic recoloring and independent
tooth/tongue visibility. Native captures include dental reference sheets for
Drawn, Realistic and Anime. It briefly plays audio. Interactive desktop use
remains useful for judging estimated alignment by ear.

Publication checks also exercise image collection after character removal,
explicit disposal, shipped CSV/chart regeneration, all twelve style/view
combinations over transparent and partially transparent colored backgrounds,
weighted dissolves, live tween masks, and opaque black artwork. The engine's
`offscreen` spec covers additive RGBA accumulation for mouth dissolves.
The chart regeneration check requires Python 3; set `PYTHON` to its executable
when it is not available as `python3` (POSIX) or `python` (Windows).
