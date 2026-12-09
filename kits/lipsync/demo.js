'use strict';
global._pdgNoAutoExit = true;
const pdg = require('pdg');
const fs = require('fs');
const path = require('path');
const {parsePhones, readWave, buildTrack, phoneAt} = require('./src/track');
const Player = require('./src/player');
const {MouthMotion} = require('./src/motion');
const {createAudioBank} = require('./src/audio-rate');
const MIN_SPEED = .5, MAX_SPEED = 2;
const speedSlider = {x: 926, y: 754, width: 196};
const mouths = require('./src/mouths');

const samples = [
    {id: 'us-female', label: 'US female', ipa: 'test-ipa.txt', wav: 'test-ipa-female.wav'},
    {id: 'us-male', label: 'US male', ipa: 'test-ipa.txt', wav: 'test-ipa-male.wav'},
    {id: 'uk-female', label: 'UK female', ipa: 'test-ipa-uk.txt', wav: 'test-ipa-uk-female.wav'}
];
const args = process.argv.slice(2), smoke = args.includes('--smoke');
const optionsArg = args.find(a => a.startsWith('--mouth-options='));
const mouthOptions = optionsArg ? JSON.parse(fs.readFileSync(path.resolve(optionsArg.slice(16)), 'utf8')) : {};
const instances = new Map();
function loadMouth(id) {
    if (!instances.has(id)) instances.set(id, mouths.createMouth({...mouthOptions, style: id}));
    return instances.get(id);
}
const mouthArg = args.find(a => a.startsWith('--mouth='));
let mouthStyle = mouthArg ? mouthArg.slice(8) : mouthOptions.style || 'drawn', mouth = loadMouth(mouthStyle);
const transitionModes = new Map(mouths.styles.map(style => [style.id, style.defaultTransition]));
const transitionArg = args.find(a => a.startsWith('--transition='));
if (transitionArg) {
    const mode = transitionArg.slice(13), style = mouths.styles.find(style => style.id === mouthStyle);
    if (!style.transitions.includes(mode)) throw Error('Use --transition=' + style.transitions.join(' or --transition=') + ' for ' + style.label + '.');
    transitionModes.set(mouthStyle, mode);
}
let transitionMode = transitionModes.get(mouthStyle);
const sampleArg = args.find(a => a.startsWith('--sample='));
let sampleIndex = sampleArg ? samples.findIndex(s => s.id === sampleArg.slice(9)) : 0;
if (sampleIndex < 0) throw Error('Unknown sample. Use us-female, us-male or uk-female.');
const map = JSON.parse(fs.readFileSync(path.join(__dirname, 'ipa-viseme-map.json'), 'utf8'));
const tracks = samples.map(s => {
    const parsed = parsePhones(fs.readFileSync(path.join(__dirname, s.ipa), 'utf8'), map);
    const wave = readWave(fs.readFileSync(path.join(__dirname, s.wav)));
    const sidecar = path.join(__dirname, s.wav.replace(/\.wav$/, '.timing.json'));
    return buildTrack(parsed, wave, fs.existsSync(sidecar) ? JSON.parse(fs.readFileSync(sidecar, 'utf8')) : null);
});
let audioError = '';
const audio = createAudioBank(pdg.Sound, samples.map(s => path.join(__dirname, s.wav)), error => { audioError = error; });
const audioFor = index => audio.forSample(index);
const clock = () => Number(process.hrtime.bigint()) / 1e9;
const player = new Player(tracks[sampleIndex], audioFor(sampleIndex), clock);
const speedArg = args.find(a => a.startsWith('--speed='));
if (speedArg) {
    const speed = Number(speedArg.slice(8));
    if (!Number.isFinite(speed) || speed < MIN_SPEED || speed > MAX_SPEED)
        throw Error('Playback speed must be between 0.5 and 2.');
    player.setSpeed(speed);
}
if (args.includes('--silent')) player.setAudible(false);
const windowRect = new pdg.Rect(1180, 830);
windowRect.center(pdg.gfx.getScreenBounds());
const port = pdg.gfx.createWindowPort(windowRect, 'PDG · Kokoro lip sync');
if (!port) throw Error('A graphics-enabled PDG runtime is required');
pdg.gfx.setTargetFPS(60);
console.log('Preparing mouth styles and reference teeth...');
for (const style of mouths.styles) {
    const renderer = loadMouth(style.id);
    if (renderer.prepare) renderer.prepare(pdg);
}
const uiFont = pdg.gfx.createFont('Arial');
const ipaFont = pdg.gfx.createFont('Times New Roman');
let frameCount = 0, finished = false, hitAreas = [], dragging = null;
let detailPhase = 0, layout = {scale: 1, x: 0, y: 0};
let jawGuide = false;
let componentGuide = false;
let dentalReference = args.includes('--teeth') && !!mouth.drawDentalReference;
const motion = new MouthMotion(pdg, clock);
motion.configure(mouth, transitionMode);
let frameState;
const palette = ['#c493f2', '#e6a67b', '#7cbded', '#78ccba', '#edbf7a', '#df9db9',
    '#94c4e6', '#c3c9d3', '#e99a8d', '#85b4f0', '#aeabef', '#db9ed4'];
