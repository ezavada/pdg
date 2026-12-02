describe('Physics script selectors',function(){
    function fixture(){const scene=new pdg.Scene();scene.setManual(true);const layer=scene.createSpriteLayer();layer.setUseChipmunkPhysics(false);return {scene,layer};}
    function advance(scene,seconds){while(seconds>0){const dt=Math.min(seconds,.25);scene.advance(dt);seconds-=dt;}}
    it('records body commands without creating or modifying live bodies',function(){
        const name='physics-definition',sprite=new pdg.Sprite(),part=sprite.createPart('hand');pdg.Animated.deleteScript(name);
        try{const script=pdg.Animated.defineScript(name),physics=script.getPart('hand').physics;
            expect(physics instanceof pdg.PhysicsScript).toBe(true);expect(()=>new pdg.PhysicsScript()).toThrow();
            expect(physics.setMass(3).applyImpulse(new pdg.Vector(6,0))).toBe(physics);
            expect(part.physics).toBe(pdg.NoPhysics);expect(sprite.physics).toBe(pdg.NoPhysics);
            for(const method of ['getMass','getState','createJoint','removeForce','step','animate','moveTo'])expect(method in physics).toBe(false);
            expect('_recordPhysics' in script).toBe(false);
        }finally{pdg.Animated.deleteScript(name);}
    });
    it('runs a timed force on a dynamic Sprite using its Scene clock',function(){
        const name='physics-timed-force',f=fixture(),sprite=f.layer.createSprite(),body=sprite.setupPhysicsBody(2,4);pdg.Animated.deleteScript(name);
        try{pdg.Animated.defineScript(name).physics.setMass(4).applyForce(new pdg.Vector(8,0),.2).andThen().stopAllForces().endScript();
            expect(body.getMass()).toBe(2);expect(body.getVelocity().x).toBe(0);
            expect(()=>sprite.playScript(name)).not.toThrow();f.scene.advance(.1);
            expect(body.getMass()).toBe(4);expect(body.getVelocity().x).toBeCloseTo(.2,5);
            f.scene.advance(.1);expect(body.getVelocity().x).toBeCloseTo(.4,5);
            f.scene.advance(.1);expect(body.getVelocity().x).toBeCloseTo(.4,5);
        }finally{f.scene.dispose();pdg.Animated.deleteScript(name);}
    });
    it('selects each playback Part and ignores absent bodies or Parts',function(){
        const name='physics-relative-hand',f=fixture(),first=f.layer.createSprite(),second=f.layer.createSprite(),missing=f.layer.createSprite();
        const hand=first.createPart('hand'),other=second.createPart('hand'),body=hand.setupPhysicsBody();pdg.Animated.deleteScript(name);
        try{pdg.Animated.defineScript(name).getPart('hand').physics.setMass(3).applyImpulse(new pdg.Vector(6,0));
            first.playScript(name);second.playScript(name);missing.playScript(name);f.scene.advance(.1);
            expect(body.getMass()).toBe(3);expect(body.getVelocity().x).toBeCloseTo(2,5);expect(hand.getLocation().x).toBeCloseTo(.2,5);
            expect(other.physics).toBe(pdg.NoPhysics);expect(second.physics).toBe(pdg.NoPhysics);
        }finally{f.scene.dispose();pdg.Animated.deleteScript(name);}
    });
    it('validates recording atomically and invalidates retained recorders on deletion',function(){
        const name='physics-validation',f=fixture(),sprite=f.layer.createSprite(),body=sprite.setupPhysicsBody();pdg.Animated.deleteScript(name);
        try{const physics=pdg.Animated.defineScript(name).physics;
            expect(()=>physics.setMass(-1)).toThrow();expect(()=>physics.applyForce(new pdg.Vector(1,0),-.2)).toThrow();
            expect(()=>physics.setMode(1.5)).toThrow();expect(()=>physics.setVelocity({x:NaN,y:0})).toThrow();
            physics.setMass(2).applyImpulse(new pdg.Vector(4,0));sprite.playScript(name);pdg.Animated.deleteScript(name);
            expect(()=>physics.setMass(3)).toThrow();f.scene.advance(.1);expect(body.getMass()).toBe(2);expect(body.getVelocity().x).toBeCloseTo(2,5);
        }finally{f.scene.dispose();pdg.Animated.deleteScript(name);}
    });
    it('preserves an active physics script and its remaining forces in Sprite snapshots',function(){
        const name='physics-snapshot',f=fixture(),sprite=f.layer.createSprite(),body=sprite.setupPhysicsBody(2,4);let copyScene;pdg.Animated.deleteScript(name);
        try{pdg.Animated.defineScript(name).physics.applyForce(new pdg.Vector(10,0),.4).andThen().stopMoving();sprite.playScript(name);f.scene.advance(.1);
            const writer=new pdg.Serializer();sprite.serialize(writer);const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());
            const copy=new pdg.Sprite();copy.deserialize(reader);copyScene=new pdg.Scene();copyScene.setManual(true);const layer=copyScene.createSpriteLayer();layer.setUseChipmunkPhysics(false);layer.addSprite(copy);
            pdg.Animated.deleteScript(name);copyScene.advance(.1);expect(copy.physics.getVelocity().x).toBeCloseTo(1,5);expect(body.getVelocity().x).toBeCloseTo(.5,5);
            advance(copyScene,.3);expect(copy.physics.getVelocity().x).toBeCloseTo(0,5);
        }finally{if(copyScene)copyScene.dispose();f.scene.dispose();pdg.Animated.deleteScript(name);}
    });
    it('keeps programmed spatial movement unavailable on dynamic bodies',function(){
        const name='physics-spatial-guard',f=fixture(),sprite=f.layer.createSprite();sprite.setupPhysicsBody();pdg.Animated.deleteScript(name);
        try{pdg.Animated.defineScript(name).moveTo(new pdg.Point(10,0),.2);expect(()=>sprite.playScript(name)).toThrow();}
        finally{f.scene.dispose();pdg.Animated.deleteScript(name);}
    });
});
