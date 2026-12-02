// ./test/ui twist-drawing --wait
// A stylized forearm/hand made of retained PDG polygons and lines.
const port=pdg.gfx.createWindowPort(new pdg.Rect(900,650),'PDG - Twist-driven drawings');
const layer=pdg.createSpriteLayer(port);layer.setUseChipmunkPhysics(false);
const sprite=layer.createSpriteFromSpriterFile(process.cwd()+'/data/spriter-regression/arm.scml');
sprite.enableAnimationPose('reference');sprite.pauseAnimation();
sprite.setLocation(new pdg.Point(300,330));sprite.setScale(8,8);
const forearm=sprite.getBone('forearm'),hand=sprite.getBone('hand');
// Lay out the small regression fixture to match this example's drawing lengths.
sprite.getBone('shoulder').moveTo(0,0);forearm.moveTo(0,0);hand.moveTo(24,0);
// The fixture's images are texture probes; replace their slots for this drawing demo.
['shoulder_art','forearm_art','hand_art'].forEach(slot=>sprite.addAnimationDrawable(()=>null,
    {bone:'shoulder',placement:pdg.animationDraw_ReplaceSlot,slot}));
forearm.setTwistChain(1,4).setTwistLimits(-Math.PI,Math.PI);
hand.setTwistChain(0,4).setTwistLimits(0,0);
const artwork=pdg.createTwistArmDrawing(sprite,{forearm:'forearm',hand:'hand',forearmLength:24,handLength:10});
const interactive=!!pdg.visualTestSession || process.argv.indexOf('--wait')>=0;
let started=pdg.tm.getMilliseconds(),step=0,finished=false;
function finish(){if(finished)return;finished=true;setTimeout(()=>{artwork.dispose();pdg.cleanupLayer(layer);pdg.gfx.closeGraphicsPort(port);pdg.quit();},0);}
pdg.on(pdg.eventType_PortDraw,()=>false);
layer.onErasePort(()=>{port.drawRect(port.getDrawingArea(),new pdg.Attributes().fillColor('#f5eee7'));return true;});
layer.onPostDrawLayer(()=> {
    if(finished)return true;
    const elapsed=(pdg.tm.getMilliseconds()-started)/1000;
    if(!interactive && elapsed>7){finish();return true;}
    if(!interactive){const next=Math.floor(elapsed);if(next!==step){step=next;hand.twistTo([0,Math.PI/2,Math.PI,-Math.PI/2][step%4],.4,pdg.linearTween);}}
    port.drawText('Twist-driven polygons and surface details',new pdg.Point(20,32),new pdg.Attributes().textSize(22).fillColor('#352d29'));
    port.drawText('Local forearm twist: '+(forearm.getTwist()*180/Math.PI).toFixed(1)+' degrees',new pdg.Point(20,60),new pdg.Attributes().textSize(16).fillColor('#352d29'));
    port.drawText('0: rest   1: edge   2: back   3: other edge   Esc: quit',new pdg.Point(20,610),new pdg.Attributes().textSize(16).fillColor('#352d29'));
    if(artwork.forearm.getDrawingUpdateError()||artwork.hand.getDrawingUpdateError())throw new Error('Twist artwork update failed');
    return true;
});
layer.onDrawPortComplete(()=>{
    if(pdg.visualTestSession)pdg.visualTestSession.draw(port);
    return false;
});
pdg.onKeyPress(event=>{
    const key=event.unicode;
    if(key>=48&&key<=51)hand.twistTo([0,Math.PI/2,Math.PI,-Math.PI/2][key-48],.4,pdg.linearTween);
    else if(key===pdg.key_Escape)finish();
    else return false;
    return true;
});

pdg.run();
