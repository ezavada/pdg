'use strict';

// The portable JSON stream works in Node, PDG's embedded JS, and browser PDG.
function loadDrawing(pdg, stream) {
    const record = typeof stream === 'string' ? JSON.parse(stream) : stream;
    if (!record || record.format !== 'pdg-polygon-drawing' || record.version !== 1 ||
        !Array.isArray(record.layers) || record.layers.length !== 4) {
        throw new Error('Unsupported polygon drawing stream');
    }
    const drawing = pdg.createDrawing();
    for (const [index, layer] of record.layers.entries()) {
        if (layer.name !== ['light', 'midtone', 'shadow', 'ink'][index] ||
            !/^#[0-9a-f]{6}$/i.test(layer.color) || !Array.isArray(layer.polygons)) {
            throw new Error('Invalid drawing layer');
        }
        for (const points of layer.polygons) {
            if (!Array.isArray(points) || points.length < 3 || points.length > 1000000) {
                throw new Error('Invalid polygon');
            }
            const vertices = [];
            for (const point of points) {
                if (!Array.isArray(point) || point.length !== 2 || !point.every(Number.isFinite)) {
                    throw new Error('Invalid drawing point');
                }
                vertices.push(new pdg.Point(...point));
            }
            // Polygon.addPoint filters adjacent points less than one pixel
            // apart. The array constructor preserves subpixel ink and bridges.
            const polygon = new pdg.Polygon(vertices);
            drawing.addPolygon(polygon, new pdg.Attributes()
                .lineStyle(pdg.lineStyle_None).fillColor(layer.color).fillOpacity(1));
        }
    }
    return drawing;
}
if (typeof module !== 'undefined') module.exports = { loadDrawing };
else globalThis.loadPolygonDrawing = loadDrawing;
