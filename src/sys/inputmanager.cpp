#include "pdg/sys/inputmanager.h"
#include "../../deps/nlohmann/json.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <set>
#include <stdexcept>

namespace pdg {
using Json = nlohmann::json;
namespace {
const std::vector<std::string> sources = {"key","mouseButton","keyAxis","keyVector","pointerPosition","pointerDelta",
    "pointerDrag","wheel","touchButton","touchDrag","touchStick","programmatic"};
const std::vector<std::string> sampleKinds = {"key","mouseButton","pointer","wheel","touchBegin","touchMove","touchEnd","touchCancel","programmatic","focusLost"};
const std::vector<std::string> types = {"button","axis","vector2"};
const std::vector<std::string> modes = {"direction","position","delta"};
size_t choice(const std::vector<std::string>& values, const std::string& value) {
    auto it = std::find(values.begin(), values.end(), value);
    if (it == values.end()) throw std::invalid_argument("Unsupported input descriptor: " + value);
    return size_t(it - values.begin());
}
void require(bool test, const std::string& message) { if (!test) throw std::invalid_argument(message); }
bool physicalKey(const std::string& c) {
    if (c.size()==4 && c.substr(0,3)=="Key" && c[3]>='A' && c[3]<='Z') return true;
    if (c.size()==6 && c.substr(0,5)=="Digit" && c[5]>='0' && c[5]<='9') return true;
    if (c.size()>1 && c[0]=='F') { try { size_t n; int i=std::stoi(c.substr(1),&n); if(n==c.size()-1 && i>=1 && i<=24) return true; } catch (...) {} }
    static const std::set<std::string> other = {"Space","Enter","Escape","Tab","Backspace","Delete","Insert","Help","Home","End","PageUp","PageDown",
        "ArrowLeft","ArrowRight","ArrowUp","ArrowDown","ShiftLeft","ShiftRight","ControlLeft","ControlRight","AltLeft","AltRight","MetaLeft","MetaRight",
        "Minus","Equal","BracketLeft","BracketRight","Backslash","Semicolon","Quote","Backquote","Comma","Period","Slash","CapsLock",
        "Numpad0","Numpad1","Numpad2","Numpad3","Numpad4","Numpad5","Numpad6","Numpad7","Numpad8","Numpad9","NumpadAdd","NumpadSubtract","NumpadMultiply","NumpadDivide","NumpadDecimal","NumpadEnter"};
    return other.count(c)!=0;
}
std::vector<std::string> controls(const InputBinding& b) {
    switch (b.source) {
        case InputSource::Key: return {"key:"+b.code};
        case InputSource::KeyAxis: return {"key:"+b.negative,"key:"+b.positive};
        case InputSource::KeyVector: return {"key:"+b.left,"key:"+b.right,"key:"+b.up,"key:"+b.down};
        case InputSource::MouseButton: case InputSource::PointerDrag: return {"mouse:"+std::to_string(b.button)};
        case InputSource::Programmatic: return {"source:"+b.name};
        case InputSource::Wheel: return {"wheel"};
        case InputSource::PointerPosition: case InputSource::PointerDelta: return {"pointer"};
        default: return {};
    }
}
bool touchSource(InputSource s) { return s==InputSource::TouchButton || s==InputSource::TouchDrag || s==InputSource::TouchStick; }
void validate(const InputBinding& b) {
    require(!b.id.empty(),"A stable binding id is required");
    require(size_t(b.source)<sources.size(),"Unknown binding source");
    require(b.modifiers<=15,"Invalid modifiers");
    require(size_t(b.component)<=2,"Invalid component");
    require(b.button>=0 && b.button<=31,"Invalid mouse button");
    for (const auto& c : controls(b)) if (c.substr(0,4)=="key:") require(physicalKey(c.substr(4)),"Unsupported physical key: "+c.substr(4));
    if (b.source==InputSource::Programmatic) require(!b.name.empty(),"Programmatic binding needs a name");
    if (touchSource(b.source)) {
        require(b.coordinateSpace=="port","Touch bounds must use port coordinates");
        require(std::isfinite(b.bounds.left) && std::isfinite(b.bounds.right) && std::isfinite(b.bounds.top) && std::isfinite(b.bounds.bottom)
            && b.bounds.right>b.bounds.left && b.bounds.bottom>b.bounds.top,"Invalid touch bounds");
        require(std::isfinite(b.radius) && b.radius>0,"Invalid touch stick radius");
    }
}
Json bindingJson(const InputBinding& b) {
    Json result = {{"id",b.id},{"source",sources.at(size_t(b.source))},{"code",b.code},{"negative",b.negative},{"positive",b.positive},
        {"left",b.left},{"right",b.right},{"up",b.up},{"down",b.down},{"name",b.name},{"button",b.button},{"modifiers",b.modifiers},
        {"normalize",b.normalize},{"share",b.share},{"bounds",{{"left",b.bounds.left},{"top",b.bounds.top},{"right",b.bounds.right},{"bottom",b.bounds.bottom}}},
        {"coordinateSpace",b.coordinateSpace},{"radius",b.radius}};
    if(b.component!=InputComponent::Default)result["component"]=b.component==InputComponent::X?"x":"y";
    return result;
}
InputBinding parseBinding(const Json& j) {
    require(j.is_object(),"Expected a binding descriptor"); InputBinding b;
    b.id=j.at("id").get<std::string>(); b.source=InputSource(choice(sources,j.at("source").get<std::string>()));
    b.code=j.value("code",""); b.negative=j.value("negative",""); b.positive=j.value("positive","");
    b.left=j.value("left",""); b.right=j.value("right",""); b.up=j.value("up",""); b.down=j.value("down",""); b.name=j.value("name","");
    if (j.contains("button") && j["button"].is_string()) b.button=int(choice({"left","right","middle"},j["button"].get<std::string>()));
    else {if(j.contains("button"))require(j["button"].is_number_integer(),"Button must be an integer");b.button=j.value("button",0);}
    if(j.contains("modifiers"))require(j["modifiers"].is_number_integer() && j["modifiers"]>=0 && j["modifiers"]<=15,"Invalid modifier mask");
    b.modifiers=j.value("modifiers",0u); b.normalize=j.value("normalize",false); b.share=j.value("share",false);
    if(j.contains("component"))b.component=InputComponent(choice({"x","y"},j["component"].get<std::string>())+1);
    b.coordinateSpace=j.value("coordinateSpace","port"); b.radius=j.value("radius",50.0);
    if (j.contains("bounds")) { const auto& r=j["bounds"]; b.bounds={r.at("left"),r.at("top"),r.at("right"),r.at("bottom")}; }
    validate(b); return b;
}
Json stateJson(const InputActionState& s) { return {{"held",s.held},{"pressed",s.pressed},{"released",s.released},{"value",s.value},
    {"vector",{{"x",s.vector.x},{"y",s.vector.y}}},{"cancellationReason",s.cancellationReason}}; }
Json vectorJson(InputVector v) {return {{"x",v.x},{"y",v.y}};}
InputVector readVector(const Json& j) {InputVector v{j.at("x").get<double>(),j.at("y").get<double>()};require(std::isfinite(v.x)&&std::isfinite(v.y),"Nonfinite recording vector");return v;}
uint64_t readContact(const Json& j) {
    if(j.is_number_unsigned() || (j.is_number_integer() && j>=0))return j.get<uint64_t>();
    require(j.is_string(),"Invalid recorded contact ID");auto text=j.get<std::string>();
    require(!text.empty() && text.find_first_not_of("0123456789")==std::string::npos,"Invalid recorded contact ID");
    size_t end=0;auto id=std::stoull(text,&end);require(end==text.size(),"Invalid recorded contact ID");return id;
}
Json sampleJson(const InputSample& s) {
    Json contact=s.contact<=9007199254740991ULL?Json(s.contact):Json(std::to_string(s.contact));
    return {{"kind",sampleKinds.at(size_t(s.kind))},{"code",s.code},{"name",s.name},{"displayLabel",s.displayLabel},
        {"coordinateSpace",s.coordinateSpace},{"down",s.down},{"modifiers",s.modifiers},{"button",s.button},{"contact",contact},{"x",s.x},{"y",s.y}};
}
InputSample readSample(const Json& j) {
    InputSample s;s.kind=InputSample::Kind(choice(sampleKinds,j.at("kind").get<std::string>()));
    s.code=j.value("code","");s.name=j.value("name","");s.displayLabel=j.value("displayLabel","");s.coordinateSpace=j.value("coordinateSpace","port");
    s.down=j.value("down",false);s.x=j.value("x",0.0);s.y=j.value("y",0.0);
    if(j.contains("modifiers"))require(j["modifiers"].is_number_integer() && j["modifiers"]>=0 && j["modifiers"]<=15,"Invalid recorded modifiers");
    s.modifiers=j.value("modifiers",0u);
    if(j.contains("button"))require(j["button"].is_number_integer(),"Invalid recorded button");s.button=j.value("button",0);
    if(j.contains("contact"))s.contact=readContact(j["contact"]);
    require(std::isfinite(s.x)&&std::isfinite(s.y),"Nonfinite recorded sample");
    if(s.kind==InputSample::Kind::Key)require(physicalKey(s.code),"Unsupported recorded physical key");
    if(s.kind==InputSample::Kind::MouseButton)require(s.button>=0&&s.button<=31,"Invalid recorded mouse button");
    if(s.kind==InputSample::Kind::Programmatic)require(!s.name.empty(),"Invalid recorded programmatic source");
    return s;
}
InputActionState readState(const Json& j) {
    InputActionState s;s.held=j.at("held").get<bool>();s.pressed=j.at("pressed").get<bool>();s.released=j.at("released").get<bool>();
    s.value=j.at("value").get<double>();s.vector=readVector(j.at("vector"));s.cancellationReason=j.at("cancellationReason").get<std::string>();
    require(std::isfinite(s.value) && s.value==s.vector.x && s.held==(s.vector.x!=0||s.vector.y!=0),"Invalid recorded action state");return s;
}
Json contactMapJson(const std::map<uint64_t,InputVector>& contacts) {
    Json j=Json::object();for(const auto& contact:contacts)j[std::to_string(contact.first)]=vectorJson(contact.second);return j;
}
std::map<uint64_t,InputVector> readContacts(const Json& j) {
    require(j.is_object(),"Invalid recorded contacts");std::map<uint64_t,InputVector> contacts;
    for(auto i=j.begin();i!=j.end();++i)require(contacts.emplace(readContact(i.key()),readVector(i.value())).second,"Duplicate recorded contact");return contacts;
}
void validateRecordedEvent(const Json& event) {
    require(event.is_object() && event.size()==1,"Invalid recorded event");
    if(event.contains("sample"))readSample(event["sample"]);
    else if(event.contains("cancel"))require(event["cancel"].is_string(),"Invalid recorded cancellation");
    else if(event.contains("captureStatus"))choice({"cancelled","timeout"},event["captureStatus"].get<std::string>());
    else throw std::invalid_argument("Unknown recorded event");
}

}
struct InputManager::Impl {
    struct Slot {
        InputBinding shipped, replacement;
        bool overridden=false, unbound=false;
        std::map<uint64_t,InputVector> contacts, origins;
        InputVector delta;
        const InputBinding* binding() const { return unbound?nullptr:(overridden?&replacement:&shipped); }
    };
    struct Action { InputActionHandle handle; InputActionType type; InputVectorMode mode; InputActionState state; std::map<std::string,Slot> slots; };
    struct Context { std::map<std::string,Action> actions; std::set<std::string> rearm; };
    struct Layer { std::string name; bool modal; };
    std::map<std::string,Context> contexts;
    std::vector<Layer> stack;
    std::map<std::string,InputVector> values;
    std::map<uint64_t,InputVector> touchOrigins;
    InputVector pointer;
    bool hasPointer=false;
    std::map<std::string,std::string> labels;
    unsigned modifiers=0;
    InputActionHandle next=1;
    bool recording=false, replaying=false, injecting=false;
    Json recordingHeader, recordedFrames=Json::array(), pendingEvents=Json::array(), replayFrames=Json::array();
    std::chrono::steady_clock::time_point recordingBoundary;
    InputReplayStatus replayStatus;
    std::set<std::string> liveDown;
    std::map<std::string,Context> liveContexts;
    std::vector<Layer> liveStack;
    std::map<std::string,std::string> liveLabels;

