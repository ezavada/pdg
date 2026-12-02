#!/usr/bin/env python3
"""Convert a scan and an editable recipe into a PDG semantic drawing.
The detector proposes blocks/parallel road edges. Published names and water/park
outlines come from explicit reviewed annotations. OCR is a separate candidate stage.
"""
import argparse
import copy
import hashlib
import json
import math
from pathlib import Path
import subprocess
import sys
import tempfile
import cv2
import numpy as np
from shapely.geometry import Polygon
from geometry import bounds, feature_id, fit_block, outline_commands, parallel_edges, rectangle_points, rounded


def write_json(file, data):
    Path(file).parent.mkdir(parents=True, exist_ok=True)
    Path(file).write_text(json.dumps(data, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')


def read_profile(file):
    file = Path(file).resolve()
    profile = json.loads(file.read_text(encoding='utf-8'))
    if profile.get('schema') != 'pdg.map-reader.profile/1':
        raise ValueError('Expected pdg.map-reader.profile/1 recipe')
    source = (file.parent / profile['source']['file']).resolve()
    raw = source.read_bytes()
    checksum = hashlib.sha256(raw).hexdigest()
    expected = profile['source'].get('sha256')
    if expected and checksum != expected:
        raise ValueError('Source SHA-256 does not match this recipe')
    image = cv2.imdecode(np.frombuffer(raw, np.uint8), cv2.IMREAD_COLOR)
    if image is None:
        raise ValueError('Cannot decode source image')
    if [image.shape[1], image.shape[0]] != profile['source']['size']:
        raise ValueError('Source dimensions do not match this recipe')
    return profile, source, image, checksum


def area_mask(shape, profile):
    mask = np.zeros(shape, np.uint8)
    x0, y0, x1, y1 = profile['crop']
    mask[y0:y1, x0:x1] = 255
    for feature in profile.get('exclude', []):
        cv2.fillPoly(mask, [np.asarray(feature['points'], np.int32)], 0)
    return mask


def feature_points(feature):
    if feature.get('kind') in ('rectangle', 'square'):
        return rectangle_points(feature['center'], feature['size'], feature['angle'])
    return feature['points']


def detect_blocks(image, profile, valid):
    options = profile['reader']['blocks']
    gray = cv2.cvtColor(image, cv2.COLOR_BGR2GRAY)
    kernel = options['backgroundWindow'] | 1
    background = cv2.morphologyEx(gray, cv2.MORPH_CLOSE,
        cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (kernel, kernel)))
    normalized = np.minimum(255, gray.astype(float) * 245 / np.maximum(background, 1)).astype(np.uint8)
    blur = cv2.GaussianBlur(normalized, (5, 5), options['blurSigma'])
    mask = ((blur < options['inkThreshold']) & (valid != 0)).astype(np.uint8) * 255
    # Water names and park captions must never be detected as city blocks.
    for feature in profile.get('areas', []):
        cv2.fillPoly(mask, [np.asarray(feature['points'], np.int32)], 0)
    for road in profile.get('roads', []):
        cv2.polylines(mask, [np.asarray(road['points'], np.int32)], False, 0, max(2, round(road['width'])))
    distance = cv2.distanceTransform(mask, cv2.DIST_L2, 5)
    spacing = options['seedSpacing'] | 1
    peaks = ((distance >= cv2.dilate(distance, np.ones((spacing, spacing), np.uint8)) - .01) &
             (distance >= options['seedRadius'])).astype(np.uint8)
    _, markers = cv2.connectedComponents(peaks)
    markers += 1
    markers[(mask != 0) & (peaks == 0)] = 0
    markers = cv2.watershed(cv2.cvtColor(blur, cv2.COLOR_GRAY2BGR), markers)
    contours, _ = cv2.findContours(markers, cv2.RETR_CCOMP, cv2.CHAIN_APPROX_SIMPLE)
    largest, candidates = {}, []
    for contour in contours:
        x, y = contour[0, 0]
        label = int(markers[y, x])
        if label < 2:
            continue
        area = cv2.contourArea(contour)
        if label not in largest or area > largest[label][0]:
            largest[label] = (area, contour)
    for label in sorted(largest):
        area, contour = largest[label]
        if not options['minArea'] <= area <= options['maxArea']:
            continue
        block = fit_block(contour, options['inset'])
        if block is None or min(block['size']) < options['minSide'] or max(block['size']) / min(block['size']) > options['maxAspect']:
            continue
        block['id'] = feature_id('block', block['points'])
        block['origin'] = 'detected'
        # Keep a few substantial irregular blocks. Letter contours cannot pass the size gates.
        simplified = cv2.approxPolyDP(contour, options['polygonTolerance'], True).reshape(-1, 2)
        candidates.append((block, rounded(simplified)))
    budget = int(len(candidates) * options['maxPolygonFraction'])
    eligible = sorted([(i, block['fit']) for i, (block, points) in enumerate(candidates)
                       if 3 <= len(points) <= options['maxPolygonVertices'] and Polygon(points).is_valid and block['fit'] < .73 and
                       min(block['size']) >= options['minSide'] * 1.5], key=lambda v: v[1])[:budget]
    for index, _ in eligible:
        block, points = candidates[index]
        block['kind'] = 'polygon'; block['points'] = points
        for key in ('center', 'size', 'angle'):
            block.pop(key)
    blocks = [item[0] for item in candidates]
    # Neighbouring fitted rectangles must retain a visible gap after simplification.
    # Shrinking preserves rectangle/square types and avoids inventing polygon fragments.
    from shapely.strtree import STRtree
    from shapely.affinity import scale as scale_polygon
    for _ in range(options.get('overlapPasses', 3)):
        polygons = [Polygon(block['points']) for block in blocks]
        tree = STRtree(polygons); shrink = set()
        for index, polygon in enumerate(polygons):
            for neighbour in tree.query(polygon):
                if neighbour <= index:
                    continue
                if polygon.intersection(polygons[neighbour]).area > .5:
                    shrink.update([index, int(neighbour)])
        if not shrink:
            break
        for index in shrink:
            block = blocks[index]
            if block['kind'] == 'polygon':
                polygon = scale_polygon(polygons[index], xfact=.94, yfact=.94, origin='centroid')
                block['points'] = rounded(list(polygon.exterior.coords)[:-1])
            else:
                block['size'] = [round(n * .94, 2) for n in block['size']]
                block['points'] = rectangle_points(block['center'], block['size'], block['angle'])
    blocks.sort(key=lambda b: b['id'])
    return blocks, normalized


def detect_roads(normalized, profile, blocks, valid):
    options = profile['reader']['roads']
    if not options['enabled']:
        return []
    urban = np.zeros_like(valid)
    for block in blocks:
        cv2.fillPoly(urban, [np.asarray(block['points'], np.int32)], 255)
    # Only rural/outer roads need separate edges: gaps between urban blocks already form streets.
    density = cv2.blur(urban, (35, 35))
    eligible = valid.copy()
    eligible[density > options['maxUrbanDensity']] = 0
    for feature in profile.get('areas', []):
        cv2.fillPoly(eligible, [np.asarray(feature['points'], np.int32)], 0)
    edges = cv2.Canny(normalized, 70, 160)
    edges[eligible == 0] = 0
    lines = cv2.HoughLinesP(edges, 1, np.pi / 720, options['votes'],
        minLineLength=options['minLength'], maxLineGap=options['maxGap'])
    if lines is None:
        return []
    candidates = []
    for x1, y1, x2, y2 in lines[:, 0]:
        a, b = np.asarray([x1, y1], float), np.asarray([x2, y2], float)
        if b[0] < a[0] or (b[0] == a[0] and b[1] < a[1]):
            a, b = b, a
        length = np.linalg.norm(b - a); unit = (b - a) / length
        angle = math.atan2(unit[1], unit[0])
        candidates.append((a, b, unit, angle, length))
    candidates.sort(key=lambda row: -row[4])
    roads, occupied = [], set()
    # Spatial bins keep pairing bounded on large scans.
    bins = {}
    for index, (a, b, unit, angle, length) in enumerate(candidates):
        midpoint = (a + b) / 2
        cell = tuple(np.floor(midpoint / 100).astype(int))
        bins.setdefault(cell, []).append(index)
    for i, (a, b, unit, angle, length) in enumerate(candidates):
        if i in occupied:
            continue
        midpoint = (a + b) / 2; cell = np.floor(midpoint / 100).astype(int)
        neighbours = [j for dx in [-1, 0, 1] for dy in [-1, 0, 1]
                      for j in bins.get((cell[0] + dx, cell[1] + dy), [])]
        normal = np.asarray([-unit[1], unit[0]])
        best = None
        for j in neighbours:
            if i == j or j in occupied:
                continue
            c, d, other_unit, other_angle, other_length = candidates[j]
            difference = abs(float(np.dot(unit, other_unit)))
            if difference < math.cos(math.radians(options['angleTolerance'])):
                continue
            separation = abs(float(np.dot((c + d) / 2 - midpoint, normal)))
            if not options['minWidth'] <= separation <= options['maxWidth']:
                continue
            coordinates = sorted([float(np.dot(c - a, unit)), float(np.dot(d - a, unit))])
            lo, hi = max(0, coordinates[0]), min(length, coordinates[1])
            if hi - lo < options['minLength']:
                continue
            sign = np.sign(float(np.dot((c + d) / 2 - midpoint, normal)))
            first, last = a + unit * lo + normal * separation * sign / 2, a + unit * hi + normal * separation * sign / 2
            samples = np.linspace(first, last, 12).astype(int)
            if np.mean(eligible[samples[:, 1], samples[:, 0]] > 0) < .9:
                continue
            brightness = np.mean(normalized[samples[:, 1], samples[:, 0]])
            if brightness < options['minInteriorBrightness']:
                continue
            score = hi - lo
            if best is None or score > best[0]:
                best = (score, j, rounded([first, last]), round(separation, 2))
        if best:
            _, j, points, width = best
            occupied.update([i, j])
            # Collapse overlapping Hough proposals at the same road location.
            if any(np.linalg.norm(np.mean(r['points'], axis=0) - np.mean(points, axis=0)) < 12 for r in roads):
                continue
            roads.append({'id': feature_id('road', points), 'points': points, 'width': width,
                          'origin': 'detected', 'confidence': .65})
    return roads


def build_drawing(profile, image, checksum):
    valid = area_mask(image.shape[:2], profile)
    blocks, normalized = detect_blocks(image, profile, valid)
    blocks += copy.deepcopy(profile.get('blocks', []))
    roads = detect_roads(normalized, profile, blocks, valid) + copy.deepcopy(profile.get('roads', []))
    areas = copy.deepcopy(profile.get('areas', []))
    labels = copy.deepcopy(profile.get('labels', []))
    removed = set(profile.get('remove', [])); overrides = profile.get('overrides', {})
    allowed = Polygon([[profile['crop'][0], profile['crop'][1]], [profile['crop'][2], profile['crop'][1]],
                       [profile['crop'][2], profile['crop'][3]], [profile['crop'][0], profile['crop'][3]]])
    for omitted in profile.get('exclude', []):
        allowed = allowed.difference(Polygon(omitted['points']))
    from shapely.ops import unary_union
    no_blocks = unary_union([Polygon(f['points']).buffer(0) for f in areas])
    block_allowed = allowed.difference(no_blocks)
    def accept(feature, footprint=allowed):
        geometry = Polygon(feature['points']).buffer(0)
        return geometry.area > 0 and footprint.covers(geometry)
    for collection in (blocks, roads, areas, labels):
        for feature in collection:
            feature.update(copy.deepcopy(overrides.get(feature['id'], {})))
        collection[:] = [f for f in collection if f['id'] not in removed]
    for block in blocks:
        block['points'] = feature_points(block)
    blocks[:] = [block for block in blocks if accept(block, block_allowed)]
    for road in roads:
        road['edges'] = parallel_edges(road['points'], road['width'])
        road['bounds'] = bounds(road['edges'][0] + road['edges'][1])
    # Clip lines to the allowed footprint; exclusions apply to both road edges too.
    from shapely.geometry import LineString
    roads_clipped = []
    for road in roads:
        clipped = [allowed.intersection(LineString(edge)) for edge in road['edges']]
        if not all(not edge.is_empty and edge.geom_type == 'LineString' for edge in clipped):
            continue
        road['edges'] = [rounded(edge.coords) for edge in clipped]
        roads_clipped.append(road)
    for area in areas:
        # Crop/exclusion masks apply at drawing time as well, including holes in areas.
        area['commands'] = outline_commands(area['points'], area.get('curved', False))
        area['bounds'] = bounds([c[i:i+2] for c in area['commands'] for i in range(1, len(c), 2)])
    from shapely.geometry import Point
    labels = [label for label in labels if allowed.covers(Point(label['position']))]
    for block in blocks:
        block['bounds'] = bounds(block['points'])
    return {'schema': 'pdg.map-drawing/1', 'id': profile['id'], 'title': profile['title'], 'date': profile['date'],
            'credit': profile.get('credit', ''), 'sourceSHA256': checksum, 'sourceSize': profile['source']['size'], 'crop': profile['crop'],
            'exclude': profile.get('exclude', []), 'blocks': blocks, 'roads': roads_clipped, 'areas': areas, 'labels': labels,
            'statistics': {'blocks': len(blocks), 'rectangles': sum(b['kind'] == 'rectangle' for b in blocks),
                'squares': sum(b['kind'] == 'square' for b in blocks), 'polygons': sum(b['kind'] == 'polygon' for b in blocks),
                'roads': len(roads_clipped), 'labels': len(labels), 'curvedAreas': sum(a.get('curved', False) for a in areas)}}


def ocr_candidates(source, image, backend):
    with tempfile.TemporaryDirectory() as folder:
        folder = Path(folder)
        if backend == 'vision':
            executable = folder / 'vision-ocr'
            subprocess.run(['xcrun', 'swiftc', str(Path(__file__).with_name('vision-ocr.swift')), '-o', str(executable)], check=True)
            result = folder / 'text.json'
            subprocess.run([str(executable), str(source), str(result)], check=True)
            records = json.loads(result.read_text(encoding='utf-8'))
            for record in records:
                x, y, w, h = record.pop('box')
                record['position'] = [round((x+w/2)*image.shape[1],2), round((y+h/2)*image.shape[0],2)]
                record['size'] = round(h * image.shape[0], 2)
                record['angle'] = 0
                record['reviewed'] = False
            return records
        import csv, io
        completed = subprocess.run(['tesseract', str(source), 'stdout', '--psm', '11', 'tsv'], check=True, capture_output=True, text=True)
        records = []
        for word in csv.DictReader(io.StringIO(completed.stdout), delimiter='\t'):
            text, confidence = word['text'].strip(), float(word['conf'])
            if not text or confidence < 0:
                continue
            x, y, w, h = [float(word[key]) for key in ('left', 'top', 'width', 'height')]
            records.append({'text': text, 'confidence': confidence/100, 'position': [x+w/2,y+h/2],
                            'size': h, 'angle': 0, 'reviewed': False})
        return records


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest='command', required=True)
    init = sub.add_parser('init', help='Create a recipe for another scan')
    init.add_argument('image'); init.add_argument('--profile', required=True); init.add_argument('--date', required=True, type=int); init.add_argument('--title', required=True)
    convert = sub.add_parser('convert', help='Detect/fill semantic geometry and create a review editor')
    convert.add_argument('profile'); convert.add_argument('--out', required=True); convert.add_argument('--review')
    ocr = sub.add_parser('ocr', help='Optional on-device text candidates; never publishes guesses')
    ocr.add_argument('profile'); ocr.add_argument('--backend', choices=['vision','tesseract'], required=True); ocr.add_argument('--out', required=True)
    args = parser.parse_args()
    if args.command == 'init':
        source, destination = Path(args.image).resolve(), Path(args.profile).resolve()
        image = cv2.imread(str(source))
        if image is None:
            raise ValueError('Cannot read image')
        import os
        defaults = json.loads(Path(__file__).with_name('defaults.json').read_text(encoding='utf-8'))
        try:
            relative_source = os.path.relpath(source, destination.parent)
        except ValueError:  # Different Windows volumes.
            relative_source = str(source)
        profile = {'schema':'pdg.map-reader.profile/1','id':destination.stem,'title':args.title,'date':args.date,
                   'source':{'file':relative_source,'sha256':hashlib.sha256(source.read_bytes()).hexdigest(),
                             'size':[image.shape[1],image.shape[0]]}, 'crop':[0,0,image.shape[1],image.shape[0]],
                   'reader':defaults,'exclude':[],'areas':[],'roads':[],'labels':[],'overrides':{},'remove':[]}
        write_json(destination,profile); print(destination); return
    profile, source, image, checksum = read_profile(args.profile)
    if args.command == 'ocr':
        records = ocr_candidates(source,image,args.backend)
        valid = area_mask(image.shape[:2], profile)
        records = [r for r in records if 0 <= r['position'][0] < image.shape[1] and 0 <= r['position'][1] < image.shape[0]
                   and valid[int(r['position'][1]), int(r['position'][0])] != 0]
        write_json(args.out,{'sourceSHA256':checksum,'backend':args.backend,'candidates':records})
        print(f'{len(records)} unreviewed text candidates -> {args.out}'); return
    drawing = build_drawing(profile,image,checksum)
    write_json(args.out,drawing)
    if args.review:
        from review import write_review
        write_review(args.review,profile,drawing,source)
    print(json.dumps(drawing['statistics'],sort_keys=True))
    print(args.out)


if __name__ == '__main__':
    main()
