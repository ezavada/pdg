'use strict';

const assert = require('node:assert/strict');
const {createMouth, COMPONENTS, TOOTH_IDS} = require('./src/mouths');
const {mapSurface} = require('./src/mouth-components');
const {PoseClock} = require('./src/motion');
const blendPoint = (a, b, t) => a.map((x, i) => x * (1 - t) + b[i] * t);
const near = (a, b) => assert(a.every((x, i) => Math.abs(x - b[i]) < 1e-8), a + ' != ' + b);
const extent = (points, axis) => Math.max(...points.map(p => p[axis])) - Math.min(...points.map(p => p[axis]));
const standard = createMouth();
let transitions = 0;

// Validate correspondence geometrically, rather than checking only slot names
// or vertex counts: procedural patches retain their material coordinates;
// authored paint retains its columns and stays between the moving boundaries.
for (const style of ['drawn', 'anime', 'realistic', 'cartoon']) {
    const mouth = createMouth({style});
    for (const angle of mouth.ANGLES) {
        const view = mouth.prepareGeometry(angle), {frame} = view;
        const signature = Object.entries(view.poses.P01.shapes).map(([id, s]) => [id, s.owner, s.feature, s.points.length]);
        assert.deepEqual(new Set(view.upperTeeth.map(t => t.id)), new Set(TOOTH_IDS.filter(id => id.startsWith('upper.'))));
        for (const pose of Object.values(view.poses)) {
            assert.deepEqual(Object.entries(pose.shapes).map(([id, s]) => [id, s.owner, s.feature, s.points.length]), signature);
            for (const shape of Object.values(pose.shapes)) {
                assert(COMPONENTS.includes(shape.owner));
                if (shape.uv) assert.equal(shape.surface, shape.owner, 'Every feature, including the TH tip, binds to its component surface');
                assert(shape.points.every(p => p.every(Number.isFinite)));
            }
            assert(extent(pose.shapes['tongue.base'].points, 0) > 1, 'Hidden tongue retains complete geometry');
            if (style === 'drawn') {
                const source = require('./src/drawn/mouth').data.views[angle].poses[pose.id === 'rest' ? 'P01' : pose.id].layers[0].points;
                for (const [owner, upper] of [['upperLip', true], ['lowerLip', false]]) for (const [x, y] of pose.surfaces[owner].b) {
                    const ys = [];
                    source.forEach((p, i) => {
                        const q = source[(i + 1) % source.length];
                        if (Math.abs(p[0] - x) < 1e-7) ys.push(p[1]);
                        if ((p[0] < x && q[0] > x) || (q[0] < x && p[0] > x))
                            ys.push(p[1] + (q[1] - p[1]) * (x - p[0]) / (q[0] - p[0]));
                    });
                    near([y], [upper ? Math.min(...ys) : Math.max(...ys)]);
                }
            }
        }
        for (const from of Object.keys(mouth.POSES)) for (const to of Object.keys(mouth.POSES)) {
            const a = view.poses[from], b = view.poses[to];
            for (const t of [.25, .5, .75]) {
                for (const [id, source] of Object.entries(a.shapes)) {
                    if (!source.uv) continue;
                    const target = b.shapes[id], surfaceId = source.surface;
                    const sa = a.surfaces[surfaceId], sb = b.surfaces[surfaceId];
                    const surface = {a: sa.a.map((p, i) => blendPoint(p, sb.a[i], t)), b: sa.b.map((p, i) => blendPoint(p, sb.b[i], t))};
                    for (const i of [0, Math.floor(source.uv.length / 3), source.uv.length - 1]) {
                        const p = mapSurface(surface, source.uv[i]);
                        const actual = blendPoint(source.points[i], target.points[i], t);
                        if (source.reference) {
                            assert.equal(source.uv[i][0], target.uv[i][0], 'Authored paint keeps its surface column');
                            const inner = mapSurface(surface, [source.uv[i][0], 0]), outer = mapSurface(surface, [source.uv[i][0], 1]);
                            near([actual[0]], [frame.x + inner[0] * frame.scale]);
                            const y = (actual[1] - frame.y) / frame.scale;
                            assert(y >= Math.min(inner[1], outer[1]) - 1e-8 && y <= Math.max(inner[1], outer[1]) + 1e-8,
                                'Authored shading stays within its moving component: ' + JSON.stringify({style, angle, from, to, id, i, y, inner, outer}));
                        } else near(actual, [frame.x + p[0] * frame.scale, frame.y + p[1] * frame.scale]);
                    }
                }
            }
            ++transitions;
        }
        const rigid = mouth.geometry('P07', angle).lowerTeeth;
        for (const id of Object.keys(mouth.POSES)) {
            const g = mouth.geometry(id, angle);
            assert.deepEqual(g.upperTeeth, mouth.geometry('P07', angle).upperTeeth);
            g.lowerTeeth.forEach((tooth, i) => {
                const distance = points => Math.hypot(points[0].x - points[1].x, points[0].y - points[1].y);
                assert(Math.abs(distance(tooth) - distance(rigid[i])) < 1e-8, 'Each lower tooth follows a rigid jaw');
            });
        }
    }
}

