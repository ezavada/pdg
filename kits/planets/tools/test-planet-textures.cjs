'use strict';
const assert = require('node:assert/strict');
const crypto = require('node:crypto');
const kit = require('../src/planet-textures.js');

function pixels(generator, width = 48, height = 24) {
    const data = [];
    for (let y=0;y<height;y++) for(let x=0;x<width;x++) data.push(...generator.sampleRGB((x+.5)/width,(y+.5)/height));
    return Buffer.from(data);
}
function digest(generator) { return crypto.createHash('sha256').update(pixels(generator)).digest('hex'); }
const digests = new Set();
for (const type of Object.keys(kit.TYPES)) for (const style of ['realistic','anime']) {
    const options = {type,style,seed:'Galactica 42',width:48,height:24};
    const a = kit.createGenerator(options), b = kit.createGenerator(options);
    assert.equal(digest(a),digest(b),type+' '+style+' repeatability');
    assert.notEqual(digest(a),digest(kit.createGenerator({...options,seed:43})),type+' '+style+' seed variation');
    assert.ok(new Set(pixels(a)).size > 5, type+' has material variation');
    digests.add(digest(a));
    for (const v of [0,.15,.5,.85,1]) {
        assert.deepEqual(a.sampleRGB(0,v),a.sampleRGB(1,v),'longitude seam');
        assert.deepEqual(a.sampleRGB(.137,v),a.sampleRGB(1.137,v),'periodic longitude');
        assert.deepEqual(a.sampleRGB(.137,v),a.sampleRGB(-.863,v),'negative longitude');
    }
    for (const v of [0,1]) for(const u of [0,.25,.5,.75,1])
        assert.deepEqual(a.sampleRGB(0,v),a.sampleRGB(u,v),'pole continuity');
    // Pixel centers either side of the seam must be adjacent samples, not a cut.
    for (const v of [.2,.4,.6,.8]) {
        const l=a.sampleRGB(1e-7,v),r=a.sampleRGB(1-1e-7,v);
        assert.ok(l.every((n,i)=>Math.abs(n-r[i])<=1),'continuous longitude boundary');
    }
    assert.throws(()=>a.sampleRGB(.2,1.1),RangeError);
    assert.throws(()=>a.sampleRGB(NaN,.2),RangeError);
}
assert.equal(digests.size,24,'all types/styles are visually distinct');
assert.equal(kit.createGenerator({style:'realistic'}).descriptor.width,1024);
assert.equal(kit.createGenerator({style:'realistic'}).descriptor.height,512);
assert.equal(kit.createGenerator({style:'anime'}).descriptor.width,512);
assert.equal(kit.createGenerator({style:'anime'}).descriptor.height,256);
assert.equal(kit.createGenerator({style:'realistic',width:256,height:128}).descriptor.width,256,'explicit resolution wins');
const legacyHash=crypto.createHash('sha256');
for(const type of Object.keys(kit.TYPES))for(const style of ['realistic','anime'])
    legacyHash.update(pixels(kit.createGenerator({type,style,seed:'Galactica 42',version:1})));
assert.equal(legacyHash.digest('hex'),'29cb751421c4b293d0f381ba99d3d3b358749107185f0d0c880d45d4a60bd831','version 1 artwork stays identical');
assert.equal(kit.createGenerator({version:1}).descriptor.width,512,'version 1 resolution stays identical');
const counts=new Set(Array.from({length:40},(_,seed)=>kit.createGenerator({type:'ammonia-clouds',style:'anime',seed}).descriptor.stormCount));
assert.ok(counts.has(0) && [...counts].some(n=>n>0),'seeded storm-free and stormy variants');
const spotOptions={type:'ammonia-clouds',style:'anime',seed:'Galactica 42'};
assert.notEqual(digest(kit.createGenerator({...spotOptions,stormCount:0})),digest(kit.createGenerator({...spotOptions,stormCount:3})),'explicit storm control changes the map');
assert.notDeepEqual(kit.createGenerator(spotOptions).descriptor.colors,kit.createGenerator({...spotOptions,version:1}).descriptor.colors,'richer Jovian anime palette');

for (const preset of Object.keys(kit.PRESETS)) assert.ok(kit.createGenerator({preset}).descriptor.type);
for (const type of ['carbon','sulfur','lava','eyeball','forest','hycean','toroidal','phobos','__proto__','constructor'])
    assert.throws(()=>kit.createGenerator({type}),RangeError);
