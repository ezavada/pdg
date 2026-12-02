#!/usr/bin/env python3
"""Build the IPA animation reference from explicit, reviewable mappings.

No dependencies. Shared pose images are exported from the three artwork atlases.
Run from any directory: python3 kits/lipsync/build-chart.py
"""
from pathlib import Path
import csv
import html
import json

ROOT = Path(__file__).resolve().parent
POSES = [
    ('P01', 'Closed lips', 'Lips meet; use for the closure phase, then release toward the next sound.'),
    ('P02', 'Lip / teeth', 'Upper incisors touch the lower lip. A flap needs a brief contact-and-release.'),
    ('P03', 'Dental tongue', 'Tongue approaches or appears between the incisors; protrusion varies by speaker.'),
    ('P04', 'Narrow / spread', 'Small aperture, teeth close. Tongue detail distinguishes sounds internally.'),
    ('P05', 'Raised tongue', 'Tongue tip approaches the upper gum ridge. Use a brief contact for stops/taps.'),
    ('P06', 'Protruded / narrow', 'A useful rounded postalveolar pose; rounding is speaker- and context-dependent.'),
    ('P07', 'Close / unrounded', 'Small vertical opening; lips unrounded. Frontness changes the tongue, not this image.'),
    ('P08', 'Mid / unrounded', 'Relaxed medium opening. Jaw height is an adjustable parameter, not a fixed phonetic measurement.'),
    ('P09', 'Open / unrounded', 'Lowered jaw and unrounded lips. Internal consonants inherit neighboring vowel shapes.'),
    ('P10', 'Close / rounded', 'Small rounded aperture and protrusion. The oblique and profile views show projection.'),
    ('P11', 'Mid / rounded', 'Medium rounded aperture. Adjust degree of rounding to the speaker.'),
    ('P12', 'Open / rounded', 'Lowered jaw with rounded lips; preserve rounding as the aperture opens.'),
]
POSE = {p[0]: p for p in POSES}
entries = []

def add(category, symbols, names, pose, note='', motion=''):
    symbols, names = symbols.split(), names.split('|')
    assert len(symbols) == len(names), (symbols, names)
    for symbol, name in zip(symbols, names):
        entries.append(dict(symbol=symbol, name=name, category=category,
                            pose=pose, note=note, motion=motion))