const poseColor = id => palette[Number(id.slice(1)) - 1];
const clamp = (v, min, max) => Math.max(min, Math.min(max, v));

function activePhone(time = player.time()) {
    return player.heldStop ? (player.selected === null ? null : player.track.phones[player.selected]) : phoneAt(player.track, time);
}
function inspectionPhase() {
    const phone = activePhone();
    return phone ? Math.min(phone.poses.length - 1, Math.floor(clamp(
        (player.time() - phone.start) / (phone.end - phone.start), 0, 1) * phone.poses.length)) : 0;
}
function syncMotion() {
    const time = player.time(), phone = activePhone(time);
    const progress = phone ? clamp((time - phone.start) / (phone.end - phone.start), 0, 1) : 0;
    const heldPose = player.heldStop ? (phone ? phone.poses[detailPhase % phone.poses.length] : 'P01') : null;
    motion.sync(player.track, time, player.revision, heldPose);
    frameState = {time, phone, progress, pose: motion.clock.pose};
}
function changeSample(index) {
    motion.cancelPreview();
    sampleIndex = (index + samples.length) % samples.length;
    player.replace(tracks[sampleIndex], audioFor(sampleIndex));
    detailPhase = 0; audioError = '';
    syncMotion();
}
function changeMouth(id) {
    const next = loadMouth(id);
    mouthStyle = id; mouth = next;
    transitionMode = transitionModes.get(id);
    motion.configure(mouth, transitionMode);
    if (!mouth.drawDentalReference) dentalReference = false;
    syncMotion();
}
function changeTransition(mode) {
    const style = mouths.styles.find(style => style.id === mouthStyle);
    if (!style.transitions.includes(mode)) return;
    transitionMode = mode; transitionModes.set(mouthStyle, mode);
    motion.configure(mouth, mode); syncMotion();
}
function action(id) {
    syncMotion();
    if (!['preview-next', 'audio', 'guide', 'components', 'teeth', 'slower', 'faster'].includes(id) && !id.startsWith('speed:')) motion.cancelPreview();
    const phone = activePhone();
    if (id === 'play') player.toggle();
    else if (id === 'preview-next') {
        player.pause(); syncMotion();
        const next = player.stepTarget(1);
        if (next !== null) {
            player.selectStop(next); detailPhase = inspectionPhase();
            const target = activePhone();
            motion.previewPose(target ? target.poses[detailPhase] : 'P01', 1, !target);
        }
    }
    else if (id === 'prev' || id === 'next') { player.step(id === 'prev' ? -1 : 1); detailPhase = inspectionPhase(); }
    else if (id === 'audio') player.setAudible(!player.audible);
    else if (id.startsWith('speed:')) player.setSpeed(Number(id.slice(6)));
    else if (id === 'slower' || id === 'faster') player.setSpeed(clamp(
        Number((player.speed + (id === 'slower' ? -.05 : .05)).toFixed(10)), MIN_SPEED, MAX_SPEED));
    else if (id === 'guide') jawGuide = !jawGuide;
    else if (id === 'components') componentGuide = !componentGuide;
    else if (id === 'teeth' && mouth.drawDentalReference) dentalReference = !dentalReference;
    else if (id === 'mouth') changeMouth(mouths.styles[(mouths.styles.findIndex(s => s.id === mouthStyle) + 1) % mouths.styles.length].id);
    else if (id === 'restart') { player.pause(); player.select(0); detailPhase = 0; }
    else if (id === 'phase' && phone) {
        if (player.selected === null) player.select(phone.index);
        detailPhase = (detailPhase + 1) % phone.poses.length;
    }
    else if (id.startsWith('sample:')) changeSample(Number(id.split(':')[1]));
    else if (id.startsWith('mouth:')) changeMouth(id.slice(6));
    else if (id.startsWith('motion:')) changeTransition(id.slice(7));
    else if (id === 'transition') {
        const modes = mouths.styles.find(style => style.id === mouthStyle).transitions;
        changeTransition(modes[(modes.indexOf(transitionMode) + 1) % modes.length]);
    }
    else if (id.startsWith('phone:')) { player.select(Number(id.split(':')[1])); detailPhase = 0; }
    syncMotion();
}

