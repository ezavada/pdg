#!/usr/bin/env python3
"""Create inked anime mouth vectors from the registered drawn apertures.

The form is redrawn as thin lip rims, broad enamel bands, and two-tone tongue
and cavity surfaces. It does not copy the source's lip mass or tooth islands.
Requires the same numpy/OpenCV build environment as build-drawn.py; runtime
uses only the generated JSON and native PDG retained polygons.
"""
from pathlib import Path
import argparse
import hashlib
import json
import cv2
import numpy as np

ROOT = Path(__file__).resolve().parents[1]
ORIGIN = np.array([300, 130])
SHAPE = (450, 650)
PALETTE = {
    'lip': ['#754358', '#c48b9a', '#e8bcc4'],
    'oral': ['#211725', '#472b42', '#714556'],
    'tongue': ['#b95873', '#ef91a1', '#ffbdc4'],
    'tooth': ['#9898b1', '#c5cadc', '#fff6ec'],
}


def mask(points):
    result = np.zeros(SHAPE, np.uint8)
    if len(points) >= 3:
        cv2.fillPoly(result, [(np.asarray(points) + ORIGIN).round().astype(np.int32)], 1)
    return result


def from_layer(pose, name):
    result = np.zeros(SHAPE, np.uint8)
    for layer in pose['layers']:
        if layer['visible'] and (layer['id'] == name or layer['id'].startswith(name + '.piece')):
            result |= mask(layer['points'])
    return result


def smooth(source, sigma=1):
    return (cv2.GaussianBlur(source.astype(np.float32), (0, 0), sigma) >= .5).astype(np.uint8)


def samples(source, count=64, fallback=(0, 0)):
    contours, _ = cv2.findContours(source, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_NONE)
    if not contours:
        return {'visible': False, 'points': [list(fallback) for _ in range(count)]}
    poly = max(contours, key=cv2.contourArea)
    if cv2.contourArea(poly) < 3:
        return {'visible': False, 'points': [list(fallback) for _ in range(count)]}
    points = cv2.approxPolyDP(poly, .75, True).reshape(-1, 2).astype(float)
    area = np.sum(points[:, 0] * np.roll(points[:, 1], -1) - points[:, 1] * np.roll(points[:, 0], -1))
    if area < 0:
        points = points[::-1]
    start = np.lexsort((points[:, 1], points[:, 0]))[0]
    points = np.roll(points, -start, axis=0)
    closed = np.vstack([points, points[0]])
    distance = np.r_[0, np.cumsum(np.linalg.norm(np.diff(closed, axis=0), axis=1))]
    steps = np.linspace(0, distance[-1], count, endpoint=False)
    points = np.column_stack([np.interp(steps, distance, closed[:, axis]) for axis in [0, 1]])
    points = (np.roll(points, 1, axis=0) + 10 * points + np.roll(points, -1, axis=0)) / 12
    return {'visible': True, 'points': np.round(points - ORIGIN, 2).tolist()}


def slot(name, material, tone, source, count=64, outline=False):
    return {'id': name, 'material': material, 'tone': tone, 'outline': outline, **samples(source, count)}


def parts(source, limit=2):
    n, labels, stats, centers = cv2.connectedComponentsWithStats(source, 8)
    keep = sorted(range(1, n), key=lambda i: stats[i, cv2.CC_STAT_AREA], reverse=True)[:limit]
    keep = [i for i in keep if stats[i, cv2.CC_STAT_AREA] >= 5]
    keep.sort(key=lambda i: centers[i, 0])
    return [(labels == i).astype(np.uint8) for i in keep] + [np.zeros(SHAPE, np.uint8)] * (limit - len(keep))


def band(source, upper=True):
    """Shade in fixed arch coordinates rather than fitting to each mouth."""
    result = source.copy()
    yy = np.indices(SHAPE)[0]
    for x in np.flatnonzero(np.any(source, axis=0)):
        ys = np.flatnonzero(source[:, x])
        edge = ys[0] + .24 * (ys[-1] - ys[0]) if upper else ys[-1] - .27 * (ys[-1] - ys[0])
        result[:, x] &= (yy[:, x] <= edge if upper else yy[:, x] >= edge).astype(np.uint8)
    return result


