describe('Chipmunk attribute factories',function(){
    it('exports concise backend factory names without the old Attributes suffix',function(){
        if(!pdg.chipmunk)return;
        const methods=pdg.getInterfaceMetadata().interface.find(member=>member.name==='ChipmunkFactories').interface.map(member=>member.name);
        for(const name of ['pinJoint','slideJoint','pivotJoint','grooveJoint','springJoint','rotarySpring','rotaryLimit','ratchet','gear','motor']){
            expect(typeof pdg.chipmunk[name]).toBe('function');
            expect(name+'Attributes' in pdg.chipmunk).toBe(false);
            expect(methods.indexOf(name)>=0).toBe(true);
        }
    });

    it('checks backend access across rebuilds, disconnection and argument evaluation',function(){
        if(!pdg.chipmunk)return;
        const scene=new pdg.Scene();scene.setManual(true);const layer=scene.createSpriteLayer();layer.setUseChipmunkPhysics(true);
        let joint;
        try{const a=layer.createSprite().setupPhysicsBody(),other=layer.createSprite();other.setLocation(2,0);const b=other.setupPhysicsBody();
            joint=a.createJoint(b,pdg.chipmunk.pinJoint(new pdg.Point(),new pdg.Point()));
            scene.advance(.01);const accesses=pdg.chipmunk.getConstraints(joint);expect(accesses.length).toBe(1);
            const access=accesses[0];expect(access instanceof pdg.ChipmunkConstraint).toBe(true);expect(access.getType()).toBe('PinJoint');
            expect(access.getBodyA()).toBe(a);expect(access.getBodyB()).toBe(b);expect('getSprite' in access).toBe(false);
            expect(access.setPinDist(2)).toBe(access);expect(access.getPinDist()).toBe(2);
            joint.resetAttributes(pdg.chipmunk.rotaryLimit(-.5,.5));scene.advance(.01);
            expect(pdg.chipmunk.getConstraints(joint)[0]).toBe(access);expect(access.getType()).toBe('RotaryLimit');
            expect(access.getPinDist()).toBeUndefined();expect(()=>access.setPinDist(3)).toThrow();
            expect(access.getMinAngle()).toBe(-.5);
            // A getter may edit the Joint; no borrowed pointer exists yet.
            expect(()=>access.setAnchor({get x(){joint.disconnect();return 0;},y:0})).toThrow();
            expect(pdg.chipmunk.getConstraints(joint)).toEqual([]);expect(()=>access.getImpulse()).toThrow();
        }finally{if(joint)joint.disconnect();scene.dispose();}
    });
    it('accesses mechanical constraints on Part-backed bodies safely',function(){
        if(!pdg.chipmunk)return;
        const scene=new pdg.Scene();scene.setManual(true);const layer=scene.createSpriteLayer();layer.setUseChipmunkPhysics(true);
        try{const sprite=layer.createSprite(),a=sprite.setupPhysicsBody(),part=sprite.createPart('child'),b=part.setupPhysicsBody();
            const joint=a.createJoint(b,pdg.hingeJoint());scene.advance(.01);
            const [access]=pdg.chipmunk.getConstraints(joint);expect(access.getType()).toBe('PivotJoint');expect(access.getAnchor()).toBeDefined();expect(access.getOtherAnchor()).toBeDefined();expect(access.getBodyB()).toBe(part.physics);
            expect(access.getPinDist()).toBeUndefined();joint.disconnect();expect(()=>access.getBodyA()).toThrow();
        }finally{scene.dispose();}
    });
    it('enumerates composed constraints and checks removed components on access',function(){
        if(!pdg.chipmunk)return;
        const scene=new pdg.Scene();scene.setManual(true);const layer=scene.createSpriteLayer();layer.setUseChipmunkPhysics(true);
        try{const sprite=layer.createSprite(),a=sprite.setupPhysicsBody(),part=sprite.createPart('child'),b=part.setupPhysicsBody();
            const joint=a.createJoint(b,pdg.hingeJoint().setAngleLimits(-.2,.3));scene.advance(.01);
            const accesses=pdg.chipmunk.getConstraints(joint);expect(accesses.length).toBe(2);
            expect(accesses[0].getType()).toBe('PivotJoint');expect(accesses[1].getType()).toBe('RotaryLimit');
            expect(pdg.chipmunk.getConstraints(joint)[1]).toBe(accesses[1]);
            joint.updateAttributes(new pdg.JointAttributes().clearAngleLimits());scene.advance(.01);
            expect(pdg.chipmunk.getConstraints(joint).length).toBe(1);expect(()=>accesses[1].getImpulse()).toThrow();
            joint.disconnect();expect(()=>accesses[0].getImpulse()).toThrow();
        }finally{scene.dispose();}
    });
    it('resolves layer space access on each operation',function(){
        if(!pdg.chipmunk)return;
        const layer=pdg.createSpriteLayer();let access;
        try{layer.setUseChipmunkPhysics(false);expect(pdg.chipmunk.getSpace(layer)).toBeNull();
            layer.setUseChipmunkPhysics(true);access=pdg.chipmunk.getSpace(layer);
            expect(access instanceof pdg.ChipmunkSpace).toBe(true);expect(access.setCollisionSlop(.2)).toBe(access);expect(access.getCollisionSlop()).toBeCloseTo(.2,6);
            layer.setUseChipmunkPhysics(false);expect(()=>access.getCollisionSlop()).toThrow();
            layer.setUseChipmunkPhysics(true);expect(pdg.chipmunk.getSpace(layer)).toBe(access);
            expect('getSpace' in layer).toBe(false);expect('_getChipmunkSpace' in layer).toBe(false);
        }finally{pdg.cleanupLayer(layer);}
        expect(()=>access.getCollisionSlop()).toThrow();
    });
    it('is optional and encodes copied exact primitive requests',function(){
        if(!pdg.chipmunk){expect(pdg.chipmunk).toBeUndefined();return;}
        const c=pdg.chipmunk,p=new pdg.Point(0,0),q=new pdg.Point(2,0);
        const factories=[()=>c.pinJoint(p,q),()=>c.slideJoint(p,q,1,3),()=>c.pivotJoint(p,q),()=>c.grooveJoint(p,q,p),()=>c.springJoint(p,q,2,10,1),()=>c.rotarySpring(.2,5,1),()=>c.rotaryLimit(-.5,.5),()=>c.ratchet(.2),()=>c.gear(2),()=>c.motor(1,10)];
        factories.forEach(make=>{const a=make(),copy=a.clone();expect(copy instanceof pdg.JointAttributes).toBe(true);expect(copy.getSegments()).toEqual(a.getSegments());expect(copy.getAnchorA()).toEqual(a.getAnchorA());expect(copy.getAnchorB()).toEqual(a.getAnchorB());});
        expect(()=>c.gear(0)).toThrow();expect(()=>c.grooveJoint(p,p,p)).toThrow();expect(()=>c.springJoint(p,q,-1,1,1)).toThrow();
    });
    it('registers every exact primitive in the same public Joint collection',function(){
        if(!pdg.chipmunk)return;
        const layer=pdg.createSpriteLayer();layer.setUseChipmunkPhysics(true);
        try{
            const a=layer.createSprite().setupPhysicsBody(),ownerB=layer.createSprite();ownerB.setLocation(2,0);const b=ownerB.setupPhysicsBody();
            const c=pdg.chipmunk,p=new pdg.Point(),q=new pdg.Point(1,0);
            const definitions=[c.pinJoint(p,p),c.slideJoint(p,p,1,3),c.pivotJoint(p,p),c.grooveJoint(p,q,p),
                c.springJoint(p,p,2,10,1),c.rotarySpring(0,10,1),c.rotaryLimit(-1,1),c.ratchet(.5),c.gear(2),c.motor(1,4)];
            const joints=definitions.map(attrs=>a.createJoint(b,attrs));expect(a.getJointCount()).toBe(10);expect(b.getJointCount()).toBe(10);
            joints.forEach((joint,index)=>{expect(a.getJoint(index)).toBe(joint);expect(b.getJoint(index)).toBe(joint);expect(joint.getBodyB()).toBe(b);});
            a.disconnect(b);expect(a.getJointCount()).toBe(0);expect(b.getJointCount()).toBe(0);
            joints.forEach(joint=>expect(joint.isActive()).toBe(false));
        }finally{pdg.cleanupLayer(layer);}
    });
    it('selects an exact constraint through ordinary createJoint',function(){
        if(!pdg.chipmunk)return;
        const layer=pdg.createSpriteLayer();layer.setUseChipmunkPhysics(true);
        const a=layer.createSprite(),b=layer.createSprite();b.setLocation(2,0);a.setupPhysicsBody();b.setupPhysicsBody();
        const attrs=pdg.chipmunk.pinJoint(new pdg.Point(),new pdg.Point());
        const j=a.physics.createJoint(b.physics,attrs);expect(j instanceof pdg.Joint).toBe(true);
        expect(a.physics.getJointCount()).toBe(1);expect(a.physics.getJoint(0)).toBe(j);
        expect(()=>new pdg.JointIKChain([j]).solve({x:1,y:0,angle:0})).toThrow();
        const saved=j.getAttributes().clone();j.resetAttributes(saved);expect(j.isActive()).toBe(true);
        j.disconnect();expect(a.physics.getJointCount()).toBe(0);pdg.cleanupLayer(layer);
    });
});
