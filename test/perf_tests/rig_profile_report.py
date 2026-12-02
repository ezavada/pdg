#!/usr/bin/env python3
"""Join per-frame native timing and real-demo controls without third-party packages."""
import argparse
import collections
import csv
import json
import math
import statistics
from pathlib import Path


def quantile(values, fraction):
    values = sorted(values)
    return values[max(0, math.ceil(len(values) * fraction) - 1)]


def distribution(values):
    return {"mean": statistics.mean(values), "p50": quantile(values, .5),
            "p95": quantile(values, .95), "p99": quantile(values, .99), "max": max(values)}


def read(path):
    return [json.loads(line) for line in path.read_text().splitlines() if line.strip()]


def summarize(rows):
    stages = sorted(set().union(*(row["stages"] for row in rows)))
    counts = sorted(set().union(*(row["counts"] for row in rows)))
    result = {"frames": len(rows), "interval_ms": distribution([row["interval_ms"] for row in rows]),
              "over_25_ms": sum(row["interval_ms"] > 25 for row in rows),
              "over_50_ms": sum(row["interval_ms"] > 50 for row in rows),
              "stages": {}, "counts_mean": {}}
    for name in stages:
        samples = [row["stages"].get(name, {}) for row in rows]
        result["stages"][name] = {
            field: distribution([sample.get(field, 0) for sample in samples])
            for field in ("inclusive_ms", "self_ms", "calls")}
    for name in counts:
        result["counts_mean"][name] = statistics.mean(row["counts"].get(name, 0) for row in rows)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path)
    parser.add_argument("--output", type=Path, required=True, help="Output basename (.json and .md are added)")
    parser.add_argument("--observer-control", type=Path, action="append", default=[],
                        help="Optional profiler-disabled control trace for interval comparison")
    args = parser.parse_args()
    groups, slow_motion, worst = {}, {}, {}
    runs, all_frames = [], []
    for frames_file in sorted(args.directory.glob("*.frames.ndjson")):
        control_file = frames_file.with_name(frames_file.name.replace(".frames.", ".control."))
        controls = read(control_file)
        finish = [row for row in controls if row.get("kind") == "finish"]
        if not finish or finish[-1].get("error"):
            raise RuntimeError("Incomplete or failed scenario: " + str(control_file))
        labels = {row["frame"]: row for row in controls if row.get("kind") == "frame"}
        joined = []
        by_phase = collections.defaultdict(list)
        stationary = collections.defaultdict(list)
        for row in read(frames_file):
            label = labels.get(row["frame"])
            if label is None:
                continue
            row["control"] = label
            all_frames.append((control_file.name.removesuffix(".control.ndjson"), row))
            phase = label["phase"]
            by_phase[phase].append(row)
            if phase != "warmup":
                joined.append(row)
            if label["maxLinearSpeed"] < 10 and label["maxAngularSpeed"] < .25:
                stationary[phase].append(row)
        name = control_file.name.removesuffix(".control.ndjson")
        runs.append({"run": name, "scenario": controls[0]["scenario"], "joined_frames": sum(map(len, by_phase.values())),
                     "raw_controls": len(labels), "finish": finish[-1]})
        for phase, rows in by_phase.items():
            groups[name + "/" + phase] = summarize(rows)
        for phase, rows in stationary.items():
            slow_motion[name + "/" + phase] = summarize(rows)
        worst[name] = sorted(joined, key=lambda row: -row["interval_ms"])[:10]
    if not runs:
        raise RuntimeError("No completed native/control trace pairs in " + str(args.directory))
    observer_only = {}
    for path in args.observer_control:
        rows = read(path)
        if not rows or rows[-1].get("kind") != "finish" or rows[-1].get("error"):
            raise RuntimeError("Incomplete observer control: " + str(path))
        previous, intervals = None, collections.defaultdict(list)
        for row in rows:
            if row.get("kind") != "frame":
                continue
            if previous is not None:
                intervals[row["phase"]].append(row["epoch_ms"] - previous)
            previous = row["epoch_ms"]
        observer_only[path.name] = {phase: {"frames": len(values), "interval_ms": distribution(values)}
                                    for phase, values in intervals.items()}
    result = {"runs": runs, "phases": groups, "nearly_stationary": slow_motion,
              "worst_frames": worst, "observer_controls": observer_only}
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.with_suffix(".json").write_text(json.dumps(result, indent=2) + "\n")
    stage_columns = ("animation", "clip_sample", "bone_apply", "modifiers", "world",
                     "joint_fit", "joint_solve", "draw", "present", "swap")
    with args.output.with_suffix(".frames.csv").open("w", newline="") as output:
        writer = csv.writer(output)
        writer.writerow(["run", "phase", "frame", "epoch_ms", "interval_ms", "instrumented_wall_ms",
                         "outside_scopes_ms", "simulated_ms", "substeps", "max_step_ms", "world_passes",
                         "joint_calls", "local_sweeps", "fit_iterations", "max_linear_speed", "max_angular_speed"] +
                        [name + "_inclusive_ms" for name in stage_columns])
        for name, row in all_frames:
            work = sum(stage["self_ms"] for stage in row["stages"].values())
            count = row["counts"].get
            writer.writerow([name, row["control"]["phase"], row["frame"], row["epoch_ms"], row["interval_ms"], work,
                             row["interval_ms"] - work, count("simulated_us", 0) / 1000, count("substeps", 0),
                             count("max_substep_us", 0) / 1000, count("world_passes", 0), count("joint_calls", 0),
                             count("local_sweeps", 0), count("fit_iterations", 0), row["control"]["maxLinearSpeed"],
                             row["control"]["maxAngularSpeed"]] +
                            [row["stages"].get(key, {}).get("inclusive_ms", 0) for key in stage_columns])
    text = ["# Rig frame timings", "", "All times are wall-clock milliseconds. Inclusive stage times overlap; do not add them.",
            "Warmup includes initialization and is excluded from the slow-frame list. Nearly stationary means",
            "maximum body speed below 10 layer units/s and angular speed below 0.25 rad/s.", "",
            "| Scenario / phase | Frames | Frame p50 | p95 | max | Animation mean | Physics mean | Joint fit mean | Joint solve mean | Present mean |",
            "|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|"]
    for name, data in groups.items():
        if name.endswith("/warmup"):
            continue
        stage = lambda key: data["stages"].get(key, {}).get("inclusive_ms", {}).get("mean", 0)
        values = [data["interval_ms"][key] for key in ("p50", "p95", "max")]
        values += [stage(key) for key in ("animation", "world", "joint_fit", "joint_solve", "present")]
        text.append("| " + name + " | " + str(data["frames"]) + " | " + " | ".join(f"{value:.2f}" for value in values) + " |")
    text += ["", "## Slowest frames", "", "Exclusive stage times below do not overlap.", ""]
    for name, rows in worst.items():
        text += ["### " + name, ""]
        for row in rows[:3]:
            top = sorted(row["stages"].items(), key=lambda item: -item[1]["self_ms"])[:6]
            text.append(f"- Frame {row['frame']} ({row['control']['phase']}): {row['interval_ms']:.2f} ms; " +
                        ", ".join(f"{key} {value['self_ms']:.2f}" for key, value in top) + ".")
            text.append("  Counts: " + ", ".join(f"{key}={value}" for key, value in row["counts"].items()) + ".")
        text.append("")
    args.output.with_suffix(".md").write_text("\n".join(text) + "\n")
    print(args.output.with_suffix(".md"))


if __name__ == "__main__":
    main()
