'use strict';
const P = require('./projection'), G = require('./geometry');
const COLORS = {paper: '#eee0b9', block: '#ccb991', blockEdge: '#9b8867', road: '#88765a',
    water: '#d5dfd2', park: '#dae0c0', ink: '#514935'};
// Semantic map drawings contain blocks, paired road edges, area outlines and real text.
class MapDrawing {
    constructor(registration, drawing) {
        if (drawing?.schema !== 'pdg.map-drawing/1') throw Error('Unsupported map drawing schema');
        this.registration = registration; this.drawing = drawing;
        this.lastDrawnPaths = 0; this.lastDrawnPoints = 0; this.lastDrawnLabels = 0;
        this.lastDrawnBlocks = 0; this.lastDrawnRoads = 0; this.visible = false;
    }
    pixelToGeo(x, y) {
        const d = this.registration, t = d.transform;
        const east = t.east[0] + t.east[1] * x + t.east[2] * y;
        const north = t.north[0] + t.north[1] * x + t.north[2] * y;
        const normalization = P.RADIUS * P.referenceCosine(d.origin.lat);
        return P.inverse(east / normalization, -north / normalization, d.origin, 1);
    }
    geoToPixel(geo) {
        const d = this.registration, t = d.transform, p = P.forward(geo.lon, geo.lat, d.origin, 1);
        if (!p) return null;
        const n = P.RADIUS * P.referenceCosine(d.origin.lat), east = p.x * n - t.east[0], north = -p.y * n - t.north[0];
        const det = t.east[1] * t.north[2] - t.east[2] * t.north[1];
        return [(east * t.north[2] - north * t.east[2]) / det, (north * t.east[1] - east * t.north[1]) / det];
    }
    containsCenter(camera) {
        const p = this.geoToPixel(camera.center), b = this.drawing.crop;
        return p && p[0] >= b[0] && p[0] <= b[2] && p[1] >= b[1] && p[1] <= b[3];
    }
    project(camera, pixel) { return camera.project(this.pixelToGeo(...pixel)); }
    sourceBox(camera) {
        if (camera.zoom < 8) return null;
        const pixels = [];
        for (const x of [-32, camera.width / 2, camera.width + 32]) for (const y of [-32, camera.height / 2, camera.height + 32]) {
            const geo = camera.unproject({x, y}), p = geo && this.geoToPixel(geo);
            if (p) pixels.push(p);
        }
        if (!pixels.length) return null;
        const crop = this.drawing.crop;
        const box = {left: Math.max(crop[0], Math.min(...pixels.map(p => p[0]))),
            right: Math.min(crop[2], Math.max(...pixels.map(p => p[0]))),
            bottom: Math.max(crop[1], Math.min(...pixels.map(p => p[1]))),
            top: Math.min(crop[3], Math.max(...pixels.map(p => p[1])))};
        return box.left < box.right && box.bottom < box.top ? box : null;
    }
    outside(bounds, box) { return bounds[2] < box.left || bounds[0] > box.right || bounds[3] < box.bottom || bounds[1] > box.top; }
    polygon(painter, camera, points, box, fill, stroke, width) {
        const cropped = G.clipPolygon(points, box);
        if (cropped.length < 3) return false;
        const projected = cropped.map(p => this.project(camera, p));
        if (projected.some(p => !p)) return false;
        const ring = G.clipPolygon(projected.map(p => [p.x, p.y]), {left: -2, right: camera.width + 2, bottom: -2, top: camera.height + 2});
        if (ring.length < 3) return false;
        painter.polygon(ring, fill, stroke, width); this.lastDrawnPoints += ring.length; return true;
    }
    areaPoints(area, camera) {
        const out = [], tolerance = Math.max(.02, camera.metersPerPixel * .2 / 6);
        const middle = (a, b) => [(a[0] + b[0]) / 2, (a[1] + b[1]) / 2];
        function cubic(a, b, c, d, depth = 0) {
            const length = Math.hypot(d[0] - a[0], d[1] - a[1]);
            const excess = Math.hypot(b[0] - a[0], b[1] - a[1]) + Math.hypot(c[0] - b[0], c[1] - b[1]) +
                Math.hypot(d[0] - c[0], d[1] - c[1]) - length;
            const deviation = p => length ? Math.abs((p[0] - a[0]) * (d[1] - a[1]) - (p[1] - a[1]) * (d[0] - a[0])) / length : Math.hypot(p[0] - a[0], p[1] - a[1]);
            if (depth >= 14 || Math.max(deviation(b), deviation(c), excess) <= tolerance) { out.push(d); return; }
            const ab = middle(a, b), bc = middle(b, c), cd = middle(c, d), abc = middle(ab, bc), bcd = middle(bc, cd), m = middle(abc, bcd);
            cubic(a, ab, abc, m, depth + 1); cubic(m, bcd, cd, d, depth + 1);
        }
        let current;
        for (const [op, ...v] of area.commands) {
            if (op === 'M' || op === 'L') { current = [v[0], v[1]]; out.push(current); }
            else if (op === 'C') { const end = [v[4], v[5]]; cubic(current, [v[0], v[1]], [v[2], v[3]], end); current = end; }
        }
        return out;
    }
    draw(painter, camera) {
        this.lastDrawnPaths = this.lastDrawnPoints = this.lastDrawnBlocks = this.lastDrawnRoads = this.lastDrawnLabels = 0;
        this.visible = false; const box = this.sourceBox(camera); if (!box) return false;
        this.visible = true; this.box = box;
        const d = this.drawing, crop = d.crop;
        this.polygon(painter, camera, [[crop[0], crop[1]], [crop[2], crop[1]], [crop[2], crop[3]], [crop[0], crop[3]]], box, COLORS.paper);
        for (const area of d.areas) {
            if (this.outside(area.bounds, box)) continue;
            if (this.polygon(painter, camera, this.areaPoints(area, camera), box,
                area.kind === 'water' ? COLORS.water : COLORS.park, COLORS.road, .65)) this.lastDrawnPaths++;
        }
        for (const block of d.blocks) {
            if (this.outside(block.bounds, box)) continue;
            if (this.polygon(painter, camera, block.points, box, COLORS.block, COLORS.blockEdge, .45)) {
                this.lastDrawnBlocks++; this.lastDrawnPaths++;
            }
        }
        const screen = {left: -2, right: camera.width + 2, bottom: -2, top: camera.height + 2};
        for (const road of d.roads) {
            if (this.outside(road.bounds, box)) continue;
            let visible = false;
            if (road.bridge) this.polygon(painter, camera, [...road.edges[0], ...[...road.edges[1]].reverse()], box, COLORS.paper);
            for (const edge of road.edges) for (let i = 1; i < edge.length; i++) {
                const clipped = G.clipLine(edge[i - 1], edge[i], box); if (!clipped) continue;
                const a = this.project(camera, clipped[0]), b = this.project(camera, clipped[1]); if (!a || !b) continue;
                const segment = G.clipLine([a.x, a.y], [b.x, b.y], screen);
                if (segment) { painter.line(segment, COLORS.road, .75); visible = true; this.lastDrawnPoints += 2; }
            }
            if (visible) { this.lastDrawnRoads++; this.lastDrawnPaths += 2; }
        }
        for (const excluded of d.exclude) this.polygon(painter, camera, excluded.points, box, COLORS.paper);
        return true;
    }
    drawLabels(painter, camera) {
        this.lastDrawnLabels = 0; if (!this.visible) return;
        const occupied = [{left: 0, right: 330, bottom: 0, top: 60},
            {left: 0, right: 360, bottom: camera.height - 60, top: camera.height},
            {left: camera.width - 110, right: camera.width, bottom: camera.height - 120, top: camera.height}];
        const labels = [...this.drawing.labels].sort((a, b) => b.priority - a.priority || a.id.localeCompare(b.id));
        for (const label of labels) {
            if (camera.zoom < label.minZoom || this.drawing.exclude.some(e => G.pointInRing(label.position, e.points))) continue;
            const [x, y] = label.position, box = this.box;
            if (x < box.left || x > box.right || y < box.bottom || y > box.top) continue;
            const p = this.project(camera, label.position), a = label.angle * P.RAD;
            const tangent = this.project(camera, [x + Math.cos(a) * 10, y + Math.sin(a) * 10]);
            if (!p || !tangent) continue;
            let angle = Math.atan2(tangent.y - p.y, tangent.x - p.x);
            if (angle > Math.PI / 2) angle -= Math.PI; if (angle < -Math.PI / 2) angle += Math.PI;
            const scale = Math.hypot(tangent.x - p.x, tangent.y - p.y) / 10;
            const size = P.clamp(label.size * scale, label.kind === 'water' ? 14 : 11, label.kind === 'district' ? 24 : label.kind === 'water' ? 25 : 19);
            const italic = label.kind === 'water' || label.kind === 'park';
            const width = (painter.measureText ? painter.measureText(label.text, size, italic) : label.text.length * size * .51) + 8;
            const height = size + 4, ca = Math.cos(angle), sa = Math.sin(angle);
            const corners = [[-width / 2, -height + 3], [width / 2, -height + 3], [width / 2, 5], [-width / 2, 5]]
                .map(([dx, dy]) => [p.x + ca * dx - sa * dy, p.y + sa * dx + ca * dy]);
            const bounds = {left: Math.min(...corners.map(v => v[0])), right: Math.max(...corners.map(v => v[0])),
                bottom: Math.min(...corners.map(v => v[1])), top: Math.max(...corners.map(v => v[1]))};
            if (bounds.left < 10 || bounds.right > camera.width - 10 || bounds.bottom < 10 || bounds.top > camera.height - 10 ||
                occupied.some(b => bounds.left < b.right + 5 && bounds.right + 5 > b.left && bounds.bottom < b.top + 4 && bounds.top + 4 > b.bottom)) continue;
            occupied.push(bounds);
            painter.polygon(corners, label.kind === 'water' ? COLORS.water : label.kind === 'park' ? COLORS.park : COLORS.paper);
            painter.text(label.text, p.x, p.y, size, COLORS.ink, 'center', italic, angle); this.lastDrawnLabels++;
        }
        painter.rect(12, camera.height - 54, 347, 21, '#ede3c9');
        painter.text(this.drawing.title.toUpperCase() + ' · ' + this.drawing.date + (this.drawing.credit ? ' · ' + this.drawing.credit : ''), 19, camera.height - 40, 11, COLORS.ink);
    }
}
module.exports = {MapDrawing, DRAWING_COLORS: COLORS};
