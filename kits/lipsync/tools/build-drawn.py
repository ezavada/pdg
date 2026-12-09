#!/usr/bin/env python3
"""Build a small, three-tone vector mouth set from the kit's illustrations.

Uses the same source registration and immutable dental reference as realistic.
No runtime Python, raster textures, gradients or animation are required.
"""
from pathlib import Path
import argparse
import hashlib
import importlib.util
import json
import cv2
import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('reconstruct', ROOT / 'tools/reconstruct-mouths.py')
ref = importlib.util.module_from_spec(spec)
spec.loader.exec_module(ref)
PALETTE = {
    'lip': ['#b74355', '#ed737d', '#ffb1a7'],
    'oral': ['#30121e', '#632b3a', '#8d3f4b'],
    'tongue': ['#ad4257', '#e67c89', '#ffacaa'],
    'tooth': ['#a98b87', '#ded2bc', '#fff5dd'],
}

def smooth(mask, sigma=1.4):
    return (cv2.GaussianBlur(mask.astype(np.float32), (0, 0), sigma) >= .5).astype(np.uint8)

def region(mask, size=7, minimum=30):
    mask = cv2.morphologyEx(mask.astype(np.uint8), cv2.MORPH_CLOSE, np.ones((size, size), np.uint8))
    mask = smooth(mask, 1.5)
    if np.count_nonzero(mask) < minimum:
        return np.zeros_like(mask)
    return ref.solid(ref.largest(mask))

def poly_mask(points, shape, anchor=(0, 0)):
    mask = np.zeros(shape, np.uint8)
    if len(points) >= 3:
        cv2.fillPoly(mask, [(np.asarray(points) + anchor).round().astype(np.int32)], 1)
    return mask

def path(mask, anchor, count, fallback=(0, 0)):
    """Fixed winding, leftmost start and point count for each semantic slot.

    Empty slots collapse at a material landmark and keep their identity. This
    prepares editable geometry without implementing interpolation or clocks.
    """
    contours, _ = cv2.findContours(mask, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_NONE)
    if not contours:
        return {'visible': False, 'points': [list(fallback) for _ in range(count)]}
    contour = max(contours, key=cv2.contourArea)
    if cv2.contourArea(contour) < 2:
        return {'visible': False, 'points': [list(fallback) for _ in range(count)]}
    points = cv2.approxPolyDP(contour, .65, True).reshape(-1, 2).astype(float)
    signed = np.sum(points[:, 0] * np.roll(points[:, 1], -1) - points[:, 1] * np.roll(points[:, 0], -1))
    if signed < 0:
        points = points[::-1]
    start = np.lexsort((points[:, 1], points[:, 0]))[0]
    points = np.roll(points, -start, axis=0)
    closed = np.vstack([points, points[0]])
    distance = np.r_[0, np.cumsum(np.linalg.norm(np.diff(closed, axis=0), axis=1))]
    steps = np.linspace(0, distance[-1], count, endpoint=False)
    sampled = np.column_stack([np.interp(steps, distance, closed[:, axis]) for axis in [0, 1]])
    # A short cyclic filter removes pixel-scale stair steps while preserving
    # the traced silhouette and commissures at the illustration's scale.
    sampled = (np.roll(sampled, 1, axis=0) + 6 * sampled + np.roll(sampled, -1, axis=0)) / 8
    return {'visible': True, 'points': np.round(sampled - anchor, 2).tolist()}

def slot(name, material, tone, mask, anchor, count=48, fallback=(0, 0)):
    return {'id': name, 'material': material, 'tone': tone, **path(mask, anchor, count, fallback)}

def tooth_regions(rgb, mask):
    """One shared arch: dark joints, dentine base, enamel light. Three colors.

    The narrow dark valleys remain part of the base arch; broad enamel islands
    keep the actual camera-dependent tooth spacing rather than invented grids.
    """
    bright = cv2.GaussianBlur(rgb[:, :, 1].astype(np.float32), (0, 0), .8)
    base = ((bright > 148) & (mask != 0)).astype(np.uint8)
    light = ((bright > 206) & (mask != 0)).astype(np.uint8)
    return mask, base, light

