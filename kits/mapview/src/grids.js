'use strict';
const P = require('./projection'), UTM = require('./utm'), UPS = require('./ups'), G = require('./geometry');
const STEPS = [.5, 1, 2, 5, 10, 15, 30, 45, 90];
function niceStep(target) { return STEPS.reduce((best, n) => Math.abs(Math.log(n / target)) < Math.abs(Math.log(best / target)) ? n : best); }
function angleLabel(value, axis, step) {
    if (axis === 'lon') value = P.wrap(value);
    let decimals = Math.max(0, Math.min(5, Math.ceil(-Math.log10(step))));
    while (decimals < 5 && Math.abs(step * 10 ** decimals - Math.round(step * 10 ** decimals)) > 1e-7) decimals++;
    const magnitude = Math.abs(value).toFixed(decimals).replace(/(\.\d*?)0+$/, '$1').replace(/\.$/, '');
    return magnitude + '°' + (Math.abs(value) < 1e-8 ? '' : axis === 'lon' ? value < 0 ? 'W' : 'E' : value < 0 ? 'S' : 'N');
}
function visibleBounds(camera) {
    const points = [];
    for (let y = 0; y <= 4; y++) for (let x = 0; x <= 4; x++) {
        const p = camera.unproject({x: camera.width * x / 4, y: camera.height * y / 4});
        if (p) points.push({lon: camera.center.lon + P.wrap(p.lon - camera.center.lon), lat: p.lat});
    }
    const b = camera.geographicBounds();
    return {left: points.length ? Math.min(...points.map(p => p.lon)) : b.left,
        right: points.length ? Math.max(...points.map(p => p.lon)) : b.right,
        bottom: points.length ? Math.min(...points.map(p => p.lat)) : b.bottom,
        top: points.length ? Math.max(...points.map(p => p.lat)) : b.top};
}
function clipBounds(camera) {
    const half = camera.blend === 0 ? Math.min(camera.width / 2, Math.PI * camera.scale) : camera.width / 2;
    return {left: camera.width / 2 - half + 8, right: camera.width / 2 + half - 8, bottom: 8, top: camera.height - 8};
}
function projectLine(camera, points) {
    const box = clipBounds(camera), segments = [];
    let prev = null;
    for (const geo of points) {
        const p = camera.project(geo, true);
        if (prev && p) {
            const segment = G.clipLine([prev.x, prev.y], [p.x, p.y], box);
            if (segment) segments.push(segment);
        }
        prev = p;
    }
    return segments;
}
function edgeLabel(segments, axis, camera) {
    const box = clipBounds(camera);
    const points = segments.flat();
    const near = axis === 'lon' ? points.filter(p => p[1] <= 8.01 || p[1] >= camera.height - 8.01) :
        points.filter(p => p[0] <= box.left + .01 || p[0] >= box.right - .01);
    if (!near.length) return null;
    near.sort((a, b) => axis === 'lon' ? a[1] - b[1] : a[0] - b[0]);
    const [x, y] = near[0];
    return axis === 'lon' ? {x, y: y < camera.height / 2 ? 21 : camera.height - 12, align: 'center'} :
        {x: x < camera.width / 2 ? box.left + 4 : box.right - 4, y: y + 4, align: x < camera.width / 2 ? 'left' : 'right'};
}
function graticule(camera) {
    const bounds = camera.geographicBounds(), visible = visibleBounds(camera);
    const lonStep = niceStep((visible.right - visible.left) * 145 / camera.width);
    const latStep = niceStep((visible.top - visible.bottom) * 110 / camera.height);
    const lines = [];
    for (const axis of ['lon', 'lat']) {
        const step = axis === 'lon' ? lonStep : latStep;
        const start = axis === 'lon' ? bounds.left : bounds.bottom, end = axis === 'lon' ? bounds.right : bounds.top;
        const a = axis === 'lon' ? bounds.bottom : bounds.left, b = axis === 'lon' ? bounds.top : bounds.right;
        const count = Math.max(24, Math.min(256, Math.ceil((b - a) / .5)));
        for (let i = Math.ceil(start / step); i <= Math.floor(end / step) && lines.length < 180; i++) {
            const value = i * step, points = [];
            for (let j = 0; j <= count; j++) {
                const v = a + (b - a) * j / count;
                points.push({lon: axis === 'lon' ? value : v, lat: axis === 'lon' ? v : value});
            }
            const segments = projectLine(camera, points);
            if (segments.length) lines.push({axis, value, segments, label: angleLabel(value, axis, step),
                placement: edgeLabel(segments, axis, camera)});
        }
    }
    return {lines, lonStep, latStep};
}
function metricGrid(camera) {
    if (camera.blend !== 1 || camera.metersPerPixel > 30) return null;
    const polar = camera.center.lat > 84 || camera.center.lat < -80, projection = polar ? UPS : UTM;
    const frame = polar ? {south: camera.center.lat < 0} : UTM.zoneAt(camera.center.lon, camera.center.lat), positions = [];
    for (let y = -1; y <= 5; y++) for (let x = -1; x <= 5; x++) {
        const g = camera.unproject({x: camera.width * x / 4, y: camera.height * y / 4});
        if (g) positions.push(projection.forward(g.lon, g.lat, frame));
    }
    if (!positions.length) return null;
    const bounds = {left: Math.min(...positions.map(p => p.x)), right: Math.max(...positions.map(p => p.x)),
        bottom: Math.min(...positions.map(p => p.y)), top: Math.max(...positions.map(p => p.y))};
    const step = 1000 / camera.metersPerPixel > 240 ? 100 : 1000, lines = [];
    for (const axis of ['x', 'y']) {
        const start = axis === 'x' ? bounds.left : bounds.bottom, end = axis === 'x' ? bounds.right : bounds.top;
        const a = axis === 'x' ? bounds.bottom : bounds.left, b = axis === 'x' ? bounds.top : bounds.right;
        for (let i = Math.ceil(start / step); i <= Math.floor(end / step) && lines.length < 200; i++) {
            const value = i * step, points = [], major = value % 1000 === 0;
            for (let j = 0; j <= 16; j++) {
                const other = a + (b - a) * j / 16;
                const p = projection.inverse(axis === 'x' ? value : other, axis === 'x' ? other : value, frame);
                p.lon = camera.center.lon + P.wrap(p.lon - camera.center.lon); points.push(p);
            }
            const segments = projectLine(camera, points);
            if (segments.length) lines.push({axis, value, major, segments,
                label: (value / 1000).toFixed(0) + ' km ' + (axis === 'x' ? 'E' : 'N'),
                placement: major ? edgeLabel(segments, axis === 'x' ? 'lon' : 'lat', camera) : null});
        }
    }
    return {frame, step, lines, caption: '1 km grid · ' + (polar ? 'UPS ' + (frame.south ? 'South' : 'North') : 'UTM ' + frame.zone + (frame.south ? 'S' : 'N')) +
        (step === 100 ? ' · 100 m subdivisions' : '')};
}
function drawLabels(painter, lines, color, occupied = []) {
    for (const line of lines) {
        const p = line.placement;
        if (!p) continue;
        const width = line.label.length * 6.2 + 8;
        const box = {x: p.x - (p.align === 'right' ? width : p.align === 'center' ? width / 2 : 0), y: p.y - 11, width, height: 15};
        if (occupied.some(b => box.x < b.x + b.width + 8 && box.x + box.width + 8 > b.x &&
            box.y < b.y + b.height + 4 && box.y + box.height + 4 > b.y)) continue;
        occupied.push(box); painter.rect(box.x, box.y, width, 15, '#ede3c9');
        painter.text(line.label, p.x, p.y, 10, color, p.align);
    }
    return occupied;
}
module.exports = {graticule, metricGrid, angleLabel, drawLabels, projectLine};
