'use strict';
const assert = require('assert');
const fs = require('fs');
const path = require('path');
const {parsePhones, readWave, buildTrack, phoneAt, gestureAt, inspectionStops} = require('./src/track');
const Player = require('./src/player');
const {createAudioBank} = require('./src/audio-rate');
const mouth = require('./src/realistic/mouth');
const map = require('./ipa-viseme-map.json');
let checks = 0;
function test(name, fn) { fn(); ++checks; console.log('PASS ' + name); }
const parse = text => parsePhones(text, map);

test('Kokoro shorthands are complete phonemes with ordered gestures', () => {
    const p = parse('A I O Q W Y T ʤ ʧ ᵊ ᵻ').phones;
    assert.deepStrictEqual(p.map(p => p.ipa), ['eɪ', 'aɪ', 'oʊ', 'əʊ', 'aʊ', 'ɔɪ', 'ɾ', 'dʒ', 'tʃ', 'ə', 'ɪ']);
    assert.deepStrictEqual(p[7].poses, ['P05', 'P06']);
    assert.strictEqual(gestureAt(p[7], .1), 'P05');
    assert.strictEqual(gestureAt(p[7], .9), 'P06');
    assert.strictEqual(gestureAt(p[7], 1), 'P06');
    assert.strictEqual(gestureAt(null, 0), 'P01');
});
test('Stress, length, muted schwa, punctuation and ties retain their meaning', () => {
    const p = parse('i ˌi ˈi iː iˑ ᵊ ə t͡ʃ, d͜ʒ.').phones;
    assert.strictEqual(p.length, 9);
    assert(p[2].weight > p[1].weight && p[1].weight > p[0].weight);
    assert(p[3].weight > p[4].weight && p[4].weight > p[0].weight);
    assert(p[5].weight < p[6].weight);
    assert.deepStrictEqual(p[7].poses, ['P05', 'P06']);
    assert.strictEqual(parse('ˈkɔ').phones[1].stress, 'ˈ');
    assert.strictEqual(parse('ˈk ɔ').phones[1].stress, '');
    assert.strictEqual(parse('ã').phones[0].raw, 'ã');
    assert.throws(() => parse('a🙂'), /Unsupported/);
    assert.throws(() => parse('ːa'), /Length/);
    assert.throws(() => parse('t͡'), /Incomplete/);
    assert.throws(() => parse(' '), /No phonemes/);
});

function waveFixture(amplitudes) {
    const rate = 1000, samples = amplitudes.flatMap(([milliseconds, amplitude]) => Array(milliseconds).fill(amplitude));
    const pcm = Buffer.alloc(samples.length * 2);
    samples.forEach((v, i) => pcm.writeInt16LE(v, i * 2));
    const fmt = Buffer.alloc(16);
    fmt.writeUInt16LE(1, 0); fmt.writeUInt16LE(1, 2); fmt.writeUInt32LE(rate, 4);
    fmt.writeUInt32LE(rate * 2, 8); fmt.writeUInt16LE(2, 12); fmt.writeUInt16LE(16, 14);
    function chunk(id, bytes) {
        const h = Buffer.alloc(8); h.write(id); h.writeUInt32LE(bytes.length, 4);
        return Buffer.concat([h, bytes, Buffer.alloc(bytes.length % 2)]);
    }
    const body = Buffer.concat([Buffer.from('WAVE'), chunk('JUNK', Buffer.from([1])), chunk('fmt ', fmt), chunk('data', pcm)]);
    const riff = Buffer.alloc(8); riff.write('RIFF'); riff.writeUInt32LE(body.length, 4);
    return Buffer.concat([riff, body]);
}
const fixture = waveFixture([[200, 0], [400, 10000], [300, 0], [400, 10000], [200, 0]]);
test('RIFF chunks, duration, waveform, actual silence and phrase anchors', () => {
    const wave = readWave(fixture), track = buildTrack(parse('a i, u o'), wave);
    assert.strictEqual(wave.duration, 1.5);
    assert.strictEqual(wave.rate, 1000);
    assert.strictEqual(track.phones.length, 4);
    assert.strictEqual(phoneAt(track, 0), null);
    assert.strictEqual(phoneAt(track, .75), null);
    assert.strictEqual(phoneAt(track, 1.5), null);
    assert.strictEqual(phoneAt(track, .3).index, 0);
    assert.strictEqual(phoneAt(track, 1.1).index, 3);
    assert(track.phones[1].end <= .75 && track.phones[2].start >= .75);
    assert.throws(() => readWave(fixture.subarray(0, 30)), /Truncated/);
    assert.throws(() => readWave(Buffer.from('no')), /RIFF/);
    assert.throws(() => buildTrack(parse('a'), readWave(waveFixture([[200, 0]]))), /no detectable speech/);
});

