'use strict';
// Run with: ./pdg kits/planets/tools/test-planet-textures-pdg.js
const kit = require('../src/planet-textures.js');
const assert = require('assert');
const port = pdg.gfx.createWindowPort(new pdg.Rect(160,120),'');
try {
    for (const type of Object.keys(kit.TYPES)) for (const style of ['realistic','anime']) {
        const options={type,style,seed:42,width:48,height:24};
        const generated=kit.createTexture(options), reference=kit.createGenerator(options);
        try {
            assert.strictEqual(generated.image.getWidth(),48);
            assert.strictEqual(generated.image.getHeight(),24);
            for(const [x,y] of [[0,0],[47,0],[0,23],[47,23],[23,11],[31,8]]) {
                const color=generated.image.getPixel(x,y);
                const actual=[color.red,color.green,color.blue].map(n=>Math.round(n*255));
                const expected=reference.sampleRGB((x+.5)/48,(y+.5)/24);
                assert(actual.every((n,i)=>Math.abs(n-expected[i])<=2),type+' '+style+' '+x+','+y+': '+actual+' expected '+expected);
                assert(Math.abs(color.alpha-1)<0.01,'opaque material');
                if(typeof color.delete==='function')color.delete();
            }
            // Exercise the image after its source Port has closed, using sphere rendering.
            const attrs=new pdg.Attributes().texture(generated.image);
            port.drawSphere(new pdg.Point(80,60),40,attrs);
            if(typeof attrs.delete==='function')attrs.delete();
        } finally { generated.dispose(); }
    }
    // Confirm both default resolutions through actual allocation and readback.
    for (const style of ['anime','realistic']) {
        const texture=kit.createTexture({preset:'jupiter',style,seed:42});
        try {
            const width=style==='realistic'?1024:512;
            assert.strictEqual(texture.image.getWidth(),width);
            assert.strictEqual(texture.image.getHeight(),width/2);
        } finally { texture.dispose(); }
    }
    console.log('PASS: 24 PDG images, pixel readback, sphere API calls and style-specific default resolutions');
} finally { pdg.gfx.closeGraphicsPort(port); }
pdg.quit();
