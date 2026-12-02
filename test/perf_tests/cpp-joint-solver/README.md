# Joint solver comparison

Build and run from the repository root:

```sh
cmake --build build/darwin/arm64/pdg --target pdg-joint-solver-perf -j4
build/darwin/arm64/pdg/src/pdg-joint-solver-perf > joint-solver.csv
```

Use the corresponding build directory on other platforms. The target compiles
the benchmark and PDG's standalone physics/joint sources with optimization even
in a Debug CMake tree on Clang/GCC. With MSVC select the Release configuration
(`--config Release`) to avoid incompatible Debug runtime checks. Chipmunk must
also be built with optimization. It opens no
window and does not link the scripting runtime. Do not set `PDG_RIG_PROFILE` for
these measurements, and do not run builds or another benchmark concurrently.

The five workloads are a hinge, a limited hinge, a three-body arm, a sixteen-body
chain with alternating 1:8 masses, and the same chain contacting a floor. The
root is fixed; these are controlled comparison models, not the human ragdoll.
Each link is 10 units long, with inertia `mass * length² / 12`. Gravity, initial
state, the finite shove, collision shapes, friction, limits, and timestep (5 ms)
are identical across implementations. There are no spring forces or finite
joint force/torque caps. All native constraint bias values are explicitly matched
to PDG's default 20% position correction per step.

Six implementations run at 10, 32 and 40 world passes, repeated three times:

- `chipmunk-warm`: direct pivot plus rotary-limit primitives with normal caching.
- `chipmunk-cold`: the same primitives, resetting accumulated joint impulses
  instead of applying the previous step's cache. The test replaces each
  constraint's private callback table; no vendored code is changed. Contact
  warm-starting remains enabled in both variants.
- `pdg-exact`: the same primitives through PDG's exact Chipmunk factories and
  normal public body/joint ownership. Setup installs them and matches their bias.
- `pdg-joint-one`: ordinary hinge definitions with local iteration setting one.
- `pdg-joint-free`: ordinary hinge definitions with default tuning.
- `pdg-joint-driven`: the same definitions with the explicit-drive flag enabled.
  No servo runs and no unmatched drive force is applied. Stock Chipmunk
  composition is identical for these three variants; this checks that neither
  the former precision flag nor local sweep setting restores the retired solver.

Historical `pdg-path-*` measurements in RESULTS.csv were taken before migration
and use the former general PDG physical solver. Preserve that baseline when
comparing current `pdg-joint-*` measurements.

Each trial warms up for 100 steps, then measures 1,000 steps. The shove lasts
the first 40 measured steps; the rest measure response and settling. Times are
microseconds per step, including PDG preparation/publication where applicable.
`world_us` contains `cpSpaceStep`, including PDG's custom callbacks. Error checks
are outside the timing interval. Anchor RMS/peak error covers every measured
step; settled mean covers the last 100. Angular error is peak excess beyond the
joint's ±0.7 radian limits. CSV values are observations, not pass/fail thresholds.

Equal physical restrictions do not imply identical trajectories. The direct and
composed cases both use Chipmunk's coupled pivot solve and warm-starting. The
cold variant isolates joint warm-starting, while the exact wrapper separates
API overhead from composition accounting. Historical general-path results used
projected scalar rows and a nonlinear path fit. Compare errors as well as speed.
This benchmark does not cover complex-path approximation, jiggle, break callbacks
or IK solvers; those have separate correctness/integration coverage.
