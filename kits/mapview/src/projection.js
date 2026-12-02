'use strict';
// Geographic degrees in; dimensionless Earth radii out. Screen y is south.
const RADIUS = 6371008.8, RAD = Math.PI / 180, DEG = 180 / Math.PI;
const MAX_LAT = 85.0511287798066; // Mercator only: the local projection includes both poles.
const clamp = (v, a, b) => Math.max(a, Math.min(b, v));
const wrap = lon => ((lon + 180) % 360 + 360) % 360 - 180;
const mercator = lat => Math.asinh(Math.tan(clamp(lat, -MAX_LAT, MAX_LAT) * RAD));
const inverseMercator = y => Math.atan(Math.sinh(y)) * DEG;
const smoothstep = t => (t = clamp(t, 0, 1), t * t * (3 - 2 * t));
const referenceCosine = lat => Math.cos(Math.min(80, Math.abs(lat)) * RAD);
// A fixed meridian supplies orientation at the poles, where geographic north is undefined.
const rotation = center => -Math.sign(center.lat) * (center.lon - (center.meridian ?? center.lon)) * RAD *
    smoothstep((Math.abs(center.lat) - 80) / 10);
function rotate(x, y, angle) {
    return {x: x * Math.cos(angle) - y * Math.sin(angle), y: x * Math.sin(angle) + y * Math.cos(angle)};
}
function blendAt(zoom, start = 1.5, end = 4.5) { return smoothstep((zoom - start) / (end - start)); }
function forward(lon, lat, center, blend, unwrapped = false) {
    const dl = (unwrapped ? lon - center.lon : wrap(lon - center.lon)) * RAD;
    const mx = dl, my = mercator(center.lat) - mercator(lat);
    if (blend === 0) return {x: mx, y: my};
    const phi = clamp(lat, -90, 90) * RAD, phi0 = center.lat * RAD;
    const sp = Math.sin(phi), cp = Math.cos(phi), s0 = Math.sin(phi0), c0 = Math.cos(phi0);
    const east = cp * Math.sin(dl), north = c0 * sp - s0 * cp * Math.cos(dl);
    const sinc = Math.hypot(east, north), cosc = s0 * sp + c0 * cp * Math.cos(dl);
    const c = Math.atan2(sinc, cosc);
    if (c > Math.PI - 1e-7) return null; // Antipode has no unique azimuth.
    const k = (c < 1e-7 ? 1 : c / sinc) / referenceCosine(center.lat);
    const a = rotate(k * east, -k * north, rotation(center));
    return {x: mx + blend * (a.x - mx), y: my + blend * (a.y - my)};
}
function inverseAE(x, y, center) {
    const a = rotate(x, y, -rotation(center)), p0 = center.lat * RAD;
    x = a.x * referenceCosine(center.lat); y = -a.y * referenceCosine(center.lat);
    const rho = Math.hypot(x, y);
    if (rho < 1e-14) return {lon: center.lon, lat: center.lat};
    if (rho >= Math.PI) return null;
    const sc = Math.sin(rho), cc = Math.cos(rho), s0 = Math.sin(p0), c0 = Math.cos(p0);
    // Reconstruct the 3-D unit vector in the camera's local frame. atan2 retains
    // precision within metres of a pole, unlike asin(z) near +/-1.
    const east = x * sc / rho, north = c0 * cc - s0 * y * sc / rho;
    const z = s0 * cc + c0 * y * sc / rho;
    return {lon: center.lon + Math.atan2(east, north) * DEG, lat: Math.atan2(z, Math.hypot(east, north)) * DEG};
}
function inverse(x, y, center, blend) {
    if (blend === 0) {
        const lat = inverseMercator(mercator(center.lat) - y);
        return Math.abs(lat) <= MAX_LAT + 1e-8 ? {lon: center.lon + x * DEG, lat} : null;
    }
    const ae = inverseAE(x, y, center);
    if (blend === 1) return ae;
    const mc = {lon: center.lon + x * DEG, lat: inverseMercator(mercator(center.lat) - y)};
    for (const seed of blend > .5 ? [ae, mc] : [mc, ae]) {
        if (!seed) continue;
        let lon = seed.lon, lat = clamp(seed.lat, -90, 90);
        for (let i = 0; i < 24; i++) {
            const p = forward(lon, lat, center, blend, true);
            if (!p) break;
            const ex = p.x - x, ey = p.y - y;
            if (Math.hypot(ex, ey) < 1e-10) return {lon, lat};
            const h = 1e-4, bh = lat > 89 ? -h : h;
            const a = forward(lon + h, lat, center, blend, true), b = forward(lon, lat + bh, center, blend, true);
            if (!a || !b) break;
            const ax = (a.x - p.x) / h, ay = (a.y - p.y) / h, bx = (b.x - p.x) / bh, by = (b.y - p.y) / bh;
            const det = ax * by - bx * ay;
            if (Math.abs(det) < 1e-12) break;
            const dl = clamp((by * ex - bx * ey) / det, -25, 25), dp = clamp((-ay * ex + ax * ey) / det, -15, 15);
            let improved = false;
            for (let f = 1; f >= 1 / 32; f /= 2) {
                const nl = lon - dl * f, np = clamp(lat - dp * f, -90, 90), q = forward(nl, np, center, blend, true);
                if (q && Math.hypot(q.x - x, q.y - y) < Math.hypot(ex, ey)) { lon = nl; lat = np; improved = true; break; }
            }
            if (!improved) break;
        }
    }
    return null;
}
// Move in physical tangent coordinates, including through either pole.
function displaced(center, east, north) {
    const p = center.lat * RAD, l = center.lon * RAD, d = Math.hypot(east, north);
    if (!d) return {lon: center.lon, lat: center.lat};
    const k = Math.sin(d) / d, cp = Math.cos(p), sp = Math.sin(p), cl = Math.cos(l), sl = Math.sin(l);
    const x = cp * cl * Math.cos(d) + k * (-east * sl - north * sp * cl);
    const y = cp * sl * Math.cos(d) + k * (east * cl - north * sp * sl);
    const z = sp * Math.cos(d) + k * north * cp;
    return {lon: Math.atan2(y, x) * DEG, lat: Math.atan2(z, Math.hypot(x, y)) * DEG};
}
module.exports = {RADIUS, RAD, DEG, MAX_LAT, clamp, wrap, mercator, inverseMercator, smoothstep,
    referenceCosine, rotation, displaced, blendAt, forward, inverse};