const input = {upperLip: {fullness: 1.6}, upperTeeth: {teeth: {'upper.right.centralIncisor': {visible: false}}}};
const fuller = createMouth(input), narrow = createMouth({widthScale: .7}), thinTeeth = createMouth({upperTeeth: {toothHeightScale: .6}});
const swapped = createMouth({upperLip: {asset: 'anime'}}), noTongue = createMouth({tongue: {visible: false}});
const subtle = createMouth({tongue: {thProtrusionScale: 0}}), extended = createMouth({tongue: {thProtrusionScale: 1}});
const resting = createMouth({restingGap: 8});
const quietRest = createMouth({restingGap: 8, articulation: {jawOpenScale: 0}});
const wideBow = createMouth({upperLip: {cupidBowWidth: 1.5}});
input.upperLip.fullness = 3;
assert.equal(fuller.options.upperLip.fullness, 1.6, 'Mouth instances own their configuration');
for (const angle of standard.ANGLES) {
    const original = standard.prepareGeometry(angle), changed = fuller.prepareGeometry(angle);
    for (const id of Object.keys(standard.POSES)) {
        const a = original.poses[id], b = changed.poses[id];
        assert.deepEqual(a.opening, b.opening, 'Lip fullness preserves the aperture and contact landmarks');
        assert.deepEqual(a.shapes['lowerLip.base'], b.shapes['lowerLip.base'], 'Upper lip settings cannot deform the lower lip');
        const i = 16;
        near(b.surfaces.upperLip.a[i], a.surfaces.upperLip.a[i]);
        assert(Math.abs(b.surfaces.upperLip.b[i][1] - b.surfaces.upperLip.a[i][1]) >=
            Math.abs(a.surfaces.upperLip.b[i][1] - a.surfaces.upperLip.a[i][1]));
        near([extent(narrow.prepareGeometry(angle).poses[id].opening, 0)], [extent(a.opening, 0) * .7]);
        assert.deepEqual(swapped.prepareGeometry(angle).poses[id].shapes['lowerLip.base'], a.shapes['lowerLip.base']);
        for (const shape of Object.values(noTongue.prepareGeometry(angle).poses[id].shapes).filter(s => s.owner === 'tongue'))
            assert.equal(shape.opacity, 0, 'Hiding a component hides all of its paint');
        if (id !== 'P03') assert.deepEqual(subtle.prepareGeometry(angle).poses[id].shapes['tongue.base'],
            extended.prepareGeometry(angle).poses[id].shapes['tongue.base'], 'TH gain only changes the dental gesture');
    }
    assert.notDeepEqual(swapped.prepareGeometry(angle).poses.P07.shapes['upperLip.base'], original.poses.P07.shapes['upperLip.base']);
    assert.notDeepEqual(wideBow.prepareGeometry(angle).poses.P07.surfaces.upperLip.b, original.poses.P07.surfaces.upperLip.b,
        'Cupid bow width works independently of its depth');
    assert.equal(changed.upperTeeth.find(t => t.id === 'upper.right.centralIncisor').visible, false);
    assert.equal(original.upperTeeth.find(t => t.id === 'upper.right.centralIncisor').visible, true);
    assert(extent(thinTeeth.prepareGeometry(angle).upperTeeth.find(t => t.visible).points, 1) < extent(original.upperTeeth.find(t => t.visible).points, 1));
    assert.equal(subtle.prepareGeometry(angle).poses.P03.shapes['tongue.tip.base'].opacity, 0);
    assert.equal(extended.prepareGeometry(angle).poses.P03.shapes['tongue.tip.base'].opacity, 1);
    assert.deepEqual(subtle.prepareGeometry(angle).poses.P03.shapes['upperLip.base'], extended.prepareGeometry(angle).poses.P03.shapes['upperLip.base']);
    assert.equal(extent(resting.prepareGeometry(angle).poses.P01.opening, 1), 0, 'Spoken closures seal fully');
    assert(extent(resting.prepareGeometry(angle).poses.rest.opening, 1) > 1, 'Resting gap only affects rests');
    assert.deepEqual(quietRest.prepareGeometry(angle).poses.rest.opening, resting.prepareGeometry(angle).poses.rest.opening,
        'Speech articulation gains do not change the neutral resting gap');
}
assert(Object.isFrozen(fuller.options.upperTeeth.teeth));
assert.notStrictEqual(standard.prepareGeometry('front'), createMouth().prepareGeometry('front'), 'No mutable geometry is shared between characters');
for (const invalid of [{widthScale: NaN}, {widthScale: 0}, {upperLip: {fullnes: 2}}, {tongue: {visible: 0}},
    {upperTeeth: {teeth: {'lower.left.canine': {visible: false}}}}, {lowerLip: {baseColor: 'red'}}, {upperLip: {asset: 'missing'}}])
    assert.throws(() => createMouth(invalid));

const closures = [], track = {duration: 1, phones: [{start: .2, end: .8, poses: ['P01']}]};
const clock = new PoseClock({hold: (id, rest) => closures.push(rest), transition: (id, seconds, rest) => closures.push(rest), advance() {}}, 'tween');
clock.sync(track, 0, 0, null); clock.sync(track, .4, 0, null); clock.sync(track, .9, 0, null);
assert.deepEqual(closures, [true, false, true], 'The clock distinguishes rest from closed-lip speech sharing P01');
console.log('PASS: ' + transitions + ' component transitions in three views; attached shading, independent lips, rigid teeth, component swaps, missing teeth, TH extension and rest closures.');
