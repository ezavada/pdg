describe('Registered IK controllers',function(){
    function fixture(){const sprite=new pdg.Sprite(),parts=['shoulder','upper','forearm','hand'].map(name=>sprite.createPart(name));for(let i=1;i<parts.length;++i){parts[i].setLocation(10,0);parts[i].setParentPart(parts[i-1]);}return {sprite,parts};}
    it('runs CCD through the shared controller and preserves the solver in snapshots',function(){
        const f=fixture(),c=f.sprite.createIK(f.parts,pdg.solverCCDIK,{maxIterations:256,tolerance:.001});
        c.setTarget(new pdg.Point(15,15));expect(c.solve().positionError).toBeLessThan(.001);
        const writer=new pdg.Serializer();f.sprite.serialize(writer);const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());
        const copy=new pdg.Sprite();copy.deserialize(reader);const restored=copy.getIKControllers()[0];
        restored.setTarget(new pdg.Point(12,18));c.setTarget(new pdg.Point(12,18));
        const actual=restored.solve(),expected=c.solve();expect(actual.positionError).toBeLessThan(.001);expect(actual.iterations).toBe(expected.iterations);
        restored.getChain().forEach((part,index)=>expect(part.getRotation()).toBeCloseTo(f.parts[index].getRotation(),5));
        restored.dispose();c.dispose();
    });
    it('exposes optional retained Animated endpoint control without registering chains',function(){
        const f=fixture();expect(getTestIKTarget(f.parts[3])).toBe(pdg.NoIK);expect(pdg.NoIK.isPresent()).toBe(false);
        expect(pdg.NoIK.moveTo(new pdg.Point(1,2),.5).rotateTo(1,.5)).toBe(pdg.NoIK);
        const c=f.sprite.createIK(f.parts),target=getTestIKTarget(f.parts[3]);
        expect(target instanceof pdg.IKTarget).toBe(true);expect(target instanceof pdg.Animated).toBe(true);
        expect(target).toBe(getTestIKTarget(f.parts[3]));expect(target.isPresent()).toBe(true);expect(target.hasTarget()).toBe(false);
        c.dispose();expect(target.isPresent()).toBe(false);expect(getTestIKTarget(f.parts[3])).toBe(pdg.NoIK);
    });
    it('clears controller-owned endpoint motion without republishing it',function(){
        const f=fixture(),c=f.sprite.createIK(f.parts);c.setTarget(new pdg.Point(15,10));
        const target=getTestIKTarget(f.parts[3]);expect(target.hasTarget()).toBe(true);expect(target.getError()).toBe('');
        target.moveTo(new pdg.Point(20,10),1,pdg.linearTween);c.clearTarget(0);
        expect(target.hasTarget()).toBe(false);expect(target.hasScheduledAnimations()).toBe(false);
        advanceTestAnimation(target,1);c.solve();expect(target.hasTarget()).toBe(false);c.dispose();
        expect(target.getError()).toBe('');expect(pdg.NoIK.getError()).toBe('');
    });
    it('keeps explicit controller selection until a new endpoint request selects the shortest prefix',function(){
        const f=fixture(),seen=[],long=f.sprite.createIK(f.parts,input=>{seen.push(input.transforms.length);return pdg.solverFABRIK(input);}),short=f.sprite.createIK(f.parts.slice(1),input=>{seen.push(input.transforms.length);return pdg.solverFABRIK(input);});
        long.setTarget(new pdg.Point(15,10));const target=getTestIKTarget(f.parts[3]);advanceTestAnimation(target,.1);expect(seen).toEqual([4]);
        seen.length=0;target.setLocation(new pdg.Point(20,10));short.solve();expect(seen).toEqual([3]);
        short.dispose();expect(target.isPresent()).toBe(true);expect(target.hasTarget()).toBe(false);advanceTestAnimation(target,1);expect(target.hasTarget()).toBe(false);long.dispose();
    });
    it('records Part IK selection relative to each Sprite playing the script',function(){
        const name='relative-part-ik',f=fixture(),other=fixture(),c=f.sprite.createIK(f.parts),d=other.sprite.createIK(other.parts),scene=new pdg.Scene(),otherScene=new pdg.Scene();
        scene.setManual(true);otherScene.setManual(true);scene.createSpriteLayer().addSprite(f.sprite);otherScene.createSpriteLayer().addSprite(other.sprite);
        pdg.Animated.deleteScript(name);
        try{
            const definition=pdg.Animated.defineScript(name),selected=getTestIKTarget(definition.getPart('hand'));
            selected.moveTo(new pdg.Point(20,10),.5,pdg.linearTween);
            f.sprite.playScript(name);other.sprite.playScript(name);pdg.Animated.deleteScript(name);
            expect(()=>selected.moveBy(new pdg.Offset(1,0),.1)).toThrow();
            scene.advance(.25);expect(getTestIKTarget(f.parts[3]).getLocation().y).toBeCloseTo(5,5);
            expect(getTestIKTarget(other.parts[3]).hasTarget()).toBe(false);
            otherScene.advance(.25);otherScene.advance(.25);expect(getTestIKTarget(other.parts[3]).getLocation().y).toBeCloseTo(10,5);
            scene.advance(.25);expect(getTestIKTarget(f.parts[3]).getLocation().y).toBeCloseTo(10,5);
            c.solve();d.solve();expect(c.getError()).toBe('');expect(c.getResult().actualError).toBeLessThan(.01);expect(getTestIKTarget(f.parts[3]).isTargetReached()).toBe(true);
        }finally{c.dispose();d.dispose();scene.dispose();otherScene.dispose();pdg.Animated.deleteScript(name);}
    });
    it('validates relative selector blocks before publishing a script',function(){
        const name='unclosed-relative-ik',f=fixture();pdg.Animated.deleteScript(name);
        try{const definition=pdg.Animated.defineScript(name),selected=getTestIKTarget(definition.getPart('hand'));
            selected.series().moveTo(new pdg.Point(20,10),.5);
            expect(()=>f.sprite.playScript(name)).toThrow();selected.endSeries();
            expect(()=>definition.endScript()).not.toThrow();expect(()=>selected.moveTo(new pdg.Point(1,2),.1)).toThrow();
        }finally{pdg.Animated.deleteScript(name);}
    });
    it('resumes relative Part IK script selections from a Sprite snapshot',function(){
        const name='snapshot-relative-ik',f=fixture(),c=f.sprite.createIK(f.parts),scene=new pdg.Scene();scene.setManual(true);scene.createSpriteLayer().addSprite(f.sprite);pdg.Animated.deleteScript(name);
        let copyScene,copy;
        try{getTestIKTarget(pdg.Animated.defineScript(name).getPart('hand')).moveTo(new pdg.Point(20,10),.5,pdg.linearTween);
            f.sprite.playScript(name);scene.advance(.25);
            const writer=new pdg.Serializer();f.sprite.serialize(writer);
            const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());copy=new pdg.Sprite();copy.deserialize(reader);
            copyScene=new pdg.Scene();copyScene.setManual(true);copyScene.createSpriteLayer().addSprite(copy);
            copyScene.advance(.25);expect(getTestIKTarget(copy.findPart('hand')).getLocation().y).toBeCloseTo(10,5);
            expect(getTestIKTarget(f.parts[3]).getLocation().y).toBeCloseTo(5,5);
        }finally{c.dispose();if(copy)copy.getIKControllers().forEach(controller=>controller.dispose());if(copyScene)copyScene.dispose();scene.dispose();pdg.Animated.deleteScript(name);}
    });
    it('treats missing Parts and unregistered IK endpoints as inert script selections',function(){
        for(const part of ['hand','missing']){const name='optional-relative-ik-'+part,f=fixture(),scene=new pdg.Scene();scene.setManual(true);scene.createSpriteLayer().addSprite(f.sprite);pdg.Animated.deleteScript(name);
            try{getTestIKTarget(pdg.Animated.defineScript(name).getPart(part)).moveTo(new pdg.Point(20,10),.5);f.sprite.playScript(name);expect(()=>scene.advance(.5)).not.toThrow();expect(getTestIKTarget(f.parts[3])).toBe(pdg.NoIK);}
            finally{scene.dispose();pdg.Animated.deleteScript(name);}
        }
    });
    it('animates desired target coordinates while preserving link geometry',function(){
        const f=fixture(),c=f.sprite.createIK(f.parts),target=getTestIKTarget(f.parts[3]);
        try{
            target.moveTo(new pdg.Point(10,10),1,pdg.linearTween);advanceTestAnimation(target,.5);
            expect(target.getLocation().x).toBeCloseTo(20,5);expect(target.getLocation().y).toBeCloseTo(5,5);
            c.solve();expect(c.getResult().positionError).toBeLessThan(.02);
            for(let i=1;i<4;++i)expect(f.parts[i].getLocation().x).toBe(10);
            advanceTestAnimation(target,.5);c.solve();expect(target.getLocation().x).toBeCloseTo(10,5);
            expect(target.isTargetReached()).toBe(true);target.clearTarget();expect(target.hasTarget()).toBe(false);
        }finally{c.dispose();}
    });
    it('records endpoint movement and rotation through the Animated script pattern',function(){
        const f=fixture(),c=f.sprite.createIK(f.parts),target=getTestIKTarget(f.parts[3]),name='ik-target-script';
        pdg.Animated.deleteScript(name);
        try{
            pdg.Animated.defineScript(name).moveTo(new pdg.Point(20,10),.5,pdg.linearTween)
                .andThen().rotateTo(.4,.5,pdg.linearTween).endScript();
            target.playScript(name);advanceTestAnimation(target,.5);c.solve();expect(target.getLocation().y).toBeCloseTo(10,5);
            advanceTestAnimation(target,.5);c.solve();expect(f.parts[3].getTransform(pdg.partSpace_World).b).toBeCloseTo(Math.sin(.4),4);
        }finally{c.dispose();pdg.Animated.deleteScript(name);}
    });
    it('uses the default return duration when sequencing scripted IK release',function(){
        const f=fixture(),c=f.sprite.createIK(f.parts),target=getTestIKTarget(f.parts[3]),name='ik-release-script';
        pdg.Animated.deleteScript(name);
        try{
            pdg.Animated.defineScript(name).clearTarget().andThen().moveTo(new pdg.Point(20,10)).endScript();
            target.playScript(name);advanceTestAnimation(target,.25);expect(target.hasTarget()).toBe(false);
            advanceTestAnimation(target,.25);expect(target.hasTarget()).toBe(true);expect(target.getLocation().y).toBeCloseTo(10,5);
        }finally{c.dispose();pdg.Animated.deleteScript(name);}
    });
    it('preserves endpoint tracks and coordinate space in Sprite snapshots',function(){
        const f=fixture(),c=f.sprite.createIK(f.parts),target=getTestIKTarget(f.parts[3]);
        try{
            target.setSpace(pdg.partSpace_Sprite).moveTo(new pdg.Point(10,10),1,pdg.linearTween);advanceTestAnimation(target,.25);
            const writer=new pdg.Serializer();f.sprite.serialize(writer);
            const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());const copy=new pdg.Sprite();copy.deserialize(reader);
            const restored=getTestIKTarget(copy.findPart('hand'));expect(restored.getSpace()).toBe(pdg.partSpace_Sprite);
            expect(restored.getLocation().x).toBeCloseTo(25,5);advanceTestAnimation(restored,.75);
            expect(restored.getLocation().x).toBeCloseTo(10,5);expect(restored.getLocation().y).toBeCloseTo(10,5);
            copy.getIKControllers()[0].solve();expect(restored.isTargetReached()).toBe(true);copy.getIKControllers()[0].dispose();
        }finally{c.dispose();}
    });
    it('uses rig physics settings for temporary IK pulling and restores prior control',function(){
        const layer=pdg.createSpriteLayer();try{
            layer.setUseChipmunkPhysics(true);const sprite=layer.createSpriteFromSpriterFile(process.cwd()+'/data/spriter-regression/arm.scml');
            expect(sprite.enableAnimationPose('reference')).toBe(true);sprite.pauseAnimation();sprite.setupRigPhysics(30);
            sprite.setRigPhysicsMode(pdg.rigPhysics_Kinematic);
            const c=sprite.createIK(['shoulder','forearm','hand']),hand=sprite.findPart('hand');
            getTestIKTarget(hand).setPhysicsMode(pdg.rigPhysics_Driven);
            expect(sprite.getRigPhysicsMode('forearm')).toBe(pdg.rigPhysics_Driven);
            expect(sprite.getRigPhysicsDriveSettings('forearm').maxTorque).toBeGreaterThan(0);
            getTestIKTarget(hand).moveBy(new pdg.Offset(0,2),.2,pdg.linearTween);
            const writer=new pdg.Serializer();sprite.serialize(writer);const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());
            const copy=new pdg.Sprite();copy.deserialize(reader);const restored=copy.findPart('hand');
            expect(copy.getRigPhysicsMode('forearm')).toBe(pdg.rigPhysics_Driven);
            getTestIKTarget(restored).clearTarget(0);expect(copy.getRigPhysicsMode('forearm')).toBe(pdg.rigPhysics_Kinematic);
            copy.getIKControllers()[0].dispose();copy.removeRigPhysics(0);
            c.clearTarget(0);
            expect(getTestIKTarget(hand).hasTarget()).toBe(false);
            expect(sprite.getRigPhysicsMode('forearm')).toBe(pdg.rigPhysics_Kinematic);
            c.dispose();expect(getTestIKTarget(hand)).toBe(pdg.NoIK);
        }finally{pdg.cleanupLayer(layer);}
    });
    it('projects physical animation targets onto the shared Joint mounting geometry',function(){
        const layer=pdg.createSpriteLayer();try{
            layer.setUseChipmunkPhysics(true);const sprite=layer.createSpriteFromSpriterFile(process.cwd()+'/data/spriter-regression/arm.scml');
            sprite.enableAnimationPose('reference');sprite.pauseAnimation();sprite.setupRigPhysics(30);
            const part=sprite.findPart('forearm'),reference=sprite.getAnimationBoneTransform('forearm',pdg.animationSpace_Local);
            let sampled;const modifier=sprite.addAnimationModifier(view=>{sampled=view.getLocalTransform('forearm');},pdg.animationStage_PostConstraint);
            sprite.setAnimationBoneTransform('forearm',Object.assign({},reference,{x:reference.x+5}));
            expect(sampled.x).toBeCloseTo(reference.x,5);expect(sampled.y).toBeCloseTo(reference.y,5);
            part.getJoint().resetAttributes(part.getJoint().getAttributes().setAnchorA(new pdg.Point(reference.x+2,reference.y)));
            sprite.getAnimationPose();expect(sampled.x).toBeCloseTo(reference.x+2,5);
            sprite.removeAnimationModifier(modifier);sprite.removeRigPhysics(0);
            expect(sprite.getAnimationBoneTransform('forearm',pdg.animationSpace_Local).x).toBeCloseTo(reference.x+5,5);
        }finally{pdg.cleanupLayer(layer);}
    });
    it('reports arrival and limit obstruction as Sprite animation events',function(){
        const layer=pdg.createSpriteLayer();try{
            layer.setUseChipmunkPhysics(false);const sprite=layer.createSprite(),parts=['root','middle','tip'].map(n=>sprite.createPart(n));
            parts[1].setLocation(10,0).setParentPart(parts[0]);parts[2].setLocation(10,0).setParentPart(parts[1]);
            const c=sprite.createIK(parts);let arrived,obstructed;
            const a=sprite.onIKTargetReached(e=>{arrived=e;return true;}),b=sprite.onIKTargetObstructed(e=>{obstructed=e;return true;});
            getTestIKTarget(parts[2]).moveTo(new pdg.Point(10,10));
            waitsFor(()=>!!arrived,'IK arrival event',1500);
            runs(()=>{expect(arrived.partId).toBe(parts[2].getId());expect(arrived.reason).toBe(0);
                parts[0].getJoint();parts[1].getJoint().updateAttributes(new pdg.JointAttributes().setAngleLimits(0,0));
                getTestIKTarget(parts[2]).moveTo(new pdg.Point(0,0));});
            waitsFor(()=>!!obstructed,'IK obstruction event',1500);
            runs(()=>{expect(obstructed.partId).toBe(parts[2].getId());expect(obstructed.reason).toBe(1);c.dispose();pdg.cleanupLayer(layer);});
        }catch(error){pdg.cleanupLayer(layer);throw error;}
    });
    it('customizes generated rig geometry through Parts and keeps shared Joints',function(){
        const layer=pdg.createSpriteLayer();try{
            layer.setUseChipmunkPhysics(true);const sprite=layer.createSpriteFromSpriterFile(process.cwd()+'/data/spriter-regression/arm.scml');
            expect(sprite.enableAnimationPose('reference')).toBe(true);sprite.pauseAnimation();
            const part=sprite.findPart('forearm'),joint=part.getJoint();sprite.setupRigPhysics(30);
            expect(part.isBoundToBone()).toBe(true);expect(part.getJoint()).toBe(joint);
            part.collider.setCircle(2).setCategory(4).setCollisionMask(8);
            part.physics.setMass(4).setMomentOfInertia(8);
            expect(part.collider.getCircleRadius(part.collider.getShapeId(0))).toBe(2);
            expect(part.physics.getMomentOfInertia()).toBe(8);
            const before=part.physics.getState();sprite.setRigPhysicsRootMode(pdg.rigRoot_Fixed);
            expect(sprite.getRigPhysicsRootMode()).toBe(pdg.rigRoot_Fixed);expect(part.physics.getState()).toEqual(before);
            const writer=new pdg.Serializer();sprite.serialize(writer);const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());
            const copy=new pdg.Sprite();copy.deserialize(reader);const restored=copy.findPart('forearm');
            expect(restored.collider.getCategory()).toBe(4);expect(restored.physics.getMomentOfInertia()).toBe(8);
            copy.removeRigPhysics(0);sprite.removeRigPhysics(0);
        }finally{pdg.cleanupLayer(layer);}
    });
    it('lets builtin FABRIK select either two-segment bend branch',function(){
        const input={transforms:[{x:0,y:0,rotation:0},{x:10,y:0,rotation:0},{x:10,y:0,rotation:0}],parent:{x:0,y:0,rotation:0},target:{x:10,y:10},minimum:[-Math.PI,-Math.PI],maximum:[Math.PI,Math.PI],options:{tolerance:1e-5,maxIterations:128}};
        for(const bend of [-1,1]){input.options.bendDirection=bend;const output=pdg.solverFABRIK(input);
            expect(output.rotations[1]*bend).toBeGreaterThan(0);
            const a=output.rotations[0],b=a+output.rotations[1];
            expect(10*Math.cos(a)+10*Math.cos(b)).toBeCloseTo(10,4);expect(10*Math.sin(a)+10*Math.sin(b)).toBeCloseTo(10,4);
        }
    });
    it('uses the permitted bend when a target crosses an almost straight limb',function(){
        for(const incoming of [.02,-.02]){
            const output=pdg.solverFABRIK({transforms:[{x:0,y:0,rotation:Math.PI/2},{x:40,y:0,rotation:incoming},{x:40,y:0,rotation:0}],parent:{x:0,y:0,rotation:0},target:{x:20,y:60},minimum:[.5,.01],maximum:[2.5,2.6],options:{tolerance:1e-5,maxIterations:128}});
            const a=output.rotations[0],b=a+output.rotations[1];
            expect(output.rotations[1]).toBeGreaterThan(0);
            expect(Math.hypot(40*Math.cos(a)+40*Math.cos(b)-20,40*Math.sin(a)+40*Math.sin(b)-60)).toBeLessThan(1e-5);
        }
    });
    it('applies solved rotations in the Joint limits angular branch',function(){
        const f=fixture(),parts=f.parts.slice(1),c=f.sprite.createIK(parts);
        try{
            parts[1].getJoint().updateAttributes(new pdg.JointAttributes().setAngleLimits(2*Math.PI+.01,2*Math.PI+2.6));
            getTestIKTarget(parts[2]).moveTo(new pdg.Point(20,10));c.solve();
            expect(c.getResult().positionError).toBeLessThan(.02);expect(c.getResult().limited).toBe(false);
        }finally{c.dispose();}
    });
    it('converges on almost straight targets without stretching segments',function(){
        const output=pdg.solverFABRIK({transforms:[{x:0,y:0,rotation:0},{x:40,y:0,rotation:.01},{x:40,y:0,rotation:0}],parent:{x:0,y:0,rotation:0},target:{x:79.999,y:0},minimum:[-Math.PI,0],maximum:[Math.PI,Math.PI],options:{tolerance:1e-5,maxIterations:128,bendDirection:1}});
        const a=output.rotations[0],b=a+output.rotations[1];
        expect(Math.hypot(40*Math.cos(a)+40*Math.cos(b)-79.999,40*Math.sin(a)+40*Math.sin(b))).toBeLessThan(1e-5);
    });
    it('registers a chain once and targets its receiving tip',function(){const f=fixture(),c=f.sprite.createIK(f.parts);expect(c instanceof pdg.IKController).toBe(true);expect(()=>f.sprite.createIK(f.parts)).toThrow();expect(c.getChain()).toEqual(f.parts);getTestIKTarget(f.parts[3]).setLocation(new pdg.Point(15,15));c.solve();expect(c.getError()).toBe('');expect(c.getResult().positionError).toBeLessThan(.02);expect(getTestIKTarget(f.parts[3]).isTargetReached()).toBe(true);c.dispose();expect(c.isPresent()).toBe(false);expect(getTestIKTarget(f.parts[3]).isPresent()).toBe(false);expect(()=>getTestIKTarget(f.parts[3]).setLocation(new pdg.Point())).not.toThrow();});
    it('uses the shortest registered prefix and accepts middle-of-chain targets',function(){const f=fixture(),seen=[],long=f.sprite.createIK(f.parts,input=>{seen.push(input.transforms.length);return pdg.solverFABRIK(input);}),short=f.sprite.createIK(f.parts.slice(1),input=>{seen.push(input.transforms.length);return pdg.solverFABRIK(input);});getTestIKTarget(f.parts[2]).setLocation(new pdg.Point(15,5));short.solve();expect(seen).toEqual([2]);expect(short.getError()).toBe('');expect(long.getResult().iterations).toBe(0);short.dispose();long.dispose();});
    it('solves shorter prefixes first and preserves their solved rotations',function(){const f=fixture(),seen=[],c=f.sprite.createIK(f.parts,input=>{seen.push({count:input.transforms.length,locked:input.locked.slice(),rotations:input.transforms.map(t=>t.rotation)});return pdg.solverFABRIK(input);});getTestIKTarget(f.parts[3]).setLocation(new pdg.Point(-15,10));getTestIKTarget(f.parts[2]).setLocation(new pdg.Point(15,10));c.solve();expect(seen.map(x=>x.count)).toEqual([3,4]);expect(seen[1].locked).toEqual([true,true,false]);expect(f.parts[0].getRotation()).toBeCloseTo(seen[1].rotations[0],5);expect(f.parts[1].getRotation()).toBeCloseTo(seen[1].rotations[1],5);expect(c.getResult().blocked).toBe(true);c.dispose();});
    it('uses shared Joint limits and contains bad callback results',function(){const f=fixture();f.parts[1].getJoint().updateAttributes(new pdg.JointAttributes().setAngleLimits(-.1,.1));let invalid=false;const c=f.sprite.createIK(f.parts,input=>invalid?{rotations:[NaN]}:{rotations:[0,2,0]});c.setTarget(new pdg.Point(30,0));c.solve();expect(f.parts[1].getRotation()).toBeCloseTo(.1,5);expect(c.getResult().limited).toBe(true);const before=f.parts.map(p=>p.getRotation());invalid=true;c.solve();expect(c.getError().length).toBeGreaterThan(0);expect(f.parts.map(p=>p.getRotation())).toEqual(before);c.dispose();});
    it('exposes FABRIK as an ordinary solver callback',function(){const input={transforms:[{x:0,y:0,rotation:0},{x:10,y:0,rotation:0},{x:10,y:0,rotation:0}],parent:{x:0,y:0,rotation:0},target:{x:10,y:10},minimum:[-Math.PI,-Math.PI],maximum:[Math.PI,Math.PI],options:{tolerance:.01,maxIterations:64}};const output=pdg.solverFABRIK(input);expect(output.rotations.length).toBe(2);expect(output.iterations).toBeGreaterThan(0);});
    it('contains throwing and asynchronous solvers without changing the pose',function(){
        for(const solver of [()=>{throw new Error('solver failed');},()=>Promise.resolve({rotations:[0,0,0]})]){
            const f=fixture(),c=f.sprite.createIK(f.parts,solver);
            try{
                c.setTarget(new pdg.Point(15,15));
                const before=f.parts.map(p=>p.getRotation());
                expect(()=>c.solve()).not.toThrow();
                expect(c.getError().length).toBeGreaterThan(0);
                expect(c.getResult().reached).toBe(false);
                expect(f.parts.map(p=>p.getRotation())).toEqual(before);
            }finally{c.dispose();}
        }
    });
    it('saves builtin chains and targets and enumerates restored controllers',function(){const f=fixture(),c=f.sprite.createIK(f.parts);c.setTarget(new pdg.Point(15,15));c.solve();const writer=new pdg.Serializer();f.sprite.serialize(writer);const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());const copy=new pdg.Sprite();copy.deserialize(reader);const restored=copy.getIKControllers();expect(restored.length).toBe(1);expect(restored[0].getChain().map(p=>p.getName())).toEqual(['shoulder','upper','forearm','hand']);expect(restored[0].solve().positionError).toBeLessThan(.02);restored[0].dispose();c.dispose();});
    it('exposes constrained desired poses to post-constraint callbacks and bounds their edits',function(){
        const layer=pdg.createSpriteLayer();try{
            layer.setUseChipmunkPhysics(false);const sprite=layer.createSpriteFromSpriterFile(process.cwd()+'/data/spriter-regression/arm.scml');
            expect(sprite.enableAnimationPose('reference')).toBe(true);sprite.pauseAnimation();
            sprite.findPart('hand').getJoint().updateAttributes(new pdg.JointAttributes().setAngleLimits(-.1,.1));
            sprite.addAnimationModifier(view=>{const t=view.getLocalTransform('hand');t.rotation=.5;view.setLocalTransform('hand',t);},pdg.animationStage_PreConstraint);
            let observed;
            sprite.addAnimationModifier(view=>{const t=view.getLocalTransform('hand');observed=t.rotation;t.rotation=-.5;view.setLocalTransform('hand',t);},pdg.animationStage_PostConstraint);
            const result=sprite.getAnimationBoneTransform('hand',pdg.animationSpace_Local);
            expect(observed).toBeCloseTo(.1,6);expect(result.rotation).toBeCloseTo(-.1,6);
        }finally{pdg.cleanupLayer(layer);}
    });
    it('measures rig IK at the bone tip rather than the capsule center',function(){
        const layer=pdg.createSpriteLayer();try{
            layer.setUseChipmunkPhysics(true);const sprite=layer.createSpriteFromSpriterFile(process.cwd()+'/data/spriter-regression/arm.scml');
            expect(sprite.enableAnimationPose('reference')).toBe(true);sprite.pauseAnimation();sprite.setupRigPhysics(30);
            sprite.setRigPhysicsMode(pdg.rigPhysics_Kinematic);
            const tip=sprite.getAnimationBoneTransform('hand',pdg.animationSpace_World);
            const controller=sprite.createIK(['shoulder','forearm','hand']);controller.setTarget(new pdg.Point(tip.x,tip.y));controller.solve();
            expect(controller.getResult().actualError).toBeLessThan(.01);expect(controller.getResult().reached).toBe(true);
            expect(getTestIKTarget(sprite.findPart('hand')).isTargetReached()).toBe(true);controller.dispose();
        }finally{pdg.cleanupLayer(layer);}
    });
    it('does not silently discard a custom solver when saving',function(){const f=fixture(),c=f.sprite.createIK(f.parts,input=>pdg.solverFABRIK(input));expect(()=>f.sprite.serialize(new pdg.Serializer())).toThrow();c.dispose();expect(()=>f.sprite.serialize(new pdg.Serializer())).not.toThrow();});
    it('targets a loaded rig through the same controller and keeps builtin IK portable',function(){const layer=pdg.createSpriteLayer();try{layer.setUseChipmunkPhysics(false);const sprite=layer.createSpriteFromSpriterFile(process.cwd()+'/data/spriter-regression/arm.scml');expect(sprite.enableAnimationPose('reference')).toBe(true);sprite.pauseAnimation();const c=sprite.createIK(['shoulder','forearm','hand']);getTestIKTarget(sprite.findPart('hand')).setSpace(pdg.partSpace_Sprite).setLocation(new pdg.Point(12,8));const pose=sprite.getAnimationPose();expect(c.getError()).toBe('');expect(c.getResult().positionError).toBeLessThan(.02);const writer=new pdg.Serializer();sprite.serialize(writer);expect(writer.getDataPtr()).toBeDefined();c.dispose();}finally{pdg.cleanupLayer(layer);}});
});
