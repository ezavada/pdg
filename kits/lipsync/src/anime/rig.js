'use strict';

function mouth(options) { return require('../component-mouth').createMouth({...options, style: 'anime'}); }
function prepareGeometry(angle, options) { return mouth(options).prepareGeometry(angle).poses; }
function createRig(pdg, scene, angle, options) { return mouth(options).createRig(pdg, scene, angle); }
module.exports = {createRig, prepareGeometry};
