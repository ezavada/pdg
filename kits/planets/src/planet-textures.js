'use strict';

// Unlit equirectangular material maps. All artwork is painted through Port.drawRect.
// Noise and features live on the unit sphere, so longitude wraps and poles agree.
// Algorithm version is part of the public descriptor; persist it with saved seeds.
const VERSION = 2;
const TAU = Math.PI * 2;
const clamp = n => Math.max(0, Math.min(1, n));
const mix = (a, b, t) => a + (b - a) * t;
const smooth = (a, b, n) => { const t = clamp((n - a) / (b - a)); return t * t * (3 - 2 * t); };
const rgb = hex => [1, 3, 5].map(i => parseInt(hex.slice(i, i + 2), 16) / 255);

// These describe visible materials, rather than mutually exclusive scientific taxa.
const TYPES = Object.freeze({
    barren: {colors:['#35343a','#74706a','#b6aba0'], examples:['Ceres'], family:'rock'},
    cratered: {colors:['#333239','#777575','#b5b3ab'], examples:['Mercury','Moon','Callisto'], family:'rock'},
    desert: {colors:['#61382b','#b8754e','#d6a777'], examples:['Mars'], family:'rock'},
    'earth-like': {colors:['#102f54','#296c92','#456648','#849062','#b4a282','#f1f2e9'], examples:['Earth'], family:'earth'},
    'ammonia-clouds': {colors:['#88694e','#bc946e','#e6d3af','#f4e6cb'], examples:['Jupiter','Saturn'], family:'gas'},
    'ice-giant': {colors:['#397a9c','#699fb0','#a4c6cb','#d6ded9'], examples:['Uranus','Neptune'], family:'gas'},
    icy: {colors:['#736e72','#b6b5b5','#e5e8e4'], examples:['Pluto','Triton','Rhea'], family:'ice'},
    'subsurface-ocean': {colors:['#7e6459','#b6a897','#eef0e7'], examples:['Europa','Enceladus'], family:'ice'},
    volcanic: {colors:['#343034','#aa643c','#dbb855','#e8d9a7'], examples:['Io'], family:'volcanic'},
    'venus-clouds': {colors:['#bdb3a0','#ded3bb','#f1e9d5'], examples:['Venus'], family:'haze'},
    'titan-haze': {colors:['#9c743f','#c29752','#d8b779'], examples:['Titan'], family:'haze'},
    'methane-lakes': {colors:['#293237','#655442','#978268','#beb099'], examples:['Titan (surface beneath haze)'], family:'titan'}
});
for (const type of Object.values(TYPES)) {
    Object.freeze(type.colors); Object.freeze(type.examples); Object.freeze(type);
}
const PRESETS = Object.freeze({
    mercury:{type:'cratered'}, venus:{type:'venus-clouds'}, earth:{type:'earth-like'}, mars:{type:'desert'},
    jupiter:{type:'ammonia-clouds', bandFrequency:24, stormCount:6},
    saturn:{type:'ammonia-clouds', bandFrequency:38, stormCount:2, contrast:0.5},
    uranus:{type:'ice-giant', contrast:0.18, stormCount:0},
    neptune:{type:'ice-giant', contrast:0.7, stormCount:3, colors:['#28577e','#4583a3','#79acc0','#c4d5d8']},
    moon:{type:'cratered'}, io:{type:'volcanic'}, europa:{type:'subsurface-ocean'},
    enceladus:{type:'subsurface-ocean', colors:['#9da7aa','#d0d9d8','#f3f5ee']},
    ganymede:{type:'icy'}, callisto:{type:'cratered', colors:['#272625','#625c55','#a0998e']},
    titan:{type:'titan-haze'}, 'titan-surface':{type:'methane-lakes'}, triton:{type:'icy'},
    rhea:{type:'icy'}, dione:{type:'icy'}, tethys:{type:'icy'}, iapetus:{type:'icy'},
    ceres:{type:'barren'}, pluto:{type:'icy', colors:['#8a6f62','#b69d88','#e8d9c5']},
    charon:{type:'icy'}, eris:{type:'icy'}, makemake:{type:'icy'}
});
for (const preset of Object.values(PRESETS)) { if (preset.colors) Object.freeze(preset.colors); Object.freeze(preset); }
const ALIASES = Object.freeze({
    'terrestrial':'barren', 'silicate':'barren', 'crater':'cratered', 'gas-giant':'ammonia-clouds',
    'ammonia-clouds-gas-giant':'ammonia-clouds', 'ice':'icy', 'ice-planet':'icy',
    'earth-analog':'earth-like', 'ocean':'earth-like', 'iron':'cratered'
});

