'use strict';
const assert = require('node:assert/strict');

module.exports = async function({evaluate,pageCall,delay}) {
    async function wait(expression, label) {
        const deadline=Date.now()+60000;
        while(Date.now()<deadline) {
            const error=await evaluate('window.pdgLifecycle?.error');
            if(error)throw Error(error);
            if(await evaluate(expression))return;
            await delay(50);
        }
        throw Error('Audio lifecycle timed out: '+label);
    }
    const run=async expression=>{
        const result=await pageCall('Runtime.evaluate',{expression,awaitPromise:true,returnByValue:true});
        if(result.exceptionDetails)throw Error(result.exceptionDetails.exception?.description || result.exceptionDetails.text);
        return result.result.value;
    };
    async function click() {
        const point=await evaluate(`(()=>{const r=document.getElementById('activate').getBoundingClientRect();return {x:r.x+r.width/2,y:r.y+r.height/2};})()`);
        await pageCall('Input.dispatchMouseEvent',{type:'mousePressed',button:'left',clickCount:1,...point});
        await pageCall('Input.dispatchMouseEvent',{type:'mouseReleased',button:'left',clickCount:1,...point});
        await wait("pdg.snd.getDeviceState()==='running'",'trusted gesture activation');
    }
    await wait("window.pdgLifecycle?.ready && window.pdgAudioContext",'audio context creation');
    assert.equal(await evaluate('pdg.snd.getDeviceState()'),'suspended','Fresh profile must enforce the gesture requirement');
    await click();
    await wait("pdgLifecycle.sound.getPlaybackState()===pdg.soundState_Playing",'looped voice playback');
    await run('pdgAudioContext.suspend()');
    assert.equal(await evaluate('pdg.snd.getDeviceState()'),'suspended');
    const frozen=await evaluate('pdgAudioContext.currentTime');
    await delay(200);
    assert.equal(await evaluate('pdgAudioContext.currentTime'),frozen,'Suspended device clock must stop');
    await click();
    await delay(200);
    assert(await evaluate('pdgAudioContext.currentTime')>frozen,'Resumed device clock must advance');
    assert.equal(await evaluate('pdgLifecycle.sound.getPlaybackState()'),await evaluate('pdg.soundState_Playing'));
    assert.equal(await evaluate('pdgLifecycle.trustedClicks'),2);
    await run('pdgLifecycle.sound.stop();pdgLifecycle.sound.delete();URL.revokeObjectURL(pdgLifecycle.url);pdgAudioContext.close()');
    return {status:'passed',checks:['autoplay blocked before gesture','trusted gesture activates PDG audio',
        'looped voice plays','suspended device clock stops','trusted gesture resumes device and voice','clean shutdown']};
};
