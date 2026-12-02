import pdg = require('../../types');
import native = require('../../types/native');
import browser = require('../../types/browser');
import node = require('../../types/node');
import ios = require('../../types/ios');

const source = new pdg.AnimationRig();
source.createBone('root', {length: 40}).createBone('arm', {parent: 'root', x: 40, length: 25});
const sprite = new pdg.Sprite();
const rig: pdg.AnimationRig = sprite.setupRig(source);
const associated: pdg.AnimationRig = sprite.rig;
const present: boolean = sprite.rig.isPresent();
const noRig: pdg.AnimationRig = pdg.NoRig;
const definition: pdg.RigBoneDefinition = rig.getBoneDefinition('arm');
const position: number = definition.x;
const parent: string | null = definition.parent;
const copy: pdg.AnimationRig = rig.clone();
sprite.setupRig();
sprite.setupRig(pdg.NoRig);
sprite.removeRig();
new pdg.Serializer().serialize_obj(source);
// @ts-expect-error Association is read-only; use setupRig().
sprite.rig = source;
// @ts-expect-error Parent is a definition name, not a runtime Bone handle.
source.createBone('bad', {parent: sprite.getBone('arm')});
// @ts-expect-error Reference positions are numeric.
source.setBoneDefinition('arm', {x: 'wrong'});
new native.Sprite().setupRig(new native.AnimationRig()).createBone('root');
new browser.Sprite().setupRig(new browser.AnimationRig()).createBone('root');
new node.Sprite().setupRig(new node.AnimationRig()).createBone('root');
new ios.Sprite().setupRig(new ios.AnimationRig()).createBone('root');
