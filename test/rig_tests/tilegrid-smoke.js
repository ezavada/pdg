// Native GUI regression: callback payloads, mixed resolution coverage and alpha animation.
const pdg=require('pdg');
function check(ok,message){if(!ok)throw new Error(message);}
const port=pdg.gfx.createOffscreenPort(new pdg.Rect(192,192));
pdg.gfx.setTargetFPS(30);
const image=new pdg.Image('test/data/grid-coverage.png'),scene=new pdg.Scene();scene.setManual(true);
scene.getCamera().setViewport(port.getDrawingArea()).setLocation(64,64);
const group=scene.createLayerGroup(),base=pdg.createTileLayer(port),fine=pdg.createTileLayer(port);
base.configureTileGrid(128,128);base.defineGridSheet(image,8,8);base.setGridCell(0,0,1);group.addLayer(base);
fine.configureTileGrid(32,32);fine.defineGridSheet(image,8,8);for(let r=0;r<4;++r)for(let q=0;q<4;++q)fine.setGridCell(q,r,1);group.addLayer(fine);
const hex=pdg.createHexLayer(port);hex.configureHexGrid(true,12);hex.setGridOrigin(new pdg.Point(64,64));scene.addLayer(hex);
let callbacks=0;hex.setDrawTileCallback(info=>{check(info.word===65535&&info.corners.length===6,'Full callback payload');++callbacks;const p=new pdg.Polygon();info.corners.forEach(c=>p.addPoint(c));info.port.drawPolygon(p,new pdg.Attributes().fillColor('#ffd060').lineStyle(pdg.lineStyle_None));});hex.setGridCell(0,0,65535);
const hexGroup=scene.createLayerGroup(),hexBase=pdg.createHexLayer(port),hexTop=pdg.createHexLayer(port);
for(const layer of [hexBase,hexTop]){layer.configureHexGrid(true,12);layer.setGridOrigin(new pdg.Point(128,64));layer.defineGridSheet(image,8,8);layer.setGridCell(0,0,1);hexGroup.addLayer(layer);}
let frames=0;
let pending=false;
pdg.on(pdg.eventType_PortDraw,ev=>{if(ev.port!==port||pending)return false;pending=true;port.setCameraDrawingEnabled(false);port.drawRect(port.getDrawingArea(),new pdg.Attributes().fillColor('#203040').lineStyle(pdg.lineStyle_None));port.setCameraDrawingEnabled(true);
 setImmediate(()=>{pending=false;++frames;try {
 if(frames===1){check(base.getGridCoveredCount()===1&&base.getGridDrawnCount()===0,'Opaque fine tiles cover base: covered='+base.getGridCoveredCount()+', drawn='+base.getGridDrawnCount());check(hexBase.getGridCoveredCount()===1,'Matching hex polygons cover the lower cell');fine.clearGridCell(0,0);hexTop.clearGridCell(0,0);}
 else if(frames===2){check(base.getGridCoveredCount()===0&&base.getGridDrawnCount()===1,'A coverage hole restores base');check(hexBase.getGridCoveredCount()===0&&hexBase.getGridDrawnCount()===1,'A hex coverage hole restores the lower hex');fine.setGridCell(0,0,1);fine.setGridAnimation(1,new Uint8Array([1,0,100,0,0,0,100,0]));scene.advance(.15);}
 else if(frames===3){check(base.getGridCoveredCount()===0,'Transparent animation frame restores base');check(callbacks>=3,'Hex callback rendered');hex.hide();fine.hide();base.defineGridSheet(new pdg.Image('test/data/grid-directions.png'),8,8);base.setGridCell(0,0,1|(1<<12));}
 else if(frames===4){const snapshot=new pdg.Image(port,pdg.CopyPixels),tl=snapshot.getPixel(48,48),tr=snapshot.getPixel(144,48);check(tl.blue>.95&&tl.red<.05&&tr.red>.95&&tr.green<.05,'Clockwise source rotation matches rendered pixels');base.setGridCell(0,0,1|(1<<12)|0x8000);}
 else if(frames===5){const snapshot=new pdg.Image(port,pdg.CopyPixels),tl=snapshot.getPixel(48,48);check(tl.red>.95&&tl.green>.95&&tl.blue<.05,'Flip precedes clockwise rotation in rendered pixels');scene.dispose();pdg.gfx.closeGraphicsPort(port);console.log('PASS: grid GUI callbacks, coverage/holes/animation, offscreen rendering and rotation/flip pixels');pdg.quit();}
 }catch(e){console.error(e.stack);pdg.quit();process.exitCode=1;}});
 return false;
});
pdg.tm.onTimeout(()=>{console.error('Grid GUI smoke timed out after '+frames+' frames');pdg.quit();process.exitCode=1;},5000);
pdg.run();
