"""Small, testable drawing primitives; all input/output coordinates are source pixels."""
import hashlib
import math
import cv2
import numpy as np
from shapely.geometry import Polygon


def rounded(points):
    return [[round(float(x), 2), round(float(y), 2)] for x, y in points]


def bounds(points):
    a = np.asarray(points, dtype=float)
    return [round(float(a[:, 0].min()), 2), round(float(a[:, 1].min()), 2),
            round(float(a[:, 0].max()), 2), round(float(a[:, 1].max()), 2)]


def feature_id(prefix, points):
    key = ','.join(str(round(float(v), 1)) for p in points for v in p)
    return prefix + '-' + hashlib.sha256(key.encode()).hexdigest()[:12]


def rectangle_points(center, size, angle):
    a = math.radians(angle)
    ux, uy = math.cos(a), math.sin(a)
    return rounded([[center[0] + sx * size[0] * ux / 2 - sy * size[1] * uy / 2,
                     center[1] + sx * size[0] * uy / 2 + sy * size[1] * ux / 2]
                    for sx, sy in [(-1, -1), (1, -1), (1, 1), (-1, 1)]])


def fit_block(contour, inset=0.7):
    center, size, angle = cv2.minAreaRect(np.asarray(contour, np.float32))
    if min(size) <= 0:
        return None
    shape = Polygon(np.asarray(contour).reshape(-1, 2)).buffer(0)
    initial = rectangle_points(center, size, angle)
    score = shape.area / max(Polygon(initial).area, 1)
    # Inset the fitted box to retain street gaps; difficult shapes can use the limited polygon budget.
    scale = 1.0
    for _ in range(4):
        trial = rectangle_points(center, [max(1, n * scale - 2 * inset) for n in size], angle)
        polygon = Polygon(trial)
        if shape.intersection(polygon).area / max(polygon.area, 1) >= .8:
            break
        scale *= .94
    fitted = [round(max(1, n * scale - 2 * inset), 2) for n in size]
    kind = 'square' if abs(fitted[0] / fitted[1] - 1) < .07 else 'rectangle'
    if kind == 'square':
        fitted = [min(fitted)] * 2
    return {'kind': kind, 'center': rounded([center])[0], 'size': fitted,
            'angle': round(angle, 2), 'fit': round(min(1, score), 3),
            'points': rectangle_points(center, fitted, angle)}


def parallel_edges(points, width):
    """Two joined offsets, with capped mitres. No curve or filled-road outline."""
    p = np.asarray(points, dtype=float)
    delta = np.diff(p, axis=0)
    lengths = np.linalg.norm(delta, axis=1)
    if len(p) < 2 or np.any(lengths < 1e-6) or width <= 0:
        raise ValueError('A road needs distinct points and positive width')
    tangents = delta / lengths[:, None]
    normals = np.column_stack([-tangents[:, 1], tangents[:, 0]])
    offsets = [normals[0] * width / 2]
    for i in range(1, len(p) - 1):
        n = normals[i - 1] + normals[i]
        norm = np.linalg.norm(n)
        if norm < 1e-6:
            n = normals[i]
        else:
            n /= norm
        factor = min(width, width / 2 / max(.5, abs(float(np.dot(n, normals[i])))))
        offsets.append(n * factor)
    offsets.append(normals[-1] * width / 2)
    offsets = np.asarray(offsets)
    return [rounded(p + offsets), rounded(p - offsets)]


def outline_commands(points, smooth=False):
    """Use cubics only on explicitly curved features and only at gentle bends."""
    points = np.asarray(points, float)
    commands = [['M', *rounded([points[0]])[0]]]
    for i in range(len(points)):
        prev, start, end, following = [points[j % len(points)] for j in [i - 1, i, i + 1, i + 2]]
        a, b, c = start - prev, end - start, following - end
        def turn(u, v):
            return abs(math.atan2(float(np.cross(u, v)), float(np.dot(u, v))))
        bend = max(turn(a, b), turn(b, c))
        if smooth and .025 < bend < .8:
            c1, c2 = start + (end - prev) / 6, end - (following - start) / 6
            commands.append(['C', *sum(rounded([c1, c2, end]), [])])
        else:
            commands.append(['L', *rounded([end])[0]])
    commands.append(['Z'])
    return commands
