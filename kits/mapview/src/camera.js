'use strict';
const P = require('./projection');
const {clamp, wrap} = P;

class MapCamera {
    constructor(options = {}) {
        this.minZoom = options.minZoom ?? 0;
        this.maxZoom = options.maxZoom ?? 15;
        this.blendStart = options.blendStart ?? 1.5;
        this.blendEnd = options.blendEnd ?? 4.5;
        if (![this.minZoom, this.maxZoom, this.blendStart, this.blendEnd].every(Number.isFinite) ||
            !(this.minZoom >= 0 && this.maxZoom > this.minZoom &&
            this.blendStart >= this.minZoom && this.blendEnd > this.blendStart))
            throw new RangeError('Invalid zoom or projection transition limits');
        this.width = 800; this.height = 600;
        this.center = {lon: 0, lat: 0}; this.zoom = this.minZoom;
        this.targetZoom = this.zoom; this.anchor = null; this.drag = null;
        this.velocity = {x: 0, y: 0}; this.revision = 0;
        this.setViewport(options.width ?? 800, options.height ?? 600);
        this.setView(options.center ?? this.center, options.zoom ?? this.zoom);
    }
    get blend() { return P.blendAt(this.zoom, this.blendStart, this.blendEnd); }
    get scale() { return this.baseScale * 2 ** this.zoom; }
    get metersPerPixel() { return P.RADIUS * P.referenceCosine(this.center.lat) / this.scale; }
    get latitudeLimit() { return 80 + 10 * this.blend; }
    get projectionCenter() { return {...this.center, meridian: this.poleMeridian}; }
    constrainCenter() {
        this.center.lat = clamp(this.center.lat, -this.latitudeLimit, this.latitudeLimit);
        if (Math.abs(this.center.lat) <= 80) this.poleMeridian = this.center.lon;
    }
    normalizeLongitude() {
        const normalized = wrap(this.center.lon);
        this.poleMeridian += normalized - this.center.lon; this.center.lon = normalized;
    }
    displacedCenter(east, north) {
        const c = P.displaced(this.center, east, north);
        c.lon = this.center.lon + wrap(c.lon - this.center.lon);
        return {...c, meridian: this.poleMeridian};
    }
    get moving() { return Math.abs(this.targetZoom - this.zoom) > 1e-5 || Math.hypot(this.velocity.x, this.velocity.y) > 2; }
    setViewport(width, height) {
        if (![width, height].every(v => Number.isFinite(v) && v > 0)) throw new RangeError('Invalid viewport');
        if (this.width === width && this.height === height && this.baseScale) return;
        this.width = width; this.height = height;
        // Fit the whole world through +/-80 degrees in the overview; Mercator excludes the poles.
        this.baseScale = Math.max(1, Math.min((width - Math.min(48, width / 5)) / (2 * Math.PI),
            (height - Math.min(32, height / 5)) / (2 * P.mercator(80))));
        this.stop(); this.revision++;
    }
    setView(center, zoom = this.zoom) {
        if (![center.lon, center.lat, zoom].every(Number.isFinite)) throw new RangeError('Invalid camera position');
        this.zoom = clamp(zoom, this.minZoom, this.maxZoom);
        this.center = {lon: wrap(center.lon), lat: center.lat}; this.poleMeridian = this.center.lon;
        this.constrainCenter(); this.stop(); this.revision++;
    }
    reset() { this.setView({lon: 0, lat: 0}, this.minZoom); }
    stop() { this.targetZoom = this.zoom; this.anchor = null; this.drag = null; this.velocity = {x: 0, y: 0}; }
    project(geo, unwrapped = false) {
        const p = P.forward(geo.lon, geo.lat, this.projectionCenter, this.blend, unwrapped);
        return p && {x: this.width / 2 + p.x * this.scale, y: this.height / 2 + p.y * this.scale};
    }
    unproject(point) {
        if (this.blend === 0 && Math.abs((point.x - this.width / 2) / this.scale) > Math.PI) return null;
        return P.inverse((point.x - this.width / 2) / this.scale,
            (point.y - this.height / 2) / this.scale, this.projectionCenter, this.blend);
    }
    // Solve the camera center, rather than applying pixel offsets in a second coordinate space.
    // Thus basemap, picking and future force overlays always use exactly the same transform.
    hold(geo, point) {
        const target = {x: (point.x - this.width / 2) / this.scale, y: (point.y - this.height / 2) / this.scale};
        this.constrainCenter();
        const blend = this.blend, h = 1e-6;
        for (let i = 0; i < 24; i++) {
            const center = this.projectionCenter, p = P.forward(geo.lon, geo.lat, center, blend);
            if (!p) return false;
            const ex = p.x - target.x, ey = p.y - target.y, error = Math.hypot(ex, ey);
            if (error * this.scale < .0001) return true;
            const sample = (east, north) => P.forward(geo.lon, geo.lat,
                this.displacedCenter(east, north), blend);
            const a = sample(h, 0), b = sample(0, h);
            if (!a || !b) return false;
            const ax = (a.x - p.x) / h, ay = (a.y - p.y) / h;
            const bx = (b.x - p.x) / h, by = (b.y - p.y) / h, det = ax * by - bx * ay;
            if (Math.abs(det) < 1e-12) break;
            let east = -(by * ex - bx * ey) / det, north = -(-ay * ex + ax * ey) / det;
            const size = Math.hypot(east, north), limit = .3;
            if (size > limit) { east *= limit / size; north *= limit / size; }
            let improved = false;
            for (let f = 1; f >= 1 / 64; f /= 2) {
                const candidate = this.displacedCenter(east * f, north * f);
                candidate.lat = clamp(candidate.lat, -this.latitudeLimit, this.latitudeLimit);
                const q = P.forward(geo.lon, geo.lat, {...candidate, meridian: this.poleMeridian}, blend);
                if (q && Math.hypot(q.x - target.x, q.y - target.y) < error) {
                    this.center = {lon: candidate.lon, lat: candidate.lat}; this.constrainCenter(); improved = true; break;
                }
            }
            if (!improved) break;
        }
        return false; // Mercator's overview cannot keep a pole under an off-centre cursor.
    }