# All 59 pulmonic consonants printed in the 2020 chart.
C = 'Pulmonic consonants'
add(C, 'p b', 'voiceless bilabial plosive|voiced bilabial plosive', 'P01', motion='Lip closure -> release toward next segment.')
add(C, 't d', 'voiceless alveolar plosive|voiced alveolar plosive', 'P05', motion='Brief tongue contact -> release; dental realizations may use P03.')
add(C, 'ʈ ɖ', 'voiceless retroflex plosive|voiced retroflex plosive', 'P05', 'Proxy only: curled tongue tip is internal.', 'Contact -> release.')
add(C, 'c ɟ k ɡ q ɢ ʔ', 'voiceless palatal plosive|voiced palatal plosive|voiceless velar plosive|voiced velar plosive|voiceless uvular plosive|voiced uvular plosive|glottal plosive', 'P08', 'Context-driven: inherit the vowel aperture and rounding; no unique visible lip closure.', 'Internal closure -> release; glottal closure does not close the lips.')
add(C, 'm', 'bilabial nasal', 'P01')
add(C, 'ɱ', 'labiodental nasal', 'P02')
add(C, 'n', 'alveolar nasal', 'P05', 'Dental realizations may use P03.')
add(C, 'ɳ', 'retroflex nasal', 'P05', 'Proxy only: tongue curl is internal.')
add(C, 'ɲ ŋ ɴ', 'palatal nasal|velar nasal|uvular nasal', 'P08', 'Context-driven: inherit vowel aperture and rounding.')
add(C, 'ʙ', 'bilabial trill', 'P01', 'P01 marks contact, not the complete trill.', 'Repeated lip contact and opening; animate deformation.')
add(C, 'r', 'alveolar trill', 'P05', motion='Rapid tongue-tip contacts; lips follow context.')
add(C, 'ʀ', 'uvular trill', 'P08', 'Context-driven; uvular vibration is hidden.', 'Internal vibration; no mandatory lip cycle.')
add(C, 'ⱱ', 'labiodental flap', 'P02', motion='Brief lower-lip / upper-teeth contact -> release.')
add(C, 'ɾ ɽ', 'alveolar tap or flap|retroflex flap', 'P05', 'Retroflex tongue curl is not shown.', 'Single rapid tongue contact -> release.')
add(C, 'ɸ β', 'voiceless bilabial fricative|voiced bilabial fricative', 'P10', 'Approximation: near-contact lips with a slit, not a vowel-like round hole. Morph the aperture flatter; do not fully close.')
add(C, 'f v', 'voiceless labiodental fricative|voiced labiodental fricative', 'P02')
add(C, 'θ ð', 'voiceless dental fricative|voiced dental fricative', 'P03')
add(C, 's z', 'voiceless alveolar fricative|voiced alveolar fricative', 'P04')
add(C, 'ʃ ʒ', 'voiceless postalveolar fricative|voiced postalveolar fricative', 'P06', 'Rounding is common but not obligatory; use P04 for an unrounded realization.')
add(C, 'ʂ ʐ', 'voiceless retroflex fricative|voiced retroflex fricative', 'P04', 'Neutral unrounded proxy; curl is internal. Add rounding only when supported by the speaker.')
add(C, 'ç ʝ', 'voiceless palatal fricative|voiced palatal fricative', 'P07', 'Tongue constriction is internal; lips follow context.')
add(C, 'x ɣ χ ʁ ħ ʕ h ɦ', 'voiceless velar fricative|voiced velar fricative|voiceless uvular fricative|voiced uvular fricative|voiceless pharyngeal fricative|voiced pharyngeal fricative|voiceless glottal fricative|voiced glottal fricative', 'P08', 'Context-driven: aperture and rounding follow neighboring vowels; constriction is internal.')
add(C, 'ɬ ɮ', 'voiceless alveolar lateral fricative|voiced alveolar lateral fricative', 'P05', 'Lateral airflow is not visible in a still image.')
add(C, 'ʋ', 'labiodental approximant', 'P02', 'Lighter approach/contact than f or v; speaker-dependent.')
add(C, 'ɹ ɻ', 'alveolar approximant|retroflex approximant', 'P08', 'No obligatory lip shape. Use P06/P11 only for a speaker with visible rounding; tongue bunching/curl is internal.')
add(C, 'j', 'palatal approximant', 'P07', motion='Glide toward the following vowel.')
add(C, 'ɰ', 'velar approximant', 'P07', 'Unrounded; internal tongue position differs from j.', 'Glide toward the following vowel.')
add(C, 'l ɭ', 'alveolar lateral approximant|retroflex lateral approximant', 'P05', 'Tongue-tip contact proxy; retroflex curl and lateral opening are internal.')
add(C, 'ʎ ʟ', 'palatal lateral approximant|velar lateral approximant', 'P08', 'Context-driven: contact is farther back and need not be visible.')

