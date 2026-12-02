'use strict';

function clipPolygon(points, box) {
    let out = points;
    for (const [axis, boundary, sign] of [[0, box.left, 1], [0, box.right, -1],
        [1, box.bottom, 1], [1, box.top, -1]]) {
        const input = out; out = [];
        if (!input.length) break;
        let a = input[input.length - 1], ai = (a[axis] - boundary) * sign >= 0;
        for (const b of input) {
            const bi = (b[axis] - boundary) * sign >= 0;
            if (ai !== bi) {
                const t = (boundary - a[axis]) / (b[axis] - a[axis]);
                out.push([a[0] + t * (b[0] - a[0]), a[1] + t * (b[1] - a[1])]);
            }
            if (bi) out.push(b);
            a = b; ai = bi;
        }
    }
    return out;
}

function clipLine(a, b, box) {
    let lo = 0, hi = 1;
    const dx = b[0] - a[0], dy = b[1] - a[1];
    for (const [p, q] of [[-dx, a[0] - box.left], [dx, box.right - a[0]],
        [-dy, a[1] - box.bottom], [dy, box.top - a[1]]]) {
        if (p === 0) { if (q < 0) return null; }
        else if (p < 0) lo = Math.max(lo, q / p);
        else hi = Math.min(hi, q / p);
        if (lo > hi) return null;
    }
    return [[a[0] + lo * dx, a[1] + lo * dy], [a[0] + hi * dx, a[1] + hi * dy]];
}

function projectedRing(ring, camera) {
    const out = [];
    for (let i = 0; i < ring.length; i++) {
        const a = ring[i], b = ring[(i + 1) % ring.length];
        // Bound angular segment length so clipping-created edges also reproject as curves.
        const steps = Math.max(1, Math.ceil(Math.max(Math.abs(a[0] - b[0]), Math.abs(a[1] - b[1])) / 1.5));
        for (let j = 0; j < steps; j++) {
            const t = j / steps, p = camera.project({lon: a[0] + (b[0] - a[0]) * t,
                lat: a[1] + (b[1] - a[1]) * t}, true);
            if (!p) return []; // Offscreen antipodal geometry has no unique projection.
            out.push([p.x, p.y]);
        }
    }
    return out;
}

function prepareLand(dataset) {
    return dataset.map(polygon => polygon.map(source => {
        // Natural Earth's 50m Antarctic closure is at -89.99893, not -90.
        // Snap only that artificial ring edge, preserving the real coastline.
        const points = source.map(p => [p[0], p[1] < -89.99 ? -90 : p[1]]);
        const xs = points.map(p => p[0]), ys = points.map(p => p[1]);
        return {points, left: Math.min(...xs), right: Math.max(...xs), bottom: Math.min(...ys), top: Math.max(...ys)};
    }));
}

function pointInRing(point, ring) {
    let inside = false;
    for (let i = 0, j = ring.length - 1; i < ring.length; j = i++) {
        const a = ring[i], b = ring[j];
        if ((a[1] > point[1]) !== (b[1] > point[1]) &&
            point[0] < (b[0] - a[0]) * (point[1] - a[1]) / (b[1] - a[1]) + a[0]) inside = !inside;
    }
    return inside;
}
function isLand(point, geometry) {
    return geometry.fills.some(ring => pointInRing(point, ring)) && !geometry.holes.some(ring => pointInRing(point, ring));
}
function landContainsBox(box, geometry) {
    const center = [(box.left + box.right) / 2, (box.bottom + box.top) / 2];
    if (!isLand(center, geometry)) return false;
    // A glyph plus antialias margin must not meet any coastline or lake boundary.
    // Testing only its center or vertices lets narrow bays leak through the stroke.
    return !geometry.coasts.some(segment => clipLine(segment[0], segment[1], box));
}

function landGeometry(prepared, camera) {
    const geoBox = camera.geographicBounds(), screen = {left: -4, right: camera.width + 4, bottom: -4, top: camera.height + 4};
    const fills = [], holes = [], coasts = [];
    for (const polygon of prepared) {
        const outer = polygon[0];
        const firstCopy = Math.ceil((geoBox.left - outer.right) / 360);
        const lastCopy = Math.floor((geoBox.right - outer.left) / 360);
        for (let copy = firstCopy; copy <= lastCopy; copy++) {
            const shift = copy * 360;
            for (let r = 0; r < polygon.length; r++) {
                const ring = polygon[r];
                if (ring.top < geoBox.bottom || ring.bottom > geoBox.top) continue;
                const shifted = ring.points.map(p => [p[0] + shift, p[1]]);
                const cropped = clipPolygon(shifted, geoBox);
                if (cropped.length < 3) continue;
                const projected = clipPolygon(projectedRing(cropped, camera), screen);
                if (projected.length >= 3) (r ? holes : fills).push(projected);
                for (let i = 0; i < shifted.length - 1; i++) {
                    const a = shifted[i], b = shifted[i + 1];
                    // Natural Earth splits land at the dateline. That edge is not a coastline.
                    if (Math.abs(Math.abs(ring.points[i][0]) - 180) < .002 &&
                        Math.abs(Math.abs(ring.points[i + 1][0]) - 180) < .002) continue;
                    if (a[1] <= -89.999 && b[1] <= -89.999) continue;
                    const line = clipLine(a, b, geoBox);
                    if (!line) continue;
                    const steps = Math.max(1, Math.ceil(Math.max(Math.abs(line[0][0] - line[1][0]),
                        Math.abs(line[0][1] - line[1][1])) / 1.5));
                    let prev = camera.project({lon: line[0][0], lat: line[0][1]}, true);
                    for (let k = 1; k <= steps; k++) {
                        const t = k / steps, p = camera.project({lon: line[0][0] + t * (line[1][0] - line[0][0]),
                            lat: line[0][1] + t * (line[1][1] - line[0][1])}, true);
                        if (prev && p) {
                            const seg = clipLine([prev.x, prev.y], [p.x, p.y], screen);
                            if (seg) coasts.push(seg);
                        }
                        prev = p;
                    }
                }
            }
        }
    }
    return {fills, holes, coasts};
}
module.exports = {clipPolygon, clipLine, projectedRing, prepareLand, landGeometry, pointInRing, isLand, landContainsBox};
