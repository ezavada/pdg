describe('Scene animation ownership',function(){
    let scenes;
    beforeEach(function(){scenes=[];});
    afterEach(function(){for(const scene of scenes)scene.dispose();});
    function fixture(){const scene=new pdg.Scene();scene.setManual(true);scenes.push(scene);const layer=scene.createSpriteLayer();layer.setUseChipmunkPhysics(false);return {scene,layer};}
    it('configures an optional shared physics solver budget in milliseconds',function(){
        const f=fixture();expect(f.scene.getPhysicsSolverBudget()).toBe(0);
        f.scene.setPhysicsSolverBudget(2.5);expect(f.scene.getPhysicsSolverBudget()).toBe(2.5);
        for(const invalid of [-1,Infinity,NaN])expect(()=>f.scene.setPhysicsSolverBudget(invalid)).toThrow();
        expect(f.scene.getPhysicsSolverBudget()).toBe(2.5);
        f.scene.setFixedStep(.01);f.scene.advance(.05);expect(f.scene.getTick()).toBe(5);
        f.scene.setPhysicsSolverBudget(0);expect(f.scene.getPhysicsSolverBudget()).toBe(0);
    });
    it('preserves a physical hinge when the shared optional budget expires',function(){
        if(!pdg.chipmunk)return;
        const f=fixture();f.layer.setUseChipmunkPhysics(true);f.scene.setPhysicsSolverBudget(1e-9);
        const anchor=f.layer.createSprite(),weight=f.layer.createSprite();
        anchor.setupPhysicsBody().setMode(pdg.physicsBody_Static);weight.setLocation(2,0);weight.setupPhysicsBody();
        const joint=anchor.physics.createJoint(weight.physics,pdg.hingeJoint(new pdg.Point(0,0),new pdg.Point(-2,0)));
        weight.physics.applyImpulse(new pdg.Vector(0,1));
        for(let i=0;i<80;++i)f.scene.advance(.01);
        const a=anchor.physics.getState(),b=weight.physics.getState();
        expect(Math.hypot(b.x-2*Math.cos(b.rotation)-a.x,b.y-2*Math.sin(b.rotation)-a.y)).toBeLessThan(.01);
        expect(joint.getDiagnostics().error).toBe('');
    });
    it('samples a free rig once per frame while retaining the full clip delta',function(){
        if(!pdg.chipmunk)return;
        const f=fixture();f.layer.setUseChipmunkPhysics(true);
        const sprite=f.layer.createSpriteFromSpriterFile(process.cwd()+'/data/spriter-regression/arm.scml');
        expect(sprite.enableAnimationPose('reference')).toBe(true);
        sprite.setupRigPhysics(30);sprite.setRigPhysicsMode(pdg.rigPhysics_Dynamic);sprite.startAnimation('reach');
        let samples=0;
        const modifier=sprite.addAnimationModifier(()=>{++samples;},pdg.animationStage_PostConstraint);
        samples=0;f.scene.advance(.02);
        expect(samples).toBe(1);expect(sprite.getAnimationProgress()).toBeCloseTo(.02,5);
        f.scene.advance(.02);
        expect(samples).toBe(2);expect(sprite.getAnimationProgress()).toBeCloseTo(.04,5);
        sprite.removeAnimationModifier(modifier);
    });
    it('advances standalone objects once and respects pause and scale',function(){
        const f=fixture(),a=new pdg.Animated();a.moveTo(new pdg.Point(10,0),1,pdg.linearTween);
        expect(f.scene.addAnimated(a)).toBe(f.scene);f.scene.addAnimated(a);f.scene.advance(.2);expect(a.getLocation().x).toBeCloseTo(2,5);
        f.scene.pause();f.scene.advance(.2);expect(a.getLocation().x).toBeCloseTo(2,5);f.scene.resume();f.scene.setTimeScale(2);f.scene.advance(.2);expect(a.getLocation().x).toBeCloseTo(6,5);
        f.scene.removeAnimated(a);f.scene.advance(.2);expect(a.getLocation().x).toBeCloseTo(6,5);
    });
    it('rejects a second clock without losing the first registration',function(){
        const f=fixture(),g=fixture(),a=new pdg.Animated();a.moveTo(new pdg.Point(10,0),1,pdg.linearTween);f.scene.addAnimated(a);
        expect(()=>g.scene.addAnimated(a)).toThrow();f.scene.advance(.2);expect(a.getLocation().x).toBeCloseTo(2,5);
    });
    it('adopts standalone Troupe members without advancing them twice',function(){
        const f=fixture(),a=new pdg.Animated(),troupe=f.layer.createTroupe();f.scene.addAnimated(a);troupe.add(a);a.moveTo(new pdg.Point(10,0),1,pdg.linearTween);
        f.scene.advance(.2);expect(a.getLocation().x).toBeCloseTo(2,5);expect(troupe.getLayer()).toBe(f.layer);
    });
    it('moves every Part owner to the destination layer and preserves progress',function(){
        const f=fixture(),g=fixture(),sprite=f.layer.createSprite(),gun=sprite.createPart('gun'),troupe=f.layer.createTroupe();troupe.add(gun);
        troupe.rotateTo(1,1,pdg.linearTween);f.scene.advance(.2);expect(gun.getRotation()).toBeCloseTo(.2,4);
        troupe.setLayer(g.layer);expect(sprite.getLayer()).toBe(g.layer);expect(troupe.contains(gun)).toBe(true);
        f.scene.advance(.2);expect(gun.getRotation()).toBeCloseTo(.2,4);g.scene.advance(.2);expect(gun.getRotation()).toBeCloseTo(.4,4);
    });
    it('removes former membership when a Sprite moves across Scenes or troupes',function(){
        const f=fixture(),g=fixture(),sprite=f.layer.createSprite(),gun=sprite.createPart('gun'),a=f.layer.createTroupe(),b=g.layer.createTroupe();
        a.add(gun);b.add(gun);expect(a.contains(gun)).toBe(false);expect(b.contains(gun)).toBe(true);expect(sprite.getLayer()).toBe(g.layer);
        f.layer.addSprite(sprite);expect(b.contains(gun)).toBe(false);
    });
    (typeof pdg.Part.prototype.setDrawing==='function'?it:xit)('automatically advances shared live Drawing attributes once',function(){
        const f=fixture(),sprite=f.layer.createSprite(),left=sprite.createPart('left'),right=sprite.createPart('right');
        const attrs=new pdg.AnimatedAttributes(),drawing=pdg.createDrawing(),element=drawing.addRect(new pdg.Rect(0,0,10,10),new pdg.Attributes());element.setLiveAttributes(attrs);
        left.setDrawing(drawing);right.setDrawing(drawing);f.scene.addAnimated(attrs);attrs.moveTo(new pdg.Point(10,0),1,pdg.linearTween);f.scene.advance(.2);expect(attrs.getLocation().x).toBeCloseTo(2,5);
        f.scene.removeAnimated(attrs);f.scene.advance(.2);expect(attrs.getLocation().x).toBeCloseTo(4,5);
        const g=fixture(),other=g.layer.createSprite().createPart('other');expect(()=>other.setDrawing(drawing)).toThrow();
        f.scene.advance(.2);expect(attrs.getLocation().x).toBeCloseTo(6,5);
    });
    it('keeps per-object clocks and the Troupe constructor off the public API',function(){
        const f=fixture(),sprite=f.layer.createSprite(),part=sprite.createPart('part');
        const values=[new pdg.Animated(),new pdg.AnimatedAttributes(),sprite,part,new pdg.Camera(),new pdg.Particle(),new pdg.ParticleEmitter(),f.layer.createTroupe(),pdg.Animated.defineScript('clock-api-shape')];
        try{for(const value of values)expect('animate' in value).toBe(false);expect('step' in pdg.NoPhysics).toBe(false);expect(()=>new pdg.Troupe()).toThrow();expect('_restoreTroupe' in pdg).toBe(false);}
        finally{pdg.Animated.deleteScript('clock-api-shape');}
    });
    (typeof pdg.Part.prototype.setDrawing==='function'?it:xit)('validates a detached Sprite Drawing before inserting it into another Scene',function(){
        const f=fixture(),g=fixture(),attrs=new pdg.AnimatedAttributes(),drawing=pdg.createDrawing();
        drawing.addRect(new pdg.Rect(0,0,10,10),new pdg.Attributes()).setLiveAttributes(attrs);
        f.layer.createSprite().createPart('source').setDrawing(drawing);
        const detached=new pdg.Sprite();detached.createPart('copy').setDrawing(drawing);
        expect(()=>g.layer.addSprite(detached)).toThrow();expect(detached.getLayer()).toBeNull();expect(g.layer.getNthSprite(0)).toBeNull();
    });
    it('runs collective rate controls before explicitly registered members',function(){
        const f=fixture(),a=new pdg.Animated();f.scene.addAnimated(a);
        f.layer.createTroupe().add(a).changeMovementTo(10,0,1,pdg.linearTween);
        f.scene.advance(.25);f.scene.advance(.25);expect(a.getLocation().x).toBeCloseTo(1.25,5);
    });

    it('exposes curated actions and typed direct-member iteration',function(){
        const f=fixture(),sprite=f.layer.createSprite(),gun=sprite.createPart('gun'),a=new pdg.Animated(),nested=f.layer.createTroupe();
        const troupe=f.layer.createTroupe().add(gun).add(a).add(nested);
        for(const name of ['bindToBone','bindToRigObject','attachRigPhysicsPart','setupRigPhysics','setRigPhysicsMode','setClock','setScene','setParentPart','setParticleTemplate','_recordAnimationCommand'])expect(name in troupe).toBe(false);
        for(const name of ['rotateTo','fadeTo','changeFillOpacity','startEmitting'])expect(typeof troupe[name]).toBe('function');
        expect(troupe.getNthMember(-1)).toBeNull();expect(troupe.getNthMember(3)).toBeNull();
        expect(troupe.getNthMember(0)).toBe(gun);expect(gun instanceof pdg.Part).toBe(true);
        const members=Array.from(troupe);expect(members).toEqual([gun,a,nested]);
        const iterator=troupe[Symbol.iterator]();troupe.remove(a);
        expect(Array.from(iterator)).toEqual([gun,a,nested]);expect(Array.from(troupe)).toEqual([gun,nested]);
        for(const member of troupe)troupe.remove(member);expect(troupe.getMemberCount()).toBe(0);
        const script=pdg.Animated.defineScript('explicit-structural-script');
        try{expect(typeof script.bindToBone).toBe('function');expect('_recordAnimationCommand' in script).toBe(false);}
        finally{pdg.Animated.deleteScript('explicit-structural-script');}
    });

});
