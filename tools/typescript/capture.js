'use strict';
// Run with the target PDG host after initialization. The output contains only
// descriptor checks and source contracts, never results from calling getters.
var pdg = require('pdg');
var fs = require('fs');
var args = pdg.argv || process.argv;
var output = args[args.length - 1];
if (!/\.json$/.test(output)) throw Error('Usage: pdg tools/typescript/capture.js output.json');
var path = require('path');
var profile = pdg.getInterfaceMetadata().runtime_profile;
require(path.resolve(__dirname,'../../src/js/interface_metadata')).install(
    pdg, require(path.resolve(__dirname,'../../src/js/interface_metadata_data')), profile);
var api = pdg.getInterfaceMetadata();
fs.writeFileSync(output, JSON.stringify(api, null, 2) + '\n');
pdg.quit();
