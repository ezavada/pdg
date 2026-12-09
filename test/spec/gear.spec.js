describe('Rotation gear couplings',function(){
    it('follows either update order, captures phase, rejects cycles and disposes',function(){
        const a=new pdg.Animated(),b=new pdg.Animated();a.setRotation(.2);b.setRotation(.7);
        const gear=pdg.gear(a,b,{ratio:-2});
        try {
            expect(gear.getAttributes().mode).toBe('animated');
            a.setRotation(.4);advanceTestAnimation(a,0);advanceTestAnimation(b,0);expect(b.getRotation()).toBeCloseTo(.3,5);
            expect(()=>pdg.gear(a,b)).toThrow();expect(()=>pdg.gear(b,a)).toThrow();
            const before=gear.getAttributes();expect(()=>gear.updateAttributes({ratio:0})).toThrow();expect(gear.getAttributes()).toEqual(before);
            gear.updateAttributes({ratio:3});expect(gear.getAttributes().phase).toBeCloseTo(1.1,5);
            gear.resetAttributes({});expect(gear.getAttributes().ratio).toBe(1);
        } finally {gear.dispose();}
        expect(gear.isActive()).toBe(false);gear.dispose();advanceTestAnimation(a,.1);advanceTestAnimation(b,.1);
    });
    it('rejects malformed settings before creating a coupling',function(){
        const a=new pdg.Animated(),b=new pdg.Animated();
        for(const options of [{ratio:0},{ratio:NaN},{phase:Infinity},{maxTorque:-1},{mode:'unknown'},{typo:1}])expect(()=>pdg.gear(a,b,options)).toThrow();
        const gear=pdg.gear(a,b);gear.dispose();
    });
    it('stops when animation helper registrations are removed',function(){
        const a=new pdg.Animated(),b=new pdg.Animated(),gear=pdg.gear(a,b);
        a.clearAnimationHelpers();b.clearAnimationHelpers();expect(gear.isActive()).toBe(false);gear.dispose();
    });
    it('propagates a chain even when the driver updates last',function(){
        const a=new pdg.Animated(),b=new pdg.Animated(),c=new pdg.Animated();
        const ab=pdg.gear(a,b,{ratio:2,phase:0}),bc=pdg.gear(b,c,{ratio:3,phase:0});
        try {advanceTestAnimation(c,0);advanceTestAnimation(b,0);a.setRotation(.25);advanceTestAnimation(a,0);expect(b.getRotation()).toBeCloseTo(.5,6);expect(c.getRotation()).toBeCloseTo(1.5,6);}
        finally {bc.dispose();ab.dispose();}
    });
});
