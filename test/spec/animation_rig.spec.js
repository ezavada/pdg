describe('AnimationRig assets and Sprite.rig',function(){
    function asset(){const rig=new pdg.AnimationRig();rig.createBone('root',{length:20});rig.createBone('tip',{parent:'root',x:20,length:10,alpha:.5});return rig;}
    function roundTrip(value){const writer=new pdg.Serializer();writer.serialize_obj(value);const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());return reader.deserialize_obj();}
    it('uses a read-only association and root NoRig sentinel',function(){
        const sprite=new pdg.Sprite();expect(sprite.rig).toBe(pdg.NoRig);expect(pdg.NoRig.isPresent()).toBe(false);expect(pdg.NoRig.isAttached()).toBe(false);expect(pdg.NoRig.getBoneCount()).toBe(0);
        expect(()=>pdg.NoRig.createBone('bad')).toThrow();
        expect(()=>sprite.setupRig(null)).toThrow();expect(sprite.rig).toBe(pdg.NoRig);
        const other=new pdg.Sprite(),rig=other.setupRig();expect(rig).toBe(other.rig);expect(rig instanceof pdg.AnimationRig).toBe(true);expect(rig.isAttached()).toBe(true);
        expect(Object.getOwnPropertyDescriptor(pdg.Sprite.prototype,'rig').set).toBe(undefined);
        expect(()=>rig.serialize(null)).toThrow();expect(()=>rig.deserialize(null)).toThrow();expect(()=>rig.getSerializedSize(null)).toThrow();
        expect('_readRig' in pdg.Sprite.prototype).toBe(false);expect('_editBone' in pdg.AnimationRig.prototype).toBe(false);
        other.removeRig();expect(other.rig).toBe(pdg.NoRig);expect(rig.isAttached()).toBe(false);expect(rig.isPresent()).toBe(true);
    });
    it('copies definitions independently while leaving pose controls on each Sprite',function(){
        const source=asset(),a=new pdg.Sprite(),b=new pdg.Sprite();a.setupRig(source);b.setupRig(source);
        expect(a.rig).not.toBe(source);expect(a.rig).not.toBe(b.rig);
        const held=a.getBone('tip'),art=a.createPart('sleeve');art.bindToBone(held);
        a.rig.createBone('extra',{parent:'root',length:5});expect(held.isAttached()).toBe(false);
        expect(a.rig.getBoneCount()).toBe(3);expect(b.rig.getBoneCount()).toBe(2);expect(source.getBoneCount()).toBe(2);
        expect(art.getBoneId()).toBe(a.getBone('tip').getId());
        a.getBone('root').rotateTo(.7);expect(b.getAnimationBoneTransform('root').rotation).toBeCloseTo(0,5);
        const definition=a.rig.getBoneDefinition('tip');expect(definition.parent).toBe('root');expect(definition.x).toBe(20);expect(definition.alpha).toBe(.5);
        definition.x=999;expect(a.rig.getBoneDefinition('tip').x).toBe(20);
        expect(()=>a.rig.setBoneDefinition('root',{parent:'tip'})).toThrow();expect(a.rig.getBoneCount()).toBe(3);
    });
    it('serializes detached skeletons and captures Joint defaults without artwork or runtime pose',function(){
        const source=asset(),original=new pdg.Sprite();original.setupRig(source);
        original.getBone('tip').getJoint().updateAttributes(new pdg.JointAttributes().setAngleLimits(-.8,.9));original.getBone('root').rotateTo(.6);
        original.createPart('artwork');const saved=roundTrip(original.rig);
        expect(saved instanceof pdg.AnimationRig).toBe(true);expect(saved.isAttached()).toBe(false);expect(saved.getBoneNames()).toEqual(['root','tip']);
        const copy=new pdg.Sprite();copy.setupRig(saved);expect(copy.getAnimationBoneTransform('root').rotation).toBeCloseTo(0,5);expect(copy.findPart('artwork')).toBe(null);
        expect(copy.getBone('tip').getJoint().getAttributes().getMinimumAngle()).toBeCloseTo(-.8,5);
        const detached=original.rig.clone();detached.createBone('extra');expect(original.rig.getBoneCount()).toBe(2);
        const spriteSnapshot=roundTrip(original);expect(spriteSnapshot.rig.getBoneCount()).toBe(2);expect(spriteSnapshot.getAnimationBoneTransform('root').rotation).toBeCloseTo(.6,5);
        copy.setupRig(pdg.NoRig);expect(copy.rig).toBe(pdg.NoRig);
    });
    it('detaches retained rig handles when their owner is replaced or removed',function(){
        const sprite=new pdg.Sprite();sprite.setupRig(asset());const rig=sprite.rig;const bone=sprite.getBone('tip');
        sprite.setupRig();expect(bone.isAttached()).toBe(false);expect(rig.isAttached()).toBe(false);expect(sprite.rig).not.toBe(rig);expect(rig.getBoneCount()).toBe(2);
        rig.createBone('detached');expect(sprite.rig.getBoneCount()).toBe(0);expect(rig.getBoneCount()).toBe(3);
        const current=sprite.rig;sprite.removeRig();expect(sprite.rig).toBe(pdg.NoRig);expect(current.isAttached()).toBe(false);
    });
    if(typeof pdg.SpriteLayer.prototype.createSpriteFromSpriterFile==='function')it('exposes imported definitions and copies them without importing clips or artwork',function(){
        const layer=pdg.createSpriteLayer(),sprite=layer.createSpriteFromSpriterFile(process.cwd()+'/data/spriter-regression/arm.scml');
        try{
            sprite.enableAnimationPose('reference');expect(sprite.rig.isPresent()).toBe(true);expect(sprite.rig.isEditable()).toBe(false);expect(sprite.rig.isProcedural()).toBe(false);
            expect(()=>sprite.rig.createBone('bad')).toThrow();const saved=roundTrip(sprite.rig);expect(saved.isEditable()).toBe(true);
            const copy=new pdg.Sprite();copy.setupRig(saved);expect(copy.rig.isProcedural()).toBe(true);expect(copy.rig.getBoneNames()).toEqual(sprite.rig.getBoneNames());
            const snapshot=roundTrip(copy);expect(snapshot.getRigObjectNames()).toEqual(copy.getRigObjectNames());
        }finally{pdg.cleanupLayer(layer);}
    });
    if(pdg.chipmunk)it('rejects topology edits while rig physics is active',function(){
        const scene=new pdg.Scene();scene.setManual(true);const layer=scene.createSpriteLayer();layer.setUseChipmunkPhysics(true);const sprite=layer.createSprite();sprite.setupRig(asset());
        try{sprite.setupRigPhysics(3);expect(sprite.rig.isEditable()).toBe(false);expect(()=>sprite.rig.removeBone('tip')).toThrow();sprite.removeRig();expect(sprite.rig).toBe(pdg.NoRig);}
        finally{scene.dispose();}
    });
});
