'use strict';
const fs = require('fs');
const path = require('path');
const {execFileSync} = require('child_process');
const {parameterDocumentationType} = require('../api-contracts');
const root = path.resolve(__dirname,'../..');
const normalize = value => String(value || "").replace(/pdg::/g,'').replace(/\s+/g,'').replace(/^(number(?:int|uint)?|int|uint|double|float|long|unsignedint)$/,'number').replace(/^object/,'');
function importProse(api, xml, output) {
    const data = JSON.parse(execFileSync(process.env.PDG_DOCS_PYTHON || (process.platform === 'win32' ? 'python' : 'python3'),[path.join(__dirname,'doxygen.py'),xml],{encoding:'utf8',maxBuffer:32*1024*1024}));
    const prose = {}, report = {matched:[],missing:[],ambiguous:[],unused:[]};
    const used = new Set();
    function visit(items,owner) {
        for (const member of items) {
            if (member.interface) { visit(member.interface,member.name); continue; }
            if (!member.params) continue;
            const name = (owner ? owner+'.' : '')+member.name;
            const variants = Array.isArray(member.params[0]) ? member.params : [member.params];
            for (const params of variants) {
                const key = require('./generate').signatureKey(name,params);
                const candidatesFor = target => data.members.filter(m=>m.name===target && m.params.length===params.length && m.params.every((p,i)=>p.name===params[i].name));
                let candidates = candidatesFor(name);
                if (!candidates.length && member.inherited_from) candidates = candidatesFor(member.inherited_from+'.'+member.name);
                const exact = candidates.filter(m=>m.params.every((p,i)=>normalize(p.type)===normalize(parameterDocumentationType(params[i],api.schemas) || params[i].type)));
                const matches = exact.length ? exact : candidates;
                if (matches.length > 1) { report.ambiguous.push(key); continue; }
                if (!matches.length || !matches[0].prose) { report.missing.push(key); continue; }
                used.add(matches[0].id); prose[key] = matches[0].prose; report.matched.push(key);
            }
        }
    }
    visit(api.interface,'');
    prose.schemas = Object.fromEntries(data.compounds.filter(item=>api.schemas[item.name] && item.prose).map(item=>[item.name,item.prose]));
    report.unused = data.members.filter(m=>m.prose && !used.has(m.id)).map(m=>m.name+'('+m.params.map(p=>p.name).join(',')+')');
    fs.mkdirSync(output,{recursive:true});
    fs.writeFileSync(path.join(output,'prose-coverage.json'),JSON.stringify(report,null,2)+'\n');
    if (report.ambiguous.length) throw Error('Ambiguous Doxygen overloads: '+report.ambiguous.join(', '));
    console.log('Imported Doxygen prose: '+report.matched.length+' overloads; '+report.missing.length+' without matching extended prose (see prose-coverage.json).');
    return prose;
}
function xml(output) {
    fs.mkdirSync(output,{recursive:true});
    const config = fs.readFileSync(path.join(root,'docs/javascript/Doxyfile'),'utf8')+'\n'+
        'GENERATE_TAGFILE = '+JSON.stringify(path.join(output,'references.xml'))+'\nOUTPUT_DIRECTORY = '+JSON.stringify(output)+'\nGENERATE_HTML = NO\nGENERATE_LATEX = NO\nGENERATE_MAN = NO\nGENERATE_XML = YES\nXML_PROGRAMLISTING = NO\nQUIET = YES\nWARN_LOGFILE = '+JSON.stringify(path.join(output,'warnings.log'))+'\n';
    const file = path.join(output,'Doxyfile'); fs.writeFileSync(file,config);
    execFileSync('doxygen',[file],{cwd:path.join(root,'docs/javascript'),stdio:['ignore','ignore','inherit']});
    return path.join(output,'xml');
}
module.exports = {importProse,xml};
