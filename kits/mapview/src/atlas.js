'use strict';
const P = require('./projection');
const G = require('./geometry');
const Grid = require('./grids');
const COLORS = Object.freeze({paper: '#ede3c9', ocean: '#dbe1d2', land: '#eee0b9',
    ink: '#514935', coast: '#837252', grid: '#b2b8a4', halo: '#c4cdbb', muted: '#80765e', accent: '#8b533b'});
const LABELS = [
    ['N O R T H', -108, 51, 17], ['A M E R I C A', -103, 39, 17],
    ['S O U T H', -61, -7, 15], ['A M E R I C A', -61, -17, 15],
    ['E U R O P E', 22, 52, 13], ['A F R I C A', 19, 7, 18],
    ['A S I A', 92, 45, 23], ['A U S T R A L I A', 134, -25, 12],
    ['PACIFIC OCEAN', -147, 7, 12, true], ['ATLANTIC', -35, 20, 13, true],
    ['OCEAN', -34, 10, 12, true], ['INDIAN OCEAN', 78, -22, 12, true]
];
const CITIES = [
    ['London', -.1276, 51.5072], ['Paris', 2.3522, 48.8566], ['Lisbon', -9.1393, 38.7223],
    ['Constantinople', 28.9784, 41.0082], ['Alexandria', 29.9187, 31.2001], ['Bombay', 72.8777, 19.076],
    ['Calcutta', 88.3639, 22.5726], ['Singapore', 103.8198, 1.3521], ['Hong Kong', 114.1694, 22.3193],
    ['Yokohama', 139.638, 35.4437], ['Sydney', 151.2093, -33.8688], ['Cape Town', 18.4241, -33.9249],
    ['New York', -74.006, 40.7128], ['San Francisco', -122.4194, 37.7749],
    ['Rio de Janeiro', -43.1729, -22.9068], ['Valparaiso', -71.6273, -33.0472]
];
const RANGES = [
    [[-126, 57], [-118, 47], [-109, 37], [-105, 28]],
    [[-76, 7], [-78, -4], [-72, -18], [-70, -34], [-73, -48]],
    [[-10, 31], [0, 34], [9, 35]], [[6, 46], [10, 47], [15, 46]],
    [[69, 35], [78, 32], [87, 29], [97, 28]], [[55, 60], [60, 53]],
    [[143, -17], [147, -27], [149, -36]], [[36, 8], [38, -3]]
];

