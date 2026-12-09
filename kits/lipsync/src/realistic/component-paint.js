'use strict';

// Keep the original illustrated paint. Small quadrilateral sections bind its
// detail to the live component mesh; a phoneme changes the paint and geometry
// together, rather than replacing the illustration with three flat bands.
const reference = require('./mouth');
const drawn = require('../drawn/mouth');
const {normalizeOptions} = require('../mouth-options');
const caches = new WeakMap();
const owners = new WeakMap();
const sourceViews = new Map();
const polygon = (pdg, points) => new pdg.Polygon(points.map(p => new pdg.Point(...p)));
const quad = (pdg, points) => new pdg.Quad(...points.map(p => new pdg.Point(...p)));
const boundsOf = points => [Math.min(...points.map(p => p[0])), Math.min(...points.map(p => p[1])),
    Math.max(...points.map(p => p[0])), Math.max(...points.map(p => p[1]))];
function cacheFor(pdg, config) {
    // A runtime outlives individual characters. Weak configuration keys let a
    // character's images go with its settings, rather than retaining every
    // palette ever used for the lifetime of PDG.
    if (!caches.has(pdg)) caches.set(pdg, new WeakMap());
    const runtime = caches.get(pdg);
    const owner = owners.get(config) || config;
    if (!runtime.has(owner)) runtime.set(owner, new Map());
    return runtime.get(owner);
}
function register(options) {
    for (const name of ['upperLip', 'lowerLip', 'tongue', 'upperTeeth', 'lowerTeeth', 'mouthCavity'])
        owners.set(options[name], options);
}
function release(pdg, options) {
    const runtime = caches.get(pdg);
    if (runtime) {
        runtime.delete(options);
        for (const config of Object.values(options))
            if (config && typeof config === 'object') runtime.delete(config);
    }
}
function sourceView(angle) {
    if (!sourceViews.has(angle)) sourceViews.set(angle, require('../mouth-components').prepareGeometry(angle,
        normalizeOptions({style: 'realistic', tongue: {thProtrusionScale: 1}})));
    return sourceViews.get(angle);
}
function paintLayers(pdg, port, layers, frame) {
    const attrs = new Map();
    for (const layer of layers) {
        if (!attrs.has(layer.color)) attrs.set(layer.color, new pdg.Attributes().fillColor(layer.color).lineStyle(pdg.lineStyle_None));
        port.drawPolygon(polygon(pdg, layer.points.map(([x, y]) => [frame.x + x * frame.scale, frame.y + y * frame.scale])), attrs.get(layer.color));
    }
}
function paintKey(config) {
    return JSON.stringify([config.baseColor, config.shadowColor, config.highlightColor, config.shadowStrength, config.highlightStrength]);
}
function recolor(config, owner) {
    const original = (owner.endsWith('Teeth') ? [226, 215, 190] : owner === 'mouthCavity' ? [53, 21, 29]
        : owner === 'tongue' ? [225, 105, 115] : [244, 100, 96]).map(v => v / 255);
    const rgb = hex => [1, 3, 5].map(at => parseInt(hex.slice(at, at + 2), 16) / 255);
    const base = config.baseColor ? rgb(config.baseColor) : original;
    const luma = c => c[0] * .2126 + c[1] * .7152 + c[2] * .0722, middle = luma(original);
    return hex => {
        const source = rgb(hex), light = luma(source), high = light > middle;
        const strength = high ? owner === 'mouthCavity' ? 1 : config.highlightStrength : config.shadowStrength;
        const override = high ? config.highlightColor : config.shadowColor;
        const amount = Math.max(0, Math.min(1, high ? (light - middle) / (1 - middle) : (middle - light) / middle));
        const shade = override ? rgb(override) : null;
        const color = base.map((v, i) => shade ? v + (shade[i] - v) * amount * strength : v + (source[i] - original[i]) * strength);
        return '#' + color.map(v => Math.round(Math.max(0, Math.min(1, v)) * 255).toString(16).padStart(2, '0')).join('');
    };
}
function sourceImage(pdg, angle, id, owner, config) {
    const custom = config.baseColor || config.shadowColor || config.highlightColor || config.shadowStrength !== 1 ||
        owner !== 'mouthCavity' && config.highlightStrength !== 1;
    const cache = cacheFor(pdg, config), key = angle + '/' + id + '/paint/' +
        (owner === 'mouthCavity' || custom ? owner + '/' + paintKey(config) : 'surface');
    if (!cache.has(key)) {
        const port = pdg.gfx.createOffscreenPort(new pdg.Rect(680, 508));
        try {
            const frame = reference.headFrame(angle, {x: 0, y: 0, width: 680, height: 508});
            port.clear('#000000');
            const pose = reference.traces.views[angle].poses[id], color = custom ? recolor(config, owner) : value => value;
            paintLayers(pdg, port, pose.layers.map(layer => ({...layer, color: color(layer.color)})), frame);
            // Teeth are separate rigid arches. The tongue has its own paint
            // pass as well, so hiding either part leaves a real oral cavity.
            const tongue = drawn.data.views[angle].poses[id].layers.find(layer => layer.id === 'tongue.base');
            if (owner === 'mouthCavity') {
                const dental = reference.dental.views[angle], from = dental.lower.registration, to = pose.lowerTransform;
                const cs = Math.cos(to.angle - from.angle), sn = Math.sin(to.angle - from.angle);
                const lower = dental.lower.contour.map(([x, y]) => [to.anchor[0] + (x - from.anchor[0]) * cs - (y - from.anchor[1]) * sn,
                    to.anchor[1] + (x - from.anchor[0]) * sn + (y - from.anchor[1]) * cs]);
                // Some source lower-enamel pixels remain in the coarse oral
                // underpaint. Clear both canonical arches before texturing it.
                paintLayers(pdg, port, [dental.upper.contour, lower].map(points => ({points, color: color('#30121e')})), frame);
            }
            if (owner === 'mouthCavity' && tongue.visible) {
                const [left, top, right, bottom] = boundsOf(tongue.points), cx = (left + right) / 2, cy = (top + bottom) / 2;
                paintLayers(pdg, port, [{points: tongue.points.map(([x, y]) => [cx + (x - cx) * 1.15, cy + (y - cy) * 1.15]), color: color('#30121e')}], frame);
            }
            cache.set(key, new pdg.Image(port, true));
        } finally { pdg.gfx.closeGraphicsPort(port); }
    }
    return cache.get(key);
}
function stripsFor(pdg, angle, id, prefix, config) {
    const owner = prefix.split('.')[0], cache = cacheFor(pdg, config), key = angle + '/' + id + '/' + prefix + '/' + paintKey(config);
    if (!cache.has(key)) {
        const view = sourceView(angle);
        let sourceId = id === 'rest' ? 'P01' : id;
        if (owner === 'tongue' && !drawn.data.views[angle].poses[sourceId].layers.find(layer => layer.id === 'tongue.base').visible)
            sourceId = 'P09';
        const points = view.poses[sourceId].shapes[prefix + '.base'].points;
        const count = points.length / 2;
        const image = sourceImage(pdg, angle, sourceId, owner, config);
        const strips = Array.from({length: count - 1}, (_, i) => {
            const section = [points[i], points[i + 1], points[2 * count - 2 - i], points[2 * count - 1 - i]].map(p => p.map(v => v * 2));
            const [left, top, right, bottom] = boundsOf(section);
            return right - left > 1e-5 && bottom - top > 1e-5 ? image.getSubsection(quad(pdg, section)) : null;
        });
        cache.set(key, strips);
    }
    return cache.get(key);
}

