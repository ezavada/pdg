'use strict';

// A mouth-only PDG rig. Coordinates are in the head's frame, with the upper
// dental arch at the origin. No pose-dependent image fitting or head scaling.
// Parameters interpret the kit's twelve authored viseme families; they are
// animation controls, not measurements of a speaker's anatomy.
const POSES = Object.freeze(Object.fromEntries([
    // width, jaw drop, upper lip reveal, protrusion, raised tongue, dental tongue, lower teeth
    ['P01', 180, 0, 0, 0, 0, 0, 0],
    ['P02', 170, 13, 10, 0, 0, 0, 0],
    ['P03', 174, 42, 10, 0, 0, 1, 1],
    ['P04', 196, 24, 9, 0, 0, 0, 1],
    ['P05', 170, 56, 11, 0, 1, 0, 1],
    ['P06', 120, 20, -10, 17, 0, 0, 0],
    ['P07', 206, 27, 10, 0, 0, 0, 1],
    ['P08', 190, 55, 11, 0, 0, 0, 1],
    ['P09', 182, 99, 11, 0, 0, 0, 1],
    ['P10', 76, 32, -17, 26, 0, 0, 0],
    ['P11', 120, 65, -4, 16, 0, 0, 1],
    ['P12', 139, 99, 11, 13, 0, 0, 1]
].map(([id, width, jaw, reveal, protrude, raise, extend, lowerTeeth]) =>
    [id, Object.freeze({width, jaw, reveal, protrude, raise, extend, lowerTeeth})])));
const ANGLES = Object.freeze(['front', '45deg', 'side']);
const clamp = (x, low, high) => Math.max(low, Math.min(high, x));
function poseState(id) {
    if (!POSES[id]) throw Error('Unknown mouth pose ' + id);
    return {...POSES[id]};
}
function blend(a, b, fraction) {
    const t = clamp(fraction, 0, 1);
    return Object.fromEntries(Object.keys(POSES.P01).map(key => [key, a[key] + (b[key] - a[key]) * t]));
}
function ellipse(cx, cy, rx, ry, count = 40) {
    return Array.from({length: count}, (_, i) => {
        const t = i * 2 * Math.PI / count;
        return {x: cx + Math.cos(t) * rx, y: cy + Math.sin(t) * ry};
    });
}
function tooth(x, y, width, height) {
    const r = Math.min(3, width * .16);
    return [{x, y}, {x: x + width, y}, {x: x + width, y: y + height - r},
        {x: x + width - r, y: y + height}, {x: x + r, y: y + height}, {x, y: y + height - r}];
}
function cubic(a, b, c, d, count = 20) {
    return Array.from({length: count + 1}, (_, i) => {
        const t = i / count, s = 1 - t;
        return {x: a.x * s * s * s + 3 * b.x * s * s * t + 3 * c.x * s * t * t + d.x * t * t * t,
            y: a.y * s * s * s + 3 * b.y * s * s * t + 3 * c.y * s * t * t + d.y * t * t * t};
    });
}
function cross(a, b, p) { return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x); }
function area(poly) { return poly.reduce((s, p, i) => {
    const q = poly[(i + 1) % poly.length]; return s + p.x * q.y - q.x * p.y;
}, 0) / 2; }

// Teeth retain their head-space vertices; only the visible portion is clipped
// by the lips. This prevents a narrowing mouth from shrinking the dental arch.
function clip(subject, boundary) {
    if (Math.abs(area(boundary)) < .001) return [];
    let output = subject;
    const direction = area(boundary) > 0 ? 1 : -1;
    for (let i = 0; i < boundary.length && output.length; ++i) {
        const a = boundary[i], b = boundary[(i + 1) % boundary.length], input = output;
        output = [];
        let previous = input[input.length - 1], previousDistance = direction * cross(a, b, previous);
        for (const current of input) {
            const distance = direction * cross(a, b, current);
            if ((distance >= 0) !== (previousDistance >= 0)) {
                const t = previousDistance / (previousDistance - distance);
                output.push({x: previous.x + (current.x - previous.x) * t, y: previous.y + (current.y - previous.y) * t});
            }
            if (distance >= 0) output.push(current);
            previous = current; previousDistance = distance;
        }
    }
    return output;
}