function hashString(value) {
    let h = 2166136261;
    for (let i = 0; i < value.length; i++) h = Math.imul(h ^ value.charCodeAt(i), 16777619);
    return h >>> 0;
}
function random(seed) {
    let state = seed >>> 0;
    return () => {
        state = (state + 0x6d2b79f5) >>> 0;
        let t = Math.imul(state ^ state >>> 15, state | 1);
        t ^= t + Math.imul(t ^ t >>> 7, t | 61);
        return ((t ^ t >>> 14) >>> 0) / 4294967296;
    };
}
function lattice(x, y, z, seed) {
    let h = seed ^ Math.imul(x, 374761393) ^ Math.imul(y, 668265263) ^ Math.imul(z, 1274126177);
    h = Math.imul(h ^ h >>> 13, 1274126177);
    return ((h ^ h >>> 16) >>> 0) / 4294967295;
}
function noise(x, y, z, seed) {
    const ix = Math.floor(x), iy = Math.floor(y), iz = Math.floor(z);
    const fade = t => t * t * t * (t * (t * 6 - 15) + 10);
    const u = fade(x - ix), v = fade(y - iy), w = fade(z - iz);
    const a = mix(lattice(ix,iy,iz,seed), lattice(ix+1,iy,iz,seed), u);
    const b = mix(lattice(ix,iy+1,iz,seed), lattice(ix+1,iy+1,iz,seed), u);
    const c = mix(lattice(ix,iy,iz+1,seed), lattice(ix+1,iy,iz+1,seed), u);
    const d = mix(lattice(ix,iy+1,iz+1,seed), lattice(ix+1,iy+1,iz+1,seed), u);
    return mix(mix(a,b,v), mix(c,d,v), w);
}
function fbm(p, scale, seed, octaves = 5) {
    let sum = 0, weight = 0, amplitude = 1;
    for (let i = 0; i < octaves; i++) {
        sum += amplitude * noise(p[0]*scale+19, p[1]*scale+47, p[2]*scale+73, seed+i*1013);
        weight += amplitude; amplitude *= 0.5; scale *= 2.03;
    }
    return sum / weight;
}
function sphere(u, v) {
    // Exact pole values avoid longitude-dependent floating-point residue.
    if (v === 0) return [0, 1, 0];
    if (v === 1) return [0, -1, 0];
    const lon = ((u % 1 + 1) % 1) * TAU, lat = Math.PI * v;
    return [Math.sin(lat)*Math.cos(lon), Math.cos(lat), Math.sin(lat)*Math.sin(lon)];
}
function features(rng, count, storm = false) {
    return Array.from({length:count}, () => {
        const lon = rng()*TAU, y = storm ? (rng()-0.5)*1.5 : rng()*2-1;
        const r = Math.sqrt(1-y*y), center = [r*Math.cos(lon),y,r*Math.sin(lon)];
        return {center, radius:storm ? 0.08+rng()*0.14 : 0.012+Math.pow(rng(),3)*0.17,
            strength:0.08+rng()*0.22};
    });
}
function finiteOption(options, key, fallback, min, max, integer = false) {
    const n = options[key] === undefined ? fallback : options[key];
    if (!Number.isFinite(n) || n < min || n > max || (integer && !Number.isInteger(n)))
        throw new RangeError('Invalid planet texture ' + key);
    return n;
}
function normalize(options) {
    if (!options || typeof options !== 'object' || Array.isArray(options)) throw new TypeError('Expected planet texture options');
    if (options.preset !== undefined && !Object.hasOwn(PRESETS, options.preset)) throw new RangeError('Unknown planet preset');
    const version = options.version === undefined ? VERSION : options.version;
    if (![1,2].includes(version)) throw new RangeError('Unsupported planet texture algorithm version');
    const opts = Object.assign({}, PRESETS[options.preset], options);
    const type = Object.hasOwn(ALIASES, opts.type) ? ALIASES[opts.type] : (opts.type === undefined ? 'earth-like' : opts.type);
    if (!Object.hasOwn(TYPES, type)) throw new RangeError('Unknown or deferred planet texture type');
    const style = opts.style === undefined ? 'realistic' : opts.style;
    if (!['realistic','anime'].includes(style)) throw new RangeError('Unknown planet texture style');
    const seed = opts.seed === undefined ? 0 : opts.seed;
    if (!(typeof seed === 'string' || (typeof seed === 'number' && Number.isSafeInteger(seed))))
        throw new TypeError('Planet texture seed must be a string or safe integer');
    const width = finiteOption(opts,'width',version >= 2 && style === 'realistic' ? 1024 : 512,16,2048,true);
    const height = finiteOption(opts,'height',width/2,8,1024,true);
    if (width !== height*2) throw new RangeError('Planet maps require width = 2 * height');
    const colorfulJovian = version >= 2 && type === 'ammonia-clouds' && style === 'anime';
    const defaultColors = colorfulJovian ? ['#a64c53','#d48562','#e9bf8e','#f7e8ce'] : TYPES[type].colors;
    const colors = opts.colors === undefined ? defaultColors : opts.colors;
    // Independent seed stream makes storm-free variants possible without gameplay RNG.
    const stormRng = random(hashString(typeof seed + ':' + seed + ':storm-count'));
    const defaultStormCount = colorfulJovian ? (stormRng()<0.2 ? 0 : 1+Math.floor(stormRng()*4)) : 4;
    if (!Array.isArray(colors) || colors.length !== TYPES[type].colors.length || colors.some(c => !/^#[0-9a-fA-F]{6}$/.test(c)))
        throw new TypeError('Planet palette must have the type\'s number of #RRGGBB colors');
    return {version, type, style, seed, width, height, colors:[...colors],
        cloudCover:finiteOption(opts,'cloudCover',0.48,0,1),
        oceanLevel:finiteOption(opts,'oceanLevel',0.53,0.2,0.8),
        contrast:finiteOption(opts,'contrast',1,0,1),
        bandFrequency:finiteOption(opts,'bandFrequency',28,4,64),
        stormCount:finiteOption(opts,'stormCount',defaultStormCount,0,12,true)};
}

function createGenerator(options = {}) {
    const descriptor = normalize(options), {type, style} = descriptor;
    Object.freeze(descriptor.colors); Object.freeze(descriptor);
    const seed = hashString(typeof descriptor.seed + ':' + descriptor.seed + ':' + type);
    const rng = random(seed), phase = rng()*TAU, scale = 2.3+rng()*1.7;
    const craters = features(rng, type === 'cratered' ? 110 : type === 'desert' ? 25 : 45);
    const storms = features(rng, descriptor.stormCount, true);
    const colorfulJovian = descriptor.version >= 2 && type === 'ammonia-clouds' && style === 'anime';
    if (colorfulJovian) storms.forEach((storm,i) => { storm.radius *= i === 0 ? 2 : 1.2; });
    const palette = descriptor.colors.map(rgb);
    const channels = [0,1,2].map(() => 0.94+rng()*0.12);
    const tint = color => color.map((n,i) => clamp(n*channels[i]));
    const colors = palette.map(tint);
    function gradient(t) {
        t = clamp(t)*(colors.length-1);
        if (style === 'anime') return colors[Math.round(t)];
        const i = Math.min(colors.length-2, Math.floor(t));
        return colors[i].map((c,k) => mix(c, colors[i+1][k], t-i));
    }
    function craterAlbedo(p) {
        let delta = 0;
        for (const f of craters) {
            // Chord distance on the sphere: circles stay circular across UV seams/poles.
            const d2 = 2-2*(p[0]*f.center[0]+p[1]*f.center[1]+p[2]*f.center[2]);
            if (d2 > f.radius*f.radius*1.6) continue;
            const d = Math.sqrt(Math.max(0,d2))/f.radius;
            // Symmetric deposits and ejecta, never a directional crater shadow.
            delta -= f.strength*(1-smooth(0.65,0.95,d));
            delta += f.strength*0.7*Math.exp(-Math.pow((d-1)/0.09,2));
        }
        return delta;
    }
    function sample(u, v) {
        if (!Number.isFinite(u) || !Number.isFinite(v) || v < 0 || v > 1) throw new RangeError('Invalid texture coordinates');
        const p = sphere(u,v), latitude = Math.abs(p[1]);
        const broad = fbm(p,type === 'earth-like' ? scale*0.45 : scale,seed);
        const detail = fbm(p,scale*5,seed+7919,style === 'anime' ? 2 : 4);
        const material = broad*0.8+detail*0.2;
        if (TYPES[type].family === 'gas') {
            const warp = (broad-0.5)*0.19;
            let band = Math.sin((p[1]+warp)*descriptor.bandFrequency+phase)*0.24;
            band += Math.sin((p[1]+warp*0.7)*descriptor.bandFrequency*2.4+phase)*0.06;
            let t = 0.53+descriptor.contrast*(band+(detail-0.5)*0.5);
            let spotColor;
            for (const f of storms) {
                // Elliptical distance in a local spherical tangent frame.
                const east = [-f.center[2],0,f.center[0]], eastLength = Math.hypot(east[0],east[2]);
                const north = [-f.center[1]*f.center[0]/eastLength,eastLength,-f.center[1]*f.center[2]/eastLength];
                const ex = (p[0]*east[0]+p[2]*east[2])/eastLength;
                const ny = p[0]*north[0]+p[1]*north[1]+p[2]*north[2];
                const facing = p[0]*f.center[0]+p[1]*f.center[1]+p[2]*f.center[2];
                const d = Math.hypot(ex/f.radius,ny/(f.radius*0.45));
                if (facing > 0 && d < 1.2) {
                    const angle = Math.atan2(ny,ex);
                    // Flat concentric material regions keep ovals visible after palette quantization.
                    if (colorfulJovian && descriptor.contrast > 0 && d < 1.1)
                        spotColor = colors[d < 0.62 ? 0 : d < 0.92 ? 1 : 2];
                    t = mix(t, type === 'ice-giant' ? 0.15 : 0.3+0.1*Math.sin(d*18+angle*2),
                        (1-smooth(0.65,1.2,d))*descriptor.contrast);
                }
            }
            return spotColor || gradient(t);
        }
        if (TYPES[type].family === 'haze') {
            // Low visible-light contrast; UV-enhanced Venus images are not true color.
            const t = 0.56+descriptor.contrast*((material-0.5)*0.42+Math.sin(p[1]*8+(broad-0.5)*4+phase)*0.05);
            return style === 'anime' ? colors[t<0.52?0:t>0.60?2:1] : gradient(t);
        }
        if (type === 'earth-like') {
            const sea = descriptor.oceanLevel, land = broad > sea;
            let color;
            if (!land) {
                const coast = smooth(sea-0.065,sea,broad);
                color = colors[0].map((c,k) => mix(c,colors[1][k],style === 'anime' ? (coast>0.5?1:0) : coast));
            } else {
                const dry = smooth(0.08,0.4,latitude)*(1-smooth(0.5,0.7,latitude));
                const high = smooth(sea+0.11,sea+0.24,broad);
                const t = clamp(dry*0.7+(detail-0.5)*0.7+high*0.8);
                const slot = style === 'anime' ? Math.round(t*2) : t*2;
                const i = Math.min(1,Math.floor(slot));
                color = colors[2+i].map((c,k) => mix(c,colors[3+i][k],slot-i));
            }
            const ice = smooth(0.91,0.98,latitude+(detail-0.5)*0.06);
            color = color.map((c,k) => mix(c,colors[5][k],style === 'anime' ? (ice>0.5?1:0) : ice));
            if (descriptor.cloudCover > 0) {
                const cp = [p[0]+(detail-0.5)*0.14,p[1],p[2]+(broad-0.5)*0.14];
                const cloud = fbm(cp,7,seed+19001,4);
                // Cover is an artistic control, not a meteorological percentage.
                const threshold = mix(0.76,0.3,descriptor.cloudCover);
                let opacity = smooth(threshold,threshold+0.1,cloud);
                if (style === 'anime') opacity = opacity>0.45 ? 1 : 0;
                color = color.map((c,k) => mix(c,colors[5][k],opacity));
            }
            return color;
        }
        if (type === 'methane-lakes') {
            const lake = latitude > 0.72 && broad < 0.49;
            if (lake) return colors[0];
            const dune = Math.sin((p[0]+(broad-0.5)*0.4)*110+phase);
            const t = clamp((material-0.25)*1.6+(latitude<0.5?dune*0.06:0));
            const i = style === 'anime' ? Math.round(t*2) : t*2, lo = Math.min(1,Math.floor(i));
            return colors[lo+1].map((c,k) => mix(c,colors[lo+2][k],i-lo));
        }
        if (type === 'volcanic') {
            // Sulfur/frost deposits and dark cooled flows. No glowing lava or emitted light.
            let t = 0.73+(material-0.5)*0.9;
            for (const f of craters) {
                const d2 = 2-2*(p[0]*f.center[0]+p[1]*f.center[1]+p[2]*f.center[2]);
                const radius = f.radius*1.8;
                if (d2 > radius*radius) continue;
                const d = Math.sqrt(Math.max(0,d2))/radius;
                const deposit = 1-smooth(0.65,1,d);
                t = mix(t,0.36,deposit);
                if (d < 0.32+(detail-0.5)*0.12) t = 0.05;
            }
            return gradient(t);
        }
        if (TYPES[type].family === 'ice') {
            const ridge = Math.abs(fbm(p,3.5,seed+3001,2)-0.5);
            const crack = 1-smooth(0.008,0.023,ridge);
            const t = type === 'subsurface-ocean' ? 0.8+(material-0.5)*0.38-crack*0.55
                : (material-0.2)*1.4-crack*0.13+craterAlbedo(p)*0.7;
            return gradient(t);
        }
        let t = (material-0.15)*1.35+craterAlbedo(p);
        if (type === 'desert') {
            const dune = Math.sin(p[0]*95+(broad-0.5)*10+phase);
            t += dune*0.035;
            const frost = smooth(0.96,0.995,latitude+(detail-0.5)*0.03);
            return gradient(t).map(c => mix(c,0.88,style === 'anime' ? (frost>0.5?1:0) : frost));
        }
        return gradient(t);
    }
    // Shared RGB8 quantization keeps canvas previews and PDG paint output identical.
    function sampleRGB(u,v) { return sample(u,v).map(n => Math.round(clamp(n)*255)); }
    function draw(port, backend = globalThis.pdg) {
        if (!backend || !port || typeof port.drawRect !== 'function') throw new TypeError('PDG drawing backend and Port required');
        const attrs = new backend.Attributes().lineStyle(backend.lineStyle_None).fillOpacity(1);
        const rect = new backend.Rect(0,0,1,1), color = new backend.Color(0,0,0,1);
        try {
            for (let y = 0; y < descriptor.height; y++) {
                let start = 0, last;
                for (let x = 0; x <= descriptor.width; x++) {
                    const next = x < descriptor.width ? sampleRGB((x+0.5)/descriptor.width,(y+0.5)/descriptor.height) : null;
                    if (last && (!next || next.some((n,i) => n !== last[i]))) {
                        color.red=last[0]/255; color.green=last[1]/255; color.blue=last[2]/255;
                        attrs.fillColor(color);
                        rect.left=start; rect.top=y; rect.right=x; rect.bottom=y+1;
                        port.drawRect(rect,attrs);
                        start=x;
                    }
                    last=next;
                }
            }
        } finally {
            for (const value of [attrs,rect,color]) if (typeof value.delete === 'function') value.delete();
        }
        return descriptor;
    }
    return Object.freeze({descriptor, sampleRGB, draw});
}

function createTexture(options = {}, backend = globalThis.pdg) {
    const generator = createGenerator(options);
    if (!backend || !backend.gfx || typeof backend.gfx.createOffscreenPort !== 'function')
        throw new Error('Planet textures require a graphics-enabled PDG runtime');
    const {width,height} = generator.descriptor, rect = new backend.Rect(width,height);
    let port, image;
    try {
        port = backend.gfx.createOffscreenPort(rect);
        if (!port) throw new Error('Could not allocate planet texture surface');
        generator.draw(port,backend);
        image = new backend.Image(port,backend.CopyPixels);
        if (typeof image.setEdgeClamping === 'function') image.setEdgeClamping(false);
    } catch (error) {
        if (image && typeof image.delete === 'function') image.delete();
        throw error;
    } finally {
        if (port) backend.gfx.closeGraphicsPort(port);
        if (typeof rect.delete === 'function') rect.delete();
    }
    let disposed = false;
    return Object.freeze({image, descriptor:generator.descriptor, dispose() {
        if (!disposed) { disposed=true; if (typeof image.delete === 'function') image.delete(); }
    }});
}
module.exports = {VERSION,TYPES,PRESETS,createGenerator,createTexture};
