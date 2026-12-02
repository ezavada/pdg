// Native V8 bridge regression. Send two OS close messages to this window.
// PDG_QUIT_TEST_MARKER names a temporary progress file for the external driver.
const pdg=require('pdg'),fs=require('fs'),assert=require('assert');
if(pdg.snd)pdg.snd.setMute(true);
assert.strictEqual(pdg.eventType_QuitRequest,29);
const marker=process.env.PDG_QUIT_TEST_MARKER;
assert(marker,'PDG_QUIT_TEST_MARKER is required');
let requests=0,shutdowns=0,accepting=false;
pdg.evt.addHandler(new pdg.IEventHandler(event=>{
 assert.strictEqual(event.eventType,29);assert(event.emitter);assert.deepStrictEqual(Object.keys(event).sort(),['emitter','eventType']);
 requests++;fs.writeFileSync(marker,JSON.stringify({requests,shutdowns}));return true;
}),pdg.eventType_QuitRequest);
pdg.evt.addHandler(new pdg.IEventHandler(()=>{shutdowns++;assert.strictEqual(requests,2);assert.strictEqual(shutdowns,1);console.log('PASS native JavaScript close requests defer, repeat and explicitly accept once');return true;}),pdg.eventType_Shutdown);
pdg.gfx.createWindowPort(new pdg.Rect(200,120),'PDG Quit Bridge Test');
pdg.tm.startTimer(12345,100,pdg.timer_Repeating);
pdg.evt.addHandler(new pdg.IEventHandler(event=>{if(event.id!==12345)return false;if(requests===2 && !accepting){accepting=true;assert.strictEqual(shutdowns,0);setImmediate(()=>pdg.quit());}return true;}),pdg.eventType_Timer);
fs.writeFileSync(marker,JSON.stringify({requests,shutdowns}));pdg.run();
