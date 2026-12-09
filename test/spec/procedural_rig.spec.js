describe('Procedural rigs',function(){
    function fixture(){
        const sprite=new pdg.Sprite();sprite.createRig();
        sprite.createBone('root',{length:20});
        sprite.createBone('elbow',{parent:'root',x:20,length:15});
        sprite.createBone('hand',{parent:'elbow',x:15});
        return sprite;
    }
    function snapshot(sprite){const writer=new pdg.Serializer();sprite.serialize(writer);const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());const copy=new pdg.Sprite();copy.deserialize(reader);return copy;}
    it('creates real Bones and shared Joints without an imported entity',function(){
        const sprite=new pdg.Sprite();expect(sprite.createRig()).toBe(sprite);
        expect('_editProceduralBone' in pdg.Sprite.prototype).toBe(false);
        const root=sprite.createBone('root',{length:20});
        sprite.createBone('child',{parent:root,x:20,length:10});
        expect(root.isAttached()).toBe(false);
        expect(sprite.getAnimationBoneNames()).toEqual(['root','child']);
        expect(sprite.getBone('child') instanceof pdg.Bone).toBe(true);
        expect(sprite.getBone('child').getJoint().isActive()).toBe(true);
        expect(()=>sprite.createBone('child')).toThrow();
        expect(()=>sprite.createBone('bad',{parent:'missing'})).toThrow();
        expect(()=>sprite.createBone('bad',{length:NaN})).toThrow();
        expect(()=>sprite.setBoneDefinition('root',{parent:'child'})).toThrow();
        expect(sprite.getAnimationBoneNames()).toEqual(['root','child']);
    });
    it('applies parent controls first when a child has an earlier rig ID',function(){
        const sprite=new pdg.Sprite();sprite.createRig();
        sprite.createBone('child',{x:20,length:10});
        sprite.createBone('root',{length:20});
        sprite.setBoneDefinition('child',{parent:'root',x:20,length:10});
        const child=sprite.getBone('child'),root=sprite.getBone('root');
        expect(child.getId()).toBeLessThan(root.getId());
        root.resizeTo(root.getWidth(),40,0);child.moveTo(7,0);
        for(let i=0;i<3;i++) {
            root.setRotation(.1*i);
            expect(sprite.getAnimationBoneTransform('child').x).toBeCloseTo(7,5);
            expect(sprite.getBone('child')).toBe(child);
        }
    });
    it('replaces cached controls after a same-size hierarchy edit',function(){
        const sprite=fixture(),old=sprite.getBone('hand');
        sprite.getAnimationPose();
        sprite.setBoneDefinition('hand',{parent:'root',x:30});
        expect(old.isAttached()).toBe(false);
        const root=sprite.getBone('root'),hand=sprite.getBone('hand');
        root.resizeTo(root.getWidth(),40,0);
        expect(sprite.getAnimationBoneTransform('hand').x).toBeCloseTo(60,5);
        hand.moveTo(5,0);
        for(let i=0;i<3;i++) {
            root.setRotation(.1*i);
            expect(sprite.getAnimationBoneTransform('hand').x).toBeCloseTo(5,5);
            expect(hand.isAttached()).toBe(true);
        }
    });
    it('retains artwork Parts and unchanged Joint tuning across topology revisions',function(){
        const sprite=fixture(),art=sprite.createPart('sleeve');art.bindToBone(sprite.getBone('elbow'));
        sprite.getBone('elbow').getJoint().updateAttributes(new pdg.JointAttributes().setAngleLimits(-.8,.9));
        if(pdg.hasGraphics){const drawing=pdg.createDrawing();drawing.addPolygon(new pdg.Polygon([new pdg.Point(0,0),new pdg.Point(5,0),new pdg.Point(0,3)]),new pdg.Attributes());art.setDrawing(drawing);}
        sprite.createBone('extra',{parent:'root',y:8,length:4});
        expect(art.getBoneId()).toBe(sprite.getBone('elbow').getId());
        expect(sprite.getBone('elbow').getJoint().getAttributes().getMinimumAngle()).toBeCloseTo(-.8,5);
        const copy=snapshot(sprite);
        expect(copy.hasProceduralRig()).toBe(true);
        expect(copy.findPart('sleeve').getBoneId()).toBe(copy.getBone('elbow').getId());
        if(pdg.hasGraphics)expect(copy.findPart('sleeve').hasContent()).toBe(true);
        sprite.removeBone('elbow',true);
        expect(sprite.getAnimationBoneNames()).toEqual(['root','extra']);
        expect(sprite.findPart('sleeve').isBoundToBone()).toBe(false);
    });
    it('continues Bone schedules and builtin IK after a full Sprite snapshot',function(){
        const sprite=fixture(),scene=new pdg.Scene();scene.setManual(true);scene.createSpriteLayer().addSprite(sprite);
        let other;
        try{
            sprite.getBone('root').rotateTo(.6,1,pdg.linearTween);scene.advance(.1);
            expect(sprite.getAnimationBoneTransform('root').rotation).toBeCloseTo(.06,5);
            const copy=snapshot(sprite);other=new pdg.Scene();other.setManual(true);other.createSpriteLayer().addSprite(copy);
            scene.advance(.1);other.advance(.1);
            expect(copy.getAnimationBoneTransform('root').rotation).toBeCloseTo(sprite.getAnimationBoneTransform('root').rotation,5);
            const asset=sprite.createRigAsset();
            expect(asset.getAnimationBoneTransform('root').rotation).toBeCloseTo(0,5);
            const writer=new pdg.Serializer();writer.serialize_obj(asset);const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());const loaded=reader.deserialize_obj();
            expect(loaded.hasProceduralRig()).toBe(true);expect(loaded.getAnimationBoneNames()).toEqual(['root','elbow','hand']);
            const controller=asset.createIK(['root','elbow','hand'].map(name=>asset.findPart(name)),pdg.solverCCDIK,{tolerance:.01,maxIterations:256});
            controller.setTarget(new pdg.Point(20,10));expect(controller.solve().positionError).toBeLessThan(.01);
            const restored=snapshot(asset);expect(restored.getIKControllers().length).toBe(1);
            restored.getIKControllers()[0].setTarget(new pdg.Point(18,12));expect(restored.getIKControllers()[0].solve().positionError).toBeLessThan(.01);
            expect(asset.createRigAsset().getIKControllers().length).toBe(0);
        }finally{if(other)other.dispose();scene.dispose();}
    });
    if(pdg.chipmunk)it('restores connected rig bodies and exports an asset without live physics',function(){
        const sprite=new pdg.Sprite();sprite.createRig();sprite.createBone('root',{length:20});sprite.createBone('tip',{parent:'root',x:20,length:10});
        const scene=new pdg.Scene();scene.setManual(true);const layer=scene.createSpriteLayer();layer.setUseChipmunkPhysics(true);layer.setGravity(0);layer.addSprite(sprite);
        try{
            sprite.setupRigPhysics(3);expect(sprite.findPart('tip').physics.isPresent()).toBe(true);
            expect(()=>sprite.createBone('blocked')).toThrow();
            const copy=snapshot(sprite);layer.addSprite(copy);
            expect(copy.hasRigPhysics()).toBe(true);expect(copy.getBone('tip').getJoint().isActive()).toBe(true);
            expect(copy.findPart('tip').physics.isPresent()).toBe(true);
            const asset=sprite.createRigAsset();expect(asset.hasRigPhysics()).toBe(false);expect(asset.getAnimationBoneNames()).toEqual(['root','tip']);
        }finally{scene.dispose();}
    });
    if(pdg.hasGraphics)for(const imported of [false,true]){
      if(imported && typeof pdg.SpriteLayer.prototype.createSpriteFromSpriterFile!=='function')continue;
      it('multiplies '+(imported?'imported':'procedural')+' Bone opacity into Part artwork and child Parts exactly once',function(){
        let port,layer,sprite,direct,nested,unbound,modifier,childAlpha=.5;
        const poseModifier=view=>{for(const [name,alpha] of [['shoulder',.5],['forearm',childAlpha]]){const t=view.getLocalTransform(name);t.x=0;t.y=0;t.alpha=alpha;view.setLocalTransform(name,t);}};
        runs(function(){
            port=pdg.gfx.createOffscreenPort(new pdg.Rect(40,48));layer=pdg.createSpriteLayer(port);
            const background=layer.createSprite(),blue=pdg.createDrawing();
            blue.addRect(new pdg.Rect(0,0,40,48),new pdg.Attributes().fillColor('blue').lineStyle(pdg.lineStyle_None));
            background.createPart('background').setDrawing(blue);
            if(imported){sprite=layer.createSpriteFromSpriterFile(process.cwd()+'/data/spriter-regression/arm.scml');sprite.enableAnimationPose('reference');sprite.pauseAnimation();modifier=sprite.addAnimationModifier(poseModifier);}
            else{sprite=layer.createSprite();sprite.createRig();sprite.createBone('root',{alpha:.5});sprite.createBone('child',{parent:'root',alpha:.5});}
            sprite.setOpacity(.5);
            const red=pdg.createDrawing();red.addRect(new pdg.Rect(0,0,8,8),new pdg.Attributes().fillColor('red').fillOpacity(.5).lineStyle(pdg.lineStyle_None));
            direct=sprite.createPart('direct');direct.setDrawing(red).bindToBone(sprite.getBone(imported?'forearm':'child'));direct.setLocation(new pdg.Point(0,30));
            nested=sprite.createPart('nested');nested.setDrawing(red).setParentPart(direct);nested.setLocation(new pdg.Point(12,0));
            unbound=sprite.createPart('unbound');unbound.setDrawing(red);unbound.setLocation(new pdg.Point(24,30));
        });
        waits(100);
        runs(function(){
            const image=new pdg.Image(port);
            for(const x of [4,16]){const pixel=image.getPixel(x,34);expect(pixel.red).toBeCloseTo(.0625,2);expect(pixel.blue).toBeCloseTo(.9375,2);}
            expect(image.getPixel(28,34).red).toBeCloseTo(.25,2);
            if(imported){childAlpha=0;sprite.removeAnimationModifier(modifier);modifier=sprite.addAnimationModifier(poseModifier);}
            else sprite.setBoneDefinition('child',{parent:'root',alpha:0});
        });
        waits(100);
        runs(function(){
            try{const image=new pdg.Image(port);for(const x of [4,16])expect(image.getPixel(x,34).red).toBeCloseTo(0,2);expect(image.getPixel(28,34).red).toBeCloseTo(.25,2);}
            finally{pdg.cleanupLayer(layer);pdg.gfx.closeGraphicsPort(port);}
        });
      });
    }

});
