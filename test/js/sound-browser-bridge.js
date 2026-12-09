// Device-free checks for browser startup, ownership and fixed-rate scheduling.
'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),vm=require('node:vm');
let factoryCalls=0,decodeCalls=0,released=0,holdFactory=null;
let probeFrames=14400;
const nodes=[],media=[];
class Audio {
    constructor(){this.duration=600;this.currentTime=0;this.preservesPitch=false;this._rate=1;media.push(this);}
    get playbackRate(){return this._rate;}
    set playbackRate(rate){if(rate<.25 || rate>4)throw Error('unsupported browser media rate');this._rate=rate;}
    load(){Promise.resolve().then(()=>this.onloadedmetadata?.());}
    async play(){} pause(){} removeAttribute(){}
}
class Node {
    constructor(){this.gain={setTargetAtTime(){}};this.port={close:()=>{this.closed=true;}};}
    connect(){} disconnect(){this.disconnected=true;}
    async pdgFreeze(value){this.frozen=value;}
    async pdgReset(){} async latency(){return .02;}
    async addBuffers(){} async start(options){this.options=options;}
    async stop(end){this.end=end;} async schedule(options){this.pitch=options;}
}
const context={currentTime:0,baseLatency:.01,outputLatency:0,audioWorklet:{},destination:{},
    async resume(){},createMediaElementSource:()=>new Node(),createGain:()=>new Node(),createChannelSplitter:()=>new Node(),createChannelMerger:()=>new Node(),
    async decodeAudioData(){++decodeCalls;return {length:14400,numberOfChannels:1,sampleRate:48000,duration:.3,getChannelData:()=>new Float32Array(14400)};}};