def components(mask, limit):
    count, labels, stats, centers = cv2.connectedComponentsWithStats(mask, 8)
    keep = sorted(range(1, count), key=lambda i: stats[i, cv2.CC_STAT_AREA], reverse=True)[:limit]
    keep = [i for i in keep if stats[i, cv2.CC_STAT_AREA] >= 9]
    keep.sort(key=lambda i: centers[i, 0])
    return [(labels == i).astype(np.uint8) for i in keep] + [np.zeros_like(mask)] * (limit - len(keep))

def tooth_slots(rgb, mask, anchor, prefix):
    dark, base, light = tooth_regions(rgb, mask)
    result = [slot(prefix + '.shadow', 'tooth', 0, dark, anchor, 96)]
    # At most eight enamel islands per arch, with three shades total. Individual
    # islands are static in upper-jaw space and share their source geometry.
    for tone, masks in [(1, components(base, 8)), (2, components(light, 8))]:
        for i, item in enumerate(masks):
            result.append(slot(f'{prefix}.{tone}.{i}', 'tooth', tone, item, anchor, 64 if tone == 1 else 32))
    return result

def transform_lower(array, item, reference, shape):
    theta = item['angle'] - reference['angle']
    cs, sn = np.cos(theta), np.sin(theta)
    source, target = np.asarray(reference['anchor']), np.asarray(item['anchor'])
    matrix = np.array([[cs, -sn, target[0] - cs * source[0] + sn * source[1]],
                       [sn, cs, target[1] - sn * source[0] - cs * source[1]]], np.float32)
    return cv2.warpAffine(array, matrix, (shape[1], shape[0]), flags=cv2.INTER_NEAREST)

