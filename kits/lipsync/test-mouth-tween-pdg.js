'use strict';

const assert = require('assert');
const fs = require('fs');
const drawn = require('./src/mouths').load('drawn');
const {PoseClock, MouthMotion} = require('./src/motion');

module.exports = function checkTween(pdg, capturePrefix, mouth = drawn) {
    const scene = new pdg.Scene(); scene.setManual(true);
    const rigs = mouth.ANGLES.map(angle => mouth.createRig(pdg, scene, angle));
    const port = pdg.gfx.createOffscreenPort(new pdg.Rect(340, 254));
    const color = (image, x, y) => { const c = image.getPixel(x, y); return [c.red, c.green, c.blue]; };
    const close = (a, b) => a.every((value, i) => Math.abs(value - b[i]) < .015);
    try {
        let samples = 0;
        const upperSnapshots = rigs.map(rig => rig.upper.map(element => element.getControlPoints().map(p => [p.x, p.y])));
        const endpoints = ['P07', 'P08', 'P09'];
        for (const [index, rig] of rigs.entries()) {
            const probes = [];
            const frame = mouth.headFrame(mouth.ANGLES[index], {x: 0, y: 0, width: 340, height: 254});
            for (let x = -90; x <= 20; x += 5) for (let y = -24; y <= -6; y += 3)
                probes.push([Math.round(frame.x + x * frame.scale), Math.round(frame.y + y * frame.scale)]);
            const pixels = [];
            for (const pose of Object.keys(mouth.POSES)) {
                rig.setPose(pose);
                const b = rig.drawing.getBounds();
                assert.deepStrictEqual([b.left, b.top, b.right, b.bottom], [0, 0, 340, 254], 'Pose fitting keeps the upper jaw fixed');
            }
            for (const pose of endpoints) {
                rig.setPose(pose);
                port.clear('black');
                rig.draw(port, {x: 0, y: 0, width: 340, height: 254});
                const image = new pdg.Image(port);
                pixels.push(probes.map(([x, y]) => color(image, x, y)));
            }
            assert(probes.filter((_, i) => pixels.every(row => row[i][0] > .75 && row[i][1] > .65 && row[i][2] > .5 && close(row[i], pixels[0][i]))).length >= 3,
                mouth.ANGLES[index] + ': enamel stays anchored across opening sizes');
        }
        const pairs = [['P01', 'P09'], ['P09', 'P06'], ['P06', 'P07'], ['P07', 'P03'], ['P03', 'P05'], ['P05', 'P01']];
        const sheet = capturePrefix ? pdg.gfx.createOffscreenPort(new pdg.Rect(3060, 1704)) : null;
        try {
            if (sheet) sheet.clear('#101722');
            for (const [row, [from, to]] of pairs.entries()) {
                for (const rig of rigs) { rig.setPose(from); rig.setPose(to, 1); }
                for (let phase = 0; phase < 3; ++phase) {
                    scene.advance(.25);
                    for (const [index, rig] of rigs.entries()) {
                        const matrix = rig.jaw.getTransform();
                        const bounds = rig.drawing.getBounds();
                        assert.deepStrictEqual([bounds.left, bounds.top, bounds.right, bounds.bottom], [0, 0, 340, 254], 'Tween fitting keeps the upper jaw fixed');
                        assert(Math.abs(Math.hypot(matrix[0], matrix[1]) - 1) < 1e-5, 'Lower jaw cannot stretch');
                        assert(Math.abs(Math.hypot(matrix[3], matrix[4]) - 1) < 1e-5, 'Lower jaw cannot stretch');
                        assert(Math.abs(matrix[0] * matrix[3] + matrix[1] * matrix[4]) < 1e-5, 'Lower jaw cannot shear');
                        assert.deepStrictEqual(rig.upper.map(element => element.getControlPoints().map(p => [p.x, p.y])), upperSnapshots[index], 'Upper teeth geometry is immutable');
                        for (const controller of rig.controllers.values()) {
                            const poly = controller.getPolygon();
                            for (let i = 0; i < poly.getPointCount(); ++i) assert(Number.isFinite(poly.getPoint(i).x) && Number.isFinite(poly.getPoint(i).y));
                        }
                        port.clear('black');
                        rig.draw(port, {x: 0, y: 0, width: 340, height: 254});
                        const image = new pdg.Image(port);
                        for (const [x, y] of [[2, 2], [338, 2], [2, 252], [338, 252]]) assert(close(color(image, x, y), [0, 0, 0]), 'Black surround during interpolation');
                        if (from === 'P03' || to === 'P03') {
                            const mask = rig.controllers.get('mouthCavity.exterior').getPolygon(), points = [];
                            for (let i = 0; i < mask.getPointCount(); ++i) points.push(mask.getPoint(i));
                            const outside = (x, y) => {
                                let inside = false;
                                for (let i = 0, j = points.length - 1; i < points.length; j = i++) {
                                    const a = points[i], b = points[j];
                                    if ((a.y > y) !== (b.y > y) && x < (b.x - a.x) * (y - a.y) / (b.y - a.y) + a.x) inside = !inside;
                                }
                                return inside;
                            };
                            for (let x = 60; x <= 280; x += 7) for (let y = 45; y <= 220; y += 5) {
                                // Avoid edge antialiasing while looking for detached foreground patches.
                                if (outside(x - 1, y - 1) && outside(x + 1, y - 1) && outside(x - 1, y + 1) && outside(x + 1, y + 1))
                                    assert(close(color(image, x, y), [0, 0, 0]), 'Retracting tongue paint stays inside the animated mouth silhouette');
                            }
                        }
                        if (sheet) {
                            const x = (phase * 3 + index) * 340, y = row * 284;
                            sheet.drawText(from + ' > ' + to + ' / ' + mouth.ANGLES[index] + ' / ' + ((phase + 1) / 4), new pdg.Point(x + 5, y + 20),
                                new pdg.Attributes().textSize(12).fillColor('#e6edf5'));
                            rig.draw(sheet, {x, y: y + 26, width: 340, height: 254});
                        }
                        ++samples;
                    }
                }
            }
            if (sheet) {
                const image = new pdg.Image(sheet), pixels = Buffer.alloc(3060 * 1704 * 3); let at = 0;
                for (let y = 0; y < 1704; ++y) for (let x = 0; x < 3060; ++x) {
                    const c = image.getPixel(x, y); pixels[at++] = Math.round(c.red * 255); pixels[at++] = Math.round(c.green * 255); pixels[at++] = Math.round(c.blue * 255);
                }
                fs.writeFileSync(capturePrefix + '.ppm', Buffer.concat([Buffer.from('P6\n3060 1704\n255\n'), pixels]));
            }
        } finally { if (sheet) pdg.gfx.closeGraphicsPort(sheet); }

        // Clock-driven native geometry: pause/repeat renders cannot move it;
        // seeks replace a transition immediately, and a new target interrupts it.
        const rig = rigs[0], track = {duration: 2, phones: [{start: 0, end: .5, poses: ['P01']}, {start: .5, end: 2, poses: ['P09']}]};
        const clock = new PoseClock({hold: id => rig.setPose(id), transition: (id, seconds) => rig.setPose(id, seconds), advance: seconds => scene.advance(seconds)}, 'tween');
        const points = () => rig.controllers.get('lowerLip.base').getPolygon().getPoint(10).y;
        clock.sync(track, .49, 0, null); const closed = points(); clock.sync(track, .52, 0, null); const between = points();
        assert.notStrictEqual(between, closed, 'Native geometry actually interpolates');
        clock.sync(track, .52, 0, null); assert.strictEqual(points(), between, 'Paused media freezes the shape');
        rig.draw(port, {x: 0, y: 0, width: 340, height: 254}); rig.draw(port, {x: 0, y: 0, width: 340, height: 254});
        assert.strictEqual(points(), between, 'Rendering cannot advance the animation clock');
        clock.sync(track, .52, 1, 'P01'); assert.strictEqual(points(), closed, 'Stepping snaps exact geometry');
        clock.sync(track, 1, 2, null); assert.strictEqual(points(), rig.targets.P09.shapes['lowerLip.base'].polygon.getPoint(10).y, 'Seeking snaps the active pose');
        rig.setPose('P01'); rig.setPose('P09', 1); scene.advance(.3);
        const interrupted = points(); rig.setPose('P06', 1);
        assert.strictEqual(points(), interrupted, 'Retargeting starts from the visible shape');

        // An estimated dental-fricative interval can straddle waveform silence.
        // It must close during the pause and return to speech only afterward.
        const pausedTrack = {duration: 1, pauses: [{start: .2, end: .6}], phones: [{start: 0, end: 1, poses: ['P03']}]};
        clock.sync(pausedTrack, .1, 0, null);
        clock.sync(pausedTrack, .4, 0, null);
        assert.strictEqual(clock.pose, 'P01');
        assert.strictEqual(points(), closed, 'Waveform silence closes native tween geometry');
        clock.sync(pausedTrack, .4, 0, null);
        assert.strictEqual(points(), closed, 'Pausing inside silence keeps lips closed');
        clock.sync(pausedTrack, .7, 0, null);
        assert.strictEqual(clock.pose, 'P03');
        assert.strictEqual(points(), rig.targets.P03.shapes['lowerLip.base'].polygon.getPoint(10).y, 'Speech resumes after the pause');
        let previewTime = 0;
        const previewMotion = new MouthMotion(pdg, () => previewTime);
        try {
            previewMotion.configure(mouth, 'tween');
            previewMotion.sync(track, 0, 0, 'P01');
            const previewRig = previewMotion.tween.rigs.get('front');
            const value = () => previewRig.controllers.get('lowerLip.base').getPolygon().getPoint(10).y;
            const start = value(), end = previewRig.targets.P09.shapes['lowerLip.base'].polygon.getPoint(10).y;
            previewMotion.previewPose('P09'); previewMotion.sync(track, .5, 1, 'P09');
            assert.strictEqual(value(), start, 'Option-step preview does not snap to its destination');
            previewTime = .5; previewMotion.sync(track, .5, 1, 'P09');
            const middle = value();
            assert(Math.abs(middle - (start + end) / 2) < 1e-4, 'Native tween reaches its half-second in-between');
            previewMotion.draw(port, 'front', {x: 0, y: 0, width: 340, height: 254});
            assert.strictEqual(value(), middle, 'Preview rendering does not advance time');
            previewMotion.previewPose('P06'); previewMotion.sync(track, 1, 2, 'P06');
            assert.strictEqual(value(), middle, 'Repeated Option-step retargets the visible geometry');
            previewTime = 1.5; previewMotion.sync(track, 1, 2, 'P06');
            assert.strictEqual(previewMotion.preview, null);
            assert.strictEqual(value(), previewRig.targets.P06.shapes['lowerLip.base'].polygon.getPoint(10).y, 'Preview ends on its exact target');

            previewMotion.sync(track, .49, 3, null); previewMotion.sync(track, .52, 3, null);
            const pausedBetween = value();
            previewMotion.previewPose('P03');
            assert.strictEqual(value(), pausedBetween, 'Preview preserves a paused normal-playback in-between');
        } finally { previewMotion.dispose(); }
        if (mouth !== drawn) {
            const motion = new MouthMotion(pdg);
            try {
                motion.configure(drawn, 'tween'); motion.sync(track, 1, 0, null);
                const drawnRig = motion.tween;
                motion.configure(mouth, 'tween'); motion.sync(track, 1, 0, null);
                const animeRig = motion.tween;
                assert.notStrictEqual(animeRig, drawnRig, 'Changing style must change live rig artwork');
                const expected = rigs[0].targets.P09.shapes['lowerLip.base'].polygon;
                const active = animeRig.rigs.get('front').controllers.get('lowerLip.base').getPolygon();
                assert.strictEqual(active.getPointCount(), expected.getPointCount());
                assert.strictEqual(active.getPoint(10).y, expected.getPoint(10).y, 'Anime uses its own target contours');
                motion.configure(mouth, 'step'); motion.sync(track, 1, 0, null);
                motion.configure(drawn, 'tween'); motion.sync(track, 1, 0, null);
                assert.strictEqual(motion.tween, drawnRig, 'Reuse Drawn without rebuilding its targets');
                motion.configure(mouth, 'tween'); motion.sync(track, 1, 0, null);
                assert.strictEqual(motion.tween, animeRig, 'Reuse Anime without rebuilding its targets');
            } finally { motion.dispose(); }
        }
        console.log('PASS: ' + (mouth === drawn ? 'Drawn' : 'Anime') + ': ' + samples + ' native tween views, rigid lower jaw, fixed upper teeth, masks, pause, stepping and seeking.');
    } finally { scene.dispose(); pdg.gfx.closeGraphicsPort(port); }
};
