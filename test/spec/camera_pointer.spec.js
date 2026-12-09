describe('Camera-scoped Sprite queries and hover gates', function() {
    it('defaults the scene hover gate to enabled and validates explicit changes', function() {
        var scene=new pdg.Scene();
        try {
            expect(scene.getHoverEnabled()).toBe(true);
            scene.setHoverEnabled(false);expect(scene.getHoverEnabled()).toBe(false);
            scene.setHoverEnabled();expect(scene.getHoverEnabled()).toBe(true);
            expect(function(){scene.setHoverEnabled(1);}).toThrow();
        } finally {scene.dispose();}
    });
    if (!pdg.hasGraphics) return;
    it('queries only the explicit camera with parallax, rotation, zoom and overlapping layers', function() {
        var port=pdg.gfx.createOffscreenPort(new pdg.Rect(200,200));
        var back=new pdg.Scene(),front=new pdg.Scene();back.setManual(true);front.setManual(true);
        try {
            var lower=back.createSpriteLayer(),upper=front.createSpriteLayer();
            lower.setSpritePort(port);upper.setSpritePort(port);back.getCamera().setViewport(new pdg.Rect(200,200));
            var camera=front.getCamera();camera.setViewport(new pdg.Rect(20,20,180,180)).setLocation(40,60).setZoom(2).setRotation(.25);
            upper.setCameraParallax(.5,.5);
            var a=upper.createSprite().setLocation(20,30).setSize(40,40),b=upper.createSprite().setLocation(20,30).setSize(40,40);
            var point=upper.layerToPortPoint(a.getLocation());
            var location=back.getCamera().viewToWorld(point);var c=lower.createSprite().setLocation(location.x,location.y).setSize(40,40);
            expect(port.getSpriteAt(point,camera)).toBe(b);expect(port.getSpriteAt(point,camera,1)).toBe(a);expect(port.getSpriteAt(point,camera,2)).toBe(null);
            expect(port.getSpriteAt(point,back.getCamera())).toBe(c);
            expect(a.hitTestInCamera(point,camera)).toBe(true);expect(a.hitTestInCamera(point,back.getCamera())).toBe(false);
            expect(upper.getHoverEnabled()).toBe(false);upper.setHoverEnabled();expect(upper.getHoverEnabled()).toBe(true);
            expect(port.getSpriteAt(point,camera)).toBe(b); // Queries ignore hover and subscription settings.
            front.setHoverEnabled(false);expect(upper.getHoverEnabled()).toBe(true);expect(port.getSpriteAt(point,camera)).toBe(b);
            upper.setHoverEnabled(false);front.setHoverEnabled(true);expect(upper.getHoverEnabled()).toBe(false);
            camera.setInputEnabled(false);expect(port.getSpriteAt(point,camera)).toBe(null);expect(a.hitTestInCamera(point,camera)).toBe(false);
            camera.setInputEnabled(true);front.setInputEnabled(false);expect(port.getSpriteAt(point,camera)).toBe(null);front.setInputEnabled(true);
            camera.hide();expect(a.hitTestInCamera(point,camera)).toBe(false);camera.show();
            upper.hide();expect(port.getSpriteAt(point,camera)).toBe(null);upper.show();
            expect(port.getSpriteAt(new pdg.Point(180,100),camera)).toBe(null);
            expect(function(){port.getSpriteAt(point,camera,-1);}).toThrow();expect(function(){port.getSpriteAt(point,camera,.5);}).toThrow();
            expect(function(){port.getSpriteAt(point,null);}).toThrow();expect(function(){a.hitTestInCamera({x:Infinity,y:0},camera);}).toThrow();
            expect(function(){upper.setHoverEnabled('yes');}).toThrow();
            var handler=a.onMouseMove(function(event){return false;});expect(handler instanceof pdg.IEventHandler).toBe(true);
            a.removeHandler(handler,pdg.eventType_SpriteTouch);
            expect(pdg.touch_MouseMove).toBe(25);
        } finally {front.dispose();back.dispose();pdg.gfx.closeGraphicsPort(port);}
    });
});
