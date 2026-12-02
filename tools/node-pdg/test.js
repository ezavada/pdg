// -----------------------------------------------
// test.js
//
// Smoke tests for pdg node module
//
// Written by Ed Zavada, 2014
// Copyright (c) 2014, Dream Rock Studios, LLC
//
// Permission is hereby granted, free of charge, to any person obtaining a
// copy of this software and associated documentation files (the
// "Software"), to deal in the Software without restriction, including
// without limitation the rights to use, copy, modify, merge, publish,
// distribute, sublicense, and/or sell copies of the Software, and to permit
// persons to whom the Software is furnished to do so, subject to the
// following conditions:
//
// The above copyright notice and this permission notice shall be included
// in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
// OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
// MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
// NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
// DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
// OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
// USE OR OTHER DEALINGS IN THE SOFTWARE.
//
// -----------------------------------------------

var pdg = require('./lib/pdg');  // expected require('pdg') to work but it doesn't for "npm test"
var assert = require('assert')

// Exit in a child process so npm test checks environment teardown as well as
// module initialization. Static sentinels must drop V8 handles before disposal.
const exitCheck = require('child_process').spawnSync(process.execPath, ['-e', `
    const assert = require('assert');
    const flags = require('os').constants.dlopen;
    if (flags && flags.RTLD_NOW !== undefined) {
        // Resolve addon imports immediately, including host-provided OpenSSL.
        require('module')._extensions['.node'] = (module, filename) =>
            process.dlopen(module, filename, flags.RTLD_NOW);
    }
    const pdg = require(${JSON.stringify(require.resolve('./lib/pdg'))});
    const sprite = new pdg.Sprite();
    assert.strictEqual(sprite.rig, pdg.NoRig);
    assert.strictEqual(pdg.NoRig.isPresent(), false);
    const rig = new pdg.AnimationRig();
    rig.createBone('root', {length: 20});
    sprite.setupRig(rig);
    assert.strictEqual(sprite.rig.getBoneCount(), 1);
    sprite.removeRig();
    assert.strictEqual(sprite.rig, pdg.NoRig);
    console.log('PDG initialized and returning normally');
`], {encoding: 'utf8', timeout: 30000});
assert.ifError(exitCheck.error);
assert.strictEqual(exitCheck.signal, null, 'PDG shutdown signal: ' + exitCheck.signal + '\n' + exitCheck.stderr);
assert.strictEqual(exitCheck.status, 0, exitCheck.stdout + exitCheck.stderr);
assert.match(exitCheck.stdout, /PDG initialized and returning normally/);

// module
assert(typeof(pdg) === 'object');
var expectedVersion = require('fs').readFileSync(require('path').join(__dirname, 'VERSION'), 'utf8').trim();
assert.strictEqual(require('./package.json').version, expectedVersion, 'npm package version must match VERSION');
assert.strictEqual(process.versions.pdg, expectedVersion, 'native module version must match VERSION');

// key singleton objects
assert(typeof(pdg.cfg) === 'object');
assert(typeof(pdg.evt) === 'object');
assert(typeof(pdg.fs) === 'object');
assert(typeof(pdg.lm) === 'object');
assert(typeof(pdg.res) === 'object');
assert(typeof(pdg.tm) === 'object');

// all the classes
assert(typeof(pdg.Animated) === 'function');
assert(typeof(pdg.Color) === 'function');
assert(typeof(pdg.ConfigManager) === 'function');
assert(typeof(pdg.CpArbiter) === 'function');
assert(typeof(pdg.CpConstraint) === 'function');
assert(typeof(pdg.CpSpace) === 'function');
assert(typeof(pdg.Deserializer) === 'function');
assert(typeof(pdg.EventEmitter) === 'function');
assert(typeof(pdg.EventManager) === 'function');
assert(typeof(pdg.FileManager) === 'function');
assert(typeof(pdg.IAnimationHelper) === 'function');
assert(typeof(pdg.IEventHandler) === 'function');
assert(typeof(pdg.ISerializable) === 'function');
assert(typeof(pdg.Image) === 'function');
assert(typeof(pdg.ImageStrip) === 'function');
assert(typeof(pdg.LogManager) === 'function');
assert(typeof(pdg.MemBlock) === 'function');
assert(typeof(pdg.NetClient) === 'function');
assert(typeof(pdg.NetConnection) === 'function');
assert(typeof(pdg.NetServer) === 'function');
assert(typeof(pdg.Offset) === 'function');
assert(typeof(pdg.Point) === 'function');
assert(typeof(pdg.Polygon) === 'function');
assert(typeof(pdg.Quad) === 'function');
assert(typeof(pdg.Rect) === 'function');
assert(typeof(pdg.ResourceManager) === 'function');
assert(typeof(pdg.RotatedRect) === 'function');
assert(typeof(pdg.Serializer) === 'function');
assert(typeof(pdg.Sprite) === 'function');
assert(typeof(pdg.SpriteLayer) === 'function');
assert(typeof(pdg.Spline) === 'function');
assert(typeof(pdg.TileLayer) === 'function');
assert(typeof(pdg.TimerManager) === 'function');
assert(typeof(pdg.Vector) === 'function');

if (process.versions['chipmunk']) {
	console.log('Physics: Chipmunk '+process.versions['chipmunk']);
} else {
	console.log('Physics: built-in (limited)');
}
console.log('pdg: '+process.versions['pdg']);
console.log('ok');
