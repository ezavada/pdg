'use strict';
// Called by demo.js --smoke, using real PDG offscreen rendering/readback.
const assert = require('assert');
const fs = require('fs');

function writePreview(pdg, port, filename, width, height) {
    const image = new pdg.Image(port), pixels = Buffer.alloc(width * height * 3);
    for (let y = 0, at = 0; y < height; ++y) for (let x = 0; x < width; ++x) {
        const c = image.getPixel(x, y);
        pixels[at++] = Math.round(c.red * 255); pixels[at++] = Math.round(c.green * 255); pixels[at++] = Math.round(c.blue * 255);
    }
    fs.writeFileSync(filename, Buffer.concat([Buffer.from('P6\n' + width + ' ' + height + '\n255\n'), pixels]));
}

module.exports = function checkMouth(pdg, capturePrefix, mouth = require('./src/mouths').load('realistic')) {
    const port = pdg.gfx.createOffscreenPort(new pdg.Rect(340, 254));
    const colorAt = (image, x, y) => {
        const c = image.getPixel(x, y); return [c.red, c.green, c.blue, c.alpha];
    };
    const close = (a, b) => a.every((v, i) => Math.abs(v - b[i]) < .015);
    let views = 0;
    try {
        for (const angle of mouth.ANGLES) {
            const teeth = [];
            const frame = mouth.headFrame(angle, {x: 0, y: 0, width: 340, height: 254});
            const probes = [];
            for (let x = -90; x <= 20; x += 5) for (let y = -24; y <= -6; y += 3)
                probes.push([Math.round(frame.x + x * frame.scale), Math.round(frame.y + y * frame.scale)]);
            for (const id of Object.keys(mouth.POSES)) {
                port.clear('black');
                mouth.draw(pdg, port, id, angle, {x: 0, y: 0, width: 340, height: 254});
                const image = new pdg.Image(port);
                for (const [x, y] of [[20, 20], [320, 20], [20, 126], [320, 126], [20, 230], [320, 230], [170, 250], [330, 180]])
                    assert(close(colorAt(image, x, y), [0, 0, 0, 1]), angle + ' ' + id + ': mouth surround must be black');
                if (['P07', 'P08', 'P09'].includes(id)) teeth.push(probes.map(([x, y]) => colorAt(image, x, y)));
                if ((mouth.componentBased || mouth.data) && ['P08', 'P09'].includes(id)) {
                    const lower = mouth.geometry(id, angle).lowerTeeth.flat();
                    const left = Math.floor(frame.x + Math.min(...lower.map(p => p.x)) * frame.scale);
                    const right = Math.ceil(frame.x + Math.max(...lower.map(p => p.x)) * frame.scale);
                    const top = Math.floor(frame.y + Math.min(...lower.map(p => p.y)) * frame.scale);
                    const bottom = Math.ceil(frame.y + Math.max(...lower.map(p => p.y)) * frame.scale);
                    let enamel = 0;
                    for (let y = top; y <= bottom; ++y) for (let x = left; x <= right; ++x) {
                        const c = colorAt(image, x, y);
                        if (c[0] > .75 && c[1] > .65 && c[2] > .5 && c[0] - c[1] < .15) ++enamel;
                    }
                    assert(enamel >= 10, angle + ' ' + id + ': lower enamel must survive simplification');
                }
                if (mouth.componentBased && id === 'P03' && mouth.options.tongue.visible && mouth.options.tongue.thProtrusionScale > 0) {
                    const pose = mouth.prepareGeometry(angle).poses.P03, tip = pose.surfaces['tongue.tip'];
                    const colors = ['base', 'shadow', 'highlight'].map(role => pose.shapes['tongue.tip.' + role])
                        .filter(shape => shape.opacity > 0).map(shape => [1, 3, 5].map(at => parseInt(shape.color.slice(at, at + 2), 16) / 255));
                    let painted = 0;
                    for (const u of [.15, .3, .45, .6]) for (const v of [.4, .6]) {
                        const point = require('./src/mouth-components').mapSurface(tip, [u, v]);
                        const c = colorAt(image, Math.round(frame.x + point[0] * mouth.options.widthScale * frame.scale),
                            Math.round(frame.y + point[1] * frame.scale));
                        if (mouth.options.tongue.asset === 'realistic'
                            ? c[0] > .3 && c[0] > c[1] * 1.2 && c[0] > c[2] * 1.1
                            : colors.some(rgb => close(c.slice(0, 3), rgb))) ++painted;
                    }
                    assert(painted > 0, angle + ': the TH tip retains its own tongue material inside its ink outline');
                }
                ++views;
            }
            const stable = probes.filter((_, i) => teeth.every(row => row[i][0] > .75 && row[i][1] > .65 && row[i][2] > .5 && close(row[i], teeth[0][i])));
            assert(stable.length >= 3, angle + ': fixed upper incisor pixels must remain stable across jaw openings');
        }
        // Visual captures use precisely the same renderer as the application.
        if (capturePrefix) {
            for (let page = 0; page < 2; ++page) {
                const sheet = pdg.gfx.createOffscreenPort(new pdg.Rect(1080, 1704));
                try {
                    sheet.clear('#101722');
                    for (let row = 0; row < 6; ++row) for (let col = 0; col < 3; ++col) {
                        const id = 'P' + String(page * 6 + row + 1).padStart(2, '0');
                        const x = col * 360 + 10, y = row * 284;
                        sheet.drawText(id + ' / ' + mouth.ANGLES[col], new pdg.Point(x, y + 20),
                            new pdg.Attributes().textSize(14).fillColor('#e6edf5'));
                        mouth.draw(pdg, sheet, id, mouth.ANGLES[col], {x, y: y + 26, width: 340, height: 254}, true);
                    }
                    writePreview(pdg, sheet, capturePrefix + '-' + (page + 1) + '.ppm', 1080, 1704);
                } finally { pdg.gfx.closeGraphicsPort(sheet); }
            }
            const reference = pdg.gfx.createOffscreenPort(new pdg.Rect(1080, 320));
            try {
                reference.clear('#101722');
                for (let i = 0; i < 3; ++i) {
                    const x = i * 360 + 10;
                    reference.drawText(mouth.ANGLES[i] + ' / CANONICAL TEETH', new pdg.Point(x, 24),
                        new pdg.Attributes().textSize(14).fillColor('white'));
                    mouth.drawDentalReference(pdg, reference, mouth.ANGLES[i], {x, y: 40, width: 340, height: 254});
                }
                writePreview(pdg, reference, capturePrefix + '-teeth.ppm', 1080, 320);
            } finally { pdg.gfx.closeGraphicsPort(reference); }
        }
    } finally { pdg.gfx.closeGraphicsPort(port); }
    console.log('PASS: ' + views + ' PDG mouth views; black surrounds and fixed upper incisor pixels across jaw openings.');
};