const tracks = [];
test('Both supplied inputs map without omissions; all recordings get their own track', () => {
    for (const name of ['female', 'male', 'uk-female']) {
        const text = fs.readFileSync(path.join(__dirname, name.startsWith('uk') ? 'test-ipa-uk.txt' : 'test-ipa.txt'), 'utf8');
        const wave = readWave(fs.readFileSync(path.join(__dirname, 'test-ipa-' + name + '.wav')));
        const parsed = parse(text), track = buildTrack(parsed, wave);
        tracks.push(track);
        assert.strictEqual(track.phones.length, name.startsWith('uk') ? 273 : 275);
        assert.strictEqual(track.duration, {female: 24.775, male: 21.3, 'uk-female': 22.9}[name]);
        let last = 0;
        for (const p of track.phones) {
            assert(p.start >= last - 1e-10 && p.end > p.start && p.end <= track.duration);
            last = p.end;
            assert(p.poses.every(id => map.poses.some(pose => pose.id === id)));
            // Every parsed phoneme remains selectable even if adjacent poses match.
            assert.strictEqual(p.index, track.phones.indexOf(p));
        }
        for (const pause of track.pauses) assert.strictEqual(phoneAt(track, (pause.start + pause.end) / 2), null);
    }
    assert.notStrictEqual(tracks[0].phones[50].start, tracks[1].phones[50].start);
});
test('Supplied timing overrides estimates and rejects mismatches or invalid boundaries', () => {
    const parsed = parse('a i'), wave = readWave(fixture);
    const data = {version: 1, phones: [{raw: 'a', start: .2, end: .5}, {raw: 'i', start: .9, end: 1.2}]};
    const track = buildTrack(parsed, wave, data);
    assert.strictEqual(track.phones[0].start, .2);
    assert.strictEqual(phoneAt(track, .7), null);
    assert.strictEqual(phoneAt(track, .3).raw, 'a');
    assert.throws(() => buildTrack(parsed, wave, {...data, version: 2}), /version 1/);
    assert.throws(() => buildTrack(parsed, wave, {...data, phones: [data.phones[0]]}), /one entry/);
    for (const change of [{raw: 'b'}, {start: .1}, {end: 1.6}, {start: NaN}, {end: .9}]) {
        assert.throws(() => buildTrack(parsed, wave, {...data, phones: [data.phones[0], {...data.phones[1], ...change}]}), /Invalid timing/);
    }
});
test('Play, pause, seek, mute, end and sample switching share a monotonic media clock', () => {
    let now = 10;
    const calls = [], audio = {play: offset => calls.push(['play', offset]), stop: () => calls.push(['stop'])};
    const p = new Player(tracks[0], audio, () => now);
    p.play(); const initial = p.position;
    now += .5; assert(Math.abs(p.time() - initial - .5) < 1e-9);
    p.pause(); const paused = p.time();
    now += 20; assert.strictEqual(p.time(), paused);
    p.play(); assert.strictEqual(calls.at(-1)[1], paused);
    p.seek(7); assert(p.playing); assert.strictEqual(calls.at(-1)[1], 7);
    p.setAudible(false); assert.deepStrictEqual(calls.at(-1), ['stop']);
    now += .3; assert(Math.abs(p.time() - 7.3) < 1e-9);
    p.setAudible(true); assert(Math.abs(calls.at(-1)[1] - 7.3) < 1e-9);
    p.select(40); assert(!p.playing && p.selected === 40);
    p.step(-1); assert.strictEqual(p.selected, 39);
    p.select(-100); assert.strictEqual(p.selected, 0);
    p.select(10000); assert.strictEqual(p.selected, 274);
    p.seek(tracks[0].duration); assert(!p.playing);
    p.play(); assert.strictEqual(calls.at(-1)[1], 0);
    now += 100; assert.strictEqual(p.time(), tracks[0].duration); assert(!p.playing);
    assert.deepStrictEqual(calls.at(-1), ['stop']);
    p.play(); p.replace(tracks[2], audio);
    assert(!p.playing && p.selected === 0 && p.track === tracks[2]);
    assert.throws(() => p.seek(NaN), /finite/);
});
test('Stepping from silence picks the next/previous phoneme without skipping', () => {
    const wave = readWave(fixture);
    const track = buildTrack(parse('a i'), wave, {version: 1, phones: [
        {raw: 'a', start: .2, end: .5}, {raw: 'i', start: .9, end: 1.2}
    ]});
    const p = new Player(track, {play() {}, stop() {}}, () => 0);
    p.seek(.7); p.step(1, phoneAt(track, p.time())); assert.strictEqual(p.selected, 1);
    p.seek(.7); p.step(-1, phoneAt(track, p.time())); assert.strictEqual(p.selected, 0);
});
test('Arrows enter rests, cross gaps, and reach both audio endpoints in either direction', () => {
    const track = buildTrack(parse('a i'), readWave(fixture), {version: 1, phones: [
        {raw: 'a', start: .2, end: .5}, {raw: 'i', start: .9, end: 1.2}
    ]});
    const p = new Player(track, {play() {}, stop() {}}, () => 0);
    assert.deepStrictEqual(p.stops.map(s => [s.phone, s.start, s.end]), [
        [null, 0, .2], [0, .2, .5], [null, .5, .9], [1, .9, 1.2], [null, 1.2, 1.5], [null, 1.5, 1.5]
    ]);
    p.step(-1); assert.strictEqual(p.time(), 0); assert.strictEqual(p.selected, null);
    assert(p.heldStop); assert.strictEqual(p.step(-1), false);
    const forward = [p.time()];
    while (p.step(1)) forward.push(p.time());
    assert.deepStrictEqual(forward, [0, .2, .5, .9, 1.2, 1.5]);
    assert.strictEqual(p.selected, null); assert.strictEqual(p.step(1), false);
    const backward = [p.time()];
    while (p.step(-1)) backward.push(p.time());
    assert.deepStrictEqual(backward, forward.slice().reverse());
    p.seek(.7); assert.strictEqual(p.heldStop, null);
    p.step(1); assert.strictEqual(p.time(), .9);
    p.seek(.7); p.step(-1); assert.strictEqual(p.time(), .2);

    const unpadded = {duration: 1, phones: [{start: 0, end: 1, poses: ['P09']}]};
    const q = new Player(unpadded, {play() {}, stop() {}}, () => 0);
    q.step(-1); assert.strictEqual(q.time(), 0); assert.strictEqual(q.heldStop.phone, null);
    q.step(1); assert.strictEqual(q.time(), 0); assert.strictEqual(q.selected, 0);
    q.step(1); assert.strictEqual(q.time(), 1); assert.strictEqual(q.heldStop.phone, null);
});
test('Inspection preserves speech on both sides of pauses inside an estimated compound phone', () => {
    const track = {duration: 1.5, pauses: [{start: .6, end: .9}], phones: [
        {index: 0, start: .2, end: 1.3, poses: ['P07', 'P09']}, {index: 1, start: 1.3, end: 1.4, poses: ['P06']}
    ]};
    const p = new Player(track, {play() {}, stop() {}}, () => 0);
    p.step(1); assert.strictEqual(p.time(), .6); assert.strictEqual(p.heldStop.phone, null);
    p.step(1); assert.strictEqual(p.time(), .9); assert.strictEqual(p.selected, 0);
    const phone = track.phones[p.selected];
    assert.strictEqual(gestureAt(phone, (p.time() - phone.start) / (phone.end - phone.start)), 'P09');
    p.step(1); assert.strictEqual(p.selected, 1);
    p.step(-1); assert.strictEqual(p.time(), .9); assert.strictEqual(p.selected, 0);
    p.step(-1); assert.strictEqual(p.time(), .6); assert.strictEqual(p.heldStop.phone, null);
    p.step(-1); assert.strictEqual(p.time(), .2); assert.strictEqual(p.selected, 0);
});
test('All three recordings expose every phoneme, waveform pause and endpoint as reversible stops', () => {
    for (const track of tracks) {
        const stops = inspectionStops(track);
        assert.strictEqual(new Set(stops.map(s => s.phone).filter(p => p !== null)).size, track.phones.length);
        assert.strictEqual(stops[0].start, 0); assert.strictEqual(stops.at(-1).start, track.duration);
        for (const pause of track.pauses) assert(stops.some(s => s.phone === null && s.start <= pause.start + 1e-9 && s.end >= pause.end - 1e-9));
        for (const stop of stops) if (stop.end > stop.start) {
            const phone = phoneAt(track, (stop.start + stop.end) / 2);
            assert.strictEqual(phone, stop.phone === null ? null : track.phones[stop.phone]);
        }
        const p = new Player(track, {play() {}, stop() {}}, () => 0);
        p.selectStop(0);
        for (let i = 1; i < stops.length; ++i) {
            assert(p.step(1)); assert.strictEqual(p.stopIndex, i); assert.deepStrictEqual(p.heldStop, stops[i]);
        }
        assert.strictEqual(p.step(1), false);
        for (let i = stops.length - 2; i >= 0; --i) { assert(p.step(-1)); assert.strictEqual(p.stopIndex, i); }
        assert.strictEqual(p.step(-1), false);
    }
});
test('Playback speed preserves original-time seeking, pause, stepping and sample changes', () => {
    let now = 10;
    const calls = [], audio = {play: (offset, speed) => calls.push(['play', offset, speed]),
        setSpeed: speed => calls.push(['rate', speed]), stop: () => calls.push(['stop'])};
    const p = new Player(tracks[0], audio, () => now);
    p.setSpeed(.5); assert.strictEqual(p.selected, 0);
    p.play(); const initial = p.position;
    assert.deepStrictEqual(calls.at(-1), ['play', initial, .5]);
    now += 2; assert(Math.abs(p.time() - initial - 1) < 1e-9);
    const before = p.time(); p.setSpeed(2);
    assert(Math.abs(p.time() - before) < 1e-9);
    assert.deepStrictEqual(calls.at(-1), ['rate', 2], 'Live speed changes keep the existing voice');
    now += .25; assert(Math.abs(p.time() - before - .5) < 1e-9);
    p.seek(7); assert(p.playing); assert.deepStrictEqual(calls.at(-1), ['play', 7, 2]);
    now += .25; p.pause(); const held = p.time();
    p.setSpeed(.75); now += 20; assert.strictEqual(p.time(), held);
    p.play(); p.setAudible(false); p.setSpeed(1.5);
    assert.deepStrictEqual(calls.at(-1), ['stop']);
    now += 2; assert(Math.abs(p.time() - held - 3) < 1e-9);
    p.setAudible(true); assert.deepStrictEqual(calls.at(-1), ['play', p.time(), 1.5]);
    p.select(40); p.step(1); assert.strictEqual(p.selected, 41); assert(!p.playing);
    p.replace(tracks[2], audio); assert.strictEqual(p.speed, 1.5); assert.strictEqual(p.selected, 0);
    p.seek(tracks[2].duration - .1); p.play(); now += 1;
    assert.strictEqual(p.time(), tracks[2].duration); assert(!p.playing);
    assert.deepStrictEqual(calls.at(-1), ['stop']);
    for (const speed of [0, -1, NaN, Infinity]) assert.throws(() => p.setSpeed(speed), /positive finite/);
});
test('Speed controls use the original resource, native rates and original-time offsets', () => {
    const sourceFile = path.join(__dirname, 'test-ipa-female.wav');
    const created = [];
    class FakeSound {
        constructor(file) { this.file = file; this.starts = 0; created.push(this); }
        setPlaybackRate(value) { this.rate = value; }
        onFailedToPlay() {}
        stop() { this.playing = false; }
        setVolume() {}
        skipTo(value) { this.offset = value; }
        start() { this.playing = true; ++this.starts; }
        getPlaybackError() { return ''; }
    }
    const errors = [], bank = createAudioBank(FakeSound, [sourceFile], error => { if (error) errors.push(error); });
    try {
        const audio = bank.forSample(0);
        audio.play(6, 1);
        const sound = bank.soundFor(0);
        assert.strictEqual(sound.file, sourceFile);
        for (const speed of [.5, .713, 1, 1.234567, 1.91, 2]) {
            audio.setSpeed(speed);
            assert.strictEqual(sound.rate, speed);
            assert.strictEqual(sound.offset, 6, 'Rate changes keep the original media offset');
            assert.strictEqual(sound.starts, 1, 'Rate changes do not restart playback');
        }
        audio.stop(); audio.setSpeed(.5);
        assert(!sound.playing, 'Paused rate changes never start audio');
        audio.play(9, .5);
        assert.strictEqual(sound.offset, 9, 'Seeks are independent of tempo');
        assert.strictEqual(sound.rate, .5);
        assert.strictEqual(sound.starts, 2);
        assert.strictEqual(created.length, 1, 'All rates share one original resource');
        assert.deepStrictEqual(errors, []);
    } finally { bank.close(); }
    assert(created.every(sound => !sound.playing), 'Closing stops every resource');
});
test('All visemes and blends keep the upper dental arch fixed in every view', () => {
    assert.deepStrictEqual(Object.keys(mouth.POSES), map.poses.map(p => p.id));
    for (const angle of mouth.ANGLES) {
        const reference = mouth.geometry('P01', angle);
        for (const id of Object.keys(mouth.POSES)) {
            for (const t of [0, .25, .5, .75, 1]) {
                const geometry = mouth.geometry(mouth.blend(mouth.poseState('P01'), mouth.poseState(id), t), angle);
                assert.deepStrictEqual(geometry.upperTeeth, reference.upperTeeth, angle + ' ' + id + ': upper teeth drift');
                assert.deepStrictEqual(geometry.anchor, reference.anchor);
                for (const field of ['opening', 'outer', 'top', 'bottom']) {
                    if (geometry[field]) assert(geometry[field].every(p => Number.isFinite(p.x) && Number.isFinite(p.y)));
                }
            }
        }
        const closed = mouth.geometry('P01', angle), open = mouth.geometry('P09', angle);
        assert(Math.max(...open.outer.map(p => p.y)) > Math.max(...closed.outer.map(p => p.y)) + 90);
        assert.notDeepStrictEqual(open.lowerTeeth, closed.lowerTeeth);
        assert.strictEqual(closed.opening.length, 0, 'closed lips occlude teeth');
    }
});
test('Reconstructed outlines retain source provenance and use one dental reference per camera', () => {
    const crypto = require('crypto');
    for (const [file, hash] of Object.entries(mouth.traces.source)) {
        const actual = crypto.createHash('sha256').update(fs.readFileSync(path.join(__dirname, file))).digest('hex');
        assert.strictEqual(actual, hash, 'Traces must match source ' + file);
    }
    for (const angle of mouth.ANGLES) {
        assert.strictEqual(mouth.dental.views[angle].source, 'poses/P07-' + angle + '.png');
        const reference = mouth.geometry('P07', angle).lowerTeeth[0];
        for (const id of Object.keys(mouth.POSES)) {
            const p = mouth.traces.views[angle].poses[id];
            assert(p.layers.length > 100 && p.outer.length > 20, 'Detailed illustrated contours');
            assert(p.quality.meanError < 8, angle + ' ' + id + ': reconstruction error');
            const lower = mouth.geometry(id, angle).lowerTeeth[0];
            assert.strictEqual(lower.length, reference.length);
            for (let i = 1; i < lower.length; ++i) {
                const d = Math.hypot(lower[i].x - lower[0].x, lower[i].y - lower[0].y);
                const r = Math.hypot(reference[i].x - reference[0].x, reference[i].y - reference[0].y);
                assert(Math.abs(d - r) < 1e-8, 'The lower dental arch moves rigidly');
            }
        }
    }
    assert.notDeepStrictEqual(mouth.dental.views.front.upper.contour, mouth.dental.views['45deg'].upper.contour);
    assert.notDeepStrictEqual(mouth.dental.views.front.upper.contour, mouth.dental.views.side.upper.contour);
});
test('Drawn forms keep three-tone materials, compact geometry and stable editable slots', () => {
    const drawn = require('./src/drawn/mouth'), mouths = require('./src/mouths');
    assert.deepStrictEqual(mouths.styles.map(s => s.id).sort(), ['anime', 'cartoon', 'drawn', 'realistic']);
    assert.deepStrictEqual(mouths.styles.find(s => s.id === 'drawn').transitions, ['step', 'tween']);
    assert.strictEqual(mouths.styles.find(s => s.id === 'realistic').defaultTransition, 'dissolve');
    assert(mouths.styles.find(s => s.id === 'realistic').transitions.includes('tween'), 'Component surfaces support compact geometric morphing');
    assert.throws(() => mouths.load('missing'), /Unknown mouth style/);
    for (const material of Object.values(drawn.data.palette)) assert(material.length <= 3);
    for (const angle of drawn.ANGLES) {
        const baseline = drawn.geometry('P01', angle), slots = baseline.layers.map(l => [l.id, l.points.length]);
        for (const id of Object.keys(drawn.POSES)) {
            const g = drawn.geometry(id, angle), visible = g.layers.filter(l => l.visible);
            assert.deepStrictEqual(g.layers.map(l => [l.id, l.points.length]), slots, 'Stable per-camera correspondence');
            assert.deepStrictEqual(g.upperTeeth, baseline.upperTeeth, 'Fixed canonical upper teeth');
            assert(visible.length <= 30, angle + ' ' + id + ': shape budget');
            assert(visible.reduce((n, l) => n + l.points.length, 0) <= 1500, 'Visible vertex budget');
            assert(drawn.data.views[angle].poses[id].silhouetteIoU >= .98, 'Retain source silhouette');
            for (const layer of g.layers) {
                assert(layer.tone >= 0 && layer.tone <= 2);
                assert(drawn.data.palette[layer.material][layer.tone]);
                assert(layer.points.every(p => p.length === 2 && p.every(Number.isFinite)));
            }
        }
        assert.strictEqual(baseline.opening.length, 0);
    }
    assert.strictEqual(drawn.data.dentalReferenceSha256, mouth.traces.dentalReferenceSha256);
    assert.strictEqual(typeof drawn.createRig, 'function');
});
test('Mouth gesture clock crosses all boundaries and uses original media seconds once', () => {
    const {poseSegments, PoseClock} = require('./src/motion');
    const track = {duration: 2, phones: [
        {start: .2, end: .6, poses: ['P07', 'P06']},
        {start: .6, end: 1, poses: ['P06']},
        {start: 1.2, end: 1.8, poses: ['P09']}
    ]};
    assert.deepStrictEqual(poseSegments(track).map(({pose, start, end}) => [pose, start, end]), [
        ['P01', 0, .2], ['P07', .2, .4], ['P06', .4, 1], ['P01', 1, 1.2], ['P09', 1.2, 1.8], ['P01', 1.8, 2]
    ]);
    const events = [], deltas = [];
    const clock = new PoseClock({hold: id => events.push(['hold', id]), transition: (id, seconds) => events.push(['to', id, seconds]), advance: seconds => deltas.push(seconds)}, 'tween');
    clock.sync(track, 0, 0, null); clock.sync(track, 1.5, 0, null);
    assert.deepStrictEqual(events.map(event => event.slice(0, 2)), [['hold', 'P01'], ['to', 'P07'], ['to', 'P06'], ['to', 'P01'], ['to', 'P09']]);
    assert(Math.abs(deltas.reduce((a, b) => a + b, 0) - 1.5) < 1e-10);
    assert(events.filter(event => event[0] === 'to').every(event => event[2] > 0 && event[2] <= .07));
    const count = deltas.length; clock.sync(track, 1.5, 0, null); assert.strictEqual(deltas.length, count, 'Paused frames cannot advance animation');
    const eventCount = events.length; clock.sync(track, 1.5 - 1e-12, 0, null);
    assert.strictEqual(events.length, eventCount, 'Clock rounding cannot restart a transition');
    clock.sync(track, .3, 1, 'P06'); assert.deepStrictEqual(events.at(-1), ['hold', 'P06']);
    clock.sync(track, .3, 1, null); assert.deepStrictEqual(events.at(-1), ['hold', 'P07']);
    clock.sync(track, 2, 2, null); assert.deepStrictEqual(events.at(-1), ['hold', 'P01']);
    assert.strictEqual(deltas.length, count, 'Seeking snaps instead of replaying elapsed speech');

    let now = 0;
    const p = new Player(track, {play() {}, stop() {}, setSpeed() {}}, () => now);
    const timed = [], follow = new PoseClock({hold() {}, transition() {}, advance: seconds => timed.push(seconds)}, 'tween');
    p.setAudible(false); p.play(); follow.sync(track, p.time(), p.revision, null);
    now += .1; follow.sync(track, p.time(), p.revision, null);
    p.setSpeed(2); now += .1; follow.sync(track, p.time(), p.revision, null);
    assert(Math.abs(timed.reduce((a, b) => a + b, 0) - .3) < 1e-10, 'Playback speed applies once to geometry');
    p.pause(); const frozen = p.time(); now += 20; follow.sync(track, p.time(), p.revision, null); assert.strictEqual(p.time(), frozen);
    const prior = p.revision; p.seek(.7); assert(p.revision > prior); follow.sync(track, p.time(), p.revision, null);
    assert(Math.abs(timed.reduce((a, b) => a + b, 0) - .3) < 1e-10);
});
test('Motion excludes waveform pauses inside phonemes in every transition mode', () => {
    const {poseSegments, PoseClock} = require('./src/motion');
    const compound = {duration: 2, pauses: [{start: .3, end: .5}, {start: .8, end: 1.2}], phones: [
        {start: .1, end: 1.5, poses: ['P03', 'P07']}
    ]};
    const segments = poseSegments(compound);
    for (const time of [.05, .2, .3, .4, .5, .7, .8, 1, 1.2, 1.4, 1.5, 1.9]) {
        const phone = phoneAt(compound, time);
        const expected = gestureAt(phone, phone ? (time - phone.start) / (phone.end - phone.start) : 0);
        assert.strictEqual(segments.find(s => time >= s.start && time < s.end).pose, expected);
    }
    for (const track of tracks) {
        const segments = poseSegments(track);
        // Check every boundary and interior interval, including waveform silence
        // inside a phone's estimated start/end span and supplied-timing gaps.
        const boundaries = [...new Set([0, track.duration, ...track.pauses.flatMap(p => [p.start, p.end]),
            ...track.phones.flatMap(p => p.poses.map((_, i) => p.start + (p.end - p.start) * i / p.poses.length).concat(p.end))])].sort((a, b) => a - b);
        for (let i = 0; i + 1 < boundaries.length; ++i) {
            const start = boundaries[i], end = boundaries[i + 1];
            if (end - start < 1e-9) continue;
            const time = (start + end) / 2, phone = phoneAt(track, time);
            const expected = gestureAt(phone, phone ? (time - phone.start) / (phone.end - phone.start) : 0);
            assert.strictEqual(segments.find(s => time >= s.start && time < s.end).pose, expected, 'Motion agrees with the inspector at ' + time);
        }
        for (const mode of ['step', 'dissolve', 'tween']) {
            let target;
            const clock = new PoseClock({hold: id => { target = id; }, transition: id => { target = id; }, advance() {}}, mode);
            clock.sync(track, 0, 0, null);
            for (const pause of track.pauses) {
                const time = (pause.start + pause.end) / 2;
                clock.sync(track, time, 0, null);
                assert.strictEqual(target, 'P01', mode + ': playback enters rest at ' + time);
                clock.sync(track, time, 0, null);
                assert.strictEqual(target, 'P01', mode + ': pausing retains rest');
                clock.sync(track, time, 1, null);
                assert.strictEqual(target, 'P01', mode + ': seeking enters rest');
                clock.sync(track, time, 1, 'P03');
                assert.strictEqual(target, 'P03', 'Explicit phoneme inspection still holds its authored pose');
                clock.sync(track, time, 0, null);
            }
        }
    }
    const track = tracks[0], time = 17.271;
    assert.strictEqual(phoneAt(track, time), null);
    assert.strictEqual(poseSegments(track).find(s => time >= s.start && time < s.end).pose, 'P01', 'Reported US female pause must not hold the th pose');
});
test('Slow transition previews advance in real seconds while media and speed stay held', () => {
    const {MouthMotion} = require('./src/motion');
    let now = 0;
    const motion = new MouthMotion(null, () => now);
    const track = {duration: 3, phones: [{start: 0, end: 1, poses: ['P01']},
        {start: 1, end: 2, poses: ['P09']}, {start: 2, end: 3, poses: ['P06']}]};
    motion.configure(mouth, 'dissolve'); motion.sync(track, 0, 0, 'P01');
    motion.previewPose('P09'); motion.sync(track, 1, 1, 'P09');
    assert.strictEqual(motion.sink.state().P01, 1, 'Preview starts at the visible source');
    now = .5; motion.sync(track, 1, 1, 'P09');
    assert.strictEqual(motion.sink.state().P01, .5);
    assert.strictEqual(motion.sink.state().P09, .5, 'Paused media still allows a one-second preview');
    motion.sync(track, 1, 1, 'P09'); assert.strictEqual(motion.sink.state().P09, .5, 'Repeated sync cannot advance twice');
    motion.previewPose('P06'); motion.sync(track, 2, 2, 'P06');
    assert.strictEqual(motion.sink.state().P09, .5, 'A second preview starts from the visible in-between');
    now = 1; motion.sync(track, 2, 2, 'P06');
    assert.strictEqual(motion.sink.state().P01, .25);
    assert.strictEqual(motion.sink.state().P09, .25);
    assert.strictEqual(motion.sink.state().P06, .5);
    now = 1.5; motion.sync(track, 2, 2, 'P06');
    assert.strictEqual(motion.preview, null); assert.strictEqual(motion.sink.state().P06, 1);
    now = 100; motion.sync(track, 2, 2, 'P06'); assert.strictEqual(motion.sink.state().P06, 1, 'Completion holds the destination');
    motion.previewPose('P09'); now += .2; motion.sync(track, 1, 3, 'P09');
    motion.cancelPreview(); motion.sync(track, .2, 4, null);
    assert.strictEqual(motion.sink.state().P01, 1, 'Seeking cancels the preview and snaps to the new position');
    motion.configure(mouth, 'step'); motion.sync(track, 0, 0, 'P01');
    motion.previewPose('P09'); motion.sync(track, 1, 1, 'P09');
    assert.strictEqual(motion.preview, null); assert.strictEqual(motion.sink.state().P09, 1, 'Stepped mode remains instantaneous');
    motion.dispose();
});
test('Tween contours preserve authored silhouettes and keep fixed correspondence after corner alignment', () => {
    const {alignFamily, prepareGeometry, withHoles} = require('./src/drawn/rig');
    const drawn = require('./src/drawn/mouth');
    const family = alignFamily([[[0, 0], [2, -2], [4, 0], [2, 3]], [[0, 0], [1, -2], [3, -3], [5, 0], [4, 2], [2, 2]], [[0, 0], [0, 0], [0, 0]]]);
    assert(family.every(points => points.length === family[0].length));
    for (const p of [[0, 0], [2, -2], [4, 0], [2, 3]]) assert(family[0].some(q => q[0] === p[0] && q[1] === p[1]));
    assert(family[2].every(p => p[0] === 0 && p[1] === 0));
    const ring = withHoles([[0, 0], [10, 0], [10, 10], [0, 10]], [[[2, 2], [8, 2], [8, 8], [2, 8]]]);
    function inside(polygon, x, y) {
        let covered = false;
        for (let i = 0, j = polygon.length - 1; i < polygon.length; j = i++) {
            const a = polygon[i], b = polygon[j];
            if ((a[1] > y) !== (b[1] > y) && x < (b[0] - a[0]) * (y - a[1]) / (b[1] - a[1]) + a[0]) covered = !covered;
        }
        return covered;
    }
    assert(inside(ring, 1, 1)); assert(!inside(ring, 5, 5)); assert(!inside(ring, 12, 5));
    for (const angle of drawn.ANGLES) {
        const prepared = prepareGeometry(angle), baseline = Object.entries(prepared.P01.shapes).map(([id, shape]) => [id, shape.points.length]);
        for (const pose of Object.values(prepared)) {
            assert.deepStrictEqual(Object.entries(pose.shapes).map(([id, shape]) => [id, shape.points.length]), baseline);
            assert(Object.values(pose.shapes).every(shape => shape.points.every(p => p.every(Number.isFinite))));
            assert(!Object.keys(pose.shapes).some(id => id.startsWith('upper-teeth.') || id.startsWith('lower-teeth.')), 'Dental anatomy is separate from morphing visibility');
        }
    }
});
console.log(checks + ' lip sync checks passed.');
