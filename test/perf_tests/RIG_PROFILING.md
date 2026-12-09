# Real-demo frame profiling

`PDG_RIG_PROFILE` enables internal native diagnostics without changing public
APIs or solver settings. Its value is an absolute output filename. With it unset,
timing scopes do not read the clock. Rebuild the native client after changing
the diagnostic scopes. The frame emitter is in the graphical main loop; this
workflow uses a native GUI client, not the headless Node runtime.

Run one scenario per process, sequentially, with no concurrent builds/tests:

```sh
mkdir -p artifacts/rig-profile
cd test
PDG_RIG_PROFILE="$PWD/../artifacts/rig-profile/arm.frames.ndjson" \
  ../pdg perf_tests/rig_profile.js --wait --scenario=arm \
  --trace="$PWD/../artifacts/rig-profile/arm.control.ndjson"
```

Repeat with `soft`, `hard`, `ragdoll`, and `animation` in both filenames and
`--scenario`. The driver runs the actual `rig` demo and its normal controls,
then closes the window. It warms up for two seconds, exercises the selected
action, waits for recovery and records two settled seconds. Ragdoll runs four
seconds of free motion before requesting recovery. `animation` supplies an
uncontrolled authored-animation baseline. Forty seconds is the scenario timeout.
Phase transitions, completion events, body speeds and solver-reported joint errors are
recorded beside the native frames. A failed or incomplete scenario is rejected
by the report generator.

```sh
python3 test/perf_tests/rig_profile_report.py artifacts/rig-profile \
  --output artifacts/rig-profile/summary
```

The generated JSON retains distributions, workload counters, nearly stationary
subsets and ten worst frames for each run. A per-frame `.frames.csv` export supports plotting and sorting. Markdown contains phase comparisons
and slow-frame attribution. The native frame ID joins the files, avoiding an
approximate timestamp match. Phase snapshots occur during drawing, so a
transition frame can include work from both adjacent phases. Warmup is reported
separately and excluded from slow-frame selection.

Frame intervals are measured between completed draw passes. Native stage times
are elapsed wall time, not CPU-cycle measurements. Inclusive times overlap;
exclusive (`self_ms`) times account for child scopes and can be added. `world`
includes collision/integration and custom joint callbacks; its exclusive part
excludes the separately timed PDG joint preparation and solving. `present`
includes draw flushing/compositing and buffer swap; `swap` isolates the GLFW
buffer-swap call. Unattributed interval time includes sleep, event-loop scheduling
and work outside these scopes. Presentation delay must not be attributed to the
joint solver.

`simulated_us` records admitted SpriteManager elapsed time. `substeps`,
`max_substep_us`, `world_passes`, `joint_calls`, `local_sweeps` and `fit_iterations`
show whether a slow frame requests more catch-up work or more refinement per
call. `fit_iterations` sums the fit result's reported (zero-based) iteration
index; use it as a workload indicator rather than an exact matrix-solve count. Recovery counters expose parent waiting and maximum completion residuals;
the position ratio is in parts per million of the existing completion tolerance,
and angle error is in microradians. These counters do not alter completion rules.

Diagnostics and the control observer add some overhead. Use an uninstrumented
control run by omitting `PDG_RIG_PROFILE` but retaining `--trace`; pass that
file with `--observer-control` to the report generator. Compare its per-draw
timestamps with the instrumented control trace at the same observation point,
rather than directly comparing them to the native end-of-presentation clock. Repeat troublesome
scenarios and distinguish Debug timings from optimized throughput. The isolated
[`cpp-joint-solver`](cpp-joint-solver/README.md) comparison supplies optimized
solver timings without renderer, JavaScript, or rig-publication costs.