V = 'Vowels'
add(V, 'i ɨ ɯ', 'close front unrounded vowel|close central unrounded vowel|close back unrounded vowel', 'P07', 'Shared external pose; tongue position differs.')
add(V, 'y ʉ u', 'close front rounded vowel|close central rounded vowel|close back rounded vowel', 'P10', 'Shared rounded pose; tongue position and protrusion/compression vary.')
add(V, 'ɪ', 'near-close near-front unrounded vowel', 'P07', 'Slightly greater aperture than i; adjust the pose continuously.')
add(V, 'ʏ ʊ', 'near-close near-front rounded vowel|near-close near-back rounded vowel', 'P10', 'Slightly greater aperture than y/u; adjust continuously.')
add(V, 'e ɘ ɤ', 'close-mid front unrounded vowel|close-mid central unrounded vowel|close-mid back unrounded vowel', 'P08', 'Use the smaller end of the mid aperture range.')
add(V, 'ø ɵ o', 'close-mid front rounded vowel|close-mid central rounded vowel|close-mid back rounded vowel', 'P11', 'Use the smaller end of the rounded mid aperture range.')
add(V, 'ə', 'mid central vowel', 'P08', 'Relaxed mid aperture; often a small opening in unstressed speech.')
add(V, 'ɛ ɜ ʌ', 'open-mid front unrounded vowel|open-mid central unrounded vowel|open-mid back unrounded vowel', 'P08', 'Use the larger end of the mid aperture range.')
add(V, 'œ ɞ ɔ', 'open-mid front rounded vowel|open-mid central rounded vowel|open-mid back rounded vowel', 'P11', 'Use the larger end of the rounded mid aperture range.')
add(V, 'æ ɐ a ɑ', 'near-open front unrounded vowel|near-open central vowel|open front unrounded vowel|open back unrounded vowel', 'P09', 'Use a smaller opening for near-open vowels; tongue position differs.')
add(V, 'ɶ ɒ', 'open front rounded vowel|open back rounded vowel', 'P12', 'Shared external pose; tongue position differs.')

N = 'Non-pulmonic consonants'
add(N, 'ʘ', 'bilabial click', 'P01', 'P01 is the sealed phase; aperture/protrusion varies.', 'Lip seal -> sharp release. Requires motion.')
add(N, 'ǀ', 'dental click', 'P03', 'Tongue is against teeth, not necessarily protruding like θ.', 'Tongue seal -> release; simultaneous rear closure is hidden.')
add(N, 'ǃ ǂ ǁ', 'postalveolar click|palatoalveolar click|alveolar lateral click', 'P05', 'Contact proxy only; click cavity and release direction are internal.', 'Seal -> release; lateral click releases at the sides.')
add(N, 'ɓ', 'voiced bilabial implosive', 'P01', motion='Lip closure -> release; inward airflow has no separate lip image.')
add(N, 'ɗ', 'voiced dental/alveolar implosive', 'P05', 'Dental realization may use P03.', 'Tongue closure -> release.')
add(N, 'ʄ ɠ ʛ', 'voiced palatal implosive|voiced velar implosive|voiced uvular implosive', 'P08', 'Context-driven; internal closure and larynx movement.', 'Internal closure -> release.')
E = 'Ejective examples on chart'
add(E, 'pʼ', 'bilabial ejective', 'P01', motion='Lip closure -> release; ejective mechanism is internal.')
add(E, 'tʼ', 'dental/alveolar ejective', 'P05', motion='Tongue closure -> release.')
add(E, 'kʼ', 'velar ejective', 'P08', 'Context-driven.', 'Internal closure -> release.')
add(E, 'sʼ', 'alveolar fricative ejective', 'P04', 'Ejective mechanism adds no unique lip image.')
O = 'Other symbols'
add(O, 'ʍ w', 'voiceless labial-velar fricative|voiced labial-velar approximant', 'P10', 'Voicing and velar constriction are not distinguished by the image.', 'For w, glide from rounding into the next vowel.')
add(O, 'ɥ', 'voiced labial-palatal approximant', 'P10', 'Internal tongue position differs from w.', 'Glide into the following vowel.')
add(O, 'ʜ ʢ ʡ', 'voiceless epiglottal fricative|voiced epiglottal fricative|epiglottal plosive', 'P08', 'Context-driven: epiglottal articulation is hidden.', 'ʡ has an internal closure and release.')
add(O, 'ɕ ʑ', 'voiceless alveolo-palatal fricative|voiced alveolo-palatal fricative', 'P04', 'Usually less lip rounding than ʃ/ʒ; adjust for speaker and context.')
add(O, 'ɺ', 'voiced alveolar lateral flap', 'P05', motion='Brief lateral tongue-tip flap; use transition frames.')
add(O, 'ɧ', 'simultaneous ʃ and x (chart description)', 'P06', 'Strongly language- and speaker-dependent. Match observed lip rounding; internal double articulation is not depicted.')

# Marks modify a base segment; they are not additional independent mouth images.
modifiers = []
def mod(symbols, name, rule):
    modifiers.append(dict(symbols=symbols, name=name, rule=rule))

