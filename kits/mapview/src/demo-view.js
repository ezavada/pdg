'use strict';
const {MapCamera, Atlas, MapInteraction, COLORS: C, projection: P} = require('./index');
const {MapDrawing} = require('./map-drawing');
const PRESETS = [
    {id: 'world', label: 'World', center: {lon: 0, lat: 0}, zoom: 0},
    {id: 'europe', label: 'Europe', center: {lon: 12, lat: 48}, zoom: 3.1},
    {id: 'pacific', label: 'Pacific', center: {lon: 179, lat: 20}, zoom: 2.8},
    {id: 'arctic', label: 'High latitude', center: {lon: 17, lat: 78}, zoom: 4.8},
    {id: 'north-pole', label: 'North Pole', center: {lon: 0, lat: 90}, zoom: 5},
    {id: 'south-pole', label: 'South Pole', center: {lon: 0, lat: -90}, zoom: 5},
    {id: 'london', label: 'London 1862', center: {lon: -.105, lat: 51.512}, zoom: 14}
];
class DemoView {
    constructor(data, options = {}) {
        this.camera = new MapCamera(); this.atlas = new Atlas(data);
        this.input = new MapInteraction(this.camera); this.pointer = null;
        this.detailLayer = options.detail && options.drawing ? new MapDrawing(options.detail, options.drawing) : null;
        this.buttons = []; this.crosshair = false;
        this.showGraticule = true; this.showMetricGrid = true; this.renderRevision = 0;
        this.resize(1280, 900);
    }
    resize(width, height) {
        this.width = Math.max(320, width); this.height = Math.max(340, height);
        this.compact = this.width < 1350;
        const top = this.compact ? (this.width < 700 ? 176 : 140) : 104;
        this.frame = {x: 24, y: top, width: this.width - 48, height: this.height - top - 110};
        this.input.cancel(); this.camera.setViewport(this.frame.width, this.frame.height);
        const columns = this.width < 700 ? 4 : PRESETS.length;
        const cell = this.compact ? (this.width - 64) / columns : 94;
        this.buttons = PRESETS.map((preset, i) => ({...preset,
            x: this.compact ? 32 + (i % columns) * cell : this.width - 32 - PRESETS.length * cell + i * cell,
            y: this.compact ? 88 + Math.floor(i / columns) * 36 : 34, width: cell - 5, height: 31}));
    }
    local(point) { return {x: point.x - this.frame.x, y: point.y - this.frame.y}; }
    inside(point) { return point.x >= this.frame.x && point.y >= this.frame.y &&
        point.x < this.frame.x + this.frame.width && point.y < this.frame.y + this.frame.height; }
    action(id) {
        const preset = PRESETS.find(p => p.id === id);
        if (preset) { this.input.cancel(); this.camera.setView(preset.center, preset.zoom); }
        if (id === 'crosshair') this.crosshair = !this.crosshair;
    }
    down(point, time, id = 0) {
        const button = this.buttons.find(b => point.x >= b.x && point.x < b.x + b.width && point.y >= b.y && point.y < b.y + b.height);
        if (button) { this.action(button.id); return true; }
        if (!this.inside(point)) return false;
        return this.input.down(this.local(point), time, id);
    }
    move(point, time, id = 0) {
        this.pointer = this.inside(point) ? this.local(point) : null;
        return this.input.move(this.local(point), time, id);
    }
    up(time, id = 0, cancelled = false) { return this.input.up(time, id, cancelled); }
    wheel(delta, point, shift = false, horizontal = 0) {
        if (!this.inside(point)) return false;
        return this.input.wheel(delta, this.local(point), shift, horizontal);
    }
    doubleClick(point) { return this.inside(point) && this.camera.zoomBy(1, this.local(point)); }
    key(key) {
        if (key.toLowerCase() === 'g') this.showMetricGrid = !this.showMetricGrid;
        else if (key.toLowerCase() === 'l') this.showGraticule = !this.showGraticule;
        else return this.input.key(key);
        this.renderRevision++; return true;
    }
    mapOptions() { return {crosshair: this.crosshair, detailLayer: this.detailLayer,
        graticule: this.showGraticule, metricGrid: this.showMetricGrid}; }
    draw(painter, drawMap) {
        const w = this.width, h = this.height, f = this.frame, c = this.camera;
        painter.rect(0, 0, w, h, C.paper);
        const title = c.zoom >= 8 && this.detailLayer?.containsCenter(c) ? this.detailLayer.drawing.title : 'A General Chart of the World';
        const year = this.detailLayer?.drawing.date ?? 1862;
        painter.text(title + ' · ' + year, 32, 49, this.compact ? 25 : 33, C.ink);
        painter.text('P D G    /    M A P V I E W     K I T', 34, 76, 10, C.accent);
        if (!this.compact) painter.text('No. 01', w - 32, 81, 11, C.muted, 'right', true);
        for (const b of this.buttons) {
            painter.rect(b.x, b.y, b.width, b.height, '#e4d9bd', '#b7a98a', .7);
            const label = b.width < 70 ? b.id === 'arctic' ? 'North' : b.id === 'london' ? 'London' : b.label : b.label;
            painter.text(label, b.x + b.width / 2, b.y + 20, b.width < 90 ? 10 : 12, C.ink, 'center');
        }
        painter.rect(f.x - 5, f.y - 5, f.width + 10, f.height + 10, null, C.ink, 1.2);
        painter.rect(f.x - 2, f.y - 2, f.width + 4, f.height + 4, null, C.muted, .5);
        if (drawMap) drawMap(painter, f);
        else painter.viewport(f.x, f.y, f.width, f.height, p => this.atlas.draw(p, c, this.mapOptions()));
        const blend = c.blend, status = blend === 0 ? 'MERCATOR' : blend === 1 ? 'AZIMUTHAL EQUIDISTANT' : 'MERCATOR  →  LOCAL EQUIDISTANT';
        painter.text(status, 28, h - 74, this.compact ? 10 : 12, C.ink);
        if (!this.compact) {
            const x = Math.min(w * .36, 450);
            painter.text('WORLD', x, h - 74, 10, C.muted);
            painter.line([[x + 53, h - 78], [x + 178, h - 78]], '#b9ac8d', 3);
            if (blend > 0) painter.line([[x + 53, h - 78], [x + 53 + blend * 125, h - 78]], C.accent, 3);
            painter.circle(x + 53 + blend * 125, h - 78, 3.5, C.accent);
            painter.text('LOCAL', x + 191, h - 74, 10, C.muted);
            painter.text('Zoom ' + c.zoom.toFixed(2), x + 260, h - 74, 12, C.ink);
        }
        this.scaleBar(painter, w - (this.compact ? 145 : 220), h - 77);
        const g = this.pointer && c.unproject(this.pointer);
        const coord = g ? formatCoordinates(g) : formatCoordinates(c.center) + '  ·  center';
        if (!this.compact) painter.text(coord, w - 29, h - 45, 12, C.muted, 'right');
        painter.text('Drag to pan  ·  Wheel to zoom  ·  Double-click to approach', 28, h - 45, this.compact ? 9 : 12, C.ink, 'left', true);
        painter.text(this.compact ? 'Home: world   + / −: zoom   G: km grid   L: lat/lon' :
            'Shift + wheel: pan     Arrows: pan     + / −: zoom     Home: world     Two fingers: pan & pinch     G: km grid     L: lat/lon',
            28, h - 23, this.compact ? 9 : 11, C.muted);
    }
    scaleBar(painter, x, y) {
        const target = this.camera.metersPerPixel * (this.compact ? 75 : 120);
        const power = 10 ** Math.floor(Math.log10(target));
        const length = [1, 2, 5, 10].filter(n => n * power <= target).pop() * power;
        const pixels = length / this.camera.metersPerPixel;
        painter.line([[x, y - 4], [x, y + 2], [x + pixels, y + 2], [x + pixels, y - 4]], C.ink, 1);
        painter.text(length >= 1000 ? (length / 1000) + ' km' : length + ' m', x + pixels + 9, y + 4, 11, C.ink);
    }
}
function formatCoordinates(g) {
    const lon = P.wrap(g.lon);
    return Math.abs(g.lat).toFixed(3) + '° ' + (g.lat < 0 ? 'S' : 'N') + '   ' +
        Math.abs(lon).toFixed(3) + '° ' + (lon < 0 ? 'W' : 'E');
}
module.exports = {DemoView, PRESETS, formatCoordinates};
