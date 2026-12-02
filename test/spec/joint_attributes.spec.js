describe('Mechanical joint attribute values', function() {
    it('exports concise preset names without the old Attributes suffix', function() {
        const exports=pdg.getInterfaceMetadata().interface.map(member=>member.name);
        for(const name of ['fixedJoint','slideJoint','hingeJoint','armJoint','grooveJoint','swivelJoint','slideSwivelJoint','grooveSwivelJoint']) {
            expect(typeof pdg[name]).toBe('function');
            expect(name+'Attributes' in pdg).toBe(false);
            expect(exports.indexOf(name)>=0).toBe(true);
        }
    });

    it('copies segment and slot presets without sharing mutable motion values', function() {
        const motion=new pdg.SlideAttributes().setLimits(0,3).setPosition(1).setSpring(1,10,2);
        const a=new pdg.JointAttributes().addPivot('hinge').setAnchorA(new pdg.Point(2,1))
            .setSlotA(new pdg.Vector(0,2),3).setSlotAttributesA(motion);
        const copy=a.clone();motion.setDamping(99);
        copy.setSlotAttributesA(new pdg.SlideAttributes().setDamping(20));
        expect(a.getSlotA().direction.y).toBe(1);
        expect(a.getSlotA().motion.getDamping()).toBe(2);
        expect(copy.getSlotA().motion.getDamping()).toBe(20);
        const slot=a.getSlotA();slot.direction.y=99;slot.motion.setDamping(50);
        expect(a.getSlotA().direction.y).toBe(1);
        expect(a.getSlotA().motion.getDamping()).toBe(2);
        const segments=a.getSegments();segments[0].frame.x=90;segments[0].motion.setDamping(100);
        expect(a.getSegments()[0].frame.x).toBe(0);
        expect(a.getSegments()[0].motion.getDamping()).toBe(undefined);
    });
    it('uses private values, explicit getters and chained setters', function() {
        for (const Type of [pdg.JointMotionAttributes,pdg.SlideAttributes,pdg.PivotMotionAttributes]) {
            const a=new Type();expect(a.getDamping()).toBe(undefined);
            expect(a.setDamping(0).setLimits(-1,2).setPosition(1)).toBe(a);
            expect(a.getDamping()).toBe(0);expect(a.getMinimum()).toBe(-1);
            expect(a.getMaximum()).toBe(2);expect(a.getPosition()).toBe(1);
            a.damping=99;expect(a.getDamping()).toBe(0);
            expect(a.clone().getDamping()).toBe(0);
        }
        const bone=new pdg.BoneJointAttributes().setAngleLimits(-.5,.5).setTwistChain(2,3);
        expect(bone.getMinimumAngle()).toBe(-.5);expect(bone.getTwistWeight()).toBe(2);
        bone.minimumAngle=90;expect(bone.getMinimumAngle()).toBe(-.5);
        const joint=new pdg.JointAttributes().setAnchorA({x:1,y:2}).setMaxForce(3);
        joint.anchorA={x:90,y:90};joint.maxForce=90;
        expect(joint.getAnchorA() instanceof pdg.Point).toBe(true);expect(joint.getAnchorA().x).toBe(1);expect(joint.getMaxForce()).toBe(3);
        expect(joint.setAnchorB({x:3,y:4}).getAnchorB() instanceof pdg.Point).toBe(true);
        expect(new pdg.JointAttributes().getAnchorA()).toBe(undefined);
        const anchor=joint.getAnchorA();anchor.x=20;expect(joint.getAnchorA().x).toBe(1);
    });
    it('inherits angular tuning from JointAttributes and preserves twist independently',function(){
        const fresh=new pdg.JointAttributes();
        expect(fresh.getMinimumAngle()).toBe(undefined);expect(fresh.getAngleLimitsEnabled()).toBe(undefined);
        const attrs=pdg.swivelJoint(3).setAngleLimits(-8,9);
        expect(attrs.getMinimumAngle()).toBe(-8);expect(attrs.getMaximumAngle()).toBe(9);
        expect(attrs.getAngleLimitsEnabled()).toBe(true);
        attrs.clearAngleLimits();expect(attrs.getMinimumAngle()).toBe(-Infinity);
        expect(attrs.getMaximumAngle()).toBe(Infinity);expect(attrs.getAngleLimitsEnabled()).toBe(false);
        const bone=new pdg.BoneJointAttributes(pdg.hingeJoint()).setTwistChain(2,3).setAngleLimits(-8,9);
        expect(Object.prototype.hasOwnProperty.call(pdg.BoneJointAttributes.prototype,'setAngleLimits')).toBe(false);
        expect(Object.prototype.hasOwnProperty.call(pdg.BoneJointAttributes.prototype,'getMinimumAngle')).toBe(false);
        const copy=bone.clone().setSegmentAttributes('hinge',new pdg.PivotMotionAttributes().setLimits(-.1,.2).setSpring(0,20,4)).setBreakTorque(30);
        expect(copy.getMinimumAngle()).toBe(-.1);expect(copy.getTwistStiffness()).toBe(3);
        expect(copy.getBreakTorque()).toBe(30);expect(copy.getSegments()[0].motion.getStiffness()).toBe(20);
        copy.clearAngleLimits();expect(copy.clone().getAngleLimitsEnabled()).toBe(false);
        expect(bone.getMinimumAngle()).toBe(-8);expect(copy.getTwistWeight()).toBe(2);
    });
    it('selects the first pivot by geometry and authors the second through motion attributes',function(){
        const attrs=new pdg.JointAttributes().addPivot('shoulder').addFixed('arm',new pdg.Point(3,0))
            .addPivot('wrist',new pdg.PivotMotionAttributes().setLimits(-.2,.3));
        attrs.setAngleLimits(-.4,.5);expect(attrs.getMinimumAngle()).toBe(-.4);
        expect(attrs.getSegments()[2].motion.getMaximum()).toBe(.3);
        attrs.clearAngleLimits();expect(attrs.getAngleLimitsEnabled()).toBe(false);
        expect(attrs.getSegments()[2].motion.getMinimum()).toBe(-.2);
        const pending=new pdg.JointAttributes().setAngleLimits(-.6,.7).clone().addPivot('elbow');
        expect(pending.getSegments().length).toBe(1);expect(pending.getMinimumAngle()).toBe(-.6);
        expect(pending.getSegments()[0].id).toBe('elbow');
        expect(()=>pdg.fixedJoint().setAngleLimits(-1,1)).toThrow();
        expect(()=>pdg.slideJoint(new pdg.Vector(1,0)).clearAngleLimits()).toThrow();
    });
    it('rejects malformed public geometry without coercion', function() {
        expect(()=>new pdg.JointAttributes().setSlotA({x:0,y:0},2)).toThrow();
        expect(()=>new pdg.JointAttributes().setSlotA({x:'1',y:0},2)).toThrow();
        expect(()=>new pdg.JointAttributes().addFixed('rigid',{x:'1',y:0})).toThrow();
        expect(()=>new pdg.PivotMotionAttributes().setLimits(1,-1)).toThrow();
    });
    it('authors named mechanical presets with stable coordinate IDs and copy isolation',function(){
        const motion=new pdg.PivotMotionAttributes().setLimits(-.2,.4);
        const hinge=pdg.hingeJoint(new pdg.Point(2,0),new pdg.Point(-3,0),motion);
        motion.setLimits(-1,1);
        expect(hinge.getSegments()[0].id).toBe('hinge');
        expect(hinge.getSegments()[0].motion.getMinimum()).toBe(-.2);
        expect(pdg.armJoint(new pdg.Point(3,0)).getSegments().map(s=>s.id)).toEqual(['hinge','arm']);
        expect(pdg.swivelJoint(3).getSegments().map(s=>s.id)).toEqual(['pivotA','connector','pivotB']);
        expect(pdg.grooveJoint(new pdg.Point(),new pdg.Vector(0,2),4).getSlotA().direction.y).toBe(1);
        expect(()=>pdg.swivelJoint(0)).toThrow();
        expect(()=>pdg.slideSwivelJoint(new pdg.SlideAttributes().setLimits(0,4))).toThrow();
        expect(new pdg.BoneJointAttributes(hinge) instanceof pdg.JointAttributes).toBe(true);
    });
});