    InputCaptureOptions captureOptions;
    InputCaptureResult capture;
    std::set<std::string> captureIgnore;
    InputVector captureOrigin;
    bool captureHasOrigin=false;
    std::chrono::steady_clock::time_point deadline;
    std::set<std::string> downControls() const {
        std::set<std::string> result;
        for(const auto& v:values) if(v.second.x!=0 || v.second.y!=0) result.insert(v.first);
        return result;
    }
    Context& context(const std::string& name) { auto i=contexts.find(name); require(i!=contexts.end(),"Unknown context: "+name); return i->second; }
    Action& action(const std::string& c,const std::string& a) { auto& ctx=context(c); auto i=ctx.actions.find(a); require(i!=ctx.actions.end(),"Unknown action: "+a); return i->second; }
    Slot& slot(const std::string& c,const std::string& a,const std::string& s) { auto& act=action(c,a); auto i=act.slots.find(s); require(i!=act.slots.end(),"Unknown binding slot: "+s); return i->second; }

    Json configurationJson() const {
        Json result={{"contexts",Json::object()},{"stack",Json::array()}};
        for(const auto& c:contexts)for(const auto& a:c.second.actions) {
            Json slots=Json::object();for(const auto& slot:a.second.slots) {
                Json definition={{"default",bindingJson(slot.second.shipped)}};
                if(slot.second.overridden)definition["override"]=slot.second.unbound?Json(nullptr):bindingJson(slot.second.replacement);
                slots[slot.first]=definition;
            }
            result["contexts"][c.first][a.first]={{"type",types.at(size_t(a.second.type))},{"mode",modes.at(size_t(a.second.mode))},{"slots",slots}};
        }
        // Empty contexts are also part of the stack configuration.
        for(const auto& c:contexts)if(!result["contexts"].contains(c.first))result["contexts"][c.first]=Json::object();
        for(const auto& l:stack)result["stack"].push_back({{"context",l.name},{"modal",l.modal}});
        return result;
    }
    Json runtimeJson() const {
        Json state={{"values",Json::object()},{"pointer",vectorJson(pointer)},{"hasPointer",hasPointer},{"modifiers",modifiers},
            {"touchOrigins",contactMapJson(touchOrigins)},{"labels",labels},{"contexts",Json::object()},
            {"capture",{{"status",capture.status},{"binding",capture.status=="candidate"?bindingJson(capture.binding):Json(nullptr)}}}};
        for(const auto& v:values)state["values"][v.first]=vectorJson(v.second);
        for(const auto& c:contexts) {
            Json actions=Json::object();for(const auto& a:c.second.actions) {
                Json slots=Json::object();for(const auto& slot:a.second.slots)slots[slot.first]={{"contacts",contactMapJson(slot.second.contacts)},
                    {"origins",contactMapJson(slot.second.origins)},{"delta",vectorJson(slot.second.delta)}};
                actions[a.first]={{"state",stateJson(a.second.state)},{"slots",slots}};
            }
            state["contexts"][c.first]={{"rearm",c.second.rearm},{"actions",actions}};
        }
        return state;
    }
    void loadConfiguration(const Json& config) {
        require(config.at("contexts").is_object() && config.at("stack").is_array(),"Invalid recording configuration");
        for(auto c=config["contexts"].begin();c!=config["contexts"].end();++c) {
            auto& ctx=context(c.key());require(c.value().is_object(),"Invalid recorded context");
            // Extra actions from a newer game version keep their handles but contribute nothing during replay.
            for(auto& action:ctx.actions)action.second.slots.clear();
            for(auto a=c.value().begin();a!=c.value().end();++a) {
                auto& target=action(c.key(),a.key());auto type=InputActionType(choice(types,a.value().at("type").get<std::string>()));
                require(target.type==type,"Recorded action type differs: "+c.key()+"/"+a.key());
                target.mode=InputVectorMode(choice(modes,a.value().at("mode").get<std::string>()));
                const auto& slots=a.value().at("slots");require(slots.is_object(),"Invalid recorded binding slots");
                for(auto slot=slots.begin();slot!=slots.end();++slot) {
                    Slot value;value.shipped=parseBinding(slot.value().at("default"));require(value.shipped.id==slot.key(),"Recorded slot ID mismatch");
                    if(slot.value().contains("override")){value.overridden=true;value.unbound=slot.value()["override"].is_null();
                        if(!value.unbound){value.replacement=parseBinding(slot.value()["override"]);require(value.replacement.id==slot.key(),"Recorded override ID mismatch");}}
                    target.slots.emplace(slot.key(),value);
                }
            }
        }
        stack.clear();std::set<std::string> seen;
        for(const auto& layer:config["stack"]){auto name=layer.at("context").get<std::string>();context(name);require(seen.insert(name).second,"Duplicate recorded context layer");stack.push_back({name,layer.at("modal").get<bool>()});}
    }
    void loadRuntime(const Json& state) {
        values.clear();require(state.at("values").is_object(),"Invalid recorded controls");
        for(auto v=state["values"].begin();v!=state["values"].end();++v)values[v.key()]=readVector(v.value());
        pointer=readVector(state.at("pointer"));hasPointer=state.at("hasPointer").get<bool>();
        require(state.at("modifiers").is_number_integer() && state["modifiers"]>=0 && state["modifiers"]<=15,"Invalid initial modifiers");modifiers=state["modifiers"].get<unsigned>();
        touchOrigins=readContacts(state.at("touchOrigins"));labels=state.at("labels").get<std::map<std::string,std::string>>();
        for(auto& c:contexts){c.second.rearm.clear();for(auto& a:c.second.actions){a.second.state={};for(auto& slot:a.second.slots){slot.second.contacts.clear();slot.second.origins.clear();slot.second.delta={};}}}
        require(state.at("contexts").is_object(),"Invalid initial contexts");
        for(auto c=state["contexts"].begin();c!=state["contexts"].end();++c) {
            auto& ctx=context(c.key());ctx.rearm=c.value().at("rearm").get<std::set<std::string>>();
            const auto& actions=c.value().at("actions");require(actions.is_object(),"Invalid initial actions");
            for(auto a=actions.begin();a!=actions.end();++a) {
                auto& target=action(c.key(),a.key());target.state=readState(a.value().at("state"));
                const auto& slots=a.value().at("slots");require(slots.is_object() && slots.size()==target.slots.size(),"Invalid initial slots");
                for(auto slot=slots.begin();slot!=slots.end();++slot) {
                    auto& targetSlot=this->slot(c.key(),a.key(),slot.key());targetSlot.contacts=readContacts(slot.value().at("contacts"));targetSlot.origins=readContacts(slot.value().at("origins"));
                    targetSlot.delta=readVector(slot.value().at("delta"));require(targetSlot.contacts.size()==targetSlot.origins.size(),"Invalid initial contact origins");
                    for(const auto& contact:targetSlot.contacts)require(targetSlot.origins.count(contact.first)!=0,"Missing initial contact origin");
                }
            }
        }
        capture.status=state.at("capture").at("status").get<std::string>();choice({"idle","candidate","cancelled","timeout"},capture.status);
        if(capture.status=="candidate")capture.binding=parseBinding(state["capture"].at("binding"));
    }
    void trackLive(const InputSample& sample) {
        std::string control;bool down=false;
        switch(sample.kind) {
            case InputSample::Kind::Key:control="key:"+sample.code;down=sample.down;break;
            case InputSample::Kind::MouseButton:control="mouse:"+std::to_string(sample.button);down=sample.down;break;
            case InputSample::Kind::Programmatic:control="source:"+sample.name;down=sample.x!=0||sample.y!=0;break;
            case InputSample::Kind::TouchBegin:control="touch:"+std::to_string(sample.contact);down=true;break;
            case InputSample::Kind::TouchEnd:case InputSample::Kind::TouchCancel:control="touch:"+std::to_string(sample.contact);break;
            default:return;
        }
        if(down)liveDown.insert(control);else liveDown.erase(control);
    }
    double recordingSeconds() const {return std::chrono::duration<double>(std::chrono::steady_clock::now()-recordingBoundary).count();}
    void recordBoundary(double seconds) {
        recordedFrames.push_back({{"deltaSeconds",seconds<0?recordingSeconds():seconds},{"events",pendingEvents}});
        pendingEvents=Json::array();recordingBoundary=std::chrono::steady_clock::now();
    }
    void transition(Action& a, InputVector v,const std::string& reason="") {
        bool active=v.x!=0 || v.y!=0;
        if(active && !a.state.held) a.state.pressed=true;
        if(!active && a.state.held) { a.state.released=true; a.state.cancellationReason=reason;if(!reason.empty())a.state.pressed=false; }
        a.state.held=active; a.state.value=v.x; a.state.vector=v;
    }
    void resolve(const std::string& reason="") {
        std::set<std::string> claimed; std::set<std::string> activeContexts;
        bool blocked=capture.status=="waiting";
        for(auto layer=stack.rbegin();layer!=stack.rend();++layer) {
            activeContexts.insert(layer->name); auto& ctx=contexts.at(layer->name);
            std::set<std::string> own;
            for(auto& entry:ctx.actions) {
                auto& a=entry.second; InputVector sum;
                for(auto& slotEntry:a.slots) {
                    auto& slot=slotEntry.second; const auto* b=slot.binding(); if(!b) continue;
                    auto cs=controls(*b);
                    if(touchSource(b->source)) {
                        for(const auto& contact:touchOrigins)if(contact.second.x>=b->bounds.left && contact.second.x<b->bounds.right && contact.second.y>=b->bounds.top && contact.second.y<b->bounds.bottom && !b->share)
                            own.insert("touch:"+std::to_string(contact.first));
                        for(auto contact=slot.contacts.begin();contact!=slot.contacts.end();) {
                            auto control="touch:"+std::to_string(contact->first);
                            bool denied=blocked || (!b->share && claimed.count(control));
                            if(denied)ctx.rearm.insert(control);
                            if(denied || ctx.rearm.count(control)){slot.origins.erase(contact->first);contact=slot.contacts.erase(contact);slot.delta={};}
                            else ++contact;
                        }
                    }
                    auto usable=[&](const std::string& c) {
                        bool denied=blocked || (!b->share && claimed.count(c));
                        if(denied && values.count(c) && (values[c].x!=0 || values[c].y!=0)) ctx.rearm.insert(c);
                        return !denied && !ctx.rearm.count(c);
                    };
                    auto val=[&](const std::string& c) { return usable(c)?values[c].x:0.0; };
                    bool available=!blocked;
                    for(const auto& c:cs) { if(!usable(c)) available=false; if(!b->share && (modifiers & b->modifiers)==b->modifiers) own.insert(c); }
                    if(blocked) { slot.contacts.clear(); slot.origins.clear(); slot.delta={}; }
                    InputVector v;
                    if (!available && (b->source==InputSource::Wheel || b->source==InputSource::PointerDelta || b->source==InputSource::PointerDrag || b->source==InputSource::TouchDrag)) slot.delta={};
                    if ((modifiers & b->modifiers)==b->modifiers) {
                        switch(b->source) {
                            case InputSource::Key: case InputSource::MouseButton: v.x=val(cs[0]); break;
                            case InputSource::KeyAxis: v.x=val(cs[1])-val(cs[0]); break;
                            case InputSource::KeyVector: v={val(cs[1])-val(cs[0]),val(cs[3])-val(cs[2])}; break;
                            case InputSource::Programmatic: if(available) v=values[cs[0]]; break;
                            case InputSource::PointerPosition: if(available && hasPointer) v=pointer; break;
                            case InputSource::Wheel: case InputSource::PointerDelta: case InputSource::PointerDrag:
                            case InputSource::TouchDrag: if(available) v=slot.delta; break;
                            case InputSource::TouchButton: if(available) v.x=slot.contacts.empty()?0:1; break;
                            case InputSource::TouchStick:
                                if(available && !slot.contacts.empty()) { auto contact=slot.contacts.begin(); auto o=slot.origins.at(contact->first);
                                    v={(contact->second.x-o.x)/b->radius,(contact->second.y-o.y)/b->radius};
                                    double len=std::hypot(v.x,v.y); if(len>1) {v.x/=len;v.y/=len;} }
                                break;
                        }
                    }
                    if(b->normalize && b->source==InputSource::KeyVector) { double len=std::hypot(v.x,v.y); if(len>1) {v.x/=len;v.y/=len;} }
                    if(a.type==InputActionType::Axis) {
                        if(b->component==InputComponent::Y || (b->component==InputComponent::Default && b->source==InputSource::Wheel)) v.x=v.y;
                        v.y=0; // Axis edges and held state depend only on the selected scalar.
                    }
                    if(a.type==InputActionType::Button) { if(v.x!=0 || v.y!=0) sum.x=1; }
                    else { sum.x+=v.x; sum.y+=v.y; }
                }
                if(a.type==InputActionType::Axis && a.mode==InputVectorMode::Direction) sum.x=std::max(-1.0,std::min(1.0,sum.x));

                if(blocked && !reason.empty()) {a.state.pressed=false;if(a.state.released)a.state.cancellationReason=reason;}
                transition(a,sum,reason);
            }
            claimed.insert(own.begin(),own.end()); if(layer->modal) blocked=true;
        }
        for(auto& c:contexts) if(!activeContexts.count(c.first)) for(auto& a:c.second.actions) {
            if(reason=="contextChanged"){a.second.state.pressed=false;if(a.second.state.released)a.second.state.cancellationReason=reason;}
            transition(a.second,{},reason);
        }
    }
    void rearmAction(const std::string& contextName, const std::string& actionName, const std::string& reason="bindingChanged") {
        auto& ctx=context(contextName); auto& act=action(contextName,actionName); auto down=downControls();
        for(auto& entry:act.slots) {
            auto& slot=entry.second; const auto* b=slot.binding();
            if(b) for(const auto& control:controls(*b)) if(down.count(control))ctx.rearm.insert(control);
            for(const auto& contact:slot.contacts)ctx.rearm.insert("touch:"+std::to_string(contact.first));
            slot.contacts.clear();slot.origins.clear();slot.delta={};
        }
        act.state.pressed=false;if(act.state.released)act.state.cancellationReason=reason;transition(act,{},reason);
    }
    void rearmAll() { auto down=downControls(); for(auto& c:contexts) {
        c.second.rearm.insert(down.begin(),down.end());
        for(auto& a:c.second.actions) {a.second.state.pressed=false;for(auto& s:a.second.slots) { s.second.contacts.clear();s.second.origins.clear();s.second.delta={}; }}
    } }
};
InputActionState InputSnapshot::state(InputActionHandle h) const { auto i=states.find(h); return i==states.end()?InputActionState():i->second; }
InputActionState InputSnapshot::state(const std::string& n) const {auto i=names.find(n);return i==names.end()?InputActionState():state(i->second);}
InputManager::InputManager():impl(new Impl) {}
InputManager::~InputManager()=default;
InputManager* InputManager::getSingletonInstance() { static InputManager manager; return &manager; }
void InputManager::createContext(const std::string& n) {require(!n.empty() && !impl->contexts.count(n),"Duplicate or empty context");impl->contexts.emplace(n,Impl::Context());}
InputActionHandle InputManager::defineAction(const std::string& c,const std::string& n,InputActionType type,InputVectorMode mode) {
    require(!n.empty() && size_t(type)<types.size() && size_t(mode)<modes.size(),"Invalid action descriptor");
    auto& ctx=impl->context(c); require(!ctx.actions.count(n),"Duplicate action");
    Impl::Action a; a.handle=impl->next++;a.type=type;a.mode=mode;ctx.actions.emplace(n,a);return a.handle;
}
void InputManager::bind(const std::string& c,const std::string& a,const InputBinding& b) {
    validate(b);auto& act=impl->action(c,a);
    require(!act.slots.count(b.id),"Duplicate binding slot; use overrideBinding or updateBounds");
    Impl::Slot slot;slot.shipped=b;act.slots.emplace(b.id,slot); impl->rearmAction(c,a);impl->resolve("bindingChanged");
}
void InputManager::pushContext(const std::string& c,bool modal) {
    auto& ctx=impl->context(c);for(const auto& layer:impl->stack) require(layer.name!=c,"Context already on stack");
    ctx.rearm=impl->downControls();impl->stack.push_back({c,modal});impl->resolve("contextChanged");
}
void InputManager::popContext(const std::string& c) {
    auto& s=impl->stack;auto i=std::find_if(s.begin(),s.end(),[&](const Impl::Layer& l){return l.name==c;});require(i!=s.end(),"Context not on stack");
    s.erase(i);impl->resolve("contextChanged");
}
void InputManager::cancel(const std::string& reason) {
    if(impl->replaying && !impl->injecting)return;
    if(impl->recording)impl->pendingEvents.push_back({{"cancel",reason}});
    if(impl->capture.status=="waiting")impl->capture.status="cancelled";
    impl->rearmAll();for(auto& c:impl->contexts) for(auto& a:c.second.actions) {if(a.second.state.released)a.second.state.cancellationReason=reason;impl->transition(a.second,{},reason);}
    impl->values.clear();impl->touchOrigins.clear();impl->hasPointer=false;impl->modifiers=0;
}
void InputManager::feed(const InputSample& s) {
    require(std::isfinite(s.x)&&std::isfinite(s.y),"Input values must be finite");
    require(s.modifiers<=15,"Invalid modifier mask");
    require(size_t(s.kind)<=size_t(InputSample::Kind::FocusLost),"Invalid input sample kind");
    if(s.kind==InputSample::Kind::Key)require(physicalKey(s.code),"Unsupported physical key");
    if(s.kind==InputSample::Kind::MouseButton)require(s.button>=0&&s.button<=31,"Invalid button");
    if(s.kind==InputSample::Kind::Programmatic)require(!s.name.empty(),"Source needs a name");
    if(impl->replaying && !impl->injecting){impl->trackLive(s);return;}
    if(s.kind==InputSample::Kind::FocusLost){if(impl->recording)impl->pendingEvents.push_back({{"sample",sampleJson(s)}});cancel("focusLost");if(impl->capture.status=="waiting") cancelCapture();return;}
    captureResult();
    if(impl->recording)impl->pendingEvents.push_back({{"sample",sampleJson(s)}});
    auto& p=*impl; InputVector old=p.pointer; bool hadPointer=p.hasPointer;
    std::string control,device; bool trigger=false;
    if(s.kind==InputSample::Kind::Key) {require(physicalKey(s.code),"Unsupported physical key");control="key:"+s.code;device="keyboard";trigger=s.down && !p.values[control].x;p.values[control]={s.down?1.0:0.0,0};p.modifiers=s.modifiers;if(!s.displayLabel.empty())p.labels[s.code]=s.displayLabel;}
    if(s.kind==InputSample::Kind::MouseButton) {require(s.button>=0 && s.button<=31,"Invalid button");control="mouse:"+std::to_string(s.button);device="mouse";trigger=s.down && !p.values[control].x;p.values[control]={s.down?1.0:0.0,0};p.modifiers=s.modifiers;}
    if(s.kind==InputSample::Kind::Programmatic) {require(!s.name.empty(),"Source needs a name");control="source:"+s.name;device="programmatic";trigger=(s.x!=0||s.y!=0);p.values[control]={s.x,s.y};}
    if(s.kind==InputSample::Kind::Pointer || s.kind==InputSample::Kind::MouseButton) {p.pointer={s.x,s.y};p.hasPointer=true;}
    if(!control.empty() && p.values[control].x==0 && p.values[control].y==0) {for(auto& c:p.contexts)c.second.rearm.erase(control);p.captureIgnore.erase(control);}
    if(s.kind==InputSample::Kind::Pointer){device="mouse";
        if(!p.captureHasOrigin){p.captureOrigin={s.x,s.y};p.captureHasOrigin=true;}
        else trigger=std::hypot(s.x-p.captureOrigin.x,s.y-p.captureOrigin.y)>=p.captureOptions.movementThreshold;
    }
    if(s.kind==InputSample::Kind::Wheel){device="mouse";trigger=s.x!=0||s.y!=0;p.modifiers=s.modifiers;}
    if(s.kind==InputSample::Kind::TouchBegin){device="touch";control="touch:"+std::to_string(s.contact);trigger=true;
        if(!p.values.count(control))for(auto& c:p.contexts)c.second.rearm.erase(control);
        p.values[control]={1,0};p.touchOrigins[s.contact]={s.x,s.y};
    }
    if(s.kind==InputSample::Kind::TouchEnd || s.kind==InputSample::Kind::TouchCancel){control="touch:"+std::to_string(s.contact);p.values.erase(control);p.touchOrigins.erase(s.contact);p.captureIgnore.erase(control);for(auto& c:p.contexts)c.second.rearm.erase(control);}
    if(p.capture.status=="waiting") {
        if(trigger && !p.captureIgnore.count(control) && std::find(p.captureOptions.devices.begin(),p.captureOptions.devices.end(),device)!=p.captureOptions.devices.end()) {
            InputBinding b;b.id="captured";
            if(s.kind==InputSample::Kind::Key){b.source=InputSource::Key;b.code=s.code;b.modifiers=s.modifiers;}
            else if(s.kind==InputSample::Kind::MouseButton){b.source=InputSource::MouseButton;b.button=s.button;}
            else if(s.kind==InputSample::Kind::Programmatic){b.source=InputSource::Programmatic;b.name=s.name;}
            else if(s.kind==InputSample::Kind::Wheel)b.source=InputSource::Wheel;
            else if(s.kind==InputSample::Kind::TouchBegin){b.source=InputSource::TouchButton;b.bounds={s.x-24,s.y-24,s.x+24,s.y+24};}
            else b.source=InputSource::PointerDelta;
            p.capture.binding=b;p.capture.status="candidate";p.rearmAll();p.resolve("captureCompleted");
        }
        return;
    }
    // Route touch contacts before action evaluation. A region keeps its original contact until end/cancel.
    std::set<uint64_t> claimedTouches; bool blocked=false;
    for(auto l=p.stack.rbegin();l!=p.stack.rend();++l) {
        auto& ctx=p.contexts.at(l->name);std::set<uint64_t> own;
        for(auto& a:ctx.actions) for(auto& entry:a.second.slots) {
            auto& slot=entry.second;const auto* b=slot.binding();if(!b)continue;
            bool available=!blocked; for(const auto& c:controls(*b))if(ctx.rearm.count(c))available=false;
            if(touchSource(b->source)) {
                if(blocked || (!b->share && claimedTouches.count(s.contact))) {slot.contacts.erase(s.contact);slot.origins.erase(s.contact);}
                else if(s.kind==InputSample::Kind::TouchBegin && !ctx.rearm.count("touch:"+std::to_string(s.contact)) && s.coordinateSpace==b->coordinateSpace
                    && s.x>=b->bounds.left && s.x<b->bounds.right && s.y>=b->bounds.top && s.y<b->bounds.bottom) {
                    slot.contacts[s.contact]={s.x,s.y};slot.origins[s.contact]={s.x,s.y};
                } else if(s.kind==InputSample::Kind::TouchMove && slot.contacts.count(s.contact)) {
                    auto oldTouch=slot.contacts[s.contact];slot.contacts[s.contact]={s.x,s.y};
                    if(b->source==InputSource::TouchDrag){slot.delta.x+=s.x-oldTouch.x;slot.delta.y+=s.y-oldTouch.y;}
                } else if(s.kind==InputSample::Kind::TouchEnd || s.kind==InputSample::Kind::TouchCancel) {slot.contacts.erase(s.contact);slot.origins.erase(s.contact);if(s.kind==InputSample::Kind::TouchCancel)slot.delta={};}
                for(const auto& t:slot.contacts)if(!b->share)own.insert(t.first);
            }
            if(!available)continue;
            if(s.kind==InputSample::Kind::Wheel && b->source==InputSource::Wheel){slot.delta.x+=s.x;slot.delta.y+=s.y;}
            if(s.kind==InputSample::Kind::Pointer && hadPointer && (b->source==InputSource::PointerDelta ||
                (b->source==InputSource::PointerDrag && p.values["mouse:"+std::to_string(b->button)].x))) {slot.delta.x+=s.x-old.x;slot.delta.y+=s.y-old.y;}
        }
        claimedTouches.insert(own.begin(),own.end());if(l->modal)blocked=true;
    }
    p.resolve(s.kind==InputSample::Kind::TouchCancel?"touchCancelled":"");
}
InputSnapshot InputManager::advance(double deltaSeconds) {
    require(std::isfinite(deltaSeconds) && (deltaSeconds==-1 || deltaSeconds>=0),"Invalid input update duration");
    auto& p=*impl;
    if(p.replaying && p.replayStatus.frame==p.replayStatus.totalFrames)cancelReplay("replayEnded");
    if(p.replaying) {
        const auto& frame=p.replayFrames.at(size_t(p.replayStatus.frame));
        p.injecting=true;
        try {
            for(const auto& event:frame.at("events")) {
                if(event.contains("sample"))feed(readSample(event["sample"]));
                else if(event.contains("cancel"))cancel(event["cancel"].get<std::string>());
                else {p.capture.status=event["captureStatus"].get<std::string>();p.rearmAll();p.resolve(p.capture.status=="timeout"?"captureTimeout":"captureCancelled");}
            }
        }catch(...){p.injecting=false;cancelReplay("replayFailed");throw;}
        p.injecting=false;p.replayStatus.deltaSeconds=frame.at("deltaSeconds").get<double>();++p.replayStatus.frame;
    }
    captureResult();
    if(p.recording)p.recordBoundary(deltaSeconds);
    InputSnapshot snap;
    // Names resolve to the highest context; qualified context/action names are always available.
    for(const auto& l:p.stack)for(auto& entry:p.contexts.at(l.name).actions){snap.names[entry.first]=entry.second.handle;}
    for(auto& c:p.contexts)for(auto& entry:c.second.actions){auto& a=entry.second;snap.names[c.first+"/"+entry.first]=a.handle;snap.states[a.handle]=a.state;
        a.state.pressed=false;a.state.released=false;a.state.cancellationReason.clear();
        for(auto& slot:a.slots)slot.second.delta={};
    }
    // Clearing deltas is an update reset, never an input release edge.
    for(auto& c:p.contexts)for(auto& entry:c.second.actions)if(entry.second.mode==InputVectorMode::Delta){entry.second.state.value=0;entry.second.state.vector={};entry.second.state.held=false;}
    if(p.replaying && p.replayStatus.frame==p.replayStatus.totalFrames)p.replayStatus.finished=true;
    return snap;
}
void InputManager::beginRecording() {
    require(!impl->recording && !impl->replaying,"Input recording or replay is already active");
    require(impl->capture.status!="waiting","Finish input capture before beginning a recording");
    auto& p=*impl;p.recordingHeader={{"format","pdg-input-stream"},{"version",1},{"configuration",p.configurationJson()},{"initial",p.runtimeJson()}};
    p.recordedFrames=Json::array();p.pendingEvents=Json::array();p.recordingBoundary=std::chrono::steady_clock::now();p.recording=true;
}
bool InputManager::isRecording() const {return impl->recording;}
std::string InputManager::getRecording() const {
    require(impl->recordingHeader.is_object(),"No input recording has been started");
    auto result=impl->recordingHeader;result["frames"]=impl->recordedFrames;
    if(impl->recording && !impl->pendingEvents.empty())result["frames"].push_back({{"deltaSeconds",impl->recordingSeconds()},{"events",impl->pendingEvents}});
    return result.dump();
}
std::string InputManager::drainRecordedFrames() {
    require(impl->recording,"No active input recording");auto frames=impl->recordedFrames.dump();impl->recordedFrames=Json::array();return frames;
}
std::string InputManager::endRecording() {
    require(impl->recording,"No active input recording");if(!impl->pendingEvents.empty())impl->recordBoundary(-1);
    impl->recording=false;return getRecording();
}
void InputManager::beginReplay(const std::string& text) {
    require(!impl->recording && !impl->replaying,"Input recording or replay is already active");
    require(impl->capture.status!="waiting","Finish input capture before beginning replay");
    auto stream=Json::parse(text);
    require(stream.is_object() && stream.at("format")=="pdg-input-stream" && stream.at("version")==1 && stream.at("frames").is_array(),"Invalid input stream format or version");
    for(const auto& frame:stream["frames"]) {
        require(frame.is_object() && frame.at("deltaSeconds").is_number() && frame.at("events").is_array(),"Invalid recorded input frame");
        auto dt=frame["deltaSeconds"].get<double>();require(std::isfinite(dt)&&dt>=0,"Invalid recorded frame duration");
        for(const auto& event:frame["events"])validateRecordedEvent(event);
    }
    // Validate and prepare on a copy, preserving the live manager on all import failures.
    std::unique_ptr<Impl> candidate(new Impl(*impl));
    candidate->liveContexts=impl->contexts;candidate->liveStack=impl->stack;candidate->liveDown=impl->downControls();candidate->liveLabels=impl->labels;
    candidate->loadConfiguration(stream.at("configuration"));candidate->loadRuntime(stream.at("initial"));
    candidate->replayFrames=stream["frames"];candidate->replayStatus={};candidate->replayStatus.totalFrames=candidate->replayFrames.size();
    candidate->replaying=true;candidate->replayStatus.playing=true;candidate->injecting=false;
    impl.swap(candidate);
    if(impl->replayFrames.empty()){cancelReplay("replayEnded");impl->replayStatus.finished=true;}
}
void InputManager::cancelReplay(const std::string& reason) {
    auto& p=*impl;if(!p.replaying)return;p.replaying=false;p.replayStatus.playing=false;p.labels=p.liveLabels;if(p.capture.status=="waiting")p.capture.status="cancelled";cancel(reason);
    // Existing game action handles survive temporary replay binding replacement.
    for(const auto& c:p.liveContexts)for(const auto& a:c.second.actions) {
        auto& target=p.action(c.first,a.first);target.type=a.second.type;target.mode=a.second.mode;target.slots=a.second.slots;
        for(auto& slot:target.slots){slot.second.contacts.clear();slot.second.origins.clear();slot.second.delta={};}
    }
    p.stack=std::move(p.liveStack);
    for(auto& c:p.contexts)c.second.rearm=p.liveDown;
    p.liveContexts.clear();p.liveDown.clear();p.liveLabels.clear();p.replayFrames=Json::array();
}
InputReplayStatus InputManager::getReplayStatus() const {return impl->replayStatus;}
void InputManager::beginCapture(const InputCaptureOptions& options) {
    require(std::isfinite(options.timeoutSeconds)&&options.timeoutSeconds>0 && std::isfinite(options.movementThreshold)&&options.movementThreshold>0,"Invalid capture options");
    require(!options.devices.empty(),"Capture needs allowed devices");for(const auto& d:options.devices)choice({"keyboard","mouse","touch","programmatic"},d);
    auto& p=*impl;p.captureOptions=options;p.capture={};p.capture.status="waiting";p.captureIgnore=p.downControls();p.captureOrigin=p.pointer;p.captureHasOrigin=p.hasPointer;
    p.deadline=std::chrono::steady_clock::now()+std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::duration<double>(options.timeoutSeconds));
    p.rearmAll();p.resolve("captureStarted");
}
void InputManager::cancelCapture(){if(impl->capture.status=="waiting"){if(impl->recording)impl->pendingEvents.push_back({{"captureStatus","cancelled"}});impl->capture.status="cancelled";impl->rearmAll();impl->resolve("captureCancelled");}}
InputCaptureResult InputManager::captureResult(){if(!impl->replaying && impl->capture.status=="waiting" && std::chrono::steady_clock::now()>=impl->deadline){if(impl->recording)impl->pendingEvents.push_back({{"captureStatus","timeout"}});impl->capture.status="timeout";impl->rearmAll();impl->resolve("captureTimeout");}return impl->capture;}
std::vector<InputConflict> InputManager::conflicts(const InputBinding& b) const {
    validate(b);std::vector<InputConflict> result;auto cs=controls(b);
    for(const auto& c:impl->contexts) {
        for(const auto& a:c.second.actions) {
            for(const auto& s:a.second.slots){const auto* other=s.second.binding();if(!other)continue;
                auto os=controls(*other);bool match=false;for(const auto& control:cs)if(std::find(os.begin(),os.end(),control)!=os.end())match=true;
                if(touchSource(b.source)&&touchSource(other->source)&& b.bounds.left<other->bounds.right && b.bounds.right>other->bounds.left && b.bounds.top<other->bounds.bottom && b.bounds.bottom>other->bounds.top)match=true;
                if(match)result.push_back({c.first,a.first,s.first});
            }
        }
    }
    return result;
}
void InputManager::overrideBinding(const std::string& c,const std::string& a,const std::string& id,const InputBinding* b) {
    if(b){validate(*b);require(b->id==id,"Replacement id must match slot");}auto& slot=impl->slot(c,a,id);impl->rearmAction(c,a);slot.overridden=true;slot.unbound=!b;if(b)slot.replacement=*b;
    impl->rearmAction(c,a);impl->resolve("bindingChanged");
}
void InputManager::resetOverrides(const std::string& c,const std::string& a) {
    if(!c.empty()){impl->context(c);if(!a.empty())impl->action(c,a);}require(a.empty()||!c.empty(),"Action reset needs context");
    for(auto& ctx:impl->contexts)if(c.empty()||ctx.first==c)for(auto& act:ctx.second.actions)if(a.empty()||act.first==a) {
        bool changed=false;for(const auto& s:act.second.slots)changed=changed||s.second.overridden;
        if(!changed)continue;
        impl->rearmAction(ctx.first,act.first);
        for(auto& s:act.second.slots){s.second.overridden=false;s.second.unbound=false;}
        impl->rearmAction(ctx.first,act.first);
    }
    impl->resolve("bindingChanged");
}
std::string InputManager::exportOverrides() const {
    Json entries=Json::array();for(const auto& c:(impl->replaying?impl->liveContexts:impl->contexts))for(const auto& a:c.second.actions)for(const auto& s:a.second.slots)if(s.second.overridden)
        entries.push_back({{"context",c.first},{"action",a.first},{"slot",s.first},{"binding",s.second.unbound?Json(nullptr):bindingJson(s.second.replacement)}});
    return Json({{"version",1},{"overrides",entries}}).dump();
}
std::vector<std::string> InputManager::importOverrides(const std::string& text) {
    auto j=Json::parse(text);require(j.is_object()&&j.at("version")==1 && j.at("overrides").is_array(),"Invalid override document version or entries");
    struct Entry {std::string c,a,s;bool unbind;InputBinding b;};std::vector<Entry> entries;std::vector<std::string> unsupported;std::set<std::string> seen;
    for(const auto& e:j["overrides"]){Entry entry;entry.c=e.at("context").get<std::string>();entry.a=e.at("action").get<std::string>();entry.s=e.at("slot").get<std::string>();
        auto key=Json::array({entry.c,entry.a,entry.s}).dump();require(seen.insert(key).second,"Duplicate override slot");entry.unbind=e.at("binding").is_null();
        if(!entry.unbind){entry.b=parseBinding(e["binding"]);require(entry.b.id==entry.s,"Override binding id mismatch");}
        try{impl->slot(entry.c,entry.a,entry.s);entries.push_back(entry);}catch(const std::invalid_argument&){unsupported.push_back(key);}
    }
    // Validation finishes before any default or override changes.
    resetOverrides();for(const auto& e:entries)overrideBinding(e.c,e.a,e.s,e.unbind?nullptr:&e.b);return unsupported;
}
std::string InputManager::bindingLabel(const InputBinding& b) const {
    validate(b);std::string label;for(unsigned bit=1;bit<=8;bit*=2)if(b.modifiers&bit)label+=std::vector<std::string>{"Shift+","Ctrl+","Alt+","Meta+"}[bit==1?0:bit==2?1:bit==4?2:3];
    if(b.source==InputSource::Key)label+=impl->labels.count(b.code)?impl->labels.at(b.code):(b.code.substr(0,3)=="Key"?b.code.substr(3):b.code);
    else if(b.source==InputSource::KeyAxis)label+=b.negative+" / "+b.positive;
    else if(b.source==InputSource::KeyVector)label+=b.left+" / "+b.right+" / "+b.up+" / "+b.down;
    else if(b.source==InputSource::MouseButton || b.source==InputSource::PointerDrag)label+="Mouse "+std::to_string(b.button);
    else if(b.source==InputSource::Programmatic)label+=b.name;
    else label+=sources.at(size_t(b.source));return label;
}
void InputManager::updateBounds(const std::string& c,const std::string& a,const std::string& id,const InputBounds& bounds) {
    auto& slot=impl->slot(c,a,id);const auto* current=slot.binding();require(current && touchSource(current->source),"Bounds require an enabled touch binding");
    auto b=*current;b.bounds=bounds;validate(b);impl->rearmAction(c,a,"boundsChanged");
    if(slot.overridden)slot.replacement=b;else slot.shipped=b;impl->resolve("boundsChanged");
}
std::string InputManager::scriptCommand(const std::string& text) {
    try {
        auto j=Json::parse(text);auto op=j.at("op").get<std::string>();auto c=j.value("context","");auto a=j.value("action","");Json result=nullptr;
        if(op=="createContext")createContext(c);
        else if(op=="defineAction")result=defineAction(c,a,InputActionType(choice(types,j.at("type").get<std::string>())),InputVectorMode(choice(modes,j.value("mode","direction"))));
        else if(op=="bind")bind(c,a,parseBinding(j.at("binding")));
        else if(op=="pushContext")pushContext(c,j.value("modal",false));
        else if(op=="popContext")popContext(c);
        else if(op=="advance") {auto snap=advance(j.value("deltaSeconds",-1.0));result={{"names",snap.names},{"states",Json::object()}};for(const auto& state:snap.states)result["states"][std::to_string(state.first)]=stateJson(state.second);}
        else if(op=="feed") {InputSample s;auto kind=j.at("kind").get<std::string>();s.kind=InputSample::Kind(choice({"key","mouseButton","pointer","wheel","touchBegin","touchMove","touchEnd","touchCancel","programmatic","focusLost"},kind));
            s.code=j.value("code","");s.displayLabel=j.value("displayLabel","");s.name=j.value("name","");s.coordinateSpace=j.value("coordinateSpace","port");s.down=j.value("down",false);s.modifiers=j.value("modifiers",0u);s.button=j.value("button",0);s.contact=j.value("contact",uint64_t(0));s.x=j.value("x",0.0);s.y=j.value("y",0.0);feed(s);}
        else if(op=="cancel")cancel(j.value("reason","focusLost"));
        else if(op=="beginRecording")beginRecording();
        else if(op=="isRecording")result=isRecording();
        else if(op=="getRecording")result=Json::parse(getRecording());
        else if(op=="drainRecordedFrames")result=Json::parse(drainRecordedFrames());
        else if(op=="endRecording")result=Json::parse(endRecording());
        else if(op=="beginReplay")beginReplay(j.at("stream").dump());
        else if(op=="cancelReplay")cancelReplay(j.value("reason","replayCancelled"));
        else if(op=="getReplayStatus"){auto status=getReplayStatus();result={{"playing",status.playing},{"finished",status.finished},{"frame",status.frame},{"totalFrames",status.totalFrames},{"deltaSeconds",status.deltaSeconds}};}
        else if(op=="beginCapture") {InputCaptureOptions o;if(j.contains("devices"))o.devices=j["devices"].get<std::vector<std::string>>();o.timeoutSeconds=j.value("timeoutSeconds",10.0);o.movementThreshold=j.value("movementThreshold",12.0);beginCapture(o);}
        else if(op=="cancelCapture")cancelCapture();
        else if(op=="captureResult"){auto r=captureResult();result={{"status",r.status},{"binding",r.status=="candidate"?bindingJson(r.binding):Json(nullptr)}};}
        else if(op=="conflicts"){result=Json::array();for(const auto& conflict:conflicts(parseBinding(j.at("binding"))))result.push_back({{"context",conflict.context},{"action",conflict.action},{"slot",conflict.slot}});}
        else if(op=="overrideBinding"){auto id=j.at("slot").get<std::string>();if(j.at("binding").is_null())overrideBinding(c,a,id,nullptr);else {auto b=parseBinding(j["binding"]);overrideBinding(c,a,id,&b);}}
        else if(op=="resetOverrides")resetOverrides(c,a);
        else if(op=="exportOverrides")result=Json::parse(exportOverrides());
        else if(op=="importOverrides")result=importOverrides(j.at("data").dump());
        else if(op=="bindingLabel")result=bindingLabel(parseBinding(j.at("binding")));
        else if(op=="updateBounds"){const auto& r=j.at("bounds");updateBounds(c,a,j.at("slot").get<std::string>(),{r.at("left"),r.at("top"),r.at("right"),r.at("bottom")});}
        else throw std::invalid_argument("Unknown input command");
        return Json({{"result",result}}).dump();
    }catch(const std::exception& e){return Json({{"error",e.what()}}).dump();}
}
} // namespace pdg
