'use strict';

// Inked anime forms: narrow lip rims, broad enamel bands and two-tone tongues.
// Native PDG retains these few polygons, with no textures or gradients.
// The optional rig uses the shared media clock and native element animators.
const data = require('./mouth-shapes.json');
const ANGLES = Object.freeze(Object.keys(data.views));
const POSES = Object.freeze(Object.fromEntries(Object.keys(data.views.front.poses).map(id => [id, Object.freeze({id})])));
const cache = new WeakMap();
const points = values => values.map(([x, y]) => ({x, y}));
function poseState(id) {
    if (!POSES[id]) throw Error('Unknown mouth pose ' + id);
    return {id};
}
function poseId(state) {
    const id = typeof state === 'string' ? state : state.id;
    if (!POSES[id]) throw Error('Unknown mouth pose ' + id);
    return id;
}
function viewFor(angle) {
    if (!ANGLES.includes(angle)) throw Error('Unknown mouth view ' + angle);
    return data.views[angle];
}
function headFrame(angle, bounds) {
    const [cx, cy, unit] = viewFor(angle).display;
    const fit = Math.min(bounds.width / 340, bounds.height / 254);
    return {x: bounds.x + (bounds.width - 340 * fit) / 2 + cx * fit,
        y: bounds.y + (bounds.height - 254 * fit) / 2 + cy * fit, scale: fit * unit};
}
function geometry(state, angle) {
    const id = poseId(state), view = viewFor(angle), pose = view.poses[id];
    const from = view.lowerRegistration, to = pose.lowerTransform;
    const theta = to.angle - from.angle, cs = Math.cos(theta), sn = Math.sin(theta);
    const lower = view.lowerTeeth.map(([x, y]) => ({
        x: to.anchor[0] + (x - from.anchor[0]) * cs - (y - from.anchor[1]) * sn,
        y: to.anchor[1] + (x - from.anchor[0]) * sn + (y - from.anchor[1]) * cs}));
    return {id, angle, anchor: {x: 0, y: 0}, upperTeeth: [points(view.upperTeeth)], lowerTeeth: [lower],
        outer: points(pose.outer), opening: points(pose.opening), sourceAnchor: pose.anchor.slice(),
        layers: pose.layers, lowerVisible: pose.lowerTransform.visible};
}

function createDrawing(pdg, id, angle) {
    const view = viewFor(angle), frame = headFrame(angle, {x: 0, y: 0, width: 340, height: 254});
    const drawing = pdg.createDrawing(), elements = new Map();
    // The background fixes drawing bounds, so fitting never shifts the jaw.
    drawing.addRect(new pdg.Rect(340, 254), new pdg.Attributes().fillColor('black').lineStyle(pdg.lineStyle_None));
    function add(layer, shift = 0) {
        const polygon = new pdg.Polygon(layer.points.map(([x, y]) =>
            new pdg.Point(frame.x + x * frame.scale, frame.y + (y + shift) * frame.scale)));
        const attrs = new pdg.Attributes().fillColor(data.palette[layer.material][layer.tone])
            .fillOpacity(layer.visible ? 1 : 0).lineStyle(pdg.lineStyle_None);
        if (layer.outline) attrs.lineStyle(pdg.lineStyle_Solid).lineColor('#17131e')
            .lineThickness(1.15).lineOpacity(layer.visible ? 1 : 0);
        elements.set(layer.id, drawing.addPolygon(polygon, attrs));
    }
    if (id === 'dental') {
        for (const layer of view.dental.upper) add(layer);
        for (const layer of view.dental.lower) add(layer, 70);
    } else {
        for (const layer of view.poses[poseId(id)].layers) add(layer);
    }
    // Stable semantic handles expose editable PDG elements.
    return {drawing, elements};
}
function retained(pdg, id, angle) {
    let drawings = cache.get(pdg);
    if (!drawings) { drawings = new Map(); cache.set(pdg, drawings); }
    const key = angle + '/' + id;
    if (!drawings.has(key)) drawings.set(key, createDrawing(pdg, id, angle));
    return drawings.get(key);
}
function draw(pdg, port, state, angle, bounds, guides = false) {
    const id = poseId(state);
    port.drawDrawing(retained(pdg, id, angle).drawing,
        new pdg.Rect(bounds.x, bounds.y, bounds.x + bounds.width, bounds.y + bounds.height), new pdg.Attributes());
    if (guides) {
        const frame = headFrame(angle, bounds), attrs = new pdg.Attributes().lineColor('#347a71').lineThickness(1.2);
        for (let x = -205; x <= 165; x += 12) port.drawLine(new pdg.Point(frame.x + x * frame.scale, frame.y),
            new pdg.Point(frame.x + (x + 6) * frame.scale, frame.y), attrs);
    }
    return geometry(id, angle);
}
function drawDentalReference(pdg, port, angle, bounds) {
    port.drawDrawing(retained(pdg, 'dental', angle).drawing,
        new pdg.Rect(bounds.x, bounds.y, bounds.x + bounds.width, bounds.y + bounds.height), new pdg.Attributes());
}
function prepare(pdg) {
    for (const angle of ANGLES) {
        for (const id of Object.keys(POSES)) retained(pdg, id, angle);
        retained(pdg, 'dental', angle);
    }
}
function createRig(pdg, scene, angle) { return require('./rig').createRig(pdg, scene, angle); }
module.exports = {POSES, ANGLES, poseState, geometry, headFrame, createDrawing, createRig, draw, drawDentalReference, prepare, data};
