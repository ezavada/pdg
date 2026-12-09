'use strict';

const assert = require('assert');
const {createMouth} = require('./src/mouths');

module.exports = function checkPublication(pdg) {
    const port = pdg.gfx.createOffscreenPort(new pdg.Rect(340, 254));
    const bounds = {x: 0, y: 0, width: 340, height: 254};
    const rgba = color => [color.red, color.green, color.blue, color.alpha];
    const near = (actual, expected, label) => assert(actual.every((v, i) => Math.abs(v - expected[i]) < .03),
        label + ': ' + actual + ' != ' + expected);
    const snapshot = () => new pdg.Image(port, true);
    let views = 0;
    try {
        for (const style of ['drawn', 'anime', 'realistic', 'cartoon']) {
            const mouth = createMouth({style}), scene = new pdg.Scene(); scene.setManual(true);
            try {
                for (const angle of mouth.ANGLES) {
                    const rig = mouth.createRig(pdg, scene, angle);
                    for (const pose of ['P01', 'P03', 'P09']) {
                        rig.setPose(pose); port.clear(); rig.draw(port, bounds); const clear = snapshot();
                        for (const [x, y] of [[1, 1], [338, 1], [1, 252], [338, 252]])
                            near(rgba(clear.getPixel(x, y)), [0, 0, 0, 0], style + '/' + angle + ': transparent surround');
                        const background = [.12, .55, .32, .6];
                        port.clear(new pdg.Color(...background));
                        rig.draw(port, bounds, false, .5); const over = snapshot();
                        let painted = 0;
                        for (let y = 15; y < 235; y += 13) for (let x = 20; x < 320; x += 13) {
                            const source = rgba(clear.getPixel(x, y)), alpha = source[3] * .5;
                            const outputAlpha = alpha + background[3] * (1 - alpha);
                            const expected = source.slice(0, 3).map((v, i) =>
                                (v * alpha + background[i] * background[3] * (1 - alpha)) / outputAlpha).concat(outputAlpha);
                            near(rgba(over.getPixel(x, y)), expected, 'Straight-alpha source-over preserves the caller background');
                            if (source[3] > .9) ++painted;
                        }
                        if (!painted) {
                            for (let y = 0; y < 254 && !painted; ++y) for (let x = 0; x < 340; ++x)
                                if (clear.getPixel(x, y).alpha > .9) { ++painted; break; }
                        }
                        assert(painted > 0, style + '/' + angle + '/' + pose + ': transparent rendering retains visible mouth artwork');
                    }
                    const endpoint = id => { port.clear(); mouth.draw(pdg, port, id, angle, bounds); return snapshot(); };
                    const a = endpoint('P01'), b = endpoint('P09');
                    port.clear(); mouth.draw(pdg, port, {P01: .35, P09: .65}, angle, bounds); const mixed = snapshot();
                    for (let y = 19; y < 235; y += 11) for (let x = 23; x < 320; x += 11) {
                        const p = rgba(a.getPixel(x, y)), q = rgba(b.getPixel(x, y));
                        const alpha = p[3] * .35 + q[3] * .65;
                        const expected = p.slice(0, 3).map((v, i) => alpha ? (v * p[3] * .35 + q[i] * q[3] * .65) / alpha : 0).concat(alpha);
                        near(rgba(mixed.getPixel(x, y)), expected, style + ': dissolve weights premultiplied colors and alpha together');
                    }
                    rig.setPose('P01'); rig.setPose('P03', 1); scene.advance(.25);
                    port.clear(); rig.draw(port, bounds); near(rgba(snapshot().getPixel(1, 1)), [0, 0, 0, 0], 'Tween surround');
                    rig.dispose(); rig.dispose();
                    assert(rig.disposed && rig.drawing.empty() && rig.controllers.size === 0);
                    assert.throws(() => rig.setPose('P01'), /disposed/);
                    ++views;
                }
                const survivor = mouth.createRig(pdg, scene, 'front');
                scene.dispose(); mouth.dispose(); mouth.dispose();
                assert(survivor.disposed && survivor.drawing.empty());
                assert.throws(() => mouth.draw(pdg, port, 'P01', 'front', bounds), /disposed/);
            } finally { mouth.dispose(); scene.dispose(); }
        }
        const black = createMouth({upperLip: {baseColor: '#000000', shadowStrength: 0, highlightStrength: 0}});
        try {
            port.clear(); black.draw(pdg, port, 'P07', 'front', bounds); const image = snapshot();
            let opaqueBlack = 0;
            for (let y = 35; y < 70; ++y) for (let x = 110; x < 230; ++x) {
                const c = rgba(image.getPixel(x, y)); if (c[3] > .99 && c.slice(0, 3).every(v => v < .01)) ++opaqueBlack;
            }
            assert(opaqueBlack > 20, 'Actual black lip paint remains opaque; transparency is a geometric mask, not a color key');
        } finally { black.dispose(); }
        console.log('PASS: ' + views + ' style/view transparency, colored-background compositing, weighted dissolves, tween masks and deterministic rig/mouth disposal.');
    } finally { pdg.gfx.closeGraphicsPort(port); }
};