const Module={async pdgSignalsmithStretch(){++factoryCalls;if(holdFactory)await holdFactory;const node=new Node();nodes.push(node);return node;}};
Module.pdgProbeSound=()=>({channels:1,frames:probeFrames,rate:48000});
const fetch=async()=>({ok:true,headers:{get:()=> '4'},body:{async cancel(){},getReader(){let done=false;return {async read(){if(done)return {done:true};done=true;return {done:false,value:new Uint8Array([1,2,3,4])};},async cancel(){},releaseLock(){}};}}});
vm.runInNewContext(fs.readFileSync('src/bindings/emscripten/pdg_audio.js','utf8'),{Module,fetch,Audio,AudioContext:function(){return context;},URL:{createObjectURL:()=>'',revokeObjectURL:()=>{++released;}},Blob:class{},Uint8Array,Float32Array,Math,Map,Promise,Error});
const bridge=Module.pdgAudio;
const flush=async()=>{for(let n=0;n<50;++n)await Promise.resolve();};
(async()=>{
    const resource=bridge.resource(new Uint8Array([1]),'audio/wav',1,14400,48000);await flush();
    assert.equal(decodeCalls,1);
    let releaseFactory;holdFactory=new Promise(resolve=>{releaseFactory=resolve;});
    const voice=bridge.create(resource);bridge.start(voice,0,.1,false);await flush();bridge.start(voice,.05,.1,false);bridge.pause(voice,true);
    releaseFactory();holdFactory=null;await flush();
    assert.equal(factoryCalls,1,'restart shares pending preparation');assert.equal(bridge.state(voice),3);assert.equal(nodes[0].frozen,true);
    bridge.pause(voice,false);await flush();assert.equal(bridge.state(voice),2);assert.equal(nodes[0].options.rate,1);
    bridge.pitch(voice,1);assert.equal(nodes[0].pitch.semitones,12);assert.equal(nodes[0].options.rate,1);
    context.currentTime=1;assert.equal(bridge.state(voice),2);context.currentTime=1.1;assert.equal(bridge.state(voice),5,'completion includes device drain');
    bridge.destroy(voice);assert.equal(nodes[0].closed,true);
    context.currentTime=2;
    const fast=bridge.create(resource);bridge.playbackRate(fast,2);bridge.start(fast,0,-1,false);await flush();
    const fastNode=nodes[nodes.length-1];assert.equal(fastNode.options.rate,2,'worklet receives playback rate independently of pitch');
    assert(Math.abs(fastNode.end-2.17)<1e-9,'fast completion is based on remaining source seconds divided by speed');
    context.currentTime=2.07;assert(Math.abs(bridge.cursor(fast)-.1)<1e-9,'cursor stays in original source seconds at double speed');
    bridge.playbackRate(fast,.5);assert.equal(fastNode.pitch.rate,.5);assert(Math.abs(fastNode.pitch.input-.1)<1e-9);
    context.currentTime=2.17;assert(Math.abs(bridge.cursor(fast)-.15)<1e-9,'live rate edit rebases only the future cursor segment');
    bridge.pause(fast,true);const frozen=bridge.cursor(fast);context.currentTime=3;assert.equal(bridge.cursor(fast),frozen);
    bridge.playbackRate(fast,1.5);assert.equal(bridge.cursor(fast),frozen,'paused speed edits retain media position');
    bridge.pause(fast,false);await flush();assert.equal(fastNode.options.rate,1.5);assert.equal(fastNode.options.input,frozen);
    context.currentTime=3.13;assert.equal(bridge.state(fast),2);context.currentTime=3.15;assert.equal(bridge.state(fast),5,'rate completion still waits for device drain');
    bridge.start(fast,.05,.1,true);await flush();context.currentTime=3.36;
    assert(bridge.cursor(fast)>=.05 && bridge.cursor(fast)<.15);assert(bridge.loops(fast)>=2,'rate-scaled loops retain original-media interval');
    assert.throws(()=>bridge.playbackRate(fast,0));assert.throws(()=>bridge.playbackRate(fast,NaN));bridge.destroy(fast);

    holdFactory=new Promise(resolve=>{releaseFactory=resolve;});const destroyed=bridge.create(resource);bridge.start(destroyed,0,-1,false);await flush();bridge.destroy(destroyed);
    releaseFactory();await flush();holdFactory=null;assert.equal(nodes[nodes.length-1].closed,true,'late preparation releases a destroyed voice');
    bridge.resource(new Uint8Array([1]),'audio/unknown',0,0,0);await flush();assert.equal(decodeCalls,1,'unknown decoded size must stream');
    bridge.releaseResource(resource);assert.equal(released,1);
    const compressed=bridge.resourceURL('mono.mp3');await flush();
    assert.equal(bridge.channels(compressed),1,'compressed URL metadata validates mono world placement');
    assert.equal(decodeCalls,2,'small compressed URL preloads decoded PCM');
    probeFrames=48000*600;
    const streamed=bridge.resourceURL('long-mono.flac');await flush();
    assert.equal(bridge.channels(streamed),1,'long compressed URL retains channel metadata');
    assert.equal(decodeCalls,2,'large decoded resource remains streamed');
    const streamingVoice=bridge.create(streamed);bridge.playbackRate(streamingVoice,2);bridge.start(streamingVoice,0,-1,false);await flush();
    assert.equal(media[0].playbackRate,2);assert.equal(media[0].preservesPitch,true);
    assert.equal(nodes[nodes.length-1].options.rate,1,'streaming speed is handled by media element while worklet shifts pitch only');
    media[0].currentTime=.2;assert.equal(bridge.cursor(streamingVoice),.2);bridge.playbackRate(streamingVoice,.5);
    assert.equal(media[0].playbackRate,.5);assert.throws(()=>bridge.playbackRate(streamingVoice,1/16));
    assert.equal(media[0].playbackRate,.5,'unsupported streamed rate retains valid media playback state');
    bridge.pause(streamingVoice,true);bridge.pause(streamingVoice,false);await flush();assert.equal(bridge.state(streamingVoice),2);assert.equal(media[0].playbackRate,.5);bridge.destroy(streamingVoice);
    console.log('browser audio bridge checks passed');
})().catch(error=>{console.error(error);process.exitCode=1;});