def build(root, output):
    # The detailed asset supplies the already reviewed, registered apertures and
    # the same rigid lower-jaw registration. Its thousands of paint regions are
    # not copied into the drawn set.
    import gzip
    detailed = json.loads(gzip.decompress((root / 'src/realistic/mouth-traces.json.gz').read_bytes()))
    dental_bytes = (root / 'src/realistic/mouth-teeth.json').read_bytes()
    dental = json.loads(dental_bytes)
    assert hashlib.sha256(dental_bytes).hexdigest() == detailed['dentalReferenceSha256'], 'Rebuild the realistic contour/dental pair together first'
    for file, digest in detailed['source'].items():
        assert hashlib.sha256((root / file).read_bytes()).hexdigest() == digest, f'Source changed: {file}; reconstruct realistic contours first'
    result = {'version': 1, 'palette': PALETTE, 'source': detailed['source'],
              'dentalReferenceSha256': hashlib.sha256(dental_bytes).hexdigest(), 'views': {}}
    for angle in ref.ANGLES:
        dental_view = dental['views'][angle]
        rgb_ref = np.array(Image.open(root / dental_view['source']).convert('RGB'))
        source_anchor = detailed['views'][angle]['poses']['P07']['anchor']
        # Work in a padded head coordinate canvas for fixed dental placement.
        origin = np.array([300, 130])
        canvas_shape = (450, 650)
        head_rgb = ref.shifted(rgb_ref, *(origin - source_anchor), canvas_shape)
        upper = poly_mask(dental_view['upper']['contour'], canvas_shape, origin)
        lower = poly_mask(dental_view['lower']['contour'], canvas_shape, origin)
        upper_slots = tooth_slots(head_rgb, upper, origin, 'upper-teeth')
        lower_slots = tooth_slots(head_rgb, lower, origin, 'lower-teeth')
        view = {'display': detailed['views'][angle]['display'], 'poses': {},
                'dental': {'upper': upper_slots, 'lower': lower_slots},
                'upperTeeth': dental_view['upper']['contour'], 'lowerTeeth': dental_view['lower']['contour'],
                'lowerRegistration': dental_view['lower']['registration']}
        for pid in ref.IDS:
            p = detailed['views'][angle]['poses'][pid]
            rgb = np.array(Image.open(root / 'poses' / f'{pid}-{angle}.png').convert('RGB'))
            shape = rgb.shape[:2]
            anchor = np.asarray(p['anchor'])
            outer = poly_mask(p['outer'], shape, anchor)
            original_upper = ref.upper_mask(rgb, outer, angle, pid)
            original_lower = ref.lower_mask(rgb, outer, angle, pid)
            opening = poly_mask(p['opening'], shape, anchor)
            if opening.any():
                # The detailed renderer's aperture metadata follows dark
                # pixels and cuts around tongue/teeth. Fill that oral envelope
                # for the semantic cavity, including both source tooth rows.
                envelope = cv2.findNonZero(opening | original_upper | original_lower)
                cv2.fillConvexPoly(opening, cv2.convexHull(envelope), 1)
                opening &= outer
            lips = outer & (1 - opening)
            blurred = cv2.GaussianBlur(rgb.astype(np.float32), (0, 0), 3)
            rr, gg, bb = [blurred[:, :, i] for i in range(3)]
            yy = np.indices(shape)[0]
            # Split at the source commissure/aperture center in each column.
            split = np.full(shape[1], anchor[1], float)
            for x in range(shape[1]):
                ys = np.flatnonzero(opening[:, x])
                if len(ys): split[x] = (ys[0] + ys[-1]) / 2
            top = yy < split[None, :]
            layers = [slot('lips.base', 'lip', 1, outer, anchor, 112)]
            for name, half in [('upper', top), ('lower', ~top)]:
                shadow = region((lips & half & (rr < 220)).astype(np.uint8), 9) & outer
                highlight = region((lips & half & (rr > 244) & (gg > 111)).astype(np.uint8), 11) & outer
                layers.append(slot(name + '-lip.shadow', 'lip', 0, shadow, anchor, 64))
                layers.append(slot(name + '-lip.light', 'lip', 2, highlight, anchor, 48))
            layers.append(slot('oral.base', 'oral', 1, opening, anchor, 96))
            dark = region((opening & (rr < 91)).astype(np.uint8), 13) & opening
            layers.append(slot('oral.shadow', 'oral', 0, dark, anchor, 64))
            # Tongue is a single coherent surface, including the TH tip and the
            # raised alveolar pose. Keep it in front of the lower dental arch.
            tongue = region((opening & (yy > anchor[1] + 3) & (rr > 143) & (gg > 45) & (rr > 1.35 * gg) & (rr > 1.15 * bb)).astype(np.uint8), 7) & opening
            if pid == 'P03' and angle == 'side':
                # The TH tongue projects beyond the profile aperture. Recover
                # its silhouette with a small source-space tracing; its pink
                # color touches the lower lip and defeats color-only isolation.
                profile_tip = [[150, 157], [166, 153], [187, 151], [208, 152],
                    [230, 155], [250, 160], [269, 169], [282, 180], [288, 190],
                    [287, 198], [281, 204], [271, 206], [256, 205], [237, 201],
                    [216, 194], [195, 184], [177, 174], [162, 165]]
                tongue = smooth(poly_mask(profile_tip, shape), .8) & outer
            if pid in ['P01', 'P02', 'P04', 'P06', 'P07', 'P10']:
                tongue[:] = 0
            tongue_shadow = region((tongue & (rr < 190)).astype(np.uint8), 9) & tongue
            tongue_light = region((tongue & (rr > 225) & (gg > 95)).astype(np.uint8), 9) & tongue
            # Render teeth from the shared canonical regions, clipped only at
            # the aperture. Fragment slots are stable left/right pieces.
            head_open = ref.shifted(opening, *(origin - anchor), canvas_shape)
            lower_visibility = np.zeros(shape, np.uint8)
            if original_lower.any():
                near = cv2.dilate(original_lower, np.ones((9, 9), np.uint8))
                cv2.fillConvexPoly(lower_visibility, cv2.convexHull(cv2.findNonZero(near)), 1)
            lower_visibility &= opening
            if pid == 'P03':
                lower_visibility &= 1 - tongue
            lower_visibility = ref.shifted(lower_visibility, *(origin - anchor), canvas_shape)
            lower_target = dict(p['lowerTransform'])
            lower_target['anchor'] = (np.asarray(lower_target['anchor']) + origin).tolist()
            lower_reference = dict(dental_view['lower']['registration'])
            lower_reference['anchor'] = (np.asarray(lower_reference['anchor']) + origin).tolist()
            def visible_teeth(source, lower_row=False):
                out = []
                for item in source:
                    mask = poly_mask(item['points'], canvas_shape, origin) if item['visible'] else np.zeros(canvas_shape, np.uint8)
                    if lower_row:
                        mask = transform_lower(mask, lower_target, lower_reference, canvas_shape)
                        if not p['lowerTransform']['visible']: mask[:] = 0
                        mask &= lower_visibility
                    mask &= head_open
                    fallback = np.mean(item['points'], axis=0).tolist()
                    pieces = components(mask, 2) if lower_row and item['tone'] < 2 else [mask]
                    for i, piece in enumerate(pieces):
                        name = item['id'] + (f'.piece{i}' if len(pieces) > 1 else '')
                        out.append(slot(name, 'tooth', item['tone'], piece, origin, len(item['points']), fallback))
                return out
            layers += [slot('tongue.base', 'tongue', 1, tongue, anchor, 72),
                       slot('tongue.shadow', 'tongue', 0, tongue_shadow, anchor, 48),
                       slot('tongue.light', 'tongue', 2, tongue_light, anchor, 48)]
            layers += visible_teeth(lower_slots, True)
            layers += visible_teeth(upper_slots)
            if pid == 'P01':
                # The closed seam is part of the lip's shadow tone, not a
                # fourth ink color. Trace the dark source center band.
                seam = region((lips & (np.abs(yy - anchor[1]) < 8) & (rr < 196)).astype(np.uint8), 9, 12)
            else:
                seam = np.zeros(shape, np.uint8)
            layers.append(slot('lips.seam', 'lip', 0, seam, anchor, 64))
            silhouette = poly_mask(layers[0]['points'], shape, anchor)
            silhouette_iou = np.count_nonzero(silhouette & outer) / np.count_nonzero(silhouette | outer)
            view['poses'][pid] = {'anchor': p['anchor'], 'outer': p['outer'], 'opening': ref.outline_points(opening, anchor.tolist()),
                                   'lowerTransform': p['lowerTransform'], 'layers': layers,
                                   'silhouetteIoU': round(silhouette_iou, 5)}
            print(angle, pid, sum(layer['visible'] for layer in layers), 'visible shapes', flush=True)
        # Discard slots unused by every pose in this camera. Remaining slots
        # retain the same order and point counts in all twelve mouth forms.
        used = {layer['id'] for p in view['poses'].values() for layer in p['layers'] if layer['visible']}
        for p in view['poses'].values():
            p['layers'] = [layer for layer in p['layers'] if layer['id'] in used]
        for row in ['upper', 'lower']:
            view['dental'][row] = [layer for layer in view['dental'][row] if layer['visible']]
        result['views'][angle] = view
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(json.dumps(result, separators=(',', ':')) + '\n')
    print('Wrote', output, output.stat().st_size, 'bytes')

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=ROOT)
    parser.add_argument('--output', type=Path, default=ROOT / 'src/drawn/mouth-shapes.json')
    args = parser.parse_args()
    build(args.root, args.output)
