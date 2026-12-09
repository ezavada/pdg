'use strict';
const test = require('node:test');
const assert = require('node:assert/strict');
const { loadDrawing } = require('./load-drawing');

function fixture() {
    return { format: 'pdg-polygon-drawing', version: 1, canvas: [40, 40],
        layers: ['light', 'midtone', 'shadow', 'ink'].map((name, i) => ({
            name, color: ['#ffffff', '#dedede', '#b0b0b0', '#202020'][i],
            polygons: [[[2.5, 3], [20, 3], [20, 30], [2.5, 30]]],
        })) };
}

function adapter() {
    return {
        lineStyle_None: 1,
        Point: class { constructor(x, y) { this.x = x; this.y = y; } },
        Polygon: class { constructor(points) { this.points = points; } },
        Attributes: class {
            lineStyle(v) { this.stroke = v; return this; }
            fillColor(v) { this.fill = v; return this; }
            fillOpacity(v) { this.opacity = v; return this; }
        },
        createDrawing() { return { elements: [], addPolygon(polygon, attributes) {
            this.elements.push({ polygon, attributes });
        } }; },
    };
}

test('portable stream creates ordered filled geometry with shared coordinates', () => {
    const drawing = loadDrawing(adapter(), JSON.stringify(fixture()));
    assert.equal(drawing.elements.length, 4);
    assert.deepEqual(drawing.elements.map(e => e.attributes.fill), ['#ffffff', '#dedede', '#b0b0b0', '#202020']);
    for (const element of drawing.elements) {
        assert.equal(element.polygon.points[0].x, 2.5);
        assert.equal(element.polygon.points[0].y, 3);
        assert.equal(element.attributes.stroke, 1);
        assert.equal(element.attributes.opacity, 1);
    }
});

test('loader rejects incompatible format, invalid geometry and reordered shading', () => {
    const invalid = fixture(); invalid.version = 2;
    assert.throws(() => loadDrawing(adapter(), invalid), /Unsupported/);
    const reordered = fixture(); reordered.layers.reverse();
    assert.throws(() => loadDrawing(adapter(), reordered), /layer/);
    const badPoint = fixture(); badPoint.layers[0].polygons[0][0][0] = Infinity;
    assert.throws(() => loadDrawing(adapter(), badPoint), /point/);
    const badPolygon = fixture(); badPolygon.layers[0].polygons[0] = [[0, 0]];
    assert.throws(() => loadDrawing(adapter(), badPolygon), /polygon/);
});

test('actual PDG retains subpixel polygons and transparent hole bridges',
    { skip: !process.env.PDG_TEST_NATIVE }, () => {
        const pdg = require('pdg');
        const record = fixture();
        record.layers[0].polygons = [[[2, 2], [30, 2], [30, 30], [2, 30], [2, 2],
            [8, 8], [8, 24], [24, 24], [24, 8], [8, 8], [2, 2]]];
        record.layers[3].polygons = [[[4, 4], [4.5, 4], [4.5, 20], [4, 20]]];
        const drawing = loadDrawing(pdg, record);
        let index = 0;
        for (const layer of record.layers) for (const points of layer.polygons) {
            const actual = drawing.getElement(index++).getControlPoints();
            assert.deepEqual(actual.map(p => [p.x, p.y]), points);
        }
        const hole = new pdg.Polygon(record.layers[0].polygons[0].map(p => new pdg.Point(...p)));
        assert.equal(hole.contains(new pdg.Point(5, 5)), true);
        assert.equal(hole.contains(new pdg.Point(16, 16)), false);
    });
