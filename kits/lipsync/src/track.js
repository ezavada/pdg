'use strict';

// Kokoro/Misaki English input, not arbitrary IPA. Keep a compound phone as one
// inspectable item, with multiple mouth gestures inside its duration.
// Sources: https://github.com/hexgrad/misaki/blob/main/EN_PHONES.md
// https://github.com/hexgrad/kokoro/blob/main/kokoro/pipeline.py
const EXPANSIONS = Object.freeze({
    A: 'eɪ', I: 'aɪ', O: 'oʊ', Q: 'əʊ', W: 'aʊ', Y: 'ɔɪ',
    T: 'ɾ', 'ʤ': 'dʒ', 'ʧ': 'tʃ', 'ᵊ': 'ə', 'ᵻ': 'ɪ', g: 'ɡ'
});
const VOWELS = new Set(Array.from('aeiouyɑɐɒæɔəɛɜɪʊʌɨɯøœɘɤɞɵʉɶʏ'));

function parsePhones(text, map) {
    const segments = new Map(map.segments.map(s => [s.symbol, s]));
    const phones = [], boundaries = [];
    let stress = '', word = 0;
    const input = Array.from(text.trim().normalize('NFD'));
    for (let i = 0; i < input.length; ++i) {
        const ch = input[i];
        if (/\s/.test(ch)) { ++word; stress = ''; continue; }
        if (ch === 'ˈ' || ch === 'ˌ') { stress = ch; continue; }
        if (/[,:;.!?—…]/.test(ch)) {
            boundaries.push({after: phones.length, symbol: ch});
            stress = '';
            continue;
        }
        if (ch === 'ː' || ch === 'ˑ') {
            const previous = phones[phones.length - 1];
            if (!previous || previous.word !== word) throw Error('Length mark without a phoneme');
            previous.raw += ch;
            previous.ipa += ch;
            previous.weight *= ch === 'ː' ? 1.65 : 1.3;
            continue;
        }
        // Only modifiers present in the supported English input are accepted.
        // Reject unknown symbols rather than quietly inventing a mouth pose.
        if (ch === '̃') {
            const previous = phones[phones.length - 1];
            if (!previous || previous.word !== word) throw Error('Nasal mark without a phoneme');
            previous.raw += ch; previous.ipa += ch;
            continue;
        }
        let raw = ch, ipa = EXPANSIONS[ch] || ch;
        if (input[i + 1] === '͡' || input[i + 1] === '͜') {
            const second = input[i + 2];
            if (!second || !segments.has(second)) throw Error('Incomplete tied phoneme');
            raw += input[i + 1] + second;
            ipa += second; i += 2;
        }
        const parts = Array.from(ipa).map(symbol => {
            const segment = segments.get(symbol);
            if (!segment) throw Error('Unsupported Kokoro phoneme: ' + JSON.stringify(ch));
            return segment;
        });
        const vowel = parts.some(p => VOWELS.has(p.symbol));
        let weight = vowel ? (parts.length > 1 ? 1.8 : 1.25) : .7;
        if ('szʃʒfvθðmnŋlɹ'.includes(ipa)) weight = .95;
        if (ch === 'ᵊ') weight = .55;
        if (ch === 'T' || ch === 'ɾ') weight = .42;
        // Stress before an onset belongs to the upcoming vowel nucleus.
        const appliedStress = vowel ? stress : '';
        if (appliedStress) { weight *= appliedStress === 'ˈ' ? 1.3 : 1.12; stress = ''; }
        phones.push({index: phones.length, raw, ipa, stress: appliedStress, word,
            weight, poses: parts.map(p => p.pose), name: parts.map(p => p.name).join(' → ')});
    }
    if (!phones.length) throw Error('No phonemes in input');
    return {text: text.trim(), phones, boundaries};
}