function render(target, recordHits) {
    const area = target.getDrawingArea();
    const scale = Math.min(area.width() / 1180, area.height() / 830);
    const x0 = (area.width() - 1180 * scale) / 2, y0 = (area.height() - 830 * scale) / 2;
    if (recordHits) { hitAreas = []; layout = {scale, x: x0, y: y0}; }
    const point = (x, y) => new pdg.Point(x0 + x * scale, y0 + y * scale);
    const rect = (x, y, w, h) => new pdg.Rect(x0 + x * scale, y0 + y * scale,
        x0 + (x + w) * scale, y0 + (y + h) * scale);
    const fill = color => new pdg.Attributes().fillColor(color);
    const box = (x, y, w, h, color, radius = 10) => target.drawRoundedRect(rect(x, y, w, h), radius * scale, fill(color));
    function text(value, x, y, size = 15, color = '#acb6c6', ipa = false) {
        target.setFont(ipa ? ipaFont : uiFont);
        target.drawText(String(value), point(x, y), fill(color).textSize(size * scale));
    }
    function line(x, y, x2, y2, color, width = 1) {
        target.drawLine(point(x, y), point(x2, y2), new pdg.Attributes().lineColor(color).lineThickness(width * scale));
    }
    function hit(id, x, y, w, h) { if (recordHits) hitAreas.push({id, x, y, w, h}); }
    function button(id, label, x, y, w, active = false, size = 15) {
        box(x, y, w, 38, active ? '#b9ecd7' : '#253244', 8);
        text(label, x + 13, y + 25, size, active ? '#132c28' : '#e3e9f2');
        hit(id, x, y, w, 38);
    }
    const track = player.track, {time, phone, progress, pose} = frameState;
    const poseInfo = map.poses.find(p => p.id === pose), color = poseColor(pose);
    target.drawRect(area, fill('#101722'));
    text('KOKORO / LIP SYNC', 32, 43, 26, '#f0f4fa');
    text('PDG ENGINE     /     PHONEME INSPECTOR', 34, 69, 12, '#8293ab');
    mouths.styles.forEach((style, i) => button('mouth:' + style.id, style.label, 336 + i * 83, 25, 77, mouthStyle === style.id, 12));
    samples.forEach((s, i) => button('sample:' + i, (i + 1) + '  ' + s.label, 688 + i * 153, 25, 142, sampleIndex === i));
    line(32, 91, 1148, 91, '#2b3747');
    text(dentalReference ? 'REFERENCE TEETH' : motion.preview ? 'SLOW TRANSITION' : player.playing ? 'PLAYING'
        : player.heldStop ? phone ? 'PHONEME HELD' : 'REST HELD' : 'PAUSED', 34, 121, 12, '#b9ecd7');
    text(time.toFixed(3) + ' / ' + track.duration.toFixed(3) + ' s', 185, 121, 14, '#eef2f9');
    const supported = mouths.styles.find(style => style.id === mouthStyle).transitions;
    ['step', 'dissolve', 'tween'].forEach((mode, i) => {
        const x = 352 + i * 96, enabled = supported.includes(mode), active = transitionMode === mode;
        box(x, 103, 88, 29, active ? '#b9ecd7' : enabled ? '#253244' : '#182230', 6);
        text({step: 'Stepped', dissolve: 'Dissolve', tween: 'Tween'}[mode], x + 13, 123, 12,
            active ? '#132c28' : enabled ? '#e3e9f2' : '#59677b');
        if (enabled) hit('motion:' + mode, x, 103, 88, 29);
    });
    text(track.timing, 672, 121, 14, '#e5bd81');

    ['front', '45deg', 'side'].forEach((angle, i) => {
        const x = 32 + i * 376;
        box(x, 143, 364, 312, '#1b2635');
        text(['FRONT', 'THREE QUARTER', 'PROFILE'][i], x + 16, 169, 12, '#acb6c6');
        text(dentalReference ? 'REFERENCE SET [D]' : componentGuide ? 'COMPONENT GUIDES [C]' : jawGuide ? 'JAW GUIDE ON [J]'
            : 'UPPER JAW FIXED', x + 228, 169, 10, '#92cbbb');
        const mouthBounds = {x: x0 + (x + 12) * scale,
            y: y0 + 181 * scale, width: 340 * scale, height: 254 * scale};
        target.drawRect(new pdg.Rect(mouthBounds.x, mouthBounds.y, mouthBounds.x + mouthBounds.width,
            mouthBounds.y + mouthBounds.height), fill('black'));
        if (dentalReference) mouth.drawDentalReference(pdg, target, angle, mouthBounds);
        else motion.draw(target, angle, mouthBounds, {jaw: jawGuide, components: componentGuide, landmarks: componentGuide});
    });

    box(32, 470, 1116, 87, '#1b2635');
    text(phone ? (phone.stress || '') + phone.raw : 'REST', 52, 523, phone ? 39 : 25, '#f4f5fa', !!phone);
    text(phone ? '/' + phone.ipa + '/' : time === 0 ? 'Start of recording'
        : time >= track.duration ? 'End of recording' : 'Observed pause', 172, 503, 25, '#ecf0f7', !!phone);
    text(pose + '   ' + poseInfo.name, 172, 534, 17, color);
    text(phone ? 'Phoneme ' + (phone.index + 1) + ' / ' + track.phones.length : 'Closed lips', 570, 500, 14, '#e1e9f5');
    text(motion.preview ? 'Preview ' + Math.round(motion.preview.elapsed / motion.preview.duration * 100) + '% → hold'
        : player.heldStop ? player.heldStop.start.toFixed(3) + '–' + player.heldStop.end.toFixed(3) + ' s'
        : phone ? phone.start.toFixed(3) + '–' + phone.end.toFixed(3) + ' s' : 'No phoneme at this time', 570, 525, 15);
    if (phone && phone.poses.length > 1) button('phase', 'Gesture ' + (player.selected !== null ? detailPhase + 1 : Math.min(phone.poses.length, Math.floor(progress * phone.poses.length) + 1)) + '/' + phone.poses.length + '  [G]', 923, 491, 201);
    else text('1 mouth gesture', 964, 518, 14);

    // A local phoneme strip makes every item individually reachable, including
    // neighbors which happen to share the same mouth image.
    const upcoming = track.phones.findIndex(p => p.start >= time);
    const current = phone ? phone.index : upcoming < 0 ? track.phones.length - 1 : upcoming;
    const first = clamp(current - 8, 0, Math.max(0, track.phones.length - 17));
    for (let j = 0; j < Math.min(17, track.phones.length); ++j) {
        const p = track.phones[first + j], x = 32 + j * 66;
        const selected = !!phone && p.index === phone.index;
        box(x, 571, 60, 51, selected ? '#354b52' : '#202c3d', 6);
        text(p.raw, x + 12, 599, 25, selected ? '#d9ffee' : '#f0f0f5', true);
        text(String(p.index + 1), x + 6, 616, 10, '#93a2b5');
        hit('phone:' + p.index, x, 571, 60, 51);
    }

    const waveX = 32, waveY = 637, waveW = 1116, waveH = 65;
    box(waveX, waveY, waveW, waveH, '#1a2534', 5);
    for (const p of track.pauses) box(waveX + p.start / track.duration * waveW, waveY, (p.end - p.start) / track.duration * waveW, waveH, '#263243', 0);
    const envelope = track.wave.envelope, peak = Math.max(...envelope.map(e => e.peak), .01);
    for (let i = 0; i < 558; ++i) {
        const begin = Math.floor(i / 558 * envelope.length), end = Math.max(begin + 1, Math.floor((i + 1) / 558 * envelope.length));
        let amplitude = 0;
        for (let j = begin; j < end; ++j) amplitude = Math.max(amplitude, envelope[j].peak);
        const h = Math.max(1, amplitude / peak * 24), x = waveX + i * 2;
        line(x, waveY + 32 - h, x, waveY + 32 + h, '#688b99');
    }
    const span = player.heldStop || phone;
    if (span && span.end > span.start) box(waveX + span.start / track.duration * waveW, waveY + waveH - 5,
        Math.max(2, (span.end - span.start) / track.duration * waveW), 5, color, 0);
    const cursorX = waveX + time / track.duration * waveW;
    line(cursorX, waveY - 3, cursorX, waveY + waveH + 3, '#d4ffee', 2);
    hit('timeline', waveX, waveY - 4, waveW, waveH + 8);
    text('0:00', 32, 720, 11, '#8495ac');
    text('Click or drag waveform to seek', 465, 720, 12, '#8495ac');
    text(track.duration.toFixed(2) + ' s', 1096, 720, 11, '#8495ac');
    button('prev', '< Previous', 32, 735, 128);
    button('play', player.playing ? 'Pause [Space]' : 'Play [Space]', 171, 735, 157, true);
    button('next', 'Next >', 339, 735, 113);
    button('restart', 'Restart [R]', 463, 735, 134);
    button('audio', player.audible ? 'Audio on [M]' : 'Audio off [M]', 608, 735, 161, player.audible);
    box(794, 735, 354, 38, '#253244', 8);
    text('Speed ' + player.speed.toFixed(3) + 'x', 806, 759, 14, '#e3e9f2');
    const knobX = speedSlider.x + (player.speed - MIN_SPEED) / (MAX_SPEED - MIN_SPEED) * speedSlider.width;
    line(speedSlider.x, speedSlider.y, speedSlider.x + speedSlider.width, speedSlider.y, '#53647d', 5);
    line(speedSlider.x, speedSlider.y, knobX, speedSlider.y, '#92cbbb', 5);
    const normalX = speedSlider.x + (1 - MIN_SPEED) / (MAX_SPEED - MIN_SPEED) * speedSlider.width;
    line(normalX, speedSlider.y - 6, normalX, speedSlider.y + 6, '#8c9bad');
    box(knobX - 7, speedSlider.y - 7, 14, 14, '#d4ffee', 7);
    hit('speed', speedSlider.x - 10, 735, speedSlider.width + 20, 38);
    text('0.5x', speedSlider.x - 10, 789, 11, '#8495ac');
    text('1x', normalX - 6, 789, 11, '#8495ac');
    text('2x', speedSlider.x + speedSlider.width - 8, 789, 11, '#8495ac');
    text('← → Step phones/rests   Alt/Option → Preview   [ ] Speed   T Motion   V Mouth   J Jaw   C Components   D Teeth', 32, 789, 12);
    const footer = audioError ? 'Audio: ' + audioError :
        'Timing is estimated from phonetic hints and pauses; individual boundaries can differ from the recording.';
    text(footer, 32, 805, 12, audioError ? '#ffb0a8' : '#8293ab');
    target.setFont(uiFont);
}

