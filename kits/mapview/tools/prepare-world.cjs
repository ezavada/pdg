'use strict';
// Offline, reproducible conversion. Download the pinned inputs documented in assets/README.md.
const fs = require('fs'), path = require('path');
if (process.argv.length !== 4) throw Error('Usage: node tools/prepare-world.cjs ne_110m_land.geojson ne_50m_land.geojson');
function extract(file) {
    const geojson = JSON.parse(fs.readFileSync(file, 'utf8')), polygons = [];
    for (const feature of geojson.features) {
        const g = feature.geometry;
        for (const polygon of g.type === 'Polygon' ? [g.coordinates] : g.coordinates)
            polygons.push(polygon.map(ring => ring.map(p => p.map(n => Number(n.toFixed(5))))));
    }
    return polygons;
}
const output = {source: 'Natural Earth v5.1.2, public domain',
    overview: extract(process.argv[2]), detail: extract(process.argv[3])};
fs.writeFileSync(path.join(__dirname, '../assets/world.json'), JSON.stringify(output) + '\n');
console.log('Prepared', output.overview.length, 'overview and', output.detail.length, 'detail polygons');