function dentalImage(pdg, angle, row, config) {
    const cache = cacheFor(pdg, config), key = angle + '/dental/' + row + '/' + paintKey(config);
    if (!cache.has(key)) {
        const port = pdg.gfx.createOffscreenPort(new pdg.Rect(680, 508));
        try {
            port.clear('#000000');
            const color = recolor(config, row + 'Teeth');
            paintLayers(pdg, port, reference.dental.views[angle][row].layers.map(layer => ({...layer, color: color(layer.color)})),
                reference.headFrame(angle, {x: 0, y: 0, width: 680, height: 508}));
            cache.set(key, new pdg.Image(port, true));
        } finally { pdg.gfx.closeGraphicsPort(port); }
    }
    return cache.get(key);
}
function toothTexture(pdg, angle, row, sourcePoints, config) {
    const frame = reference.headFrame(angle, {x: 0, y: 0, width: 680, height: 508});
    const bounds = boundsOf(sourcePoints.map(([x, y]) => [frame.x + x * frame.scale, frame.y + y * frame.scale]));
    const cache = cacheFor(pdg, config), key = angle + '/' + row + '/tooth/' + JSON.stringify(bounds) + '/' + paintKey(config);
    if (!cache.has(key)) {
        // Polygon textures need their own pixel extent; a view into the full
        // dental image would fit that entire image into each individual tooth.
        const width = Math.max(1, Math.ceil(bounds[2] - bounds[0])), height = Math.max(1, Math.ceil(bounds[3] - bounds[1]));
        const image = dentalImage(pdg, angle, row, config), port = pdg.gfx.createOffscreenPort(new pdg.Rect(width, height));
        try {
            port.drawImage(image, new pdg.Rect(width, height), new pdg.Attributes().subsection(new pdg.Rect(...bounds)));
            cache.set(key, new pdg.Image(port, true));
        } finally { pdg.gfx.closeGraphicsPort(port); }
    }
    return cache.get(key);
}

