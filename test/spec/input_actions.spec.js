describe('Input actions', function() {
    var input, game, menu, id=0;
    function key(code,down) { input.feed({kind:'key',code:code,down:down}); }
    beforeEach(function() {
        input=pdg.getInputManager();input.cancelReplay();if(input.isRecording())input.endRecording();input.cancel('testReset');input.advance();
        game=input.createContext('input-test-'+(++id));
        game.defineAction('jump',{type:'button'});
        game.bind('jump',{id:'keyboard',source:'key',code:'Space'});
        game.bind('jump',{id:'alternate',source:'key',code:'KeyJ'});
        input.pushContext(game);
    });
    afterEach(function() {input.cancelReplay();if(input.isRecording())input.endRecording();if(menu){input.popContext(menu);menu=null;}input.cancelCapture();input.popContext(game);input.cancel('testReset');input.advance();});
    it('accepts the dedicated Help key as an alternate action binding',function() {
        game.bind('jump',{id:'help',source:'key',code:'Help'});
        key('Help',true);expect(input.advance().pressed('jump')).toBe(true);
        key('Help',false);expect(input.advance().released('jump')).toBe(true);
    });
    it('preserves taps, ignores repeat, aggregates bindings and freezes snapshots',function() {
        key('Space',true);var first=input.advance();expect(first.pressed('jump')).toBe(true);
        key('Space',true);key('KeyJ',true);key('Space',false);var held=input.advance();
        expect(held.held('jump')).toBe(true);expect(held.released('jump')).toBe(false);expect(held.pressed('jump')).toBe(false);
        key('KeyJ',false);input.advance();key('Space',true);key('Space',false);
        var tap=input.advance();expect(tap.pressed('jump')).toBe(true);expect(tap.released('jump')).toBe(true);expect(tap.held('jump')).toBe(false);
        expect(first.held('jump')).toBe(true);expect(Object.isFrozen(first.state('jump'))).toBe(true);expect(Object.isFrozen(first.vector('jump'))).toBe(true);
    });
    it('resolves typed handles and normalizes opposing directions',function() {
        var handle=game.defineAction('move',{type:'vector2',mode:'direction'});
        game.bind('move',{id:'keys',source:'keyVector',left:'KeyA',right:'KeyD',up:'KeyW',down:'KeyS',normalize:true});
        key('KeyD',true);key('KeyW',true);expect(input.advance().vector(handle).x).toBeCloseTo(Math.SQRT1_2,6);
        key('KeyA',true);expect(input.advance().vector(handle).x).toBe(0);
    });
    it('cancels and rearms held controls through modal contexts and focus loss',function() {
        key('Space',true);input.advance();menu=input.createContext(game.name+'-menu');menu.defineAction('select',{type:'button'});
        menu.bind('select',{id:'keyboard',source:'key',code:'Space'});input.pushContext(menu,{modal:true});
        var cancelled=input.advance();expect(cancelled.released('jump')).toBe(true);expect(cancelled.state('jump').cancellationReason).toBe('contextChanged');
        input.popContext(menu);menu=null;expect(input.advance().held('jump')).toBe(false);
        key('Space',false);key('Space',true);expect(input.advance().pressed('jump')).toBe(true);
        input.feed({kind:'focusLost'});expect(input.advance().state('jump').cancellationReason).toBe('focusLost');
    });
    it('captures a new control, reports conflicts and persists replacements and explicit unbinds',function() {
        key('Space',true);input.advance();input.beginCapture({devices:['keyboard']});key('Space',true);
        expect(input.captureResult().status).toBe('waiting');key('KeyJ',true);var candidate=input.captureResult();
        expect(candidate.status).toBe('candidate');expect(candidate.binding.code).toBe('KeyJ');
        expect(input.conflicts(candidate.binding).some(function(c){return c.context===game.name && c.slot==='alternate';})).toBe(true);
        game.overrideBinding('jump','keyboard',candidate.binding);var saved=input.exportOverrides();game.resetOverrides('jump');
        expect(input.importOverrides(saved)).toEqual([]);key('KeyJ',false);key('KeyJ',true);expect(input.advance().pressed('jump')).toBe(true);
        game.overrideBinding('jump','keyboard',null);game.overrideBinding('jump','alternate',null);saved=input.exportOverrides();input.resetOverrides();input.importOverrides(JSON.stringify(saved));
        key('Space',false);key('Space',true);expect(input.advance().held('jump')).toBe(false);
        var before=JSON.stringify(input.exportOverrides());expect(function(){input.importOverrides({version:99,overrides:[]});}).toThrow();expect(JSON.stringify(input.exportOverrides())).toBe(before);
    });
    it('tracks simultaneous contacts, including cancellation outside a touch region',function() {
        game.bind('jump',{id:'touch',source:'touchButton',bounds:{left:100,top:0,right:200,bottom:100}});
        game.defineAction('move',{type:'vector2'});game.bind('move',{id:'touch',source:'touchStick',radius:25,bounds:{left:0,top:0,right:100,bottom:100}});
        input.feed({kind:'touchBegin',contact:100,x:20,y:20}).feed({kind:'touchBegin',contact:200,x:150,y:20});
        input.advance();input.feed({kind:'touchMove',contact:100,x:70,y:20}).feed({kind:'touchMove',contact:200,x:500,y:20});
        var both=input.advance();expect(both.vector('move').x).toBe(1);expect(both.held('jump')).toBe(true);
        input.feed({kind:'touchCancel',contact:200});var cancel=input.advance();expect(cancel.released('jump')).toBe(true);expect(cancel.state('jump').cancellationReason).toBe('touchCancelled');expect(cancel.vector('move').x).toBe(1);
    });
    it('accepts virtual UI sources, resets deltas and rejects nonfinite input',function() {
        game.bind('jump',{id:'ui',source:'programmatic',name:game.name+'.jump'});input.submit(game.name+'.jump',true);expect(input.advance().pressed('jump')).toBe(true);
        game.defineAction('pan',{type:'vector2',mode:'delta'});game.bind('pan',{id:'mouse',source:'pointerDelta'});
        input.feed({kind:'pointer',x:1,y:2}).feed({kind:'pointer',x:4,y:8}).feed({kind:'pointer',x:6,y:10});
        var snap=input.advance();expect(snap.vector('pan').x).toBe(5);expect(snap.vector('pan').y).toBe(8);var empty=input.advance().vector('pan');expect(empty.x).toBe(0);expect(empty.y).toBe(0);
        expect(function(){input.feed({kind:'pointer',x:NaN});}).toThrow();expect(function(){input.feed({kind:'touchBegin',contact:-1});}).toThrow();
    });
    it('scales browser contacts, tracks releases and disposes listeners',function() {
        function Target(){this.listeners={};}
        Target.prototype.addEventListener=function(type,fn){(this.listeners[type] || (this.listeners[type]=[])).push(fn);};
        Target.prototype.removeEventListener=function(type,fn){this.listeners[type]=(this.listeners[type] || []).filter(function(f){return f!==fn;});};
        Target.prototype.dispatch=function(type,event){(this.listeners[type] || []).slice().forEach(function(fn){fn(event);});};
        var win=new Target(),doc=new Target(),canvas=new Target();doc.defaultView=win;canvas.ownerDocument=doc;
        canvas.width=400;canvas.height=200;canvas.getBoundingClientRect=function(){return {left:20,top:10,width:200,height:100};};canvas.setPointerCapture=function(){};
        game.bind('jump',{id:'touch',source:'touchButton',bounds:{left:200,top:0,right:400,bottom:200}});
        var dispose=input.attachBrowser(canvas);
        canvas.dispatch('pointerdown',{pointerType:'touch',pointerId:123,clientX:170,clientY:50});
        expect(input.advance().held('jump')).toBe(true);
        canvas.dispatch('pointerup',{pointerType:'touch',pointerId:123,clientX:500,clientY:50});
        canvas.dispatch('lostpointercapture',{pointerType:'touch',pointerId:123,clientX:500,clientY:50});
        var release=input.advance();expect(release.released('jump')).toBe(true);expect(release.state('jump').cancellationReason).toBe('');
        win.dispatch('keydown',{code:'Space',key:' ',repeat:false});expect(input.advance().pressed('jump')).toBe(true);
        win.dispatch('keydown',{code:'Space',key:' ',repeat:true});expect(input.advance().pressed('jump')).toBe(false);
        win.dispatch('blur',{});expect(input.advance().state('jump').cancellationReason).toBe('focusLost');
        win.dispatch('keydown',{code:'Space',key:' ',repeat:true});expect(input.advance().held('jump')).toBe(false);
        win.dispatch('keyup',{code:'Space',key:' '});win.dispatch('keydown',{code:'Space',key:' ',repeat:false});expect(input.advance().pressed('jump')).toBe(true);
        win.dispatch('blur',{});input.advance();win.dispatch('keydown',{code:'Space',key:' ',repeat:false});expect(input.advance().pressed('jump')).toBe(true);
        input.beginCapture();doc.hidden=true;doc.dispatch('visibilitychange',{});expect(input.captureResult().status).toBe('cancelled');
        dispose();dispose();expect(canvas.listeners.pointerdown.length).toBe(0);expect(win.listeners.keydown.length).toBe(0);
    });

    it('uses only the selected axis component for values and edges',function() {
        game.defineAction('horizontal',{type:'axis',mode:'delta'});
        game.bind('horizontal',{id:'wheel',source:'wheel',component:'x'});
        game.defineAction('vertical',{type:'axis',mode:'delta'});
        game.bind('vertical',{id:'wheel',source:'wheel',component:'y'});
        input.feed({kind:'wheel',x:0,y:5});var snap=input.advance();
        expect(snap.axis('horizontal')).toBe(0);expect(snap.held('horizontal')).toBe(false);expect(snap.pressed('horizontal')).toBe(false);
        expect(snap.axis('vertical')).toBe(5);expect(snap.pressed('vertical')).toBe(true);expect(snap.vector('vertical').y).toBe(0);
        input.feed({kind:'wheel',x:3,y:0});snap=input.advance();
        expect(snap.axis('vertical')).toBe(0);expect(snap.held('vertical')).toBe(false);expect(snap.pressed('vertical')).toBe(false);
        expect(snap.axis('horizontal')).toBe(3);expect(snap.pressed('horizontal')).toBe(true);
    });

    it('tracks browser mouse chords and releases every button',function() {
        function Target(){this.listeners={};}
        Target.prototype.addEventListener=function(type,fn){this.listeners[type]=fn;};
        Target.prototype.removeEventListener=function(type){delete this.listeners[type];};
        var win=new Target(),doc=new Target(),canvas=new Target();doc.defaultView=win;canvas.ownerDocument=doc;
        canvas.width=canvas.height=100;canvas.getBoundingClientRect=function(){return {left:0,top:0,width:100,height:100};};canvas.setPointerCapture=function(){};
        game.bind('jump',{id:'left',source:'mouseButton',button:'left'});
        game.defineAction('aim',{type:'button'});game.bind('aim',{id:'right',source:'mouseButton',button:'right'});
        var dispose=input.attachBrowser(canvas);
        function mouse(type,button,buttons){canvas.listeners[type]({pointerType:'mouse',pointerId:1,clientX:20,clientY:20,button:button,buttons:buttons});return input.advance();}
        try {
            expect(mouse('pointerdown',0,1).pressed('jump')).toBe(true);
            var chord=mouse('pointermove',2,3);expect(chord.held('jump')).toBe(true);expect(chord.pressed('aim')).toBe(true);
            var leftUp=mouse('pointermove',0,2);expect(leftUp.released('jump')).toBe(true);expect(leftUp.held('aim')).toBe(true);
            var rightUp=mouse('pointerup',2,0);expect(rightUp.released('aim')).toBe(true);expect(rightUp.held('jump')).toBe(false);
            // Capture loss after a normal release must not cancel unrelated input.
            key('Space',true);input.advance();canvas.listeners.lostpointercapture({pointerType:'mouse',pointerId:1});
            expect(input.advance().held('jump')).toBe(true);
        } finally {dispose();}
    });

    it('suppresses pending presses when capture or touch cancellation interrupts an action',function() {
        key('Space',true);input.beginCapture({devices:['keyboard']});var captured=input.advance();
        expect(captured.pressed('jump')).toBe(false);expect(captured.held('jump')).toBe(false);input.cancelCapture();key('Space',false);
        game.bind('jump',{id:'touch',source:'touchButton',bounds:{left:0,top:0,right:100,bottom:100}});
        input.feed({kind:'touchBegin',contact:1,x:20,y:20}).feed({kind:'touchCancel',contact:1});var touch=input.advance();
        expect(touch.pressed('jump')).toBe(false);expect(touch.state('jump').cancellationReason).toBe('touchCancelled');
    });

    it('keeps numeric handles independent when qualified names collide',function() {
        var first=game.defineAction('sub/select',{type:'button'});
        game.bind('sub/select',{id:'source',source:'programmatic',name:game.name+'.first'});
        menu=input.createContext(game.name+'/sub');var second=menu.defineAction('select',{type:'button'});
        menu.bind('select',{id:'source',source:'programmatic',name:game.name+'.second'});input.pushContext(menu);
        input.submit(game.name+'.first',true);var snapshot=input.advance();
        expect(snapshot.held(first)).toBe(true);expect(snapshot.held(second)).toBe(false);
    });

    it('restores the live modal stack on every replay exit',function() {
        input.beginRecording();input.advance(.01);var stream=input.endRecording();
        input.beginRecording();var empty=input.endRecording();
        menu=input.createContext(game.name+'-menu');menu.defineAction('select',{type:'button'});
        menu.bind('select',{id:'key',source:'key',code:'Enter'});input.pushContext(menu,{modal:true});
        for(var ending=0;ending<3;++ending) {
            input.beginReplay(ending===2?empty:stream);
            if(ending===0)input.cancelReplay();
            if(ending===1){input.advance();input.advance();}
            expect(input.getReplayStatus().playing).toBe(false);
            key('Enter',true);expect(input.advance().pressed('select')).toBe(true);
            key('Space',true);expect(input.advance().held('jump')).toBe(false);
            key('Enter',false);key('Space',false);input.advance();
            input.popContext(menu);key('Space',true);expect(input.advance().pressed('jump')).toBe(true);
            key('Space',false);input.advance();input.pushContext(menu,{modal:true});
        }
    });

    it('records update frames, replays historical bindings and restores current preferences',function() {
        key('Space',true);input.advance();input.beginRecording();
        var first=input.advance(.01);key('Space',false);key('Space',true);key('Space',false);var tap=input.advance(.02);
        var stream=input.endRecording();expect(stream.format).toBe('pdg-input-stream');expect(stream.version).toBe(1);expect(stream.frames.length).toBe(2);
        game.overrideBinding('jump','keyboard',{id:'keyboard',source:'key',code:'KeyK'});var preferences=JSON.stringify(input.exportOverrides());
        input.beginReplay(JSON.stringify(stream));key('KeyK',true);
        var replayFirst=input.advance();expect(replayFirst.held('jump')).toBe(first.held('jump'));expect(replayFirst.pressed('jump')).toBe(false);
        expect(input.getReplayStatus().deltaSeconds).toBe(.01);expect(JSON.stringify(input.exportOverrides())).toBe(preferences);
        var replayTap=input.advance();expect(replayTap.pressed('jump')).toBe(tap.pressed('jump'));expect(replayTap.released('jump')).toBe(tap.released('jump'));expect(input.getReplayStatus().finished).toBe(true);
        input.advance();expect(input.getReplayStatus().playing).toBe(false);expect(JSON.stringify(input.exportOverrides())).toBe(preferences);
        key('KeyK',true);expect(input.advance().held('jump')).toBe(false);key('KeyK',false);key('KeyK',true);expect(input.advance().pressed('jump')).toBe(true);
    });
    it('drains frames for a streaming writer, keeps a pending tail and rejects malformed replay atomically',function() {
        input.beginRecording();var header=input.getRecording();key('Space',true);input.advance(.125);var frames=input.drainRecordedFrames();
        expect(frames.length).toBe(1);expect(frames[0].deltaSeconds).toBe(.125);expect(input.getRecording().frames.length).toBe(0);
        key('Space',false);var tail=input.endRecording();header.frames=frames.concat(tail.frames);expect(header.frames.length).toBe(2);
        var bad=JSON.parse(JSON.stringify(header));bad.frames[1].events.push({sample:{kind:'key',code:'UnknownKey',down:true}});
        var before=JSON.stringify(input.exportOverrides());expect(function(){input.beginReplay(bad);}).toThrow();expect(input.getReplayStatus().playing).toBe(false);expect(JSON.stringify(input.exportOverrides())).toBe(before);
        input.beginReplay(header);expect(input.advance().pressed('jump')).toBe(true);expect(input.advance().released('jump')).toBe(true);input.cancelReplay();
    });

});
