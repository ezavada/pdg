require('./SpecHelper');
describe('Drawing element animator',function(){
    function polygon(scale,dx){return new pdg.Polygon([new pdg.Point(dx||0,0),new pdg.Point((dx||0)+scale,0),new pdg.Point((dx||0)+scale,scale),new pdg.Point(dx||0,scale)]);}
    function fixture(){const drawing=pdg.createDrawing(),attrs=new pdg.Attributes().fillColor('red');const element=drawing.addPolygon(polygon(10),attrs);return {drawing,attrs,element,animator:element.animator};}
    function x(controller,index){return controller.getPolygon().getPoint(index===undefined?1:index).x;}
    it('is lazy, canonical across aliases and reordering, retained, and read only',function(){
        const f=fixture();expect(f.animator instanceof pdg.ElementController).toBe(true);expect(f.animator instanceof pdg.AnimatedAttributes).toBe(true);
        expect(f.element.animator).toBe(f.animator);expect(f.drawing.getElement(0).animator).toBe(f.animator);
        f.drawing.addRect(new pdg.Rect(1,1,2,2),new pdg.Attributes());f.element.moveToFront();expect(f.drawing.getElement(1).animator).toBe(f.animator);
        const descriptor=Object.getOwnPropertyDescriptor(pdg.ElementRef.prototype,'animator');expect(typeof descriptor.get).toBe('function');expect(descriptor.set).toBeUndefined();
        expect(()=>new pdg.ElementController()).toThrow();
    });
    it('binds inherited appearance and transforms without editing the supplied Attributes',function(){
        const f=fixture();expect(f.animator.changeFillOpacity(.2,.5,pdg.linearTween).moveTo(20,0,.5,pdg.linearTween)).toBe(f.animator);
        advanceTestAnimation(f.animator,.25);expect(f.element.getAttributes().getFillOpacity()).toBeCloseTo(.6,5);expect(f.element.getAttributes().getTransform()[6]).toBeCloseTo(10,5);
        expect(f.attrs.getFillOpacity()).toBe(1);expect(f.attrs.getTransform()[6]).toBe(0);
    });
    it('morphs local coordinates, bounds and hit tests in one shared schedule',function(){
        const f=fixture();f.animator.morph(polygon(30),1,pdg.linearTween).changeFillOpacity(0,1,pdg.linearTween);
        advanceTestAnimation(f.animator,.5);expect(x(f.animator)).toBeCloseTo(20,5);expect(f.element.getControlPoint(1).x).toBeCloseTo(20,5);
        expect(f.drawing.getBounds().right).toBeCloseTo(20,5);expect(f.drawing.getElementHitBy(new pdg.Point(15,5))).not.toBeNull();expect(f.drawing.getElementHitBy(new pdg.Point(25,5))).toBeNull();
        expect(f.element.getAttributes().getFillOpacity()).toBeCloseTo(.5,5);
    });
    it('captures targets immediately and sources at activation',function(){
        const f=fixture(),target=polygon(30);f.animator.morph(polygon(20),.5,pdg.linearTween).andThen().morph(target,.5,pdg.linearTween);target.setPoint(1,new pdg.Point(100,0));
        advanceTestAnimation(f.animator,.75);expect(x(f.animator)).toBeCloseTo(25,5);advanceTestAnimation(f.animator,.25);expect(x(f.animator)).toBeCloseTo(30,5);
    });
    it('retargets continuously from the visible geometry and supports element/controller destinations',function(){
        const f=fixture(),other=f.drawing.addPolygon(polygon(40),new pdg.Attributes());f.animator.morph(polygon(30),1,pdg.linearTween);advanceTestAnimation(f.animator,.25);
        expect(x(f.animator)).toBeCloseTo(15,5);f.animator.morph(other,.5,pdg.linearTween);expect(x(f.animator)).toBeCloseTo(15,5);
        advanceTestAnimation(f.animator,.25);expect(x(f.animator)).toBeCloseTo(27.5,5);advanceTestAnimation(f.animator,.25);expect(x(f.animator)).toBeCloseTo(40,5);
        f.animator.morph(other.animator,0);expect(x(f.animator)).toBeCloseTo(40,5);
    });
    it('supports zero duration, detached snapshots, and immediate control point edits',function(){
        const f=fixture(),snapshot=f.animator.getPolygon();snapshot.setPoint(1,new pdg.Point(99,0));expect(x(f.animator)).toBe(10);
        f.animator.morph(polygon(30),0);expect(x(f.animator)).toBe(30);f.animator.morph(polygon(50),1,pdg.linearTween);advanceTestAnimation(f.animator,.25);
        f.element.changeControlPoint(1,new pdg.Point(17,0));advanceTestAnimation(f.animator,.5);expect(x(f.animator)).toBe(17);
        f.animator.setPolygon(polygon(5));expect(x(f.animator)).toBe(5);
    });
    it('supports shared pause, repeat, yoyo, and rate controls',function(){
        const f=fixture();f.animator.morph(polygon(30),.5,pdg.linearTween).yoyo().repeat(1).speedUp(2,0);
        advanceTestAnimation(f.animator,.125);expect(x(f.animator)).toBeCloseTo(20,4);f.animator.pauseSchedule();advanceTestAnimation(f.animator,.2);expect(x(f.animator)).toBeCloseTo(20,4);
        f.animator.resumeSchedule();advanceTestAnimation(f.animator,.375);expect(x(f.animator)).toBeCloseTo(10,4);advanceTestAnimation(f.animator,.25);expect(x(f.animator)).toBeCloseTo(30,4);advanceTestAnimation(f.animator,.25);expect(x(f.animator)).toBeCloseTo(10,4);
    });
    it('rejects amplitude modifiers before mutating morph geometry',function(){
        const f=fixture();f.animator.morph(polygon(30),1);expect(()=>f.animator.increase(2,0)).toThrow();expect(x(f.animator)).toBe(10);
    });
    it('enforces controller attribute ownership and preserves geometry through appearance reset',function(){
        const f=fixture();f.animator.morph(polygon(30),1,pdg.linearTween).changeFillOpacity(0,1,pdg.linearTween);advanceTestAnimation(f.animator,.25);
        expect(()=>f.element.clearLiveAttributes()).toThrow();expect(()=>f.element.setLiveAttributes(new pdg.AnimatedAttributes())).toThrow();expect(f.element.hasLiveAttributes()).toBe(true);
        f.element.setLiveAttributes(f.animator);f.element.resetAttributes(new pdg.Attributes().fillOpacity(.7));advanceTestAnimation(f.animator,.25);
        expect(x(f.animator)).toBeCloseTo(20,5);expect(f.element.getAttributes().getFillOpacity()).toBeCloseTo(.7,5);
    });
    it('invalidates removed bindings without retargeting another element',function(){
        const f=fixture(),other=f.drawing.addPolygon(polygon(60),new pdg.Attributes());f.animator.morph(polygon(30),1);f.element.remove();
        expect(()=>f.element.animator).toThrow();expect(()=>f.animator.getPolygon()).toThrow();expect(()=>f.animator.morph(polygon(40),1)).toThrow();expect(f.animator.hasScheduledAnimations()).toBe(false);expect(other.getControlPoint(1).x).toBe(60);
    });
    it('supports appearance on nonpolygon elements while rejecting their geometry operations',function(){
        const drawing=pdg.createDrawing(),element=drawing.addRect(new pdg.Rect(0,0,10,10),new pdg.Attributes()),a=element.animator;
        a.changeFillOpacity(.4,.5,pdg.linearTween);advanceTestAnimation(a,.5);expect(element.getAttributes().getFillOpacity()).toBeCloseTo(.4,5);
        expect(()=>a.getPolygon()).toThrow();expect(()=>a.morph(polygon(20),.5)).toThrow();
    });
    it('prepares unequal, reversed and collapsed outlines without removing original vertices',function(){
        const a=polygon(10),b=new pdg.Polygon([new pdg.Point(0,0),new pdg.Point(0,20),new pdg.Point(20,20),new pdg.Point(20,10),new pdg.Point(20,0)]);
        const prepared=pdg.prepareMorph([a,b],{landmarks:[[0,1,2,3],[0,4,2,1]],maxPoints:32});expect(prepared[0].getPointCount()).toBe(prepared[1].getPointCount());
        expect(prepared[0].getPoint(0).x).toBe(0);expect(prepared[1].getPoint(0).x).toBe(0);
        for(const [source,result] of [[a,prepared[0]],[b,prepared[1]]])for(let i=0;i<source.getPointCount();++i){const p=source.getPoint(i);let found=false;for(let j=0;j<result.getPointCount();++j){const q=result.getPoint(j);found=found || (p.x===q.x && p.y===q.y);}expect(found).toBe(true);}
        const collapsed=new pdg.Polygon([new pdg.Point(1,1),new pdg.Point(1,1),new pdg.Point(1,1)]);const family=pdg.prepareMorph([a,b,collapsed]);expect(family[0].getPointCount()).toBe(family[2].getPointCount());
        expect(()=>pdg.prepareMorph([a,b],{maxPoints:4})).toThrow();expect(()=>pdg.prepareMorph([a,b],{landmarks:[[0,1],[0,1,2]]})).toThrow();
    });
    it('validates morph requests before changing a running schedule',function(){
        const f=fixture();f.animator.morph(polygon(30),1,pdg.linearTween);advanceTestAnimation(f.animator,.25);
        expect(()=>f.animator.morph(new pdg.Polygon([new pdg.Point(0,0),new pdg.Point(1,0),new pdg.Point(0,1)]),1)).toThrow();
        for(const seconds of [-1,Infinity,NaN])expect(()=>f.animator.morph(polygon(40),seconds)).toThrow();advanceTestAnimation(f.animator,.25);expect(x(f.animator)).toBeCloseTo(20,5);
    });
    it('records portable target snapshots and restores active geometry/yoyo history',function(){
        const f=fixture(),name='element-morph-snapshot',target=polygon(30);
        pdg.Animated.defineScript(name).morph(target,.4,pdg.linearTween).yoyo().endScript();target.setPoint(1,new pdg.Point(999,0));
        try{
            f.animator.playScript(name);advanceTestAnimation(f.animator,.3);expect(x(f.animator)).toBeCloseTo(25,4);
            const writer=new pdg.Serializer();expect(writer.sizeof_obj(f.animator)).toBeGreaterThan(0);writer.serialize_obj(f.animator);
            const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());const restored=reader.deserialize_obj();
            expect(restored instanceof pdg.ElementController).toBe(true);expect(x(restored)).toBeCloseTo(25,4);advanceTestAnimation(restored,.3);expect(x(restored)).toBeCloseTo(20,4);advanceTestAnimation(restored,.2);expect(x(restored)).toBeCloseTo(10,4);
            expect(x(f.animator)).toBeCloseTo(25,4);
        }finally{pdg.Animated.deleteScript(name);}
    });
    it('restores saved geometry marks after later retargets',function(){
        const f=fixture();f.animator.series().morph(polygon(20),.2,pdg.linearTween).mark('open').morph(polygon(40),.4,pdg.linearTween).endSeries();
        advanceTestAnimation(f.animator,.4);expect(x(f.animator)).toBeCloseTo(30,4);f.animator.jumpToMark('open');expect(x(f.animator)).toBeCloseTo(20,4);advanceTestAnimation(f.animator,.2);expect(x(f.animator)).toBeCloseTo(30,4);
    });
    if(pdg.hasGraphics)it('automatically uses the Drawing owner Scene without double advancement',function(){
        const f=fixture(),scene=new pdg.Scene(),other=new pdg.Scene();scene.setManual(true);other.setManual(true);
        try{
            const layer=scene.createSpriteLayer();layer.setUseChipmunkPhysics(false);const part=layer.createSprite().createPart('mouth');part.setDrawing(f.drawing);scene.addAnimated(f.animator);
            expect(()=>other.addAnimated(f.animator)).toThrow();f.animator.morph(polygon(30),1,pdg.linearTween);scene.advance(.25);expect(x(f.animator)).toBeCloseTo(15,4);
            scene.setTimeScale(2);scene.advance(.25);expect(x(f.animator)).toBeCloseTo(25,4);
        }finally{scene.dispose();other.dispose();}
    });
    it('reclaims stale endpoint records during repeated live retargeting',function(){
        const f=fixture();let baseline=0,last=0;
        for(let i=0;i<400;++i){f.animator.morph(polygon(i%2?10:30),.1,pdg.linearTween);advanceTestAnimation(f.animator,.02);
            if(i===40 || i===399){const writer=new pdg.Serializer();const size=writer.sizeof_obj(f.animator);if(i===40)baseline=size;else last=size;}}
        expect(last).toBeLessThan(baseline+1024);
    });
    it('morphs exact coincident hidden endpoints while preserving all corresponding vertices',function(){
        const f=fixture(),closed=new pdg.Polygon([new pdg.Point(5,5),new pdg.Point(5,5),new pdg.Point(5,5),new pdg.Point(5,5)]);
        f.animator.morph(closed,.2,pdg.linearTween);advanceTestAnimation(f.animator,.2);expect(f.element.getControlPoints().length).toBe(4);expect(x(f.animator)).toBe(5);
        f.animator.morph(polygon(20),.2,pdg.linearTween);advanceTestAnimation(f.animator,.1);expect(x(f.animator)).toBeCloseTo(12.5,4);
    });

    it('restores inherited frame and matrix animation state alongside geometry',function(){
        function snapshot(value){const writer=new pdg.Serializer();writer.serialize_obj(value);const reader=new pdg.Deserializer();reader.setDataPtr(writer.getDataPtr());return reader.deserialize_obj();}
        const f=fixture();f.animator.morph(polygon(30),1,pdg.linearTween).changeFrames(2,6,1,pdg.linearTween).changeTransform([2,0,0,0,3,0,20,10,1],1,pdg.linearTween);advanceTestAnimation(f.animator,.25);
        const copy=snapshot(f.animator);advanceTestAnimation(copy,.25);advanceTestAnimation(f.animator,.25);
        expect(copy.getFrame()).toBe(f.animator.getFrame());expect(x(copy)).toBeCloseTo(x(f.animator),4);
        for(const index of [0,4,6,7])expect(copy.getTransform()[index]).toBeCloseTo(f.animator.getTransform()[index],4);
        const pending=fixture();pending.animator.wait(.3).changeFrames(3,7,.5,pdg.linearTween);advanceTestAnimation(pending.animator,.1);const resumed=snapshot(pending.animator);advanceTestAnimation(resumed,.4);expect(resumed.getFrame()).toBe(5);
    });

    it('retains geometry referenced by saved Troupe member marks through later retargets',function(){
        const f=fixture(),troupe=createTestTroupe(),name='element-troupe-mark';troupe.add(f.animator);
        pdg.Animated.defineScript(name).series().morph(polygon(20),.2,pdg.linearTween).mark('open').morph(polygon(40),2,pdg.linearTween).endSeries().endScript();
        try{troupe.playScript(name);advanceTestAnimation(troupe,.3);for(let i=0;i<10;++i){f.animator.morph(polygon(i%2?50:60),.1,pdg.linearTween);advanceTestAnimation(troupe,.02);}troupe.jumpToMark('open');expect(x(f.animator)).toBeCloseTo(20,4);}
        finally{pdg.Animated.deleteScript(name);}
    });

});
