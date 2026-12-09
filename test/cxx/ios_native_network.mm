// Opt-in native C++ iOS simulator acceptance; see test/ios-native-network.
// The normal pdg target still uses test.cpp and does not link pdg-net.
#ifdef PDG_IOS_NATIVE_NETWORK_TEST
#import <UIKit/UIKit.h>
#include "pdg/net/network.h"
#include "pdg/sys/initializer.h"
#include "pdg/sys/serializable.h"
#include "pdg/sys/serializer.h"
#include "pdg/sys/deserializer.h"
#include <stdexcept>
#include <thread>
#include <unistd.h>

using namespace pdg;
using Clock = std::chrono::steady_clock;
namespace {
void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
struct NetworkTestMessage : Serializable<NetworkTestMessage> {
    uint8 one = 15; uint16 two = 99;
    uint32 getMyClassTag() const override { return 0x50444757; }
    uint32 getSerializedSize(ISerializer*) const override { return 3; }
    void serialize(ISerializer* s) const override { s->serialize_1u(one); s->serialize_2u(two); }
    void deserialize(IDeserializer* d) override { one = d->deserialize_1u(); two = d->deserialize_2u(); }
};
void sendMessages(NetConnection& peer) {
    peer.send(std::string("Unicode: héllo 🌍")); peer.sendJson("{\"score\":42}");
    std::vector<uint8_t> bytes{0,127,255};
    peer.send(bytes); peer.send(NetMessage::memBlock(std::vector<uint8_t>{112,100,103,0,127,255}));
    NetworkTestMessage object; peer.send(object);
    peer.sendDgram(std::string("reliable fallback")); peer.sendDgram(bytes); peer.sendDgram(object);
    bytes.assign(3,99); object.one = object.two = 0;
}
void checkMessage(const NetMessage& message, unsigned index) {
    switch (index) {
    case 0: check(message.type()==NetMessageType::String && message.text()=="Unicode: héllo 🌍", "UTF-8 round trip"); break;
    case 1: check(message.type()==NetMessageType::Json && message.text()=="{\"score\":42}", "JSON round trip"); break;
    case 2: case 6: check(message.type()==NetMessageType::Bytes && message.data()==std::vector<uint8_t>({0,127,255}), "owned bytes round trip"); break;
    case 3: check(message.type()==NetMessageType::MemBlock && message.data()==std::vector<uint8_t>({112,100,103,0,127,255}), "MemBlock round trip"); break;
    case 4: case 7: {
        auto object=std::dynamic_pointer_cast<NetworkTestMessage>(message.object());
        check(object && object->one==15 && object->two==99, "ISerializable factory round trip"); break;
    }
    case 5: check(message.type()==NetMessageType::String && message.text()=="reliable fallback", "sendDgram reliable fallback"); break;
    default: throw std::runtime_error("unexpected message");
    }
}
struct State {
    // Runtime must outlive the public client and connection objects.
    std::unique_ptr<NetRuntime> runtime;
    std::unique_ptr<NetClient> client;
    NetConnectionPtr connection;
    std::vector<NetMessage> retained;
    unsigned received=0, closes=0, background=0, resumed=0, canceledCallbacks=0;
    bool finished=false, next=false, lifecycle=false, readyForBackground=false, datagramSent=false;
    size_t index=0;
    Clock::time_point deadline;
    std::thread::id owner=std::this_thread::get_id();
    void affinity() { check(owner==std::this_thread::get_id() && [NSThread isMainThread], "callback thread affinity"); }
    void reset() {
        connection.reset(); client.reset(); runtime.reset(); retained.clear();
        received=closes=0; next=datagramSent=false;
    }
};
}

@interface PDGNativeNetworkAcceptance : NSObject {
    State state;
    NSArray* cases;
    NSMutableArray* passed;
    NSString* resultPath;
    NSTimer* timer;
}
- (void)start;
@end