mod('◌̥ ◌̊', 'Voiceless', 'Keep base pose. Above-ring is the placement alternative for a descender.')
mod('◌̬', 'Voiced', 'Keep base pose; voicing is not a lip shape.')
mod('◌ʰ', 'Aspirated', 'Keep base pose and add the release/airflow timing.')
mod('◌̹', 'More rounded', 'Increase rounding/protrusion or blend toward P10/P11/P12 at the same jaw height.')
mod('◌̜', 'Less rounded', 'Reduce rounding; blend toward P07/P08/P09 at the same jaw height.')
mod('◌̟', 'Advanced', 'Adjust tongue position if visible; no mandatory new lip image.')
mod('◌̠', 'Retracted', 'Adjust tongue position if visible; no mandatory new lip image.')
mod('◌̈', 'Centralized', 'Keep base lip rounding; adjust tongue/relaxation as observed.')
mod('◌̽', 'Mid-centralized', 'Move toward a relaxed central vowel; adjust aperture as needed.')
mod('◌̩', 'Syllabic', 'Keep consonant pose; sustain it as a syllable nucleus.')
mod('◌̯', 'Non-syllabic', 'Keep base pose; shorten and blend as a glide.')
mod('◌˞', 'Rhoticity', 'Keep vowel aperture; adjust tongue internally and add rounding only if observed.')
mod('◌̤', 'Breathy voiced', 'Keep base pose; phonation changes internally.')
mod('◌̰', 'Creaky voiced', 'Keep base pose; phonation changes internally.')
mod('◌̼', 'Linguolabial', 'Move tongue to upper lip; adapt P03. This needs a tongue-contact morph beyond the base artwork.')
mod('◌ʷ', 'Labialized', 'Round/protrude lips during the consonant, blending toward P10/P11/P12.')
mod('◌ʲ', 'Palatalized', 'Add palatal tongue gesture; keep lips unless the speaker changes them.')
mod('◌ˠ', 'Velarized', 'Add internal back-tongue gesture; no mandatory lip rounding.')
mod('◌ˤ', 'Pharyngealized', 'Keep base pose; internal throat gesture.')
mod('◌̴', 'Velarized or pharyngealized', 'Same base image; internal gesture. This mark does not select between the two.')
mod('◌̝', 'Raised', 'Raise tongue; adjust visible aperture only when observed, not automatically for every consonant.')
mod('◌̞', 'Lowered', 'Lower tongue; adjust visible aperture when observed.')
mod('◌̘', 'Advanced tongue root', 'Keep base pose; tongue-root movement is internal.')
mod('◌̙', 'Retracted tongue root', 'Keep base pose; tongue-root movement is internal.')
mod('◌̪', 'Dental', 'Move tongue contact to teeth; P03 is a proxy, without obligatory protrusion.')
mod('◌̺', 'Apical', 'Use tongue tip rather than blade; usually keep base external pose.')
mod('◌̻', 'Laminal', 'Use tongue blade rather than tip; usually keep base external pose.')
mod('◌̃', 'Nasalized', 'Keep base pose; velum opening is not a visible mouth shape.')
mod('◌ⁿ', 'Nasal release', 'Release into the nasal gesture; preserve lip closure when appropriate (e.g. bilabial).')
mod('◌ˡ', 'Lateral release', 'Release at the sides of the tongue; keep the relevant tongue contact.')
mod('◌̚', 'No audible release', 'Hold closure until the following segment; omit the release burst, not necessarily all later motion.')
mod('◌ʼ', 'Ejective', 'Keep base articulation; add ejective closure/release timing. The chart shows pʼ tʼ kʼ sʼ as examples, not an exhaustive set.')

