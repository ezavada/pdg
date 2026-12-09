if (typeof(pdg) == 'undefined') {
	console.log("SpecHelper.js requiring pdg");
	pdg = require('pdg');
}
pdg.run();

(function (original) {
    console.enableLogging = function () {
        console.log = original;
    };
    console.disableLogging = function () {
        console.log = function () {};
    };
})(console.log);

if ((typeof(process) != 'undefined') && process.env.PDG_DEBUG && process.env.PDG_DEBUG.indexOf('VERBOSE') != -1) {

	console.log('Found PDG_DEBUG=VERBOSE in environment. Logging tests.');

    verbose = true;
} else {
	console.log('Quiet Mode. Set PDG_DEBUG=VERBOSE in environment for verbose mode.');

	beforeEach(console.disableLogging);

	afterEach(console.enableLogging);
	
	verbose = false;
}

if (typeof(fs) == 'undefined') {
    fs = null;
    try {
        fs = require('fs');
    } catch(e) {
        if (typeof(FS) != "undefined") {
            // running in a browser, use emscripten's file system
            fs = FS;
            fs.readdirSync = fs.readdir;
            fs.readFileSync = fs.readFile;
            fs.unlinkSync = fs.unlink;
	}
}

// Null is validated by the native method rather than intercepted for introspection.
expectNullArgumentError = function(callback) {
	expect(callback).toThrow();
};
}

// Drive engine animation through real manual Scenes in behavioral tests.
// These maps belong to the test harness; no per-object clock is added to PDG.
(function(){
    let layerScenes=new WeakMap(),ownerScenes=new WeakMap(),ikOwners=new WeakMap(),created=[],troupes=[];
    const addLayer=pdg.Scene.prototype.addLayer;
    pdg.Scene.prototype.addLayer=function(layer){const result=addLayer.apply(this,arguments);layerScenes.set(layer,this);return result;};
    const createLayer=pdg.Scene.prototype.createSpriteLayer;
    pdg.Scene.prototype.createSpriteLayer=function(){const layer=createLayer.apply(this,arguments);layerScenes.set(layer,this);return layer;};
    const setCamera=pdg.Scene.prototype.setCamera,getCamera=pdg.Scene.prototype.getCamera;
    pdg.Scene.prototype.setCamera=function(camera){const result=setCamera.apply(this,arguments);if(camera)ownerScenes.set(camera,this);return result;};
    pdg.Scene.prototype.getCamera=function(){const camera=getCamera.apply(this,arguments);if(camera)ownerScenes.set(camera,this);return camera;};
    function makeScene(){const scene=new pdg.Scene();scene.setManual(true);created.push(scene);return scene;}
    function sceneFor(target){
        if(ikOwners.has(target))target=ikOwners.get(target);
        for(const troupe of troupes)if(troupe!==target && troupe.contains(target)){const layer=troupe.getLayer();if(layer && layerScenes.has(layer))return layerScenes.get(layer);}
        if(target && typeof target.getSprite==='function' && !(target instanceof pdg.Sprite)){const sprite=target.getSprite();if(sprite)target=sprite;}
        if(target instanceof pdg.Troupe){
            const layer=target.getLayer();
            if(layer && layerScenes.has(layer))return layerScenes.get(layer);
            const scene=makeScene();target.setLayer(scene.createSpriteLayer());troupes.push(target);return scene;
        }
        let layer=target && typeof target.getLayer==='function'?target.getLayer():null;
        if(layer){
            let scene=layerScenes.get(layer);
            if(!scene){scene=makeScene();scene.addLayer(layer);layerScenes.set(layer,scene);}
            return scene;
        }
        let scene=ownerScenes.get(target);if(scene && !scene.isDisposed())return scene;
        scene=makeScene();ownerScenes.set(target,scene);
        if(target instanceof pdg.Sprite){const layer=scene.createSpriteLayer();layer.setUseChipmunkPhysics(false);layer.addSprite(target);}
        else if(target instanceof pdg.Camera)scene.addAnimated(target);
        else if(pdg.Particle && target instanceof pdg.Particle)scene.addAnimated(target);
        else scene.addAnimated(target);
        return scene;
    }
    advanceTestAnimation=function(target,seconds){
        if(!Number.isFinite(seconds)||seconds<0)throw new RangeError('Expected finite nonnegative animation time');
        const scene=sceneFor(target);let remaining=seconds;
        do{const step=Number(Math.min(.25,remaining).toPrecision(15));scene.advance(step);remaining-=step;}while(remaining>1e-12);
    };
    getTestIKTarget=function(part){const target=part.ik;if(part instanceof pdg.Part && target!==pdg.NoIK)ikOwners.set(target,part);return target;};
    createTestTroupe=function(layer){
        if(!layer){layer=makeScene().createSpriteLayer();layer.setUseChipmunkPhysics(false);}
        else if(!layerScenes.has(layer)){const scene=makeScene();scene.addLayer(layer);layerScenes.set(layer,scene);}
        const troupe=layer.createTroupe();troupes.push(troupe);return troupe;
    };
    afterEach(function(){for(const scene of created)scene.dispose();created=[];troupes=[];layerScenes=new WeakMap();ownerScenes=new WeakMap();ikOwners=new WeakMap();});
})();
