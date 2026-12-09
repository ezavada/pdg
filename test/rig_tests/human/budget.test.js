// Run: ./test/rigs human/budget
// Reuse the full real-asset ragdoll assertions with Scene ownership and an
// effectively exhausted optional budget. The runner isolates every rig test.
'use strict';
const pdg=require('pdg');
const scene=new pdg.Scene();scene.setPhysicsSolverBudget(.001);
const original=pdg.createSpriteLayer;
pdg.createSpriteLayer=function() {
    pdg.createSpriteLayer=original;
    return scene.createSpriteLayer();
};
// Keep the borrowed Scene alive throughout asynchronous rig playback.
global.budgetRigScene=scene;
require('./ragdoll.test');
