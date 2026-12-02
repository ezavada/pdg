// Browser audio ownership and independent playback-rate / pitch routing. Included as pre-js.
// Preloaded sources share decoded PCM; longer tracks stream through MediaElement.
Module.pdgAudio = (() => {
    const resources=new Map(),voices=new Map();let next=0,context,voicePcmBytes=0;
    const voicePcmLimit=128*1024*1024;
    function ctx() {
        const Context=globalThis.AudioContext || globalThis.webkitAudioContext;
        if(!Context)throw Error('Web Audio is unavailable');
        return context || (context=new Context());
    }
    function error(voice,reason) {voice.error=String(reason && reason.message || reason);voice.state=4;voice.audio?.pause();if(voice.dsp)voice.dsp.pdgFreeze(true);}
    function resource(bytes,mime,channels,frames,rate) {
        const id=++next,encoded=new Uint8Array(bytes),entry={id,encoded,channels,frames,rate,buffer:null};
        entry.url=URL.createObjectURL(new Blob([encoded],{type:mime}));resources.set(id,entry);
        // Metadata is known for WAV/MP3/FLAC without decoding the entire track.
        // Unknown metadata streams: compressed byte size cannot bound decoded PCM.
        const estimate=frames*channels*4;
        if(estimate>0 && estimate<=64*1024*1024) {
            entry.ready=ctx().decodeAudioData(encoded.slice().buffer).then(buffer=>{
                if(buffer.length*buffer.numberOfChannels*4>64*1024*1024)throw Error('decoded sound exceeds preload limit');
                entry.buffer=buffer;entry.channels=buffer.numberOfChannels;entry.frames=buffer.length;entry.rate=buffer.sampleRate;
            }).catch(reason=>{entry.decodeError=String(reason);});
        } else entry.ready=Promise.resolve();
        return id;
    }
    async function boundedResponse(response,limit) {
        if(!response.ok)throw Error('sound request failed: HTTP '+response.status);
        const advertised=Number(response.headers.get('Content-Length') || 0);
        if(advertised>limit)throw Error('encoded sound exceeds its byte limit');
        const reader=response.body.getReader(),chunks=[];let length=0;
        try {for(;;){const next=await reader.read();if(next.done)break;length+=next.value.length;if(length>limit)throw Error('encoded sound exceeds its byte limit');chunks.push(next.value);}}
        finally {reader.releaseLock();}
        const bytes=new Uint8Array(length);let offset=0;for(const chunk of chunks){bytes.set(chunk,offset);offset+=chunk.length;}return bytes;
    }
    async function waveMetadata(url) {
        const response=await fetch(url,{headers:{Range:'bytes=0-65535'}});
        if(!response.ok)throw Error('sound request failed: HTTP '+response.status);
        const reader=response.body.getReader(),chunks=[];let length=0;
        try{while(length<65536){const next=await reader.read();if(next.done)break;const part=next.value.subarray(0,65536-length);chunks.push(part);length+=part.length;}}
        finally{await reader.cancel();reader.releaseLock();}
        const bytes=new Uint8Array(length);let offset=0;for(const part of chunks){bytes.set(part,offset);offset+=part.length;}
        if(length<12)return null;const view=new DataView(bytes.buffer);
        const tag=at=>String.fromCharCode(...bytes.subarray(at,at+4));
        if(tag(0)!=='RIFF' || tag(8)!=='WAVE')return null;
        let channels=0,rate=0,alignment=0;
        for(let at=12;at+8<=length;){const size=view.getUint32(at+4,true),kind=tag(at);
            if(kind==='fmt ' && size>=16 && at+24<=length){channels=view.getUint16(at+10,true);rate=view.getUint32(at+12,true);alignment=view.getUint16(at+20,true);}
            if(kind==='data' && channels && rate && alignment)return {channels,rate,frames:Math.floor(size/alignment)};
            at+=8+size+(size&1);
        }return null;
    }
    function resourceURL(url) {
        const id=++next,entry={id,url,channels:0,frames:0,rate:0,buffer:null};resources.set(id,entry);
        entry.ready=(async()=>{
            const metadata=await waveMetadata(url);if(metadata)Object.assign(entry,metadata);
            let bytes;
            if(!metadata && Module.pdgProbeSound){
                // Portable decoder metadata makes compressed mono resources usable
                // for world placement without unbounded decoded preloading.
                const response=await fetch(url);
                const advertised=Number(response.headers.get('Content-Length') || 0);
                if(advertised>0 && advertised<=64*1024*1024){
                    bytes=await boundedResponse(response,64*1024*1024);
                    const probed=Module.pdgProbeSound(bytes);if(probed)Object.assign(entry,probed);
                }else await response.body.cancel();
            }
            const estimate=entry.frames*entry.channels*4;
            if(estimate>0 && estimate<=64*1024*1024){
                bytes=bytes || await boundedResponse(await fetch(url),256*1024*1024);
                const buffer=await ctx().decodeAudioData(bytes.buffer);
                if(buffer.length*buffer.numberOfChannels*4>64*1024*1024)throw Error('decoded sound exceeds preload limit');
                entry.buffer=buffer;entry.channels=buffer.numberOfChannels;entry.frames=buffer.length;entry.rate=buffer.sampleRate;
            }
        })().catch(reason=>{entry.decodeError=String(reason);});return id;
    }
    function create(resourceId) {
        const r=resources.get(resourceId);if(!r)throw Error('sound resource is released');
        const id=++next,v={id,r,generation:0,state:0,error:'',volume:1,pan:0,pitch:0,rate:1,spatial:false,left:Math.SQRT1_2,right:Math.SQRT1_2,loop:false,paused:false,position:0};
        voices.set(id,v);return id;
    }
    function gains(v) {
        if(!v.leftGain)return;const now=ctx().currentTime;
        v.leftGain.gain.setTargetAtTime(v.volume*v.left,now,.005);v.rightGain.gain.setTargetAtTime(v.volume*v.right,now,.005);
    }
    async function prepareOnce(v) {
        const c=ctx();if(!c.audioWorklet || !Module.pdgSignalsmithStretch)throw Error('duration-preserving AudioWorklet pitch is unavailable');
        await v.r.ready;if(v.destroyed)return false;
        if(v.r.decodeError)throw Error(v.r.decodeError);
        if(v.spatial && v.r.channels!==1)throw Error("world sound requires a validated mono resource");
        if(!v.dsp) {
            v.dsp=await Module.pdgSignalsmithStretch(c,{numberOfInputs:1,numberOfOutputs:1,outputChannelCount:[v.r.channels || 2]});
            v.dsp.onprocessorerror=()=>{if(!v.destroyed)error(v,'sound worklet processor failed during playback');};
            if(v.destroyed){v.dsp.disconnect();v.dsp.port.close();v.dsp=null;return false;}
            await v.dsp.pdgFreeze(true);v.latency=await v.dsp.latency();
            const count=v.r.channels || 2;v.split=c.createChannelSplitter(count);v.leftGain=c.createGain();v.rightGain=c.createGain();v.merge=c.createChannelMerger(2);
            v.dsp.connect(v.split);v.split.connect(v.leftGain,0);v.split.connect(v.rightGain,count===1?0:1);
            v.leftGain.connect(v.merge,0,0);v.rightGain.connect(v.merge,0,1);v.merge.connect(c.destination);gains(v);
            if(v.r.buffer) {
                const bytes=v.r.buffer.length*count*4;
                if(voicePcmBytes+bytes>voicePcmLimit)throw Error('audio voice PCM budget exceeded');
                voicePcmBytes+=bytes;v.pcmBytes=bytes;
                const channels=Array.from({length:count},(_,i)=>new Float32Array(v.r.buffer.getChannelData(i)));
                await v.dsp.addBuffers(channels,channels.map(channel=>channel.buffer));
            } else {
                v.audio=new Audio(v.r.url);v.audio.preload='auto';
                await new Promise((resolve,reject)=>{v.audio.onloadedmetadata=resolve;v.audio.onerror=()=>reject(Error('browser compressed decoding failed'));v.audio.load();});
                v.source=c.createMediaElementSource(v.audio);v.source.connect(v.dsp);
            }
        }
        return !v.destroyed;
    }
    function prepare(v) { return v.preparing || (v.preparing=prepareOnce(v)); }
    function duration(v) {return v.r.buffer?v.r.buffer.duration:v.audio?.duration || 0;}
    function cursor(v) {
        if(v.state!==2)return v.position;
        if(v.audio){const position=v.audio.currentTime;if(v.loop && v.lastStreamPosition!==undefined && position<v.lastStreamPosition-.01)++v.completedLoops;v.lastStreamPosition=position;return position;}
        const elapsed=Math.max(0,ctx().currentTime-v.outputStart)*v.rate,length=v.end-v.from;
        if(v.loop && length>0)v.completedLoops=(v.loopBase || 0)+Math.floor((v.position-v.from+elapsed)/length);
        return v.loop && length>0?v.from+((v.position-v.from+elapsed)%length):Math.min(v.end,v.position+elapsed);
    }
    function streamRate(v,rate) {
        if(!v.audio)return;
        const previous=v.audio.playbackRate;
        try {
            const property=['preservesPitch','webkitPreservesPitch','mozPreservesPitch'].find(key=>key in v.audio);
            if(!property)throw Error('pitch-preserving streamed playback rate is unavailable');
            v.audio[property]=true;v.audio.playbackRate=rate;
            if(Math.abs(v.audio.playbackRate-rate)>1e-7)throw Error('browser rejected streamed playback rate');
        }catch(reason){v.audio.playbackRate=previous;throw reason;}
    }
    async function schedule(v,generation) {
        if(v.destroyed || generation!==v.generation)return;
        const c=ctx();v.loopBase=v.completedLoops || 0;v.outputStart=c.currentTime+(v.audio?0:v.latency);
        v.scheduledRate=v.rate;
        await v.dsp.start({active:true,input:v.position,output:v.outputStart,rate:v.audio?1:v.rate,semitones:v.pitch*12,
            loopStart:v.loop && !v.audio?v.from:0,loopEnd:v.loop && !v.audio?v.end:0});
        if(!v.loop && !v.audio){v.outputEnd=v.outputStart+Math.max(0,v.end-v.position)/v.rate;await v.dsp.stop(v.outputEnd);}
        if(v.destroyed || generation!==v.generation)return;
        await v.dsp.pdgFreeze(v.paused);
        if(v.audio){streamRate(v,v.rate);v.audio.currentTime=v.position;if(!v.paused)await v.audio.play();}
        if(v.destroyed || generation!==v.generation)return;
        v.state=v.paused?3:2;
        if(v.paused){v.audio?.pause();await v.dsp.pdgFreeze(true);}
    }
    function start(id,from,length,loop,position=from) {
        const v=voices.get(id);if(!v)return;const generation=++v.generation;
        v.completedLoops=0;v.loopBase=0;v.lastStreamPosition=undefined;v.startPending=true;v.state=1;v.error='';v.from=from;v.position=from;v.length=length;v.loop=!!loop;v.paused=false;v.drainUntil=0;
        (async()=>{
            if(!await prepare(v))return;await ctx().resume();if(generation!==v.generation || v.destroyed)return;
            v.end=length<0?duration(v):Math.min(duration(v),from+length);
            v.from=Math.min(from,duration(v));v.position=Math.max(v.from,Math.min(position,v.end));
            if(v.end<=v.from){v.state=5;return;}
            if(v.audio && v.loop && (v.from!==0 || v.end!==duration(v)))throw Error('selected streaming loops require a preloaded resource');
            if(v.audio)v.audio.loop=v.loop;
            await v.dsp.pdgReset();if(generation!==v.generation)return;
            await schedule(v,generation);if(generation===v.generation){
                v.startPending=false;
                if(v.scheduledRate!==v.rate)await schedule(v,generation);
            }
        })().catch(reason=>{if(generation===v.generation)error(v,reason);});
    }
    function pause(id,paused) {
        const v=voices.get(id);if(!v || ![1,2,3].includes(v.state))return;
        if(paused){v.position=cursor(v);v.paused=true;v.state=3;v.audio?.pause();v.dsp?.pdgFreeze(true);}
        else {v.paused=false;if(!v.startPending && v.dsp){const generation=v.generation;schedule(v,generation).catch(reason=>{if(generation===v.generation)error(v,reason);});}else v.state=1;}
    }
    function stop(id) {const v=voices.get(id);if(!v)return;++v.generation;v.audio?.pause();v.dsp?.pdgFreeze(true);v.state=0;v.paused=false;v.position=v.from || 0;}
    function destroy(id) {const v=voices.get(id);if(!v)return;v.destroyed=true;stop(id);voicePcmBytes-=v.pcmBytes || 0;v.pcmBytes=0;v.source?.disconnect();v.dsp?.disconnect();v.split?.disconnect();v.leftGain?.disconnect();v.rightGain?.disconnect();v.merge?.disconnect();v.dsp?.port.close();if(v.audio){v.audio.removeAttribute('src');v.audio.load();}voices.delete(id);}
    function state(id) {
        const v=voices.get(id);if(!v)return 4;
        if(v.state===2 && !v.loop) {
            const ended=v.audio?(v.audio.ended || v.audio.currentTime>=v.end):ctx().currentTime>=v.outputEnd;
            if(ended && !v.drainUntil){v.audio?.pause();v.drainUntil=ctx().currentTime+(v.audio?v.latency:0)+(ctx().baseLatency || 0)+(ctx().outputLatency || 0);}
            if(v.drainUntil && ctx().currentTime>=v.drainUntil){v.dsp.pdgFreeze(true);v.state=5;}
        }
        return v.state;
    }
    function looping(id,enabled) {
        const v=voices.get(id);if(!v || v.loop===enabled)return;
        v.position=cursor(v);v.loop=enabled;
        if(v.audio){if(enabled && (v.from!==0 || v.end!==duration(v))){error(v,'selected streaming loops require a preloaded resource');return;}v.audio.loop=enabled;}
        if(v.state===2 && !v.startPending){const generation=v.generation;schedule(v,generation).catch(reason=>{if(generation===v.generation)error(v,reason);});}
    }
    function playbackRate(id,rate) {
        if(!Number.isFinite(rate) || rate<1/16 || rate>16)throw Error('playback rate outside [1/16,16]');
        const v=voices.get(id);if(!v || v.rate===rate)return;
        // Rebase once at the OLD rate. All later cursor/completion calculations
        // use this segment, so a live edit never retimes already-played audio.
        streamRate(v,rate); // Reject browser-specific limits before editing timeline state.
        v.position=cursor(v);v.loopBase=v.completedLoops || 0;
        const outputTime=Math.max(ctx().currentTime,v.outputStart || 0);v.outputStart=outputTime;v.rate=rate;
        if(v.dsp && v.state===2 && !v.startPending && !v.audio) {
            v.dsp.schedule({active:true,input:v.position,output:outputTime,outputTime,rate});
            if(!v.loop){v.outputEnd=outputTime+Math.max(0,v.end-v.position)/rate;v.dsp.stop(v.outputEnd);}
            v.drainUntil=0;
        }
    }
    function pitch(id,octaves) {
        const v=voices.get(id);if(!v || v.pitch===octaves)return;v.pitch=octaves;
        if(v.dsp && v.state===2) {
            v.dsp.schedule({semitones:octaves*12,outputTime:ctx().currentTime});
            if(!v.loop && !v.audio)v.dsp.stop(v.outputEnd);
        }
    }
    return {resource,resourceURL,create,start,
        deviceState:()=>context?.state || ((globalThis.AudioContext || globalThis.webkitAudioContext)?'uninitialized':'unavailable'),
        unlock:()=>{try{return ctx().resume().catch(reason=>{for(const v of voices.values())if(v.state===1)error(v,reason);});}catch(reason){for(const v of voices.values())if(v.state===1)error(v,reason);}},
        pitchAvailable:()=>!!((globalThis.AudioContext || globalThis.webkitAudioContext) && Module.pdgSignalsmithStretch && (context?context.audioWorklet:globalThis.AudioWorkletNode)),
        latency:id=>voices.get(id)?.latency ?? -1,pause,stop,destroy,state,cursor:id=>cursor(voices.get(id)),
        loops:id=>{const v=voices.get(id);if(!v)return 0;cursor(v);return v.completedLoops || 0;},
        channels:id=>resources.get(id)?.channels || 0,error:id=>voices.get(id)?.error || '',
        releaseResource:id=>{const r=resources.get(id);if(r){URL.revokeObjectURL(r.url);resources.delete(id);}},
        looping,playbackRate,volume:(id,volume)=>{const v=voices.get(id);if(v){v.volume=volume;gains(v);}},pitch,
        pan:(id,pan)=>{const v=voices.get(id);if(v && !v.spatial){v.pan=pan;const a=(pan+1)*Math.PI/4;v.left=Math.cos(a);v.right=Math.sin(a);gains(v);}},
        spatial:(id,left,right)=>{const v=voices.get(id);if(v){v.spatial=true;v.left=left;v.right=right;gains(v);}}};
})();
