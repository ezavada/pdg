describe('Sprite camera facing',function(){
    it('validates yaw and pitch, preserves transforms and round-trips snapshots',function(){
        const sprite=new pdg.Sprite();
        expect(sprite.getCameraFacing()).toEqual({yaw:0,pitch:0});
        sprite.setLocation(10,20).setRotation(.4);
        expect(sprite.setCameraFacing({yaw:7,pitch:-.3})).toBe(sprite);
        const facing=sprite.getCameraFacing();facing.yaw=99;
        expect(sprite.getCameraFacing()).toEqual({yaw:7,pitch:-.3});
        expect(sprite.getLocation().x).toBe(10);expect(sprite.getRotation()).toBeCloseTo(.4,5);
        [undefined,{}, {yaw:0}, {yaw:NaN,pitch:0}, {yaw:0,pitch:Infinity}, {yaw:'0',pitch:0}].forEach(value=>expect(()=>sprite.setCameraFacing(value)).toThrow());
        expect(sprite.getCameraFacing()).toEqual({yaw:7,pitch:-.3});
        const writer=new pdg.Serializer();sprite.serialize(writer);
        const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());
        const copy=new pdg.Sprite();copy.deserialize(reader);
        expect(copy.getCameraFacing()).toEqual({yaw:7,pitch:-.3});
    });
    if (typeof pdg.Part.prototype.setDrawing==='function') it('redraws retained artwork from its rest shape for yaw and pitch',function(){
        const sprite=new pdg.Sprite(),part=sprite.createPart('view_art');
        const drawing=pdg.createDrawing(),line=drawing.addLine(new pdg.Point(0,0),new pdg.Point(20,0),new pdg.Attributes());
        part.setDrawing(drawing).setDrawingUpdater(context=>{
            const view=context.cameraFacing;
            line.changeControlPoint(1,new pdg.Point(20*Math.cos(view.yaw),-20*Math.sin(view.yaw)*Math.sin(view.pitch)));
        },{bones:[],bounds:new pdg.Rect(-21,-21,21,21)});
        part.updateDrawing();expect(line.getControlPoint(1).x).toBe(20);
        sprite.setCameraFacing({yaw:Math.PI/2,pitch:0});part.updateDrawing();
        expect(line.getControlPoint(1).x).toBeCloseTo(0,5);expect(line.getControlPoint(1).y).toBeCloseTo(0,5);
        sprite.setCameraFacing({yaw:Math.PI/2,pitch:Math.PI/2});part.updateDrawing();
        expect(line.getControlPoint(1).y).toBeCloseTo(-20,5);
        sprite.setCameraFacing({yaw:0,pitch:0});part.updateDrawing();
        expect(line.getControlPoint(1).x).toBe(20);expect(line.getControlPoint(1).y).toBe(0);
        part.clearDrawingUpdater();sprite.clearParts();
    });
    it('refreshes drawing caches with owned viewpoint samples without a rig',function(){
        const sprite=new pdg.Sprite(),part=sprite.createPart('view'),updates=[];
        part.setDrawingUpdater(context=>{updates.push(context);},{bones:[],bounds:new pdg.Rect(-10,-10,10,10)});
        expect(part.updateDrawing()).toBe(true);expect(part.updateDrawing()).toBe(false);
        sprite.setCameraFacing({yaw:.5,pitch:.2});expect(part.updateDrawing()).toBe(true);
        expect(updates[1].cameraFacing.yaw).toBe(.5);expect(updates[1].cameraFacing.pitch).toBe(.2);
        expect(updates[1].previousCameraFacing.yaw).toBe(0);expect(updates[1].previousCameraFacing.pitch).toBe(0);
        expect(updates[0].cameraFacing.yaw).toBe(0);expect(updates[0].cameraFacing.pitch).toBe(0);
        expect(Object.isFrozen(updates[1].cameraFacing)).toBe(true);
        sprite.setCameraFacing({yaw:.5,pitch:.2});expect(part.updateDrawing()).toBe(false);
        sprite.setCameraFacing({yaw:.5,pitch:.4});expect(part.updateDrawing()).toBe(true);
        expect(updates[2].previousCameraFacing.yaw).toBe(.5);expect(updates[2].previousCameraFacing.pitch).toBe(.2);
        part.clearDrawingUpdater();sprite.clearParts();
    });
});