function createPaint(pdg, scene, mouth, angle, rig) {
    const options = mouth.options, ids = Object.keys(mouth.POSES), weights = new Map(), dummy = pdg.createDrawing();
    for (const id of ids) {
        const controller = dummy.addRect(new pdg.Rect(1, 1), new pdg.Attributes().fillOpacity(id === 'P01' ? 1 : 0)).animator;
        if (scene) scene.addAnimated(controller);
        weights.set(id, controller);
    }
    // Construct the sections before playback. They reference the cached full
    // illustrations and do not duplicate their pixel buffers.
    for (const prefix of ['upperLip', 'lowerLip', 'tongue', 'tongue.front', 'tongue.tip', 'mouthCavity'])
        if (options[prefix.split('.')[0]].asset === 'realistic')
            for (const id of ids) stripsFor(pdg, angle, id, prefix, options[prefix.split('.')[0]]);
    function setPose(id, seconds) {
        const target = id === 'rest' ? 'P01' : id;
        for (const [pose, controller] of weights) controller.changeFillOpacity(pose === target ? 1 : 0, seconds, pdg.easeInOutQuad);
    }
    function surface(port, prefix, transformed) {
        const owner = prefix.split('.')[0], config = options[owner];
        if (config.asset !== 'realistic' || !config.visible) return;
        const base = rig.controllers.get(prefix + '.base'), opacity = base.getFillOpacity();
        if (opacity < 1e-6) return;
        const poly = base.getPolygon(), count = poly.getPointCount() / 2, steps = count - 1;
        const point = index => { const p = poly.getPoint(index); return [p.x, p.y]; };
        let accumulated = 0;
        for (const [id, controller] of weights) {
            const weight = controller.getFillOpacity();
            if (weight < 1e-6) continue;
            accumulated += weight;
            const images = stripsFor(pdg, angle, id, prefix, config);
            for (let i = 0; i < steps; ++i) {
                if (!images[i]) continue;
                const points = [point(i), point(i + 1), point(2 * count - 2 - i), point(2 * count - 1 - i)];
                port.drawImage(images[i], quad(pdg, points), transformed(opacity * weight / accumulated));
            }
        }
    }
    function dispose() {
        if (scene && !scene.isDisposed()) for (const controller of weights.values()) scene.removeAnimated(controller);
        weights.clear();
        while (!dummy.empty()) dummy.getElement(0).remove();
    }
    return {setPose, surface, weightsDrawing: dummy, dispose};
}

module.exports = {createPaint, toothTexture, register, release};
