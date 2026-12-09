'use strict';

const assert = require('assert');
const {createMouth, COMPONENTS} = require('./src/mouths');
const {MouthMotion} = require('./src/motion');

module.exports = function checkComponents(pdg) {
    const scene = new pdg.Scene(); scene.setManual(true);
    const mouth = createMouth({widthScale: .9, upperLip: {fullness: 1.4, cupidBowWidth: 1.5}, lowerLip: {asset: 'anime', fullness: .7},
        upperTeeth: {toothHeightScale: .8, teeth: {'upper.right.centralIncisor': {visible: false}}},
        tongue: {thProtrusionScale: .15}});
    const rigs = mouth.ANGLES.map(angle => mouth.createRig(pdg, scene, angle));
    const port = pdg.gfx.createOffscreenPort(new pdg.Rect(340, 254)), bounds = {x: 0, y: 0, width: 340, height: 254};
    const close = (a, b) => assert(Math.abs(a - b) < 1e-3, a + ' != ' + b);
    let samples = 0;
    try {
        for (const rig of rigs) assert.deepStrictEqual(Object.keys(rig.components), COMPONENTS);
        rigs[0].draw(port, bounds, {jaw: true, components: true, landmarks: true});
        const callerClip = port.getClipRect();
        const huge = createMouth({widthScale: 3, upperLip: {projection: 40}});
        port.clear('#123456');
        huge.draw(pdg, port, 'P07', 'front', {x: 80, y: 60, width: 170, height: 127});
        assert.deepStrictEqual(port.getClipRect(), callerClip, 'Mouth drawing restores the caller clip');
        const clipped = new pdg.Image(port).getPixel(79, 100);
        close(clipped.red, 0x12 / 255); close(clipped.green, 0x34 / 255); close(clipped.blue, 0x56 / 255);
        for (const from of Object.keys(mouth.POSES)) for (const to of Object.keys(mouth.POSES)) {
            for (const rig of rigs) { rig.setPose(from); rig.setPose(to, 1); }
            for (const t of [.125, .5, .875]) {
                scene.advance(.25);
                for (const rig of rigs) {
                    for (const id of ['upperLip.shadow', 'lowerLip.highlight', 'tongue.shadow', 'tongue.front.shadow', 'tongue.tip.base', 'mouthCavity.shadow']) {
                        const controller = rig.controllers.get(id), poly = controller.getPolygon();
                        const a = rig.targets[from].shapes[id], b = rig.targets[to].shapes[id];
                        for (const i of [0, Math.floor(a.points.length / 3), a.points.length - 1]) {
                            const p = poly.getPoint(i);
                            close(p.x, a.points[i][0] * (1 - t) + b.points[i][0] * t);
                            close(p.y, a.points[i][1] * (1 - t) + b.points[i][1] * t);
                        }
                    }
                    ++samples;
                }
            }
        }
        const missingId = 'upper.right.centralIncisor', whole = createMouth(), missing = createMouth({upperTeeth: {teeth: {[missingId]: {visible: false}}}});
        const absentRow = createMouth({upperTeeth: {visible: false}});
        const image = instance => { port.clear('black'); instance.draw(pdg, port, 'P07', 'front', bounds); return new pdg.Image(port); };
        const a = image(whole), b = image(missing), c = image(absentRow);
        const tooth = whole.prepareGeometry('front').upperTeeth.find(t => t.id === missingId), frame = whole.prepareGeometry('front').frame;
        const x0 = Math.ceil(frame.x + Math.min(...tooth.points.map(p => p[0])) * frame.scale + 1);
        const x1 = Math.floor(frame.x + Math.max(...tooth.points.map(p => p[0])) * frame.scale - 1);
        let gaps = 0;
        for (let x = x0; x <= x1; ++x) for (let y = 65; y < 76; ++y) {
            const visible = a.getPixel(x, y), gap = b.getPixel(x, y), empty = c.getPixel(x, y);
            if (visible.red > .75 && visible.green > .65 && gap.red < .6 && Math.abs(gap.red - empty.red) < .02) ++gaps;
        }
        assert(gaps >= 10, 'Missing teeth leave real gaps with no remaining enamel or shadow');

        const motion = new MouthMotion(pdg), track = {duration: 1, phones: [{start: 0, end: 1, poses: ['P09']}]};
        try {
            motion.configure(mouth, 'tween'); motion.sync(track, .2, 0, 'P09');
            port.clear('black'); motion.draw(port, 'front', bounds); const held = new pdg.Image(port);
            port.clear('black'); mouth.draw(pdg, port, 'P09', 'front', bounds); const direct = new pdg.Image(port);
            for (let x = 40; x < 300; x += 11) for (let y = 30; y < 240; y += 11) {
                const p = held.getPixel(x, y), q = direct.getPixel(x, y);
                close(p.red, q.red); close(p.green, q.green); close(p.blue, q.blue);
            }
            const live = motion.tween.rigs.get('front'), controller = live.controllers.get('upperLip.shadow');
            live.setPose('P01'); live.setPose('P09', 1); motion.sink.advance(.3);
            const p = controller.getPolygon().getPoint(10);
            live.setPose('P03', 1); const q = controller.getPolygon().getPoint(10);
            close(p.x, q.x); close(p.y, q.y);
            motion.configure(mouth, 'step'); motion.sync(track, .2, 1, 'P09');
            assert.strictEqual(motion.tween.rigs.get('front'), live, 'Step and tween share the same component renderer');
        } finally { motion.dispose(); }
        console.log('PASS: ' + samples + ' native component tween samples; attached features, real tooth gaps, custom mixed assets and consistent held/step/tween rendering.');
    } finally { scene.dispose(); pdg.gfx.closeGraphicsPort(port); }
};
