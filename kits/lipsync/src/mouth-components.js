'use strict';

// The registered artwork supplies a separate profile and paint layout for each
// pose. Column correspondence keeps those regions attached to their own part.
const drawn = require('./drawn/mouth');
const anime = require('./anime/mouth');
const {TOOTH_NAMES, normalizeOptions} = require('./mouth-options');
const {withHoles} = require('./mouth-rig');
const STEPS = 32;
const ANGLES = Object.freeze(['front', '45deg', 'side']);
const POSES = drawn.POSES;
const DEFAULTS = normalizeOptions();
const lerp = (a, b, t) => a + (b - a) * t;
const clamp = (x, a, b) => Math.max(a, Math.min(b, x));
const mix = (a, b, t) => [lerp(a[0], b[0], t), lerp(a[1], b[1], t)];
const range = points => [Math.min(...points.map(p => p[0])), Math.max(...points.map(p => p[0]))];
const samples = fn => Array.from({length: STEPS + 1}, (_, i) => fn(i / STEPS));
const polygon = surface => surface.a.concat(surface.b.slice().reverse());

function envelope(points, x) {
    const ys = [];
    points.forEach((p, i) => {
        const q = points[(i + 1) % points.length];
        if (Math.abs(p[0] - x) < 1e-7) ys.push(p[1]);
        if ((p[0] < x && q[0] > x) || (q[0] < x && p[0] > x))
            ys.push(lerp(p[1], q[1], (x - p[0]) / (q[0] - p[0])));
    });
    if (!ys.length) throw Error('Mouth contour has no vertical intersection');
    return [Math.min(...ys), Math.max(...ys)];
}
function intersects(points, x) {
    const [left, right] = range(points);
    return x >= left && x <= right;
}
function contourSurface(points) {
    const [left, right] = range(points);
    const a = [], b = [];
    samples(u => {
        const x = lerp(left, right, u), [top, bottom] = envelope(points, x);
        a.push([x, top]); b.push([x, bottom]);
    });
    return {a, b};
}
function convexHull(points) {
    const sorted = points.map(p => p.slice()).sort((a, b) => a[0] - b[0] || a[1] - b[1]);
    const cross = (a, b, c) => (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
    const half = values => {
        const result = [];
        for (const p of values) {
            while (result.length >= 2 && cross(result[result.length - 2], result[result.length - 1], p) <= 0) result.pop();
            result.push(p);
        }
        return result.slice(0, -1);
    };
    return half(sorted).concat(half(sorted.slice().reverse()));
}
function mapSurface(surface, uv) {
    const at = clamp(uv[0], 0, 1) * STEPS, index = Math.min(STEPS - 1, Math.floor(at));
    return mix(mix(surface.a[index], surface.a[index + 1], at - index),
        mix(surface.b[index], surface.b[index + 1], at - index), uv[1]);
}
function patch(u0, u1, v0, v1) {
    // Include every intervening surface column. These fixed bilinear bindings
    // keep shading attached under arbitrary linear blends and interruptions.
    const us = [u0, ...samples(u => u).filter(u => u > u0 && u < u1), u1];
    return us.map(u => [u, v0]).concat(us.slice().reverse().map(u => [u, v1]));
}
const PALETTES = {
    drawn: {lip: ['#b74355', '#ed737d', '#ffb1a7'], oral: ['#30121e', '#632b3a', '#8d3f4b'],
        tongue: ['#ad4257', '#e67c89', '#ffacaa'], tooth: ['#a98b87', '#ded2bc', '#fff5dd']},
    anime: {lip: ['#754358', '#c48b9a', '#e8bcc4'], oral: ['#211725', '#472b42', '#714556'],
        tongue: ['#b95873', '#ef91a1', '#ffbdc4'], tooth: ['#9898b1', '#fff6ec', '#ffffff']},
    cartoon: {lip: ['#8d3048', '#df5675', '#ffb5b0'], oral: ['#180e20', '#361525', '#713647'],
        tongue: ['#a83358', '#ef819c', '#ffb9c7'], tooth: ['#b7a7b8', '#fff3e2', '#ffffff']},
    realistic: {lip: ['#6f292b', '#b95658', '#e79b8c'], oral: ['#160b11', '#35151d', '#632e35'],
        tongue: ['#7f303e', '#c66a73', '#ed979a'], tooth: ['#9c8172', '#e2d7be', '#fff3dc']}
};
function appearance(config, material) {
    const colors = PALETTES[config.asset][material];
    return {base: config.baseColor || colors[1], shadow: config.shadowColor || colors[0],
        highlight: config.highlightColor || colors[2], outline: config.outlineColor || '#17131e'};
}
function addSurface(shapes, owner, surface, config, material, visible = true, suffix = '', domain = [0, 1, 0, 1]) {
    const prefix = owner + (suffix ? '.' + suffix : ''), colors = appearance(config, material);
    const add = (feature, uv, strength = 1) => {
        shapes[prefix + '.' + feature] = {owner, surface: owner, feature: (suffix ? suffix + '.' : '') + feature,
            points: uv.map(p => mapSurface(surface, p)), uv, color: colors[feature],
            opacity: config.visible && visible ? strength : 0, outlineWidth: feature === 'base' ? config.outlineWidth : 0,
            outlineColor: colors.outline};
    };
    const [u0, u1, v0, v1] = domain;
    add('base', patch(u0, u1, v0, v1));
    const shade0 = owner === 'lowerLip' ? .72 : 0, shade1 = owner === 'lowerLip' ? 1 : .3;
    const shadeVisible = Math.max(v0, shade0) < Math.min(v1, shade1);
    add('shadow', patch(u0, u1, shadeVisible ? Math.max(v0, shade0) : shade0,
        shadeVisible ? Math.min(v1, shade1) : shade1), shadeVisible ? config.shadowStrength : 0);
    const highlight = patch(.25, .72, .5, .68).map(([u, v]) =>
        [u, .59 + (v - .59) * Math.sin(Math.PI * (u - .25) / .47)]);
    add('highlight', highlight, u0 <= .25 && u1 >= .72 && v0 <= .5 && v1 >= .68 ? config.highlightStrength : 0);
}

function aperture(view, id, options, resting = false) {
    const source = view.poses[id], outer = source.layers[0].points;
    const rest = view.poses.P01.layers[0].points;
    const restWidth = range(rest)[1] - range(rest)[0] - 10;
    let opening;
    if (source.opening.length) opening = contourSurface(source.opening);
    else {
        const [left, right] = range(outer);
        opening = {a: samples(u => [lerp(left + 5, right - 5, u), 0]),
            b: samples(u => [lerp(left + 5, right - 5, u), resting ? options.restingGap * Math.sin(Math.PI * u) : 0])};
    }
    const [left, right] = [opening.a[0][0], opening.a[STEPS][0]], width = right - left;
    const gain = width < restWidth ? options.articulation.lipRoundScale : options.articulation.lipSpreadScale;
    const scale = Math.max(restWidth * .08, restWidth + (width - restWidth) * gain) / width;
    const center = (left + right) / 2;
    const transform = (p, i, bottom) => {
        const u = i / STEPS;
        const y = bottom ? opening.a[i][1] + (p[1] - opening.a[i][1]) * (resting ? 1 : options.articulation.jawOpenScale) : p[1];
        const expression = -options.cornerLift * Math.pow(2 * u - 1, 2) + options.cornerAsymmetry * (2 * u - 1);
        return [center + (p[0] - center) * scale, y + expression];
    };
    return {a: opening.a.map((p, i) => transform(p, i, false)), b: opening.b.map((p, i) => transform(p, i, true))};
}

const authoredProfiles = new Map();
function authoredLipProfile(asset, angle, upper, id) {
    const key = asset + '/' + angle + '/' + upper + '/' + id;
    if (authoredProfiles.has(key)) return authoredProfiles.get(key);
    const view = (asset === 'anime' ? anime : drawn).data.views[angle], pose = view.poses[id];
    const outer = contourSurface(pose.layers[0].points), side = upper ? 'a' : 'b';
    const seam = pose.layers.find(layer => layer.id === 'lips.seam');
    const inner = outer[side].map(([x], i) => {
        let y;
        if (pose.opening.length && intersects(pose.opening, x)) y = envelope(pose.opening, x)[upper ? 0 : 1];
        else if (!pose.opening.length && seam && seam.visible && intersects(seam.points, x)) {
            const ys = envelope(seam.points, x); y = (ys[0] + ys[1]) / 2;
        } else if (pose.opening.length) {
            const [left, right] = range(pose.opening), edge = x < left ? left : right;
            const corner = x < left ? outer.a[0] : outer.a[STEPS], ys = envelope(pose.opening, edge);
            y = lerp(corner[1], (ys[0] + ys[1]) / 2, (x - corner[0]) / (edge - corner[0] || 1));
        } else y = lerp(outer.a[0][1], outer.a[STEPS][1], i / STEPS);
        return [x, clamp(y, outer.a[i][1], outer.b[i][1])];
    });
    const result = {a: inner, b: outer[side]};
    authoredProfiles.set(key, result); return result;
}
function authoredLipSurface(opening, options, angle, upper, id) {
    const config = upper ? options.upperLip : options.lowerLip;
    const source = authoredLipProfile(config.asset, angle, upper, id);
    const reference = aperture(drawn.data.views[angle], id, DEFAULTS);
    const left = reference.a[0][0], right = reference.a[STEPS][0];
    const targetLeft = opening.a[0][0], targetRight = opening.a[STEPS][0];
    const horizontalScale = (targetRight - targetLeft) / (right - left);
    const inner = source.a.map(([x, y]) => {
        const u = clamp((x - left) / (right - left), 0, 1);
        const before = mapSurface(reference, [u, upper ? 0 : 1]), after = mapSurface(opening, [u, upper ? 0 : 1]);
        return [targetLeft + (x - left) * horizontalScale, y + after[1] - before[1]];
    });
    const outer = inner.map((p, i) => {
        const u = i / STEPS, center = Math.sin(Math.PI * u), sign = upper ? -1 : 1;
        let thickness = Math.max(0, sign * (source.b[i][1] - source.a[i][1])) * config.fullness;
        if (!upper) thickness *= 1 + (config.centerRoundness - 1) * center * center;
        else {
            const bow = Math.exp(-Math.pow((u - .5) / (.075 * config.cupidBowWidth), 2));
            const originalBow = Math.exp(-Math.pow((u - .5) / .075, 2));
            thickness = Math.max(0, thickness + 5 * originalBow - 5 * config.cupidBowDepth * bow);
        }
        const authoredProjection = {P06: 17, P10: 26, P11: 16, P12: 13}[id] || 0;
        const projection = config.projection + (options.articulation.lipProtrusionScale - 1) * authoredProjection;
        const depthX = angle === 'front' ? 0 : angle === '45deg' ? .55 : 1;
        return [p[0] + projection * depthX * center, p[1] + sign * thickness];
    });
    return {a: inner, b: outer};
}

const profiles = new Map();
function lipProfile(asset, angle, upper) {
    const key = asset + '/' + angle + '/' + upper;
    if (profiles.has(key)) return profiles.get(key);
    const view = (asset === 'anime' ? anime : drawn).data.views[angle], pose = view.poses.P07;
    const outer = contourSurface(pose.layers[0].points), inner = contourSurface(pose.opening);
    const profile = samples(u => {
        const i = Math.round(u * STEPS), sign = upper ? -1 : 1, side = upper ? 'a' : 'b';
        const thickness = Math.max(0, sign * (outer[side][i][1] - inner[side][i][1]));
        // Both lips join at the same commissures, including the profile view.
        return thickness * Math.pow(Math.sin(Math.PI * u), .35);
    });
    profiles.set(key, profile); return profile;
}
function lipSurface(opening, options, angle, upper, id) {
    const config = upper ? options.upperLip : options.lowerLip, side = upper ? 'a' : 'b';
    if (['drawn', 'realistic'].includes(config.asset)) return authoredLipSurface(opening, options, angle, upper, id);
    const profile = lipProfile(config.asset, angle, upper);
    const inner = opening[side].map(p => p.slice());
    const outer = inner.map((p, i) => {
        const u = i / STEPS, center = Math.sin(Math.PI * u);
        let thickness = profile[i] * config.fullness;
        if (!upper) thickness *= 1 + (config.centerRoundness - 1) * center * center;
        else {
            const bow = Math.exp(-Math.pow((u - .5) / (.075 * config.cupidBowWidth), 2));
            const originalBow = Math.exp(-Math.pow((u - .5) / .075, 2));
            thickness = Math.max(0, thickness + 5 * originalBow - 5 * config.cupidBowDepth * bow);
        }
        const authoredProjection = {P06: 17, P10: 26, P11: 16, P12: 13}[id] || 0;
        const projection = config.projection + (options.articulation.lipProtrusionScale - 1) * authoredProjection;
        const depthX = angle === 'front' ? 0 : angle === '45deg' ? .55 : 1;
        return [p[0] + projection * depthX * center, p[1] + (upper ? -1 : 1) * thickness];
    });
    return {a: inner, b: outer};
}

// Sample the authored shading in the same columns as its owning surface.
// Every vertex keeps its column through a morph. Its height may change with
// the pose, but remains between that column's inner and outer boundaries.
function referencePaint(shapes, owner, surface, config, angle, id, sourceSurface = surface, suffix = '', domain = [0, 1, 0, 1]) {
    if (config.asset !== 'drawn') return;
    const layers = drawn.data.views[angle].poses[id].layers;
    const stem = owner === 'upperLip' ? 'upper-lip' : owner === 'lowerLip' ? 'lower-lip' : owner === 'mouthCavity' ? 'oral' : 'tongue';
    for (const [feature, role] of [['shadow', 'shadow'], ['highlight', 'light']]) {
        const layer = layers.find(layer => layer.id === stem + '.' + role);
        const shape = shapes[owner + (suffix ? '.' + suffix : '') + '.' + feature];
        if (!layer || !shape) continue;
        const base = shapes[owner + (suffix ? '.' + suffix : '') + '.base'];
        const us = base.uv.slice(0, base.uv.length / 2).map(p => p[0]);
        const limits = us.map(u => {
            const a = mapSurface(sourceSurface, [u, 0]), b = mapSurface(sourceSurface, [u, 1]);
            if (!layer.visible || !intersects(layer.points, a[0]) || Math.abs(b[1] - a[1]) < 1e-7) return [domain[2], domain[2]];
            const ys = envelope(layer.points, a[0]).map(y => clamp((y - a[1]) / (b[1] - a[1]), domain[2], domain[3]));
            return [Math.min(...ys), Math.max(...ys)];
        });
        shape.uv = limits.map((v, i) => [us[i], v[0]])
            .concat(limits.map((v, i) => [us[i], v[1]]).reverse());
        shape.points = shape.uv.map(uv => mapSurface(surface, uv));
        shape.opacity = layer.visible ? shape.opacity : 0;
        shape.reference = layer.id;
    }
}

function clipX(points, edge, keepRight) {
    const output = [];
    points.forEach((p, i) => {
        const q = points[(i + 1) % points.length], a = keepRight ? p[0] >= edge : p[0] <= edge;
        const b = keepRight ? q[0] >= edge : q[0] <= edge;
        if (a) output.push(p.slice());
        if (a !== b) output.push([edge, lerp(p[1], q[1], (edge - p[0]) / (q[0] - p[0]))]);
    });
    return output;
}
function dentalGeometry(view, angle, row, options) {
    const config = options[row === 'upper' ? 'upperTeeth' : 'lowerTeeth'];
    const source = view[row + 'Teeth'], [left, right] = range(source), width = right - left;
    const center = (left + right) / 2;
    const split = angle === 'front' ? .5 : angle === '45deg' ? .8 : 1;
    const weights = [1, .85, .75, .58, .45, .34, .24, .16], total = weights.reduce((a, b) => a + b, 0);
    const teeth = [];
    for (const side of ['right', 'left']) {
        // Anatomical sides. In profile the far (left) arch is occluded, but its
        // IDs remain present so configuration never changes meaning by view.
        let cursor = split;
        TOOTH_NAMES.forEach((name, index) => {
            const end = cursor + (side === 'right' ? -split : 1 - split) * weights[index] / total;
            const x0 = left + Math.min(cursor, end) * width, x1 = left + Math.max(cursor, end) * width;
            const id = row + '.' + side + '.' + name;
            const tooth = config.teeth[id] || {visible: true, widthScale: 1, heightScale: 1, offset: {x: 0, y: 0}, rotation: 0};
            const cx = (x0 + x1) / 2, cy = row === 'upper' ? Math.min(...source.map(p => p[1])) : Math.max(...source.map(p => p[1]));
            const cs = Math.cos(tooth.rotation), sn = Math.sin(tooth.rotation);
            const raw = x1 - x0 > 1e-5 ? clipX(clipX(source, x0 + .4, true), x1 - .4, false) : [];
            // The complete tooth is retained, independently of lip occlusion.
            const transform = ([x, y]) => {
                const dx = (x - cx) * config.toothWidthScale * tooth.widthScale;
                const dy = (y - cy) * config.toothHeightScale * tooth.heightScale;
                const depthX = angle === 'front' ? 0 : angle === '45deg' ? .55 : 1;
                return [(center + (cx - center) * config.archWidthScale + dx * cs - dy * sn + tooth.offset.x + config.depthOffset * depthX) * options.widthScale,
                    cy + dx * sn + dy * cs + config.verticalOffset + tooth.offset.y];
            };
            const points = raw.map(transform), colors = appearance(config, 'tooth');
            const top = raw.length ? Math.min(...raw.map(p => p[1])) : 0;
            const bottom = raw.length ? Math.max(...raw.map(p => p[1])) : 1;
            // Shade each tooth inside its own contour, never across a gap.
            const shadeEdge = row === 'upper' ? top + (bottom - top) * .25 : bottom - (bottom - top) * .25;
            const shade = clipX(raw.map(([x, y]) => [y, x]), shadeEdge, row === 'lower').map(([y, x]) => transform([x, y]));
            const light = clipX(clipX(raw.map(([x, y]) => [y, x]), top + (bottom - top) * .4, true),
                top + (bottom - top) * .7, false).map(([y, x]) => transform([x, y]));
            teeth.push({id, points, sourcePoints: raw, shadow: shade, highlight: light, colors, visible: config.visible && tooth.visible && points.length >= 3,
                shadowStrength: config.shadowStrength, highlightStrength: config.highlightStrength,
                outlineWidth: config.outlineWidth, outlineColor: colors.outline});
            cursor = end;
        });
    }
    return teeth;
}

function tongueSurfaces(opening, id, options, angle) {
    const config = options.tongue, middle = Math.floor(STEPS / 2), floor = opening.b[middle][1];
    const top = opening.a[middle][1], left = opening.b[0][0], right = opening.b[STEPS][0];
    const center = (left + right) / 2, w = (right - left) * .32 * config.widthScale;
    const raised = id === 'P05' ? Math.max(0, floor - top - 42) * config.tipLiftScale : 0;
    const retracted = ['P01', 'P02', 'P04', 'P06', 'P07', 'P10'].includes(id);
    let body;
    const extension = 35 * config.thProtrusionScale;
    if (angle === 'side') {
        const root = left + (right - left) * .2 - config.restDepth;
        const front = id === 'P03' ? right + extension : right - 15;
        const y = floor - 10 - config.restHeight + (retracted ? 25 : 0);
        body = {a: samples(u => [lerp(root, front, u), y - raised * u * u - 7 * Math.sin(Math.PI * u) * config.thicknessScale]),
            b: samples(u => [lerp(root, front, u), y - raised * u * u + 15 * Math.sin(Math.PI * u) * config.thicknessScale])};
    } else {
        const y = floor - config.restHeight - config.restDepth * (angle === 'front' ? .2 : .35) + (retracted ? 50 : 0);
        const root = id === 'P03' ? -25 : 35;
        const tip = id === 'P03' ? extension : -(30 + raised) * config.lengthScale;
        body = {a: samples(u => [center + (2 * u - 1) * w, y + root * Math.sin(Math.PI * u) * config.thicknessScale]),
            b: samples(u => [center + (2 * u - 1) * w * .7, y + tip * Math.sin(Math.PI * u)])};
    }
    const reference = drawn.data.views[angle].poses[id].layers.find(layer => layer.id === 'tongue.base');
    if (reference.visible && ['drawn', 'realistic'].includes(config.asset)) {
        const authored = contourSurface(reference.points), xs = range(reference.points), cx = (xs[0] + xs[1]) / 2;
        const ys = reference.points.map(p => p[1]), cy = (Math.min(...ys) + Math.max(...ys)) / 2;
        const th = id === 'P03' ? config.thProtrusionScale : 1;
        const sourceFloor = aperture(drawn.data.views[angle], id, DEFAULTS).b[middle][1];
        const transform = ([x, y]) => [cx + (x - cx) * (angle === 'side' ? 1 : config.widthScale) - (angle === 'front' ? 0 : config.restDepth)
                - (angle === 'side' ? Math.max(0, x - right) * (1 - th) : 0),
            cy + (y - cy) * config.thicknessScale * (angle === 'side' ? 1 : config.lengthScale)
                - config.restHeight - (id === 'P05' ? (config.tipLiftScale - 1) * 25 : 0)
                - config.restDepth * (angle === 'front' ? .2 : angle === '45deg' ? .35 : 0)
                + floor - sourceFloor + (id === 'P03' && angle !== 'side' ? (1 - th) * 20 : 0)];
        body = {a: authored.a.map(transform), b: authored.b.map(transform)};
    }
    if (['drawn', 'realistic'].includes(config.asset)) body = contourSurface(polygon(body));
    if (angle === 'side') {
        for (const edge of ['a', 'b']) body[edge] = body[edge].map(p =>
            [left + (p[0] - left) * config.lengthScale, p[1]]);
    }
    // The foreground tip is a fixed material patch of the same tongue mesh.
    // Its hidden target follows the tongue during retraction/raising as well.
    const domain = angle === 'side' ? [.75, 1, 0, 1] : [0, 1, .2, 1];
    const tip = {a: samples(u => mapSurface(body, [lerp(domain[0], domain[1], u), domain[2]])),
        b: samples(u => mapSurface(body, [lerp(domain[0], domain[1], u), domain[3]]))};
    return {body, tip, domain};
}

function prepareGeometry(angle, options) {
    if (!ANGLES.includes(angle)) throw Error('Unknown mouth view ' + angle);
    const view = drawn.data.views[angle];
    const frame = drawn.headFrame(angle, {x: 0, y: 0, width: 340, height: 254});
    const design = points => points.map(([x, y]) => [frame.x + x * options.widthScale * frame.scale, frame.y + y * frame.scale]);
    const poses = {};
    for (const id of [...Object.keys(POSES), 'rest']) {
        const pid = id === 'rest' ? 'P01' : id, opening = aperture(view, pid, options, id === 'rest');
        const upper = lipSurface(opening, options, angle, true, pid), lower = lipSurface(opening, options, angle, false, pid);
        const tongue = tongueSurfaces(opening, pid, options, angle), shapes = {}, surfaces = {
            mouthCavity: opening, upperLip: upper, lowerLip: lower, tongue: tongue.body, 'tongue.tip': tongue.tip};
        addSurface(shapes, 'mouthCavity', opening, options.mouthCavity, 'oral');
        addSurface(shapes, 'upperLip', upper, options.upperLip, 'lip');
        addSurface(shapes, 'lowerLip', lower, options.lowerLip, 'lip');
        addSurface(shapes, 'tongue', tongue.body, options.tongue, 'tongue');
        // The tongue normally sits behind the enamel. TH and L expose its
        // blade ahead of the lower row while the upper incisors still cover it.
        addSurface(shapes, 'tongue', tongue.body, options.tongue, 'tongue', ['P03', 'P05'].includes(pid), 'front');
        addSurface(shapes, 'tongue', tongue.body, options.tongue, 'tongue', pid === 'P03' && options.tongue.thProtrusionScale > 0, 'tip', tongue.domain);
        const sourceOpening = aperture(view, pid, DEFAULTS);
        referencePaint(shapes, 'upperLip', upper, options.upperLip, angle, pid,
            lipSurface(sourceOpening, DEFAULTS, angle, true, pid));
        referencePaint(shapes, 'lowerLip', lower, options.lowerLip, angle, pid,
            lipSurface(sourceOpening, DEFAULTS, angle, false, pid));
        referencePaint(shapes, 'mouthCavity', opening, options.mouthCavity, angle, pid, sourceOpening);
        const tongueLayer = view.poses[pid].layers.find(layer => layer.id === 'tongue.base');
        const sourceTongue = tongueLayer.visible ? contourSurface(tongueLayer.points) : tongue.body;
        referencePaint(shapes, 'tongue', tongue.body, options.tongue, angle, pid, sourceTongue);
        referencePaint(shapes, 'tongue', tongue.body, options.tongue, angle, pid, sourceTongue, 'front');
        referencePaint(shapes, 'tongue', tongue.body, options.tongue, angle, pid, sourceTongue, 'tip', tongue.domain);
        if (options.tongue.asset === 'drawn' && !tongueLayer.visible)
            for (const shape of Object.values(shapes).filter(shape => shape.owner === 'tongue')) shape.opacity = 0;
        const outer = upper.b.concat(lower.b.slice().reverse());
        // A final envelope clips every pass, including the foreground tongue.
        // Hidden tip geometry must not become a floating, fading patch outside
        // the lips while its material coordinates travel toward the TH pose.
        const silhouette = polygon(contourSurface(convexHull(pid === 'P03' && options.tongue.visible && options.tongue.thProtrusionScale > 0
            ? outer.concat(polygon(tongue.tip)) : outer)));
        const rectangle = [[0, 0], [340, 0], [340, 254], [0, 254]];
        for (const shape of Object.values(shapes)) shape.points = design(shape.points);
        shapes['mouthCavity.occlusion'] = {owner: 'mouthCavity', feature: 'occlusion',
            points: withHoles(rectangle, [design(polygon(opening))]),
            color: '#000000', opacity: 1};
        shapes['mouthCavity.exterior'] = {owner: 'mouthCavity', feature: 'exterior',
            points: withHoles(rectangle, [design(silhouette)]), color: '#000000', opacity: 1};
        const from = view.lowerRegistration, to = view.poses[pid].lowerTransform;
        const jaw = {anchor: [lerp(from.anchor[0], to.anchor[0], options.articulation.jawOpenScale) * options.widthScale,
            lerp(from.anchor[1], to.anchor[1], options.articulation.jawOpenScale)],
            angle: lerp(from.angle, to.angle, options.articulation.jawOpenScale), visible: to.visible};
        poses[id] = {id, shapes, surfaces, opening: design(polygon(opening)), outer: design(outer), jaw};
    }
    const upperTeeth = dentalGeometry(view, angle, 'upper', options), lowerTeeth = dentalGeometry(view, angle, 'lower', options);
    return {poses, upperTeeth, lowerTeeth, frame, lowerRegistration: {...view.lowerRegistration,
        anchor: [view.lowerRegistration.anchor[0] * options.widthScale, view.lowerRegistration.anchor[1]]}};
}

module.exports = {ANGLES, POSES, STEPS, mapSurface, prepareGeometry};
