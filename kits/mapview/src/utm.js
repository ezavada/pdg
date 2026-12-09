'use strict';
// WGS84 UTM, Snyder transverse-Mercator series. Metres; northing includes southern false northing.
// The map camera remains spherical AE. UTM is an independent, geographically fixed measuring grid.
const {RAD, DEG, wrap, clamp} = require('./projection');
const A = 6378137, F = 1 / 298.257223563, E2 = F * (2 - F), EP2 = E2 / (1 - E2), K = .9996;
const E4 = E2 * E2, E6 = E4 * E2;
function zoneAt(lon, lat) {
    lon = wrap(lon);
    let zone = clamp(Math.floor((lon + 180) / 6) + 1, 1, 60);
    if (lat >= 56 && lat < 64 && lon >= 3 && lon < 12) zone = 32;
    if (lat >= 72 && lat < 84 && lon >= 0 && lon < 42)
        zone = lon < 9 ? 31 : lon < 21 ? 33 : lon < 33 ? 35 : 37;
    return {zone, south: lat < 0};
}
function forward(lon, lat, frame = zoneAt(lon, lat)) {
    const phi = lat * RAD, dl = wrap(lon - (frame.zone * 6 - 183)) * RAD;
    const s = Math.sin(phi), c = Math.cos(phi), t = Math.tan(phi);
    const n = A / Math.sqrt(1 - E2 * s * s), T = t * t, C = EP2 * c * c, a = c * dl;
    const m = A * ((1 - E2 / 4 - 3 * E4 / 64 - 5 * E6 / 256) * phi -
        (3 * E2 / 8 + 3 * E4 / 32 + 45 * E6 / 1024) * Math.sin(2 * phi) +
        (15 * E4 / 256 + 45 * E6 / 1024) * Math.sin(4 * phi) - 35 * E6 / 3072 * Math.sin(6 * phi));
    return {x: 500000 + K * n * (a + (1 - T + C) * a ** 3 / 6 +
        (5 - 18 * T + T * T + 72 * C - 58 * EP2) * a ** 5 / 120),
    y: (frame.south ? 10000000 : 0) + K * (m + n * t * (a * a / 2 +
        (5 - T + 9 * C + 4 * C * C) * a ** 4 / 24 +
        (61 - 58 * T + T * T + 600 * C - 330 * EP2) * a ** 6 / 720))};
}
function inverse(x, y, frame) {
    const m = (y - (frame.south ? 10000000 : 0)) / K;
    const mu = m / (A * (1 - E2 / 4 - 3 * E4 / 64 - 5 * E6 / 256));
    const e1 = (1 - Math.sqrt(1 - E2)) / (1 + Math.sqrt(1 - E2));
    const p = mu + (3 * e1 / 2 - 27 * e1 ** 3 / 32) * Math.sin(2 * mu) +
        (21 * e1 * e1 / 16 - 55 * e1 ** 4 / 32) * Math.sin(4 * mu) +
        151 * e1 ** 3 / 96 * Math.sin(6 * mu) + 1097 * e1 ** 4 / 512 * Math.sin(8 * mu);
    const sp = Math.sin(p), cp = Math.cos(p), tp = Math.tan(p);
    const n = A / Math.sqrt(1 - E2 * sp * sp), r = A * (1 - E2) / (1 - E2 * sp * sp) ** 1.5;
    const T = tp * tp, C = EP2 * cp * cp, d = (x - 500000) / (n * K);
    const lat = p - n * tp / r * (d * d / 2 - (5 + 3 * T + 10 * C - 4 * C * C - 9 * EP2) * d ** 4 / 24 +
        (61 + 90 * T + 298 * C + 45 * T * T - 252 * EP2 - 3 * C * C) * d ** 6 / 720);
    const lon = (d - (1 + 2 * T + C) * d ** 3 / 6 +
        (5 - 2 * C + 28 * T - 3 * C * C + 8 * EP2 + 24 * T * T) * d ** 5 / 120) / cp;
    return {lon: wrap(frame.zone * 6 - 183 + lon * DEG), lat: lat * DEG};
}
module.exports = {zoneAt, forward, inverse};
