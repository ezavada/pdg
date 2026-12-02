'use strict';

const assert = require('node:assert/strict');
const fs = require('node:fs');
const path = require('node:path');
const os = require('node:os');
const {spawnSync} = require('node:child_process');
const crypto = require('node:crypto');

if (!global.gc) {
    const child = spawnSync(process.execPath, ['--expose-gc', __filename], {stdio: 'inherit'});
    if (child.error) throw child.error;
    process.exit(child.status === null ? 1 : child.status);
}

async function main() {
    const {createMouth} = require('./src/mouths');
    const {toothTexture, release} = require('./src/realistic/component-paint');
    class Attributes { fillColor() { return this; } lineStyle() { return this; } subsection() { return this; } }
    class Value { constructor(...args) { this.args = args; } }
    const port = {clear() {}, drawPolygon() {}, drawImage() {}};
    const images = [];
    const pdg = {Attributes, Rect: Value, Point: Value, Polygon: Value, lineStyle_None: 0,
        Image: class { constructor() { images.push(new WeakRef(this)); } },
        gfx: {createOffscreenPort() { return port; }, closeGraphicsPort() {}}};
    const points = createMouth().prepareGeometry('front').upperTeeth.find(t => t.visible).sourcePoints;
    function character(index) {
        const mouth = createMouth({style: 'realistic', upperTeeth: {baseColor: '#' + (0x100000 + index).toString(16)}});
        toothTexture(pdg, 'front', 'upper', points, mouth.options.upperTeeth);
        return mouth;
    }
    for (let i = 0; i < 50; ++i) character(i);
    for (let i = 0; i < 3; ++i) {
        await new Promise(setImmediate); global.gc();
    }
    assert(images.length >= 50, 'The regression exercises distinct palette textures');
    assert.equal(images.filter(ref => ref.deref()).length, 0, 'Dropped characters release cached images while PDG remains alive');
    const retained = character(99);
    release(pdg, retained.options);
    for (let i = 0; i < 3; ++i) { await new Promise(setImmediate); global.gc(); }
    assert.equal(images.filter(ref => ref.deref()).length, 0, 'Explicit release works while the settings still exist');
    assert.equal(retained.options.style, 'realistic');
    const closed = createMouth(); closed.dispose(); closed.dispose();
    assert(closed.disposed); assert.throws(() => closed.prepareGeometry('front'), /disposed/);

    const root = __dirname, temporary = fs.mkdtempSync(path.join(os.tmpdir(), 'pdg-lipsync-chart-'));
    try {
        fs.copyFileSync(path.join(root, 'build-chart.py'), path.join(temporary, 'build-chart.py'));
        fs.copyFileSync(path.join(root, 'atlas-layout.json'), path.join(temporary, 'atlas-layout.json'));
        fs.cpSync(path.join(root, 'poses'), path.join(temporary, 'poses'), {recursive: true});
        for (const angle of ['front', '45deg', 'side'])
            fs.copyFileSync(path.join(root, 'mouth-atlas-' + angle + '.png'), path.join(temporary, 'mouth-atlas-' + angle + '.png'));
        const generated = spawnSync(process.env.PYTHON || (process.platform === 'win32' ? 'python' : 'python3'),
            [path.join(temporary, 'build-chart.py')], {encoding: 'utf8'});
        if (generated.error) throw generated.error;
        assert.equal(generated.status, 0, generated.stderr);
        for (const file of ['ipa-viseme-map.json', 'ipa-viseme-map.csv', 'ipa-viseme-chart.html'])
            assert.deepEqual(fs.readFileSync(path.join(temporary, file)), fs.readFileSync(path.join(root, file)), file + ' is shipped and reproducible');
    } finally { fs.rmSync(temporary, {recursive: true, force: true}); }
    const provenance = JSON.parse(fs.readFileSync(path.join(root, 'asset-provenance.json'), 'utf8'));
    assert.equal(provenance.version, 1);
    assert.equal(provenance.recordings.length, 3);
    for (const entry of provenance.recordings) {
        for (const record of [entry, entry.phonemeInput]) {
            const hash = crypto.createHash('sha256').update(fs.readFileSync(path.join(root, record.file))).digest('hex');
            assert.equal(hash, record.sha256, record.file + ' provenance identifies the distributed bytes');
        }
        assert.equal(entry.generation.modelFamily, 'Kokoro');
        assert(entry.generation.recordStatus.length > 0, 'Missing original settings must be disclosed');
    }
    console.log('PASS: palette images are collectible and explicitly releasable; mouth disposal and shipped chart/CSV regeneration.');
}
main().catch(error => { console.error(error); process.exitCode = 1; });