prosody = [
    ('ˈ ˌ', 'Primary / secondary stress', 'Timing and emphasis; aperture may increase with emphasis. No fixed extra image.'),
    ('ː ˑ ◌̆', 'Long / half-long / extra-short', 'Scale pose duration; no new image.'),
    ('| ‖', 'Minor / major group', 'Phrase timing; use a rest pose only if an actual pause is present.'),
    ('.', 'Syllable break', 'Segment timing only; no forced lip closure.'),
    ('‿', 'Linking / absence of a break', 'Blend continuously between adjacent segments.'),
    ('◌̋ ◌́ ◌̄ ◌̀ ◌̏', 'Extra-high / high / mid / low / extra-low level tone', 'Pitch only; keep the segment pose.'),
    ('˥ ˦ ˧ ˨ ˩', 'Equivalent level tone letters', 'Pitch only; keep the segment pose.'),
    ('↓ ↑ (ꜜ ꜛ)', 'Downstep / upstep', 'Pitch register change; no new image. Parenthesized forms are Unicode modifier-letter alternatives.'),
    ('◌̌ ◌̂ ◌᷄ ◌᷅ ◌᷈', 'Rising / falling / high rising / low rising / rising-falling', 'Contour tone diacritics; keep the segment pose.'),
    ('˩˥ ˥˩ ˧˥ ˩˧ ˦˥˦', 'Equivalent contour tone letters', 'Pitch trajectory only; keep the segment pose.'),
    ('↗ ↘', 'Global rise / global fall', 'Intonation only; no fixed extra image.'),
    ('◌͡◌ ◌͜◌', 'Above / below tie bar', 'Combine segment gestures: affricates transition through both; double articulations may overlap.'),
]
combinations = [
    ('t͡s', ['P05', 'P04'], 'Stop contact -> narrow fricative; one coordinated affricate.'),
    ('d͡z', ['P05', 'P04'], 'Voiced counterpart; identical visible sequence.'),
    ('t͡ʃ d͡ʒ', ['P05', 'P06'], 'Stop contact -> postalveolar fricative; anticipate rounding if present.'),
    ('k͡p', ['P01'], 'Simultaneous velar and bilabial closures; lips show P01 while the tongue closes internally.'),
    ('aɪ', ['P09', 'P07'], 'Diphthong: interpolate continuously, without inserting a new consonant.'),
    ('aʊ', ['P09', 'P10'], 'Diphthong: opening -> close rounding.'),
    ('oʊ', ['P11', 'P10'], 'Diphthong: mid rounding -> close rounding.'),
]

def esc(x):
    return html.escape(str(x), quote=True)

def main():
    assert len(entries) == 111, len(entries)
    assert len({e['symbol'] for e in entries}) == len(entries)
    assert sum(e['category'] == C for e in entries) == 59
    assert sum(e['category'] == V for e in entries) == 28
    assert sum(e['category'] == N for e in entries) == 10
    assert sum(e['category'] == O for e in entries) == 10
    assert len(modifiers) == 32
    for angle in ('front', '45deg', 'side'):
        assert (ROOT / f'mouth-atlas-{angle}.png').exists()
        for pid, _, _ in POSES:
            assert (ROOT / 'poses' / f'{pid}-{angle}.png').exists(), 'Run package-atlas.cjs first.'
    atlas_layout = json.loads((ROOT / 'atlas-layout.json').read_text())
    data = dict(
        title='IPA 2020: practical viseme reference',
        scope='107 base segment symbols, plus the 4 printed ejective examples; compositional rules cover modifiers and combinations.',
        warning='An authored animation approximation, not an official IPA viseme classification. Still images do not encode all articulatory distinctions.',
        reference='IPA_chart_2020.svg',
        atlas_layout=atlas_layout,
        source='https://www.internationalphoneticassociation.org/content/ipa-chart-archive',
        poses=[dict(id=p, name=l, note=n, images={a:f'poses/{p}-{a}.png' for a in ('front','45deg','side')},
                    symbols=[e['symbol'] for e in entries if e['pose']==p]) for p,l,n in POSES],
        segments=entries, modifiers=modifiers,
        prosody=[dict(symbols=s,name=n,rule=r) for s,n,r in prosody],
        sequences=[dict(symbols=s,poses=p,note=n) for s,p,n in combinations],
        aliases={'g':'ɡ', "'":'ʼ'},
        matching='Normalize input to Unicode NFD for combining marks, apply aliases conservatively, parse modifiers separately, and resolve tie bars before base segments. ASCII apostrophe alias is valid only when used as an ejective marker. Do not match raw code points independently.',
    )
    (ROOT/'ipa-viseme-map.json').write_text(json.dumps(data,ensure_ascii=False,indent=2)+'\n')
    with (ROOT/'ipa-viseme-map.csv').open('w',newline='') as f:
        writer=csv.DictWriter(f, fieldnames=['symbol','name','category','pose','note','motion'])
        writer.writeheader(); writer.writerows(entries)
    build_html(data)
    print(f'Built {len(entries)} segment mappings, {len(POSES)} poses x 3 views, 32 modifier rules.')

