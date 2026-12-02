#!/usr/bin/env python3
"""Extract monochrome illustration ink and three cel tones into editable PDG polygons."""
import argparse
import hashlib
import json
import math
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

import cv2
import numpy as np


NAMES = ('light', 'midtone', 'shadow', 'ink')
EXTENSIONS = {'.png', '.jpg', '.jpeg', '.webp', '.tif', '.tiff', '.bmp'}


def read_image(path, magick):
    # Decode with the same orientation, frame and canvas for ink, tones and alpha.
    source = str(path.resolve()) + '[0]'
    args = [magick, source, '-auto-orient']
    size = subprocess.check_output(args + ['-format', '%w %h', 'info:'], text=True)
    width, height = map(int, size.split())
    if width * height > 40000000:
        raise ValueError('Image exceeds the 40 million pixel working limit')
    raw = subprocess.check_output(args + ['-colorspace', 'sRGB', '-depth', '8', 'rgba:-'])
    rgba = np.frombuffer(raw, np.uint8).reshape(height, width, 4)
    alpha = rgba[:, :, 3].astype(np.float32) / 255
    rgb = rgba[:, :, :3].astype(np.float32) * alpha[:, :, None] + 255 * (1 - alpha[:, :, None])
    gray = cv2.cvtColor(np.uint8(np.rint(rgb)), cv2.COLOR_RGB2GRAY)
    return gray, rgba[:, :, 3]


def remove_specks(mask, minimum):
    count, labels, stats, _ = cv2.connectedComponentsWithStats(mask.astype(np.uint8), 8)
    keep = stats[:, cv2.CC_STAT_AREA] >= minimum
    keep[0] = False
    return keep[labels]


def extract_masks(gray, alpha, options):
    visible = alpha >= 128
    dark = (gray < options.background_threshold) & visible
    kernel = cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (options.close_size, options.close_size))
    barrier = cv2.morphologyEx(dark.astype(np.uint8), cv2.MORPH_CLOSE, kernel)
    # All white regions touching ANY canvas edge are exterior. Enclosed whites
    # become the figure's light tone, without filling open gaps between limbs.
    _, labels = cv2.connectedComponents(1 - barrier, 4)
    exterior_ids = np.unique(np.concatenate((labels[0], labels[-1], labels[:, 0], labels[:, -1])))
    exterior_ids = exterior_ids[exterior_ids != 0]
    exterior = np.isin(labels, exterior_ids)
    subject = remove_specks((~exterior) & visible, options.subject_area)
    local_dark = cv2.morphologyEx(gray, cv2.MORPH_BLACKHAT,
                                 cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (9, 9)))
    ink = ((gray <= options.ink_threshold) |
           ((local_dark >= options.ink_contrast) & (gray < 215))) & subject
    ink = remove_specks(ink, options.minimum_area)
    # Remove ink before reading tone: black outlines must not become dark shade
    # halos. All three masks still share the original unscaled pixel canvas.
    inpaint_mask = cv2.dilate(ink.astype(np.uint8), np.ones((3, 3), np.uint8))
    tone = cv2.inpaint(gray, inpaint_mask, 3, cv2.INPAINT_TELEA)
    tone = cv2.GaussianBlur(tone, (3, 3), 0.6)
    midtone = remove_specks((tone < options.tones[0]) & subject, options.minimum_area)
    shadow = remove_specks((tone < options.tones[1]) & subject, options.minimum_area)
    # Cumulative masks: a light silhouette underneath midtone underneath shadow.
    # This prevents simplification from exposing cracks between adjacent tones.
    return [subject, midtone, shadow, ink]


def contour_points(contour, tolerance):
    simplified = cv2.approxPolyDP(contour, tolerance * 2, True)
    # Half-pixel points retain thin contours and round trip exactly as floats.
    points = (simplified[:, 0, :].astype(np.float64) / 2).tolist()
    result = []
    for point in points:
        if not result or result[-1] != point:
            result.append(point)
    if len(result) > 1 and result[0] == result[-1]:
        result.pop()
    return result


def bridge_hole(outline, hole):
    # A doubled bridge has zero even-odd fill area. Unlike painting a hole white,
    # it stays transparent and works over ANY app background and lower layer.
    a = np.asarray(outline, dtype=np.int64)
    b = np.asarray(hole, dtype=np.int64)
    best = None
    for j, point in enumerate(b):
        distances = ((a - point) ** 2).sum(axis=1)
        i = int(distances.argmin())
        candidate = (int(distances[i]), i, j)
        if best is None or candidate < best:
            best = candidate
    _, i, j = best
    loop = hole[j:] + hole[:j] + [hole[j]]
    return outline[:i + 1] + loop + [outline[i]] + outline[i + 1:]


