'use strict';
// Compatibility entry point; all maps use the same registration fitter.
const path = require('path');
require('./map-reader/register.cjs').register(
    path.join(__dirname, '../assets/london-1862.json'), process.argv.includes('--check'));
