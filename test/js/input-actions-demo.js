// Run: test/demo input-actions. Controls persist in the game's own storage.
(function(pdg) {
    'use strict';
    if(typeof global!=='undefined')global._pdgNoAutoExit=true;
    var smoke=typeof process!=='undefined' && (process.argv.indexOf('--smoke')>=0 ||
        (process.argv.indexOf('--ui-test')>=0 && process.argv.indexOf('--wait')<0));
    var smokeSaved=null,smokeStep=0;
    var moveBounds={left:20,top:320,right:180,bottom:460},jumpBounds={left:460,top:320,right:620,bottom:460};
    var input=pdg.getInputManager(), game=input.createContext('input-demo'), menu=input.createContext('input-demo-menu');
    game.defineAction('move',{type:'vector2',mode:'direction'});
    game.bind('move',{id:'keyboard',source:'keyVector',left:'KeyA',right:'KeyD',up:'KeyW',down:'KeyS',normalize:true});
    game.bind('move',{id:'touch',source:'touchStick',radius:45,bounds:moveBounds});
    game.defineAction('jump',{type:'button'});
    game.bind('jump',{id:'keyboard',source:'key',code:'Space'});
    game.bind('jump',{id:'touch',source:'touchButton',bounds:jumpBounds});
    game.defineAction('pause',{type:'button'});game.bind('pause',{id:'keyboard',source:'key',code:'Escape'});
    menu.defineAction('resume',{type:'button'});menu.bind('resume',{id:'keyboard',source:'key',code:'Escape'});
    menu.defineAction('rebind',{type:'button'});menu.bind('rebind',{id:'keyboard',source:'key',code:'KeyR'});
    menu.defineAction('reset',{type:'button'});menu.bind('reset',{id:'keyboard',source:'key',code:'Backspace'});
    function load() {
        if(smoke)return smokeSaved;
        if(typeof localStorage!=='undefined')return localStorage.getItem('pdg.input-demo');
        var fs=require('fs');return fs.existsSync(settingsPath)?fs.readFileSync(settingsPath,'utf8'):null;
    }
    function save() {
        var text=JSON.stringify(input.exportOverrides());
        if(smoke){smokeSaved=text;return;}
        if(typeof localStorage!=='undefined')localStorage.setItem('pdg.input-demo',text);
        else require('fs').writeFileSync(settingsPath,text);
    }
    var settingsPath=typeof process!=='undefined' && process.env.PDG_INPUT_DEMO_SETTINGS || 'input-demo-controls.json';
    var saved=load();if(saved)input.importOverrides(saved);
    var port=pdg.gfx.createWindowPort(new pdg.Rect(640,480).center(pdg.gfx.getScreenBounds()),'PDG input actions');pdg.gfx.setTargetFPS(60);
    var paused=false,capturing=false,label='Space',notice='',x=320,y=240,jump=0,frames=0,jumps=0;
    if(saved){var settings=JSON.parse(saved);settings.overrides.forEach(function(entry){if(entry.context==='input-demo' && entry.action==='jump' && entry.slot==='keyboard')label=entry.binding?input.bindingLabel(entry.binding):'(unbound)';});}
    function update() {
        if(smoke)advanceSmoke();
        var controls=input.advance();
        if(capturing){var result=input.captureResult();
            if(result.status==='candidate'){
                var conflicts=input.conflicts(result.binding).filter(function(c){return c.context==='input-demo' && !(c.action==='jump' && c.slot==='keyboard');});
                if(conflicts.length)notice='Conflict: '+conflicts[0].action+'. Press R to try again.';
                else {game.overrideBinding('jump','keyboard',result.binding);label=input.bindingLabel(result.binding);save();notice='Saved jump: '+label;}
                capturing=false;
            }else if(result.status==='timeout' || result.status==='cancelled'){notice='Capture '+result.status;capturing=false;}
            return;
        }
        if(paused){
            if(controls.pressed('resume')){input.popContext(menu);paused=false;}
            else if(controls.pressed('rebind')){input.beginCapture({devices:['keyboard','mouse'],timeoutSeconds:10});capturing=true;notice='Press a new jump key or mouse button (10 seconds).';}
            else if(controls.pressed('reset')){game.resetOverrides('jump');save();label='Space';notice='Defaults restored.';}
        }else if(controls.pressed('pause')){input.pushContext(menu,{modal:true});paused=true;}
        else {
            var move=controls.vector('move');x=Math.max(20,Math.min(620,x+move.x*3));y=Math.max(100,Math.min(300,y+move.y*3));
            if(controls.pressed('jump')){jump=1;jumps++;}else jump=Math.max(0,jump-.045);
        }
    }
    input.pushContext(game);
    var timer=pdg.getTimerManager().onInterval(update,16);
    var fill=function(color){return new pdg.Attributes().fillColor(color);};
    function text(message,x,y){port.drawText(message,new pdg.Point(x,y),fill('white').textSize(16));}
    pdg.on(pdg.eventType_PortDraw,function(event){
        if(event.port!==port)return false;
        frames++;
        port.drawRect(port.getDrawingArea(),fill('#172638'));
        text('WASD move | jump: '+label+' | Escape pause',20,30);
        text(paused?'PAUSED | R rebind jump | Backspace reset | Escape resume':'Touch: drag left pad to move; right pad to jump',20,58);
        if(notice)text(notice,20,82);
        port.drawRect(new pdg.Rect(moveBounds.left,moveBounds.top,moveBounds.right,moveBounds.bottom),fill('#35506b'));
        port.drawRect(new pdg.Rect(jumpBounds.left,jumpBounds.top,jumpBounds.right,jumpBounds.bottom),fill('#35506b'));
        text('MOVE',moveBounds.left+45,moveBounds.top+75);text('JUMP',jumpBounds.left+45,jumpBounds.top+75);
        port.drawRect(new pdg.Rect(x-12,y-12-jump*45,x+12,y+12-jump*45),fill('#ffda79'));
        if(pdg.visualTestSession)pdg.visualTestSession.draw(port);
        return true;
    });
    // Keep bounds explicitly in the current port coordinate space when resized.
    pdg.on(pdg.eventType_PortResized,function(event){if(event.port!==port)return false;var area=port.getDrawingArea();
        moveBounds={left:20,top:area.bottom-160,right:180,bottom:area.bottom-20};game.updateBounds('move','touch',moveBounds);
        jumpBounds={left:area.right-180,top:area.bottom-160,right:area.right-20,bottom:area.bottom-20};game.updateBounds('jump','touch',jumpBounds);return false;});
    // Drive acceptance inputs by update count so slow rendering cannot merge
    // a key-down and key-up before the input clock sees the held key. Smoke
    // persistence stays in memory and never edits the player's saved controls.
    function advanceSmoke() {
        function tap(code){input.feed({kind:'key',code:code,down:true}).feed({kind:'key',code:code,down:false});}
        switch(++smokeStep) {
        case 1: input.feed({kind:'key',code:'KeyD',down:true});tap('Space');break;
        case 10: input.feed({kind:'key',code:'KeyD',down:false});break;
        case 20: tap('Escape');break;
        case 30: tap('KeyR');break;
        case 40: tap('KeyJ');break;
        case 50: tap('Escape');break;
        case 60: tap('KeyJ');break;
        case 70: game.resetOverrides('jump');input.importOverrides(load());break;
        case 80: tap('KeyJ');break;
        case 100:
            if(!frames || x<=320 || jumps<3 || paused || capturing || label!=='J') {
                console.error('Input demo smoke failed: '+JSON.stringify({frames:frames,x:x,jumps:jumps,paused:paused,capturing:capturing,label:label}));process.exit(1);
            }
            console.log('Input demo smoke passed: move, jump, pause, capture, save and restore ('+frames+' frames).');
            input.popContext(game);pdg.quit();break;
        }
    }
    pdg.run();
})(typeof pdg==='undefined'?require('pdg'):pdg);
