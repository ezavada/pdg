describe('Animated bones',function(){
    var layer,sprite,bone;
    beforeEach(function(){
        layer=pdg.createSpriteLayer();layer.setUseChipmunkPhysics(false);
        sprite=layer.createSpriteFromSpriterFile(process.cwd()+'/data/spriter-regression/arm.scml');
        expect(sprite.enableAnimationPose('reference')).toBe(true);sprite.pauseAnimation();bone=sprite.getBone('hand');
    });
    afterEach(function(){pdg.cleanupLayer(layer);});
    it('reads twist and rotation tuning from the shared Joint value',function(){
        const joint=bone.getJoint(),attributes=new pdg.BoneJointAttributes().setAngleLimits(-.2,.3).setTwistLimits(-.25,.25).setTwistChain(2,8).setTwistBreakTorque(12);
        joint.updateAttributes(attributes);attributes.setTwistChain(1,2);
        expect(joint.getAttributes() instanceof pdg.BoneJointAttributes).toBe(true);expect(bone.getTwistWeight()).toBe(2);expect(bone.getTwistStiffness()).toBe(8);expect(bone.getTwistBreakTorque()).toBe(12);
        bone.rotateTo(2);expect(bone.getRotation()).toBeCloseTo(.3,5);bone.twistTo(.4);expect(bone.getTwist()).toBeCloseTo(.25,5);
        joint.updateAttributes(new pdg.JointAttributes().setAngleLimits(-.1,.1));expect(joint.getAttributes().getMinimumAngle()).toBe(-.1);
        const writer=new pdg.Serializer();sprite.serialize(writer);const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());const restored=new pdg.Sprite();restored.deserialize(reader);
        expect(restored.getBone('hand').getTwistStiffness()).toBe(8);expect(restored.getBone('hand').getJoint().getAttributes().getTwistWeight()).toBe(2);
    });
    it('applies copied rotation and twist joint presets atomically',function(){
        const preset=new pdg.BoneJointAttributes().setAngleLimits(-.4,.6).setTwistLimits(-.2,.3).setTwistChain(2,8).setTwistBreakTorque(12);
        bone.getJoint().updateAttributes(preset);preset.setTwistChain(1,2);expect(bone.getTwistStiffness()).toBe(8);expect(bone.getJoint().getAttributes().getMaximumAngle()).toBeCloseTo(.6,5);
        const captured=bone.getJoint().getAttributes();expect(captured.getTwistWeight()).toBe(2);expect(captured.getTwistLimitsEnabled()).toBe(true);
        expect(()=>new pdg.BoneJointAttributes().setTwistChain(1,0)).toThrow();expect(bone.getTwistStiffness()).toBe(8);
    });
    it('returns stable rig-scoped handles and invalidates replaced rigs',function(){
        expect(typeof bone.scaleTo).toBe('undefined');expect(typeof bone.scaleBy).toBe('undefined');
        expect(bone.getName()).toBe('hand');expect(sprite.getBone(bone.getId())).toBe(bone);expect(bone.getSprite()).toBe(sprite);expect(function(){new pdg.Serializer().serialize_obj(bone);}).toThrow();
        sprite.disableAnimationPose();expect(bone.isAttached()).toBe(false);expect(function(){bone.getName();}).toThrow();expect(function(){bone.moveBy(1,0);}).toThrow();
    });
    it('adds motion to fresh samples without accumulating pose evaluation',function(){
        var original=sprite.getAnimationBoneTransform('hand');bone.moveBy(6,0,.5,pdg.linearTween);advanceTestAnimation(bone,.25);
        expect(sprite.getAnimationBoneTransform('hand').x).toBeCloseTo(original.x+3,5);
        expect(sprite.getAnimationBoneTransform('hand').x).toBeCloseTo(original.x+3,5);
        advanceTestAnimation(bone,.25);expect(sprite.getAnimationBoneTransform('hand').x).toBeCloseTo(original.x+6,5);
    });
    it('overrides only selected channels and eases influence to authored motion',function(){
        var original=sprite.getAnimationBoneTransform('hand');bone.rotateTo(1,.5,pdg.linearTween);advanceTestAnimation(bone,.5);
        expect(sprite.getAnimationBoneTransform('hand').rotation).toBeCloseTo(1,5);
        expect(sprite.getAnimationBoneTransform('hand').x).toBeCloseTo(original.x,5);
        bone.diminish(0,.25);advanceTestAnimation(bone,.125);expect(sprite.getAnimationBoneTransform('hand').rotation).toBeCloseTo((1+original.rotation)/2,5);
        advanceTestAnimation(bone,.125);expect(sprite.getAnimationBoneTransform('hand').rotation).toBeCloseTo(original.rotation,5);
    });

    it('combines independent transform channels and influence across fresh authored samples',function(){
        bone.moveTo(4,-3,0).rotateBy(.4).changeScaleTo(-1.5,.7,0).diminish(.5,0);
        [.15,.65].forEach(function(time){
            var sample=sprite.sampleAnimationPose('reach',time).bones[bone.getId()];
            sprite.seekAnimation('reach',time);
            for(var query=0;query<2;++query){
                var actual=sprite.getAnimationBoneTransform('hand');
                expect(actual.x).toBeCloseTo((sample.x+4)/2,5);
                expect(actual.y).toBeCloseTo((sample.y-3)/2,5);
                expect(actual.rotation).toBeCloseTo(sample.rotation+.2,5);
                expect(actual.scaleX).toBeCloseTo((sample.scaleX-1.5)/2,5);
                expect(actual.scaleY).toBeCloseTo((sample.scaleY+.7)/2,5);
            }
        });
        bone.diminish(0,0);
        var sample=sprite.sampleAnimationPose('reach',.65).bones[bone.getId()];
        var released=sprite.getAnimationBoneTransform('hand');
        ['x','y','rotation','scaleX','scaleY'].forEach(function(field){expect(released[field]).toBeCloseTo(sample[field],5);});
    });
    it('resizes child connection distances without scaling descendants',function(){
        var parent=sprite.getBone('forearm'),local=sprite.getAnimationBoneTransform('hand'),size=parent.getSize();
        parent.resizeTo(size.x,size.y*2,0);var after=sprite.getAnimationBoneTransform('hand');
        expect(Math.hypot(after.x,after.y)).toBeCloseTo(Math.hypot(local.x,local.y)*2,4);
        expect(after.scaleX).toBe(local.scaleX);expect(after.scaleY).toBe(local.scaleY);
    });

    it('keeps offsets tied to the advancing authored animation',function(){
        sprite.startAnimation('reach');sprite.resumeAnimation();
        bone.rotateBy(.5);sprite.seekAnimation('reach',.3);
        var sample=sprite.sampleAnimationPose('reach',.3).bones[bone.getId()];
        expect(bone.getRotation()).toBeCloseTo(sample.rotation+.5,4);
        sprite.seekAnimation('reach',.6);sample=sprite.sampleAnimationPose('reach',.6).bones[bone.getId()];
        expect(bone.getRotation()).toBeCloseTo(sample.rotation+.5,4);
        bone.diminish(0,.25);advanceTestAnimation(bone,.25);expect(bone.getRotation()).toBeCloseTo(sample.rotation,4);
    });
    it('preserves relative resize, stretch, scale and attachment semantics',function(){
        var size=bone.getSize(),anchor=bone.getCenterOffset(),scale=bone.getScale();
        advanceTestAnimation(bone.resizeBy(2,3,.1,pdg.linearTween),.1);
        expect(bone.getWidth()).toBeCloseTo(size.x+2,4);expect(bone.getHeight()).toBeCloseTo(size.y+3,4);
        bone.diminish(0,0);advanceTestAnimation(bone.stretch(2,3,.1,pdg.linearTween),.1);
        expect(bone.getWidth()).toBeCloseTo(size.x*2,4);expect(bone.getHeight()).toBeCloseTo(size.y*3,4);
        bone.diminish(0,0);advanceTestAnimation(bone.changeScaleBy(1,2,.1,pdg.linearTween),.1);
        expect(bone.getScale().x).toBeCloseTo(scale.x+1,4);expect(bone.getScale().y).toBeCloseTo(scale.y+2,4);
        advanceTestAnimation(bone.changeCenterOffsetBy(new pdg.Offset(2,3),.1,pdg.linearTween),.1);
        expect(bone.getCenterOffset().x).toBeCloseTo(anchor.x+2,4);expect(bone.getCenterOffset().y).toBeCloseTo(anchor.y+3,4);
    });
    it('propagates scale and reflection while restoring flips on release',function(){
        var parent=sprite.getBone('forearm'),before=sprite.getAnimationBoneTransform('hand',pdg.animationSpace_Rig);
        parent.changeScaleTo(2,2,0);var scaled=sprite.getAnimationBoneTransform('hand',pdg.animationSpace_Rig);
        expect(scaled.scaleX).toBeCloseTo(before.scaleX*2,4);
        parent.flipX();expect(sprite.getAnimationBoneTransform('hand',pdg.animationSpace_Rig).scaleX).toBeLessThan(0);
        parent.diminish(0,0);expect(sprite.getAnimationBoneTransform('hand',pdg.animationSpace_Rig).scaleX).toBeCloseTo(before.scaleX,4);
        parent.moveBy(1,0);expect(sprite.getAnimationBoneTransform('hand',pdg.animationSpace_Rig).scaleX).toBeCloseTo(before.scaleX,4);
    });
    it('sequences waits, pause, completion and influence release',function(){
        var base=bone.getRotation(),done=0;
        bone.series().rotateBy(1,.1,pdg.linearTween).wait(.1).diminish(0,.1,pdg.linearTween).endSeries().onFinished(function(event){expect(event.target).toBe(bone);++done;});
        advanceTestAnimation(bone,.1);expect(bone.getRotation()).toBeCloseTo(base+1,4);
        bone.pauseSchedule();advanceTestAnimation(bone,.1);expect(bone.getRotation()).toBeCloseTo(base+1,4);
        bone.resumeSchedule();advanceTestAnimation(bone,.15);expect(bone.getRotation()).toBeCloseTo(base+.5,4);
        advanceTestAnimation(bone,.051);expect(bone.getRotation()).toBeCloseTo(base,4);expect(done).toBe(1);
    });


    it('permits negative resize offsets while rejecting negative resulting dimensions',function(){
        var parent=sprite.getBone('forearm'),size=parent.getSize();
        advanceTestAnimation(parent.resizeBy(-size.x/2,-size.y/2,.1,pdg.linearTween),.1);
        expect(parent.getSize().x).toBeCloseTo(size.x/2,4);expect(parent.getSize().y).toBeCloseTo(size.y/2,4);
        expect(function(){parent.resizeTo(-1,1,0);}).toThrow();expect(sprite.isAnimationPoseEnabled()).toBe(true);
    });
    it('plays shared scripts with independent channel modes and yoyo',function(){
        var name='bone-spec-relative-absolute';
        pdg.Bone.defineScript(name).series().rotateBy(.5,.1,pdg.linearTween).rotateTo(1,.1,pdg.linearTween).endSeries().endScript();
        try {
            advanceTestAnimation(bone.playScript(name),.1);expect(bone.getRotation()).toBeCloseTo(.5,4);
            advanceTestAnimation(bone,.05);expect(bone.getRotation()).toBeCloseTo(.75,4);advanceTestAnimation(bone,.05);expect(bone.getRotation()).toBeCloseTo(1,4);
            advanceTestAnimation(bone.rotateBy(.5,.1,pdg.linearTween).yoyo(),.2);expect(bone.getRotation()).toBeCloseTo(1,4);
        } finally {pdg.Bone.deleteScript(name);}
    });
    it('starts absolute moves from resized attachments and clamped rotations',function(){
        var parent=sprite.getBone('forearm'),size=parent.getSize();parent.resizeTo(size.x,size.y*2,0);
        var before=bone.getLocation();advanceTestAnimation(bone.moveTo(4,0,.2,pdg.linearTween),.1);
        expect(bone.getLocation().x).toBeCloseTo((before.x+4)/2,4);
        bone.getJoint().updateAttributes(new pdg.JointAttributes().setAngleLimits(-.2,.3));bone.rotateTo(2);advanceTestAnimation(bone.rotateTo(0,.2,pdg.linearTween),.1);
        expect(bone.getRotation()).toBeCloseTo(.15,4);
    });
    it('supports zero dimensions and restores proportional connections',function(){
        var parent=sprite.getBone('forearm'),size=parent.getSize(),before=sprite.getAnimationBoneTransform('hand');
        parent.resizeTo(0,0,0);expect(sprite.getAnimationBoneTransform('hand').x).toBeCloseTo(0,4);
        parent.resizeTo(size.x,size.y,0);expect(sprite.getAnimationBoneTransform('hand').x).toBeCloseTo(before.x,4);
        expect(parent.getBoundingBox().width()).toBeGreaterThan(0);
    });


    it('animates twist independently of the planar rig and preserves full turns',function(){
        var before=sprite.getAnimationBoneTransform('hand');
        expect(bone.getTwist()).toBe(0);
        expect(typeof sprite.twistTo).toBe('undefined');
        expect(typeof sprite.twistBy).toBe('undefined');
        advanceTestAnimation(bone.twistTo(2,.5,pdg.linearTween),.25);
        expect(bone.getTwist()).toBeCloseTo(1,5);
        expect(bone.getTwist()).toBeCloseTo(1,5);
        advanceTestAnimation(bone,.25);bone.twistBy(2*Math.PI,.5,pdg.linearTween);
        advanceTestAnimation(bone,.5);expect(bone.getTwist()).toBeCloseTo(2+2*Math.PI,4);
        var after=sprite.getAnimationBoneTransform('hand');
        expect(after.x).toBe(before.x);expect(after.y).toBe(before.y);
        expect(after.rotation).toBe(before.rotation);expect(after.scaleX).toBe(before.scaleX);expect(after.scaleY).toBe(before.scaleY);
        advanceTestAnimation(bone.diminish(0,.2,pdg.linearTween),.2);expect(bone.getTwist()).toBe(0);
        bone.twistBy(.5);expect(bone.getTwist()).toBeCloseTo(.5,5);
    });
    it('limits twist without wrapping and starts new controls at the limited value',function(){
        bone.setTwistLimits(-.2,.3).twistTo(2*Math.PI+.1);
        expect(bone.hasTwistLimits()).toBe(true);expect(bone.getTwistMinAngle()).toBe(-.2);expect(bone.getTwistMaxAngle()).toBe(.3);
        expect(bone.getTwist()).toBeCloseTo(.3,5);
        advanceTestAnimation(bone.twistTo(0,.2,pdg.linearTween),.1);expect(bone.getTwist()).toBeCloseTo(.15,5);
        bone.twistBy(-2);expect(bone.getTwist()).toBeCloseTo(-.2,5);
        bone.clearTwistLimits().twistTo(2*Math.PI);expect(bone.hasTwistLimits()).toBe(false);expect(bone.getTwist()).toBeCloseTo(2*Math.PI,4);
    });
    it('runs twist in series, parallel controls and reusable bone scripts',function(){
        bone.series().twistTo(1,.1,pdg.linearTween).twistBy(.5,.1,pdg.linearTween).endSeries();
        advanceTestAnimation(bone,.2);expect(bone.getTwist()).toBeCloseTo(1.5,5);
        bone.twistTo(2,.2,pdg.linearTween).rotateTo(.4,.2,pdg.linearTween);
        advanceTestAnimation(bone,.1);expect(bone.getTwist()).toBeCloseTo(1.75,5);expect(bone.getRotation()).toBeCloseTo(.2,5);
        bone.cancelSchedule();advanceTestAnimation(bone,.2);expect(bone.getTwist()).toBeCloseTo(1.75,5);
        var name='bone-twist-script';pdg.Bone.defineScript(name).series().twistTo(.5,.1,pdg.linearTween).twistBy(.2,.1,pdg.linearTween).endSeries().endScript();
        try {advanceTestAnimation(bone.playScript(name),.2);expect(bone.getTwist()).toBeCloseTo(.7,5);} finally {pdg.Bone.deleteScript(name);}
    });
    it('validates twist edits and invalidated handles',function(){
        bone.setTwistLimits(-1,1).twistTo(.5);
        expect(function(){bone.setTwistLimits(2,1);}).toThrow();expect(function(){bone.setTwistLimits(NaN,1);}).toThrow();
        expect(function(){bone.twistTo(Infinity);}).toThrow();expect(function(){bone.twistBy(1,-1);}).toThrow();
        expect(bone.getTwist()).toBeCloseTo(.5,5);
        sprite.disableAnimationPose();expect(function(){bone.getTwist();}).toThrow();expect(function(){bone.twistTo(1);}).toThrow();
    });

    it('breaks only from supplied torque, releases limits and retains a broken flag',function(){
        bone.setTwistLimits(-.3,.3).setTwistBreakTorque(5).twistTo(20);
        expect(bone.isTwistBroken()).toBe(false);expect(bone.getTwist()).toBeCloseTo(.3,5);
        bone.applyTwistTorque(5);expect(bone.isTwistBroken()).toBe(false);
        bone.applyTwistTorque(-6);expect(bone.isTwistBroken()).toBe(true);expect(bone.hasTwistLimits()).toBe(false);
        expect(bone.getTwist()).toBeCloseTo(20,5);expect(bone.getTwistBreakTorque()).toBe(5);expect(bone.getTwistTorque()).toBe(-6);
        bone.applyTwistTorque(0);expect(bone.isTwistBroken()).toBe(true);
        bone.resetTwistBreak();expect(bone.isTwistBroken()).toBe(false);expect(bone.hasTwistLimits()).toBe(true);expect(bone.getTwist()).toBeCloseTo(.3,5);
        expect(bone.getTwistTorque()).toBe(0);
        bone.applyTwistTorque(6);expect(bone.isTwistBroken()).toBe(true);
        bone.setTwistBreakTorque(0).resetTwistBreak().applyTwistTorque(100);expect(bone.isTwistBroken()).toBe(false);
        expect(function(){bone.setTwistBreakTorque(-1);}).toThrow();expect(function(){bone.setTwistBreakTorque(Infinity);}).toThrow();expect(function(){bone.applyTwistTorque(NaN);}).toThrow();
    });
    it('pauses twist clocks and reverses relative twist with yoyo',function(){
        bone.twistBy(1,.2,pdg.linearTween).pauseSchedule();advanceTestAnimation(bone,.1);expect(bone.getTwist()).toBe(0);
        advanceTestAnimation(bone.resumeSchedule(),.2);expect(bone.getTwist()).toBeCloseTo(1,5);
        advanceTestAnimation(bone.twistBy(.5,.1,pdg.linearTween).yoyo(),.2);expect(bone.getTwist()).toBeCloseTo(1,5);
    });

});