    zoomBy(delta, point = {x: this.width / 2, y: this.height / 2}, animate = true) {
        if (!Number.isFinite(delta)) throw new RangeError('Invalid zoom delta');
        const geo = this.unproject(point);
        if (!geo) return false;
        this.velocity = {x: 0, y: 0};
        this.anchor = {geo, point: {...point}};
        this.targetZoom = clamp(this.targetZoom + delta, this.minZoom, this.maxZoom);
        if (!animate) {
            this.zoom = this.targetZoom; this.constrainCenter(); this.hold(geo, point);
            this.normalizeLongitude(); this.revision++;
        }
        return true;
    }
    panBy(dx, dy) {
        if (![dx, dy].every(Number.isFinite)) throw new RangeError('Invalid pan delta');
        const geo = {...this.center};
        this.hold(geo, {x: this.width / 2 + dx, y: this.height / 2 + dy});
        this.normalizeLongitude(); this.revision++;
    }
    beginPan(point, time) {
        this.stop();
        const geo = this.unproject(point);
        if (!geo) return false;
        this.drag = {geo, point: {...point}, time, moved: false}; return true;
    }
    movePan(point, time) {
        if (!this.drag) return false;
        const dt = Math.max(.008, (time - this.drag.time) / 1000);
        const dx = point.x - this.drag.point.x, dy = point.y - this.drag.point.y;
        this.velocity = {x: clamp(dx / dt, -2000, 2000), y: clamp(dy / dt, -2000, 2000)};
        this.hold(this.drag.geo, point); this.normalizeLongitude();
        this.drag.point = {...point}; this.drag.time = time; this.drag.moved ||= Math.hypot(dx, dy) > .1;
        this.revision++; return true;
    }
    endPan(time, fling = true) {
        if (!this.drag) return;
        if (!fling || !this.drag.moved || time - this.drag.time > 90) this.velocity = {x: 0, y: 0};
        this.drag = null;
    }
    tick(milliseconds) {
        const dt = clamp(milliseconds, 0, 50), before = this.revision;
        if (Math.abs(this.targetZoom - this.zoom) > 1e-5) {
            this.zoom += (this.targetZoom - this.zoom) * (1 - Math.exp(-dt / 85));
            if (Math.abs(this.targetZoom - this.zoom) < 1e-5) this.zoom = this.targetZoom;
            this.constrainCenter();
            if (this.anchor) this.hold(this.anchor.geo, this.anchor.point);
            this.normalizeLongitude(); this.revision++;
        } else if (!this.drag && Math.hypot(this.velocity.x, this.velocity.y) > 2) {
            const decay = Math.exp(-dt / 190), integral = .190 * (1 - decay);
            this.panBy(this.velocity.x * integral, this.velocity.y * integral);
            this.velocity.x *= decay; this.velocity.y *= decay;
        }
        return before !== this.revision;
    }
    // Conservative geographic clipping window. All artificial polygon edges stay outside the port.
    geographicBounds() {
        if (this.blend === 0) {
            return {left: this.center.lon - Math.min(180, this.width / this.scale * P.DEG * .65),
                right: this.center.lon + Math.min(180, this.width / this.scale * P.DEG * .65),
                bottom: -P.MAX_LAT, top: P.MAX_LAT};
        }
        let left = this.center.lon, right = left, bottom = this.center.lat, top = bottom;
        for (let y = -1; y <= 5; y++) for (let x = -1; x <= 5; x++) {
            const g = this.unproject({x: this.width * x / 4, y: this.height * y / 4});
            if (!g) continue;
            const lon = this.center.lon + wrap(g.lon - this.center.lon);
            left = Math.min(left, lon); right = Math.max(right, lon);
            bottom = Math.min(bottom, g.lat); top = Math.max(top, g.lat);
        }
        let containsPole = false;
        for (const lat of [-90, 90]) {
            const p = this.project({lon: this.center.lon, lat});
            if (p && p.x >= -this.width / 4 && p.x <= this.width * 1.25 && p.y >= -this.height / 4 && p.y <= this.height * 1.25) {
                containsPole = true; bottom = Math.min(bottom, lat); top = Math.max(top, lat);
            }
        }
        const padding = Math.max(.02, 2 ** (3 - this.zoom));
        return {left: containsPole ? this.center.lon - 180 : Math.max(this.center.lon - 180, left - padding),
            right: containsPole ? this.center.lon + 180 : Math.min(this.center.lon + 180, right + padding),
            bottom: Math.max(-90, bottom - padding), top: Math.min(90, top + padding)};
    }
}
module.exports = {MapCamera};
