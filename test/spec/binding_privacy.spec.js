describe('Private joint and IK binding implementation',function(){
    function expectHidden(owner,name,label){
        expect(name in owner ? label+'.'+name : null).toBe(null);
    }
    it('keeps implementation transports off public objects and prototypes',function(){
        for(const name of ['_createGear','_solverFABRIK','_chipmunkIncluded'])expectHidden(pdg,name,'pdg');
        const methods={SpriteLayer:['_getChipmunkSpace'],TileLayer:['_getChipmunkSpace'],Joint:['_getChipmunkConstraint','_command','_response','_break','_getNativeIdentity','_attachBodies','_getBodyA','_getBodyB'],Gear:['_control','_getNativeIdentity'],IKController:['_control','_getNativeIdentity'],IKTarget:['_activate','_getNativeIdentity','_clearTarget','_setPhysicsMode','_setSpace'],Part:['_readIK','_setIKTargetSimple','_bindToRigObject','_bindToSocket','_getJoint'],PhysicsBody:['_createJoint','_getJoint'],Sprite:['_createIK','_getIKControllerCount','_getIKController','_getRigObjectTransform','_setRigPhysicsRootMode'],Bone:['_getJoint'],JointAttributes:['_slot','_slotMotion','_nativeConstraint','_encode'],BoneJointAttributes:['_encodeBone'],JointIKChain:['_validate']};
        for(const type of Object.keys(methods))if(pdg[type])for(const name of methods[type])expectHidden(pdg[type].prototype,name,type);
        expect('_decode' in pdg.JointAttributes).toBe(false);expect('_decodeBone' in pdg.BoneJointAttributes).toBe(false);
        const api=pdg.getInterfaceMetadata();
        expect(api.interface.some(m=>['_createGear','_solverFABRIK','_chipmunkIncluded'].includes(m.name))).toBe(false);
        expect(api.interface.find(m=>m.name==='IKTarget').interface.some(m=>m.name==='_activate')).toBe(false);
    });
    it('uses RigPhysics names throughout the public rig-control API',function(){
        const sprite=new pdg.Sprite();
        for(const oldName of ['attachAnimationPhysicsPart','detachAnimationPhysicsPart','isAnimationPhysicsPartAttached','setAnimationPhysicsRoot','getAnimationPhysicsRoot','clearAnimationPhysicsRoot','setAnimationPhysicsRootMode','getAnimationPhysicsRootMode','getAnimationPhysicsSetupWarnings','setAnimationPhysicsMode','getAnimationPhysicsMode','setAnimationPhysicsDriveSettings','getAnimationPhysicsDriveSettings','onAnimationPhysicsRecoveryComplete']){
            expect(typeof sprite[oldName]).toBe('undefined');
            expect(typeof sprite[oldName.replace('AnimationPhysics','RigPhysics')]).toBe('function');
        }
        expect('supportsRigPhysics' in sprite).toBe(false);expect('PhysicsConstraint' in pdg).toBe(false);
        expect(sprite.getRigPhysicsSetupWarnings()).toEqual([]);
        for(const name of ['rigPhysics_Kinematic','rigPhysics_Dynamic','rigPhysics_Driven','rigPhysics_Mixed','rigRoot_Fixed','rigRoot_Follow','action_RigPhysicsRecoveryComplete'])expect(typeof pdg[name]).toBe('number');
        for(const name of ['animationPhysics_Kinematic','animationPhysics_Dynamic','animationRoot_Fixed','action_AnimationPhysicsRecoveryComplete'])expect(typeof pdg[name]).toBe('undefined');
        const api=pdg.getInterfaceMetadata(),names=[];
        for(const member of api.interface){names.push(member.name);if(member.interface)for(const method of member.interface)names.push(method.name);}
        names.push(...Object.keys(api.schemas||{}));
        expect(names.some(name=>/AnimationPhysics|animationPhysics/.test(name))).toBe(false);
    });
    it('keeps endpoint control on part.ik and presence on registered controllers',function(){
        for(const name of ['setIKTarget','clearIKTarget','hasIKTarget','isIKTargetReached','getIKError']){
            expect(name in pdg.Part.prototype).toBe(false);expect(name in pdg.AnimationScript.prototype).toBe(false);expect(name in pdg.Troupe.prototype).toBe(false);
        }
        expect('isActive' in pdg.IKController.prototype).toBe(false);expect(typeof pdg.IKController.prototype.isPresent).toBe('function');
        expect('_getIKSelector' in pdg.AnimationScript.prototype).toBe(false);expect('__getIKSelector' in pdg.AnimationScript.prototype).toBe(false);
    });
    it('exposes only createJoint and Joint lookup on PhysicsBody',function(){
        const retired=["createPinJoint", "createSlideJoint", "createPivotJoint", "createGrooveJoint", "createSpring", "createRotarySpring", "createRotaryLimit", "createRatchet", "createGear", "createMotor", "getConstraintCount", "getConstraint"];
        const methods=pdg.getInterfaceMetadata('PhysicsBody').interface.map(member=>member.name);
        for(const name of retired){expect(name in pdg.PhysicsBody.prototype).toBe(false);expect(methods.indexOf(name)).toBe(-1);}
        expect('solveIK' in pdg.Joint.prototype).toBe(false);
        expect(pdg.getInterfaceMetadata('Joint').interface.some(member=>member.name==='solveIK')).toBe(false);
        for(const name of ['createJoint','getJoint','getJointCount'])expect(typeof pdg.PhysicsBody.prototype[name]).toBe('function');
    });
    it('retains public attribute copying, slot setters and optional endpoint access',function(){
        const a=new pdg.JointAttributes().addPivot('hinge').setSlotA(new pdg.Vector(1,0),2).setSlotAttributesA(new pdg.SlideAttributes().setDamping(3));
        expect(a.clone().getSlotA().motion.getDamping()).toBe(3);
        const sprite=new pdg.Sprite();expect(getTestIKTarget(sprite.createPart('tip'))).toBe(pdg.NoIK);
    });
});
