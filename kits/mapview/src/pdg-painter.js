'use strict';
// Thin renderer adapter: no projection, input or application state lives here.
function createPDGPainter(pdg, port) {
    const cache = new Map(), font = pdg.gfx.createFont('Times New Roman');
    const point = (x, y) => new pdg.Point(x, y);
    let ox = 0, oy = 0;
    function attrs(fill, stroke, width = 1, size, italic, opacity = 1) {
        const key = [fill, stroke, width, size, italic, opacity].join('|');
        if (!cache.has(key)) {
            const a = new pdg.Attributes().fillOpacity(fill ? 1 : 0);
            if (fill) a.fillColor(fill);
            if (stroke) a.lineColor(stroke).lineThickness(width).lineStyle(pdg.lineStyle_Solid).lineOpacity(opacity);
            else a.lineStyle(pdg.lineStyle_None);
            if (size) a.textSize(size).textStyle(italic ? pdg.textStyle_Italic : pdg.textStyle_Plain);
            // Animated zoom produces continuously varying text sizes. Bound native
            // attributes retained by the cache for the lifetime of the view.
            if (cache.size >= 256) {
                const oldest = cache.keys().next().value, retired = cache.get(oldest);
                cache.delete(oldest);
                if (retired.delete) retired.delete();
            }
            cache.set(key, a);
        }
        return cache.get(key);
    }
    const painter = {
        rect(x, y, w, h, fill, stroke, width) {
            port.drawRect(new pdg.Rect(ox + x, oy + y, ox + x + w, oy + y + h), attrs(fill, stroke, width));
        },
        polygon(points, fill, stroke, width) {
            if (points.length < 3) return;
            const polygon = new pdg.Polygon(points.map(p => point(ox + p[0], oy + p[1])));
            port.drawPolygon(polygon, attrs(fill, stroke, width));
        },
        line(points, stroke, width = 1, opacity = 1) {
            const a = attrs(null, stroke, width, undefined, undefined, opacity);
            for (let i = 1; i < points.length; i++) port.drawLine(point(ox + points[i - 1][0], oy + points[i - 1][1]),
                point(ox + points[i][0], oy + points[i][1]), a);
        },
        circle(x, y, radius, fill, stroke, width) {
            port.drawCircle(point(ox + x, oy + y), radius, attrs(fill, stroke, width));
        },
        measureText(value, size, italic = false) {
            port.setFont(font); return port.getTextWidth(value, size, italic ? pdg.textStyle_Italic : pdg.textStyle_Plain);
        },
        text(value, x, y, size, color, align = 'left', italic = false, angle = 0) {
            port.setFont(font);
            const style = italic ? pdg.textStyle_Italic : pdg.textStyle_Plain;
            const tw = align === 'left' ? 0 : port.getTextWidth(value, size, style);
            let a = attrs(color, null, 1, size, italic);
            if (angle) a = new pdg.Attributes().fillColor(color).lineStyle(pdg.lineStyle_None).textSize(size).textStyle(style).rotation(angle, point(ox + x, oy + y));
            try { port.drawText(value, point(ox + x - tw * (align === 'center' ? .5 : 1), oy + y), a); }
            finally { if (angle && a.delete) a.delete(); }
        },
        viewport(x, y, w, h, draw) {
            const previous = port.getClipRect(), oldX = ox, oldY = oy;
            ox += x; oy += y;
            port.setClipRect(new pdg.Rect(Math.max(previous.left, ox), Math.max(previous.top, oy),
                Math.min(previous.right, ox + w), Math.min(previous.bottom, oy + h)));
            try { draw(painter); }
            finally { ox = oldX; oy = oldY; port.setClipRect(previous); }
        },
        dispose() {
            for (const a of cache.values()) if (a.delete) a.delete();
            cache.clear();
            if (font.delete) font.delete();
        }
    };
    return painter;
}
module.exports = {createPDGPainter};
