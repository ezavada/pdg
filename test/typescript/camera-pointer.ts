import pdg = require('../../types');
const scene=new pdg.Scene();
scene.setHoverEnabled(false);
const enabled: boolean=scene.getHoverEnabled();
const layer=scene.createSpriteLayer();
layer.setHoverEnabled();
const layerEnabled: boolean=layer.getHoverEnabled();
const sprite=layer.createSprite();
sprite.setWantsMouseOverEvents(true);
const camera=scene.getCamera();
const port=pdg.getGraphicsManager().getMainPort();
const hit: pdg.Sprite|null=port.getSpriteAt(new pdg.Point(20,30),camera,0);
const contains: boolean=sprite.hitTestInCamera(new pdg.Point(20,30),camera);
const token: pdg.IEventHandler=sprite.onMouseMove(event=>{
    const source: pdg.Port|null=event.port;
    const point: pdg.Point=event.layerPos;
    const view: pdg.Camera|null=event.camera;
    const cancelled: boolean=event.cancelled;
    return true;
});
layer.onMouseMove(event=>event.touchType===pdg.touch_MouseMove);
// @ts-expect-error camera-scoped queries require an explicit Camera.
port.getSpriteAt(new pdg.Point(0,0));
// @ts-expect-error Scene hover gates are boolean.
scene.setHoverEnabled(1);
// @ts-expect-error callbacks must report whether the pointer is consumed.
sprite.onMouseMove(event=>{});