// Read chunked RIFF, not a hard-coded 44-byte header. Supplied files are PCM16.
function readWave(buffer) {
    if (buffer.length < 12 || buffer.toString('ascii', 0, 4) !== 'RIFF' ||
        buffer.toString('ascii', 8, 12) !== 'WAVE') throw Error('Expected a RIFF WAVE file');
    let fmt, data;
    for (let at = 12; at + 8 <= buffer.length;) {
        const id = buffer.toString('ascii', at, at + 4), size = buffer.readUInt32LE(at + 4);
        const begin = at + 8, end = begin + size;
        if (end > buffer.length) throw Error('Truncated WAVE chunk');
        if (id === 'fmt ') {
            if (size < 16) throw Error('Truncated WAVE format');
            fmt = {format: buffer.readUInt16LE(begin), channels: buffer.readUInt16LE(begin + 2),
                rate: buffer.readUInt32LE(begin + 4), align: buffer.readUInt16LE(begin + 12),
                bits: buffer.readUInt16LE(begin + 14)};
        } else if (id === 'data') data = buffer.subarray(begin, end);
        at = end + (size & 1);
    }
    if (!fmt || !data || fmt.format !== 1 || fmt.bits !== 16 || !fmt.rate ||
        ![1, 2].includes(fmt.channels) || fmt.align !== fmt.channels * 2 || data.length % fmt.align)
        throw Error('Expected complete mono/stereo PCM16 audio');
    const frames = data.length / fmt.align, step = Math.max(1, Math.round(fmt.rate * .01));
    if (!frames) throw Error('Empty audio');
    const envelope = [];
    for (let i = 0; i < frames; i += step) {
        let sum = 0, peak = 0, count = 0;
        for (let j = i; j < Math.min(frames, i + step); ++j) {
            for (let channel = 0; channel < fmt.channels; ++channel) {
                const v = data.readInt16LE(j * fmt.align + channel * 2) / 32768;
                sum += v * v; peak = Math.max(peak, Math.abs(v)); ++count;
            }
        }
        envelope.push({start: i / fmt.rate, end: Math.min(frames, i + step) / fmt.rate,
            rms: Math.sqrt(sum / count), peak});
    }
    return {duration: frames / fmt.rate, rate: fmt.rate, channels: fmt.channels, envelope};
}

function findPauses(wave) {
    const threshold = Math.max(.002, Math.max(...wave.envelope.map(e => e.rms)) * .035);
    const pauses = [];
    let start = null;
    for (let i = 0; i <= wave.envelope.length; ++i) {
        const e = wave.envelope[i];
        if (e && e.rms < threshold) { if (start === null) start = e.start; }
        else if (start !== null) {
            const end = e ? e.start : wave.duration;
            // Short closures and unvoiced phones are not phrase pauses.
            if (end - start >= .14 || start === 0 || !e) {
                const left = start === 0 ? 0 : start + .025;
                const right = !e ? end : end - .025;
                if (right > left) pauses.push({start: left, end: right});
            }
            start = null;
        }
    }
    return pauses;
}

function buildTrack(parsed, wave, suppliedTiming) {
    if (suppliedTiming) return suppliedTrack(parsed, wave, suppliedTiming);
    const pauses = findPauses(wave), duration = wave.duration;
    const cumulative = [0];
    parsed.phones.forEach(p => cumulative.push(cumulative[cumulative.length - 1] + p.weight));
    const total = cumulative[cumulative.length - 1];
    const leading = pauses.find(p => p.start === 0), trailing = pauses.find(p => p.end === duration);
    const speechStart = leading ? leading.end : 0, speechEnd = trailing ? trailing.start : duration;
    if (speechEnd <= speechStart) throw Error('Audio contains no detectable speech');
    // Phrase punctuation is a relative hint. Anchor it only to an observed pause
    // near its weighted expected position; spaces do not force closures.
    const anchors = [{after: 0, time: speechStart}];
    for (const boundary of parsed.boundaries) {
        if (boundary.after <= anchors[anchors.length - 1].after || boundary.after >= parsed.phones.length) continue;
        const expected = speechStart + cumulative[boundary.after] / total * (speechEnd - speechStart);
        const candidates = pauses.filter(p => p.start > anchors[anchors.length - 1].time && p.end < speechEnd &&
            Math.abs((p.start + p.end) / 2 - expected) < Math.min(1.2, duration * .055));
        candidates.sort((a, b) => Math.abs((a.start + a.end) / 2 - expected) - Math.abs((b.start + b.end) / 2 - expected));
        if (candidates.length) anchors.push({after: boundary.after, time: (candidates[0].start + candidates[0].end) / 2});
    }
    anchors.push({after: parsed.phones.length, time: speechEnd});
    const phones = parsed.phones.map(p => ({...p}));
    for (let group = 1; group < anchors.length; ++group) {
        const left = anchors[group - 1], right = anchors[group], active = [];
        let cursor = left.time;
        for (const pause of pauses) {
            if (pause.end <= cursor || pause.start >= right.time) continue;
            if (pause.start > cursor) active.push({start: cursor, end: Math.min(pause.start, right.time)});
            cursor = Math.max(cursor, pause.end);
        }
        if (cursor < right.time) active.push({start: cursor, end: right.time});
        const activeLength = active.reduce((s, span) => s + span.end - span.start, 0);
        if (activeLength <= 0) throw Error('Timing group contains no speech');
        function at(fraction, isEnd) {
            let distance = Math.max(0, Math.min(1, fraction)) * activeLength;
            for (let i = 0; i < active.length; ++i) {
                const span = active[i], length = span.end - span.start;
                if (distance < length || (isEnd && distance <= length) || i === active.length - 1)
                    return span.start + Math.min(length, distance);
                distance -= length;
            }
        }
        const weight = cumulative[right.after] - cumulative[left.after];
        for (let i = left.after; i < right.after; ++i) {
            phones[i].start = at((cumulative[i] - cumulative[left.after]) / weight, false);
            phones[i].end = at((cumulative[i + 1] - cumulative[left.after]) / weight, true);
        }
    }
    return {...parsed, phones, pauses, duration, wave, timing: 'Estimated · stress, length + waveform'};
}