function fromEvent(event) {
    return {x: (event.mousePos.x - layout.x) / layout.scale, y: (event.mousePos.y - layout.y) / layout.scale};
}
function seekAt(point) { motion.cancelPreview(); player.seek(clamp((point.x - 32) / 1116, 0, 1) * player.track.duration); detailPhase = 0; syncMotion(); }
function dragAt(point) {
    if (dragging === 'speed') {
        const fraction = clamp((point.x - speedSlider.x) / speedSlider.width, 0, 1);
        player.setSpeed(MIN_SPEED + fraction * (MAX_SPEED - MIN_SPEED));
    } else if (dragging === 'timeline') seekAt(point);
}
function pointerDown(point) {
    const hit = hitAreas.find(h => point.x >= h.x && point.y >= h.y && point.x < h.x + h.w && point.y < h.y + h.h);
    if (!hit) return false;
    if (hit.id === 'timeline' || hit.id === 'speed') { dragging = hit.id; dragAt(point); }
    else action(hit.id);
    return true;
}
function pointerMove(point) { if (!dragging) return false; dragAt(point); return true; }
function pointerUp() { const handled = !!dragging; dragging = null; return handled; }
pdg.onMouseDown(event => {
    if (smoke || (event.port && event.port !== port)) return false;
    return pointerDown(fromEvent(event));
});
pdg.onMouseMove(event => smoke ? false : pointerMove(fromEvent(event)));
pdg.onMouseUp(() => smoke ? false : pointerUp());
function keyPress(event) {
    const key = event.unicode;
    if (key === pdg.key_Escape) close();
    else if (key === 32) action('play');
    else if (key === pdg.key_LeftArrow) action('prev');
    else if (key === pdg.key_RightArrow) {
        if (event.alt && event.isRepeating) return true;
        action(event.alt ? 'preview-next' : 'next');
    }
    else if (key === 109 || key === 77) action('audio');
    else if (key === 114 || key === 82) action('restart');
    else if (key === 103 || key === 71) action('phase');
    else if (key === 106 || key === 74) action('guide');
    else if (key === 99 || key === 67) action('components');
    else if (key === 100 || key === 68) action('teeth');
    else if (key === 118 || key === 86) action('mouth');
    else if (key === 116 || key === 84) action('transition');
    else if (key === 91) action('slower');
    else if (key === 93) action('faster');
    else if (key >= 49 && key <= 51) changeSample(key - 49);
    else return false;
    return true;
}
pdg.onKeyPress(event => smoke ? false : keyPress(event));
function close() {
    if (finished) return;
    finished = true; audio.close(); motion.dispose();
    for (const instance of instances.values()) instance.dispose();
    pdg.gfx.closeGraphicsPort(port); pdg.quit();
}

