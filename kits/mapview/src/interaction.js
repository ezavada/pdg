'use strict';
class MapInteraction {
    constructor(camera) { this.camera = camera; this.pointers = new Map(); this.pinch = null; }
    down(point, time, id = 0) {
        if (!this.pointers.size && !this.camera.unproject(point)) return false;
        this.pointers.set(id, {...point});
        if (this.pointers.size === 1) return this.camera.beginPan(point, time);
        this.camera.stop(); this.pinch = this.gesture(); return true;
    }
    gesture() {
        const [a, b] = [...this.pointers.values()];
        return b && {x: (a.x + b.x) / 2, y: (a.y + b.y) / 2, distance: Math.hypot(a.x - b.x, a.y - b.y)};
    }
    move(point, time, id = 0) {
        if (!this.pointers.has(id)) return false;
        this.pointers.set(id, {...point});
        if (this.pointers.size === 1) return this.camera.movePan(point, time);
        const next = this.gesture(), prev = this.pinch;
        this.camera.panBy(next.x - prev.x, next.y - prev.y);
        if (prev.distance > 4 && next.distance > 4)
            this.camera.zoomBy(Math.log2(next.distance / prev.distance), next, false);
        this.pinch = next; return true;
    }
    up(time, id = 0, cancelled = false) {
        if (!this.pointers.delete(id)) return false;
        if (cancelled) { this.cancel(); return true; }
        this.camera.endPan(time, !cancelled);
        this.pinch = null;
        if (this.pointers.size === 1) this.camera.beginPan([...this.pointers.values()][0], time);
        else if (this.pointers.size > 1) { this.camera.stop(); this.pinch = this.gesture(); }
        return true;
    }
    cancel() { this.pointers.clear(); this.pinch = null; this.camera.stop(); }
    wheel(delta, point, pan = false, horizontal = 0) {
        if (this.pointers.size) this.cancel();
        if (pan) { this.camera.stop(); this.camera.panBy(-horizontal, -delta); return true; }
        return this.camera.zoomBy(-Math.max(-200, Math.min(200, delta)) / 400, point);
    }
    key(key) {
        const c = this.camera;
        if (key === 'Home' || key.toLowerCase() === 'r') { this.cancel(); c.reset(); }
        else if (key === '+' || key === '=') { if (this.pointers.size) this.cancel(); c.zoomBy(.75); }
        else if (key === '-' || key === '_') { if (this.pointers.size) this.cancel(); c.zoomBy(-.75); }
        else if (key.startsWith('Arrow')) {
            this.cancel(); c.panBy(key === 'ArrowLeft' ? 80 : key === 'ArrowRight' ? -80 : 0,
                key === 'ArrowUp' ? 80 : key === 'ArrowDown' ? -80 : 0);
        } else return false;
        return true;
    }
}
module.exports = {MapInteraction};