@implementation PDGNativeNetworkAcceptance
- (void)write:(NSString*)phase error:(NSString*)error {
    NSMutableDictionary* result=[NSMutableDictionary dictionaryWithDictionary:@{
        @"phase":phase, @"passed":passed, @"pid":@(getpid()),
        @"backgroundEvents":@(state.background), @"foregroundReconnects":@(state.resumed)
    }];
    if (error) result[@"error"]=error;
    [[NSJSONSerialization dataWithJSONObject:result options:NSJSONWritingPrettyPrinted error:nil]
        writeToFile:resultPath atomically:YES];
    NSLog(@"PDG native network: %@ %@", phase, error ?: @"");
}
- (void)fail:(NSString*)error {
    state.finished=true; [timer invalidate];
    // Cancel operations before releasing captures retained by callbacks.
    state.reset(); [self write:@"failed" error:error];
}
- (void)beginCase {
    state.reset();
    NSDictionary* spec=cases[state.lifecycle ? 0 : state.index];
    state.runtime=std::make_unique<NetRuntime>();
    NetClientOptions options; options.noDatagram=![spec[@"datagrams"] boolValue];
    state.client=std::make_unique<NetClient>(*state.runtime,options);
    state.deadline=Clock::now()+std::chrono::seconds(15);
    NetConnectOptions endpoint;
    endpoint.host=[spec[@"host"] ?: @"127.0.0.1" UTF8String];
    endpoint.port=[spec[@"port"] unsignedShortValue];
    NSString* kind=spec[@"kind"];
    bool automatic=[spec[@"automatic"] boolValue];
    if (![kind isEqual:@"native"]) {
        std::string url=std::string([kind isEqual:@"wt"] ? "https" : [kind isEqual:@"ws"] ? "ws" : "wss")+
            "://127.0.0.1:"+std::to_string(endpoint.port)+"/pdg";
        if ([kind isEqual:@"wt"]) {
            endpoint.webTransportUrl=url;
            endpoint.transportPolicy=automatic ? NetTransportPolicy::Auto : NetTransportPolicy::WebTransportRequired;
            if (spec[@"fallbackPort"]) endpoint.webSocketUrl="wss://127.0.0.1:"+
                std::to_string([spec[@"fallbackPort"] unsignedShortValue])+"/pdg";
        } else {
            endpoint.webSocketUrl=url; endpoint.transportPolicy=NetTransportPolicy::WebSocketOnly;
        }
    }
    if (spec[@"ca"]) endpoint.tls.caFile=[[[NSBundle mainBundle] pathForResource:spec[@"ca"] ofType:@"pem"] UTF8String];
    endpoint.webTransportTimeout=std::chrono::milliseconds(700);
    state.client->onError([self,spec](const NetError& error) {
        state.affinity();
        check(spec[@"error"] && error.code==[spec[@"error"] UTF8String], (error.code+": "+error.message).c_str());
        state.next=true;
    }).connect(endpoint,[self,spec,kind](auto peer) {
        state.affinity(); check(!spec[@"error"], "rejected endpoint unexpectedly connected");
        state.connection=peer;
        auto expected=[spec[@"fallbackPort"] boolValue] ? NetTransport::WebSocket :
            [kind isEqual:@"native"] ? NetTransport::Native : [kind isEqual:@"wt"] ? NetTransport::WebTransport : NetTransport::WebSocket;
        check(peer->transport()==expected, "selected transport");
        check(peer->secure()==(![kind isEqual:@"native"] && ![kind isEqual:@"ws"]), "transport security");
        peer->onError([](const NetError& e) { throw std::runtime_error(e.code+": "+e.message); });
        peer->onClose([self] { state.affinity(); ++state.closes; check(state.closes==1,"duplicate close callback"); });
        peer->onMessage([self,spec](auto& connection,const auto& message,auto delivery) {
            state.affinity();
            bool recursive=false;
            try { state.runtime->poll(); } catch (const std::logic_error&) { recursive=true; }
            check(recursive,"recursive poll rejected");
            if ([spec[@"datagrams"] boolValue]) {
                if (message.text()=="ready") { check(delivery==NetDelivery::Reliable,"datagram readiness carrier"); return; }
                check(message.text()=="actual datagram" && delivery==NetDelivery::Unreliable,"actual unreliable datagram echo");
                state.retained.push_back(message); connection.close(false); state.next=true;
            } else {
                check(delivery==NetDelivery::Reliable,"reliable fallback carrier");
                checkMessage(message,state.received++); state.retained.push_back(message);
                if (state.received==8) {
                    if (state.lifecycle && !state.background) {
                        state.readyForBackground=true; [self write:@"await-background" error:nil];
                    } else {
                        connection.send(std::string("drain-before-close"));
                        connection.close(false); connection.close(false); state.next=true;
                    }
                }
            }
        });
        if ([spec[@"destroyRuntime"] boolValue]) return;
        if ([spec[@"datagrams"] boolValue]) peer->send(std::string("ready"));
        else sendMessages(*peer);
        // Established connections belong to the runtime after this client dies.
        // Release on the next tick, after connect() has unwound.
    },"interop");
    bool wrongThread=false;
    std::thread foreign([&] { try { state.runtime->poll(); } catch (const std::logic_error&) { wrongThread=true; } });
    foreign.join(); check(wrongThread,"foreign thread rejected");
}
- (void)tick:(NSTimer*)unused {
    if (state.finished) return;
    try {
        if (state.readyForBackground) return;
        check(Clock::now()<state.deadline,"iOS native networking case timeout");
        state.runtime->poll();
        if (state.connection) state.client.reset();
        NSDictionary* spec=cases[state.lifecycle ? 0 : state.index];
        if ([spec[@"destroyRuntime"] boolValue] && state.connection) {
            state.runtime.reset();
            check(state.closes==0,"runtime teardown suppresses established close callback");
            bool expired=false;
            try { state.connection->send(std::string("late")); } catch (const std::logic_error&) { expired=true; }
            check(expired,"retained connection is inert after runtime teardown"); state.next=true;
        }
        if ([spec[@"datagrams"] boolValue] && state.connection && state.connection->hasDgram() && !state.datagramSent) {
            state.datagramSent=true; state.connection->sendDgram(std::string("actual datagram"));
        }
        if (!state.next) return;
        if (!spec[@"error"] && ![spec[@"destroyRuntime"] boolValue]) {
            if (state.closes!=1) return; // close(false) must finish draining.
            for (unsigned i=0;i<state.retained.size() && ![spec[@"datagrams"] boolValue];++i) checkMessage(state.retained[i],i);
        }
        if (state.lifecycle) {
            ++state.resumed; [passed addObject:@"background-close-foreground-reconnect"];
            state.finished=true; [timer invalidate]; state.reset(); [self write:@"passed" error:nil];
        } else {
            [passed addObject:spec[@"name"]]; [self write:@"running" error:nil];
            if (++state.index==[cases count]) { state.lifecycle=true; }
            [self beginCase];
        }
    } catch (const NetError& e) { [self fail:@((e.code+": "+e.message).c_str())]; }
      catch (const std::exception& e) { [self fail:@(e.what())]; }
}
- (void)background:(NSNotification*)notification {
    if (state.finished) return;
    try {
        state.affinity(); check(state.readyForBackground,"unexpected background before lifecycle check");
        ++state.background; state.connection->close(true); state.runtime->poll();
        check(state.closes==1,"background closes exactly once");
        // The C++ API leaves UIKit policy to its caller. This app closes on
        // background and recreates its runtime when it becomes active.
        state.reset(); [self write:@"backgrounded" error:nil];
    } catch (const std::exception& e) { [self fail:@(e.what())]; }
}
- (void)active:(NSNotification*)notification {
    if (state.finished || !state.background || !state.readyForBackground) return;
    try { state.readyForBackground=false; [self beginCase]; }
    catch (const std::exception& e) { [self fail:@(e.what())]; }
}
- (void)start {
    passed=[[NSMutableArray alloc] init];
    NSString* documents=NSSearchPathForDirectoriesInDomains(NSDocumentDirectory,NSUserDomainMask,YES)[0];
    resultPath=[[documents stringByAppendingPathComponent:@"native-network-result.json"] copy];
    try {
        NSData* data=[NSData dataWithContentsOfFile:[[NSBundle mainBundle] pathForResource:@"network-config" ofType:@"json"]];
        cases=[[NSJSONSerialization JSONObjectWithData:data options:0 error:nil] retain];
        check([cases count]>0,"missing network case configuration");
        IDeserializer::registerClass<NetworkTestMessage>();
        // Pending DNS/connect cancellation and runtime destruction suppress callbacks.
        {
            NetRuntime runtime;
            auto client=std::make_unique<NetClient>(runtime);
            NetConnectOptions endpoint; endpoint.host="localhost"; endpoint.port=[cases[0][@"port"] unsignedShortValue];
            client->onError([self](const auto&) { ++state.canceledCallbacks; })
                .connect(endpoint,[self](auto) { ++state.canceledCallbacks; });
            client.reset();
            for (unsigned i=0;i<30;++i) { runtime.poll(); std::this_thread::sleep_for(std::chrono::milliseconds(1)); }
            check(state.canceledCallbacks==0,"pending client destruction suppresses callbacks");
            auto pending=std::make_unique<NetRuntime>(); NetClient pendingClient(*pending);
            pendingClient.connect(endpoint,[self](auto) { ++state.canceledCallbacks; });
            pending.reset();
            check(state.canceledCallbacks==0,"runtime destruction suppresses callbacks");
        }
        [passed addObject:@"pending-client-and-runtime-cancellation"];
        [[NSNotificationCenter defaultCenter] addObserver:self selector:@selector(background:) name:UIApplicationDidEnterBackgroundNotification object:nil];
        [[NSNotificationCenter defaultCenter] addObserver:self selector:@selector(active:) name:UIApplicationDidBecomeActiveNotification object:nil];
        [self beginCase];
        timer=[NSTimer scheduledTimerWithTimeInterval:0.005 target:self selector:@selector(tick:) userInfo:nil repeats:YES];
        [self write:@"running" error:nil];
    } catch (const std::exception& e) { [self fail:@(e.what())]; }
}
@end

namespace pdg {
bool Initializer::allowHorizontalOrientation() noexcept { return true; }
bool Initializer::allowVerticalOrientation() noexcept { return false; }
const char* Initializer::getAppName(bool) noexcept { return "Native C++ networking acceptance"; }
const char* Initializer::getMainResourceFileName() noexcept { return nullptr; }
bool Initializer::getGraphicsEnvironmentDimensions(Rect,Rect,long& width,long& height,uint8& depth) noexcept {
    width=640; height=480; depth=32; return false;
}
bool Initializer::installGlobalHandlers() noexcept {
    dispatch_async(dispatch_get_main_queue(), ^{ [[[PDGNativeNetworkAcceptance alloc] init] start]; });
    return true;
}
}
#endif
