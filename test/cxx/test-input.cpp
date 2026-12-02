#include "pdg/sys/inputmanager.h"
#include "pdg/sys/inputkeys.h"
#include "../../src/sys/macosx/input-modifiers.h"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <thread>
using namespace pdg;
static void check(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
static void near(double a,double b){check(std::abs(a-b)<1e-6,"Wrong action value");}
static InputBinding key(const std::string& id,const std::string& code){InputBinding b;b.id=id;b.code=code;return b;}
static void feedKey(InputManager& m,const std::string& code,bool down,unsigned mods=0){InputSample s;s.code=code;s.down=down;s.modifiers=mods;m.feed(s);}
static void macSyntheticModifiers() {
    InputManager m; m.createContext("editor");
    auto command=m.defineAction("editor","command",InputActionType::Button);
    m.bind("editor","command",key("left","MetaLeft"));
    m.bind("editor","command",key("right","MetaRight"));
    auto open=m.defineAction("editor","open",InputActionType::Button);
    m.bind("editor","open",key("o","KeyO")); m.pushContext("editor");
    std::map<int,bool> held;
    unsigned flags=0;
    auto sync=[&](unsigned modifiers,int changed=-1) {
        flags=modifiers;
        reconcileMacModifiers(modifiers,changed,[&](int code){return held[code];},
            [&](int code,bool down) {
                held[code]=down;
                const std::map<int,std::string> codes={{56,"ShiftLeft"},{60,"ShiftRight"},
                    {59,"ControlLeft"},{62,"ControlRight"},{58,"AltLeft"},{61,"AltRight"},
                    {55,"MetaLeft"},{54,"MetaRight"}};
                feedKey(m,codes.at(code),down,flags);
            });
    };
    sync(8); feedKey(m,"KeyO",true,8);
    auto shortcut=m.advance();
    check(shortcut.state(command).held && shortcut.state(open).pressed,"Injected Command-O lost modifier");
    sync(0); feedKey(m,"KeyO",false);
    check(m.advance().state(command).released,"Injected command remained stuck");
    for(unsigned mask : {1u,2u,4u,8u}) {
        sync(mask); check(held[mask==1?56:mask==2?59:mask==4?58:55],"Missing injected modifier");
        sync(0); for(auto state:held)check(!state.second,"Stale injected modifier");
    }
    sync(8,54); check(held[54]&&!held[55],"Right command became left command");
    sync(8,55); check(held[54]&&held[55],"Both command sides not held");
    sync(8,54); check(!held[54]&&held[55],"One-side release cleared other command");
    sync(0,55); check(!held[54]&&!held[55],"Final command release failed");
    sync(8); m.advance(); sync(8);
    check(!m.advance().state(command).pressed,"Repeated flags retriggered command");
    sync(0);
}
static void buttonEdges() {
    InputManager m;m.createContext("game");auto h=m.defineAction("game","jump",InputActionType::Button);
    m.bind("game","jump",key("space","Space"));m.bind("game","jump",key("j","KeyJ"));m.pushContext("game");
    feedKey(m,"Space",true);feedKey(m,"Space",true);auto first=m.advance();check(first.state(h).pressed && first.held("jump"),"Initial press");
    check(!m.advance().pressed("jump"),"Autorepeat produces press");feedKey(m,"KeyJ",true);feedKey(m,"Space",false);
    auto shared=m.advance();check(shared.held("jump") && !shared.released("jump") && !shared.pressed("jump"),"Aggregate OR");
    feedKey(m,"KeyJ",false);check(m.advance().released("jump"),"Final release");feedKey(m,"Space",true);feedKey(m,"Space",false);
    auto tap=m.advance();check(tap.pressed("jump")&&tap.released("jump")&&!tap.held("jump"),"Tap between updates");
    check(first.held("jump") && first.pressed("jump"),"Snapshot mutated");
    InputSample labelled;labelled.code="KeyJ";labelled.displayLabel="J (layout)";m.feed(labelled);
    check(m.bindingLabel(key("j","KeyJ"))=="J (layout)","Layout label ignored");
    check(m.scriptCommand("{\"op\":\"bind\",\"context\":\"game\",\"action\":\"jump\",\"binding\":{\"id\":\"bad\",\"source\":\"mouseButton\",\"button\":1.5}}").find("error")!=std::string::npos,"Fractional button accepted");
}
static void contextRouting() {
    InputManager m;m.createContext("game");m.defineAction("game","jump",InputActionType::Button);m.bind("game","jump",key("s","Space"));
    m.defineAction("game","move",InputActionType::Axis);InputBinding axis;axis.id="axis";axis.source=InputSource::KeyAxis;axis.negative="KeyA";axis.positive="KeyD";m.bind("game","move",axis);
    m.createContext("menu");m.defineAction("menu","select",InputActionType::Button);m.bind("menu","select",key("s","Space"));m.pushContext("game");
    feedKey(m,"Space",true);feedKey(m,"KeyD",true);m.advance();m.pushContext("menu");auto cancel=m.advance();
    check(cancel.released("jump")&&cancel.state("jump").cancellationReason=="contextChanged","Nonmodal held cancellation");near(cancel.axis("move"),1);
    m.popContext("menu");check(!m.advance().held("jump"),"Held key resumes under menu");feedKey(m,"Space",false);feedKey(m,"Space",true);check(m.advance().pressed("jump"),"Fresh press not armed");
    m.pushContext("menu",true);check(m.advance().state("move").cancellationReason=="contextChanged","Modal move cancellation");m.popContext("menu");near(m.advance().axis("move"),0);
    feedKey(m,"KeyD",false);feedKey(m,"KeyD",true);near(m.advance().axis("move"),1);m.cancel();auto lost=m.advance();near(lost.axis("move"),0);check(lost.state("move").cancellationReason=="focusLost","Focus reason");
    feedKey(m,"KeyD",true);near(m.advance().axis("move"),0);feedKey(m,"KeyD",false);feedKey(m,"KeyD",true);near(m.advance().axis("move"),1);
}
static void vectorsAndDeltas() {
    InputManager m;m.createContext("c");m.defineAction("c","move",InputActionType::Vector2);InputBinding b;b.id="keys";b.source=InputSource::KeyVector;
    b.left="KeyA";b.right="KeyD";b.up="KeyW";b.down="KeyS";b.normalize=true;m.bind("c","move",b);
    m.defineAction("c","pan",InputActionType::Vector2,InputVectorMode::Delta);InputBinding delta;delta.id="pointer";delta.source=InputSource::PointerDelta;m.bind("c","pan",delta);
    m.defineAction("c","wheel",InputActionType::Axis,InputVectorMode::Delta);delta.id="wheel";delta.source=InputSource::Wheel;m.bind("c","wheel",delta);m.pushContext("c");
    feedKey(m,"KeyD",true);feedKey(m,"KeyW",true);near(m.advance().vector("move").x,1/std::sqrt(2.0));feedKey(m,"KeyA",true);near(m.advance().vector("move").x,0);
    InputSample s;s.kind=InputSample::Kind::Pointer;s.x=10;s.y=10;m.feed(s);s.x=14;s.y=20;m.feed(s);s.x=18;s.y=30;m.feed(s);
    auto snap=m.advance();near(snap.vector("pan").x,8);near(snap.vector("pan").y,20);near(m.advance().vector("pan").x,0);
    s.kind=InputSample::Kind::Wheel;s.x=2;s.y=3;m.feed(s);m.feed(s);near(m.advance().axis("wheel"),6);near(m.advance().axis("wheel"),0);
}
static void axisComponents() {
    InputManager m;m.createContext("game");
    for(auto component:{InputComponent::X,InputComponent::Y}) {
        const auto name=component==InputComponent::X?"horizontal":"vertical";
        m.defineAction("game",name,InputActionType::Axis,InputVectorMode::Delta);
        InputBinding b;b.id="wheel";b.source=InputSource::Wheel;b.component=component;m.bind("game",name,b);
    }
    m.pushContext("game");InputSample s;s.kind=InputSample::Kind::Wheel;s.y=5;m.feed(s);
    auto snap=m.advance();auto horizontal=snap.state("horizontal");
    near(horizontal.value,0);near(horizontal.vector.y,0);
    check(!horizontal.held && !horizontal.pressed && !horizontal.released,"Vertical wheel activated horizontal axis");
    near(snap.axis("vertical"),5);near(snap.vector("vertical").y,0);check(snap.pressed("vertical"),"Selected Y component did not activate");
    s.x=3;s.y=0;m.feed(s);snap=m.advance();auto vertical=snap.state("vertical");
    near(vertical.value,0);near(vertical.vector.y,0);check(!vertical.held && !vertical.pressed && !vertical.released,"Horizontal wheel activated vertical axis");
    near(snap.axis("horizontal"),3);check(snap.pressed("horizontal"),"Selected X component did not activate");
}
static void captureAndOverrides() {
    InputManager m;m.createContext("game");m.defineAction("game","jump",InputActionType::Button);m.bind("game","jump",key("keyboard","Space"));m.pushContext("game");
    feedKey(m,"Space",true);m.advance();m.beginCapture();check(m.advance().released("jump"),"Capture did not suppress");feedKey(m,"Space",true);check(m.captureResult().status=="waiting","Captured held key");
    feedKey(m,"KeyJ",true);auto result=m.captureResult();check(result.status=="candidate" && result.binding.code=="KeyJ","Capture candidate");
    check(!m.advance().held("jump"),"Capture press leaks to gameplay");result.binding.id="keyboard";m.overrideBinding("game","jump","keyboard",&result.binding);
    feedKey(m,"KeyJ",false);feedKey(m,"KeyJ",true);check(m.advance().pressed("jump"),"Override press");
    auto saved=m.exportOverrides();m.resetOverrides();check(!m.advance().held("jump"),"Reset cancellation");check(m.importOverrides(saved).empty(),"Roundtrip unsupported");
    feedKey(m,"KeyJ",false);feedKey(m,"KeyJ",true);check(m.advance().held("jump"),"Restored override");check(m.conflicts(result.binding).size()==1,"Conflict detection");
    m.overrideBinding("game","jump","keyboard",nullptr);auto unbound=m.exportOverrides();check(!m.advance().held("jump"),"Unbind state");m.resetOverrides();m.importOverrides(unbound);
    feedKey(m,"Space",false);feedKey(m,"Space",true);check(!m.advance().held("jump"),"Unbind roundtrip");
    auto before=m.exportOverrides();bool rejected=false;try {m.importOverrides("{\"version\":1,\"overrides\":[{\"context\":\"game\",\"action\":\"jump\",\"slot\":\"keyboard\",\"binding\":{\"id\":\"keyboard\",\"source\":\"unknown\"}}]}");}catch(...){rejected=true;}
    check(rejected && before==m.exportOverrides(),"Invalid import partially applied");
    m.resetOverrides();feedKey(m,"Space",false);feedKey(m,"Space",true);m.beginCapture();
    auto suppressed=m.advance();check(!suppressed.pressed("jump") && !suppressed.held("jump"),"Capture leaked pending press");
    m.cancelCapture();check(m.captureResult().status=="cancelled","Capture cancellation");InputCaptureOptions opts;opts.timeoutSeconds=.001;m.beginCapture(opts);std::this_thread::sleep_for(std::chrono::milliseconds(3));check(m.captureResult().status=="timeout","Capture timeout");
    opts.devices={"mouse"};opts.timeoutSeconds=10;m.beginCapture(opts);feedKey(m,"KeyA",true);check(m.captureResult().status=="waiting","Device filter");
    InputSample s;s.kind=InputSample::Kind::Pointer;s.x=1;s.y=1;m.feed(s);check(m.captureResult().status=="waiting","Incidental pointer capture");s.x=30;m.feed(s);check(m.captureResult().status=="candidate","Threshold capture");
}
static void touches() {
    InputManager m;m.createContext("game");m.defineAction("game","jump",InputActionType::Button);InputBinding b;b.id="touch";b.source=InputSource::TouchButton;b.bounds={100,0,200,100};m.bind("game","jump",b);
    m.defineAction("game","move",InputActionType::Vector2);b.source=InputSource::TouchStick;b.bounds={0,0,100,100};b.radius=25;m.bind("game","move",b);
    m.defineAction("game","custom",InputActionType::Button);b=InputBinding();b.id="ui";b.source=InputSource::Programmatic;b.name="ui.jump";m.bind("game","custom",b);m.pushContext("game");
    InputSample s;s.kind=InputSample::Kind::TouchBegin;s.contact=101;s.x=20;s.y=20;m.feed(s);s.contact=205;s.x=150;m.feed(s);check(m.advance().held("jump"),"Second contact jump");
    s.kind=InputSample::Kind::TouchMove;s.contact=101;s.x=70;s.y=20;m.feed(s);auto both=m.advance();near(both.vector("move").x,1);check(both.held("jump"),"Touch move disturbed jump");
    s.contact=205;s.x=500;m.feed(s);check(m.advance().held("jump"),"Region dropped contact outside");s.kind=InputSample::Kind::TouchCancel;m.feed(s);auto cancel=m.advance();check(cancel.released("jump")&&cancel.state("jump").cancellationReason=="touchCancelled","Touch cancellation reason");near(cancel.vector("move").x,1);
    s.kind=InputSample::Kind::TouchEnd;s.contact=101;m.feed(s);near(m.advance().vector("move").x,0);s.kind=InputSample::Kind::Programmatic;s.name="ui.jump";s.x=1;s.y=0;m.feed(s);check(m.advance().pressed("custom"),"Programmatic source");
}
static void touchDragAndBounds() {
    InputManager m;m.createContext("c");m.defineAction("c","pan",InputActionType::Vector2,InputVectorMode::Delta);
    InputBinding b;b.id="touch";b.source=InputSource::TouchDrag;b.bounds={0,0,100,100};m.bind("c","pan",b);
    m.defineAction("c","select",InputActionType::Button);b.source=InputSource::TouchButton;b.bounds={100,0,200,100};m.bind("c","select",b);m.pushContext("c");
    InputSample s;s.kind=InputSample::Kind::TouchBegin;s.contact=1;s.x=20;s.y=20;m.feed(s);
    s.kind=InputSample::Kind::TouchMove;s.x=40;m.feed(s);s.x=30;m.feed(s);near(m.advance().vector("pan").x,10);near(m.advance().vector("pan").x,0);
    s.x=60;m.feed(s);s.kind=InputSample::Kind::TouchCancel;m.feed(s);auto cancelled=m.advance();near(cancelled.vector("pan").x,0);check(!cancelled.pressed("pan") && cancelled.state("pan").cancellationReason=="touchCancelled","Cancelled drag leaked");
    s.kind=InputSample::Kind::TouchBegin;s.contact=2;s.x=150;m.feed(s);m.advance();m.updateBounds("c","select","touch",{200,0,300,100});
    check(m.advance().state("select").cancellationReason=="boundsChanged","Bounds cancellation");s.kind=InputSample::Kind::TouchMove;s.x=250;m.feed(s);check(!m.advance().held("select"),"Bounds change reactivated old contact");
    s.kind=InputSample::Kind::TouchEnd;m.feed(s);s.kind=InputSample::Kind::TouchBegin;m.feed(s);check(m.advance().pressed("select"),"Updated touch bounds ignored");
    m.createContext("overlay");m.defineAction("overlay","choose",InputActionType::Button);b.bounds={200,0,300,100};m.bind("overlay","choose",b);m.pushContext("overlay");
    auto blocked=m.advance();check(blocked.released("select") && !blocked.held("choose"),"Nonmodal touch routing ignored held contact");
    m.popContext("overlay");s.kind=InputSample::Kind::TouchMove;m.feed(s);check(!m.advance().held("select"),"Suppressed touch resumed after context removal");
    s.kind=InputSample::Kind::TouchEnd;m.feed(s);s.kind=InputSample::Kind::TouchBegin;m.feed(s);check(m.advance().pressed("select"),"Touch not rearmed after end");
}

static void recordings() {
    InputManager m;m.createContext("game");auto jump=m.defineAction("game","jump",InputActionType::Button);m.bind("game","jump",key("keyboard","Space"));
    m.defineAction("game","pan",InputActionType::Vector2,InputVectorMode::Delta);InputBinding b;b.id="pointer";b.source=InputSource::PointerDelta;m.bind("game","pan",b);
    m.defineAction("game","move",InputActionType::Vector2);b.id="touch";b.source=InputSource::TouchStick;b.radius=25;b.bounds={0,0,100,100};m.bind("game","move",b);
    b.source=InputSource::TouchButton;b.bounds={100,0,200,100};m.bind("game","jump",b);m.pushContext("game");
    feedKey(m,"Space",true);InputSample pointer;pointer.kind=InputSample::Kind::Pointer;pointer.x=100;pointer.y=100;m.feed(pointer);m.advance();
    m.beginRecording();check(m.isRecording(),"Recording did not start");std::vector<InputSnapshot> expected;
    pointer.x=105;pointer.y=107;m.feed(pointer);expected.push_back(m.advance(.012));check(!expected.back().pressed("jump") && expected.back().held("jump"),"Warm recording state");
    feedKey(m,"Space",false);feedKey(m,"Space",true);feedKey(m,"Space",false);
    InputSample touch;touch.kind=InputSample::Kind::TouchBegin;touch.contact=9007199254741009ULL;touch.x=20;touch.y=20;m.feed(touch);
    touch.kind=InputSample::Kind::TouchMove;touch.x=45;m.feed(touch);touch.kind=InputSample::Kind::TouchBegin;touch.contact=12;touch.x=150;m.feed(touch);
    expected.push_back(m.advance(.025));InputSample focus;focus.kind=InputSample::Kind::FocusLost;m.feed(focus);expected.push_back(m.advance(.03));
    auto stream=m.endRecording();check(!m.isRecording(),"Recording did not stop");check(stream.find("9007199254741009")!=std::string::npos,"Contact ID lost precision");
    auto replacement=key("keyboard","KeyJ");m.overrideBinding("game","jump","keyboard",&replacement);auto preferences=m.exportOverrides();
    m.beginReplay(stream);check(m.exportOverrides()==preferences,"Replay changed persisted preferences");
    const double times[]={.012,.025,.03};
    for(size_t frame=0;frame<expected.size();++frame) {
        if(frame==0)feedKey(m,"KeyJ",true); // Live input is tracked for rearming but never reaches replay actions.
        auto replay=m.advance();near(m.getReplayStatus().deltaSeconds,times[frame]);
        for(const std::string action:{"jump","pan","move"}) {
            const auto a=expected[frame].state(action),b=replay.state(action);
            check(a.held==b.held && a.pressed==b.pressed && a.released==b.released && a.cancellationReason==b.cancellationReason,"Replay edges differ");near(a.vector.x,b.vector.x);near(a.vector.y,b.vector.y);
        }
        check(replay.state(jump).held==replay.held("jump"),"Replay changed handles");
    }
    check(m.getReplayStatus().finished && m.getReplayStatus().playing,"Final replay update ended prematurely");
    m.advance();check(!m.getReplayStatus().playing,"Replay did not end at next boundary");check(m.exportOverrides()==preferences,"Live bindings not restored");
    feedKey(m,"KeyJ",true);check(!m.advance().held("jump"),"Held live control leaked after replay");feedKey(m,"KeyJ",false);feedKey(m,"KeyJ",true);check(m.advance().pressed("jump"),"Live binding not rearmed");
    bool rejected=false;try{m.beginReplay("{\"format\":\"pdg-input-stream\",\"version\":99,\"frames\":[]}");}catch(...){rejected=true;}
    check(rejected && !m.getReplayStatus().playing && m.advance().held("jump"),"Invalid stream changed live state");
    m.beginRecording();feedKey(m,"KeyJ",false);m.advance(.5);auto drained=m.drainRecordedFrames();check(drained.find("0.5")!=std::string::npos,"Stream frame drain failed");
    feedKey(m,"KeyJ",true);auto tail=m.endRecording();check(tail.find("KeyJ")!=std::string::npos && tail.find("frames")!=std::string::npos,"Unadvanced tail was lost");
    m.beginReplay(stream);m.cancelReplay();check(!m.getReplayStatus().playing && m.exportOverrides()==preferences,"Explicit replay cancellation failed");
}
static void replayRestoresContextStack() {
    InputManager m;m.createContext("game");m.defineAction("game","jump",InputActionType::Button);m.bind("game","jump",key("kbd","Space"));
    m.createContext("menu");m.defineAction("menu","select",InputActionType::Button);m.bind("menu","select",key("kbd","Enter"));m.pushContext("game");
    m.beginRecording();m.advance(.01);const auto stream=m.endRecording();
    m.beginRecording();const auto empty=m.endRecording();m.pushContext("menu",true);
    for(int ending=0;ending<3;++ending) {
        m.beginReplay(ending==2?empty:stream);
        if(ending==0)m.cancelReplay();
        if(ending==1){m.advance();m.advance();}
        check(!m.getReplayStatus().playing,"Replay exit did not finish");
        feedKey(m,"Enter",true);check(m.advance().pressed("select"),"Replay exit lost live menu");
        feedKey(m,"Space",true);check(!m.advance().held("jump"),"Replay exit lost modal flag");
        feedKey(m,"Enter",false);feedKey(m,"Space",false);m.advance();
        m.popContext("menu");feedKey(m,"Space",true);check(m.advance().pressed("jump"),"Replay exit lost underlying context");
        feedKey(m,"Space",false);m.advance();m.pushContext("menu",true);
    }
}
static void recordingContextAndCapture() {
    InputManager m;m.createContext("g");m.defineAction("g","jump",InputActionType::Button);m.bind("g","jump",key("kbd","Space"));m.createContext("menu");m.pushContext("g");
    m.beginRecording();feedKey(m,"Space",true);auto first=m.advance(.1);m.pushContext("menu",true);auto menu=m.advance(.2);m.popContext("menu");feedKey(m,"Space",false);feedKey(m,"Space",true);auto third=m.advance(.3);auto data=m.endRecording();
    feedKey(m,"Space",false);m.advance();m.beginReplay(data);check(m.advance().pressed("jump")==first.pressed("jump"),"Replay first press");m.pushContext("menu",true);
    auto replayMenu=m.advance();check(replayMenu.state("jump").cancellationReason==menu.state("jump").cancellationReason,"Replay context routing");m.popContext("menu");
    check(m.advance().pressed("jump")==third.pressed("jump"),"Replay context rearming");m.cancelReplay();
    m.beginRecording();InputCaptureOptions options;options.timeoutSeconds=.001;m.beginCapture(options);m.advance(.1);std::this_thread::sleep_for(std::chrono::milliseconds(3));m.advance(.2);data=m.endRecording();
    m.beginReplay(data);m.beginCapture(options);std::this_thread::sleep_for(std::chrono::milliseconds(3));m.advance();check(m.captureResult().status=="waiting","Replay used wall time for capture");
    m.advance();check(m.captureResult().status=="timeout","Recorded capture timeout missing");m.cancelReplay();
}

int main(){
    try{macSyntheticModifiers();buttonEdges();contextRouting();vectorsAndDeltas();axisComponents();captureAndOverrides();touches();touchDragAndBounds();recordings();replayRestoresContextStack();recordingContextAndCapture();check(inputPhysicalKeyFromWindowsScan(17)=="KeyW","Windows physical key");check(inputPhysicalKeyFromGlfw(87)=="KeyW","GLFW physical key");std::cout<<"Input actions tests passed\n";return 0;}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
