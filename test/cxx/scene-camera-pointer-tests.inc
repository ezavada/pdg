// Included by test-scene.cpp inside its anonymous namespace.
void cameraPointerChecks() {
    using namespace pdg;
    Camera camera;
    camera.hide().setInputEnabled(true);
    check(camera.getInputEnabled() && !camera.isInputEnabled(),"Hidden camera always rejects input");
    camera.show();check(camera.isInputEnabled(),"Showing restores input preference");
    camera.setInputEnabled(false).hide().show();
    check(!camera.isInputEnabled(),"Visibility does not overwrite input preference");
#ifndef PDG_NO_GUI
    struct TestPort : Port { pdg::Rect getDrawingArea() override {return pdg::Rect(0,0,200,200);} } port,other;
    Scene back,front; back.setManual(true);front.setManual(true);
    auto* backLayer=back.createSpriteLayer(&port);
    auto* layer=front.createSpriteLayer(&port);
    auto* duplicate=front.createSpriteLayer(&port);
    auto* otherLayer=front.createSpriteLayer(&other);
    auto* view=front.getCamera();
    view->setViewport(pdg::Rect(20,20,180,180)).setLocation(40,60).setZoom(2).setRotation(.25);
    layer->setCameraParallax(.5,.5);
    const pdg::Point pointer(100,100);
    check(port.getCameraAt(pointer)==view,"Front scene camera is first");
    check(port.getCameraAt(pointer,1)==back.getCamera(),"Shared camera enumerated only once");
    check(port.getCameraAt(pointer,2)==port.getCamera(),"Port camera is fallback");
    check(!port.getCameraAt(pointer,3),"Enumeration ends with null");
    check(port.getCameraAt(pdg::Point(180,100))==back.getCamera(),"Viewport right boundary is excluded");
    check(!port.getCameraAt(pdg::Point(200,100)),"Port right boundary is excluded");
    try {port.getCameraAt(pdg::Point(NAN,0));check(false,"Nonfinite pointer must throw");}catch(const std::invalid_argument&){}
    view->hide().setInputEnabled(true);
    check(port.getCameraAt(pointer)==back.getCamera(),"Hidden camera excluded even with input preference enabled");
    view->show().setInputEnabled(false);
    check(port.getCameraAt(pointer)==back.getCamera(),"Visible input-disabled camera excluded");
    view->setInputEnabled(true);front.setInputEnabled(false);
    check(port.getCameraAt(pointer)==back.getCamera(),"Input-disabled scene excluded");
    front.setInputEnabled(true);
    duplicate->hide();otherLayer->hide();
    auto* group=front.createLayerGroup();group->addLayer(layer);
    group->setInputEnabled(false);
    check(port.getCameraAt(pointer)==back.getCamera(),"Input-disabled layer group excluded");
    group->setInputEnabled(true);
    struct Touch : IEventHandler {
        SpriteTouchInfo info{};int count=0;Camera* moveOnRelease=nullptr;
        bool handleEvent(EventEmitter*,long type,void* data) noexcept override {
            if(type==eventType_SpriteTouch){
                info=*static_cast<SpriteTouchInfo*>(data);++count;
                if(info.touchType==Sprite::touch_MouseUp && moveOnRelease)moveOnRelease->setLocation(90,100);
            }
            return false;
        }
    };
    auto* handler=new Touch();handler->addRef();
    auto* sprite=layer->createSprite();sprite->setSize(40,40).setLocation(20,30);
    sprite->setWantsClickEvents(true);sprite->addHandler(handler,eventType_SpriteTouch);
    MouseInfo mouse{};mouse.port=&port;mouse.mousePos=layer->layerToPort(sprite->getLocation());
    check(sprite->hitTestInCamera(mouse.mousePos,view),"Camera-scoped Sprite query honors parallax/zoom/rotation");
    check(port.getSpriteAt(mouse.mousePos,view)==sprite,"Port Sprite query honors transformed layer");
    Scene::dispatch(nullptr,eventType_MouseDown,&mouse);
    check(handler->count==1,"Sprite receives pointer down");
    check(handler->info.camera==view && handler->info.inLayer==layer,"Touch identifies hit layer camera");
    checkNear(handler->info.mousePos.x,mouse.mousePos.x);checkNear(handler->info.mousePos.y,mouse.mousePos.y);
    checkNear(handler->info.layerPos.x,20);checkNear(handler->info.layerPos.y,30);
    const auto world=view->viewToWorld(mouse.mousePos);
    checkNear(handler->info.cameraPos.x,world.x);checkNear(handler->info.cameraPos.y,world.y);
    handler->moveOnRelease=view;
    Scene::dispatch(nullptr,eventType_MouseUp,&mouse);
    check(handler->count==3 && handler->info.touchType==Sprite::touch_MouseClick,"Click retains coordinate payload");
    checkNear(handler->info.layerPos.x,20);checkNear(handler->info.layerPos.y,30);
    checkNear(handler->info.cameraPos.x,world.x);checkNear(handler->info.cameraPos.y,world.y);
    view->hide().setInputEnabled(true);Scene::dispatch(nullptr,eventType_MouseDown,&mouse);
    check(handler->count==3,"Hidden camera prevents sprite delivery");
    view->show().setInputEnabled(false);Scene::dispatch(nullptr,eventType_MouseDown,&mouse);
    check(handler->count==3,"Disabled camera prevents sprite delivery");
    sprite->removeHandler(handler,eventType_SpriteTouch);handler->release();
    front.dispose();back.dispose();
#endif
}