def polygons(mask, tolerance):
    # Upsampling gives one-pixel-wide ink nonzero contour area.
    enlarged = cv2.resize(mask.astype(np.uint8), None, fx=2, fy=2, interpolation=cv2.INTER_NEAREST)
    contours, hierarchy = cv2.findContours(enlarged, cv2.RETR_CCOMP, cv2.CHAIN_APPROX_SIMPLE)
    if hierarchy is None:
        return []
    result = []
    for i, contour in enumerate(contours):
        if hierarchy[0, i, 3] != -1:
            continue
        outer = contour_points(contour, tolerance)
        if len(outer) < 3:
            # Tiny contours may collapse under simplification; preserve a pixel
            # rectangle so eyelashes and thin strokes are not silently discarded.
            x, y, w, h = cv2.boundingRect(contour)
            left, top = x // 2, y // 2
            right, bottom = math.ceil((x + w) / 2), math.ceil((y + h) / 2)
            outer = [[left, top], [right, top], [right, bottom], [left, bottom]]
        child = hierarchy[0, i, 2]
        while child != -1:
            hole = contour_points(contours[child], tolerance)
            if len(hole) >= 3:
                outer = bridge_hole(outer, hole)
            child = hierarchy[0, child, 0]
        result.append(outer)
    return result


def svg_text(record, selected=None):
    width, height = record['canvas']
    paths = []
    for layer in record['layers']:
        if selected is not None and layer['name'] != selected:
            continue
        for points in layer['polygons']:
            path = 'M' + ' L'.join(f'{x},{y}' for x, y in points) + ' Z'
            paths.append(f'<path fill="{layer["color"]}" fill-rule="evenodd" d="{path}"/>')
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
            f'viewBox="0 0 {width} {height}">' + ''.join(paths) + '</svg>')


def export_native(record, encoder, destination):
    with tempfile.TemporaryDirectory(prefix='pdg-polygons-') as temporary:
        exchange = Path(temporary) / 'geometry.txt'
        count = sum(len(layer['polygons']) for layer in record['layers'])
        with exchange.open('w') as output:
            output.write(f'PDG_POLYGONS 1 {count}\n')
            for layer in record['layers']:
                rgb = [int(layer['color'][i:i + 2], 16) for i in (1, 3, 5)]
                for points in layer['polygons']:
                    output.write(' '.join(map(str, rgb + [len(points)])) + '\n')
                    output.write(' '.join(str(value) for point in points for value in point) + '\n')
        subprocess.run([str(encoder), str(exchange), str(destination)], check=True)


def artifact_path(stem, suffix):
    return Path(str(stem) + suffix)


