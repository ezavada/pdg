#!/usr/bin/env python3
"""Reconstruct the supplied illustrated mouth contours as PDG vector layers.

Build-time dependencies only: numpy, Pillow, opencv-python-headless.
Source PNGs are read unchanged. Generated geometry is consumed by mouth.js.
"""
from pathlib import Path
import argparse
import hashlib
import json
import gzip
import tempfile
import cv2
import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
ANGLES = ['front', '45deg', 'side']
IDS = [f'P{i:02}' for i in range(1, 13)]
UPPER_CUT = {
    'front': [0, 190, 164, 168, 145, 0, 168, 162, 160, 0, 165, 155],
    '45deg': [0, 185, 157, 166, 145, 0, 165, 163, 155, 0, 155, 145],
    'side': [0, 175, 164, 168, 150, 0, 169, 165, 150, 0, 155, 145],
}
ANCHOR_X = {'front': 190, '45deg': 236, 'side': 252}
DISPLAY = {'front': [170, 76, .77], '45deg': [188, 76, .77], 'side': [211, 76, .77]}

def largest(mask):
    count, labels, stats, _ = cv2.connectedComponentsWithStats(mask.astype(np.uint8), 8)
    if count < 2:
        return np.zeros_like(mask, dtype=np.uint8)
    return (labels == 1 + np.argmax(stats[1:, cv2.CC_STAT_AREA])).astype(np.uint8)

def solid(mask):
    mask = mask.astype(np.uint8)
    flood = np.pad(mask, 1)
    cv2.floodFill(flood, None, (0, 0), 2)
    return ((flood[1:-1, 1:-1] != 2) | (mask != 0)).astype(np.uint8)

def mouth_mask(rgb):
    r, g, b = [rgb[:, :, i].astype(float) for i in range(3)]
    hsv = cv2.cvtColor(rgb, cv2.COLOR_RGB2HSV)
    red = (((hsv[:, :, 0] < 8) | (hsv[:, :, 0] > 170)) &
           (hsv[:, :, 1] > 65) & (hsv[:, :, 2] > 125)).astype(np.uint8)
    red = cv2.morphologyEx(red, cv2.MORPH_CLOSE, np.ones((5, 5), np.uint8))
    count, labels, stats, _ = cv2.connectedComponentsWithStats(red, 8)
    keep = [i for i in range(1, count) if stats[i, cv2.CC_STAT_AREA] >= 150]
    red = np.isin(labels, keep).astype(np.uint8)
    points = cv2.findNonZero(red)
    if points is None:
        raise ValueError('No illustrated lips found')
    hull = np.zeros_like(red)
    cv2.fillConvexPoly(hull, cv2.convexHull(points), 1)
    dark_edge = (r < 145) & (g < 95) & (b < 100) & (hull != 0)
    tooth = (r > 145) & (g > 110) & (b > 95) & (r - b < 80) & (r - g < 45) & (g - b < 45) & (hull != 0)
    joined = red | dark_edge.astype(np.uint8) | tooth.astype(np.uint8)
    joined = cv2.morphologyEx(joined, cv2.MORPH_CLOSE, np.ones((3, 3), np.uint8))
    return solid(largest(joined)) & object_mask(rgb)

def object_mask(rgb):
    value = rgb.astype(np.int16)
    nonwhite = ((value.max(axis=2) - value.min(axis=2) > 20) | (value.min(axis=2) < 200)).astype(np.uint8)
    return solid(largest(nonwhite))

def white_components(rgb, mask):
    r, g, b = [rgb[:, :, i].astype(float) for i in range(3)]
    white = ((r > 145) & (g > 110) & (b > 95) & (r - b < 80) & (r - g < 45) & (g - b < 45) & (mask != 0)).astype(np.uint8)
    count, labels, stats, centers = cv2.connectedComponentsWithStats(white, 8)
    components = []
    for i in range(1, count):
        x, y, w, h, area = map(int, stats[i])
        if area >= 25 and w >= 4 and h >= 4:
            components.append({'label': i, 'bounds': [x, y, w, h], 'area': area,
                               'center': [round(float(c), 2) for c in centers[i]]})
    return white, labels, sorted(components, key=lambda c: c['center'][1])

def load(root, angle, pid):
    filename = root / 'poses' / f'{pid}-{angle}.png'
    rgb = np.array(Image.open(filename).convert('RGB'))
    mask = mouth_mask(rgb)
    return rgb, mask, white_components(rgb, mask)

