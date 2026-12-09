'use strict';

const assert = require('assert');
const {createMouth} = require('./src/mouths');
const drawn = require('./src/drawn/mouth'), realistic = require('./src/realistic/mouth');
function inside(points, x, y) {
    let hit = false;
    for (let i = 0, j = points.length - 1; i < points.length; j = i++) {
        const a = points[i], b = points[j];
        if ((a[1] > y) !== (b[1] > y) && x < (b[0] - a[0]) * (y - a[1]) / (b[1] - a[1]) + a[0]) hit = !hit;
    }
    return hit;
}
const rgb = color => [color.red, color.green, color.blue].map(v => Math.round(v * 255));

module.exports = function checkFidelity(pdg) {
    const port = pdg.gfx.createOffscreenPort(new pdg.Rect(340, 254)), bounds = {x: 0, y: 0, width: 340, height: 254};
    const render = (mouth, id, angle) => { port.clear('black'); mouth.draw(pdg, port, id, angle, bounds); return new pdg.Image(port, true); };
    let views = 0, worstDrawn = 1, worstRealistic = 0;
    try {
        for (const [style, reference] of [['drawn', drawn], ['realistic', realistic]]) {
            const mouth = createMouth({style, tongue: {thProtrusionScale: 1}});
            mouth.prepare(pdg); reference.prepare(pdg);
            for (const angle of mouth.ANGLES) for (const id of Object.keys(mouth.POSES)) {
                const expected = render(reference, id, angle), actual = render(mouth, id, angle);
                const pose = drawn.data.views[angle].poses[id], frame = drawn.headFrame(angle, bounds);
                const tones = new Set(drawn.data.palette.lip.map(hex => [1, 3, 5].map(at => parseInt(hex.slice(at, at + 2), 16)).join(',')));
                let samples = 0, sameTone = 0, error = 0;
                const colors = new Set();
                for (let y = 10; y < 245; ++y) for (let x = 35; x < 310; ++x) {
                    const localX = (x + .5 - frame.x) / frame.scale, localY = (y + .5 - frame.y) / frame.scale;
                    if (!inside(pose.layers[0].points, localX, localY) || inside(pose.opening, localX, localY)) continue;
                    const a = rgb(actual.getPixel(x, y)), e = rgb(expected.getPixel(x, y));
                    if (style === 'drawn') {
                        if (!tones.has(e.join(','))) continue;
                        if (a.every((v, i) => Math.abs(v - e[i]) <= 2)) ++sameTone;
                    } else {
                        if (e[0] < 100 || e[0] < e[1] * 1.2) continue;
                        error += a.reduce((sum, v, i) => sum + Math.abs(v - e[i]), 0) / (3 * 255);
                        colors.add(a.join(','));
                    }
                    ++samples;
                }
                assert(samples > 100, angle + ' ' + id + ': reference supplies a substantial lip region');
                if (style === 'drawn') {
                    const match = sameTone / samples;
                    worstDrawn = Math.min(worstDrawn, match);
                    assert(match > .85, angle + ' ' + id + ': Drawn paint follows the authored regions: ' + match);
                } else {
                    const difference = error / samples;
                    worstRealistic = Math.max(worstRealistic, difference);
                    assert(colors.size > 80, angle + ' ' + id + ': illustrated detail must survive component rendering');
                    assert(difference < .04, angle + ' ' + id + ': Realistic lips retain the original rendering: ' + difference);
                }
                ++views;
            }
        }

        const mouth = createMouth({style: 'realistic'}), scene = new pdg.Scene(); scene.setManual(true);
        try {
            const rig = mouth.createRig(pdg, scene, 'front');
            rig.setPose('P01'); rig.setPose('P09', 1); scene.advance(.25);
            port.clear('black'); rig.draw(port, bounds); const before = new pdg.Image(port, true);
            rig.setPose('P06', 1); port.clear('black'); rig.draw(port, bounds); const after = new pdg.Image(port, true);
            let colors = new Set();
            for (let y = 20; y < 220; y += 2) for (let x = 45; x < 300; x += 2) {
                const a = rgb(before.getPixel(x, y)), b = rgb(after.getPixel(x, y));
                assert(a.every((v, i) => Math.abs(v - b[i]) <= 1), 'Retargeting preserves both the live mesh and its illustrated paint');
                if (a[0] > 100 && a[0] > a[1] * 1.2) colors.add(a.join(','));
            }
            assert(colors.size > 80, 'Realistic in-betweens retain illustrated detail');
            scene.advance(.25); port.clear('black'); rig.draw(port, bounds); const paused = new pdg.Image(port, true);
            port.clear('black'); rig.draw(port, bounds); const repeated = new pdg.Image(port, true);
            for (let y = 20; y < 220; y += 7) for (let x = 45; x < 300; x += 7)
                assert.deepStrictEqual(rgb(paused.getPixel(x, y)), rgb(repeated.getPixel(x, y)), 'Rendering does not advance painted transitions');
        } finally { scene.dispose(); }

        const blue = createMouth({style: 'realistic', upperLip: {baseColor: '#3567b3', shadowColor: '#172b64', highlightColor: '#9ec9ff'}});
        const image = render(blue, 'P07', 'front');
        let tinted = 0;
        for (let y = 30; y < 75; ++y) for (let x = 80; x < 260; ++x) {
            const c = rgb(image.getPixel(x, y)); if (c[2] > c[0] * 1.3 && c[2] > 80) ++tinted;
        }
        assert(tinted > 100, 'Realistic paint honors component color controls');
        const full = render(mouth, 'P07', 'front');
        const noTeeth = render(createMouth({style: 'realistic', upperTeeth: {visible: false}, lowerTeeth: {visible: false}}), 'P07', 'front');
        const enamel = image => {
            let count = 0;
            for (let y = 55; y < 110; ++y) for (let x = 65; x < 275; ++x) {
                const c = rgb(image.getPixel(x, y));
                if (c[0] > 190 && c[1] > 165 && c[2] > 125 && c[0] - c[1] < 35) ++count;
            }
            return count;
        };
        assert(enamel(full) > 100 && enamel(noTeeth) < enamel(full) * .1,
            'Illustrated teeth remain separate from oral and lip paint: ' + enamel(full) + ' visible, ' + enamel(noTeeth) + ' hidden');
        const noTongue = render(createMouth({style: 'realistic', tongue: {visible: false}}), 'P09', 'front');
        let bakedTongue = 0;
        for (let y = 150; y < 180; ++y) for (let x = 140; x < 200; ++x) {
            const c = rgb(noTongue.getPixel(x, y)); if (c[0] > 165 && c[1] > 60 && c[0] > c[1] * 1.3) ++bakedTongue;
        }
        assert(bakedTongue < 10, 'Hiding the tongue removes all tongue paint from the cavity');
        console.log('PASS: ' + views + ' source-art comparisons; Drawn tone agreement >= ' + worstDrawn.toFixed(3) +
            ', Realistic lip error <= ' + worstRealistic.toFixed(3) + '; detailed paused/retargeted morphs and component colors.');
    } finally { pdg.gfx.closeGraphicsPort(port); }
};
