'use strict';
const fs = require('fs');
const path = require('path');
const {generate} = require('./generate');
const {project} = require('../../src/js/interface_metadata');
const root = path.resolve(__dirname, '../..');
function compact(api) {
    const exports = {};
    for (const item of api.interface) exports[item.name] = item.type === 'class'
        ? {members:item.interface.map(member=>member.name).sort()}
        : Object.hasOwn(item,'value') ? {value:item.value} : {};
    return {runtime_profile:api.runtime_profile, exports};
}
function inventory(manifest) {
    const api = require('../build-interface-metadata').buildApi();
    api.runtime_profile = manifest.runtime_profile;
    api.interface = api.interface.filter(item=>Object.hasOwn(manifest.exports,item.name) && !item.internal &&
        (!item.runtimes || item.runtimes.includes(manifest.runtime_profile.runtime)));
    for (const item of api.interface) {
        const captured = manifest.exports[item.name];
        if (item.type === 'class') item.interface = item.interface.filter(member=>captured.members.includes(member.name) && !member.internal);
        else if (Object.hasOwn(captured,'value')) item.value = captured.value;
        else delete item.value;
    }
    return project(api);
}
function render(api) {
    const host = api.interface.filter(item=>item.scope === 'host');
    api.interface = api.interface.filter(item=>item.scope !== 'host');
    const result = generate(api);
    if (result.report.deferred.length) throw Error('Incomplete '+api.runtime_profile.runtime+' contracts: '+JSON.stringify(result.report.deferred));
    result.report.profile = api.runtime_profile.capabilities.graphics ? 'gui' : 'headless';
    result.report.unavailableMembers = api.unavailable_members;
    const hostResult = generate({...api,interface:host,schemas:{}});
    const hostBody = hostResult.text.split('declare namespace pdg {\n')[1].split('\n}\nexport = pdg;')[0];
    return {'index.d.ts':result.text,'coverage.json':JSON.stringify(result.report,null,2)+'\n',
        'host.d.ts':'// Generated host utility augmentation. Import explicitly to opt in.\nimport "./index";\ndeclare module "./index" {\n'+hostBody+'\n}\n'};
}
function run(check = false, runtimes = ['native','node','browser','ios']) {
    for (const runtime of runtimes) {
        const input = path.join(root,'types/inventories',runtime+'.json');
        const api = inventory(JSON.parse(fs.readFileSync(input,'utf8')));
        const files = render(api);
        const output = path.join(root,'types',runtime);
        for (const [name,content] of Object.entries(files)) {
            if (check) { if (fs.readFileSync(path.join(output,name),'utf8').replace(/\r\n/g,'\n') !== content) throw Error('Stale '+runtime+' '+name); }
            else { fs.mkdirSync(output,{recursive:true}); fs.writeFileSync(path.join(output,name),content); }
        }
        console.log((check?'Checked':'Generated')+' '+runtime+' '+JSON.parse(files['coverage.json']).profile+': '+JSON.parse(files['coverage.json']).emittedSignaturesAndProperties+' signatures/properties');
    }
}
module.exports = {compact, inventory, render, run};
if (require.main === module) {
    if (process.argv[2] === '--capture') {
        const api = JSON.parse(fs.readFileSync(process.argv[3],'utf8'));
        const output = path.join(root,'types/inventories',api.runtime_profile.runtime+'.json');
        fs.mkdirSync(path.dirname(output),{recursive:true});
        fs.writeFileSync(output,JSON.stringify(compact(api),null,2)+'\n');
    } else run(process.argv.includes('--check'));
}