def contour(mask, epsilon=.4):
    contours, _ = cv2.findContours(mask.astype(np.uint8), cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
    if not contours:
        return []
    path = max(contours, key=cv2.contourArea)
    return cv2.approxPolyDP(path, epsilon, True).reshape(-1, 2).tolist()

def upper_mask(rgb, mask, angle, pid):
    r, g, b = [rgb[:, :, i].astype(float) for i in range(3)]
    cut = UPPER_CUT[angle][int(pid[1:]) - 1]
    if cut == 0:
        return np.zeros(mask.shape, np.uint8)
    y = np.indices(mask.shape)[0]
    white = ((r > 145) & (g > 110) & (b > 95) & (r - b < 80) &
             (r - g < 45) & (g - b < 45) & (mask != 0) & (y < cut)).astype(np.uint8)
    count, labels, stats, _ = cv2.connectedComponentsWithStats(white, 8)
    keep = [i for i in range(1, count) if stats[i, cv2.CC_STAT_AREA] >= 20]
    white = np.isin(labels, keep).astype(np.uint8)
    # Include illustrated tooth borders, root shade and interdental separators.
    return solid(largest(cv2.dilate(cv2.morphologyEx(white, cv2.MORPH_CLOSE,
        np.ones((3, 3), np.uint8)), np.ones((3, 3), np.uint8)))) & mask

def lower_mask(rgb, mask, angle, pid):
    if pid in ['P01', 'P02', 'P06', 'P10', 'P11', 'P12']:
        return np.zeros(mask.shape, np.uint8)
    r, g, b = [rgb[:, :, i].astype(float) for i in range(3)]
    cut = UPPER_CUT[angle][int(pid[1:]) - 1] + 2
    y = np.indices(mask.shape)[0]
    white = ((r > 145) & (g > 110) & (b > 95) & (r - b < 80) &
             (r - g < 45) & (g - b < 45) & (mask != 0) & (y >= cut)).astype(np.uint8)
    count, labels, stats, _ = cv2.connectedComponentsWithStats(white, 8)
    keep = [i for i in range(1, count) if stats[i, cv2.CC_STAT_AREA] >= 25]
    white = np.isin(labels, keep).astype(np.uint8)
    if not white.any():
        return white
    # Retain separated rear teeth rather than dropping all but one component.
    return cv2.dilate(cv2.morphologyEx(white, cv2.MORPH_CLOSE, np.ones((3, 3), np.uint8)),
                      np.ones((3, 3), np.uint8)) & mask

def lower_registration(mask, anchor, angle):
    if not mask.any():
        return {'anchor': [0, 0], 'angle': 0, 'visible': False}
    ys, xs = np.nonzero(mask)
    if angle == 'front':
        center_x = anchor[0]
        central_y = ys[np.abs(xs - center_x) < 30]
        if not len(central_y):
            central_y = ys
        point = [0, int(np.percentile(central_y, 8)) - anchor[1]]
        theta = 0
    else:
        # Fit the visible arch direction; the reference keeps its own tooth
        # shapes, sizes and spacing under this rigid mandible transform.
        theta = float(np.arctan(np.polyfit(xs.astype(float), ys.astype(float), 1)[0]))
        theta = float(np.clip(theta, -.3, .45))
        point = [int(np.percentile(xs, 92)) - anchor[0], int(np.percentile(ys, 30)) - anchor[1]]
    return {'anchor': point, 'angle': round(theta, 6), 'visible': True}

def opening_mask(rgb, outer, upper, pid):
    if pid == 'P01':
        return np.zeros(outer.shape, np.uint8)
    r, g, b = [rgb[:, :, i].astype(float) for i in range(3)]
    inside = cv2.erode(outer, np.ones((9, 9), np.uint8))
    dark = ((r < 150) & (g < 90) & (b < 100) & (inside != 0)).astype(np.uint8)
    joined = cv2.morphologyEx(dark | upper, cv2.MORPH_CLOSE, np.ones((5, 5), np.uint8))
    if not joined.any():
        return joined
    return solid(largest(joined)) & outer

def head_anchor(rgb, outer, upper, opening, angle, pid):
    x = ANCHOR_X[angle]
    if upper.any():
        ys, xs = np.nonzero(upper)
        central = ys[np.abs(xs - x) < (26 if angle == 'front' else 35)]
        if len(central) < 5:
            central = ys
        y = int(np.percentile(central, 97))
    elif opening.any():
        # In pursed poses the upper lip covers the dental arch completely.
        y = int(np.nonzero(opening)[0].min()) - 5
    else:
        # The closed lip seam is the registered occlusion line.
        xx, yy, ww, hh = cv2.boundingRect(outer)
        y = int(yy + hh * .47)
    return [x, y]

def color_index(rgb, mask, colors):
    pixels = rgb[mask != 0]
    samples = np.zeros((len(pixels), 1, 3), np.uint8)
    samples[:, 0] = pixels
    quantized = Image.fromarray(samples, 'RGB').quantize(colors=min(colors, len(pixels)),
        method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    palette = np.asarray(quantized.getpalette(), dtype=np.uint8).reshape(-1, 3)
    index = np.full(mask.shape, -1, np.int16)
    index[mask != 0] = np.asarray(quantized).reshape(-1)
    return index, palette

def layers(rgb, mask, anchor, colors=96, indexed=None, underlay=True):
    """Trace color regions, including the actual source shading and highlights.

    Paint external contours in descending bounding-box area. A hole's colored
    components are strictly contained by its surrounding region, so later
    smaller contours restore the hole without a Polygon-with-holes API.
    """
    pixels = rgb[mask != 0]
    if len(pixels) == 0:
        return [], {'meanError': 0, 'paths': 0}
    index, palette = indexed if indexed is not None else color_index(rgb, mask, colors)
    index = np.where(mask != 0, index, -1)
    coarse_layers = []
    if underlay and len(palette) > 16:
        # A broad, source-colored underpainting fills tiny color components
        # omitted from the detail pass. It prevents stippling without turning
        # the reconstructed surface into thousands of one-pixel polygons.
        palette_image = Image.fromarray(palette.reshape(1, -1, 3), 'RGB').quantize(
            colors=12, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
        coarse_palette = np.asarray(palette_image.getpalette(), np.uint8).reshape(-1, 3)
        mapping = np.asarray(palette_image).reshape(-1)
        coarse_index = np.full(index.shape, -1, np.int16)
        coarse_index[mask != 0] = mapping[index[mask != 0]]
        coarse_layers, _ = layers(rgb, mask, anchor, 12,
            indexed=(coarse_index, coarse_palette), underlay=False)
    output = []
    for label in np.unique(index[mask != 0]):
        # Trace pixel cell boundaries, not pixel centers. Neighboring color
        # regions then share edges instead of leaving dark hairline gaps.
        cells = cv2.resize((index == label).astype(np.uint8), None, fx=2, fy=2, interpolation=cv2.INTER_NEAREST)
        cells = cv2.dilate(cells, np.ones((2, 2), np.uint8), anchor=(0, 0))
        contours, hierarchy = cv2.findContours(cells, cv2.RETR_TREE, cv2.CHAIN_APPROX_SIMPLE)
        if hierarchy is None:
            continue
        for i, path in enumerate(contours):
            depth, parent = 0, int(hierarchy[0, i, 3])
            while parent >= 0:
                depth += 1
                parent = int(hierarchy[0, parent, 3])
            if depth % 2 or cv2.contourArea(path) < (16 if underlay else 3):
                continue
            path = cv2.approxPolyDP(path, .7, True)
            if len(path) < 3:
                continue
            x, y, w, h = cv2.boundingRect(path)
            coords = path.reshape(-1, 2).astype(np.float64) / 2
            points = [[round(float(px - anchor[0]), 2), round(float(py - anchor[1]), 2)] for px, py in coords]
            color = '#%02x%02x%02x' % tuple(palette[label])
            output.append({'area': w * h, 'color': color, 'points': points, '_source': coords})
    output.sort(key=lambda p: p['area'], reverse=True)
    # Reconstruction error is checked before head registration or intentional
    # replacement of the pose-specific teeth with the fixed dental arch.
    reconstructed = np.zeros_like(rgb)
    cv2.fillPoly(reconstructed, [np.asarray(contour(mask), np.int32)], tuple(map(int, np.median(pixels, axis=0))))
    for item in coarse_layers:
        path = np.asarray(item['points'], np.float64) + anchor
        color = tuple(int(item['color'][j:j + 2], 16) for j in [1, 3, 5])
        cv2.fillPoly(reconstructed, [(path * 256).round().astype(np.int32)], color, shift=8)
    for item in output:
        color = tuple(int(item['color'][j:j + 2], 16) for j in [1, 3, 5])
        cv2.fillPoly(reconstructed, [(item['_source'] * 256).round().astype(np.int32)], color, shift=8)
    error = float(np.abs(reconstructed.astype(float) - rgb.astype(float))[mask != 0].mean())
    combined = coarse_layers + [{'color': p['color'], 'points': p['points']} for p in output]
    return combined, {'meanError': round(error, 3), 'paths': len(combined)}

def shifted(array, dx, dy, shape):
    return cv2.warpAffine(array, np.float32([[1, 0, dx], [0, 1, dy]]), (shape[1], shape[0]), flags=cv2.INTER_NEAREST)

def outline_points(mask, anchor):
    return [[x - anchor[0], y - anchor[1]] for x, y in contour(mask)]

def reconstruct(root, destination):
    result = {'version': 1, 'description': 'Color-region contours reconstructed from the supplied illustrations; registered upper dental arch per camera.',
              'source': {}, 'settings': {'colors': 96, 'contourTolerancePixels': .35}, 'views': {}}
    dental = {'version': 1, 'referencePose': 'P07', 'description': 'One canonical upper and lower dental arch per camera, traced from the widest exposed reference row. All mouth poses use these same teeth.', 'views': {}}
    for angle in ANGLES:
        originals = {}
        for pid in IDS:
            rgb, outer, _ = load(root, angle, pid)
            upper = upper_mask(rgb, outer, angle, pid)
            lower = lower_mask(rgb, outer, angle, pid)
            opening = opening_mask(rgb, outer, upper, pid)
            anchor = head_anchor(rgb, outer, upper, opening, angle, pid)
            originals[pid] = {'rgb': rgb, 'outer': outer, 'upper': upper, 'lower': lower, 'opening': opening, 'anchor': anchor}
            file = root / 'poses' / f'{pid}-{angle}.png'
            result['source'][str(file.relative_to(root))] = hashlib.sha256(file.read_bytes()).hexdigest()
        tooth_reference = originals['P07']
        tooth_index, tooth_palette = color_index(tooth_reference['rgb'], tooth_reference['upper'], 64)
        teeth_layers, teeth_error = layers(tooth_reference['rgb'], tooth_reference['upper'], tooth_reference['anchor'], 64,
                                           indexed=(tooth_index, tooth_palette))
        lower_index, lower_palette = color_index(tooth_reference['rgb'], tooth_reference['lower'], 48)
        lower_layers, lower_error = layers(tooth_reference['rgb'], tooth_reference['lower'], tooth_reference['anchor'], 48,
                                           indexed=(lower_index, lower_palette))
        lower_reference = lower_registration(tooth_reference['lower'], tooth_reference['anchor'], angle)
        dental['views'][angle] = {'source': f'poses/P07-{angle}.png', 'sourceHash': result['source'][f'poses/P07-{angle}.png'],
            'upper': {'contour': outline_points(tooth_reference['upper'], tooth_reference['anchor']), 'layers': teeth_layers, 'quality': teeth_error},
            'lower': {'contour': outline_points(tooth_reference['lower'], tooth_reference['anchor']), 'layers': lower_layers,
                      'registration': lower_reference, 'quality': lower_error}}
        view = {'display': DISPLAY[angle], 'poses': {}}
        for pid in IDS:
            item = originals[pid]
            rgb, outer, upper, lower, opening, anchor = [item[k] for k in ['rgb', 'outer', 'upper', 'lower', 'opening', 'anchor']]
            # Remove the pose-specific teeth before inserting the shared arch.
            # The artwork's lips, tongue and oral shading remain. Both dental
            # arches are replaced by their shared camera-specific reference.
            base_rgb = rgb.copy()
            remove = cv2.dilate(upper | lower, np.ones((3, 3), np.uint8)) & opening
            dark_samples = rgb[(opening != 0) & (rgb[:, :, 0] < 140) & (rgb[:, :, 1] < 80)]
            dark = np.median(dark_samples, axis=0).astype(np.uint8) if len(dark_samples) else np.array([65, 21, 23], np.uint8)
            base_rgb[remove != 0] = dark
            base_layers, quality = layers(base_rgb, outer, anchor)
            dx, dy = anchor[0] - tooth_reference['anchor'][0], anchor[1] - tooth_reference['anchor'][1]
            registered_mask = shifted(tooth_reference['upper'], dx, dy, outer.shape) & opening
            registered_rgb = shifted(tooth_reference['rgb'], dx, dy, outer.shape)
            # Preserve the canonical palette for fixed upper-teeth shading.
            registered_index = shifted((tooth_index + 1).astype(np.uint8), dx, dy, outer.shape).astype(np.int16) - 1
            tooth_layers, tooth_quality = layers(registered_rgb, registered_mask, anchor, 64,
                indexed=(registered_index, tooth_palette))
            lower_transform = lower_registration(lower, anchor, angle)
            lower_visible = []
            if lower_transform['visible']:
                theta = lower_transform['angle'] - lower_reference['angle']
                cs, sn = np.cos(theta), np.sin(theta)
                pivot = np.asarray(tooth_reference['anchor']) + lower_reference['anchor']
                target = np.asarray(anchor) + lower_transform['anchor']
                matrix = np.array([[cs, -sn, target[0] - cs * pivot[0] + sn * pivot[1]],
                                   [sn, cs, target[1] - sn * pivot[0] - cs * pivot[1]]], np.float32)
                near = cv2.dilate(lower, np.ones((9, 9), np.uint8))
                visibility = np.zeros_like(lower)
                cv2.fillConvexPoly(visibility, cv2.convexHull(cv2.findNonZero(near)), 1)
                visibility &= opening
                r, g, b = [rgb[:, :, i].astype(float) for i in range(3)]
                # A protruding/raised tongue can sit in front of the lower
                # dental arch. Preserve that source occlusion rather than
                # drawing a white row across the illustrated tongue tip.
                tongue_occlusion = (r > 135) & (g > 45) & (b > 45) & (r > 1.3 * g) & (r > 1.1 * b)
                visibility[tongue_occlusion] = 0
                lm = cv2.warpAffine(tooth_reference['lower'], matrix, (outer.shape[1], outer.shape[0]), flags=cv2.INTER_NEAREST) & visibility
                lr = cv2.warpAffine(tooth_reference['rgb'], matrix, (outer.shape[1], outer.shape[0]), flags=cv2.INTER_NEAREST)
                li = cv2.warpAffine((lower_index + 1).astype(np.uint8), matrix, (outer.shape[1], outer.shape[0]), flags=cv2.INTER_NEAREST).astype(np.int16) - 1
                lower_visible, _ = layers(lr, lm, anchor, 48, indexed=(li, lower_palette))
            view['poses'][pid] = {'anchor': anchor, 'outer': outline_points(outer, anchor),
                'opening': outline_points(opening, anchor),
                'layers': base_layers, 'teeth': tooth_layers, 'lowerTeeth': lower_visible, 'lowerTransform': lower_transform,
                'quality': quality,
                'toothQuality': tooth_quality}
            print(angle, pid, 'anchor', anchor, 'paths', len(base_layers), 'RGB mean error', quality['meanError'], flush=True)
        result['views'][angle] = view
    dental_payload = (json.dumps(dental, separators=(',', ':')) + '\n').encode()
    result['dentalReferenceSha256'] = hashlib.sha256(dental_payload).hexdigest()
    payload = (json.dumps(result, separators=(',', ':')) + '\n').encode()
    destination.write_bytes(gzip.compress(payload, compresslevel=9, mtime=0))
    dental_file = destination.with_name('mouth-teeth.json')
    dental_file.write_bytes(dental_payload)
    print('Wrote', destination, destination.stat().st_size, 'bytes')

def analyze(root):
    data = {}
    for angle in ANGLES:
        data[angle] = {}
        for pid in IDS:
            rgb, mask, (_, _, components) = load(root, angle, pid)
            x, y, w, h = cv2.boundingRect(mask)
            data[angle][pid] = {'mouth': [x, y, w, h], 'teeth': components}
            print(angle, pid, 'mouth', [x, y, w, h], 'white',
                  [(c['center'], c['bounds'][2:], c['area']) for c in components])
    (Path(tempfile.gettempdir()) / 'pdg-mouth-analysis.json').write_text(json.dumps(data, indent=2))

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=ROOT)
    parser.add_argument('--analyze', action='store_true')
    parser.add_argument('--output', type=Path, default=ROOT / 'src' / 'realistic' / 'mouth-traces.json.gz')
    args = parser.parse_args()
    if args.analyze:
        analyze(args.root)
    else:
        reconstruct(args.root, args.output)
