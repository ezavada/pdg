'use strict';
global._pdgNoAutoExit=true;
// Audible native smoke lane: a short centered resource voice and pitched right emitter.
const pdg=require('pdg'),assert=require('assert'),path=require('path');
const mono=new pdg.Sound(path.resolve(__dirname,'../data/sound-tests/tone-mono.wav'));
const stereo=new pdg.Sound(path.resolve(__dirname,'../data/sound-tests/tone-stereo.wav'));
const scene=new pdg.Scene();
scene.setAudioListener(new pdg.Point(0,0)).setAudioScale(100).setAudioDistances(1,10,2);
const emitter=new pdg.SoundEmitter(mono);
emitter.setScene(scene).setClock(pdg.soundClock_Scene).setSpatialMode(pdg.soundSpatial_World)
    .setAutomaticSpatialEffects(true,true,true).setLocation(new pdg.Point(100,0)).setPitch(1).start();
assert.throws(()=>new pdg.SoundEmitter(stereo).setScene(scene).setSpatialMode(pdg.soundSpatial_World));
assert.strictEqual(mono.play(0.3,0,0,0.05,0.12),mono);
assert.strictEqual(pdg.snd.getLiveVoiceCount(),2,'PCM: '+emitter.getPlaybackError()+'; resource: '+mono.getPlaybackError());
assert.strictEqual(emitter.getPlaybackState(),pdg.soundState_Playing);
pdg.run();
setTimeout(()=>{
    assert.strictEqual(emitter.getPlaybackState(),pdg.soundState_Stopped);
    assert.strictEqual(pdg.snd.getLiveVoiceCount(),0,'native and PCM voices complete after device drain');
    scene.dispose();console.log('Sound native/PCM playback smoke passed');pdg.quit();
},1000);
