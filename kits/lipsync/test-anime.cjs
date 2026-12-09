'use strict';
// Structural checks for Anime's authored forms and prepared tween targets.
// Native raster and animation checks run through demo.js --smoke.
const assert = require('node:assert/strict');
const crypto = require('node:crypto');
const fs = require('node:fs');
const path = require('node:path');
const mouth = require('./src/anime/mouth');
const drawn = path.join(__dirname, 'src/drawn/mouth-shapes.json');
if (fs.existsSync(drawn)) assert.equal(crypto.createHash('sha256').update(fs.readFileSync(drawn)).digest('hex'),
    mouth.data.drawnSourceSha256, 'Anime forms must match the registered drawn source');
assert.deepEqual(mouth.ANGLES, ['front', '45deg', 'side']);
assert.equal(Object.keys(mouth.POSES).length, 12);
assert.equal(typeof mouth.createRig, 'function');
const {prepareGeometry} = require('./src/anime/rig');
const style = require('./src/mouths').styles.find(style => style.id === 'anime');
assert.deepEqual(style.transitions, ['step', 'tween']);
assert.equal(style.defaultTransition, 'tween');
for (const palette of Object.values(mouth.data.palette)) assert(palette.length <= 3);
let minimum = Infinity, maximum = 0;
for (const angle of mouth.ANGLES) {
    const prepared = prepareGeometry(angle);
    const tweenSignature = Object.entries(prepared.P01.shapes).map(([key, shape]) => [key, shape.points.length]);
    assert.equal(tweenSignature.length, 20, 'Six semantic components use 20 morphing features plus a rigid jaw');
    const closedOpening = prepared.P01.shapes['mouthCavity.base'].points;
    assert(closedOpening.every(p => p[1] === closedOpening[0][1]), 'Rest aperture collapses to a seam without area');
    assert(Math.max(...closedOpening.map(p => p[0])) - Math.min(...closedOpening.map(p => p[0])) > 80,
        'The closing aperture spans the lips, avoiding a broad lip mass during tweens');
    const first = mouth.data.views[angle].poses.P01.layers;
    const signature = first.map(layer => [layer.id, layer.points.length]);
    const fixedUpper = mouth.geometry('P07', angle).upperTeeth;
    const rest = mouth.geometry('P07', angle).lowerTeeth[0];
    const distance = points => Math.hypot(points[0].x - points[9].x, points[0].y - points[9].y);
    for (const id of Object.keys(mouth.POSES)) {
        const g = mouth.geometry(id, angle), layers = mouth.data.views[angle].poses[id].layers;
        const target = prepared[id];
        assert.deepEqual(Object.entries(target.shapes).map(([key, shape]) => [key, shape.points.length]), tweenSignature,
            angle + ' ' + id + ': prepared contours must have matching topology');
        assert(!Object.keys(target.shapes).some(key => key.includes('teeth')), 'Dental geometry must not morph');
        for (const shape of Object.values(target.shapes)) assert(shape.points.every(p => p.length === 2 && p.every(Number.isFinite)));
        assert.equal(target.shapes['upperLip.base'].owner, 'upperLip');
        assert.equal(target.shapes['lowerLip.base'].owner, 'lowerLip');
        assert.deepEqual(layers.map(layer => [layer.id, layer.points.length]), signature,
            angle + ' ' + id + ': semantic polygon slots must remain consistent');
        assert.deepEqual(g.upperTeeth, fixedUpper, 'Upper arch is fixed in head coordinates');
        assert(Math.abs(distance(g.lowerTeeth[0]) - distance(rest)) < 1e-8,
            angle + ' ' + id + ': the lower arch must remain rigid');
        for (const layer of layers) {
            assert(layer.points.length <= 96);
            assert(layer.points.every(p => p.length === 2 && p.every(Number.isFinite)));
            assert.equal(typeof layer.visible, 'boolean');
        }
        const count = layers.filter(layer => layer.visible).length;
        minimum = Math.min(minimum, count); maximum = Math.max(maximum, count);
        assert(count <= 13, angle + ' ' + id + ': anime polygon budget exceeded');
    }
}
assert.throws(() => mouth.poseState('missing'), /Unknown mouth pose/);
assert.throws(() => mouth.geometry('P01', 'missing'), /Unknown mouth view/);
console.log('PASS: 36 anime forms and tween targets; ' + minimum + '–' + maximum + ' visible polygons, stable semantic slots, fixed upper teeth and rigid lower arches.');
