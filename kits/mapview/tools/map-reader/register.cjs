'use strict';
// Refit any scan-pixel / geographic landmark descriptor; never alter its source scan.
const fs = require('fs'), P = require('../../src/projection');
function register(file, check = false) {
    const original = fs.readFileSync(file, 'utf8'), descriptor = JSON.parse(original);
    const normalization = P.RADIUS * P.referenceCosine(descriptor.origin.lat);
    function solve(matrix, values) {
        const a = matrix.map((row, i) => [...row, values[i]]);
        for (let i = 0; i < 3; i++) {
            let pivot = i;
            for (let j = i + 1; j < 3; j++) if (Math.abs(a[j][i]) > Math.abs(a[pivot][i])) pivot = j;
            [a[i], a[pivot]] = [a[pivot], a[i]];
            const divisor = a[i][i];
            if (Math.abs(divisor) < 1e-12) throw Error('Georeference controls are degenerate');
            for (let j = i; j < 4; j++) a[i][j] /= divisor;
            for (let row = 0; row < 3; row++) if (row !== i) {
                const factor = a[row][i];
                for (let j = i; j < 4; j++) a[row][j] -= factor * a[i][j];
            }
        }
        return a.map(row => row[3]);
    }
    const matrix = Array.from({length: 3}, () => [0, 0, 0]), east = [0, 0, 0], north = [0, 0, 0];
    for (const control of descriptor.controls) {
        const p = P.forward(control.lon, control.lat, descriptor.origin, 1), v = [1, ...control.pixel];
        for (let i = 0; i < 3; i++) {
            east[i] += v[i] * p.x * normalization; north[i] -= v[i] * p.y * normalization;
            for (let j = 0; j < 3; j++) matrix[i][j] += v[i] * v[j];
        }
    }
    descriptor.transform = {east: solve(matrix, east), north: solve(matrix, north)};
    for (const control of descriptor.controls) {
        const p = P.forward(control.lon, control.lat, descriptor.origin, 1), v = [1, ...control.pixel];
        control.residualMeters = Math.hypot(
            v.reduce((sum, n, i) => sum + n * descriptor.transform.east[i], 0) - p.x * normalization,
            v.reduce((sum, n, i) => sum + n * descriptor.transform.north[i], 0) + p.y * normalization);
    }
    descriptor.fitRMSMeters = Math.sqrt(descriptor.controls.reduce((sum, c) => sum + c.residualMeters ** 2, 0) / descriptor.controls.length);
    const output = JSON.stringify(descriptor, null, 2) + '\n';
    if (check) {
        if (output !== original) throw Error('Map georeference differs from its control points; rerun this script');
    } else fs.writeFileSync(file, output);
    console.log((descriptor.title || descriptor.id || 'Map') + ' georeference: ' + descriptor.fitRMSMeters.toFixed(1) + ' m RMS fit residual');

    return descriptor;
}
if (require.main === module) {
    const file = process.argv.find((v, i) => i > 1 && !v.startsWith('--'));
    if (!file) throw Error('Usage: node tools/map-reader/register.cjs descriptor.json [--check]');
    register(file, process.argv.includes('--check'));
}
module.exports = {register};
