'use strict';
// Package the same camera, input, geography and atlas renderer into a portable review artifact.
const fs = require('fs'), path = require('path');
const base = path.resolve(__dirname, '..'), output = process.argv[2] || '/tmp/pdg-mapview.html';
const modules = {};
for (const file of ['projection', 'camera', 'geometry', 'atlas', 'interaction', 'index', 'demo-view',
    'grids', 'utm', 'ups', 'map-drawing'])
    modules['./' + file] = fs.readFileSync(path.join(base, 'src', file + '.js'), 'utf8');
const data = JSON.parse(fs.readFileSync(path.join(base, 'assets', 'world.json'), 'utf8'));
const london = JSON.parse(fs.readFileSync(path.join(base, 'assets', 'london-1862.json'), 'utf8'));
const drawing = JSON.parse(fs.readFileSync(path.join(base, 'assets', 'london-1862-drawing.json'), 'utf8'));
const script = fs.readFileSync(path.join(__dirname, 'preview.js'), 'utf8');
const factories = Object.entries(modules).map(([id, source]) => JSON.stringify(id) + ':function(module,exports,require){\n' + source + '\n}').join(',\n');
const html = `<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>PDG Mapview · 1862</title>
<style>*{box-sizing:border-box}html,body{margin:0;width:100%;height:100%;overflow:hidden;background:#ede3c9}
canvas{display:block;width:100%;height:100%;touch-action:none;outline:none;cursor:grab}canvas.dragging{cursor:grabbing}
#failure{position:absolute;inset:20px;background:#ede3c9;color:#8b533b;white-space:pre-wrap;font:16px monospace}
</style></head><body><canvas id="map" tabindex="0" aria-label="Interactive world atlas. Drag to pan, scroll to zoom. Plus and minus zoom, arrow keys pan, Home resets the world."></canvas>
<script>const factories={${factories}};const cache={};function require(id){if(!cache[id]){const m={exports:{}};cache[id]=m;factories[id](m,m.exports,require);}return cache[id].exports;}
const worldData=${JSON.stringify(data)};const londonData=${JSON.stringify(london)};
const londonDrawing=${JSON.stringify(drawing)};
${script.replace(/<\/script/gi, '<\\/script')}\n</script></body></html>`;
fs.writeFileSync(output, html);
console.log(output);