describe('Part', function() {
    it('transfers retained Parts, bodies and internal joints between owners', function() {
        const source=new pdg.Sprite(),destination=new pdg.Sprite();
        source.setLocation(new pdg.Point(30,40));destination.setLocation(new pdg.Point(-10,20));destination.setScale(2);
        destination.createPart('existing');destination.createPart('spare');
        const arm=source.createPart('arm'),hand=source.createPart('hand'),stay=source.createPart('stay');
        hand.setParentPart(arm).setLocation(new pdg.Point(4,0));
        arm.setupPhysicsBody(3,5).setVelocity(2,1);hand.setupPhysicsBody(2,3);stay.setupPhysicsBody();
        arm.setupCollider().setCircle(.5);
        let drawing;
        if(typeof arm.setDrawing==='function') {
            drawing=pdg.createDrawing();drawing.addRect(new pdg.Rect(0,0,2,3),new pdg.Attributes());arm.setDrawing(drawing);
        }
        const internal=arm.physics.createJoint(hand.physics,pdg.hingeJoint()),boundary=stay.physics.createJoint(arm.physics,pdg.hingeJoint());
        const id=arm.getId(),body=arm.physics,collider=arm.collider,world=arm.getTransform(pdg.partSpace_World);
        expect(destination.transferPart(arm)).toBe(arm);
        expect(arm.getSprite()).toBe(destination);expect(hand.getSprite()).toBe(destination);
        expect(source.getPart(id)).toBe(null);expect(destination.getPart(arm.getId())).toBe(arm);expect(arm.getId()).not.toBe(id);
        expect(arm.physics).toBe(body);expect(arm.collider).toBe(collider);
        expect(internal.isActive()).toBe(true);expect(boundary.isActive()).toBe(false);
        expect(arm.getTransform(pdg.partSpace_World).tx).toBeCloseTo(world.tx,5);expect(body.getVelocity().x).toBe(2);
        source.clearParts();expect(body.isAttached()).toBe(true);
        if(drawing) {
            drawing.addRect(new pdg.Rect(0,0,7,8),new pdg.Attributes());
            expect(arm.getContentBounds().right).toBe(7);
        }
        const writer=new pdg.Serializer();destination.serialize(writer);const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());
        const copy=new pdg.Sprite();copy.deserialize(reader);
        expect(copy.findPart('hand').getParentPart()).toBe(copy.findPart('arm'));
        expect(copy.findPart('arm').physics.getJointCount()).toBe(1);
        destination.clearParts();copy.clearParts();
    });
    it('validates transfers before changing ownership and supports a single Part', function() {
        const a=new pdg.Sprite(),b=new pdg.Sprite(),arm=a.createPart('arm'),hand=a.createPart('hand');
        arm.setLocation(new pdg.Point(10,20));hand.setParentPart(arm).setLocation(new pdg.Point(3,4));
        b.createPart('arm');expect(()=>b.transferPart(arm)).toThrow();expect(arm.getSprite()).toBe(a);expect(hand.getParentPart()).toBe(arm);
        b.clearParts();expect(()=>b.transferPart(null,false)).toThrow();expect(()=>b.transferPart(arm,'yes')).toThrow();
        expect(b.transferPart(arm,false)).toBe(arm);expect(hand.getSprite()).toBe(a);expect(hand.getParentPart()).toBe(null);
        expect(hand.getTransform(pdg.partSpace_World).tx).toBeCloseTo(13,5);
        expect(b.transferPart(arm)).toBe(arm);a.clearParts();b.clearParts();
    });
    it('is Animated, factory-owned and safe to query without bones', function() {
        const sprite=new pdg.Sprite(), part=sprite.createPart('hand');
        expect(part instanceof pdg.Part).toBe(true);
        expect(part instanceof pdg.Animated).toBe(true);
        expect(part.getSprite()).toBe(sprite);
        expect(sprite.getPart(part.getId())).toBe(part);
        expect(sprite.findPart('hand')).toBe(part);
        expect(sprite.findPart('missing')).toBe(null);
        expect(sprite.getPartCount()).toBe(1);
        expect(()=>sprite.removePart(.5)).toThrow();expect(sprite.getPartCount()).toBe(1);
        expect(sprite.getPartNames()).toEqual(['hand']);
        expect(part.getBoneId()).toBe(pdg.boneId_None);
        expect(part.isBoundToBone()).toBe(false);
        expect(()=>new pdg.Part()).toThrow();
        expect(()=>sprite.createPart('hand')).toThrow();
        expect(()=>sprite.createPart('')).toThrow();
        expect(()=>part.bindToBone(0)).toThrow();
        expect(()=>part.bindToBone(0.5)).toThrow();
        expect(part.bindToBone(pdg.boneId_None)).toBe(part);
        sprite.clearParts();
    });
    it('composes local, Sprite and owning-layer transforms', function() {
        const sprite=new pdg.Sprite(),hand=sprite.createPart('hand'),tip=sprite.createPart('tip');
        sprite.moveTo(100,200);sprite.setRotation(Math.PI/2);
        hand.moveTo(10,0);hand.setMovement(4,0);advanceTestAnimation(hand,.25);
        tip.setParentPart(hand);tip.moveTo(2,0);
        expect(hand.getMovement() instanceof pdg.Offset).toBe(true);
        expect(tip.getTransform().tx).toBe(2);
        expect(tip.getTransform(pdg.partSpace_Sprite).tx).toBeCloseTo(13,5);
        const world=tip.getTransform(pdg.partSpace_World);
        expect(world.tx).toBeCloseTo(100,4);expect(world.ty).toBeCloseTo(213,4);
        world.tx=999;expect(tip.getTransform(pdg.partSpace_World).tx).toBeCloseTo(100,4);
        expect(()=>hand.setParentPart(tip)).toThrow();
        expect(hand.getParentPart()).toBe(null);
        const other=new pdg.Sprite(), foreign=other.createPart('foreign');
        expect(()=>hand.setParentPart(foreign)).toThrow();
        ['world',1.5,NaN,Infinity,3].forEach(space=>expect(()=>hand.getTransform(space)).toThrow());
        tip.setParentPart();expect(tip.getTransform(pdg.partSpace_Sprite).tx).toBe(2);
        sprite.clearParts();other.clearParts();
    });
    it('detaches retained references without reusing their identity', function() {
        const sprite=new pdg.Sprite(),old=sprite.createPart('hand'),child=sprite.createPart('child');
        child.setParentPart(old);old.moveTo(12,34);
        const id=old.getId();expect(sprite.removePart(id)).toBe(true);
        expect(sprite.removePart(id)).toBe(false);
        expect(old.getSprite()).toBe(null);expect(old.isAttached()).toBe(false);
        expect(old.getBoneId()).toBe(pdg.boneId_None);
        expect(old.getLocation().x).toBe(12);expect(child.getParentPart()).toBe(null);
        const replacement=sprite.createPart('hand');expect(replacement.getId()).not.toBe(id);
        expect(sprite.getPart(id)).toBe(null);expect(old.getName()).toBe('hand');
        old.setMovement(8,0);advanceTestAnimation(old,.25);expect(old.getLocation().x).toBeCloseTo(14,5);
        sprite.clearParts();expect(child.isAttached()).toBe(false);expect(replacement.isAttached()).toBe(false);
    });
    (typeof pdg.Part.prototype.setDrawing === 'function' ? it : xit)('retains editable Drawing contents through removal and replacement', function() {
        const sprite=new pdg.Sprite(),part=sprite.createPart('art'),drawing=pdg.createDrawing();
        const e=drawing.addRect(new pdg.Rect(0,0,10,20),new pdg.Attributes().fillColor(new pdg.Color(1,0,0)));
        const id=part.getId();part.setLocation(new pdg.Point(3,4));part.setScale(2,3);
        expect(part.setDrawing(drawing)).toBe(part);expect(part.hasContent()).toBe(true);
        expect(part.getContentBounds().right).toBeCloseTo(10,5);
        expect(part.getContentBounds(pdg.partSpace_Sprite).right).toBeCloseTo(23,5);
        drawing.addRect(new pdg.Rect(0,0,30,40),new pdg.Attributes());
        expect(part.getContentBounds().right).toBeCloseTo(30,5);
        sprite.removePart(id);expect(part.hasContent()).toBe(true);expect(part.getLocation().x).toBe(3);
        part.clearContent();expect(part.hasContent()).toBe(false);expect(part.getId()).toBe(id);
        expect(()=>part.getContentBounds(4)).toThrow();
    });

    it('uses animated mounting Parts for retained Sprite attachments', function() {
        const layer=pdg.createSpriteLayer();
        try {
            const child=layer.createSprite(),host=layer.createSprite();host.setLocation(new pdg.Point(10,20));host.setScale(2);
            const socket=host.createPart('socket');socket.setLocation(new pdg.Point(4,5));
            const grip=child.createPart('grip');grip.setLocation(new pdg.Point(3,0));
            const mount=socket.attachSprite(child,pdg.partPlacement_Snap,grip);
            expect(child.getAttachmentPart()).toBe(mount);expect(mount.getAttachedSprite()).toBe(child);
            expect(child.getLocation().x).toBeCloseTo(12,5);expect(child.getScale().x).toBeCloseTo(2,5);
            mount.setMovement(4,0);advanceTestAnimation(mount,.5);expect(child.getLocation().x).toBeCloseTo(16,5);
            expect(()=>child.moveTo(99,0)).toThrow();expect(child.getLocation().x).toBeCloseTo(16,5);
            expect(()=>grip.attachSprite(host)).toThrow();expect(()=>child.setupPhysicsBody()).toThrow();
            mount.detachSprite();expect(child.getAttachmentPart()).toBe(null);expect(child.getLocation().x).toBeCloseTo(16,5);
            const preserved=socket.attachSprite(child,pdg.partPlacement_PreserveWorld,grip);
            expect(child.getLocation().x).toBeCloseTo(16,5);
            host.removePart(socket.getId());expect(preserved.getAttachedSprite()).toBe(null);expect(child.getAttachmentPart()).toBe(null);
            const singular=host.createPart('singular');singular.setScale(0,1);const count=host.getPartCount();
            expect(()=>singular.attachSprite(child)).toThrow();expect(host.getPartCount()).toBe(count);
        } finally { pdg.cleanupLayer(layer); }
    });

    it('retains nested mounts across removal, transfer and layer destruction', function() {
        const first=pdg.createSpriteLayer(),second=pdg.createSpriteLayer();
        let secondAlive=true;
        try {
            const child=first.createSprite(),host=first.createSprite(),tip=first.createSprite();
            const socket=host.createPart('hand'),mount=socket.attachSprite(child);
            const nested=child.createPart('tip').attachSprite(tip);
            expect(()=>first.removeSprite(child)).toThrow();
            expect(()=>second.addSprite(tip)).toThrow();
            expect(first.hasSprite(child)).toBe(true);expect(second.getNthSprite(0)).toBe(null);
            first.removeSprite(host);
            expect(first.getNthSprite(0)).toBe(null);expect(child.getAttachmentPart()).toBe(mount);
            host.setLocation(new pdg.Point(15,30));expect(tip.getLocation().x).toBe(15);
            second.addSprite(host);
            expect(second.getNthSprite(0)).toBe(host);expect(second.getNthSprite(1)).toBe(child);
            expect(second.getNthSprite(2)).toBe(tip);
            first.addSprite(host);expect(second.getNthSprite(0)).toBe(null);expect(first.hasSprite(tip)).toBe(true);
            first.removeAllSprites();expect(nested.getAttachedSprite()).toBe(tip);
            second.addSprite(host);pdg.cleanupLayer(second);secondAlive=false;
            expect(mount.getAttachedSprite()).toBe(child);expect(nested.getAttachedSprite()).toBe(tip);
            mount.detachSprite();expect(child.getAttachmentPart()).toBe(null);
            nested.detachSprite();
        } finally { pdg.cleanupLayer(first);if(secondAlive)pdg.cleanupLayer(second); }
    });

    it('mounts kinematic bodies with one transform owner and releases that restriction on detach', function() {
        const host=new pdg.Sprite(),child=new pdg.Sprite();
        child.setupPhysicsBody().setMode(pdg.physicsBody_Kinematic);
        child.physics.setVelocity(40,0);const hand=host.createPart('hand');hand.setLocation(new pdg.Point(3,0));
        const mount=hand.attachSprite(child);
        expect(child.physics.getState().x).toBe(3);expect(child.physics.getVelocity().x).toBe(0);
        expect(()=>child.physics.setMode(pdg.physicsBody_Dynamic)).toThrow();
        expect(child.physics.getMode()).toBe(pdg.physicsBody_Kinematic);
        expect(()=>child.physics.teleport(new pdg.Point(100,0),0)).toThrow();
        expect(()=>child.physics.setVelocity(1,0)).toThrow();expect(()=>child.physics.setAngularVelocity(1)).toThrow();
        host.setLocation(new pdg.Point(10,20));mount.setLocation(new pdg.Point(2,0));
        expect(child.getLocation().x).toBe(15);expect(child.physics.getState().x).toBe(15);
        mount.detachSprite();child.physics.setMode(pdg.physicsBody_Dynamic);child.physics.teleport(new pdg.Point(5,6),0);
        expect(child.getLocation().x).toBe(5);host.clearParts();child.removePhysicsBody();
    });

    it('keeps dynamic Parts in world space as programmed ancestors change', function() {
        const sprite=new pdg.Sprite(),child=sprite.createPart('child'),parent=sprite.createPart('parent');
        child.setParentPart(parent);child.setLocation(new pdg.Point(4,5));child.setupPhysicsBody();
        parent.setLocation(new pdg.Point(10,20));sprite.setLocation(new pdg.Point(100,200));
        parent.setRotation(.5);parent.setScale(2,-3);
        expect(child.getTransform(pdg.partSpace_World).tx).toBeCloseTo(4,4);
        expect(child.getTransform(pdg.partSpace_World).ty).toBeCloseTo(5,4);
        child.physics.setMode(pdg.physicsBody_Kinematic);child.moveTo(30,0,1);child.setMovement(4,0);
        child.physics.setMode(pdg.physicsBody_Dynamic);expect(child.hasScheduledAnimations()).toBe(false);expect(child.getMovement().x).toBe(0);
        sprite.clearParts();
    });




    // Receiver-tip and overlap coverage lives in ik_controllers.spec.js.;
    [false,true].forEach(function(native) {

    });
    // Receiver-tip and overlap coverage lives in ik_controllers.spec.js.;

    // Receiver-tip and overlap coverage lives in ik_controllers.spec.js.;

});