def build_html(data):
    css = '''
    @page { size: A4; margin: 12mm; }
    * { box-sizing:border-box; } body { margin:0; background:#e8edf1; color:#192e3b; font:13px/1.45 Arial,sans-serif; }
    .page { background:white; max-width:900px; margin:20px auto; padding:32px; }
    h1 { font-size:30px; margin:0 0 5px; letter-spacing:-.7px; } h2 { font-size:23px; margin:0 0 8px; }
    .eyebrow { text-transform:uppercase; letter-spacing:2px; color:#237b85; font-size:11px; font-weight:bold; }
    .intro { max-width:760px; } .small { font-size:11px; color:#52616d; }
    .cards { display:grid; grid-template-columns:1fr 1fr; gap:12px; margin-top:18px; }
    .card { border:1px solid #d8e1e5; border-radius:9px; padding:12px; break-inside:avoid; }
    .card h3 { margin:0; font-size:15px; } .pid { color:#237b85; margin-right:7px; }
    .views { display:grid; grid-template-columns:repeat(3,1fr); gap:3px; margin:7px 0; }
    .art { display:block; width:100%; aspect-ratio:1.125; object-fit:contain; }
    .caption { text-align:center; color:#62747e; font-size:9px; }
    .ipa { font-family:'Arial Unicode MS','Charis SIL','Doulos SIL',Arial,sans-serif; font-size:18px; line-height:1.65; }
    .card p { margin:4px 0; } .card .ipa { min-height:30px; }
    table { width:100%; border-collapse:collapse; margin:12px 0; table-layout:fixed; font-size:11px; }
    th { text-align:left; background:#eaf3f4; color:#185b65; } td,th { padding:6px 8px; border-bottom:1px solid #dbe4e8; vertical-align:top; overflow-wrap:anywhere; }
    tr { break-inside:avoid; } td.ipa { font-size:16px; line-height:1.45; } .notice { border-left:3px solid #25818b; background:#f0f7f8; padding:10px 13px; margin:14px 0; }
    a { color:#176d7b; } footer { border-top:1px solid #dbe4e8; margin-top:18px; padding-top:8px; font-size:10px; color:#61717b; }
    button { margin:12px 0; padding:8px 15px; cursor:pointer; } .badge { font-weight:bold; color:#176d7b; }
    @media print { body { background:white; font-size:10px; -webkit-print-color-adjust:exact; print-color-adjust:exact; }
      .page { max-width:none; margin:0; padding:0; break-after:page; } .page:last-child { break-after:auto; }
      h1 { font-size:26px; } h2 { font-size:21px; } .cards { grid-template-columns:1fr; gap:12px; margin-top:12px; }
      .card { padding:10px; display:grid; grid-template-columns:58% 40%; column-gap:2%; align-items:center; }
      .card h3 { grid-column:1/-1; } .card .views { grid-column:1; grid-row:2/4; }
      .card p { grid-column:2; } .card .ipa { grid-row:2; }
      .card h3 { font-size:13px; } .card .ipa { font-size:16px; min-height:26px; } .card p { font-size:10px; }
      .small { font-size:9px; } table { font-size:9px; } td,th { padding:4px 6px; } td.ipa { font-size:14px; }
      button { display:none; } a { text-decoration:none; color:inherit; }
    }
    '''
    out=['<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">',
         '<title>IPA viseme chart - front, 45 degrees and profile</title><style>'+css+'</style><body>']
    # Four cards per page keep all three views legible in print.
    for start in (0,4,8):
        out.append('<section class="page"><div class="eyebrow">PDG / lipsync reference</div>')
        out.append('<h1>IPA viseme chart</h1>' if start==0 else '<h2>Mouth poses, three views</h2>')
        out.append(f'<p class="intro">Poses {start+1:02d}-{start+4:02d} / front, 45 degrees, side. Each image serves every symbol listed on its card.</p>')
        if start==0:
            out.append('<p class="notice">A practical animation grouping of the IPA 2020 chart. Shared images mean similar external appearance, not identical pronunciation. Tongue, airflow and laryngeal distinctions often remain hidden. Match the speaker and surrounding sounds.</p><button onclick="window.print()">Print / save PDF</button>')
        out.append('<div class="cards">')
        for i in range(start,start+4):
            pid,label,note=POSES[i]
            symbols=' '.join(e['symbol'] for e in entries if e['pose']==pid)
            out.append(f'<article class="card"><h3><span class="pid">{pid}</span>{esc(label)}</h3><div class="views">')
            for angle,caption in [('front','FRONT'),('45deg','45°'),('side','SIDE')]:
                out.append(f'<div><img class="art" alt="{esc(label)}, {caption}" src="poses/{pid}-{angle}.png"><div class="caption">{caption}</div></div>')
            out.append(f'</div><p class="ipa">{esc(symbols)}</p><p>{esc(note)}</p></article>')
        out.append('</div><footer>Shared pose IDs are stable across all views. P08 is a context fallback for many internal consonants, not their mandatory mouth shape. See the segment index for exceptions.</footer></section>')
    # Compact, explicit symbol index, sorted by the source chart categories.
    groups=[(C+' (1/3)',entries_for(C)[:20]),(C+' (2/3)',entries_for(C)[20:40]),
            (C+' (3/3)',entries_for(C)[40:]),(V,entries_for(V)),
            ('Non-pulmonic consonants and additional symbols',entries_for(N)+entries_for(E)+entries_for(O))]
    for title,rows in groups:
        out.append(f'<section class="page"><div class="eyebrow">Every printed segment / lookup</div><h2>{esc(title)}</h2>')
        out.append('<p class="small">Default poses are starting points. Apply context, modifiers and motion notes before choosing an animation frame.</p><table><colgroup><col style="width:9%"><col style="width:34%"><col style="width:9%"><col style="width:48%"></colgroup><thead><tr><th>IPA</th><th>Sound</th><th>Pose</th><th>Context / motion</th></tr></thead><tbody>')
        for e in rows:
            note=' '.join(filter(None,[e['note'],e['motion']])) or 'Sustain the indicated contact/aperture; blend with surrounding sounds.'
            out.append(f'<tr><td class="ipa">{esc(e["symbol"])}</td><td>{esc(e["name"])}</td><td class="badge">{e["pose"]}</td><td>{esc(note)}</td></tr>')
        out.append('</tbody></table><footer>Coverage: 59 pulmonic consonants + 28 vowels + 10 non-pulmonic consonants + 10 other symbols = 107 base symbols. The 4 printed ejective examples are also indexed.</footer></section>')
    for start in (0,16):
        out.append('<section class="page"><div class="eyebrow">Composition rules</div><h2>Diacritics and secondary gestures</h2><p>Modifiers inherit the base sound image. They may change its timing, tongue gesture, aperture or rounding; they do not each need a duplicate picture.</p><table><colgroup><col style="width:17%"><col style="width:28%"><col style="width:55%"></colgroup><thead><tr><th>Mark</th><th>Meaning</th><th>Animation rule</th></tr></thead><tbody>')
        for m in modifiers[start:start+16]:
            out.append(f'<tr><td class="ipa">{esc(m["symbols"])}</td><td>{esc(m["name"])}</td><td>{esc(m["rule"])}</td></tr>')
        out.append('</tbody></table><p class="small">The dotted circle is a placeholder for the base symbol. Ejective ʼ appears in the non-pulmonic section of the IPA chart. Combining marks can have canonically equivalent Unicode spellings.</p></section>')
    out.append('<section class="page"><div class="eyebrow">Motion and prosody</div><h2>Timing, pitch and combined sounds</h2><table><colgroup><col style="width:27%"><col style="width:29%"><col style="width:44%"></colgroup><thead><tr><th>Symbols</th><th>Meaning</th><th>Animation rule</th></tr></thead><tbody>')
    for s,n,r in prosody:
        out.append(f'<tr><td class="ipa">{esc(s)}</td><td>{esc(n)}</td><td>{esc(r)}</td></tr>')
    out.append('</tbody></table><h2>Example sequences</h2><table><colgroup><col style="width:20%"><col style="width:24%"><col style="width:56%"></colgroup>')
    for s,p,n in combinations:
        out.append(f'<tr><td class="ipa">{esc(s)}</td><td>{" → ".join(p)}</td><td>{esc(n)}</td></tr>')
    out.append('</table><p class="small">Diphthongs are examples, not an exhaustive inventory. Any vowel sequence can be interpolated. A still image is insufficient for trills, clicks, taps and release gestures.</p></section>')
    out.append('''<section class="page"><div class="eyebrow">Use and provenance</div><h2>Using this chart in a rig</h2>
    <p>Begin with the symbol lookup, then apply modifiers and neighboring vowel shapes. For back-tongue, uvular, pharyngeal, epiglottal and glottal sounds, reuse the surrounding vowel aperture and rounding rather than forcing the default P08 image.</p>
    <p>Anticipate rounding before a rounded vowel and preserve it through nearby consonants when the speaker does. Mouth shape varies continuously. Blend jaw height, lip width, rounding and tongue visibility instead of switching mechanically among still pictures.</p>
    <p>The three angles show external appearance. A profile view is not a sagittal cutaway and does not reveal the hidden tongue root, soft palate, glottis or epiglottis. These illustrations are artistic rig references, not measured anatomical diagrams. Dental contact, lip compression and tongue protrusion require speaker-specific adjustments.</p>
    <h2>Files</h2><p><b>ipa-viseme-map.json</b> contains the full symbol lookup, motion notes, modifier rules, aliases and image paths. <b>ipa-viseme-map.csv</b> is the flat segment lookup. <b>poses/</b> contains 36 reusable PNG images: 12 poses at three angles. Every sound sharing a pose refers to the same image file.</p>
    <p>The atlases have four columns and three rows, in reading order P01-P12. Row gutters are unequal: use the reviewed pixel rectangles in atlas-layout.json instead of dividing the height into exact thirds. The individual PNGs are direct cell exports. There is no duplicate mouth image per sound.</p>
    <h2>Scope and sources</h2><p>Symbol inventory follows the local <a href="IPA_chart_2020.svg">IPA_chart_2020.svg</a>. The official chart defines phonetic categories; the viseme grouping here is an authored, deliberately approximate animation scheme and is not endorsed by the International Phonetic Association.</p>
    <p><a href="https://www.internationalphoneticassociation.org/content/ipa-chart-archive">International Phonetic Association: chart archive (2020)</a><br><a href="https://www.internationalphoneticassociation.org/IPAcharts/IPA_charts_EI/IPA_charts_EI.html">International Phonetic Association: interactive chart</a></p>
    <p>No finite chart enumerates every possible modified sound or combination. This reference includes every segment symbol on the supplied chart and compositional handling of its diacritics and suprasegmentals. ExtIPA and additional specialist transcription systems are outside this inventory.</p>
    <p class="small">Mouth artwork generated with the built-in imagegen tool. Prompts are recorded in artwork-prompts.json. The source IPA chart is retained unchanged. IPA chart copyright belongs to the International Phonetic Association; its chart is available under CC BY-SA 4.0. The newly authored pose groupings and artwork are distinct from the official chart.</p></section></body></html>''')
    (ROOT/'ipa-viseme-chart.html').write_text('\n'.join(out))

def entries_for(category):
    return [e for e in entries if e['category']==category]

if __name__ == '__main__':
    main()
