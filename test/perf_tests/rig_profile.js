// From test/: PDG_RIG_PROFILE=/absolute/frames.ndjson ../pdg \
// perf_tests/rig_profile.js --wait --scenario=arm --trace=/absolute/control.ndjson
// Uses the actual interactive demo; one scenario per fresh process.
'use strict';
const fs=require('fs');
const option=name=>{const arg=process.argv.find(value=>value.startsWith('--'+name+'='));return arg && arg.slice(name.length+3);};
const scenario=option('scenario')||'arm';
if(!['animation','arm','soft','hard','ragdoll'].includes(scenario))throw Error('Unknown profiling scenario');
const trace=option('trace');if(!trace)throw Error('Supply --trace=/absolute/control.ndjson');
const fd=fs.openSync(trace,'w');
require('../ui_tests/rig_test');
const pdg=require('pdg'),demo=global.pdgRigPhysicsDemo,sprite=demo.getSprite();
const bodies=sprite.getPartNames().map(name=>sprite.findPart(name).physics).filter(body=>body.isPresent());
const joints=sprite.getPartNames().map(name=>sprite.findPart(name).getJoint()).filter(joint=>joint && joint.isActive());
let started=Date.now(),triggered=false,released=false,recoverRequested=false,settled=0,lastFrame=-1,done=false;
demo.selectClip('wave_hello');if(scenario!=='animation')demo.seek(2.6);
demo.setGroundAngle(0);
const record=value=>fs.writeSync(fd,JSON.stringify({...value,epoch_ms:Date.now(),scenario})+'\n');
record({kind:'start',pid:process.pid,configuration:pdg._buildConfiguration||null});
function finish(error) {
    if(done)return;done=true;
    record({kind:'finish',error:error && error.stack||null,ragdoll:demo.getRagdoll(),hand:demo.getHand(),push:demo.getPush()});
    fs.closeSync(fd);if(error){console.error(error.stack);process.exitCode=1;}
    demo.finish();
}
pdg.on(pdg.eventType_PortDraw,event=> {
    if(done || demo.stats.frames===lastFrame)return false;
    lastFrame=demo.stats.frames;
    try {
        const elapsed=(Date.now()-started)/1000,hand=demo.getHand(),rig=demo.getRagdoll(),push=demo.getPush();
        if(elapsed>40)throw Error('Scenario timed out: '+JSON.stringify({hand,rig,push}));
        if(!triggered && elapsed>=2) {
            triggered=true;record({kind:'trigger'});
            if(scenario==='arm') {
                const control=demo.getHandControl(),p=control.getPoint();
                if(!control.beginDrag(p))throw Error('Could not begin arm pull');
                control.moveDrag({x:p.x+90,y:p.y+80});
            } else if(scenario==='soft' || scenario==='hard')demo.pushShoulder(scenario);
            else if(scenario==='ragdoll')demo.dropRig();
        }
        if(scenario==='arm' && triggered && !released && elapsed>=3.5) {
            demo.getHandControl().endDrag();released=true;record({kind:'release'});
        }
        if(scenario==='ragdoll' && triggered && !recoverRequested && elapsed>=6) {
            demo.recoverRig();recoverRequested=true;record({kind:'recover'});
        }
        let phase=!triggered?'warmup':scenario==='arm'?hand.mode:
            scenario==='animation'?'animation':rig.mode==='ragdoll'?(push.phase?'pushing':'free-fall'):rig.phase||rig.mode;
        const complete=scenario==='animation'?elapsed>=6:scenario==='arm'?released && hand.mode==='animation':
            scenario==='ragdoll'?recoverRequested && rig.mode==='standing':push.completed>=1;
        if(complete && !settled)settled=Date.now();
        if(settled)phase='settled';
        let linear=0,angular=0,positionError=0;
        for(const body of bodies){const s=body.getState();linear=Math.max(linear,Math.hypot(s.velocityX,s.velocityY));angular=Math.max(angular,Math.abs(s.angularVelocity));}
        for(const joint of joints)positionError=Math.max(positionError,joint.getDiagnostics().positionError||0);
        record({kind:'frame',frame:event.frameNum,demoFrame:lastFrame,phase,maxLinearSpeed:linear,maxAngularSpeed:angular,maxJointPositionError:positionError});
        if(settled && Date.now()-settled>=2000)finish();
    } catch(error){finish(error);}
    return false;
});
