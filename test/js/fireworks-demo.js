// test/demo fireworks --wait; world audio stays at the launch site as the camera pans.
(function () {
    'use strict';
    global._pdgNoAutoExit=true;
    const interactive=!!pdg.visualTestSession || process.argv.includes('--wait');
    const port=pdg.gfx.getMainPort() || pdg.gfx.createWindowPort(new pdg.Rect(1100,760).center(pdg.gfx.getScreenBounds()),'Overhead: spatial fireworks');
    const area=port.getDrawingArea(),w=area.width(),h=area.height();
    const scene=new pdg.Scene(),hud=new pdg.Scene();
    const layer=scene.createSpriteLayer(),overlay=hud.createSpriteLayer();
    layer.setSpritePort(port);overlay.setSpritePort(port);
    layer.setMaxParticles(2400);layer.setUseChipmunkPhysics(false);
    scene.setFixedStep(1/60);scene.getCamera().setViewport(area).setLocation(w/2,380);
    hud.getCamera().setViewport(area).setLocation(w/2,h/2);port.setCameraDrawingEnabled(false);
    const listener=new pdg.Point(w/2,680);
    scene.setAudioListener(listener).setAudioScale(4).setAudioDistances(2,600,95).setAudioDoppler(1,343,2,.02);
    const effects=pdg.snd.createGroup('Fireworks');
    const audioBase=typeof __dirname==='string'?__dirname.replace(/[\\/]js$/, '')+'/data/sound-tests/':'test/data/sound-tests/';
    const launchSound=new pdg.Sound(audioBase+'firework-launch.wav');
    const burstSound=new pdg.Sound(audioBase+'firework-burst.wav').setPausePolicy(pdg.soundPause_ContinuePlayback);
    const audioDefinition=pdg.createDrawing();
    audioDefinition.addSoundEmitter({name:'listener-probe',resource:audioBase+'firework-burst.wav',volume:0});
    const audioInstance=audioDefinition.createSoundInstance(scene).setLocation(listener);
    const colors=['#ffc36b','#80ddff','#ff86b8','#aa9aff','#8affc0'];
    let seed=8137,count=0,automatic=true,pair=false,muted=false,done=false,heardPlayback=false;
    const emitters=[];
    function random(){seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed/4294967296;}
    function fill(color){return new pdg.Attributes().fillColor(color).lineStyle(pdg.lineStyle_None);}
    function disc(color){const drawing=pdg.createDrawing();drawing.addEllipse(new pdg.Point(0,0),3,3,fill(color));return drawing;}
    const arts=colors.map(disc),white=disc('#fff3c7');
    const sky=pdg.createDrawing();
    sky.addRect(new pdg.Rect(-1000,-2200,w+1000,1500),fill('#070c20'));
    for(let n=0;n<200;++n){const x=random()*w,y=-1800+random()*2450;sky.addEllipse(new pdg.Point(x,y),.4+random(),.4+random(),fill(n%4?'#465274':'#b7c6dd'));}
    sky.addEllipse(new pdg.Point(w*.84,-580),42,42,fill('#c6d2ec'));
    sky.addEllipse(new pdg.Point(w*.84+15,-590),40,40,fill('#070c20'));
    sky.addRect(new pdg.Rect(-1000,704,w+1000,1500),fill('#10182b'));
    for(let n=0;n<35;++n){const x=n*w/35,top=650+random()*50;sky.addRect(new pdg.Rect(x,top,x+30,710),fill('#17213a'));}
    const background=layer.createSprite();background.createPart('night').setDrawing(sky);
    const listenerArt=pdg.createDrawing();listenerArt.addEllipse(new pdg.Point(0,0),12,12,new pdg.Attributes().fillColor('#0c1730').lineColor('#80ddff').lineThickness(2));
    const listenerSprite=layer.createSprite();listenerSprite.createPart('listener').setDrawing(listenerArt);listenerSprite.setLocation(listener);
    function particle(art,x,y,size,lifetime){const p=new pdg.Particle().setDrawing(art).setLocation(x,y).setSize(size,size).setLifetime(lifetime);layer.addParticle(p);return p;}
    function sound(source,owner,tail){const e=new pdg.SoundEmitter(source).setGroup(effects).attachToParticle(owner,new pdg.Point(0,0),tail)
        .setSpatialMode(pdg.soundSpatial_World).setAutomaticSpatialEffects(automatic,automatic,automatic);
        e.onFailedToPlay(()=>{throw Error('Fireworks audio failed: '+e.getPlaybackError());});
        e.onDonePlaying(()=>true);emitters.push(e);return e;}
    function burst(x,y,color){
        const flash=particle(white,x,y,8,2.6).grow(14,.13).fadeTo(0,.32);
        sound(burstSound,flash,true).start();
        const ring=count%3===0;
        for(let n=0;n<145 && layer.getParticleCount()<2200;++n){
            const angle=n*2*Math.PI/145+(ring?0:random()*.08),radius=(ring?255:70+random()*230);
            const life=1.4+random()*1.5,p=particle(arts[color],x,y,2+random()*3,life);
            p.setTrail({lifetime:.24,width:2.4,endWidth:0,color:colors[color],minDistance:3,maxPoints:18});
            p.moveTo(x+Math.cos(angle)*radius,y+Math.sin(angle)*radius,life*.62,pdg.easeOutQuad)
                .andThen().moveTo(x+Math.cos(angle)*radius*1.15,y+Math.sin(angle)*radius+100,life*.38,pdg.easeInQuad);
            p.fadeTo(0,life,pdg.easeInQuad);
        }
        for(let n=0;n<16;++n){const p=particle(arts[color],x,y,4,1.8);p.setOpacity(.18).grow(18,1.8).fadeTo(0,1.8);p.moveTo(x+(random()-.5)*130,y-20-random()*70,1.8);}
    }
    function launch(){
        if(done || emitters.filter(e=>e.isPlaying() || e.isPaused()).length>20)return;
        const x=w/2+(random()-.5)*530,targetX=w/2+(random()-.5)*370,targetY=-160-random()*360,color=count++%colors.length;
        const rocket=particle(white,x,690,5,2.45).setTrail({lifetime:.65,width:5,endWidth:0,color:colors[color],minDistance:3,maxPoints:56});
        rocket.moveTo(targetX,targetY,2.2,pdg.linearTween);
        sound(launchSound,rocket,false).setVolume(.65).fadeIn(.045).wait(1.95).fadeOut(.17);
        scene.onTimeout(()=>{if(rocket.isAlive()){const point=rocket.getLocation();burst(point.x,point.y,color);rocket.expire();}},2200);
    }
    function restart(){
        scene.resume();scene.cancelAllTimers();layer.removeAllParticles();emitters.forEach(e=>e.stop());emitters.length=0;count=0;
        scene.getCamera().cancelSchedule().setLocation(w/2,380).moveTo(w/2,-280,5.5,pdg.easeInOutQuad);
        launch();scene.onInterval(launch,1150);
    }
    layer.onErasePort(()=>{port.drawRect(area,fill('#070c20'));return true;});
    overlay.onPostDrawLayer(()=>{
        port.drawRect(new pdg.Rect(18,18,620,116),new pdg.Attributes().fillColor(new pdg.Color(.025,.04,.085,.9)));
        port.drawText('OVERHEAD / spatial fireworks',new pdg.Point(34,47),new pdg.Attributes().fillColor('#ecf1ff').textSize(24));
        port.drawText('P pause  R replay  S spatial  L listener pair  M mute  Esc quit',new pdg.Point(34,76),new pdg.Attributes().fillColor('#a5bedf').textSize(15));
        port.drawText((scene.isPaused()?'Paused':'Running')+' • '+(automatic?'distance / stereo / Doppler':'authored controls')+' • '+(pair?'paired ears':'single listener')+' • voices '+pdg.snd.getLiveVoiceCount(),new pdg.Point(34,100),new pdg.Attributes().fillColor('#80ddff').textSize(14));
        return false;
    });
    function close(){if(!interactive && !heardPlayback)throw Error("Fireworks audio never entered playing state; device="+pdg.snd.getDeviceState()+"; voices="+emitters.map(e=>e.getPlaybackState()+":"+e.getPlaybackError()).join(","));if(!audioInstance.getDrawingSoundEmitter('listener-probe'))throw Error('explicit Drawing audio instance did not activate');if(done)return;done=true;scene.dispose();hud.dispose();pdg.snd.removeGroup(effects);pdg.quit();}
    // Let native/browser harnesses count rendered frames in this Scene-driven demo.
    pdg.on(pdg.eventType_PortDraw,()=>false);
    pdg.on(pdg.eventType_KeyPress,event=>{
        const key=event.unicode;
        if(key===112 || key===80){if(scene.isPaused())scene.resume();else scene.pause();}
        if(key===114 || key===82)restart();
        if(key===115 || key===83){automatic=!automatic;emitters.forEach(e=>e.setAutomaticSpatialEffects(automatic,automatic,automatic));}
        if(key===108 || key===76){pair=!pair;if(pair)scene.setAudioStereoListeners(new pdg.Point(listener.x-8,listener.y),new pdg.Point(listener.x+8,listener.y));else scene.setAudioListener(listener);}
        if(key===109 || key===77){muted=!muted;effects.setMute(muted);}
        if(key===pdg.key_Escape)close();return false;
    });
    hud.onInterval(()=>{if(emitters.some(e=>e.getPlaybackState()===pdg.soundState_Playing))heardPlayback=true;for(let n=emitters.length-1;n>=0;--n)if(!emitters[n].isAttached() && !emitters[n].isPlaying() && !emitters[n].isPaused())emitters.splice(n,1);},500);
    if(typeof document!=="undefined")document.addEventListener("pointerdown",()=>pdg.snd.resumeAudioDevice());
    restart();if(!interactive)hud.onTimeout(close,9000);
    pdg.run();
})();
