#include "test-clock.h"
// Exercise macOS sound ownership/list mutation without requiring an audio device.
#include "macosx/sound-macosx.h"
#include "macosx/sound-mgr-macosx.h"
#include "pdg/sys/initializer.h"
#include "pdg/sys/os.h"
#include "pdg/sys/soundgroup.h"
#include "pdg/sys/soundemitter.h"
#include "pdg/sys/scene.h"
#include "pdg/sys/sprite.h"
#include "pdg/sys/particle.h"
#include "pdg/sys/spritelayer.h"
#include <chrono>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <utility>

namespace {
int checks = 0;
void expect(bool condition, const char* message) {
    ++checks;
    if (!condition) throw std::runtime_error(message);
}
struct Manager : pdg::SoundManagerMac {
    size_t active() const { return mSounds.size(); }
};
struct Sound : pdg::SoundMac {
    using pdg::Sound::advanceSoundControls;
    int& destroyed;
    std::function<void()> afterStop;
    Sound(Manager& manager, int& destroyedCount)
        : SoundMac(&manager, "wav"), destroyed(destroyedCount) {}
    ~Sound() override { ++destroyed; }
    void expire() {
        mPlaying = true;
        mDieAt = 1;
        mSndMgr->soundPlaying(this);
    }
    pdg::Sound& stop() override {
        const auto callback = std::exchange(afterStop, {});
        SoundMac::stop();
        if (callback) callback();
        return *this;
    }
};
void controls() {
    int destroyed=0;
    Manager manager;
    auto* sound=new Sound(manager,destroyed);
    sound->addRef();
    pdg::Sound& api=*sound;
    expect(&api.setVolume(0.8f).fadeBy(-0.2f,0)==sound,"fadeBy returns the original receiver");
    expect(std::abs(api.getVolume()-0.6f)<1e-6,"relative fade applies a local delta");
    api.fadeTo(0,1,pdg::easeInQuad);
    sound->advanceSoundControls(0.5);
    expect(std::abs(api.getVolume()-0.45f)<1e-5,"volume uses supplied easing in seconds");
    api.pause(); // stopped voices remain stopped
    expect(!api.isPaused(),"pause does not manufacture paused playback");
    api.start().fadeOut(1);
    sound->advanceSoundControls(0.5);
    api.pause();
    const float paused=api.getVolume();
    sound->advanceSoundControls(5);
    expect(api.getVolume()==paused,"explicit playback pause freezes facade fades");
    api.resume().setVolume(0.7f);
    sound->advanceSoundControls(1);
    expect(sound->isPlaying() && api.getVolume()==0.7f,"replacement cancels fade-out's stop action");
    api.fadeOut(0);
    expect(!sound->isPlaying() && api.getVolume()==0,"zero-duration fade-out stops immediately");
    api.resume();
    expect(!sound->isPlaying(),"resume never starts stopped playback");
    api.setVolume(0.4f).start().fadeOut(0.25);
    sound->advanceSoundControls(0.25);
    expect(!sound->isPlaying() && api.getVolume()==0,"timed fade-out stops at completion");
    api.setPanSpanPixels(200).setOffsetX(100).changePan(-0.5f,0.5,pdg::linearTween);
    sound->advanceSoundControls(0.25);
    expect(std::abs(api.getPan())<1e-6,"pixel mapping uses center-to-edge distance and normalized pan animates");
    api.changePitch(1,0.5,pdg::linearTween);
    sound->advanceSoundControls(0.25);
    expect(std::abs(api.getPitch()-0.5f)<1e-6,"octave pitch is a scheduled channel");
    bool rejected=false;
    try { api.fadeBy(1,-0.1); } catch(const std::invalid_argument&) { rejected=true; }
    expect(rejected,"negative sound durations fail");
    rejected=false;
    try { api.skip(std::numeric_limits<double>::infinity()); } catch(const std::invalid_argument&) { rejected=true; }
    expect(rejected,"nonfinite sound positions fail");
    sound->release();
    expect(destroyed==1,"controls do not retain their facade");
}
void spatial() {
    using namespace pdg;
    SoundSpatialProfile p;p.unitsPerMeter=100;p.referenceDistance=1;p.maximumDistance=10;
    p.stereoPair=true;p.left=pdg::Point(-100,0);p.right=pdg::Point(100,0);
    auto result=evaluateSoundSpatial(p,pdg::Point(-100,0),Vector(0,0),Vector(0,0),0,true,true,true);
    expect(result.left==1 && std::abs(result.right)<1e-6,"mono source at left listener renders solely to left output");
    result=evaluateSoundSpatial(p,pdg::Point(0,0),Vector(0,0),Vector(0,0),0,true,true,true);
    expect(std::abs(result.left-result.right)<1e-7 && std::abs(result.left-std::sqrt(0.5))<1e-6,"pair midpoint uses equal-power center");
    result=evaluateSoundSpatial(p,pdg::Point(50,0),Vector(0,0),Vector(0,0),0,true,false,false);
    expect(result.left<result.right,"per-channel distance attenuation is independent of manual pan");
    auto away=evaluateSoundSpatial(p,pdg::Point(0,300),Vector(0,1000),Vector(0,0),0,false,true,true);
    auto toward=evaluateSoundSpatial(p,pdg::Point(0,300),Vector(0,-1000),Vector(0,0),0,false,true,true);
    auto tangent=evaluateSoundSpatial(p,pdg::Point(0,300),Vector(1000,0),Vector(0,0),0,false,true,true);
    expect(away.dopplerOctaves<0 && toward.dopplerOctaves>0 && tangent.dopplerOctaves==0,"Doppler separates recession, approach and tangential motion");
    auto extreme=evaluateSoundSpatial(p,pdg::Point(0,300),Vector(0,-1e9),Vector(0,1e9),0,false,true,true);
    expect(extreme.dopplerOctaves==1,"Doppler extremes clamp before division and at configured octave bound");
    std::swap(p.left,p.right);result=evaluateSoundSpatial(p,pdg::Point(-100,0),Vector(0,0),Vector(0,0),0,false,true,false);
    expect(result.right==1 && std::abs(result.left)<1e-6,"swapping listener labels swaps output field");
    p.right=p.left;bool rejected=false;try {p.validate();}catch(const std::invalid_argument&){rejected=true;}
    expect(rejected,"coincident stereo listeners reject");
    Scene scene;scene.setAudioScale(100).setAudioListener(pdg::Point(0,0)).setAudioDistances(1,10,20);
    expect(scene.getAudioProfile().unitsPerMeter==100,"scene profile setters chain and retain world scale");
}
void groupsAndPause() {
    int destroyed=0;
    Manager manager;
    auto* sound=new Sound(manager,destroyed); sound->addRef();
    pdg::Sound& api=*sound;
    auto* effects=manager.createGroup("Effects");
    auto* impacts=manager.createGroup("Impacts",effects); impacts->addRef();
    effects->setVolume(0.5f); impacts->setVolume(0.4f);
    const auto saved=manager.exportSettings();
    effects->setVolume(0.2f).setMute(true);manager.importSettings(saved);
    expect(effects->getVolume()==0.5f && !effects->isMuted(),"versioned group settings restore configured gain and mute");
    bool settingsRejected=false;
    try {manager.importSettings(R"({"version":1,"groups":[{"name":"Effects","parent":"Impacts","volume":0.9,"muted":true}]})");}
    catch(const std::invalid_argument&){settingsRejected=true;}
    expect(settingsRejected && effects->getVolume()==0.5f && !effects->isMuted(),"invalid settings graph rejects before changing gain or mute");
    api.setGroup(impacts).setVolume(0.8f).start();
    expect(std::abs(api.getEffectiveVolume()-0.16f)<1e-6,"ancestor and local gains multiply");
    manager.setVolume(0.25f);
    expect(api.getVolume()==0.8f && std::abs(api.getEffectiveVolume()-0.04f)<1e-6,"master gain preserves local gain");
    effects->setMute(true);
    expect(api.getEffectiveVolume()==0 && sound->isPlaying(),"mute leaves the cursor running");
    effects->setMute(false).pause();
    expect(api.isPaused(),"ancestor pause pauses a descendant voice");
    api.pause(); effects->resume();
    expect(api.isPaused(),"clearing group pause preserves caller pause");
    api.resume();
    expect(sound->isPlaying(),"clearing the final reason resumes playback");
    effects->pause(); api.resume();
    expect(api.isPaused(),"caller resume cannot override an ancestor");
    effects->resume(); api.stop();
    impacts->setClock(pdg::soundClock_Manual).fadeTo(0.8f,0.5).andThen().fadeBy(0.5f,0.5);
    pdg_test::AnimationClock::advance(*(impacts), 1);
    expect(impacts->getVolume()==1,"sequenced relative fade evaluates and clamps at activation");
    manager.removeGroup(impacts);
    expect(!impacts->isValid() && api.getGroup()==effects,"removed group reparents inactive resources too");
    bool rejected=false;
    try { impacts->setVolume(0.2f); } catch(const std::logic_error&) { rejected=true; }
    expect(rejected,"removed wrapper rejects mutations");
    impacts->release();
    auto* ambient=manager.createGroup("Ambient",effects);
    rejected=false;
    try { effects->setParent(ambient); } catch(const std::invalid_argument&) { rejected=true; }
    expect(rejected,"group parent cycles fail");
    pdg::Scene scene; scene.setManual(true);
    api.setScene(&scene).start();
    scene.pause();
    expect(api.isPaused(),"animation playback infers pauseWithScene");
    api.setPausePolicy(pdg::soundPause_ContinuePlayback);
    expect(sound->isPlaying(),"explicit continuePlayback overrides inferred policy");
    api.pause(); scene.resume();
    expect(api.isPaused(),"scene resume preserves explicit voice pause");
    api.resume().setPausePolicy(pdg::soundPause_Automatic);
    scene.pause();
    expect(api.isPaused(),"automatic policy can be restored");
    scene.dispose();
    expect(!sound->isPlaying() && manager.getLiveVoiceCount()==0,"scene disposal releases scene voices");
    manager.setVoiceLimit(1);
    auto* other=new Sound(manager,destroyed); other->addRef();
    api.setScene(nullptr).start(); other->start();
    expect(other->getPlaybackState()==pdg::soundState_Failed && manager.getLiveVoiceCount()==1,"voice budget rejects a new voice without stealing");
    rejected=false;
    try { manager.setVoiceLimit(0); } catch(const std::invalid_argument&) { rejected=true; }
    expect(rejected,"invalid voice budgets fail");
    api.stop(); other->release(); sound->release();
}
void emittersAndScripts() {
    int destroyed=0;
    Manager manager;
    auto* resource=new Sound(manager,destroyed); resource->addRef();
    auto* emitter=new pdg::SoundEmitter(resource,&manager); emitter->addRef();
    emitter->setClock(pdg::soundClock_Manual).setVolume(0.6f);
    expect(&emitter->start().fadeOut(0.25).andThen().fadeIn(0.25)==emitter,"emitter chains retain concrete identity");
    pdg_test::AnimationClock::advance(*(emitter), 0.5);
    expect(emitter->isPlaying() && std::abs(emitter->getVolume()-0.6f)<1e-6,"fade-out then fade-in restarts and restores configured gain at the boundary");
    emitter->fadeOut(1);
    pdg_test::AnimationClock::advance(*(emitter), 0.25);
    emitter->fadeBy(0.2f,0.25);
    pdg_test::AnimationClock::advance(*(emitter), 1);
    expect(emitter->isPlaying(),"replacement cancels an emitter fade-out stop");
    expect(resource->getVolume()==0,"emitter voice gain does not mutate its resource facade");
    expect(manager.getLiveVoiceCount()==1,"an emitter owns one independent voice");
    auto& script=pdg::AnimatedBase::defineScript("sound-test");
    script.setVolume(0.8f).fadeBy(-0.3f,0.5).andThen().changePan(-1.0f,0.25).endScript();
    emitter->playScript("sound-test"); pdg_test::AnimationClock::advance(*(emitter), 0.75);
    expect(std::abs(emitter->getVolume()-0.5f)<1e-6 && emitter->getPan()==-1,"recorded audio commands dispatch to emitter channels");
    pdg::AnimatedBase::deleteScript("sound-test");
    auto* group=manager.createGroup("ScriptGroup"); group->setClock(pdg::soundClock_Manual);
    pdg::AnimatedBase::defineScript("group-test").setVolume(0.5f).fadeBy(0.2f,0.2).endScript();
    group->playScript("group-test"); pdg_test::AnimationClock::advance(*(group), 0.2);
    expect(std::abs(group->getVolume()-0.7f)<1e-6,"the same sound script commands work on groups");
    pdg::AnimatedBase::deleteScript("group-test");
    emitter->stop().wait(0.5).start();
    pdg_test::AnimationClock::advance(*(emitter), 0.25);
    expect(!emitter->isPlaying(),"wait defers emitter start");
    pdg_test::AnimationClock::advance(*(emitter), 0.25);
    expect(emitter->isPlaying(),"deferred playback action starts on the schedule boundary");
    pdg::Scene scene; scene.setManual(true);
    emitter->setScene(&scene).setClock(pdg::soundClock_Scene).changePan(1,1);
    bool rejected=false;
    try { pdg_test::AnimationClock::advance(*(emitter), 0.1); } catch(const std::logic_error&) { rejected=true; }
    expect(rejected,"scene-managed emitters reject manual stepping");
    scene.setTimeScale(2); scene.advance(0.25);
    expect(std::abs(emitter->getPan())<1e-6,"emitter schedules advance in scaled scene time");
    scene.pause(); scene.advance(0.25);
    expect(emitter->isPaused() && std::abs(emitter->getPan())<1e-6,"scene pause freezes schedules and animation playback");
    resource->setPausePolicy(pdg::soundPause_ContinuePlayback);
    expect(emitter->isPlaying(),"resource pause-policy changes apply to associated emitter voices");
    emitter->setPausePolicy(pdg::soundPause_WithScene);
    expect(emitter->isPaused(),"emitter policy overrides its resource policy");
    emitter->setSound(nullptr);
    expect(manager.getLiveVoiceCount()==0,"changing the resource stops and releases the old voice");
    emitter->release(); resource->release();
    expect(destroyed==1,"emitter and voice resource ownership is released");
}
void playbackClocks() {
    using namespace pdg;
    int destroyed=0;Manager manager;auto* sound=new Sound(manager,destroyed);sound->addRef();
    expect(sound->getPlaybackRate()==1 && !sound->getFollowAnimClock(),"sound playback speed is neutral and animation following defaults off");
    sound->setPlaybackRate(.5f);auto* copy=sound->createVoiceCopy();copy->addRef();
    expect(copy->getPlaybackRate()==.5f && !copy->getFollowAnimClock(),"voice copies retain independent explicit playback configuration");copy->release();
    auto* emitter=new SoundEmitter(sound,&manager);emitter->addRef();emitter->setClock(soundClock_Manual);
    expect(emitter->getPlaybackRate()==.5f && !emitter->getFollowAnimClock(),"new emitters inherit the source Sound rate and opt-in flag");
    emitter->start().changePan(1,8).speedUp(2,0);pdg_test::AnimationClock::advance(*(emitter), .25);
    expect(emitter->getEffectivePlaybackRate()==.5f,"rate-wrapped numeric animation does not retime unflagged audio");
    emitter->cancelSchedule().setPlaybackRate(1);sound->setFollowAnimClock(true);
    expect(emitter->getFollowAnimClock(),"source opt-in is inherited by existing normal emitters");
    emitter->changePan(-1,8).speedUp(3,2);pdg_test::AnimationClock::advance(*(emitter), 1);
    expect(std::abs(emitter->getEffectivePlaybackRate()-2)<1e-6,"eased rate publishes the instantaneous clock derivative, not elapsed-time average");
    emitter->cancelSchedule().changePan(1,8).speedUp(2,0).speedUp(3,0);pdg_test::AnimationClock::advance(*(emitter), .1);
    expect(std::abs(emitter->getEffectivePlaybackRate()-6)<1e-6,"nested Rate wrappers multiply audible clock rates");
    emitter->cancelSchedule().changePan(-1,.25).speedUp(2,0);pdg_test::AnimationClock::advance(*(emitter), .125);
    expect(emitter->getEffectivePlaybackRate()==1,"completed rate scopes return audio to its owning base clock");
    AnimatedBase::defineScript("sound-clock-actions").series().start().andThen().changePan(1,2).endSeries().speedUp(2,0).endScript();
    emitter->playScript("sound-clock-actions");pdg_test::AnimationClock::advance(*(emitter), .25);
    expect(emitter->getEffectivePlaybackRate()==2 && emitter->isPlaying(),"rate-wrapped recorded start remains scoped across following numeric audio actions");
    pdg_test::AnimationClock::advance(*(emitter), .75);expect(emitter->getEffectivePlaybackRate()==1,"recorded audio scope restores base rate at completion");AnimatedBase::deleteScript("sound-clock-actions");
    Scene scene;scene.setManual(true);emitter->setScene(&scene).setClock(soundClock_Scene).setPlaybackRate(.5f);scene.setTimeScale(2);
    expect(emitter->getEffectivePlaybackRate()==1,"scene time scale multiplies explicit sound speed for opted-in scene emitters");
    emitter->setPausePolicy(soundPause_ContinuePlayback);scene.setTimeScale(0);
    expect(emitter->isPaused() && emitter->getEffectivePlaybackRate()==0,"zero owned clock pauses opted-in audio independently of scene pause policy");
    emitter->pause();scene.setTimeScale(1);expect(emitter->isPaused(),"resuming animation clock preserves caller pause reason");
    emitter->resume();expect(emitter->isPlaying() && emitter->getEffectivePlaybackRate()==.5f,"caller resume restores owned-clock playback");
    scene.pause();expect(emitter->isPaused(),"flagged audio follows a paused owned Scene even with continuePlayback policy");scene.resume();
    emitter->setFollowAnimClock(false);scene.setTimeScale(0);expect(emitter->isPlaying(),"opting out retains explicit rate and continuePlayback policy");scene.setTimeScale(1);
    emitter->setClock(soundClock_Manual).setScene(nullptr).setFollowAnimClock(true).setPlaybackRate(1);
    emitter->changePan(-1,8).speedUp(2,0);emitter->changePitch(.5f,8).speedUp(3,0);
    bool rejected=false;try{pdg_test::AnimationClock::advance(*(emitter), .1);}catch(const std::logic_error&){rejected=true;}
    expect(rejected,"conflicting simultaneous audio clock scopes reject instead of depending on iteration order");emitter->cancelSchedule();
    emitter->changePan(1,8).speedUp(8,0).speedUp(8,0);rejected=false;try{pdg_test::AnimationClock::advance(*(emitter), .1);}catch(const std::out_of_range&){rejected=true;}
    expect(rejected,"unsupported compounded clock rates reject without silent clamping");emitter->cancelSchedule();
    Scene explicitScene;explicitScene.setManual(true);explicitScene.addAnimated(*emitter);explicitScene.setTimeScale(2);
    expect(emitter->getEffectivePlaybackRate()==2,"manual emitter explicitly registered with a Scene follows its actual owning Scene clock");
    explicitScene.setTimeScale(0);expect(emitter->isPaused(),"explicitly registered animation-clock audio pauses before the first Scene advance");
    explicitScene.removeAnimated(*emitter);expect(emitter->isPlaying() && emitter->getEffectivePlaybackRate()==1,"removing explicit Scene ownership releases only the clock pause reason");
    auto* sprite=new Sprite();sprite->addRef();emitter->attachToSprite(sprite).setClock(soundClock_Manual).start();sprite->rotateTo(1,8).speedUp(2,0);pdg_test::AnimationClock::advance(*(sprite), .25);pdg_test::AnimationClock::advance(*(emitter), 0);
    expect(emitter->getEffectivePlaybackRate()==2,"attached opted-in sound follows its owning sprite rate scope");
    emitter->detach(false);sprite->release();emitter->stop();emitter->release();sound->release();
    expect(destroyed==1,"rate-following voices release their source resource");
}
void attachments() {
    int destroyed=0;Manager manager;
    auto* resource=new Sound(manager,destroyed);resource->addRef();
    auto* emitter=new pdg::SoundEmitter(resource,&manager);emitter->addRef();
    pdg::Scene scene;scene.setManual(true);auto* layer=scene.createSpriteLayer();
    auto* sprite=layer->createSprite();sprite->addRef();sprite->setLocation(pdg::Point(10,20));
    emitter->attachToSprite(sprite,pdg::Point(2,3)).setVolume(1).start().fadeTo(0,1);
    expect(emitter->getClock()==pdg::soundClock_Scene && emitter->getScene()==&scene,"attached emitter selects owner's scene clock");
    expect(emitter->getWorldPosition()==pdg::Point(12,23),"attached emitter applies owner-local point to authoritative transform");
    scene.advance(0.25);scene.advance(0.25);expect(std::abs(emitter->getVolume()-0.5)<1e-6,"attached sound animation advances once with owner scene");
    scene.pause();expect(emitter->isPaused(),"attached animation voice pauses with scene");
    scene.resume();scene.dispose();expect(!emitter->isPlaying(),"scene disposal stops attached voice and pending schedule");
    sprite->release();expect(!emitter->isAttached(),"owner destruction detaches retained emitter");
    auto* particle=new pdg::Particle();particle->addRef();
    emitter->attachToParticle(particle).start();particle->expire();
    expect(!emitter->isAttached() && !emitter->isPlaying(),"particle expiry stops attached voice even while particle is retained");
    particle->release();emitter->release();resource->release();
    expect(destroyed==1,"owner attachments release resource ownership");
}
void completion() {
    int destroyed = 0;
    Manager manager;
    for (int i = 0; i < 3; ++i) (new Sound(manager, destroyed))->expire();
    manager.idle();
    expect(manager.active() == 0, "completion removes every sound, including the last entry");
    expect(destroyed == 3, "manager-only sounds are released after idle finishes");
    manager.idle();
    expect(destroyed == 3, "an empty subsequent pass does not reuse erased entries");
}
void mutations() {
    int destroyed = 0;
    Manager manager;
    auto* first = new Sound(manager, destroyed);
    auto* second = new Sound(manager, destroyed);
    auto* third = new Sound(manager, destroyed);
    first->expire(); second->expire(); third->expire();
    first->afterStop = [&] {
        second->stop();
        (new Sound(manager, destroyed))->expire();
    };
    manager.idle();
    expect(destroyed == 3 && manager.active() == 1,
        "stopping a peer and adding a sound cannot invalidate the current pass");
    manager.idle();
    expect(destroyed == 4 && manager.active() == 0, "new playback is processed on the following pass");
}
void externalOwner() {
    int destroyed = 0;
    Manager manager;
    auto* sound = new Sound(manager, destroyed);
    sound->addRef();
    sound->expire();
    manager.soundPlaying(sound);
    expect(manager.active() == 1, "repeated registration does not duplicate ownership");
    manager.idle();
    expect(destroyed == 0 && manager.active() == 0, "stopping preserves the caller's reference");
    sound->expire();
    manager.idle();
    expect(destroyed == 0, "a retained sound can be replayed after completion");
    sound->release();
    expect(destroyed == 1, "the last owner releases the native sound");
}
}
namespace pdg {
bool Initializer::allowHorizontalOrientation() noexcept { return true; }
bool Initializer::allowVerticalOrientation() noexcept { return true; }
const char* Initializer::getAppName(bool) noexcept { return "PDG Sound Lifecycle Tests"; }
const char* Initializer::getMainResourceFileName() noexcept { return nullptr; }
bool Initializer::installGlobalHandlers() noexcept { return false; }
bool Initializer::getGraphicsEnvironmentDimensions(Rect, Rect, long& width, long& height, uint8& depth) noexcept {
    width = height = 1; depth = 32; return false;
}
}
int main() {
    try {
        pdg::OS::getMilliseconds();
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
        completion(); mutations(); externalOwner(); controls(); groupsAndPause(); emittersAndScripts();playbackClocks(); spatial(); attachments();
        std::cout << "Sound lifecycle: " << checks << " checks passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
