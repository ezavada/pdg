import assert = require('node:assert/strict');
import pdg = require('pdg');

const native = process.env.PDG_CONSUMER_PROFILE === 'native';
assert.equal(pdg.hasGraphics, native);
assert.equal(process.versions.pdg, '1.3.0');
if (!native) assert.equal(require('pdg/lib/pdg'), pdg);
const position: pdg.Point = new pdg.Point(12, 34);
assert.equal(position.x, 12);
const rig = new pdg.AnimationRig();
rig.createBone('root', {length: 20});
assert.equal(rig.getBoneCount(), 1);
const scene = new pdg.Scene();
try {
    scene.setManual(true);
    scene.advance(0.25);
    assert.equal(scene.getSimulationTime(), 0.25);
    scene.pause();
    scene.advance(0.25);
    assert.equal(scene.getSimulationTime(), 0.25);
} finally { scene.dispose(); }
const writer = new pdg.Serializer();
writer.serialize_uint(42);
const reader = new pdg.Deserializer();
reader.setDataPtr(writer.getDataPtr());
assert.equal(reader.deserialize_uint(), 42);
console.log('PASS: independent ' + (native ? 'native' : 'Node') + ' TypeScript consumer');
