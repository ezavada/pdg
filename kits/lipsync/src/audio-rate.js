'use strict';

// Keep one controllable PDG resource per original recording. The engine changes
// tempo while preserving pitch; all seeks stay in original media seconds.
function createAudioBank(Sound, files, onError) {
    const sounds = new Map();
    function soundFor(index) {
        if (!sounds.has(index)) {
            const sound = new Sound(files[index]);
            sound.onFailedToPlay(() => { onError(sound.getPlaybackError() || 'PDG could not play this recording'); return false; });
            sounds.set(index, sound);
        }
        return sounds.get(index);
    }
    return {
        soundFor,
        forSample(index) {
            let active = null;
            return {
                play(offset, speed = 1) {
                    this.stop();
                    try {
                        active = soundFor(index);
                        // start() retains the controllable resource voice;
                        // play() would create a detached independent voice.
                        active.stop(); active.setVolume(.8);
                        active.setPlaybackRate(speed);
                        active.skipTo(offset); active.start();
                        onError(active.getPlaybackError());
                    } catch (error) { onError(error.message); }
                },
                setSpeed(speed) {
                    if (!active) return;
                    try { active.setPlaybackRate(speed); onError(active.getPlaybackError()); }
                    catch (error) { onError(error.message); }
                },
                stop() { if (active) active.stop(); active = null; }
            };
        },
        close() { for (const sound of sounds.values()) sound.stop(); }
    };
}

module.exports = {createAudioBank};
