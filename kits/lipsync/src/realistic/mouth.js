'use strict';

// The colored contours are reconstructed from the supplied illustrations by
// tools/reconstruct-mouths.py. Dental anatomy comes from one immutable upper
// and lower reference arch per camera; changing a viseme only occludes it.
const fs = require('fs'), path = require('path'), zlib = require('zlib'), crypto = require('crypto');
const traces = JSON.parse(zlib.gunzipSync(fs.readFileSync(path.join(__dirname, 'mouth-traces.json.gz'))));
const dentalBytes = fs.readFileSync(path.join(__dirname, 'mouth-teeth.json'));
if (crypto.createHash('sha256').update(dentalBytes).digest('hex') !== traces.dentalReferenceSha256)
    throw Error('Mouth contours and dental reference differ; rebuild with tools/reconstruct-mouths.py');
const dental = JSON.parse(dentalBytes);
const ANGLES = Object.freeze(['front', '45deg', 'side']);
const IDS = Object.freeze(Object.keys(traces.views.front.poses));
const POSES = Object.freeze(Object.fromEntries(IDS.map(id => [id, Object.freeze({id})])));
const cache = new WeakMap();
const clamp = (x, a, b) => Math.max(a, Math.min(b, x));
const points = values => values.map(([x, y]) => ({x, y}));

function poseState(id) {
    if (!POSES[id]) throw Error('Unknown mouth pose ' + id);
    return Object.fromEntries(IDS.map(key => [key, key === id ? 1 : 0]));
}
function blend(a, b, fraction) {
    const t = clamp(fraction, 0, 1);
    return Object.fromEntries(IDS.map(id => [id, (a[id] || 0) * (1 - t) + (b[id] || 0) * t]));
}
function weights(state) {
    const p = typeof state === 'string' ? poseState(state) : state;
    const result = IDS.map(id => ({id, weight: p[id] || 0})).filter(p => p.weight > 1e-6);
    const total = result.reduce((sum, p) => sum + p.weight, 0);
    if (!Number.isFinite(total) || total <= 0) throw Error('Invalid mouth pose weights');
    return result.map(p => ({id: p.id, weight: p.weight / total}));
}
function dominant(state) { return weights(state).sort((a, b) => b.weight - a.weight)[0].id; }
function lowerTransform(angle, pid) {
    const reference = dental.views[angle].lower.registration;
    const target = traces.views[angle].poses[pid].lowerTransform;
    const theta = target.angle - reference.angle, cs = Math.cos(theta), sn = Math.sin(theta);
    return p => ({x: target.anchor[0] + (p.x - reference.anchor[0]) * cs - (p.y - reference.anchor[1]) * sn,
        y: target.anchor[1] + (p.x - reference.anchor[0]) * sn + (p.y - reference.anchor[1]) * cs});
}
function geometry(state, angle) {
    if (!ANGLES.includes(angle)) throw Error('Unknown mouth view ' + angle);
    const pid = dominant(state), pose = traces.views[angle].poses[pid];
    const lower = points(dental.views[angle].lower.contour).map(lowerTransform(angle, pid));
    return {id: pid, angle, anchor: {x: 0, y: 0},
        upperTeeth: [points(dental.views[angle].upper.contour)], lowerTeeth: [lower],
        opening: points(pose.opening), outer: points(pose.outer),
        lowerVisible: pose.lowerTransform.visible, sourceAnchor: pose.anchor.slice()};
}
function area(poly) {
    return poly.reduce((sum, p, i) => {
        const q = poly[(i + 1) % poly.length]; return sum + p.x * q.y - q.x * p.y;
    }, 0) / 2;
}
function headFrame(angle, bounds) {
    const [cx, cy, unit] = traces.views[angle].display;
    const fit = Math.min(bounds.width / 340, bounds.height / 254);
    const x = bounds.x + (bounds.width - 340 * fit) / 2;
    const y = bounds.y + (bounds.height - 254 * fit) / 2;
    return {x: x + cx * fit, y: y + cy * fit, scale: fit * unit};
}
function painter(pdg, port, frame) {
    const point = p => new pdg.Point(frame.x + p[0] * frame.scale, frame.y + p[1] * frame.scale);
    const styles = new Map();
    function attrs(color) {
        if (!styles.has(color)) styles.set(color, new pdg.Attributes().fillColor(color).lineStyle(pdg.lineStyle_None));
        return styles.get(color);
    }
    function polygon(values, color) {
        if (values.length < 3) return;
        const p = new pdg.Polygon(); values.forEach(v => p.addPoint(point(v)));
        port.drawPolygon(p, attrs(color));
    }
    function layers(values) { for (const p of values) polygon(p.points, p.color); }
    function line(values, color, width) {
        const style = new pdg.Attributes().lineColor(color).lineThickness(width * frame.scale);
        for (let i = 1; i < values.length; ++i) port.drawLine(point(values[i - 1]), point(values[i]), style);
    }
    return {polygon, layers, line};
}

