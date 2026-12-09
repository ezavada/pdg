describe('Modern tile and hex grids',function(){
    var scene;
    beforeEach(function(){scene=new pdg.Scene();scene.setManual(true);});
    afterEach(function(){scene.dispose();});
    function tile(){var l=pdg.createTileLayer();l.configureTileGrid(64,32);scene.addLayer(l);return l;}
    it('preserves complete words and distinguishes zero from absence',function(){var l=tile();l.setGridCell(-1,-33,0);l.setGridCell(1,2,65535);expect(l.getGridCell(-1,-33)).toBe(0);expect(l.getGridCell(1,2)).toBe(65535);expect(l.getGridCell(0,0)).toBe(-1);l.clearGridCell(-1,-33);expect(l.getGridCell(-1,-33)).toBe(-1);expect(function(){l.setGridCell(0,0,65536);}).toThrow();});
    it('uploads little-endian regions and rejects bad lengths without mutation',function(){var l=tile();l.loadGridRegion(-1,2,2,1,new Uint8Array([0,0,255,255]));expect(l.getGridCell(-1,2)).toBe(0);expect(l.getGridCell(0,2)).toBe(65535);expect(function(){l.loadGridRegion(0,0,2,2,new Uint8Array(2));}).toThrow();expect(l.getGridCell(0,0)).toBe(-1);});
    it('replaces raw chunks atomically and preserves holes',function(){var l=tile(),bytes=new Uint8Array(2176);bytes[0]=3;bytes[128]=0;bytes[130]=255;bytes[131]=255;l.loadGridChunk(-1,0,bytes);expect(l.getGridCell(-32,0)).toBe(0);expect(l.getGridCell(-31,0)).toBe(65535);bytes[0]=1;l.loadGridChunk(-1,0,bytes);expect(l.getGridCell(-31,0)).toBe(-1);expect(function(){l.loadGridChunk(0,0,new Uint8Array(2));}).toThrow();expect(function(){l.setGridCell(NaN,0,0);}).toThrow();expect(function(){l.setGridCell(0,0,1.5);}).toThrow();});
    it('reorders group entries and advances a shared group camera once',function(){var a=scene.createLayerGroup(),b=scene.createLayerGroup(),l=pdg.createHexLayer(),other=pdg.createHexLayer();a.addLayer(l);a.addLayer(other);a.moveLayer(l,1);expect(a.getLayer(1)).toBe(l);scene.moveLayerGroup(a,1);expect(scene.getLayerGroup(1)).toBe(a);var camera=new pdg.Camera();camera.setMovement(10,0);a.setCamera(camera);scene.advance(.2);expect(camera.getLocation().x).toBeCloseTo(2,5);});
    it('round trips both hex layouts and rejects 64x64 or invalid rotations',function(){var l=pdg.createHexLayer();scene.addLayer(l);[true,false].forEach(function(pointy){l.configureHexGrid(pointy,19,32);l.setGridOrigin(new pdg.Point(7,-11));var p=l.gridToWorld(-4,7),c=l.worldToGrid(p);expect(c.x).toBe(-4);expect(c.y).toBe(7);});expect(function(){l.configureHexGrid(true,19,64);}).toThrow();expect(function(){l.setGridCell(0,0,6<<11);}).toThrow();});
    it('allows all bits in callback-only mode and validates switching back',function(){var l=pdg.createHexLayer();scene.addLayer(l);l.setDrawTileCallback(function(){});l.setGridCell(0,0,65535);expect(l.getGridCell(0,0)).toBe(65535);expect(function(){l.setDrawTileCallback(null);}).toThrow();l.clearGrid();l.setDrawTileCallback(null);});
    it('keeps empty-group positions and contiguous children',function(){var a=scene.createLayerGroup(),standalone=scene.createSpriteLayer(),b=scene.createLayerGroup(),first=pdg.createHexLayer(),second=pdg.createTileLayer();a.addLayer(first);b.addLayer(second);expect(scene.getLayer(0)).toBe(first);expect(scene.getLayer(1)).toBe(standalone);expect(scene.getLayer(2)).toBe(second);});
    it('reparents in one scene and transfers complete groups',function(){var a=scene.createLayerGroup(),b=scene.createLayerGroup(),l=pdg.createHexLayer();a.addLayer(l);b.addLayer(l);expect(a.getLayerCount()).toBe(0);expect(b.getLayerCount()).toBe(1);scene.removeLayerGroup(b);expect(scene.getLayerCount()).toBe(0);expect(b.getLayer(0)).toBe(l);scene.addLayerGroup(b);expect(scene.getLayerCount()).toBe(1);});
    it('gates visibility independently and resolves shared camera defaults',function(){var g=scene.createLayerGroup(),l=pdg.createHexLayer();g.addLayer(l);g.hide();expect(l.isHidden()).toBe(true);l.hide();g.show();expect(l.isHidden()).toBe(true);l.show();var camera=new pdg.Camera();g.setCamera(camera);expect(g.getCamera()).toBe(camera);expect(l.getEffectiveCamera()).toBe(camera);g.setInputEnabled(false);expect(g.isInputEnabled()).toBe(false);g.setInputEnabled(true);expect(g.isInputEnabled()).toBe(true);});
    it('disposes grouped native layers without leaving usable dangling wrappers',function(){var g=scene.createLayerGroup(),l=pdg.createHexLayer();g.addLayer(l);scene.disposeLayerGroup(g);expect(g.getLayerCount()).toBe(0);expect(function(){l.getGridCell(0,0);}).toThrow();});
    it('copies byte views with offsets and validates animation records',function(){
        var l=tile(),storage=new Uint8Array([99,0,0,255,255,99]);
        l.loadGridRegion(0,0,2,1,storage.subarray(1,5));storage[2]=44;
        expect(l.getGridCell(0,0)).toBe(0);expect(l.getGridCell(1,0)).toBe(65535);
        expect(function(){l.setGridAnimation(0,new Uint8Array([0,0,100,0]));}).not.toThrow();
        expect(function(){l.setGridAnimation(0,new Uint8Array(3));}).toThrow();
        expect(function(){l.setGridAnimation(0,new Uint8Array(0));}).not.toThrow();
    });
    if(pdg._drawGridForTest) it('registers the main Port identity for callback and input payloads',function(){
        var original=pdg.gfx.getMainPort(),p=original||pdg.gfx.createWindowPort(new pdg.Rect(128,128));
        try {expect(pdg.gfx.getMainPort()).toBe(p);
            expect(pdg._emscriptenPortsById.get(p._getNativeIdentity())).toBe(p);
        } finally {if(!original)pdg.gfx.closeGraphicsPort(p);}
    });
    if(pdg._drawGridForTest) it('delivers copied tile contexts and synchronous callback errors',function(){
        var l=tile(),seen=[],post=[],port=pdg.gfx.createOffscreenPort(new pdg.Rect(128,128));l.setSpritePort(port);
        l.setDrawTileCallback(function(info){seen.push(info);});
        l.setPostDrawTileCallback(function(info){post.push(info);});l.setGridCell(0,0,3);
        pdg._drawGridForTest(l);expect(seen.length).toBe(1);expect(post.length).toBe(0);
        expect(seen[0].word).toBe(3);expect(seen[0].q).toBe(0);expect(seen[0].r).toBe(0);
        expect(seen[0].port).toBe(port);expect(seen[0].corners.length).toBe(4);
        l.setDrawTileCallback(function(){return Promise.resolve();});
        expect(function(){pdg._drawGridForTest(l);}).toThrow();
        l.setDrawTileCallback(null);pdg._drawGridForTest(l);expect(post.length).toBe(1);l.setPostDrawTileCallback(null);l.setSpritePort(null);pdg.gfx.closeGraphicsPort(port);
    });
});
