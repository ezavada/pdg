describe('Shared joint procedural control',function(){
    function chain(){const sprite=new pdg.Sprite(),root=sprite.createPart('root'),middle=sprite.createPart('middle'),tip=sprite.createPart('tip');middle.setLocation(10,0).setParentPart(root);tip.setLocation(10,0).setParentPart(middle);return {sprite,root,middle,tip};}
    it('exposes one registered target path and retires competing public calls',function(){
        const f=chain();['solveIK','setIKLimits','setIKJoint','setIKDriveTarget','setFABRIKTarget','solveFABRIK','setJiggle'].forEach(name=>expect(typeof f.middle[name]).toBe('undefined'));
        ['addAnimationIK','addAnimationFABRIK','addAnimationJiggle','setupPhysicsFromAnimationRig'].forEach(name=>expect(typeof f.sprite[name]).toBe('undefined'));
        expect(typeof f.sprite.setupRigPhysics).toBe('function');
        const c=f.sprite.createIK([f.root,f.middle,f.tip]);getTestIKTarget(f.tip).setLocation(new pdg.Point(10,10));expect(c.solve().reached).toBe(true);c.dispose();
    });
    it('configures effects on distance coordinates using the same Joint value',function(){
        const f=chain(),a=f.root.setupPhysicsBody(),b=f.middle.setupPhysicsBody(),definition=new pdg.JointAttributes().addSlide('extension',new pdg.Vector(1,0),new pdg.SlideAttributes().setLimits(0,20));
        definition.setJiggle(new pdg.JiggleAttributes().setLag(.1).setImprecision(.2,3),'extension');const joint=a.createJoint(b,definition);
        expect(joint.getAttributes().getJiggle('extension').getImprecision()).toBeCloseTo(.2,6);joint.disconnect();
    });
    it('replaces complete definitions and preserves unspecified settings in patches',function(){
        const f=chain(),joint=f.middle.getJoint();joint.updateAttributes(new pdg.JointAttributes().setJiggle(new pdg.JiggleAttributes().setLag(.1).setTremor(.02,5)));
        joint.updateAttributes(new pdg.JointAttributes().setJiggle(new pdg.JiggleAttributes().setCorrectionRate(2)));
        expect(joint.getAttributes().getJiggle().getLag()).toBeCloseTo(.1,6);expect(joint.getAttributes().getJiggle().getCorrectionRate()).toBe(2);
        joint.resetAttributes(pdg.hingeJoint(new pdg.Point(10,0)));expect(joint.getAttributes().getJiggle()).toBeUndefined();
    });
    it('keeps solver input and copied joint settings independent',function(){
        const f=chain(),settings=new pdg.JiggleAttributes().setTremor(.02).setSeed(7);f.middle.getJoint().updateAttributes(new pdg.JointAttributes().setJiggle(settings));settings.setSeed(99);
        const controller=f.sprite.createIK([f.root,f.middle,f.tip],input=>{const solved=pdg.solverFABRIK(input);input.transforms[0].x=999;return solved;});controller.setTarget(new pdg.Point(10,10));controller.solve();
        expect(f.root.getLocation().x).toBe(0);expect(f.middle.getJoint().getAttributes().getJiggle().getSeed()).toBe(7);controller.dispose();
    });
    it('requires a physical drive budget for a dynamic IK participant',function(){
        const f=chain(),body=f.root.setupPhysicsBody(),before=body.getState(),c=f.sprite.createIK([f.root,f.middle,f.tip]);c.setTarget(new pdg.Point(10,10));c.solve();expect(c.getError().length).toBeGreaterThan(0);expect(body.getState().rotation).toBe(before.rotation);
        body.setDriveTarget(new pdg.Point(before.x,before.y),before.rotation,100,100);c.solve();expect(c.getError()).toBe('');expect(body.getState().rotation).toBe(before.rotation);c.dispose();
    });
    it('uses stable shared-prefix ownership for equally long branch targets',function(){
        const f=chain(),finger=f.sprite.createPart('finger');finger.setLocation(10,0).setParentPart(f.middle);const seen=[];
        const a=f.sprite.createIK([f.root,f.middle,f.tip],input=>{seen.push(input.locked.slice());return pdg.solverFABRIK(input);});
        const b=f.sprite.createIK([f.root,f.middle,finger],input=>{seen.push(input.locked.slice());return pdg.solverFABRIK(input);});getTestIKTarget(f.tip).setLocation(new pdg.Point(10,10));getTestIKTarget(finger).setLocation(new pdg.Point(5,15));b.solve();
        expect(seen[0]).toEqual([false,false]);expect(seen[1]).toEqual([true,true]);expect(b.getResult().blocked).toBe(true);a.dispose();b.dispose();
    });
});
