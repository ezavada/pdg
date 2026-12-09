const assert=require('node:assert/strict');
const {createTransitionTemplate,transformMask,normalizeMask}=require('../dist/tilegrid/src/transitions.js');
const {packCells,unpackChunk,encodePackedMap,decodePackedMap}=require('../dist/hexgrid/src/packing.js');
for(const topology of ['square-edges','square-blob','hex'])for(const symmetry of ['none','rotation','flip','rotation-flip'])for(const pointy of [true,false]){
 const t=createTransitionTemplate(topology,symmetry,pointy);t.lookup.forEach((v,mask)=>{assert.equal(transformMask(t.masks[v.index],topology,v.rotation,v.flipH,v.flipV,pointy),normalizeMask(mask,topology));assert.equal(v.word&63,v.index);});
 if(symmetry==='none')assert.equal(t.masks.length,topology==='square-edges'?16:topology==='square-blob'?47:64);
 if(topology==='hex'&&symmetry==='rotation')assert.equal(t.masks.length,14);
 if(topology==='hex'&&symmetry==='rotation-flip')assert.equal(t.masks.length,13);
}
const input=[{q:-1,r:-33,word:0},{q:-32,r:-32,word:65535},...Array.from({length:1024},(_,i)=>({q:i%32,r:Math.floor(i/32),word:17}))];
assert.deepEqual(packCells(input).flatMap(unpackChunk).sort((a,b)=>a.q-b.q||a.r-b.r),input.sort((a,b)=>a.q-b.q||a.r-b.r));
assert.equal(packCells(Array.from({length:1024},(_,i)=>({q:i%32,r:Math.floor(i/32),word:0})))[0].data.length,6);
assert.throws(()=>unpackChunk({q:0,r:0,codec:'rle',data:new Uint8Array([0,0,0,0,1,0])}));
console.log('PASS: exhaustive transition masks/symmetries and packed chunk round trips');

assert.deepEqual(decodePackedMap(encodePackedMap(input)).sort((a,b)=>a.q-b.q||a.r-b.r),input);
const {HexMap}=require('../dist/hexgrid/src/map.js');const map=new HexMap();map.set(-1,-1,0);map.set(0,0,65535);const restored=HexMap.load(map.save());assert.equal(restored.get(-1,-1),0);assert.equal(restored.get(0,0),65535);assert.equal(restored.get(1,1),undefined);restored.delete(-1,-1);assert.equal(restored.get(-1,-1),undefined);
// Shared-edge coverage is identical from both sides, even at concave corners.
const {edgeCoverage}=require('../dist/tilegrid/src/transitions.js');
const sqDirs=[[1,0],[1,1],[0,1],[-1,1],[-1,0],[-1,-1],[0,-1],[1,-1]];
const sqSites=[];for(let y=-1;y<=1;++y)for(let x=-1;x<=2;++x)if(!(y===0&&(x===0||x===1)))sqSites.push([x,y]);
for(let bits=0;bits<2**sqSites.length;++bits){const land=new Set(['0,0','1,0']);sqSites.forEach(([x,y],i)=>{if(bits&(1<<i))land.add(`${x},${y}`);});const mask=x=>sqDirs.reduce((m,[dx,dy],i)=>m|(land.has(`${x+dx},${dy}`)?1<<i:0),0);const a=edgeCoverage(mask(0),'square-blob',0),b=edgeCoverage(mask(1),'square-blob',2);assert.deepEqual(a,[1-b[1],1-b[0]]);}
for(let a=0;a<64;++a)for(let b=0;b<64;++b)if((a&1)&&(b&8)&&!!(a&32)===!!(b&16)&&!!(a&2)===!!(b&4)){const x=edgeCoverage(a,'hex',0),y=edgeCoverage(b,'hex',3);assert.deepEqual(x,[1-y[1],1-y[0]]);}
console.log('PASS: exhaustive square/hex shared-edge coverage');
const {autotile}=require('../dist/tilegrid/src/autotile.js');
const foreground=autotile([{q:0,r:0,userData:31},{q:1,r:0,userData:7}],createTransitionTemplate('hex','rotation-flip'));
assert.equal((foreground[0].word>>6)&31,31);assert.equal((foreground[1].word>>6)&31,7);
const uploaded=[];map.upload({clearGrid(){uploaded.length=0;},loadGridChunk(q,r,data){uploaded.push({q,r,codec:'raw',data});}});assert.deepEqual(uploaded.flatMap(unpackChunk).sort((a,b)=>a.q-b.q||a.r-b.r),[...map.cells()].sort((a,b)=>a.q-b.q||a.r-b.r));
