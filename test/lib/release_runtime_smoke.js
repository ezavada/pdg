// Standalone consumer: also run this after extracting a native release ZIP.
'use strict';
const assert = require('assert');
const fs = require('fs');
const path = require('path');
const os = require('os');
const pdg = require('pdg');
assert(Number(process.versions.node.split('.')[0]) >= 26, 'Native release requires Node 26+');
assert.strictEqual(typeof Temporal, 'object', 'Native release must include Temporal');
assert.strictEqual(Temporal.PlainDate.from('2000-01-01').add({days:1}).toString(), '2000-01-02');
const executableDir = path.dirname(process.execPath);
const packageDir = path.basename(executableDir) === 'MacOS' && path.basename(path.dirname(executableDir)) === 'Contents'
    ? path.resolve(executableDir, '../../..') : executableDir;
const packageVersion = fs.readFileSync(path.join(packageDir, 'VERSION'), 'utf8').trim();
assert.strictEqual(process.versions.pdg, packageVersion, 'Packaged runtime version must match VERSION');
assert(pdg.hasGraphics && pdg.hasSound && pdg.hasNetwork,
    'Native release requires graphics, sound and networking');
const rig = new pdg.AnimationRig();
rig.createBone('root', {length: 10});
assert.strictEqual(rig.getBoneDefinition('root').length, 10);
const polygon = size => new pdg.Polygon([
    new pdg.Point(0, 0), new pdg.Point(size, 0), new pdg.Point(size, size)
]);
const drawing = pdg.createDrawing();
const controller = drawing.addPolygon(polygon(10), new pdg.Attributes()).animator;
const scene = new pdg.Scene();
try {
    scene.setManual(true);
    scene.addAnimated(controller);
    controller.morph(polygon(30), 1, pdg.linearTween);
    scene.advance(0.25);
    assert(Math.abs(controller.getPolygon().getPoint(1).x - 15) < 0.0001);
    // Exercise the portable PCM backend; null is only an introspection object
    // and uses the legacy DirectShow implementation on Windows.
    const temporary = fs.mkdtempSync(path.join(os.tmpdir(), 'pdg-release-audio-'));
    const filename = path.join(temporary, 'silence.wav');
    const wave = Buffer.alloc(44 + 480 * 2);
    wave.write('RIFF', 0); wave.writeUInt32LE(wave.length - 8, 4);
    wave.write('WAVEfmt ', 8); wave.writeUInt32LE(16, 16);
    wave.writeUInt16LE(1, 20); wave.writeUInt16LE(1, 22);
    wave.writeUInt32LE(48000, 24); wave.writeUInt32LE(96000, 28);
    wave.writeUInt16LE(2, 32); wave.writeUInt16LE(16, 34);
    wave.write('data', 36); wave.writeUInt32LE(wave.length - 44, 40);
    fs.writeFileSync(filename, wave);
    try {
        const sound = new pdg.Sound(filename);
        sound.setPlaybackRate(2);
        assert.strictEqual(sound.getPlaybackRate(), 2);
        sound.stop();
    } finally {
        fs.unlinkSync(filename);
        fs.rmdirSync(temporary);
    }
} finally {
    scene.dispose();
}
console.log('PASS: native release capabilities, rig assets, element animation and sound controls');
process.exit(0);