def build(root, output):
    source_file = root / 'src/drawn/mouth-shapes.json'
    source_bytes = source_file.read_bytes()
    source = json.loads(source_bytes)
    result = {'version': 1, 'palette': PALETTE, 'source': source['source'],
              'drawnSourceSha256': hashlib.sha256(source_bytes).hexdigest(),
              'dentalReferenceSha256': source['dentalReferenceSha256'], 'views': {}}
    yy, xx = np.indices(SHAPE)
    for angle, reference in source['views'].items():
        view = {key: reference[key] for key in ['display', 'upperTeeth', 'lowerTeeth', 'lowerRegistration']}
        view['poses'], view['dental'] = {}, {}
        canonical_upper = mask(reference['upperTeeth'])
        canonical_lower = mask(reference['lowerTeeth'])
        upper_shade = band(canonical_upper)
        for name, teeth in [('upper', canonical_upper), ('lower', canonical_lower)]:
            view['dental'][name] = [slot(name + '-teeth.base', 'tooth', 2, teeth, 80, True),
                                    slot(name + '-teeth.shadow', 'tooth', 1, band(teeth, name == 'upper'), 64)]
        for pid, pose in reference['poses'].items():
            opening = smooth(mask(pose['opening']), .7)
            tongue = smooth(from_layer(pose, 'tongue.base'), .7)
            closed = not np.any(opening)
            if closed:
                seam = from_layer(pose, 'lips.seam')
                # Preserve the authored commissures, replacing full lips with
                # a clean, slightly thickened closure line.
                body = cv2.dilate(seam, cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (5, 5)))
            else:
                seam = np.zeros(SHAPE, np.uint8)
                body = cv2.dilate(opening, cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (11, 11))) | tongue
            body = smooth(body, 1)
            # Two small, solid lip tones replace the broad realistic lip mass.
            split = np.full(SHAPE[1], ORIGIN[1], float)
            for x in np.flatnonzero(np.any(opening, axis=0)):
                ys = np.flatnonzero(opening[:, x])
                split[x] = (ys[0] + ys[-1]) / 2
            top = (yy < split[None, :]).astype(np.uint8)
            lip_shadow = body & top
            lip_light = np.zeros(SHAPE, np.uint8)
            xs = np.flatnonzero(np.any(opening if not closed else body, axis=0))
            if len(xs):
                middle_left = xs[0] + .30 * (xs[-1] - xs[0])
                middle_right = xs[0] + .65 * (xs[-1] - xs[0])
                for x in xs:
                    if middle_left <= x <= middle_right:
                        ys = np.flatnonzero(opening[:, x] if not closed else body[:, x])
                        if len(ys):
                            edge = ys[-1]
                            lip_light[max(0, edge + (1 if not closed else -1)):edge + (3 if not closed else 1), x] = 1
            lip_light &= body
            oral_shadow = opening & (yy < split[None, :]).astype(np.uint8)
            # Single enamel bands keep their reviewed camera-dependent arch
            # silhouettes and fixed upper-jaw location, without tooth islands.
            upper = from_layer(pose, 'upper-teeth.shadow')
            lower = from_layer(pose, 'lower-teeth.shadow')
            # Give TH and L a clear, coherent tongue ahead of the lower teeth.
            if pid == 'P03':
                lower &= 1 - tongue
            layers = [slot('lip.rim', 'lip', 1, body, 96, True),
                      slot('upper-lip.ink', 'lip', 0, lip_shadow, 64),
                      slot('oral.base', 'oral', 1, opening, 96, True),
                      slot('oral.shadow', 'oral', 0, oral_shadow, 64)]
            for i, piece in enumerate(parts(lower)):
                layers += [slot(f'lower-teeth.base.{i}', 'tooth', 2, piece, 64, True),
                           slot(f'lower-teeth.shadow.{i}', 'tooth', 1, band(piece, False), 48)]
            tongue_shadow = band(tongue, False)
            layers += [slot('tongue.base', 'tongue', 1, tongue, 72, True),
                       slot('tongue.shadow', 'tongue', 0, tongue_shadow, 48),
                       slot('upper-teeth.base', 'tooth', 2, upper, 80, True),
                       slot('upper-teeth.shadow', 'tooth', 1, upper & upper_shade, 64),
                       slot('lower-lip.light', 'lip', 2, smooth(lip_light, .45), 32),
                       slot('lips.seam', 'lip', 0, seam, 64)]
            view['poses'][pid] = {'anchor': pose['anchor'], 'outer': samples(body, 96)['points'],
                                  'opening': samples(opening, 96)['points'] if not closed else [],
                                  'lowerTransform': pose['lowerTransform'], 'layers': layers}
            print(angle, pid, sum(layer['visible'] for layer in layers), 'visible shapes', flush=True)
        result['views'][angle] = view
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps(result, separators=(',', ':')) + '\n')
    print('Wrote', output, output.stat().st_size, 'bytes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=ROOT)
    parser.add_argument('--output', type=Path)
    args = parser.parse_args()
    build(args.root, args.output or args.root / 'src/anime/mouth-shapes.json')
