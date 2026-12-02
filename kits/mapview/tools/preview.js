'use strict';
const {DemoView} = require('./demo-view');
const canvas = document.getElementById('map'), ctx = canvas.getContext('2d');
const demo = new DemoView(worldData, {detail: londonData, drawing: londonDrawing});
const painter = {
    rect(x, y, w, h, fill, stroke, width = 1) {
        if (fill) { ctx.fillStyle = fill; ctx.fillRect(x, y, w, h); }
        if (stroke) { ctx.strokeStyle = stroke; ctx.lineWidth = width; ctx.strokeRect(x, y, w, h); }
    },
    polygon(points, fill, stroke, width = 1) {
        if (!points.length) return;
        ctx.beginPath(); ctx.moveTo(...points[0]);
        for (let i = 1; i < points.length; i++) ctx.lineTo(...points[i]);
        ctx.closePath(); this.paint(fill, stroke, width);
    },
    line(points, stroke, width = 1, opacity = 1) {
        if (!points.length) return;
        ctx.beginPath(); ctx.moveTo(...points[0]);
        for (let i = 1; i < points.length; i++) ctx.lineTo(...points[i]);
        ctx.save(); ctx.globalAlpha = opacity; this.paint(null, stroke, width); ctx.restore();
    },
    circle(x, y, r, fill, stroke, width = 1) {
        ctx.beginPath(); ctx.arc(x, y, r, 0, 2 * Math.PI); this.paint(fill, stroke, width);
    },
    paint(fill, stroke, width) {
        if (fill) { ctx.fillStyle = fill; ctx.fill('evenodd'); }
        if (stroke) { ctx.strokeStyle = stroke; ctx.lineWidth = width; ctx.stroke(); }
    },
    measureText(value, size, italic = false) {
        ctx.font = (italic ? 'italic ' : '') + size + 'px Georgia,serif'; return ctx.measureText(value).width;
    },
    text(value, x, y, size, color, align = 'left', italic = false, angle = 0) {
        ctx.font = (italic ? 'italic ' : '') + size + 'px Georgia,serif';
        ctx.save(); ctx.translate(x, y); ctx.rotate(angle);
        ctx.fillStyle = color; ctx.textAlign = align; ctx.fillText(value, 0, 0); ctx.restore();
    },
    viewport(x, y, w, h, draw) {
        ctx.save(); ctx.translate(x, y); ctx.beginPath(); ctx.rect(0, 0, w, h); ctx.clip();
        try { draw(this); } finally { ctx.restore(); }
    }
};
let dirty = true, last = performance.now();
function resize() {
    const dpr = window.devicePixelRatio || 1;
    canvas.width = Math.round(innerWidth * dpr); canvas.height = Math.round(innerHeight * dpr);
    ctx.setTransform(dpr, 0, 0, dpr, 0, 0); demo.resize(innerWidth, innerHeight); dirty = true;
}
window.addEventListener('resize', resize); resize();
const point = e => ({x: e.clientX, y: e.clientY});
canvas.addEventListener('pointerdown', e => {
    if (e.button !== 0 && e.pointerType === 'mouse') return;
    if (demo.down(point(e), performance.now(), e.pointerId)) {
        canvas.setPointerCapture(e.pointerId); canvas.classList.add('dragging'); e.preventDefault(); dirty = true;
    }
});
canvas.addEventListener('pointermove', e => { demo.move(point(e), performance.now(), e.pointerId); dirty = true; });
canvas.addEventListener('pointerleave', () => { demo.pointer = null; dirty = true; });
for (const name of ['pointerup', 'pointercancel', 'lostpointercapture']) canvas.addEventListener(name, e => {
    demo.up(performance.now(), e.pointerId, name !== 'pointerup');
    if (!demo.input.pointers.size) canvas.classList.remove('dragging'); dirty = true;
});
canvas.addEventListener('dblclick', e => { demo.doubleClick(point(e)); dirty = true; });
canvas.addEventListener('wheel', e => {
    const unit = e.deltaMode === 1 ? 16 : e.deltaMode === 2 ? innerHeight : 1;
    if (demo.wheel(e.deltaY * unit, point(e), e.shiftKey && !e.ctrlKey, e.deltaX * unit)) { e.preventDefault(); dirty = true; }
}, {passive: false});
window.addEventListener('keydown', e => { if (demo.key(e.key)) { e.preventDefault(); dirty = true; } });
window.addEventListener('blur', () => { demo.input.cancel(); canvas.classList.remove('dragging'); });
function frame(now) {
    const moved = demo.camera.tick(now - last); last = now;
    if (dirty || moved) { demo.draw(painter); dirty = false; }
    requestAnimationFrame(frame);
}
window.addEventListener('error', e => {
    const pre = document.createElement('pre'); pre.id = 'failure'; pre.textContent = e.error?.stack || e.message;
    document.body.append(pre);
});
// Diagnostic handle for interaction checks; application consumers use the kit modules.
window.mapview = {demo, painter, render: () => demo.draw(painter)};
const preset = new URLSearchParams(location.search).get('view');
if (preset) demo.action(preset);
requestAnimationFrame(frame);
