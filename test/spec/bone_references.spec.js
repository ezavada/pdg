describe('Owned Bone and Part references',function(){
    function fixture(){const layer=pdg.createSpriteLayer();layer.setUseChipmunkPhysics(true);const sprite=layer.createSpriteFromSpriterFile(process.cwd()+'/data/spriter-regression/arm.scml');sprite.enableAnimationPose('reference');sprite.pauseAnimation();return {layer,sprite,bone:sprite.getBone('forearm'),part:sprite.findPart('forearm')};}
    it('accepts existing handles in lookups, binding and transform operations',function(){const f=fixture();try{
        expect(f.sprite.getBone(f.part)).toBe(f.bone);expect(f.sprite.getBone(f.bone)).toBe(f.bone);
        expect(f.sprite.findPart(f.bone)).toBe(f.part);expect(f.sprite.getPart(f.bone)).toBe(f.part);expect(f.sprite.getPart(f.part)).toBe(f.part);
        const extra=f.sprite.createPart('attachment');expect(extra.bindToBone(f.bone)).toBe(extra);expect(extra.getBoneId()).toBe(f.bone.getId());extra.bindToBone(f.part);expect(extra.getBoneId()).toBe(f.bone.getId());
        const transform=f.sprite.getAnimationBoneTransform(f.bone);expect(transform).toEqual(f.sprite.getAnimationBoneTransform(f.part));
        f.sprite.setAnimationBoneTransform(f.part,Object.assign({},transform,{rotation:transform.rotation+.1}));expect(f.sprite.getAnimationBoneTransform(f.bone).rotation).toBeCloseTo(transform.rotation+.1,5);
        f.sprite.clearAnimationBoneTransforms();let called=false;
        const modifier=f.sprite.addAnimationModifier(view=>{expect(view.getLocalTransform(f.bone)).toEqual(view.getLocalTransform(f.part));view.setLocalTransform(f.part,view.getLocalTransform(f.bone));view.rotateLocal(f.bone,0);expect(view.getTransform(f.part,pdg.animationSpace_Rig)).toEqual(view.getTransform(f.bone,pdg.animationSpace_Rig));called=true;});
        f.sprite.getAnimationPose();expect(called).toBe(true);expect(f.sprite.getAnimationModifierError(modifier)).toBe('');f.sprite.removeAnimationModifier(modifier);
    }finally{pdg.cleanupLayer(f.layer);}});
    it('accepts handles in artwork and updater dependencies with identity-based duplicate checks',function(){const f=fixture(),other=fixture();try{
        const art=f.sprite.createPart('art');let sampled=false;
        art.setDrawingUpdater(context=>{expect(context.bones[0].id).toBe(f.bone.getId());sampled=true;},{bones:[f.bone],bounds:new pdg.Rect(-1,-1,1,1)});
        expect(art.updateDrawing()).toBe(true);expect(sampled).toBe(true);
        expect(()=>art.setDrawingUpdater(()=>{},{bones:[f.bone,f.part],bounds:new pdg.Rect(-1,-1,1,1)})).toThrow();
        expect(()=>art.setDrawingUpdater(()=>{},{bones:[other.bone],bounds:new pdg.Rect(-1,-1,1,1)})).toThrow();
        if(pdg.hasGraphics){
            const drawing=pdg.createDrawing();
            const id=f.sprite.addAnimationDrawable(drawing,{bone:f.part});expect(id>0).toBe(true);f.sprite.removeAnimationDrawable(id);
            expect(()=>f.sprite.addAnimationDrawable(drawing,{bone:other.bone})).toThrow();
        }
    }finally{pdg.cleanupLayer(f.layer);pdg.cleanupLayer(other.layer);}});
    it('exposes the rig lifecycle separately from an ordinary Sprite body',function(){const f=fixture();try{
        const sprite=f.sprite,body=sprite.setupPhysicsBody(2,3);
        expect(sprite.hasRigPhysics()).toBe(false);expect(body.isPresent()).toBe(true);
        for(const name of ['setupPhysicsFromAnimationRig','isRigPhysicsEnabled','disableRigPhysics'])expect(name in sprite).toBe(false);
        const names=pdg.getInterfaceMetadata('Sprite').interface.map(member=>member.name);
        for(const name of ['setupRigPhysics','hasRigPhysics','removeRigPhysics'])expect(names.indexOf(name)>=0).toBe(true);
        expect(sprite.setupRigPhysics(30)).toBe(sprite);expect(sprite.hasRigPhysics()).toBe(true);
        sprite.removeRigPhysics(0);expect(sprite.hasRigPhysics()).toBe(false);expect(sprite.physics).toBe(body);expect(sprite.physics.isPresent()).toBe(true);
    }finally{pdg.cleanupLayer(f.layer);}});
    it('uses handles for physical root, control and drive settings',function(){const f=fixture();try{
        f.sprite.setupRigPhysics(30);f.sprite.setRigPhysicsRoot(f.bone);expect(f.sprite.getRigPhysicsRoot()).toBe(f.bone.getId());
        f.sprite.setRigPhysicsRoot(f.part);f.sprite.setRigPhysicsMode(pdg.rigPhysics_Kinematic,f.bone,false,0);expect(f.sprite.getRigPhysicsMode(f.part)).toBe(pdg.rigPhysics_Kinematic);
        const settings={maxForce:100,maxTorque:200,frequency:4,dampingRatio:1};f.sprite.setRigPhysicsDriveSettings(settings,f.part);expect(f.sprite.getRigPhysicsDriveSettings(f.bone).maxTorque).toBe(200);
    }finally{pdg.cleanupLayer(f.layer);}});
    it('accepts mixed IK references and rejects foreign, unbound and stale handles',function(){const f=fixture(),other=fixture();try{
        const c=f.sprite.createIK([f.sprite.getBone('shoulder'),f.part,'hand']);expect(c.getChain()[1]).toBe(f.part);c.dispose();
        expect(()=>f.sprite.createIK([f.sprite.getBone('shoulder'),other.bone,'hand'])).toThrow();
        for(const bad of [other.bone,other.part,f.sprite.createPart('unbound')]){
            expect(()=>f.sprite.getBone(bad)).toThrow();expect(()=>f.sprite.getAnimationBoneTransform(bad)).toThrow();expect(()=>f.sprite.setRigPhysicsRoot(bad)).toThrow();
        }
        const stale=f.bone;f.sprite.disableAnimationPose();f.sprite.enableAnimationPose('reference');expect(()=>f.sprite.getBone(stale)).toThrow();
    }finally{pdg.cleanupLayer(f.layer);pdg.cleanupLayer(other.layer);}});
});
