# Joint solver comparison — October 16, 2026

## After migration to Chipmunk compositions

[COMPOSED_RESULTS.csv](COMPOSED_RESULTS.csv) records 270 fresh optimized trials
after the migration. At 32 world passes, median of three trial means:

| Workload | Direct Chipmunk | PDG exact wrapper | PDG composed Joint | Former general precise |
|---|---:|---:|---:|---:|
| Hinge | 0.766 µs | 1.146 µs | 1.935 µs | 10.82 µs |
| Limited hinge | 0.846 µs | 1.280 µs | 1.808 µs | 6.85 µs |
| Three-body arm | 1.476 µs | 2.569 µs | 5.092 µs | 31.89 µs |
| Sixteen-body chain | 7.905 µs | 13.393 µs | 27.574 µs | 170.47 µs |
| Sixteen-body floor contact | 23.828 µs | 29.825 µs | 43.395 µs | 112.30 µs |

The current column uses `pdg-joint-driven`. The three composed variants use the
same native solver. All four independently measured geometric error metrics
match direct warm-started Chipmunk exactly at the CSV's reported precision in
**all 135 matched composed trials**, across all three pass counts. This result
applies to the representable hinge workloads here, not arbitrary internal paths.

The composed arm and chain are about **6.3× and 6.2× faster** than the former
precise solver; floor contact is about **2.6× faster**. PDG still adds preparation,
coordinate publication and shared force/torque accounting overhead. These are
step timings, not whole-frame speedups. Measurements vary with scheduling and
CPU state; retain the raw trials rather than treating these medians as guarantees.

The sections below preserve the original pre-migration investigation. References
to PDG general rows and empty cached-impulse callbacks describe that historical
implementation, which has now been replaced for built-in Chipmunk-backed joints.

## Before migration

Measured on Apple M2, 8 GiB RAM, macOS 26.5.2, Apple Clang 17.0.0.
The standalone PDG benchmark sources use `-O3 -DNDEBUG`; the vendored Chipmunk
library is built with Release optimization. Native GUI frame profiles elsewhere
in this investigation use the current Debug client and must not be compared
directly with these microsecond timings.

[RESULTS.csv](RESULTS.csv) contains all 270 trials. Each measurement includes
1,000 simulation steps after 100 warmup steps. The tables below report the
median of three trial means at **32 world passes and a 5 ms timestep**.
No renderer, scripting runtime, rig servo, animation or profiling timers run
inside these workloads. See [README.md](README.md) for matching settings and
variant definitions. The CSV `bodies` field counts dynamic links; each case has
one additional fixed root.

| Workload | Direct Chipmunk | PDG exact wrapper | PDG general, one sweep | PDG general, free | PDG general, precise |
|---|---:|---:|---:|---:|---:|
| Hinge | 0.59 µs | 0.91 µs | 10.28 µs | 10.31 µs | 10.82 µs |
| Limited hinge | 0.84 µs | 1.31 µs | 4.44 µs | 5.84 µs | 6.85 µs |
| Three-body arm | 1.63 µs | 2.90 µs | 16.42 µs | 20.02 µs | 31.89 µs |
| Sixteen-body chain | 7.88 µs | 14.13 µs | 118.49 µs | 127.90 µs | 170.47 µs |
| Sixteen-body floor contact | 24.06 µs | 30.42 µs | 94.45 µs | 111.12 µs | 112.30 µs |

The precise general path is **19.6×, 21.6× and 4.7×** slower than direct stock
constraints for the arm, chain and floor workloads. Even forcing one local
sweep leaves the arm about 10× slower and the chain about 15× slower. The extra
cost therefore cannot be attributed solely to the additional local iterations.

The exact PDG wrappers add ownership/preparation/finish overhead, but their
actual Chipmunk step time stays close to direct calls. For the arm, direct
`cpSpaceStep` averages 1.55 µs and the wrapped step averages 1.56 µs; the wrapped
total is 2.90 µs. All four reported error metrics match between direct and wrapped
stock constraints in **all 45 matched trials**, including both other world-pass
settings. This is a check on the comparison's physical setup and bias matching,
not a claim that every possible Joint feature maps identically to primitives.

## Error as well as speed

The following anchor errors are in model units; link length is 10 units.
Angular error is maximum excess beyond the ±0.7 radian limit during the shove
and settling. These are geometric checks independent of PDG's fitted coordinates.

| Workload | Stock anchor RMS | General precise RMS | Stock angular excess | General precise excess |
|---|---:|---:|---:|---:|
| Arm | 0.00355 | 0.00613 | 0.64° | 0.83° |
| Chain | 0.02743 | 0.07716 | 5.91° | 9.54° |
| Floor contact | 0.00194 | 0.00409 | 1.47° | 0.40° |

Stock constraints improve both speed and several error measures, but do not win
every error measure: the general floor-contact case has less angular overshoot.
Equal physical restrictions do not require identical numerical trajectories.
The raw CSV also records peak and settled anchor errors; compare those before
choosing a solver policy.

## Warm-starting experiment

The cold variant resets joint impulse accumulators instead of applying the
previous step's cached joint impulse. Contact caching remains enabled. At 32
world passes:

| Workload | Warm anchor RMS | Cold anchor RMS | Warm settled anchor error | Cold settled error |
|---|---:|---:|---:|---:|
| Arm | 0.00355 | 0.00719 | 0.000795 | 0.002586 |
| Chain | 0.02743 | 0.06836 | 0.020934 | 0.060026 |
| Floor contact | 0.00194 | 0.00423 | 0.000088 | 0.001053 |

Warm-starting reduces error without a large change in per-pass runtime. Its
benefit is improved convergence for the same work, potentially allowing fewer
world passes for a chosen error target. Lower pass counts still need validation:
the stock ten-pass chain's RMS error is 0.12687, worse than the general forty-pass
chain's 0.06273. The stock thirty-two-pass chain's 0.02743 is better than both.

## Implementation evidence

- [cpPivotJoint.c](../../../deps/chipmunk/src/cpPivotJoint.c) prepares a 2×2 mass
  tensor and bias once per step, reuses the previous impulse, and performs one
  small coupled correction per world pass.
- [cpRotaryLimitJoint.c](../../../deps/chipmunk/src/cpRotaryLimitJoint.c) uses a
  scalar inertia coefficient, cached impulse and an early exit away from a stop.
- [cpSpaceStep.c](../../../deps/chipmunk/src/cpSpaceStep.c) applies cached impulses
  before its single global iteration loop. There is no extra local twelve-pass
  loop for each ordinary constraint.
- [joint.inc](../../../src/sys/joint.inc) fits the permitted path, allocates/copies
  general path and row structures, projects the constraint basis and runs local
  row sweeps. Its native cached-impulse callback is empty. The cached row geometry
  already removes much repeated work, but does not provide cross-step warm-starting.

The specialized stock solver is substantially leaner for these representable
hinges. Reusing it internally can preserve a general public Joint API, provided
feature eligibility, force/torque semantics, diagnostics and snapshots are
handled correctly. This experiment does not establish an exact primitive
replacement for arbitrary multi-coordinate paths or custom response behavior.