function geometry(state, angle) {
    if (!ANGLES.includes(angle)) throw Error('Unknown mouth view ' + angle);
    const p = typeof state === 'string' ? poseState(state) : state;
    const project = (points, depth = 0) => points.map(v => angle === '45deg' ?
        {x: v.x * .78 + depth * .55, y: v.y} : {x: v.x, y: v.y});
    const top = [], bottom = [], outerTop = [], outerBottom = [];
    // Rounded lips descend in front of the fixed incisors. Keep the opening
    // convex so its narrowing aperture occludes them without moving them.
    const corner = p.reveal < 0 ? (p.jaw - p.reveal) / 2 : Math.min(6, p.jaw * .18);
    for (let i = 0; i <= 40; ++i) {
        const u = i / 20 - 1, arch = Math.sqrt(Math.max(0, 1 - u * u));
        if (angle === 'side') {
            // One visible commissure, looking right. The lower lip retreats
            // as the jaw opens; the upper teeth stay in the same head frame.
            const t = i / 40;
            const upperX = -64 + t * (88 + p.protrude);
            const lowerX = -64 + t * (86 + p.protrude * .7 - p.jaw * .19);
            const upperY = corner * (1 - t) - p.reveal * Math.sin(t * Math.PI / 2);
            const lowerY = corner * (1 - t) + p.jaw * Math.sin(t * Math.PI / 2);
            top.push({x: upperX, y: upperY}); bottom.push({x: lowerX, y: lowerY});
            outerTop.push({x: upperX + 5 * Math.sin(t * Math.PI / 2), y: upperY - 17 * Math.sin(t * Math.PI / 2)});
            outerBottom.push({x: lowerX + 7 * Math.sin(t * Math.PI / 2), y: lowerY + 19 * Math.sin(t * Math.PI / 2)});
        } else {
            const x = u * p.width / 2;
            const upperY = corner - (p.reveal + corner) * arch;
            const lowerY = corner + (p.jaw - corner) * arch;
            top.push({x, y: upperY}); bottom.push({x, y: lowerY});
            outerTop.push({x: x * 1.025, y: upperY - 19 * arch + 4 * Math.exp(-u * u * 150) * arch});
            outerBottom.push({x: x * 1.025, y: lowerY + 22 * arch});
        }
    }
    let upperLip, lowerLip;
    if (angle === 'side') {
        // Curved surfaces wrap around the front of each lip. Drawing those
        // separately leaves a natural open profile instead of a triangular rim.
        const upperTip = top[top.length - 1], lowerTip = bottom[bottom.length - 1];
        const back = top[0];
        outerTop.splice(0, outerTop.length, ...cubic(back,
            {x: -31, y: -4}, {x: upperTip.x - 12, y: upperTip.y - 29},
            {x: upperTip.x + 10, y: upperTip.y - 18}));
        const upperFront = cubic(outerTop[outerTop.length - 1],
            {x: upperTip.x + 23, y: upperTip.y - 14}, {x: upperTip.x + 20, y: upperTip.y + 1}, upperTip);
        outerBottom.splice(0, outerBottom.length, ...cubic(back,
            {x: -29, y: p.jaw * .75 + 16}, {x: lowerTip.x - 4, y: lowerTip.y + 29},
            {x: lowerTip.x + 12, y: lowerTip.y + 17}));
        const lowerFront = cubic(outerBottom[outerBottom.length - 1],
            {x: lowerTip.x + 24, y: lowerTip.y + 9}, {x: lowerTip.x + 17, y: lowerTip.y - 1}, lowerTip);
        upperLip = outerTop.concat(upperFront.slice(1), top.slice().reverse());
        lowerLip = outerBottom.concat(lowerFront.slice(1), bottom.slice().reverse());
    }
    const opening = project(top.concat(bottom.slice().reverse()), p.protrude);
    const outer = project(outerTop.concat(outerBottom.slice().reverse()), p.protrude);
    const upperTeeth = [], lowerTeeth = [];
    if (angle === 'side') {
        for (let i = 0; i < 5; ++i) {
            upperTeeth.push(tooth(-51 + i * 13.3, -17, 12.6, 30));
            const theta = p.jaw / 175, cs = Math.cos(theta), sn = Math.sin(theta);
            lowerTeeth.push(tooth(-51 + i * 13.3, 15, 12.6, 10).map(v =>
                ({x: -150 + (v.x + 150) * cs - v.y * sn, y: (v.x + 150) * sn + v.y * cs})));
        }
    } else {
        for (let i = 0; i < 8; ++i) {
            const x = (i - 4) * 22 + .7, curve = 3 * Math.pow((i - 3.5) / 3.5, 2);
            upperTeeth.push(project(tooth(x, -18 + curve, 20.6, 32 - curve), -5));
            lowerTeeth.push(project(tooth(x, p.jaw - 8 + curve, 20.6, 13), -5));
        }
    }
    const tongue = angle === 'side' ?
        ellipse(-23 - p.jaw * .08, p.jaw * .78, 31, Math.max(2, p.jaw * .17)) :
        project(ellipse(0, p.jaw * .78, p.width * .31, Math.max(2, p.jaw * .17)), 2);
    const raised = angle === 'side' ?
        [{x: -45, y: p.jaw * .85}, {x: -23, y: 18}, {x: -9, y: 5}, {x: 1, y: 6},
            {x: -4, y: 25}, {x: -10, y: p.jaw * .9}] :
        project([{x: -36, y: p.jaw * .85}, {x: -22, y: 27}, {x: -16, y: 6}, {x: -8, y: 2},
            {x: 8, y: 2}, {x: 16, y: 6}, {x: 22, y: 27}, {x: 36, y: p.jaw * .85}], 5);
    const extended = angle === 'side' ? ellipse(27, 28, 31, 10) :
        project(ellipse(0, p.jaw * .72 + 4, 29, 18), 24);
    return {state: p, angle, upperTeeth, lowerTeeth, opening, outer, upperLip, lowerLip,
        top: project(top, p.protrude), bottom: project(bottom, p.protrude),
        outerTop: project(outerTop, p.protrude), outerBottom: project(outerBottom, p.protrude),
        tongue, raised, extended, anchor: {x: 0, y: 14}};
}

