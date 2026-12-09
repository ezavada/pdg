describe('Mechanical joint public API', function() {
    function fixture(){const sprite=new pdg.Sprite(),a=sprite.setupPhysicsBody(),part=sprite.createPart('child');part.setLocation(2,0);return {sprite,a,part,b:part.setupPhysicsBody()};}
    it('patches jiggle directly without replacing other joint settings',function(){
        const f=fixture(),joint=f.a.createJoint(f.b,pdg.hingeJoint().setMaxTorque(12));
        try{
            expect(joint.setLag(.15).setTremor(.02,4).setImprecision(.03,2).setCorrectionRate(3).setJiggleSeed(42).setJiggleEnabled(true)).toBe(joint);
            const a=joint.getAttributes(),j=a.getJiggle();
            expect(a.getMaxTorque()).toBe(12);expect(j.getLag()).toBe(.15);
            expect(j.getTremor()).toBe(.02);expect(j.getTremorFrequency()).toBe(4);
            expect(j.getImprecision()).toBe(.03);expect(j.getCorrectionRate()).toBe(3);
            expect(j.getSeed()).toBe(42);expect(j.getEnabled()).toBe(true);
            expect(()=>joint.setLag(-1)).toThrow();expect(joint.getAttributes().getJiggle().getLag()).toBe(.15);
        }finally{joint.disconnect();}
    });
    it('selects the primary jiggle motion for custom paths, swivels and slides',function(){
        const f=fixture(),definitions=[new pdg.JointAttributes().addPivot('elbow'),pdg.swivelJoint(2),pdg.slideJoint(new pdg.Vector(1,0))];
        for(const definition of definitions){const joint=f.a.createJoint(f.b,definition);
            try{joint.setLag(.15).setTremor(.02,4);const actual=joint.getAttributes(),id=definition.getSegments()[0].id;
                expect(actual.getJiggle().getLag()).toBe(.15);expect(actual.getJiggle(id).getTremor()).toBe(.02);
                if(id==='pivotA'){joint.updateAttributes(new pdg.JointAttributes().setJiggle(new pdg.JiggleAttributes().setLag(.3),'pivotB'));expect(joint.getAttributes().getJiggle('pivotB').getLag()).toBe(.3);expect(joint.getAttributes().getJiggle().getLag()).toBe(.15);}
            }finally{joint.disconnect();}
        }
        const pending=new pdg.JointAttributes().setJiggle(new pdg.JiggleAttributes().setLag(.2)).addPivot('custom'),joint=f.a.createJoint(f.b,pending.clone());
        try{expect(pending.getJiggle().getLag()).toBe(.2);expect(joint.getAttributes().getJiggle('custom').getLag()).toBe(.2);}finally{joint.disconnect();}
        const fixed=f.a.createJoint(f.b,pdg.fixedJoint());try{expect(()=>fixed.setLag(.1)).toThrow();}finally{fixed.disconnect();}
    });
    it('updates limits beyond the creation coordinate without resetting the joint',function(){
        const a=new pdg.Sprite(),b=new pdg.Sprite();a.setupPhysicsBody();b.setupPhysicsBody();
        const joint=a.physics.createJoint(b.physics,pdg.hingeJoint());
        joint.updateAttributes(new pdg.JointAttributes().setAngleLimits(.1,.5));
        expect(joint.getAttributes().getSegments()[0].motion.getMinimum()).toBeCloseTo(.1,6);
        expect(joint.getAttributes().getSegments()[0].motion.getMaximum()).toBeCloseTo(.5,6);
        joint.updateAttributes(new pdg.JointAttributes().setAngleLimits(-.5,-.1));
        expect(joint.getAttributes().getSegments()[0].motion.getMaximum()).toBeCloseTo(-.1,6);
        const before=joint.getAttributes();
        expect(()=>joint.updateAttributes(new pdg.JointAttributes().setAngleLimits(.5,-.5))).toThrow();
        expect(joint.getAttributes().getSegments()[0].motion.getMaximum()).toBe(before.getSegments()[0].motion.getMaximum());
        joint.disconnect();
    });
    it('applies unnamed angular patches to the primary pivot without changing the second',function(){
        const f=fixture(),definition=new pdg.JointAttributes().addPivot('shoulder').addFixed('arm',new pdg.Point(3,0))
            .addPivot('wrist',new pdg.PivotMotionAttributes().setLimits(-.2,.3)),joint=f.a.createJoint(f.b,definition);
        try{
            joint.updateAttributes(new pdg.JointAttributes().setAngleLimits(-.4,.5).clone());
            let captured=joint.getAttributes();expect(captured.getMinimumAngle()).toBe(-.4);
            expect(captured.getSegments()[2].motion.getMaximum()).toBe(.3);
            joint.updateAttributes(new pdg.JointAttributes().setSegmentAttributes('wrist',new pdg.PivotMotionAttributes().setLimits(-.1,.2)));
            expect(joint.getAttributes().getMinimumAngle()).toBe(-.4);
            joint.updateAttributes(new pdg.JointAttributes().clearAngleLimits());captured=joint.getAttributes();
            expect(captured.getAngleLimitsEnabled()).toBe(false);expect(captured.getSegments()[2].motion.getMinimum()).toBe(-.1);
            joint.resetAttributes(pdg.swivelJoint(3));joint.updateAttributes(new pdg.JointAttributes().setAngleLimits(-.3,.6));
            captured=joint.getAttributes();expect(captured.getSegments()[0].id).toBe('pivotA');
            expect(captured.getMaximumAngle()).toBe(.6);expect(captured.getSegments()[2].motion.getMaximum()).toBe(Infinity);
            joint.resetAttributes(pdg.fixedJoint());expect(()=>joint.updateAttributes(new pdg.JointAttributes().setAngleLimits(-.1,.1))).toThrow();
        }finally{joint.disconnect();}
    });
    it('copies per-coordinate jiggle settings and merges tuning independently',function(){
        const f=fixture(),settings=new pdg.JiggleAttributes().setLag(.15).setTremor(.02,3).setImprecision(.04,2).setSeed(42);
        const attributes=pdg.hingeJoint().setJiggle(settings),joint=f.a.createJoint(f.b,attributes);
        settings.setLag(9);expect(joint.getAttributes().getJiggle().getLag()).toBeCloseTo(.15,6);
        joint.updateAttributes(new pdg.JointAttributes().setJiggle(new pdg.JiggleAttributes().setCorrectionRate(8)));
        const captured=joint.getAttributes().getJiggle();expect(captured.getCorrectionRate()).toBe(8);expect(captured.getTremor()).toBeCloseTo(.02,6);
        captured.setTremor(8);expect(joint.getAttributes().getJiggle().getTremor()).toBeCloseTo(.02,6);
        expect(()=>joint.updateAttributes(new pdg.JointAttributes().setJiggle(new pdg.JiggleAttributes().setLag(.1),'missing'))).toThrow();
        expect(()=>new pdg.JiggleAttributes().setLag(-1)).toThrow();expect(()=>new pdg.JiggleAttributes().setSeed(1.5)).toThrow();
        expect(joint.resetJiggle()).toBe(joint);joint.disconnect();
    });
    it('creates copied paths and applies tuning atomically',function(){
        const f=fixture(),preset=new pdg.JointAttributes().addPivot('hinge',new pdg.PivotMotionAttributes().setLimits(-.4,.7)).setAnchorA(new pdg.Point(2,0));
        const joint=f.a.createJoint(f.b,preset);expect(joint instanceof pdg.Joint).toBe(true);expect(f.a.getJoint(0)).toBe(joint);expect(joint.getBodyB()).toBe(f.b);
        preset.setBreakForce(9);expect(joint.getAttributes().getBreakForce()).toBe(0);
        joint.updateAttributes(new pdg.JointAttributes().setSegmentAttributes('hinge',new pdg.PivotMotionAttributes().setDamping(4)));
        expect(joint.getAttributes().getSegments()[0].motion.getDamping()).toBe(4);
        expect(()=>joint.updateAttributes(new pdg.JointAttributes().setSegmentAttributes('missing',new pdg.PivotMotionAttributes().setDamping(8)))).toThrow();
        expect(joint.getAttributes().getSegments()[0].motion.getDamping()).toBe(4);
        joint.disconnect();expect(joint.isActive()).toBe(false);expect(joint.getBodyA()).toBe(pdg.PhysicsBody.NoPhysics);
    });
    it('restores the same incoming physical joint and uses its limits for IK',function(){
        const sprite=new pdg.Sprite(),root=sprite.createPart('root'),child=sprite.createPart('child'),tip=sprite.createPart('tip');
        child.setLocation(2,0);child.setParentPart(root);tip.setLocation(2,0);tip.setParentPart(child);
        const joint=child.getJoint();joint.updateAttributes(new pdg.JointAttributes().setAngleLimits(-.4,.7));joint.attachBodies(root.setupPhysicsBody(),child.setupPhysicsBody());
        const writer=new pdg.Serializer();sprite.serialize(writer);const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());const copy=new pdg.Sprite();copy.deserialize(reader);
        const restored=copy.findPart('child').getJoint();expect(copy.findPart('root').physics.getJoint(0)).toBe(restored);expect(copy.findPart('child').physics.getJoint(0)).toBe(restored);
        restored.updateAttributes(new pdg.JointAttributes().setAngleLimits(-.1,.2));
        expect(restored.getAttributes().getSegments()[0].motion.getMaximum()).toBeCloseTo(.2,6);
        restored.detachBodies();copy.findPart('child').removePhysicsBody();
        const controller=copy.createIK([copy.findPart('child'),copy.findPart('tip')]);controller.setTarget(new pdg.Point(3,1));controller.solve();
        expect(copy.findPart('child').getRotation()).toBeCloseTo(.2,5);expect(controller.getResult().limited).toBe(true);controller.dispose();
    });
    it('solves telescopic and multi-joint targets without writing body transforms',function(){
        const f=fixture(),definition=new pdg.JointAttributes().addPivot('a').addSlide('length',new pdg.Vector(1,0),new pdg.SlideAttributes().setLimits(1,5).setPosition(2)).addPivot('b');
        const joint=f.a.createJoint(f.b,definition),before=f.b.getState();const result=new pdg.JointIKChain([joint]).solve({x:0,y:3,angle:0});expect(result.converged).toBe(true);expect(f.b.getState().x).toBe(before.x);
        const child=f.sprite.createPart('tip');child.setParentPart(f.part);child.setLocation(2,0);const body=child.setupPhysicsBody();
        const second=f.b.createJoint(body,new pdg.JointAttributes().addPivot('tip').setAnchorB(new pdg.Point(-2,0)));
        const solved=new pdg.JointIKChain([joint,second]).solve({x:2,y:2},{matchOrientation:false});expect(solved.converged).toBe(true);expect(solved.frames.length).toBe(2);
    });
    it('exposes auxiliary solver settings and rejects runtime responses in portable snapshots',function(){
        const f=fixture(),joint=f.a.createJoint(f.b,new pdg.JointAttributes().addPivot('hinge').setAnchorA(new pdg.Point(2,0)));
        expect(joint.solvers).toBe(joint.solvers);joint.solvers.setIterations(8).setCorrectionRate(.1);
        expect(joint.solvers.list().some(item=>item.role==='closure'&&item.required)).toBe(true);
        joint.solvers.setResponse('hinge',sample=>-sample.velocity);
        expect(()=>f.sprite.serialize(new pdg.Serializer())).toThrow();joint.solvers.reset('hinge');
        expect(()=>f.sprite.serialize(new pdg.Serializer())).not.toThrow();
    });
});
