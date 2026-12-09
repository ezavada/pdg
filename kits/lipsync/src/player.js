'use strict';

const {inspectionStops} = require('./track');

// One monotonic media clock drives both silent and audible playback. Audio is
// restarted at the current original-recording offset after seeks and audio
// toggles. Live speed changes use the same PDG voice. Playback speed scales
// elapsed time rather than counting frames.
class Player {
    constructor(track, audio, now) {
        this.track = track;
        this.stops = inspectionStops(track);
        this.audio = audio;
        this.now = now;
        this.origin = 0;
        this.speed = 1;
        this.playing = false;
        this.audible = true;
        this.selected = 0;
        this.stopIndex = this.stops.findIndex(stop => stop.phone === 0);
        this.position = this.stops[this.stopIndex].start;
        this.revision = 0;
    }
    get heldStop() { return this.stopIndex === null ? null : this.stops[this.stopIndex]; }
    time() {
        if (this.playing) {
            this.position = Math.min(this.track.duration, (this.now() - this.origin) * this.speed);
            if (this.position >= this.track.duration) { this.playing = false; this.audio.stop(); this.selected = null; this.stopIndex = null; }
        }
        return this.position;
    }
    play() {
        if (this.playing) return;
        if (this.position >= this.track.duration) { this.position = 0; ++this.revision; }
        this.selected = null;
        this.stopIndex = null;
        this.origin = this.now() - this.position / this.speed;
        this.playing = true;
        if (this.audible) this.audio.play(this.position, this.speed);
    }
    pause() { this.time(); this.playing = false; this.audio.stop(); }
    toggle() { if (this.playing) this.pause(); else this.play(); }
    seek(time) {
        if (!Number.isFinite(time)) throw Error('Seek requires finite seconds');
        const wasPlaying = this.playing;
        this.pause();
        this.position = Math.max(0, Math.min(this.track.duration, time));
        ++this.revision;
        this.selected = null;
        this.stopIndex = null;
        if (wasPlaying && this.position < this.track.duration) this.play();
    }
    select(index) {
        const phone = Math.max(0, Math.min(this.track.phones.length - 1, index));
        return this.selectStop(this.stops.findIndex(stop => stop.phone === phone));
    }
    selectStop(index) {
        this.pause();
        this.stopIndex = Math.max(0, Math.min(this.stops.length - 1, index));
        const stop = this.heldStop;
        this.selected = stop.phone;
        this.position = stop.start;
        ++this.revision;
        return stop;
    }
    stepTarget(direction) {
        const time = this.time();
        let current = this.stopIndex;
        if (current === null) {
            current = this.stops.findIndex(stop => time < stop.end);
            if (current < 0) current = this.stops.length - 1;
        }
        const target = current + (direction < 0 ? -1 : 1);
        return target < 0 || target >= this.stops.length ? null : target;
    }
    step(direction) {
        this.pause();
        const target = this.stepTarget(direction);
        if (target === null) return false;
        this.selectStop(target); return true;
    }
    setAudible(value) {
        const position = this.time();
        this.audible = !!value;
        this.audio.stop();
        if (this.playing && this.audible) this.audio.play(position, this.speed);
    }
    setSpeed(speed) {
        if (!Number.isFinite(speed) || speed <= 0) throw Error('Playback speed requires a positive finite number');
        if (speed === this.speed) return;
        const position = this.time();
        this.speed = speed;
        if (this.playing) {
            this.origin = this.now() - position / speed;
            if (this.audible) this.audio.setSpeed(speed);
        }
    }
    replace(track, audio) {
        this.pause(); this.track = track; this.audio = audio;
        this.stops = inspectionStops(track);
        this.stopIndex = this.stops.findIndex(stop => stop.phone === 0);
        this.position = this.heldStop.start; this.selected = 0;
        ++this.revision;
    }
}
module.exports = Player;