function drawPose(pdg, port, pid, angle, bounds) {
    const view = traces.views[angle], pose = view.poses[pid], frame = headFrame(angle, bounds);
    const paint = painter(pdg, port, frame);
    port.clear('#000000');
    paint.polygon(pose.outer, '#8b3932');
    paint.layers(pose.layers);
    paint.layers(pose.lowerTeeth);
    paint.layers(pose.teeth);
}

function imageFor(pdg, pid, angle) {
    let images = cache.get(pdg);
    if (!images) { images = new Map(); cache.set(pdg, images); }
    // Cache vector rasterization at twice the design size. Use the same cells
    // after resizing so cache construction can never interrupt the audio clock.
    const w = 680, h = 508;
    const key = angle + '/' + pid;
    if (!images.has(key)) {
        const surface = pdg.gfx.createOffscreenPort(new pdg.Rect(w, h));
        try {
            if (pid === 'dental') paintDentalReference(pdg, surface, angle, {x: 0, y: 0, width: w, height: h});
            else drawPose(pdg, surface, pid, angle, {x: 0, y: 0, width: w, height: h});
            images.set(key, new pdg.Image(surface, true));
        } finally { pdg.gfx.closeGraphicsPort(surface); }
    }
    return images.get(key);
}

function draw(pdg, port, state, angle, bounds, guides = false) {
    if (!ANGLES.includes(angle)) throw Error('Unknown mouth view ' + angle);
    const rect = new pdg.Rect(bounds.x, bounds.y, bounds.x + bounds.width, bounds.y + bounds.height);
    let accumulated = 0;
    for (const pose of weights(state)) {
        accumulated += pose.weight;
        // Normalized opaque composites give a true weighted dissolve, without
        // darkening overlapping contours. Teeth share the fixed reference.
        const image = imageFor(pdg, pose.id, angle);
        image.setOpacity(pose.weight / accumulated);
        port.drawImage(image, rect, new pdg.Attributes());
        image.setOpacity(1);
    }
    if (guides) {
        const paint = painter(pdg, port, headFrame(angle, bounds));
        for (let x = -205; x <= 165; x += 12) paint.line([[x, 0], [x + 6, 0]], '#347a71', 1.2);
    }
    return geometry(state, angle);
}

function drawDentalReference(pdg, port, angle, bounds) {
    const image = imageFor(pdg, 'dental', angle);
    port.drawImage(image, new pdg.Rect(bounds.x, bounds.y, bounds.x + bounds.width, bounds.y + bounds.height), new pdg.Attributes());
}

function paintDentalReference(pdg, port, angle, bounds) {
    const fit = Math.min(bounds.width / 340, bounds.height / 254);
    const reference = dental.views[angle];
    const xs = reference.upper.contour.map(p => p[0]), center = (Math.min(...xs) + Math.max(...xs)) / 2;
    port.drawRect(new pdg.Rect(bounds.x, bounds.y, bounds.x + bounds.width, bounds.y + bounds.height),
        new pdg.Attributes().fillColor('#000000').lineStyle(pdg.lineStyle_None));
    const paint = painter(pdg, port, {x: bounds.x + bounds.width / 2 - center * fit * 1.15,
        y: bounds.y + 88 * fit, scale: fit * 1.15});
    paint.layers(reference.upper.layers);
    paint.layers(reference.lower.layers.map(p => ({color: p.color,
        points: p.points.map(([x, y]) => [x, y + 63])})));
    const attrs = new pdg.Attributes().textSize(12 * fit).fillColor('#acb6c6');
    port.drawText('UPPER ARCH', new pdg.Point(bounds.x + 14 * fit, bounds.y + 25 * fit), attrs);
    port.drawText('LOWER ARCH', new pdg.Point(bounds.x + 14 * fit, bounds.y + 136 * fit), attrs);
}

function prepare(pdg) {
    // Pay for vector preparation before the media clock starts. A new phoneme
    // must not stall playback while thousands of illustrated contours rasterize.
    for (const angle of ANGLES) {
        for (const id of IDS) imageFor(pdg, id, angle);
        imageFor(pdg, 'dental', angle);
    }
}

module.exports = {POSES, ANGLES, poseState, blend, geometry, area, headFrame, draw,
    drawDentalReference, prepare, dental, traces};
