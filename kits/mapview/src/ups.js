'use strict';
// WGS84 Universal Polar Stereographic (EPSG:32661 / 32761), metres.
const {RAD, DEG} = require('./projection');
const A = 6378137, E = Math.sqrt(6.6943799901413165e-3), K = .994, FALSE = 2000000;
const C = Math.sqrt((1 + E) ** (1 + E) * (1 - E) ** (1 - E));
function forward(lon, lat, frame = {south: lat < 0}) {
    const phi = Math.abs(lat) * RAD, l = lon * RAD, s = Math.sin(phi);
    const t = Math.tan(Math.PI / 4 - phi / 2) / ((1 - E * s) / (1 + E * s)) ** (E / 2);
    const rho = 2 * A * K * t / C;
    return {x: FALSE + rho * Math.sin(l), y: FALSE + (frame.south ? 1 : -1) * rho * Math.cos(l)};
}
function inverse(x, y, frame) {
    const dx = x - FALSE, dy = y - FALSE, t = Math.hypot(dx, dy) * C / (2 * A * K);
    let phi = Math.PI / 2 - 2 * Math.atan(t);
    for (let i = 0; i < 8; i++) phi = Math.PI / 2 - 2 * Math.atan(t * ((1 - E * Math.sin(phi)) / (1 + E * Math.sin(phi))) ** (E / 2));
    return {lon: Math.atan2(dx, (frame.south ? 1 : -1) * dy) * DEG, lat: (frame.south ? -1 : 1) * phi * DEG};
}
module.exports = {forward, inverse};