// Optional per-recording sidecar. A boundary file can be authored or exported
// from synthesis/alignment without replacing the input or animation code.
function suppliedTrack(parsed, wave, data) {
    if (data.version !== 1 || !Array.isArray(data.phones) || data.phones.length !== parsed.phones.length)
        throw Error('Timing sidecar must contain version 1 and one entry per parsed phoneme');
    let last = 0;
    const phones = parsed.phones.map((p, i) => {
        const t = data.phones[i];
        if (t.raw !== p.raw || !Number.isFinite(t.start) || !Number.isFinite(t.end) ||
            t.start < last || t.end <= t.start || t.end > wave.duration)
            throw Error('Invalid timing sidecar phoneme ' + (i + 1));
        last = t.end;
        return {...p, start: t.start, end: t.end};
    });
    const pauses = [];
    let time = 0;
    for (const p of phones) { if (p.start > time) pauses.push({start: time, end: p.start}); time = p.end; }
    if (time < wave.duration) pauses.push({start: time, end: wave.duration});
    return {...parsed, phones, pauses, duration: wave.duration, wave, timing: 'Supplied phoneme boundaries'};
}

function phoneAt(track, time) {
    if (time < 0 || time >= track.duration) return null;
    if (track.pauses.some(p => time >= p.start && time < p.end)) return null;
    let low = 0, high = track.phones.length - 1;
    while (low <= high) {
        const mid = (low + high) >> 1, p = track.phones[mid];
        if (time < p.start) high = mid - 1;
        else if (time >= p.end) low = mid + 1;
        else return p;
    }
    return null;
}

function gestureAt(phone, progress) {
    if (!phone) return 'P01';
    const phase = Math.min(phone.poses.length - 1, Math.floor(Math.max(0, progress) * phone.poses.length));
    return phone.poses[phase];
}

// Inspect speech and rests in recording order without changing phone numbers.
// A waveform pause may interrupt one estimated phone, leaving speech on both
// sides. Keep those portions as separate stops and merge adjacent rest spans.
function inspectionStops(track) {
    const stops = [], pauses = track.pauses || [];
    let cursor = 0, pauseIndex = 0;
    function add(phone, start, end) {
        const last = stops[stops.length - 1];
        start = Math.max(start, last ? last.end : 0);
        if (end <= start) return;
        if (last && last.phone === phone && Math.abs(last.end - start) < 1e-9) last.end = end;
        else stops.push({phone, start, end});
    }
    track.phones.forEach((phone, index) => {
        add(null, cursor, phone.start);
        cursor = phone.start;
        while (pauseIndex < pauses.length && pauses[pauseIndex].end <= cursor) ++pauseIndex;
        while (pauseIndex < pauses.length && pauses[pauseIndex].start < phone.end) {
            const pause = pauses[pauseIndex];
            add(index, cursor, Math.min(phone.end, pause.start));
            const restEnd = Math.min(phone.end, pause.end);
            add(null, Math.max(cursor, pause.start), restEnd);
            cursor = restEnd;
            if (pause.end > phone.end) break;
            ++pauseIndex;
        }
        add(index, cursor, phone.end);
        cursor = phone.end;
    });
    add(null, cursor, track.duration);
    // Endpoints are reachable even when speech touches an audio boundary.
    if (!stops.length || stops[0].phone !== null) stops.unshift({phone: null, start: 0, end: 0});
    stops.push({phone: null, start: track.duration, end: track.duration});
    return stops;
}

module.exports = {EXPANSIONS, parsePhones, readWave, findPauses, buildTrack, phoneAt, gestureAt, inspectionStops};
