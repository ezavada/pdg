'use strict';
const {MapDrawing} = require('./map-drawing');
module.exports = {MapDrawing, ...require('./camera'), ...require('./atlas'), ...require('./interaction'),
    projection: require('./projection')};
