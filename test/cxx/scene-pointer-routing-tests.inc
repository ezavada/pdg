// Included by test-scene.cpp inside its anonymous namespace.
#ifndef PDG_NO_GUI
void pointerRoutingChecks() {
    using namespace pdg;
    struct TestPort : Port { pdg::Rect getDrawingArea() override{return pdg::Rect(0,0,200,200);} } port,other;
    Scene back,front;back.setManual(true);front.setManual(true);
    auto* lower=back.createSpriteLayer(&port);auto* upper=front.createSpriteLayer(&port);
    back.getCamera()->setViewport(pdg::Rect(0,0,200,200));front.getCamera()->setViewport(pdg::Rect(0,0,200,200));
    auto* a=lower->createSprite();auto* b=upper->createSprite();auto* c=upper->createSprite();
    for(auto* sprite:{a,b,c}){sprite->setLocation(0,0).setSize(40,40);sprite->setWantsClickEvents(true);sprite->setWantsMouseOverEvents(true);}
    struct Recorder : IEventHandler {
        std::vector<int> events;std::vector<int>* order=nullptr;int identity=0;long consume=-1;
        std::function<void(SpriteTouchInfo&)> change;
        SpriteTouchInfo last{};
        bool handleEvent(EventEmitter*,long type,void* data) noexcept override {
            if(type!=eventType_SpriteTouch)return false;
            last=*static_cast<SpriteTouchInfo*>(data);events.push_back(last.touchType);if(order)order->push_back(identity);
            if(change)change(last);return last.touchType==consume;
        }
    };
    auto* ra=new Recorder();auto* rb=new Recorder();auto* rc=new Recorder();
    ra->addRef();rb->addRef();rc->addRef();
    a->addHandler(ra,eventType_SpriteTouch);b->addHandler(rb,eventType_SpriteTouch);c->addHandler(rc,eventType_SpriteTouch);
    MouseInfo mouse{};mouse.port=&port;mouse.mousePos=upper->layerToPort(pdg::Point(0,0));
    auto dispatch=[&](long type){return Scene::dispatch(nullptr,type,&mouse);};
    check(port.getSpriteAt(mouse.mousePos,front.getCamera())==c,"Camera query returns top Sprite without subscriptions");
    check(port.getSpriteAt(mouse.mousePos,front.getCamera(),1)==b,"Camera query enumerates covered Sprites");
    check(!port.getSpriteAt(mouse.mousePos,front.getCamera(),2),"Camera query stops at matching camera boundary");
    check(port.getSpriteAt(mouse.mousePos,back.getCamera())==a,"Explicit camera query reaches covered scene");
    check(b->hitTestInCamera(mouse.mousePos,front.getCamera()),"Sprite query through effective camera");
    check(!b->hitTestInCamera(mouse.mousePos,back.getCamera()),"Sprite rejects another camera");
    b->setWantsClickEvents(false);b->setWantsMouseOverEvents(false);
    check(port.getSpriteAt(mouse.mousePos,front.getCamera(),1)==b,"Queries independent of event subscription");
    b->setWantsClickEvents(true);b->setWantsMouseOverEvents(true);
    try{b->hitTestInCamera(pdg::Point(NAN,0),front.getCamera());check(false,"Nonfinite Sprite query must throw");}catch(const std::invalid_argument&){}
    try{port.getSpriteAt(mouse.mousePos,nullptr);check(false,"Null camera must throw");}catch(const std::invalid_argument&){}
    check(front.getHoverEnabled() && back.getHoverEnabled(),"Scene hover defaults enabled");
    check(!upper->getHoverEnabled() && !lower->getHoverEnabled(),"Layer hover defaults disabled");
    dispatch(eventType_MouseMove);check(rc->events.empty() && ra->events.empty(),"Sprite flags do not enable layer hover");
    upper->setHoverEnabled(true);dispatch(eventType_MouseMove);
    check(rc->events==std::vector<int>({Sprite::touch_MouseEnter,Sprite::touch_MouseMove}),"First hover enters then moves");
    check(rb->events==rc->events && ra->events.empty(),"Hover delivered through explicitly enabled layers only");
    checkNear(rc->last.layerPos.x,0);check(rc->last.camera==front.getCamera(),"Hover payload identifies view");
    dispatch(eventType_MouseMove);check(rc->events.back()==Sprite::touch_MouseMove && rc->events.size()==3,"Continuing hover does not re-enter");
    lower->setHoverEnabled(true);front.setHoverEnabled(false);
    SpriteManager::refreshPointerHover(&port);
    check(rc->events.back()==Sprite::touch_MouseLeave && rb->events.back()==Sprite::touch_MouseLeave,"Stationary hover exits when scene gate disables");
    check(upper->getHoverEnabled() && lower->getHoverEnabled(),"Scene gate preserves layer preferences");
    check(ra->events==std::vector<int>({Sprite::touch_MouseEnter}),"Stationary refresh enters newly exposed eligible scene without movement");
    upper->setHoverEnabled(false);front.setHoverEnabled(true);dispatch(eventType_MouseMove);
    check(rc->events.back()==Sprite::touch_MouseLeave,"Scene re-enable preserves disabled layer");
    upper->setHoverEnabled(true);rc->consume=Sprite::touch_MouseMove;dispatch(eventType_MouseMove);
    check(ra->events.back()==Sprite::touch_MouseLeave,"Consumption closes lower hover targets");
    check(rb->events.back()==Sprite::touch_MouseLeave,"Consumption closes overlapping Sprite hover in same layer");
    auto before=rc->events.size();SpriteManager::refreshPointerHover(&port);
    check(rc->events.size()==before && ra->events.back()==Sprite::touch_MouseLeave,"Refresh preserves consumption without synthetic moves");
    rc->consume=-1;dispatch(eventType_MouseMove);check(ra->events[ra->events.size()-2]==Sprite::touch_MouseEnter,"Unconsumed move re-enters lower target");
    MouseTrackingInfo tracking{};static_cast<MouseInfo&>(tracking)=mouse;tracking.trackingRef=7;
    Scene::dispatch(nullptr,eventType_MouseLeave,&tracking);check(rc->events.back()==Sprite::touch_MouseMove,"Tracking-region leave does not exit Port hover");
    tracking.trackingRef=0;Scene::dispatch(nullptr,eventType_MouseLeave,&tracking);
    check(rc->events.back()==Sprite::touch_MouseLeave && ra->events.back()==Sprite::touch_MouseLeave,"Port leave closes all hovered targets");
    std::vector<int> order;ra->order=rb->order=rc->order=&order;ra->identity=1;rb->identity=2;rc->identity=3;
    rc->consume=Sprite::touch_MouseDown;check(dispatch(eventType_MouseDown),"Consumed Sprite hit returns true");
    check(order==std::vector<int>({3}),"Frontmost consuming Sprite stops overlapping scenes and Sprites");
    auto* input=InputManager::getSingletonInstance();input->createContext("pointer-routing-test");
    auto action=input->defineAction("pointer-routing-test","press",InputActionType::Button);
    InputBinding binding;binding.id="mouse";binding.source=InputSource::MouseButton;binding.button=0;
    input->bind("pointer-routing-test","press",binding);input->pushContext("pointer-routing-test");
    check(EventManager::instance().postEvent(eventType_MouseDown,&mouse),"Sprite consumption reaches raw event dispatch");
    check(input->advance().state(action).held,"Consumed pointer still reaches normalized action feed");
    input->popContext("pointer-routing-test");input->cancel("testFinished");
    order.clear();rc->consume=-1;check(!dispatch(eventType_MouseDown),"Hits alone do not consume raw event");
    check(order==std::vector<int>({3,2,1}),"Pointer delivery follows reverse drawing order across scenes");
    auto* sceneHandler=new Recorder();sceneHandler->addRef();sceneHandler->consume=Sprite::touch_MouseDown;
    front.addHandler(sceneHandler,eventType_SpriteTouch);order.clear();check(dispatch(eventType_MouseDown),"Scene can consume bubbled Sprite touch");
    check(order==std::vector<int>({3}),"Scene consumption stops lower hits");
    front.removeHandler(sceneHandler,eventType_SpriteTouch);sceneHandler->release();
    order.clear();dispatch(eventType_MouseDown);dispatch(eventType_MouseUp);
    check(rc->events.back()==Sprite::touch_MouseClick && ra->events.back()==Sprite::touch_MouseClick,"Unconsumed down/up click each matching recipient");
    before=rc->events.size();dispatch(eventType_MouseUp);check(rc->events.size()==before+1,"Release without matching press never clicks");
    mouse.buttonNumber=0;dispatch(eventType_MouseDown);mouse.buttonNumber=1;dispatch(eventType_MouseUp);
    check(rc->events.back()==Sprite::touch_MouseUp,"Different button cannot confirm a click");
    mouse.buttonNumber=0;mouse.cancelled=true;dispatch(eventType_MouseUp);mouse.cancelled=false;dispatch(eventType_MouseUp);
    check(rc->events.back()==Sprite::touch_MouseUp,"Cancellation clears click state");
    mouse.deviceKind=1;mouse.contactId=11;dispatch(eventType_MouseDown);before=rc->events.size();dispatch(eventType_MouseMove);check(rc->events.size()==before,"Touch motion does not synthesize hover or release");mouse.contactId=12;dispatch(eventType_MouseUp);
    check(rc->events.back()==Sprite::touch_MouseUp,"Contacts cannot confirm each other's clicks");
    mouse.contactId=11;dispatch(eventType_MouseUp);check(rc->events.back()==Sprite::touch_MouseClick,"Contact confirms its own press");
    mouse.deviceKind=0;mouse.contactId=0;
    mouse.port=&other;before=rc->events.size();dispatch(eventType_MouseDown);check(rc->events.size()==before,"Pointer routing stays in source Port");mouse.port=&port;
    // Destruction and layer removal during dispatch must not use stale next pointers.
    c->addRef();rc->change=[&](SpriteTouchInfo& info){if(info.touchType==Sprite::touch_MouseDown)upper->removeSprite(c);};
    order.clear();dispatch(eventType_MouseDown);check(order==std::vector<int>({3,2,1}),"Removing current Sprite safely continues routing");
    rc->change={};c->release();
    rb->change=[&](SpriteTouchInfo& info){if(info.touchType==Sprite::touch_MouseDown)back.dispose();};
    order.clear();dispatch(eventType_MouseDown);check(order==std::vector<int>({2}),"Disposing lower scene suppresses queued recipients");
    rb->change=[&](SpriteTouchInfo& info){if(info.touchType==Sprite::touch_MouseEnter){
        MouseTrackingInfo exit{};static_cast<MouseInfo&>(exit)=mouse;Scene::dispatch(nullptr,eventType_MouseLeave,&exit);
    }};
    dispatch(eventType_MouseMove);check(rb->last.touchType==Sprite::touch_MouseLeave,"Nested Port exit prevents stale hover move delivery");
    rb->change={};dispatch(eventType_MouseMove);SpriteManager::cancelPointerInput();check(rb->last.cancelled && rb->last.touchType==Sprite::touch_MouseLeave,"Focus cancellation closes hover with cancelled flag");
    before=rb->events.size();dispatch(eventType_MouseUp);check(rb->events.size()==before+1,"Focus cancellation clears pressed target");
    rb->change=[&](SpriteTouchInfo& info){if(info.touchType==Sprite::touch_MouseDown)front.disposeLayer(upper);};
    before=rb->events.size();dispatch(eventType_MouseDown);check(front.getLayerCount()==0 && rb->events.size()==before+1,"Disposing current layer safely ends its pointer delivery");rb->change={};
    ra->order=rb->order=rc->order=nullptr;
    ra->release();rb->release();rc->release();front.dispose();back.dispose();
}
#endif
