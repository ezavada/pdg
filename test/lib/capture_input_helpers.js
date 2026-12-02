// Capture the shared JavaScript helper descriptors without requiring a window.
// Native action resolution is exercised by input_actions.spec.js; this verifies
// which helper exports the browser transport installs for declaration generation.
'use strict';
const fs=require('fs'),vm=require('vm'),path=require('path');
const root=path.resolve(__dirname,'../..');
const source=fs.readFileSync(path.join(root,'src/bindings/javascript/pdg.js'),'utf8');
const start=source.indexOf('// Named actions resolve'),end=source.indexOf('// @pdg-schema {"name":"InputVector"',start);
const helpers={_inputCommand:function(){throw Error('Descriptor capture must not execute native commands');}};
vm.runInNewContext(source.slice(start,end),{bindings:helpers,module:{exports:helpers}});
const api=require('../../tools/build-interface-metadata').buildApi();
const install=require('../../src/js/interface_metadata').install;
const compact=require('../../tools/typescript/profiles').compact;
for(const runtime of ['browser','ios']){
    install(helpers,api,{runtime,capabilities:{graphics:true,sound:true,network:true}});
    const observed=compact(helpers.getInterfaceMetadata()).exports;
    const file=path.join(root,'types/inventories',runtime+'.json');
    const inventory=JSON.parse(fs.readFileSync(file));
    for(const name of ['getInputManager','InputManager','InputContext','InputSnapshot']){
        if(!observed[name])throw Error('Missing shared helper '+name);
        inventory.exports[name]=observed[name];
    }
    fs.writeFileSync(file,JSON.stringify(inventory,null,2)+'\n');
}
