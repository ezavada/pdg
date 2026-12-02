'use strict';
const assert = require('assert/strict');
const {MapCamera, MapInteraction, Atlas, projection: P} = require('../src');
const {DemoView, PRESETS} = require('../src/demo-view');
const G = require('../src/geometry'), data = require('../assets/world.json');
const UTM = require('../src/utm'), Grid = require('../src/grids');
const {MapDrawing} = require('../src/map-drawing');
const drawing = require('../assets/london-1862-drawing.json'), UPS = require('../src/ups');
const london = require('../assets/london-1862.json'), reference = require('./proj-reference.json');
let checks = 0;
function test(name, fn) { fn(); checks++; console.log('PASS', name); }
function near(a, b, tolerance = 1e-7) { assert(Math.abs(a - b) <= tolerance, `${a} != ${b}`); }
function screenNear(a, b, tolerance = .01) { assert(Math.hypot(a.x - b.x, a.y - b.y) < tolerance, JSON.stringify({a, b})); }
function settle(c) { for (let i = 0; i < 160; i++) c.tick(16); }

test('known Mercator positions and smooth, configurable projection endpoints', () => {
    near(P.mercator(0), 0); near(P.mercator(45), Math.log(1 + Math.sqrt(2)));
    near(P.mercator(P.MAX_LAT), Math.PI); near(P.inverseMercator(Math.PI), P.MAX_LAT);
    for (const z of [0, 1, 1.5]) near(P.blendAt(z), 0);
    for (const z of [4.5, 8, 12]) near(P.blendAt(z), 1);
    near(P.blendAt(3), .5);
    for (const edge of [1.5, 4.5]) assert(Math.abs(P.blendAt(edge + 1e-4) - P.blendAt(edge - 1e-4)) < 1e-7);
});
test('AE radial distance and azimuth against spherical great-circle control points', () => {
    for (const lat of [0, 48, 75, -60]) for (const lon of [0, 179, -150]) {
        const c = new MapCamera({center: {lon, lat}, zoom: 5});
        for (const bearing of [0, 30, 90, 180, 270]) for (const angular of [.001, .01, .05]) {
            const p0 = lat * P.RAD, b = bearing * P.RAD;
            const phi = Math.asin(Math.sin(p0) * Math.cos(angular) + Math.cos(p0) * Math.sin(angular) * Math.cos(b));
            const lam = lon * P.RAD + Math.atan2(Math.sin(b) * Math.sin(angular) * Math.cos(p0),
                Math.cos(angular) - Math.sin(p0) * Math.sin(phi));
            const p = c.project({lon: lam * P.DEG, lat: phi * P.DEG});
            const dx = p.x - c.width / 2, dy = p.y - c.height / 2;
            near(Math.hypot(dx, dy) * c.metersPerPixel, angular * P.RADIUS, .00001);
            near(Math.atan2(dx, -dy), Math.atan2(Math.sin(b), Math.cos(b)), 1e-7);
        }
    }
    assert.strictEqual(P.forward(180, 0, {lon: 0, lat: 0}, 1), null);
});
test('forward/inverse round trips at overview, blend, local, dateline and high latitude', () => {
    let samples = 0;
    for (const lat of [0, 48, 75, -75]) for (const lon of [0, 179, -179])
        for (const zoom of [0, 1.5, 2, 3.1, 4.5, 8, 12]) {
            const c = new MapCamera({width: 1232, height: 686, center: {lon, lat}, zoom});
            for (let x = 0; x <= 6; x++) for (let y = 0; y <= 6; y++) {
                const screen = {x: c.width * x / 6, y: c.height * y / 6}, geo = c.unproject(screen);
                if (geo) { screenNear(c.project(geo), screen); samples++; }
            }
        }
    assert(samples > 3000);
});
test('animated and immediate zoom hold the geographic cursor anchor across the morph', () => {
    for (const lat of [0, 48, 75]) for (const zoom of [1.4, 2.5, 4.4]) {
        const c = new MapCamera({width: 1200, height: 680, center: {lon: 179, lat}, zoom});
        const p = {x: 750, y: 300}, g = c.unproject(p);
        c.zoomBy(1.5, p); for (let i = 0; i < 160; i++) { c.tick(16); screenNear(c.project(g), p); }
        c.zoomBy(-.7, p, false); screenNear(c.project(g), p);
    }
});
test('grab pan retains anchor, moves in expected direction and wraps the dateline', () => {
    for (const zoom of [0, 2, 3.3, 5, 10]) {
        const c = new MapCamera({zoom, center: {lon: 179.9, lat: 48}});
        const a = {x: 400, y: 300}, b = {x: 280, y: 340}, g = c.unproject(a);
        c.beginPan(a, 100); c.movePan(b, 130); c.endPan(140, false);
        screenNear(c.project(g), b);
        assert(c.center.lon >= -180 && c.center.lon < 180);
    }
});
test('inertia decays, click does not fling, cancellation stops motion, timing is bounded', () => {
    const c = new MapCamera({zoom: 3});
    c.beginPan({x: 400, y: 300}, 0); c.movePan({x: 430, y: 315}, 30); c.endPan(35);
    const lon = c.center.lon; assert(c.moving); c.tick(16); assert.notStrictEqual(c.center.lon, lon);
    settle(c); assert(!c.moving);
    const input = new MapInteraction(c);
    input.down({x: 400, y: 300}, 100); input.up(105); assert(!c.moving);
    input.down({x: 400, y: 300}, 200); input.move({x: 440, y: 310}, 230); input.up(235, 0, true);
    assert(!c.moving); assert(!c.drag); assert.strictEqual(input.pointers.size, 0);
    c.zoomBy(1); c.tick(999999); assert(c.zoom < c.targetZoom); // No giant resume-frame jump.
});
test('wheel accumulation, limits, keyboard and two-finger pinch use the same camera', () => {
    const c = new MapCamera({zoom: 3}), input = new MapInteraction(c), p = {x: 400, y: 300};
    input.wheel(-100, p); input.wheel(-100, p); near(c.targetZoom, 3.5); settle(c);
    input.down({x: 350, y: 300}, 0, 1); input.down({x: 450, y: 300}, 0, 2);
    const geo = c.unproject(p);
    input.move({x: 300, y: 300}, 16, 1); input.move({x: 500, y: 300}, 32, 2);
    near(c.zoom, 4.5, 1e-4); screenNear(c.project(geo), p, .1);
    input.up(40, 2); assert(c.drag); input.up(42, 1); assert(!c.drag);
    input.key('Home'); near(c.zoom, 0); input.key('-'); settle(c); near(c.zoom, 0);
    for (let i = 0; i < 40; i++) input.key('+'); settle(c); near(c.zoom, c.maxZoom);
    input.key('ArrowLeft'); assert(c.center.lon > 0 || c.center.lon < 0);
    assert.strictEqual(input.key('q'), false);
});
test('geographic and screen clipping preserve concave polygons and clipped lines', () => {
    const box = {left: 0, right: 10, bottom: 0, top: 10};
    assert.deepEqual(G.clipLine([-2, 5], [20, 5], box), [[0, 5], [10, 5]]);
    assert.strictEqual(G.clipLine([-2, -1], [20, -1], box), null);
    const ring = G.clipPolygon([[-2, -2], [12, -2], [12, 12], [5, 6], [-2, 12]], box);
    assert(ring.length >= 5); assert(ring.every(p => p[0] >= 0 && p[0] <= 10 && p[1] >= 0 && p[1] <= 10));
});
test('contact cancellation, third contact removal and wheel interruption leave valid gesture state', () => {
    const c = new MapCamera({width: 1200, height: 600}), input = new MapInteraction(c);
    assert(!input.down({x: 0, y: 300}, 0, 1)); assert.strictEqual(input.pointers.size, 0);
    c.setView({lon: 10, lat: 45}, 3);
    input.down({x: 450, y: 300}, 10, 1); input.down({x: 550, y: 300}, 12, 2);
    input.down({x: 600, y: 300}, 14, 3); input.up(16, 3);
    input.move({x: 560, y: 300}, 20, 2); assert(Number.isFinite(c.zoom));
    input.wheel(-100, {x: 500, y: 300}); assert.strictEqual(input.pointers.size, 0); assert(!c.drag);
    input.down({x: 450, y: 300}, 30, 1); input.up(35, 1, true); assert(!c.moving);
});
test('real coastlines render across seams and local windows without nonfinite geometry', () => {
    const atlas = new Atlas(data);
    for (const preset of PRESETS) {
        const c = new MapCamera({width: 1232, height: 686, center: preset.center, zoom: preset.zoom});
        const geometry = G.landGeometry(atlas.levels[preset.zoom > 2 ? 'detail' : 'overview'], c);
        if (preset.id !== 'north-pole') assert(geometry.fills.length > 0, preset.id);
        for (const points of [...geometry.fills, ...geometry.holes, ...geometry.coasts])
            assert(points.flat().every(Number.isFinite), preset.id + ' finite coordinates');
        if (!['london', 'north-pole', 'south-pole'].includes(preset.id)) assert(geometry.coasts.length > 0, preset.id);
    }
    const c = new MapCamera({center: {lon: 179.99, lat: -16.5}, zoom: 7});
    const g = G.landGeometry(atlas.levels.detail, c);
    assert(g.fills.length > 0, 'Fiji is present on both sides of the dateline');
});
test('demo routes input, resizes, rejects malformed camera configuration and keeps data immutable', () => {
    const before = JSON.stringify(data.overview), d = new DemoView(data);
    d.resize(700, 600); assert(d.compact); d.action('europe'); assert(d.camera.blend > 0 && d.camera.blend < 1);
    const p = {x: d.frame.x + d.frame.width / 2, y: d.frame.y + d.frame.height / 2};
    assert(d.down(p, 0)); d.move({x: p.x + 30, y: p.y + 20}, 20); d.up(30);
    d.input.key('Home'); near(d.camera.zoom, 0); assert(!d.wheel(120, {x: -1, y: -1}));
    assert.throws(() => new MapCamera({maxZoom: Infinity}), RangeError);
    assert.throws(() => d.camera.setView({lon: NaN, lat: 0}), RangeError);
    assert.throws(() => d.camera.setViewport(0, 100), RangeError);
    assert.equal(JSON.stringify(data.overview), before);
});
test('AE and UTM agree with independent PROJ control values including 78 degrees north', () => {
    for (const q of reference.aeqd) {
        const p = P.forward(q.point.lon, q.point.lat, q.center, 1), scale = P.RADIUS * Math.cos(q.center.lat * P.RAD);
        near(p.x * scale, q.x, .0001); near(-p.y * scale, q.y, .0001);
    }
    for (const q of reference.utm) {
        const frame = {zone: q.zone, south: q.south}, p = UTM.forward(q.lon, q.lat, frame);
        near(p.x, q.x, .003); near(p.y, q.y, .003);
        const g = UTM.inverse(q.x, q.y, frame);
        near(P.wrap(g.lon - q.lon), 0, .000001); near(g.lat, q.lat, .000001);
    }
    assert.equal(UTM.zoneAt(5, 60).zone, 32); assert.equal(UTM.zoneAt(17, 78).zone, 33);
    assert.equal(UTM.zoneAt(32, 75).zone, 35);
});
test('one-kilometre UTM cells project as locally square cells at northern street zooms', () => {
    for (const lat of [51.5, 75, 78]) for (const zoom of [12, 15]) {
        const c = new MapCamera({center: {lon: 17, lat}, zoom});
        const frame = UTM.zoneAt(17, lat), center = UTM.forward(17, lat, frame);
        const x = Math.floor(center.x / 1000) * 1000, y = Math.floor(center.y / 1000) * 1000;
        const corners = [[x, y], [x + 1000, y], [x + 1000, y + 1000], [x, y + 1000]]
            .map(p => c.project(UTM.inverse(p[0], p[1], frame)));
        const lengths = corners.map((p, i) => Math.hypot(p.x - corners[(i + 1) % 4].x, p.y - corners[(i + 1) % 4].y) * c.metersPerPixel);
        assert(lengths.every(n => n > 995 && n < 1005), JSON.stringify({lat, lengths}));
        assert(Math.max(...lengths) / Math.min(...lengths) < 1.004, 'No Mercator latitude squeeze in local metric cells');
    }
});
test('angular graticules curve regionally and never subdivide below half a degree', () => {
    for (const [center, zoom] of [[{lon: 0, lat: 0}, 0], [{lon: 17, lat: 78}, 4.8], [{lon: 17, lat: 78}, 15]]) {
        const c = new MapCamera({width: 1232, height: 686, center, zoom}), geo = Grid.graticule(c);
        if (zoom < 15) {
            assert(geo.lines.some(l => l.axis === 'lat' && l.placement));
            assert(geo.lines.some(l => l.axis === 'lon' && l.placement));
        }
        assert(geo.lines.every(l => l.label.includes('°')));
        assert(geo.latStep >= .5 && geo.lonStep >= .5);
        assert(geo.lines.every(l => Math.abs(l.value * 2 - Math.round(l.value * 2)) < 1e-8));
    }
    const c = new MapCamera({center: {lon: 17, lat: 78}, zoom: 4.8});
    const a = c.project({lon: 12, lat: 78}), m = c.project({lon: 17, lat: 78}), b = c.project({lon: 22, lat: 78});
    assert(Math.abs((a.y + b.y) / 2 - m.y) > 1, 'A latitude parallel is curved in the regional AE view');
    assert.equal(Grid.angleLabel(-51.5, 'lat', .5), '51.5°S');
    assert.equal(Grid.angleLabel(181, 'lon', 1), '179°W');
    assert.equal(Grid.angleLabel(.125, 'lon', .025), '0.125°E');
    const metric = Grid.metricGrid(new MapCamera({center: {lon: 17, lat: 78}, zoom: 12}));
    assert(metric.caption.includes('1 km')); assert(metric.caption.includes('UTM 33N')); assert.equal(metric.step, 100);
});
test('mountain strokes, including their footprint, remain on land and avoid narrow bays', () => {
    const atlas = new Atlas(data); let count = 0;
    for (const zoom of [0, 1, 2.5]) {
        const c = new MapCamera({width: 1232, height: 686, zoom});
        atlas.geometry = G.landGeometry(atlas.levels[zoom > 2 ? 'detail' : 'overview'], c);
        atlas.mountains({line(points) {
            count++;
            for (let i = 1; i < points.length; i++) for (let j = 0; j <= 8; j++) {
                const t = j / 8, p = [points[i - 1][0] * (1 - t) + points[i][0] * t,
                    points[i - 1][1] * (1 - t) + points[i][1] * t];
                assert(G.isLand(p, atlas.geometry), 'Mountain ink must not enter the sea');
            }
        }}, c);
    }
    assert(count > 40, 'Keep inland mountains rather than hiding the entire layer');
    const polygon = [[0, 0], [20, 0], [20, 20], [11, 20], [11, 8], [9, 8], [9, 20], [0, 20]];
    const geometry = {fills: [polygon], holes: [], coasts: polygon.map((p, i) => [p, polygon[(i + 1) % polygon.length]])};
    assert(!G.landContainsBox({left: 7, right: 13, bottom: 6, top: 10}, geometry), 'Glyph bounding boxes cannot straddle a narrow bay');
});
test('the London drawing uses rectangular blocks, road-edge pairs, area curves and embedded text', () => {
    assert.equal(drawing.date, 1862); assert.equal(drawing.schema, 'pdg.map-drawing/1');
    assert(drawing.blocks.length > 3000);
    assert(drawing.blocks.filter(b => b.kind === 'polygon').length / drawing.blocks.length < .05);
    for (const b of drawing.blocks) {
        assert(b.points.flat().every(Number.isFinite));
        if (b.kind === 'polygon') { assert(b.points.length <= 6); continue; }
        assert.equal(b.points.length, 4);
        const [a, c, d] = b.points;
        const ux = c[0] - a[0], uy = c[1] - a[1], vx = d[0] - c[0], vy = d[1] - c[1];
        assert(Math.abs(ux * vx + uy * vy) / Math.hypot(ux, uy) / Math.hypot(vx, vy) < .02);
        if (b.kind === 'square') near(b.size[0], b.size[1]);
    }
    assert(drawing.roads.length > 100);
    for (const r of drawing.roads) {
        assert.equal(r.edges.length, 2); assert(r.edges.every(edge => edge.length >= 2 && edge.flat().every(Number.isFinite)));
        assert(!r.commands, 'Roads are paired line segments');
    }
    assert(drawing.labels.some(l => l.text === 'Fleet Street'));
    assert(drawing.labels.some(l => l.text === 'River Thames'));
    assert(!drawing.labels.some(l => /exhibition|explanation|guide to|legend/i.test(l.text)));
    assert(drawing.areas.filter(a => a.commands.some(c => c[0] === 'C')).every(a => a.kind === 'water'));
    assert(drawing.labels.every(l => typeof l.text === 'string' && !l.commands));
});
test('semantic drawings keep registration and issue native geometry plus rotated text', () => {
    const layer = new MapDrawing(london, drawing);
    for (const control of london.controls) {
        const geo = layer.pixelToGeo(...control.pixel), pixel = layer.geoToPixel(geo);
        near(pixel[0], control.pixel[0], 1e-5); near(pixel[1], control.pixel[1], 1e-5);
    }
    const c = new MapCamera({width: 1232, height: 650, center: {lon: -.105, lat: 51.512}, zoom: 14});
    const labels = [], polygons = [];
    const painter = {polygon(points) { polygons.push(points); assert(points.flat().every(Number.isFinite)); },
        line(points) { assert(points.flat().every(Number.isFinite)); }, rect() {},
        text(value, x, y, size, color, align, italic, angle = 0) { labels.push({value, x, y, size, angle}); },
        imageQuad() { assert.fail('No map imagery is rendered'); }};
    layer.draw(painter, c); layer.drawLabels(painter, c);
    assert(layer.lastDrawnBlocks > 50 && layer.lastDrawnRoads > 1 && layer.lastDrawnLabels > 3);
    assert(layer.lastDrawnBlocks < drawing.blocks.length, 'Geographic culling retains a local subset');
    assert(labels.some(l => l.value === 'River Thames'));
    assert(labels.some(l => l.value.includes('Lane') && Math.abs(l.angle) > .2), 'Street names use rotated native text');
    assert(labels.every(l => [l.x, l.y, l.size, l.angle].every(Number.isFinite)));
    c.setView({lon: 17, lat: 78}, 12); polygons.length = 0; labels.length = 0;
    assert(!layer.draw(painter, c)); layer.drawLabels(painter, c); assert.equal(polygons.length, 0); assert.equal(labels.length, 0);
});
test('the main map title uses the historical sheet date', () => {
    const d = new DemoView(data, {detail: london, drawing}), titles = [];
    const painter = {rect() {}, polygon() {}, line() {}, circle() {}, text(value) { titles.push(value); },
        viewport(x, y, w, h, draw) { draw(this); }};
    d.action('world'); d.draw(painter); assert(titles.includes('A General Chart of the World · 1862'));
    titles.length = 0; d.action('london'); d.draw(painter); assert(titles.includes('London · 1862'));
});
test('both poles are accessible, pan across the pole, keep anchors and zoom back to Mercator', () => {
    for (const lat of [90, -90, 89.99999, -89.99999, 85, -85]) {
        const c = new MapCamera({width: 1200, height: 680, center: {lon: 20, lat}, zoom: 15});
        near(c.center.lat, lat); assert(c.metersPerPixel > 0);
        for (let x = 0; x <= 1200; x += 200) for (let y = 0; y <= 680; y += 170) {
            const screen = {x, y}; screenNear(c.project(c.unproject(screen)), screen);
        }
        const a = {x: 600, y: 340}, geo = c.unproject(a);
        c.beginPan(a, 0);
        for (let i = 1; i <= 20; i++) {
            const p = {x: 600 + i * 2, y: 340 + Math.sign(lat) * i * 3};
            c.movePan(p, i * 16); screenNear(c.project(geo), p);
        }
        c.endPan(330, false);
        const point = {x: 720, y: 280}, anchor = c.unproject(point);
        c.zoomBy(-3, point); settle(c); screenNear(c.project(anchor), point);
        const grid = Grid.metricGrid(c); assert(grid.caption.includes('UPS')); assert(grid.lines.length > 4);
        c.zoomBy(-20, {x: 600, y: 340}); settle(c);
        near(c.zoom, 0); assert(Math.abs(c.center.lat) <= 80); assert(Number.isFinite(c.center.lon));
    }
    for (const lat of [85, -85]) {
        const c = new MapCamera({center: {lon: 179.99, lat}, zoom: 5}); c.poleMeridian = 0;
        const anchor = {...c.center}; c.panBy(0, 100);
        screenNear(c.project(anchor), {x: 400, y: 400});
    }
    const atlas = new Atlas(data), c = new MapCamera({center: {lon: 0, lat: -90}, zoom: 15});
    const g = G.landGeometry(atlas.levels.detail, c);
    assert(G.isLand([c.width / 2 + .1, c.height / 2 + .1], g), 'Antarctic closure fills the actual South Pole');
    assert.equal(g.coasts.length, 0, 'Artificial polar closure is not a coastline');
});
test('UPS agrees with independent PROJ values and kilometre cells remain locally square', () => {
    for (const q of reference.ups) {
        const p = UPS.forward(q.lon, q.lat, q); near(p.x, q.x, .00001); near(p.y, q.y, .00001);
        const g = UPS.inverse(q.x, q.y, q); near(g.lat, q.lat, 1e-8);
        if (Math.abs(q.lat) !== 90) near(P.wrap(g.lon - q.lon), 0, 1e-8);
        const c = new MapCamera({center: {lon: q.lon, lat: q.lat}, zoom: 15});
        const corners = [[p.x, p.y], [p.x + 1000, p.y], [p.x + 1000, p.y + 1000], [p.x, p.y + 1000]]
            .map(p => c.project(UPS.inverse(...p, q)));
        const lengths = corners.map((p, i) => Math.hypot(p.x - corners[(i + 1) % 4].x, p.y - corners[(i + 1) % 4].y) * c.metersPerPixel);
        assert(lengths.every(n => n > 995 && n < 1003));
        assert(Math.max(...lengths) / Math.min(...lengths) < 1.004);
    }
});
test('grid controls preserve the camera and invalidate the native image cache', () => {
    const d = new DemoView(data, {detail: london, drawing}); d.action('london');
    const before = {zoom: d.camera.zoom, center: {...d.camera.center}, revision: d.renderRevision};
    assert(d.key('g')); assert(!d.mapOptions().metricGrid);
    assert(d.key('l')); assert(!d.mapOptions().graticule);
    assert.equal(d.camera.zoom, before.zoom); assert.deepEqual(d.camera.center, before.center);
    assert.equal(d.renderRevision, before.revision + 2);
    d.key('g'); d.key('l'); assert(d.mapOptions().metricGrid && d.mapOptions().graticule);
});
test('the PDG painter bounds retained native attributes during repeated zooming', () => {
    const {createPDGPainter} = require('../src/pdg-painter');
    let live = 0, peak = 0, drawn = 0, fontReleased = false;
    class Attributes {
        constructor() { live++; peak = Math.max(peak, live); this.deleted = false; }
        fillOpacity() { return this; }
        fillColor() { return this; }
        lineStyle() { return this; }
        textSize(size) { this.size = size; return this; }
        textStyle() { return this; }
        delete() { assert(!this.deleted); this.deleted = true; live--; }
    }
    const pdg = {Attributes, Point: class { constructor(x, y) { this.x = x; this.y = y; } },
        gfx: {createFont: () => ({delete() { fontReleased = true; }})}};
    const painter = createPDGPainter(pdg, {setFont() {}, drawText(text, point, attrs) {
        assert(!attrs.deleted); near(attrs.size, 10 + drawn / 1000); drawn++;
    }});
    for (let i = 0; i < 2000; i++) painter.text('London', 10, 20, 10 + i / 1000, '#514935');
    assert(peak < 400, 'Continuous text-size changes must not retain every native attribute');
    assert.equal(drawn, 2000);
    painter.dispose(); assert.equal(live, 0); assert(fontReleased);
});
console.log('PASS', checks, 'mapview checks');
