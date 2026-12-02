'use strict';
// Exercise editor edits and exports without requiring a browser or Python packages.
const assert = require('assert/strict'), fs = require('fs'), path = require('path'), vm = require('vm');
const manual = {id: 'manual-block', kind: 'rectangle', center: [20, 20], size: [10, 8], angle: 0,
    points: [[15, 16], [25, 16], [25, 24], [15, 24]], bounds: [15, 16, 25, 24]};
const detected = {...manual, id: 'detected-block', origin: 'detected'};
const bundle = {
    profile: {id: 'test', blocks: [manual], overrides: {}, remove: []},
    drawing: {title: 'Test', date: 1862, sourceSize: [100, 100], crop: [0, 0, 100, 100],
        areas: [], blocks: [manual, detected], roads: [], labels: [], exclude: []},
    source: ''
};
const nodes = new Map();
const document = {getElementById(id) {
    if (!nodes.has(id)) nodes.set(id, {value: id === 'source-opacity' ? '0' : '',
        setAttribute() {}, addEventListener() {}});
    return nodes.get(id);
}};
const context = {document, window: {}};
vm.createContext(context);
const template = fs.readFileSync(path.join(__dirname, '../tools/map-reader/review.html'), 'utf8');
vm.runInContext(template.match(/<script>([\s\S]*?)<\/script>/)[1]
    .replace('/*MAP_READER_DATA*/', JSON.stringify(bundle)), context);
const editor = context.window.mapReader;
const plain = value => JSON.parse(JSON.stringify(value));

assert.deepEqual(plain(editor.exportedProfile().blocks).map(f => f.id), ['manual-block'],
    'Saving a recipe retains manually supplied blocks without an origin field');
editor.select('blocks', 'detected-block');
const modified = JSON.parse(nodes.get('editor').value);
modified.center = [60, 60];
nodes.get('editor').value = JSON.stringify(modified);
nodes.get('apply').onclick();
const recipe = plain(editor.exportedProfile());
assert.deepEqual(recipe.overrides['detected-block'].center, [60, 60]);
assert.equal(recipe.blocks.length, 1, 'Detected edits persist as overrides without duplicating blocks');

editor.addAt('road', [10, 10]); editor.addAt('road', [40, 10]);
const road = plain(editor.drawing.roads[0]);
assert.deepEqual(road.bounds, [10, 6.5, 40, 13.5], 'Road bounds include both offset edges');
for (const edge of road.edges) for (const [x, y] of edge)
    assert(x >= road.bounds[0] && x <= road.bounds[2] && y >= road.bounds[1] && y <= road.bounds[3]);
assert.deepEqual(plain(editor.exportedProfile().roads[0]), road);
console.log('PASS map-reader editor preserves manual blocks, detected edits and road bounds');