def convert(path, output, options):
    gray, alpha = read_image(path, options.magick)
    masks = extract_masks(gray, alpha, options)
    if not masks[0].any():
        raise ValueError('No foreground found; adjust --background-threshold or --subject-area')
    record = {
        'format': 'pdg-polygon-drawing', 'version': 1,
        'source': path.name, 'sha256': hashlib.sha256(path.read_bytes()).hexdigest(),
        'canvas': [gray.shape[1], gray.shape[0]],
        'settings': {key: getattr(options, key) for key in
                     ('background_threshold', 'close_size', 'subject_area', 'ink_threshold',
                      'ink_contrast', 'minimum_area', 'tones', 'tolerance', 'palette')},
        'layers': [{'name': name, 'color': color, 'polygons': polygons(mask, options.tolerance)}
                   for name, color, mask in zip(NAMES, options.palette, masks)],
    }
    output.parent.mkdir(parents=True, exist_ok=True)
    # Stage per image. A failed native export never leaves a misleading JSON-only
    # success record when the user requested both stream formats.
    with tempfile.TemporaryDirectory(prefix='.pdg-pose-', dir=output.parent) as temporary:
        stem = Path(temporary) / output.name
        artifact_path(stem, '.drawing.json').write_text(json.dumps(record, separators=(',', ':')) + '\n')
        artifact_path(stem, '.svg').write_text(svg_text(record))
        artifact_path(stem, '.ink.svg').write_text(svg_text(record, 'ink'))
        if options.encoder:
            export_native(record, options.encoder, artifact_path(stem, '.pdgdrawing'))
        if options.preview:
            subprocess.run([options.magick, '-background', 'none', str(artifact_path(stem, '.svg')),
                            str(artifact_path(stem, '.png'))], check=True)
        for artifact in Path(temporary).iterdir():
            artifact.replace(output.parent / artifact.name)
    counts = {layer['name']: len(layer['polygons']) for layer in record['layers']}
    return {'source': str(path), 'drawing': str(artifact_path(output, '.drawing.json')),
            'polygons': counts, 'canvas': record['canvas']}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('input', type=Path, help='Image or directory of monochrome illustrations')
    parser.add_argument('--output', type=Path, required=True, help='Destination directory')
    parser.add_argument('--encoder', type=Path, help='pdg-encode-drawing executable for native PDG streams')
    parser.add_argument('--preview', action='store_true', help='Also render transparent PNG previews locally')
    parser.add_argument('--recursive', action='store_true')
    parser.add_argument('--limit', type=int, help='Convert only the first N sorted inputs')
    parser.add_argument('--magick', default=shutil.which('magick'))
    parser.add_argument('--background-threshold', type=int, default=245)
    parser.add_argument('--ink-threshold', type=int, default=110)
    parser.add_argument('--ink-contrast', type=int, default=45)
    parser.add_argument('--tones', type=int, nargs=2, default=[245, 225], metavar=('MID', 'DARK'))
    parser.add_argument('--palette', nargs=4, default=['#ffffff', '#dedede', '#b0b0b0', '#202020'],
                        metavar=('LIGHT', 'MID', 'DARK', 'INK'))
    parser.add_argument('--close-size', type=int, default=3, help='Odd kernel size to close outline gaps')
    parser.add_argument('--subject-area', type=int, default=100)
    parser.add_argument('--minimum-area', type=int, default=2, help='Remove ink/tone specks smaller than N pixels')
    parser.add_argument('--tolerance', type=float, default=0.5, help='Contour simplification in source pixels')
    options = parser.parse_args(argv)
    if not options.magick:
        parser.error('ImageMagick 7 (magick) is required')
    if not options.input.exists():
        parser.error('Input does not exist')
    if options.encoder:
        options.encoder = options.encoder.resolve()
        if not options.encoder.is_file():
            parser.error('Encoder does not exist')
    if not all(0 <= value <= 255 for value in
               [options.background_threshold, options.ink_threshold, options.ink_contrast, *options.tones]):
        parser.error('Intensity thresholds must be between 0 and 255')
    if not options.tones[0] > options.tones[1]:
        parser.error('--tones requires the midtone threshold above the dark threshold')
    if (options.close_size < 1 or options.close_size % 2 != 1 or options.close_size > 99 or
            options.minimum_area < 1 or options.subject_area < 1 or
            not math.isfinite(options.tolerance) or options.tolerance < 0 or
            (options.limit is not None and options.limit < 1)):
        parser.error('Invalid morphology, area, tolerance or limit setting')
    if not all(len(color) == 7 and color[0] == '#' and
               all(c in '0123456789abcdefABCDEF' for c in color[1:]) for color in options.palette):
        parser.error('Palette colors must be #RRGGBB')
    if options.input.is_file():
        paths = [options.input]
        root = options.input.parent
    else:
        root = options.input
        paths = sorted(path for path in (root.rglob('*') if options.recursive else root.iterdir())
                       if path.is_file() and path.suffix.lower() in EXTENSIONS)
    if options.limit:
        paths = paths[:options.limit]
    if not paths:
        parser.error('No supported images found')
    if options.output.resolve() == root.resolve():
        parser.error('Output must differ from the source directory to protect original images')
    if options.input.is_dir():
        paths = [path for path in paths if not path.resolve().is_relative_to(options.output.resolve())]
        if not paths:
            parser.error('No supported source images outside the output directory')
    destinations = [options.output / path.relative_to(root).with_suffix('') for path in paths]
    if len({str(path).casefold() for path in destinations}) != len(destinations):
        parser.error('Input filenames collide after removing extensions; rename or split the inputs')
    successes, failures = [], []
    for path, destination in zip(paths, destinations):
        try:
            result = convert(path, destination, options)
            successes.append(result)
            print(f'{path.name}: {result["polygons"]}', flush=True)
        except (ValueError, OSError, subprocess.CalledProcessError, cv2.error) as error:
            failures.append({'source': str(path), 'error': str(error)})
            print(f'{path}: {error}', file=sys.stderr, flush=True)
    options.output.mkdir(parents=True, exist_ok=True)
    (options.output / 'manifest.json').write_text(json.dumps({'converted': successes, 'failed': failures}, indent=2) + '\n')
    return 1 if failures else 0


if __name__ == '__main__':
    sys.exit(main())
