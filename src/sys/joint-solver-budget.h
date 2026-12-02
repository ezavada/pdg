#ifndef PDG_JOINT_SOLVER_BUDGET_H
#define PDG_JOINT_SOLVER_BUDGET_H
#include <chrono>
#include <cstdint>
namespace pdg::detail {
// A Scene update shares one optional budget across all its physics substeps and
// worlds. Timing is disabled completely in the default deterministic mode.
struct JointSolverBudget {
    using Clock=std::chrono::steady_clock;
    using Now=Clock::time_point(*)();
    double milliseconds=0,spent=0;
    unsigned depth=0;
    std::uint64_t sweeps=0,residualStops=0,budgetStops=0;
    Clock::time_point started;
    Now now;
    JointSolverBudget* previous;
    static JointSolverBudget*& current(){static thread_local JointSolverBudget* value=nullptr;return value;}
    explicit JointSolverBudget(double limit,Now clock=&Clock::now):milliseconds(limit),now(clock),previous(current()){current()=this;}
    ~JointSolverBudget(){current()=previous;}
    bool exhausted()const {
        return milliseconds>0 && spent+(depth?std::chrono::duration<double,std::milli>(now()-started).count():0)>=milliseconds;
    }
};
struct JointSolverStep {
    JointSolverBudget* budget=JointSolverBudget::current();
    JointSolverStep(){if(budget && budget->milliseconds>0 && budget->depth++==0)budget->started=budget->now();}
    ~JointSolverStep(){if(budget && budget->milliseconds>0 && --budget->depth==0)budget->spent+=std::chrono::duration<double,std::milli>(budget->now()-budget->started).count();}
};
inline bool jointSolverBudgetExhausted(){auto* budget=JointSolverBudget::current();return budget && budget->exhausted();}
}
#endif