describe('Part drawing updaters',function(){
    let layer,sprite,part,parent,tip;
    beforeEach(function(){
        layer=pdg.createSpriteLayer();layer.setUseChipmunkPhysics(false);
        sprite=layer.createSpriteFromSpriterFile(process.cwd()+'/data/spriter-regression/arm.scml');
        sprite.enableAnimationPose('reference');sprite.pauseAnimation();
        part=sprite.createPart('twist_art');parent=sprite.getBone('forearm');tip=sprite.getBone('hand');
        parent.setTwistChain();tip.setTwistChain();
    });
    afterEach(function(){pdg.cleanupLayer(layer);});
    function options(bones){return {bones:bones===undefined?['hand']:bones,bounds:new pdg.Rect(-10,-10,40,10)};}
    it('caches resolved inputs and supplies owned previous samples without advancing time',function(){
        const updates=[];
        expect(part.setDrawingUpdater(c=>{updates.push(c);},options())).toBe(part);
        expect(part.hasDrawingUpdater()).toBe(true);expect(part.updateDrawing()).toBe(true);
        expect(updates[0].initial).toBe(true);expect(updates[0].part).toBe(part);expect(part.updateDrawing()).toBe(false);
        tip.twistTo(1,1,pdg.linearTween);expect(part.updateDrawing()).toBe(false);
        advanceTestAnimation(tip,.5);expect(part.updateDrawing()).toBe(true);
        expect(updates[1].bones[0].twist).toBeCloseTo(.25,5);expect(updates[1].bones[0].chainTwist).toBeCloseTo(.5,5);
        expect(updates[1].bones[0].previousTwist).toBe(0);expect(updates[0].bones[0].twist).toBe(0);
        expect(Object.isFrozen(updates[1].bones[0])).toBe(true);
        expect(part.updateDrawing()).toBe(false);part.invalidateDrawing();expect(part.updateDrawing()).toBe(true);
        expect(updates[2].initial).toBe(false);expect(updates[2].bones[0].previousTwist).toBeCloseTo(.25,5);
    });
    it('notices upstream changes, breaks and explicit content invalidation',function(){
        let count=0;part.setDrawingUpdater(()=>{++count;},options());part.updateDrawing();
        parent.twistTo(.4);expect(part.updateDrawing()).toBe(true);expect(tip.getTwist()).toBe(0);
        tip.clearTwistChain().setTwistBreakTorque(1).applyTwistTorque(2);expect(part.updateDrawing()).toBe(true);
        part.clearContent();expect(part.updateDrawing()).toBe(true);expect(count).toBe(4);
        expect(part.clearDrawingUpdater()).toBe(part);expect(part.hasDrawingUpdater()).toBe(false);expect(part.updateDrawing()).toBe(false);
    });
    it('holds errors until invalidation and rejects asynchronous or nested updates',function(){
        let fail=true,count=0;
        part.setDrawingUpdater(()=>{++count;if(fail)throw new Error('bad art');},options([]));
        expect(part.updateDrawing()).toBe(false);expect(part.getDrawingUpdateError()).toBe('bad art');
        expect(part.updateDrawing()).toBe(false);expect(count).toBe(1);
        fail=false;part.invalidateDrawing();expect(part.updateDrawing()).toBe(true);expect(part.getDrawingUpdateError()).toBe('');
        part.setDrawingUpdater(()=>Promise.resolve(),options([]));expect(part.updateDrawing()).toBe(false);
        expect(part.getDrawingUpdateError()).toContain('synchronous');
        part.setDrawingUpdater(()=>part.updateDrawing(),options([]));expect(part.updateDrawing()).toBe(false);
        expect(part.getDrawingUpdateError()).toContain('nest');
    });
    it('rejects invalid registration atomically and safely handles replacement/removal',function(){
        let count=0;part.setDrawingUpdater(()=>{++count;},options());
        [options(['missing']),options(['hand','hand']),options([.5]),{bones:[],bounds:new pdg.Rect(0,0,0,1)}].forEach(o=>expect(()=>part.setDrawingUpdater(()=>{},o)).toThrow());
        expect(part.updateDrawing()).toBe(true);expect(count).toBe(1);
        const writer=new pdg.Serializer();expect(()=>sprite.serialize(writer)).toThrow();
        sprite.disableAnimationPose();expect(part.updateDrawing()).toBe(false);expect(part.getDrawingUpdateError()).toContain('replaced rig');
        sprite.removePart(part.getId());expect(part.hasDrawingUpdater()).toBe(false);expect(part.updateDrawing()).toBe(false);
    });
    it('prevents ownership mutation and transforms during drawing callbacks',function(){
        part.setDrawingUpdater(()=>{sprite.createPart('unsafe');},options([]));expect(part.updateDrawing()).toBe(false);
        expect(sprite.findPart('unsafe')).toBe(null);expect(part.getDrawingUpdateError()).toContain('ownership');
        part.setDrawingUpdater(()=>{part.moveTo(1,2);},options([]));expect(part.updateDrawing()).toBe(false);
        expect(part.getDrawingUpdateError()).toContain('transforms');
    });
    if(pdg.hasGraphics) it('defers offscreen and transparent updates, using an envelope before deformation',function(){
        let port,visibleLayer,visibleSprite,art,element,count=0;
        runs(function(){
            port=pdg.gfx.createOffscreenPort(new pdg.Rect(100,80));visibleLayer=pdg.createSpriteLayer(port);
            visibleSprite=visibleLayer.createSprite();art=visibleSprite.createPart('deforming');
            const drawing=pdg.createDrawing();element=drawing.addRect(new pdg.Rect(200,200,210,210),new pdg.Attributes().fillColor('red'));
            art.setDrawing(drawing).setDrawingUpdater(()=>{
                ++count;[[5,5],[20,5],[20,20],[5,20]].forEach((p,i)=>element.changeControlPoint(i,new pdg.Point(p[0],p[1])));
            },{bones:[],bounds:new pdg.Rect(0,0,220,220)});
            visibleSprite.setLocation(new pdg.Point(500,500));
        });
        waits(80);
        runs(function(){expect(count).toBe(0);visibleSprite.setLocation(new pdg.Point(0,0));});
        waits(80);
        runs(function(){
            expect(count).toBe(1);expect(element.getControlPoint(0).x).toBe(5);
            visibleSprite.setOpacity(0);art.invalidateDrawing();
        });
        waits(80);
        runs(function(){expect(count).toBe(1);visibleSprite.setOpacity(1);});
        waits(80);
        runs(function(){expect(count).toBe(2);pdg.cleanupLayer(visibleLayer);pdg.gfx.closeGraphicsPort(port);});
    });
    (typeof pdg.Part.prototype.setDrawing==='function'?it:xit)('deforms independent multi-element arm drawings from rest without accumulating drift',function(){
        const a=pdg.createTwistArmDrawing(sprite,{forearm:'forearm',hand:'hand',namePrefix:'a'});
        const b=pdg.createTwistArmDrawing(sprite,{forearm:'forearm',hand:'hand',namePrefix:'b'});
        a.forearm.updateDrawing();a.hand.updateDrawing();b.forearm.updateDrawing();b.hand.updateDrawing();
        expect(a.forearmDrawing.getElementCount()).toBe(3);expect(a.handDrawing.getElementCount()).toBe(3);
        const shape=a.handDrawing.getElement(0),line=a.forearmDrawing.getElement(2),rest=shape.getControlPoint(1).y;
        tip.twistTo(Math.PI/2);a.forearm.updateDrawing();a.hand.updateDrawing();
        expect(Math.abs(shape.getControlPoint(1).y)).toBeLessThan(Math.abs(rest));
        expect(Math.abs(line.getControlPoint(1).y)).toBeGreaterThan(0);
        expect(b.handDrawing.getElement(0).getControlPoint(1).y).toBe(rest);
        tip.twistTo(0);a.forearm.updateDrawing();a.hand.updateDrawing();expect(shape.getControlPoint(1).y).toBeCloseTo(rest,5);
        a.dispose();b.dispose();expect(a.forearm.isAttached()).toBe(false);
    });
});