for (const options of [{style:'unknown'},{width:47},{height:100},{width:4096},{seed:NaN},{seed:{}},
    {version:3},{seed:1.5},{colors:['red']},{colors:null},{stormCount:1.5},{cloudCover:-1},{preset:'phobos'}])
    assert.throws(()=>kit.createGenerator(options));
const saved=kit.createGenerator({preset:'saturn',seed:'saved'});
assert.equal(digest(saved),digest(kit.createGenerator(saved.descriptor)),'resolved descriptor recreates texture');
assert.notEqual(digest(kit.createGenerator({seed:42})),digest(kit.createGenerator({seed:'42'})));
assert.deepEqual(pixels(kit.createGenerator({seed:0})),pixels(kit.createGenerator({seed:0,width:96,height:48})),
    'resolution does not change geography');
assert.equal(kit.createGenerator({preset:'mercury'}).descriptor.type,'cratered');
assert.equal(kit.createGenerator({preset:'titan'}).descriptor.type,'titan-haze');
assert.equal(kit.createGenerator({type:'iron'}).descriptor.type,'cratered');

// A recording PDG backend verifies exact draw output, image ownership and failure cleanup.
function backend(failure) {
    const state = {closed:0,deletedImages:0,disposed:0,snapshots:0,draws:0};
    class Rect {
        constructor(a,b,c,d) {if(c===undefined){this.left=0;this.top=0;this.right=a;this.bottom=b;}
            else{this.left=a;this.top=b;this.right=c;this.bottom=d;}}
        delete(){state.disposed++;}
    }
    class Color {constructor(r,g,b,a){this.red=r;this.green=g;this.blue=b;this.alpha=a;} delete(){state.disposed++;}}
    class Attributes {
        lineStyle(){return this;} fillOpacity(){return this;} fillColor(c){this.color=c;return this;}
        delete(){state.disposed++;}
    }
    const gfx={createOffscreenPort(rect){
        state.width=rect.right;state.height=rect.bottom;
        state.data=new Uint8Array(state.width*state.height*3);state.coverage=new Uint8Array(state.width*state.height);
        return {drawRect(rect,attrs){
            state.draws++;
            if(failure==='draw')throw Error('draw failed');
            const color=attrs.color;
            assert.equal(color.alpha,1);
            for(let y=rect.top;y<rect.bottom;y++) for(let x=rect.left;x<rect.right;x++){
                assert.ok(x>=0 && x<state.width && y>=0 && y<state.height);
                const i=y*state.width+x;state.coverage[i]++;
                state.data.set([color.red,color.green,color.blue].map(n=>Math.round(n*255)),i*3);
            }
        }};
    },closeGraphicsPort(){state.closed++;}};
    class Image {
        constructor(port,mode){assert.equal(mode,7);if(failure==='copy')throw Error('copy failed');state.snapshots++;}
        setEdgeClamping(n){assert.equal(n,false);}
        delete(){state.deletedImages++;}
    }
    return {state,gfx,Rect,Color,Attributes,Image,CopyPixels:7,lineStyle_None:0};
}
for(const style of ['realistic','anime']){
    const b=backend(),options={type:'earth-like',style,seed:42,width:48,height:24};
    const result=kit.createTexture(options,b);
    assert.deepEqual(Buffer.from(b.state.data),pixels(kit.createGenerator(options)),'PDG draws the sampled material');
    assert.ok(b.state.coverage.every(n=>n===1),'every pixel painted exactly once');
    assert.equal(b.state.closed,1);assert.equal(b.state.snapshots,1);assert.equal(b.state.disposed,4);
    assert.ok(b.state.draws<=48*24);
    result.dispose();result.dispose();assert.equal(b.state.deletedImages,1);
}
for(const failure of ['draw','copy']){
    const b=backend(failure);
    assert.throws(()=>kit.createTexture({width:16,height:8},b));
    assert.equal(b.state.closed,1,'offscreen Port closes on '+failure+' failure');
    assert.equal(b.state.disposed,4,'temporary drawing objects released');
}
assert.throws(()=>kit.createTexture({},{}),/graphics-enabled/);
console.log('PASS: 24 type/style combinations, seeded variation, spherical continuity, validation, PDG paint coverage and lifecycle');
