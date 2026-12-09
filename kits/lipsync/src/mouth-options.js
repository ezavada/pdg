'use strict';

// All distances are in the source mouth's head coordinates, before camera fit.
const COMPONENTS = Object.freeze(['upperLip', 'lowerLip', 'tongue', 'upperTeeth', 'lowerTeeth', 'mouthCavity']);
const STYLES = Object.freeze(['drawn', 'anime', 'cartoon', 'realistic']);
const TOOTH_NAMES = Object.freeze(['centralIncisor', 'lateralIncisor', 'canine', 'firstPremolar',
    'secondPremolar', 'firstMolar', 'secondMolar', 'thirdMolar']);
const TOOTH_IDS = Object.freeze(['upper', 'lower'].flatMap(row => ['left', 'right'].flatMap(side =>
    TOOTH_NAMES.map(name => row + '.' + side + '.' + name))));

function freeze(value) {
    if (value && typeof value === 'object') { Object.values(value).forEach(freeze); Object.freeze(value); }
    return value;
}
function number(value, fallback, name, min = -Infinity, max = Infinity) {
    if (value === undefined) return fallback;
    if (typeof value !== 'number' || !Number.isFinite(value) || value < min || value > max)
        throw Error(name + ' must be a finite number from ' + min + ' to ' + max);
    return value;
}
function record(value, name) {
    if (value === undefined) return {};
    if (!value || typeof value !== 'object' || Array.isArray(value)) throw Error(name + ' must be an object');
    return value;
}
function keys(value, allowed, name) {
    for (const key of Object.keys(value)) if (!allowed.includes(key)) throw Error('Unknown ' + name + ' option: ' + key);
}
function visible(value, name) {
    if (value !== undefined && typeof value !== 'boolean') throw Error(name + ' must be a boolean');
    return value !== false;
}
function offset(value, name) {
    const p = record(value, name); keys(p, ['x', 'y'], name);
    return {x: number(p.x, 0, name + '.x'), y: number(p.y, 0, name + '.y')};
}
function color(value, name) {
    if (value === undefined) return undefined;
    if (typeof value !== 'string' || !/^#[\da-f]{6}$/i.test(value)) throw Error(name + ' must be a #rrggbb color');
    return value;
}
const APPEARANCE = ['asset', 'visible', 'baseColor', 'shadowColor', 'highlightColor', 'shadowStrength',
    'highlightStrength', 'outlineColor', 'outlineWidth'];

function normalizeOptions(input = {}) {
    input = record(input, 'mouth');
    keys(input, ['style', 'widthScale', 'cornerLift', 'cornerAsymmetry', 'restingGap', 'articulation', ...COMPONENTS], 'mouth');
    const style = input.style === undefined ? 'drawn' : input.style;
    if (!STYLES.includes(style)) throw Error('Unknown mouth style ' + style);
    const options = {style, widthScale: number(input.widthScale, 1, 'widthScale', .1, 4),
        cornerLift: number(input.cornerLift, 0, 'cornerLift'), cornerAsymmetry: number(input.cornerAsymmetry, 0, 'cornerAsymmetry'),
        restingGap: number(input.restingGap, 0, 'restingGap', 0)};
    const articulation = record(input.articulation, 'articulation');
    const gains = ['jawOpenScale', 'lipRoundScale', 'lipSpreadScale', 'lipProtrusionScale'];
    keys(articulation, gains, 'articulation');
    options.articulation = Object.fromEntries(gains.map(key => [key, number(articulation[key], 1, key, 0, 3)]));
    for (const name of COMPONENTS) {
        const source = record(input[name], name), lip = name.endsWith('Lip'), teeth = name.endsWith('Teeth');
        const extra = lip ? ['fullness', 'projection', ...(name === 'upperLip' ? ['cupidBowDepth', 'cupidBowWidth'] : ['centerRoundness'])]
            : teeth ? ['archWidthScale', 'toothWidthScale', 'toothHeightScale', 'verticalOffset', 'depthOffset', 'teeth']
                : name === 'tongue' ? ['widthScale', 'lengthScale', 'thicknessScale', 'restHeight', 'restDepth', 'thProtrusionScale', 'tipLiftScale'] : [];
        keys(source, [...APPEARANCE, ...extra], name);
        const asset = source.asset === undefined ? style : source.asset;
        if (!STYLES.includes(asset)) throw Error(name + '.asset must be one of ' + STYLES.join(', '));
        const target = options[name] = {asset, visible: visible(source.visible, name + '.visible'),
            shadowStrength: number(source.shadowStrength, 1, name + '.shadowStrength', 0, 1),
            highlightStrength: number(source.highlightStrength, name === 'mouthCavity' ? 0 : 1, name + '.highlightStrength', 0, 1),
            outlineWidth: number(source.outlineWidth, asset === 'anime' ? 1.15 : 0, name + '.outlineWidth', 0, 10)};
        for (const key of ['baseColor', 'shadowColor', 'highlightColor', 'outlineColor']) target[key] = color(source[key], name + '.' + key);
        if (lip) {
            target.fullness = number(source.fullness, 1, name + '.fullness', .05, 4);
            target.projection = number(source.projection, 0, name + '.projection');
            if (name === 'upperLip') {
                target.cupidBowDepth = number(source.cupidBowDepth, 1, 'cupidBowDepth', 0, 3);
                target.cupidBowWidth = number(source.cupidBowWidth, 1, 'cupidBowWidth', .1, 3);
            } else target.centerRoundness = number(source.centerRoundness, 1, 'centerRoundness', .1, 3);
        } else if (teeth) {
            for (const key of ['archWidthScale', 'toothWidthScale', 'toothHeightScale']) target[key] = number(source[key], 1, name + '.' + key, .1, 3);
            for (const key of ['verticalOffset', 'depthOffset']) target[key] = number(source[key], 0, name + '.' + key);
            const entries = record(source.teeth, name + '.teeth'), row = name === 'upperTeeth' ? 'upper' : 'lower';
            target.teeth = {};
            for (const [id, raw] of Object.entries(entries)) {
                if (!TOOTH_IDS.includes(id) || !id.startsWith(row + '.')) throw Error('Unknown ' + name + ' tooth: ' + id);
                const tooth = record(raw, id); keys(tooth, ['visible', 'widthScale', 'heightScale', 'offset', 'rotation'], id);
                target.teeth[id] = {visible: visible(tooth.visible, id + '.visible'),
                    widthScale: number(tooth.widthScale, 1, id + '.widthScale', .1, 3),
                    heightScale: number(tooth.heightScale, 1, id + '.heightScale', .1, 3),
                    offset: offset(tooth.offset, id + '.offset'), rotation: number(tooth.rotation, 0, id + '.rotation')};
            }
        } else if (name === 'tongue') {
            for (const key of ['widthScale', 'lengthScale', 'thicknessScale']) target[key] = number(source[key], 1, name + '.' + key, .1, 3);
            for (const key of ['restHeight', 'restDepth']) target[key] = number(source[key], 0, name + '.' + key);
            target.thProtrusionScale = number(source.thProtrusionScale, .35, 'tongue.thProtrusionScale', 0, 2);
            target.tipLiftScale = number(source.tipLiftScale, 1, 'tongue.tipLiftScale', 0, 3);
        }
    }
    return freeze(options);
}

module.exports = {COMPONENTS, STYLES, TOOTH_IDS, TOOTH_NAMES, normalizeOptions};
