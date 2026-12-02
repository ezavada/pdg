'use strict';

const {normalizeOptions, COMPONENTS, TOOTH_IDS} = require('./mouth-options');
const {ANGLES, POSES, prepareGeometry: prepare} = require('./mouth-components');
const {createRig: buildRig} = require('./mouth-rig');
const reference = require('./drawn/mouth');

function createMouth(input) {
    const options = normalizeOptions(input), views = new Map(), cache = new Map(), rigs = new Set(), runtimes = new Set();
    require('./realistic/component-paint').register(options);
    let disposed = false;
    function requireLive() { if (disposed) throw Error('Mouth has been disposed'); }
    function prepareGeometry(angle) {
        requireLive();
        if (!ANGLES.includes(angle)) throw Error('Unknown mouth view ' + angle);
        if (!views.has(angle)) views.set(angle, prepare(angle, options));
        return views.get(angle);
    }
    function poseState(id, resting = false) {
        if (!POSES[id] && id !== 'rest') throw Error('Unknown mouth pose ' + id);
        return {[resting && id === 'P01' ? 'rest' : id]: 1};
    }
    function weights(state) {
        if (typeof state === 'string') state = poseState(state);
        if (!state || typeof state !== 'object') throw Error('Invalid mouth pose weights');
        const values = Object.entries(state).filter(([, value]) => value > 1e-8);
        if (Object.entries(state).some(([id, value]) => (!POSES[id] && id !== 'rest') || !Number.isFinite(value) || value < 0))
            throw Error('Invalid mouth pose weights');
        const total = values.reduce((sum, [, value]) => sum + value, 0);
        if (!Number.isFinite(total) || total <= 0) throw Error('Invalid mouth pose weights');
        return values.map(([id, value]) => [id, value / total]);
    }
    function blend(a, b, fraction) {
        if (!Number.isFinite(fraction)) throw Error('Blend fraction must be finite');
        const t = Math.max(0, Math.min(1, fraction));
        return Object.fromEntries([...new Set([...Object.keys(a), ...Object.keys(b)])]
            .map(id => [id, (a[id] || 0) * (1 - t) + (b[id] || 0) * t]));
    }
    function createRig(pdg, scene, angle) {
        requireLive();
        runtimes.add(pdg);
        const rig = buildRig(pdg, scene, mouth, angle), dispose = rig.dispose;
        rigs.add(rig);
        rig.dispose = () => { dispose(); rigs.delete(rig); };
        return rig;
    }
    function retained(pdg, angle) {
        requireLive();
        let instance = cache.get(pdg);
        if (!instance) { instance = {rigs: new Map(), images: new Map()}; cache.set(pdg, instance); }
        if (!instance.rigs.has(angle)) instance.rigs.set(angle, createRig(pdg, null, angle));
        return instance;
    }
    function imageFor(pdg, angle, id, width, height) {
        const instance = retained(pdg, angle), key = angle + '/' + id;
        if (!instance.images.has(key)) {
            const rig = instance.rigs.get(angle); rig.setPose(id);
            instance.images.set(key, rig.snapshot(width, height));
        }
        return instance.images.get(key);
    }
    function draw(pdg, port, state, angle, bounds, guides = false) {
        const values = weights(state), instance = retained(pdg, angle), rig = instance.rigs.get(angle);
        if (values.length === 1) { rig.setPose(values[0][0]); rig.draw(port, bounds, guides); }
        else {
            const fit = Math.min(bounds.width / 340, bounds.height / 254);
            if (!(fit > 0)) return;
            const width = Math.max(1, Math.ceil(340 * fit)), height = Math.max(1, Math.ceil(254 * fit));
            if (!instance.blendPort || instance.width !== width || instance.height !== height) {
                if (instance.blendPort) pdg.gfx.closeGraphicsPort(instance.blendPort);
                instance.images.clear();
                instance.width = width; instance.height = height;
                instance.blendPort = pdg.gfx.createOffscreenPort(new pdg.Rect(width, height));
                instance.blendImage = new pdg.Image(instance.blendPort, false).setEdgeClamping(false);
            }
            instance.blendPort.clear();
            for (const [id, weight] of values)
                instance.blendPort.drawRect(new pdg.Rect(width, height),
                    new pdg.Attributes().texture(imageFor(pdg, angle, id, width, height)).fillOpacity(weight).blendMode(pdg.blendMode_Additive));
            const x = bounds.x + (bounds.width - 340 * fit) / 2, y = bounds.y + (bounds.height - 254 * fit) / 2;
            port.drawImage(instance.blendImage, new pdg.Rect(x, y, x + 340 * fit, y + 254 * fit), new pdg.Attributes());
            rig.setPose(values.slice().sort((a, b) => b[1] - a[1])[0][0]);
            rig.drawGuides(port, bounds, guides);
        }
    }
    function geometry(state, angle) {
        const id = weights(state).sort((a, b) => b[1] - a[1])[0][0];
        const view = prepareGeometry(angle), pose = view.poses[id], frame = view.frame;
        const local = points => points.map(([x, y]) => ({x: (x - frame.x) / frame.scale, y: (y - frame.y) / frame.scale}));
        const ref = view.lowerRegistration, cs = Math.cos(pose.jaw.angle - ref.angle), sn = Math.sin(pose.jaw.angle - ref.angle);
        const lower = view.lowerTeeth.filter(t => t.visible).map(tooth => tooth.points.map(([x, y]) => ({
            x: pose.jaw.anchor[0] + (x - ref.anchor[0]) * cs - (y - ref.anchor[1]) * sn,
            y: pose.jaw.anchor[1] + (x - ref.anchor[0]) * sn + (y - ref.anchor[1]) * cs})));
        return {id, angle, upperTeeth: view.upperTeeth.filter(t => t.visible).map(t => t.points.map(([x, y]) => ({x, y}))),
            lowerTeeth: lower, opening: local(pose.opening), outer: local(pose.outer), components: pose.surfaces,
            layers: pose.shapes, lowerVisible: pose.jaw.visible, anchor: {x: 0, y: 0}};
    }
    function drawDentalReference(pdg, port, angle, bounds) {
        const view = prepareGeometry(angle), frame = reference.headFrame(angle, bounds);
        port.drawRect(new pdg.Rect(bounds.x, bounds.y, bounds.x + bounds.width, bounds.y + bounds.height),
            new pdg.Attributes().fillColor('black').lineStyle(pdg.lineStyle_None));
        for (const [row, shift] of [[view.upperTeeth, 20], [view.lowerTeeth, 90]]) for (const tooth of row) {
            if (!tooth.visible) continue;
            for (const [points, color, opacity] of [[tooth.points, tooth.colors.base, 1],
                [tooth.shadow, tooth.colors.shadow, tooth.shadowStrength], [tooth.highlight, tooth.colors.highlight, tooth.highlightStrength]]) {
                if (points.length < 3) continue;
                const poly = points.map(([x, y]) => new pdg.Point(frame.x + x * frame.scale, frame.y + (y + shift) * frame.scale));
                port.drawPolygon(new pdg.Polygon(poly), new pdg.Attributes().fillColor(color).fillOpacity(opacity).lineStyle(pdg.lineStyle_None));
            }
        }
    }
    function warm(pdg) {
        for (const angle of ANGLES) retained(pdg, angle);
    }
    function dispose() {
        if (disposed) return;
        disposed = true;
        for (const rig of [...rigs]) rig.dispose();
        for (const [pdg, instance] of cache) {
            if (instance.blendPort) pdg.gfx.closeGraphicsPort(instance.blendPort);
            instance.images.clear(); instance.rigs.clear();
        }
        for (const pdg of runtimes) require('./realistic/component-paint').release(pdg, options);
        cache.clear(); views.clear(); runtimes.clear();
    }
    const mouth = {options, dispose, get disposed() { return disposed; }, componentBased: true, COMPONENTS, TOOTH_IDS, ANGLES, POSES, prepareGeometry,
        headFrame: reference.headFrame, poseState, blend, createRig, draw, geometry, drawDentalReference, prepare: warm};
    return Object.freeze(mouth);
}

module.exports = {createMouth, COMPONENTS, TOOTH_IDS};