// Both runtime lanes exercise these data-only controls without Chipmunk bodies.
describe('Twist chains',function(){
    var layer,sprite,foot,knee,hip,pelvis;
    var radians=function(degrees){return degrees*Math.PI/180;};
    beforeEach(function(){
        layer=pdg.createSpriteLayer();layer.setUseChipmunkPhysics(false);
        sprite=layer.createSpriteFromSpriterFile(process.cwd()+'/data/human-rig/human.scml');
        expect(sprite.enableAnimationPose('reference')).toBe(true);sprite.pauseAnimation();
        foot=sprite.getBone('left_foot');knee=sprite.getBone('left_shin');hip=sprite.getBone('left_thigh');pelvis=sprite.getBone('root');
        foot.setTwistChain(1,4).setTwistLimits(radians(-5),radians(45)).setTwistBreakTorque(10);
        knee.setTwistChain(0,4).setTwistLimits(0,0).setTwistBreakTorque(20);
        hip.setTwistChain(1,4).setTwistLimits(radians(-10),radians(45)).setTwistBreakTorque(30);
    });
    afterEach(function(){pdg.cleanupLayer(layer);});
    it('uses both ankle and hip travel through a locked knee and stops at the pelvis',function(){
        foot.twistTo(radians(80));
        expect(foot.getTwist()).toBeCloseTo(radians(40),5);expect(knee.getTwist()).toBe(0);expect(hip.getTwist()).toBeCloseTo(radians(40),5);
        expect(foot.getChainTwist()).toBeCloseTo(radians(80),5);expect(pelvis.hasTwistChain()).toBe(false);expect(pelvis.getTwist()).toBe(0);
        foot.twistTo(radians(120));expect(foot.getTwist()).toBeCloseTo(radians(45),5);expect(hip.getTwist()).toBeCloseTo(radians(45),5);expect(foot.getChainTwist()).toBeCloseTo(radians(90),5);
        foot.twistTo(radians(-12));expect(foot.getTwist()).toBeCloseTo(radians(-5),5);expect(hip.getTwist()).toBeCloseTo(radians(-7),5);
        foot.twistTo(radians(-30));expect(foot.getChainTwist()).toBeCloseTo(radians(-15),5);
    });
    it('biases target allocation by joint weights and inverse stiffness',function(){
        foot.setTwistChain(2,4).twistTo(radians(30));
        expect(foot.getTwistWeight()).toBe(2);expect(foot.getTwistStiffness()).toBe(4);
        expect(foot.getTwist()).toBeCloseTo(radians(20),5);expect(hip.getTwist()).toBeCloseTo(radians(10),5);
        foot.setTwistChain(1,8);expect(foot.getTwist()).toBeCloseTo(radians(10),5);expect(hip.getTwist()).toBeCloseTo(radians(20),5);
    });
    it('stops at an unassigned joint and resumes without accumulating samples',function(){
        foot.twistTo(radians(30));knee.clearTwistChain();
        expect(foot.getTwist()).toBeCloseTo(radians(30),5);expect(hip.getTwist()).toBe(0);expect(knee.hasTwistChain()).toBe(false);
        knee.setTwistChain(0,4);expect(foot.getTwist()).toBeCloseTo(radians(15),5);
        for(var i=0;i<5;++i){sprite.getAnimationPose();expect(hip.getTwist()).toBeCloseTo(radians(15),5);expect(foot.getChainTwist()).toBeCloseTo(radians(30),5);}
    });
    it('transmits the same torque through a locked knee and fills travel before the tuned break threshold',function(){
        foot.applyTwistTorque(2);
        expect(foot.getTwist()).toBeCloseTo(.5,5);expect(knee.getTwist()).toBe(0);expect(hip.getTwist()).toBeCloseTo(.5,5);
        expect(foot.getTwistTorque()).toBe(2);expect(knee.getTwistTorque()).toBe(2);expect(hip.getTwistTorque()).toBe(2);expect(pelvis.getTwistTorque()).toBe(0);
        foot.applyTwistTorque(4);expect(foot.getTwist()).toBeCloseTo(radians(45),5);expect(hip.getTwist()).toBeCloseTo(radians(45),5);expect(foot.isTwistBroken()).toBe(false);
        foot.applyTwistTorque(4);expect(foot.getChainTwist()).toBeCloseTo(radians(90),5);
        foot.applyTwistTorque(11);expect(foot.isTwistBroken()).toBe(true);expect(knee.isTwistBroken()).toBe(false);expect(hip.isTwistBroken()).toBe(false);
        expect(foot.getTwist()).toBeCloseTo(11/4,5);
        foot.resetTwistBreak();expect(foot.getTwist()).toBe(0);expect(hip.getTwist()).toBe(0);expect(foot.isTwistBroken()).toBe(false);
        foot.applyTwistTorque(-2);expect(foot.getTwist()).toBeCloseTo(radians(-5),5);expect(hip.getTwist()).toBeCloseTo(radians(-10),5);expect(knee.getTwistTorque()).toBe(-2);
    });
    it('exhausts every movable range before allowing even a weak joint to break',function(){
        foot.setTwistBreakTorque(1);hip.setTwistChain(1,8);
        foot.applyTwistTorque(4);
        expect(foot.getTwist()).toBeCloseTo(radians(45),5);expect(hip.getTwist()).toBeCloseTo(.5,5);
        expect(foot.getTwistTorque()).toBe(4);expect(foot.isTwistBroken()).toBe(false);
        foot.applyTwistTorque(7);expect(foot.isTwistBroken()).toBe(true);expect(knee.isTwistBroken()).toBe(false);expect(hip.isTwistBroken()).toBe(false);
        foot.resetTwistBreak().setTwistBreakTorque(.2).applyTwistTorque(-1);
        expect(foot.getTwist()).toBeCloseTo(radians(-5),5);expect(hip.getTwist()).toBeCloseTo(-.125,5);expect(foot.isTwistBroken()).toBe(false);
        foot.applyTwistTorque(-2);expect(foot.isTwistBroken()).toBe(true);
    });
    it('keeps an unbounded or released joint yielding and tests strength only after a complete hard stop',function(){
        hip.clearTwistLimits();foot.setTwistBreakTorque(.2).applyTwistTorque(100);
        expect(foot.isTwistBroken()).toBe(false);expect(hip.getTwist()).toBeCloseTo(25,5);
        hip.setTwistLimits(0,0);foot.setTwistLimits(0,0).applyTwistTorque(1);
        expect(foot.isTwistBroken()).toBe(true);expect(knee.isTwistBroken()).toBe(false);
        // The released ankle now has unbounded travel, so the chain can yield.
        foot.applyTwistTorque(100);expect(knee.isTwistBroken()).toBe(false);expect(hip.isTwistBroken()).toBe(false);
    });
    it('sums loads from descendant and local inputs before testing joint strengths',function(){
        knee.applyTwistTorque(2);foot.applyTwistTorque(3);
        expect(foot.getTwistTorque()).toBe(3);expect(knee.getTwistTorque()).toBe(5);expect(hip.getTwistTorque()).toBe(5);
        foot.applyTwistTorque(21);expect(foot.isTwistBroken()).toBe(true);expect(knee.isTwistBroken()).toBe(true);expect(hip.isTwistBroken()).toBe(false);
        expect(knee.getTwistTorque()).toBe(23);
    });
    it('animates a chain target with waits, yoyo, cancellation and influence release',function(){
        var before=sprite.getAnimationBoneTransform('left_thigh');
        advanceTestAnimation(foot.series().twistTo(radians(30),.1,pdg.linearTween).twistBy(radians(10),.1,pdg.linearTween).endSeries(),.2);
        expect(foot.getChainTwist()).toBeCloseTo(radians(40),5);
        advanceTestAnimation(foot.twistBy(radians(10),.1,pdg.linearTween).yoyo(),.2);expect(foot.getChainTwist()).toBeCloseTo(radians(40),5);
        advanceTestAnimation(foot.twistTo(radians(80),.2,pdg.linearTween),.1);expect(foot.getChainTwist()).toBeCloseTo(radians(60),5);
        advanceTestAnimation(foot.cancelSchedule(),.2);expect(foot.getChainTwist()).toBeCloseTo(radians(60),5);
        advanceTestAnimation(foot.diminish(0,.1,pdg.linearTween),.1);expect(foot.getChainTwist()).toBe(0);
        expect(sprite.getAnimationBoneTransform('left_thigh').rotation).toBe(before.rotation);
    });
    it('uses stiffness for torque independently of IK weights and supports scripted chain setup',function(){
        foot.setTwistChain(20,8).applyTwistTorque(1);
        expect(foot.getTwist()).toBeCloseTo(.125,5);expect(hip.getTwist()).toBeCloseTo(.25,5);
        expect(knee.getTwistTorque()).toBe(1);
        foot.applyTwistTorque(0);
        var name='bone-twist-chain-script';
        pdg.Bone.defineScript(name).setTwistChain(1,4).series().twistTo(radians(30),.1,pdg.linearTween).twistBy(radians(10),.1,pdg.linearTween).endSeries().endScript();
        try {advanceTestAnimation(foot.playScript(name),.2);expect(foot.getChainTwist()).toBeCloseTo(radians(40),5);} finally {pdg.Bone.deleteScript(name);}
        foot.resetTwistBreak();expect(foot.getChainTwist()).toBeCloseTo(radians(40),5);
    });
    it('validates chain configuration and lifetime',function(){
        expect(function(){foot.setTwistChain(-1,1);}).toThrow();expect(function(){foot.setTwistChain(1,0);}).toThrow();expect(function(){foot.setTwistChain(Infinity,1);}).toThrow();expect(function(){foot.setTwistChain(1,NaN);}).toThrow();
        expect(foot.getTwistStiffness()).toBe(4);expect(foot.hasTwistChain()).toBe(true);
        sprite.disableAnimationPose();expect(function(){foot.getChainTwist();}).toThrow();expect(function(){foot.setTwistChain();}).toThrow();expect(function(){foot.clearTwistChain();}).toThrow();
    });
});