class Atlas {
    constructor(data) {
        this.levels = {overview: G.prepareLand(data.overview), detail: G.prepareLand(data.detail)};
        this.cachedCamera = null; this.cachedRevision = -1; this.geometry = null;
    }
    draw(painter, camera, options = {}) {
        painter.rect(0, 0, camera.width, camera.height, COLORS.paper);
        const half = camera.blend === 0 ? Math.min(camera.width / 2, Math.PI * camera.scale) : camera.width / 2;
        const left = camera.width / 2 - half;
        painter.viewport(left, 0, half * 2, camera.height, p => {
            // The painter's clipped subport has a local origin; restore map coordinates.
            p.viewport(-left, 0, camera.width, camera.height, q => this.drawMap(q, camera, options));
        });
        if (left > 145) {
            const x = left / 2, y = camera.height * .45;
            painter.line([[x - 48, y - 72], [x + 48, y - 72]], COLORS.muted, .6);
            painter.text('COASTS', x, y - 43, 16, COLORS.ink, 'center');
            painter.text('&', x, y - 20, 14, COLORS.muted, 'center', true);
            painter.text('SEAS', x, y + 5, 16, COLORS.ink, 'center');
            painter.text('A General Atlas', x, y + 39, 12, COLORS.muted, 'center', true);
            painter.line([[x - 48, y + 62], [x + 48, y + 62]], COLORS.muted, .6);
            this.compass(painter, camera.width - x, camera.height * .52, 38, camera);
        } else this.compass(painter, camera.width - 58, camera.height - 65, 22, camera);
        if (camera.blend === 0) {
            const right = camera.width - left;
            painter.line([[left, 0], [left, camera.height]], COLORS.grid, .7);
            painter.line([[right, 0], [right, camera.height]], COLORS.grid, .7);
        }
    }
    drawMap(painter, camera, options = {}) {
        const C = COLORS, w = camera.width, h = camera.height;
        painter.rect(0, 0, w, h, C.ocean);
        // Fine engraved rules give the sea a little paper texture without raster assets.
        for (let y = 3; y < h; y += 7) painter.line([[0, y], [w, y]], '#d6ddcd', .35);
        if (this.cachedCamera !== camera || this.cachedRevision !== camera.revision) {
            this.geometry = G.landGeometry(this.levels[camera.zoom > 2 ? 'detail' : 'overview'], camera);
            this.cachedCamera = camera; this.cachedRevision = camera.revision;
        }
        const {fills, holes, coasts} = this.geometry;
        for (const ring of fills) painter.polygon(ring, C.land);
        for (const ring of holes) painter.polygon(ring, C.ocean);
        for (const segment of coasts) painter.line(segment, C.halo, 3.2);
        // Fill once more to leave the wash on the seaward side of the coast.
        for (const ring of fills) painter.polygon(ring, C.land);
        for (const ring of holes) painter.polygon(ring, C.ocean);
        for (const segment of coasts) painter.line(segment, C.coast, .8);
        if (camera.zoom < 4) this.mountains(painter, camera);
        if (options.labels !== false) this.labels(painter, camera);
        if (options.detailLayer) options.detailLayer.draw(painter, camera);
        this.graticule(painter, camera, options);
        options.detailLayer?.drawLabels?.(painter, camera);
        if (camera.blend === 1) for (const lat of [-90, 90]) {
            const p = camera.project({lon: camera.center.lon, lat});
            if (!p || p.x < 12 || p.x > w - 12 || p.y < 12 || p.y > h - 12) continue;
            painter.circle(p.x, p.y, 4, C.paper, C.accent, 1);
            painter.text((lat > 0 ? 'North Pole · 90°N' : 'South Pole · 90°S'), p.x + 10, p.y - 9, 12, C.ink);
        }
        if (options.crosshair) {
            painter.line([[w / 2 - 9, h / 2], [w / 2 + 9, h / 2]], C.accent, .8);
            painter.line([[w / 2, h / 2 - 9], [w / 2, h / 2 + 9]], C.accent, .8);
        }
    }
    graticule(painter, camera, options = {}) {
        const geo = options.graticule === false ? {lines: []} : Grid.graticule(camera);
        const metric = options.metricGrid === false ? null : Grid.metricGrid(camera);
        for (const line of geo.lines) for (const segment of line.segments) painter.line(segment, COLORS.grid, .55, .65);
        if (metric) for (const line of metric.lines) for (const segment of line.segments)
            painter.line(segment, line.major ? '#9a735b' : '#b8aa91', line.major ? .85 : .4, line.major ? .8 : .35);
        const occupied = metric ? [{x: 12, y: 30, width: 305, height: 22}] : [];
        Grid.drawLabels(painter, geo.lines, COLORS.ink, occupied);
        if (metric) {
            Grid.drawLabels(painter, metric.lines.filter(l => l.major), '#8b533b', occupied);
            painter.rect(12, 30, metric.step === 100 ? 302 : 205, 22, COLORS.paper);
            painter.text(metric.caption, 19, 45, 11, COLORS.accent);
        }
        this.grid = {geo, metric};
    }
    labels(painter, camera) {
        const visible = (p, inset = 20) => p && p.x > inset && p.x < camera.width - inset && p.y > inset && p.y < camera.height - inset;
        const labelScale = Math.max(.5, Math.min(1, 2 * Math.PI * camera.baseScale / 800));
        if (camera.zoom < 2.2) for (const [name, lon, lat, size, italic] of LABELS) {
            const p = camera.project({lon, lat});
            if (visible(p, 45)) painter.text(name, p.x, p.y, size * labelScale * Math.min(1.2, 1 + camera.zoom * .08),
                italic ? '#818675' : COLORS.ink, 'center', italic);
        }
        if (camera.zoom > .8) for (const [name, lon, lat] of CITIES) {
            const p = camera.project({lon, lat});
            if (!visible(p)) continue;
            painter.circle(p.x, p.y, 2.1, COLORS.paper, COLORS.ink, .9);
            painter.text(name, p.x + 7, p.y - 5, 13, COLORS.ink, 'left', true);
        }
    }
    mountains(painter, camera) {
        for (const range of RANGES) for (let j = 1; j < range.length; j++) {
            const a = range[j - 1], b = range[j];
            const count = Math.ceil(Math.hypot(b[0] - a[0], b[1] - a[1]) / 1.7);
            for (let i = 0; i < count; i++) {
                const t = i / count, p = camera.project({lon: a[0] + t * (b[0] - a[0]), lat: a[1] + t * (b[1] - a[1])});
                if (!p || p.x < 5 || p.x > camera.width - 5 || p.y < 5 || p.y > camera.height - 5) continue;
                const s = 2.5 + Math.min(2, camera.zoom);
                if (!G.landContainsBox({left: p.x - s - 1, right: p.x + s + 1,
                    bottom: p.y - s - 1, top: p.y + s + 1}, this.geometry)) continue;
                painter.line([[p.x - s, p.y + s], [p.x, p.y - s], [p.x + s, p.y + s]], '#a69a77', .6);
                painter.line([[p.x, p.y - s], [p.x + 1, p.y + s]], '#a69a77', .5);
            }
        }
    }
    compass(painter, x, y, r, camera) {
        painter.circle(x, y, r * .8, null, COLORS.muted, .6);
        for (let i = 0; i < 8; i++) {
            const a = i * Math.PI / 4 + P.rotation(camera.projectionCenter), len = i % 2 ? r * .65 : r;
            const tip = [x + Math.sin(a) * len, y - Math.cos(a) * len];
            const left = [x + Math.sin(a - Math.PI / 2) * 4, y - Math.cos(a - Math.PI / 2) * 4];
            const right = [x + Math.sin(a + Math.PI / 2) * 4, y - Math.cos(a + Math.PI / 2) * 4];
            painter.polygon([[x, y], left, tip], COLORS.ink);
            painter.polygon([[x, y], right, tip], COLORS.paper, COLORS.muted, .5);
        }
        if (Math.abs(camera.center.lat) > 89.9) painter.text('POLAR', x, y - r - 9, 9, COLORS.ink, 'center');
        else {
            const a = P.rotation(camera.projectionCenter);
            painter.text('N', x + Math.sin(a) * (r + 14), y - Math.cos(a) * (r + 14), 12, COLORS.ink, 'center');
        }
    }
}
module.exports = {Atlas, COLORS, CITIES};