pdg.on(pdg.eventType_PortDraw, event => {
    if (event.port !== port || finished) return false;
    syncMotion(); render(port, true); ++frameCount;
    return false;
});

if (smoke) {
    const assert = require('assert');
    let voices = 0, checks = 0;
    const verify = fn => () => {
        if (finished) return;
        try { fn(); ++checks; }
        catch (error) { console.error(error.stack); process.exitCode = 1; close(); }
    };
    setTimeout(verify(() => {
        assert(frameCount > 1, 'PDG must render frames');
        assert.strictEqual(hitAreas.length, 31 + mouths.styles.find(style => style.id === mouthStyle).transitions.length,
            'All transport, slider, transition, mouth, sample, phoneme and seek controls rendered');
        assert(hitAreas.some(h => h.id === 'speed'), 'Speed slider is interactive');
        action('next'); assert.strictEqual(player.selected, 1);
        action('prev'); assert.strictEqual(player.selected, 0);
        player.setAudible(true); action('play');
        voices = pdg.snd.getLiveVoiceCount();
        assert(voices > 0, 'PDG started the supplied WAVE recording: ' + audioError);
        const before = player.time();
        assert(pointerDown({x: speedSlider.x, y: speedSlider.y}));
        assert.strictEqual(player.speed, .5);
        assert(Math.abs(player.time() - before) < .05, 'Rate changes preserve original media position');
        const slowed = audio.soundFor(sampleIndex);
        assert.strictEqual(slowed.getPlaybackRate(), .5, 'PDG directly controls playback speed');
        assert.strictEqual(slowed.getPitch(), 0, 'Tempo changes retain the configured voice pitch');
        assert.strictEqual(pdg.snd.getLiveVoiceCount(), 1, 'Changing speed retains one controllable voice');
        pointerMove({x: speedSlider.x + .456789 * speedSlider.width, y: speedSlider.y + 50});
        const arbitrary = MIN_SPEED + .456789 * (MAX_SPEED - MIN_SPEED);
        assert(Math.abs(player.speed - arbitrary) < 1e-12, 'Dragging selects arbitrary nonpreset speeds');
        assert(Math.abs(slowed.getPlaybackRate() - arbitrary) < 1e-6, 'Live audio follows the slider');
        assert.strictEqual(pdg.snd.getLiveVoiceCount(), 1, 'Dragging retains the same audio voice');
        const previousMode = transitionMode;
        for (const mode of mouths.styles.find(style => style.id === mouthStyle).transitions) {
            action('motion:' + mode);
            assert(player.playing, 'Changing transitions keeps playback running');
            assert.strictEqual(pdg.snd.getLiveVoiceCount(), 1, 'Changing transitions retains one audio voice');
        }
        action('motion:' + previousMode);
        const playingStyle = mouthStyle;
        for (const id of ['anime', 'drawn', playingStyle]) {
            changeMouth(id);
            assert(player.playing, 'Switching tweened styles keeps playback running');
            assert.strictEqual(pdg.snd.getLiveVoiceCount(), 1, 'Switching tweened styles retains the same audio voice');
        }
        pointerMove({x: speedSlider.x + speedSlider.width + 50, y: speedSlider.y});
        assert.strictEqual(player.speed, MAX_SPEED, 'Dragging clamps at the maximum');
        pointerMove({x: speedSlider.x - 50, y: speedSlider.y});
        assert.strictEqual(player.speed, MIN_SPEED, 'Dragging clamps at the minimum');
        assert(pointerUp());
        assert.strictEqual(pointerMove({x: speedSlider.x + speedSlider.width, y: speedSlider.y}), false);
        assert.strictEqual(player.speed, MIN_SPEED, 'Releasing the pointer ends the drag');
    }), 250);
    setTimeout(verify(() => {
        assert(player.time() > .1, 'Media clock advances');
        action('audio'); assert.strictEqual(player.audible, false);
        assert.strictEqual(pdg.snd.getLiveVoiceCount(), 0, 'Mute releases audio');
        player.seek(5); assert(player.playing); action('play');
        const held = player.time(); assert(held >= 5 && held < 5.2);
        changeSample(1); player.setAudible(true); action('play');
        assert.strictEqual(player.speed, .5, 'Sample switching retains speed');
        action('speed:2'); assert.strictEqual(audio.soundFor(sampleIndex).getPlaybackRate(), 2);
        assert.strictEqual(audio.soundFor(sampleIndex).getPitch(), 0);
        assert(pdg.snd.getLiveVoiceCount() > 0, 'Male recording started');
    }), 650);
    setTimeout(verify(() => {
        changeSample(2); player.setAudible(true); action('play');
        assert(pdg.snd.getLiveVoiceCount() > 0, 'UK recording started');
        action('next'); assert(!player.playing, 'Stepping holds its phoneme');
        assert.strictEqual(pdg.snd.getLiveVoiceCount(), 0, 'Stepping stops audio');
        action('slower'); assert.strictEqual(player.speed, 1.95);
        action('faster'); assert.strictEqual(player.speed, 2);
        assert.strictEqual(pdg.snd.getLiveVoiceCount(), 0, 'Paused rate changes do not start audio');
        const selected = player.selected, position = player.time();
        pointerDown({x: speedSlider.x + .371 * speedSlider.width, y: speedSlider.y}); pointerUp();
        assert(Math.abs(player.speed - (MIN_SPEED + .371 * (MAX_SPEED - MIN_SPEED))) < 1e-12);
        assert.strictEqual(player.selected, selected); assert.strictEqual(player.time(), position);
        assert.strictEqual(pdg.snd.getLiveVoiceCount(), 0, 'Paused slider edits preserve the held phoneme without starting audio');
        action('speed:2');
        player.select(player.track.phones.findIndex(p => p.poses.length > 1));
        action('phase'); assert.strictEqual(detailPhase, 1);
        action('guide'); assert(jawGuide); action('guide');
        const originalStyle = mouthStyle, heldTime = player.time();
        for (const style of mouths.styles) {
            action('mouth:' + style.id); assert.strictEqual(mouthStyle, style.id);
            assert.strictEqual(player.time(), heldTime, 'Style switching preserves transport');
            assert.strictEqual(player.speed, 2, 'Style switching retains speed');
            const modes = mouths.styles.find(item => item.id === style.id).transitions;
            for (const mode of modes) {
                action('motion:' + mode); assert.strictEqual(transitionMode, mode);
                assert.strictEqual(player.time(), heldTime, 'Transition switching preserves transport');
            }
            if (!modes.includes('dissolve')) { action('motion:dissolve'); assert.notStrictEqual(transitionMode, 'dissolve'); }
            if (mouth.drawDentalReference) {
                const wasDental = dentalReference;
                action('teeth'); assert.strictEqual(dentalReference, !wasDental); action('teeth');
            } else { action('teeth'); assert.strictEqual(dentalReference, false); }
        }
        changeMouth(originalStyle);
        // Exercise the actual Option/Alt shortcut with a deterministic preview
        // clock. Media remains paused and the chosen playback rate is retained.
        const realPreviewClock = motion.now;
        let previewTime = 0;
        motion.now = () => previewTime;
        try {
            for (const style of mouths.styles) {
                changeMouth(style.id);
                for (const mode of style.transitions) {
                    changeTransition(mode); player.select(0); detailPhase = 0; syncMotion();
                    const speed = player.speed;
                    keyPress({unicode: pdg.key_RightArrow, alt: true, isRepeating: false});
                    assert.strictEqual(player.selected, 1, 'Option-Right selects exactly the next phoneme');
                    assert(!player.playing); assert.strictEqual(pdg.snd.getLiveVoiceCount(), 0, 'Preview is silent');
                    assert.strictEqual(player.speed, speed, 'Preview does not change the speed slider');
                    keyPress({unicode: pdg.key_RightArrow, alt: true, isRepeating: true});
                    assert.strictEqual(player.selected, 1, 'Holding the shortcut cannot skip phonemes');
                    if (mode !== 'step') {
                        assert(motion.preview);
                        previewTime += .5; syncMotion();
                        assert(Math.abs(motion.preview.elapsed - .5) < 1e-9);
                        render(port, false);
                    }
                    previewTime += 1; syncMotion();
                    assert.strictEqual(motion.preview, null); assert.strictEqual(player.selected, 1);
                    assert.strictEqual(motion.clock.heldPose, player.track.phones[1].poses[0]);
                    keyPress({unicode: pdg.key_RightArrow, alt: false});
                    assert.strictEqual(player.selected, 2, 'Unmodified Right retains immediate stepping');
                    player.select(0); detailPhase = 0; syncMotion();
                    keyPress({unicode: pdg.key_LeftArrow});
                    assert.strictEqual(player.time(), 0, 'Left reaches the start of the clip');
                    assert.strictEqual(player.selected, null); assert(player.heldStop);
                    assert.strictEqual(frameState.phone, null); assert.strictEqual(motion.clock.heldPose, 'P01');
                    keyPress({unicode: pdg.key_RightArrow});
                    assert.strictEqual(player.selected, 0, 'Right leaves the leading rest for the first phoneme');
                    for (const [index, stop] of player.stops.entries()) {
                        if (stop.phone !== null || stop.start === 0 || stop.end >= player.track.duration) continue;
                        player.selectStop(index - 1); detailPhase = inspectionPhase(); syncMotion();
                        keyPress({unicode: pdg.key_RightArrow});
                        assert.strictEqual(player.stopIndex, index, 'Arrows enter each internal pause');
                        assert.strictEqual(frameState.phone, null); assert.strictEqual(motion.clock.heldPose, 'P01');
                        keyPress({unicode: pdg.key_RightArrow, alt: true});
                        previewTime += 1.1; syncMotion();
                        assert.strictEqual(player.stopIndex, index + 1, 'Option-Right previews across each pause');
                        const expected = activePhone();
                        assert(expected); assert.strictEqual(motion.clock.heldPose, expected.poses[inspectionPhase()]);
                    }
                }
            }
            player.select(player.track.phones.length - 1); syncMotion();
            keyPress({unicode: pdg.key_RightArrow, alt: true});
            previewTime += 1.1; syncMotion();
            assert.strictEqual(player.selected, null, 'Preview after the last phoneme enters the trailing rest');
            assert.strictEqual(motion.clock.heldPose, 'P01');
            keyPress({unicode: pdg.key_RightArrow});
            assert.strictEqual(player.time(), player.track.duration, 'Right crosses the trailing rest to the exact clip end');
            assert.strictEqual(frameState.pose, 'P01');
            player.seek(player.track.duration); syncMotion();
            keyPress({unicode: pdg.key_RightArrow, alt: true});
            assert.strictEqual(player.time(), player.track.duration, 'Preview at EOF does not restart');
        } finally { motion.now = realPreviewClock; }
        changeMouth(originalStyle);
    }), 1050);
    setTimeout(verify(() => {
        const captureArg = args.find(a => a.startsWith('--capture='));
        const originalStyle = mouthStyle;
        for (const style of mouths.styles) {
            changeMouth(style.id);
            const checkPort = pdg.gfx.createOffscreenPort(new pdg.Rect(1180, 830));
            try { render(checkPort, false); } finally { pdg.gfx.closeGraphicsPort(checkPort); }
            if (style.id !== 'cartoon') require('./test-mouth-pdg')(pdg,
                captureArg ? captureArg.slice(10) + '-' + style.id : null, mouth);
        }
        changeMouth(originalStyle);
        require('./test-mouth-tween-pdg')(pdg, captureArg ? captureArg.slice(10) + '-tween' : null);
        require('./test-mouth-tween-pdg')(pdg, captureArg ? captureArg.slice(10) + '-anime-tween' : null, mouths.load('anime'));
        require('./test-components-pdg')(pdg);
        require('./test-fidelity-pdg')(pdg);
        require('./test-publication-pdg')(pdg);
        if (captureArg) {
            const offscreen = pdg.gfx.createOffscreenPort(new pdg.Rect(1180, 830));
            render(offscreen, false);
            const image = new pdg.Image(offscreen), header = Buffer.from('P6\n1180 830\n255\n');
            const pixels = Buffer.alloc(1180 * 830 * 3);
            for (let y = 0, at = 0; y < 830; ++y) for (let x = 0; x < 1180; ++x) {
                const c = image.getPixel(x, y);
                pixels[at++] = Math.round(c.red * 255); pixels[at++] = Math.round(c.green * 255); pixels[at++] = Math.round(c.blue * 255);
            }
            fs.writeFileSync(captureArg.slice(10), Buffer.concat([header, pixels]));
            pdg.gfx.closeGraphicsPort(offscreen);
        }
        assert(frameCount > 10, 'Sustained PDG rendering');
        console.log('PASS: PDG lip sync; ' + frameCount + ' frames, 12 mouth poses in 3 views, fixed upper jaw, 3 recordings, stepping, seeking, mute, pause, playback speed and compound gestures; ' + (checks + 1) + ' stages; ' + voices + ' initial audio voice(s).');
        close();
    }), 1500);
}
syncMotion();
console.log('PDG lip sync: Space play/pause; Left/Right phoneme or rest; Alt/Option+Right slow transition preview; [/] slower/faster; T transition; V mouth style; M audio; R restart; G compound gesture; J jaw guide; C component guides; D reference teeth; 1/2/3 sample; Esc close.');
samples.forEach((s, i) => console.log(s.id + ': ' + tracks[i].phones.length + ' phonemes, ' + tracks[i].duration + ' s; ' + tracks[i].timing));
pdg.run();
