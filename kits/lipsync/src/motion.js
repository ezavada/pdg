'use strict';

const {inspectionStops} = require('./track');

// Merge repeated visemes while navigation retains individual speech/rest stops.
function poseSegments(track) {
    const result = [];
    function add(pose, start, end, rest = false) {
        if (end <= start) return;
        const last = result[result.length - 1];
        if (last && last.pose === pose && last.rest === rest && Math.abs(last.end - start) < 1e-9) last.end = end;
        else result.push({pose, start, end, rest});
    }
    for (const stop of inspectionStops(track)) {
        if (stop.phone === null) add('P01', stop.start, stop.end, true);
        else {
            const phone = track.phones[stop.phone], duration = phone.end - phone.start;
            phone.poses.forEach((pose, i) => add(pose,
                Math.max(stop.start, phone.start + duration * i / phone.poses.length),
                Math.min(stop.end, phone.start + duration * (i + 1) / phone.poses.length)));
        }
    }
    return result;
}

class PoseClock {
    constructor(sink, mode) { this.sink = sink; this.mode = mode; this.track = null; this.time = 0; this.pose = 'P01'; }
    sync(track, time, revision, heldPose = null) {
        const changed = track !== this.track || revision !== this.revision || heldPose !== this.heldPose || time < this.time - 1e-7;
        if (track !== this.track) this.segments = poseSegments(track);
        if (changed) {
            this.track = track; this.revision = revision; this.heldPose = heldPose;
            this.index = Math.max(0, this.segments.findIndex(segment => time < segment.end));
            this.pose = heldPose || (time >= track.duration ? 'P01' : this.segments[this.index].pose);
            this.time = time; this.sink.hold(this.pose, time >= track.duration ||
                (heldPose === null || heldPose === 'P01') && this.segments[this.index].rest); return;
        }
        if (heldPose !== null || time <= this.time) return;
        // Visit every crossed gesture boundary, even when a fast playback frame
        // spans several phonemes. PDG performs all interpolation between them.
        while (this.index + 1 < this.segments.length && this.segments[this.index + 1].start <= time) {
            const next = this.segments[++this.index];
            this.sink.advance(Math.max(0, next.start - this.time)); this.time = next.start;
            this.pose = next.pose;
            const duration = this.mode === 'step' ? 0 : Math.min(this.mode === 'tween' ? .07 : .035, (next.end - next.start) * .55);
            this.sink.transition(next.pose, duration, next.rest);
        }
        this.sink.advance(Math.max(0, time - this.time)); this.time = time;
        if (time >= track.duration) { this.pose = 'P01'; this.sink.hold('P01', true); }
    }
}

class MouthMotion {
    constructor(pdg, now = () => Number(process.hrtime.bigint()) / 1e9) {
        this.pdg = pdg; this.now = now; this.tweens = new Map(); this.tween = null; this.preview = null;
    }
    configure(mouth, mode) {
        this.cancelPreview();
        this.mouth = mouth; this.mode = mode;
        if (mode === 'tween' || mode === 'step' && mouth.componentBased) {
            if (!mouth.createRig) throw Error('This mouth does not support geometric tweening');
            if (!this.tweens.has(mouth)) {
                const scene = new this.pdg.Scene(); scene.setManual(true);
                this.tweens.set(mouth, {scene, rigs: new Map(mouth.ANGLES.map(angle => [angle, mouth.createRig(this.pdg, scene, angle)]))});
            }
            const tween = this.tween = this.tweens.get(mouth);
            this.sink = {
                hold: (id, rest) => { for (const rig of tween.rigs.values()) rig.setPose(id, 0, rest); },
                transition: (id, seconds, rest) => { for (const rig of tween.rigs.values()) rig.setPose(id, seconds, rest); },
                advance: seconds => {
                    // Scene caps a host update at 250 ms. Admit the full
                    // requested interval on this explicit animation clock.
                    while (seconds > 0) {
                        const delta = Math.min(seconds, .25);
                        tween.scene.advance(delta); seconds -= delta;
                    }
                }
            };
        } else {
            let from, target, elapsed = 0, duration = 0;
            const state = () => duration > 0 && elapsed < duration ? mouth.blend(from, target, elapsed / duration) : target;
            this.sink = {
                hold: (id, rest) => { target = mouth.poseState(id, rest); from = target; elapsed = duration = 0; },
                transition: (id, seconds, rest) => { from = state(); target = mouth.poseState(id, rest); duration = seconds; elapsed = 0; },
                advance: seconds => { elapsed += seconds; }, state
            };
        }
        this.clock = new PoseClock(this.sink, mode);
    }
    previewPose(id, seconds = 1, resting = false) {
        const duration = this.mode === 'step' ? 0 : seconds;
        this.sink.transition(id, duration, resting);
        this.preview = {id, duration, elapsed: 0, started: this.now()};
        this.clock.pose = id;
    }
    cancelPreview() { this.preview = null; }
    sync(track, time, revision, heldPose) {
        if (this.preview) {
            const preview = this.preview;
            const elapsed = Math.min(preview.duration, Math.max(preview.elapsed, this.now() - preview.started));
            this.sink.advance(elapsed - preview.elapsed); preview.elapsed = elapsed;
            if (elapsed < preview.duration) return;
            this.preview = null;
        }
        this.clock.sync(track, time, revision, heldPose);
    }
    draw(port, angle, bounds, guides) {
        if (this.mode === 'tween' || this.mode === 'step' && this.mouth.componentBased) this.tween.rigs.get(angle).draw(port, bounds, guides);
        else this.mouth.draw(this.pdg, port, this.sink.state(), angle, bounds, guides);
    }
    dispose() {
        this.cancelPreview();
        for (const tween of this.tweens.values()) {
            for (const rig of tween.rigs.values()) rig.dispose();
            tween.rigs.clear(); tween.scene.dispose();
        }
        this.tweens.clear(); this.tween = this.sink = this.clock = this.mouth = null;
    }
}

module.exports = {poseSegments, PoseClock, MouthMotion};
