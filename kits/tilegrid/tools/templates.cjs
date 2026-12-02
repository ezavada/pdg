const fs=require('node:fs'),path=require('node:path');
const {createTransitionTemplate,templateSvg}=require('../dist/tilegrid/src/transitions.js');
const output=process.argv[2]||'/private/tmp/pdg-transition-templates';fs.mkdirSync(output,{recursive:true});
for(const topology of ['square-edges','square-blob','hex'])for(const symmetry of ['none','rotation','flip','rotation-flip'])for(const pointy of topology==='hex'?[true,false]:[true]){
 const t=createTransitionTemplate(topology,symmetry,pointy),name=`${topology}-${symmetry}${topology==='hex'?(pointy?'-pointy':'-flat'):''}`;
 fs.writeFileSync(path.join(output,name+'-guide.svg'),templateSvg(t));fs.writeFileSync(path.join(output,name+'-sheet.svg'),templateSvg(t,128,false));fs.writeFileSync(path.join(output,name+'.json'),JSON.stringify(t,null,2)+'\n');console.log(name+': '+t.masks.length+' slots');
}
