#ifndef PDG_RIG_PROFILE_H
#define PDG_RIG_PROFILE_H
// Internal, opt-in frame diagnostics. No script/public API; set PDG_RIG_PROFILE
// to an NDJSON output path. Inclusive and exclusive times must not be added.
#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
namespace pdg::detail {
struct RigProfile {
    using Clock=std::chrono::steady_clock;
    enum Stage { Scenes, Timers, Camera, Update, PreEvents, Animation, Pipeline,
        Modifiers, NativePose, BoneApply, AttributeResolve, PathIK, ClipSample, ClipCreate, ClipKeys, ClipDestroy, IK, Jiggle, RigPrepare, Attachments, BodyPrepare, Colliders,
        World, RigFinish, JointPrepare, JointFit, JointRows, JointSolve, FinishJoints,
        Publish, LayerAnimation, PostEvents, BeginDrawing, Draw, Present, Swap, Count };
    enum Counter { SimulatedUs, MaxSubstepUs, Substeps, WorldPasses, Constraints, JointPrepares, FitIterations,
        JointCalls, LocalSweeps, Rows, PreciseCalls, StopCalls, FreeCalls, RecoverySamples, RecoveryParentWaits, RecoveryPositionRatioPpm, RecoveryAngleMicrorad, CounterCount };
    inline static constexpr const char* names[]={"scenes","timers","camera","update",
        "pre_events","animation","pipeline","modifiers","native_pose","bone_apply","attribute_resolve","path_ik","clip_sample","clip_create","clip_keys","clip_destroy","ik","jiggle","rig_prepare",
        "attachments","body_prepare","colliders","world","rig_finish","joint_prepare","joint_fit",
        "joint_rows","joint_solve","finish_joints","publish","layer_animation",
        "post_events","begin_drawing","draw","present","swap"};
    inline static constexpr const char* counters[]={"simulated_us","max_substep_us","substeps","world_passes","constraints",
        "joint_prepares","fit_iterations","joint_calls","local_sweeps","rows",
        "precise_calls","stop_calls","free_calls","recovery_samples","recovery_parent_waits","recovery_position_ratio_ppm","recovery_angle_microrad"};
    static_assert(sizeof(names)/sizeof(names[0])==Count);
    static_assert(sizeof(counters)/sizeof(counters[0])==CounterCount);
    struct Scope;
    struct State {
        std::array<double,Count> inclusive{},exclusive{};
        std::array<std::uint64_t,Count> calls{};
        std::array<std::uint64_t,CounterCount> counts{};
        Scope* top=nullptr;
        Clock::time_point previous=Clock::now();
    };
    static bool enabled(){static const bool value=[] {auto* p=std::getenv("PDG_RIG_PROFILE");return p && *p;}();return value;}
    static State& state(){static thread_local State value;return value;}
    static void add(Counter name,std::uint64_t value=1){if(enabled())state().counts[name]+=value;}
    static void maximum(Counter name,std::uint64_t value){if(enabled() && value>state().counts[name])state().counts[name]=value;}
    struct Scope {
        Stage stage;Scope* parent=nullptr;State* data=nullptr;Clock::time_point start;
        double children=0;
        explicit Scope(Stage value):stage(value){if(!enabled())return;data=&state();parent=data->top;data->top=this;start=Clock::now();}
        ~Scope(){if(!data)return;const double ms=std::chrono::duration<double,std::milli>(Clock::now()-start).count();
            data->inclusive[stage]+=ms;data->exclusive[stage]+=ms-children;++data->calls[stage];
            if(parent)parent->children+=ms;data->top=parent;}
    };
    static void frame(std::uint64_t number){
        if(!enabled())return;
        struct Output {FILE* file=std::fopen(std::getenv("PDG_RIG_PROFILE"),"w");
            ~Output(){if(file)std::fclose(file);}};
        static Output output;if(!output.file)return;
        auto& s=state();auto now=Clock::now();
        const double elapsed=std::chrono::duration<double,std::milli>(now-s.previous).count();s.previous=now;
        const double epoch=std::chrono::duration<double,std::milli>(std::chrono::system_clock::now().time_since_epoch()).count();
        std::fprintf(output.file,"{\"frame\":%llu,\"epoch_ms\":%.3f,\"interval_ms\":%.6f,\"stages\":{",(unsigned long long)number,epoch,elapsed);
        for(int i=0;i<Count;++i)std::fprintf(output.file,"%s\"%s\":{\"inclusive_ms\":%.6f,\"self_ms\":%.6f,\"calls\":%llu}",i?",":"",names[i],s.inclusive[i],s.exclusive[i],(unsigned long long)s.calls[i]);
        std::fprintf(output.file,"},\"counts\":{");
        for(int i=0;i<CounterCount;++i)std::fprintf(output.file,"%s\"%s\":%llu",i?",":"",counters[i],(unsigned long long)s.counts[i]);
        std::fprintf(output.file,"}}\n");
        s.inclusive.fill(0);s.exclusive.fill(0);s.calls.fill(0);s.counts.fill(0);
    }
};
}
#endif