function draw(pdg, port, state, angle, bounds, guides = false) {
    const g = geometry(state, angle), p = g.state;
    // One scale for the whole head, independent of jaw/pose bounds.
    const fit = Math.min(bounds.width / 340, bounds.height / 254), scale = fit * 1.15;
    const origin = {x: bounds.x + bounds.width / 2 + (angle === 'side' ? 13 : 0) * fit,
        y: bounds.y + 92 * fit};
    const point = v => new pdg.Point(origin.x + v.x * scale, origin.y + v.y * scale);
    const fill = color => new pdg.Attributes().fillColor(color).lineStyle(pdg.lineStyle_None);
    function gradient(top, bottom, y1 = -30, y2 = 120) {
        return new pdg.Attributes().fillGradient(point({x: 0, y: y1}), top,
            point({x: 0, y: y2}), bottom).lineStyle(pdg.lineStyle_None);
    }
    function poly(points, attrs) {
        if (points.length < 3 || Math.abs(area(points)) < .01) return;
        const polygon = new pdg.Polygon(); points.forEach(v => polygon.addPoint(point(v)));
        port.drawPolygon(polygon, attrs);
    }
    function stroke(points, color, width = 1, opacity = 1) {
        const attrs = new pdg.Attributes().lineColor(color).lineThickness(width * scale).lineOpacity(opacity);
        for (let i = 1; i < points.length; ++i) port.drawLine(point(points[i - 1]), point(points[i]), attrs);
    }
    const frame = new pdg.Rect(bounds.x, bounds.y, bounds.x + bounds.width, bounds.y + bounds.height);
    port.drawRect(frame, fill('black'));
    if (angle === 'side') {
        poly(g.upperLip, gradient('#c44e5b', '#d66a74', -30, 15));
        poly(g.lowerLip, gradient('#d96976', '#ed878b', 10, 120));
    } else poly(g.outer, gradient('#c44e5b', '#eb7d80', -30, 120));
    if (p.jaw > .1) {
        poly(g.opening, gradient('#301721', '#692c37', -12, 100));
        poly(clip(g.tongue, g.opening), gradient('#b55262', '#e98491', 25, 105));
        if (p.lowerTeeth > .001) for (const tooth of g.lowerTeeth)
            poly(clip(tooth, g.opening), gradient('#e0cbbb', '#fff1dd', p.jaw - 8, p.jaw + 8).fillOpacity(p.lowerTeeth));
        if (p.raise > .001) poly(clip(g.raised, g.opening), gradient('#ec8d98', '#bc5264', 5, 65).fillOpacity(p.raise));
        if (p.extend > .001) poly(g.extended, gradient('#e58c97', '#c76073', 12, 58).fillOpacity(p.extend));
        for (const tooth of g.upperTeeth) poly(clip(tooth, g.opening), gradient('#dfc8b7', '#fff5e5', -17, 14));
    }
    stroke(g.outerTop, '#9b4552', 1.1);
    stroke(g.outerBottom, '#a14c55', 1.1);
    stroke(g.top, '#843746', 1.2);
    stroke(g.bottom, '#9d414d', 1.2);
    // A highlight on the lip surface follows jaw geometry, never the teeth.
    stroke(g.outerBottom.slice(angle === 'side' ? 5 : 10, angle === 'side' ? 18 : 31).map((v, i) => {
        const inside = g.bottom[angle === 'side' ? (i + 5) * 2 : i + 10];
        return {x: v.x * .4 + inside.x * .6, y: v.y * .4 + inside.y * .6};
    }), '#f7a1a0', 2.1, .8);
    if (guides) {
        for (let x = -130; x < 135; x += 11)
            stroke([{x, y: 14}, {x: x + 5, y: 14}], '#2b776f', 1, .7);
        for (const x of [-118, 118]) stroke([{x, y: 9}, {x, y: 19}], '#2b776f', 1.3);
    }
    return g;
}

module.exports = {POSES, ANGLES, poseState, blend, geometry, clip, area, draw};
