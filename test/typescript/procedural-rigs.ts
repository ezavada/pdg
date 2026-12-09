import pdg = require('../../types');
import native = require('../../types/native');
import browser = require('../../types/browser');
import node = require('../../types/node');
import ios = require('../../types/ios');

const sprite = new pdg.Sprite().createRig();
const root: pdg.Bone = sprite.createBone('root', {length: 40});
sprite.createBone('arm', {parent: root, x: 40, length: 25});
sprite.setBoneDefinition('arm', {parent: 'root', x: 40, rotation: .1, length: 25});
const asset: pdg.Sprite = sprite.createRigAsset();
const procedural: boolean = asset.hasProceduralRig();
sprite.removeBone('arm', true);
// @ts-expect-error Parent must be a name, Bone or null.
sprite.createBone('bad', {parent: 42});
// @ts-expect-error Length is numeric.
sprite.createBone('bad', {length: 'long'});
new native.Sprite().createRig().createBone('root', {length: 20});
new browser.Sprite().createRig().createBone('root', {length: 20});
new node.Sprite().createRig().createBone('root', {length: 20});
new ios.Sprite().createRig().createBone('root', {length: 20});
