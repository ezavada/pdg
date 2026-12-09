'use strict';

// Align the two commissures without discarding authored vertices. Insertion is
// done once, at loading time. Each half keeps all its original contour points.
function alignFamily(contours) {
    const halves = contours.map(points => {
        if (points.every(p => p[0] === points[0][0] && p[1] === points[0][1])) return null;
        points = points.slice();
        // The profile TH silhouette contains a projecting tongue. Its farthest
        // point is not the lip corner: use the front intersection with the
        // fixed upper-jaw line, inserting that exact point when necessary.
        let crossing = null;
        points.forEach((p, i) => {
            const q = points[(i + 1) % points.length];
            if (p[1] === q[1] || p[1] * q[1] > 0) return;
            const t = -p[1] / (q[1] - p[1]), x = p[0] + (q[0] - p[0]) * t;
            if (!crossing || x > crossing.x) crossing = {i, t, x};
        });
        let rightAnchor;
        if (crossing) {
            if (crossing.t === 0) rightAnchor = points[crossing.i];
            else if (crossing.t === 1) rightAnchor = points[(crossing.i + 1) % points.length];
            else { rightAnchor = [crossing.x, 0]; points.splice(crossing.i + 1, 0, rightAnchor); }
        }
        let left = 0;
        points.forEach((p, i) => { if (p[0] < points[left][0] || (p[0] === points[left][0] && p[1] < points[left][1])) left = i; });
        const rotated = points.slice(left).concat(points.slice(0, left));
        let right = rightAnchor ? rotated.indexOf(rightAnchor) : 0;
        if (!rightAnchor) rotated.forEach((p, i) => { if (p[0] > rotated[right][0]) right = i; });
        return [rotated.slice(0, right + 1), rotated.slice(right).concat([rotated[0]])];
    });
    const counts = [0, 1].map(half => Math.max(1, ...halves.filter(Boolean).map(paths => paths[half].length - 1)));
    function expand(path, count) {
        const lengths = path.slice(1).map((p, i) => Math.hypot(p[0] - path[i][0], p[1] - path[i][1]));
        const divisions = lengths.map(() => 1);
        for (let n = lengths.length; n < count; ++n) {
            let longest = 0;
            lengths.forEach((length, i) => { if (length / divisions[i] > lengths[longest] / divisions[longest]) longest = i; });
            ++divisions[longest];
        }
        return lengths.flatMap((_, i) => Array.from({length: divisions[i]}, (__, j) => j === 0 ? path[i].slice() : [
            path[i][0] + (path[i + 1][0] - path[i][0]) * j / divisions[i],
            path[i][1] + (path[i + 1][1] - path[i][1]) * j / divisions[i]]));
    }
    return contours.map((points, i) => halves[i]
        ? expand(halves[i][0], counts[0]).concat(expand(halves[i][1], counts[1]))
        : Array.from({length: counts[0] + counts[1]}, () => points[0].slice()));
}

// PDG polygons use even-odd fill. Doubled bridges join closed contours without
// filling their holes, so masks stay vector geometry and need no raster passes.
function withHoles(outer, holes) {
    const result = outer.concat([outer[0]]);
    for (const hole of holes) result.push(...hole, hole[0], outer[0]);
    return result;
}

function createRig(pdg, scene, mouth, angle) {
    const prepared = mouth.prepareGeometry(angle), {frame, lowerRegistration: reference} = prepared;
    const drawing = pdg.createDrawing(), controllers = new Map(), elements = new Map();
    const detailed = ['upperLip', 'lowerLip', 'tongue', 'mouthCavity'].some(owner => mouth.options[owner].asset === 'realistic');
    const components = Object.fromEntries(require('./mouth-options').COMPONENTS.map(id => [id, {elements: new Map(), controllers: new Map()}]));
    const polygon = values => new pdg.Polygon(values.map(([x, y]) => new pdg.Point(x, y)));
    const attributes = shape => {
        const attrs = new pdg.Attributes().fillColor(shape.color).fillOpacity(shape.opacity).lineStyle(pdg.lineStyle_None);
        if (shape.outlineWidth) attrs.lineStyle(pdg.lineStyle_Solid).lineColor(shape.outlineColor)
            .lineThickness(shape.outlineWidth).lineOpacity(shape.opacity);
        return attrs;
    };
    const animate = controller => { if (scene) scene.addAnimated(controller); return controller; };
    drawing.addRect(new pdg.Rect(340, 254), new pdg.Attributes().fillColor('black').lineStyle(pdg.lineStyle_None));
    function addShape(id) {
        const shape = prepared.poses.P01.shapes[id];
        const element = drawing.addPolygon(polygon(shape.points), attributes(shape));
        const controller = animate(element.animator);
        controllers.set(id, controller); elements.set(id, element);
        components[shape.owner].elements.set(shape.feature, element);
        components[shape.owner].controllers.set(shape.feature, controller);
    }
    function addSurface(prefix) { for (const role of ['base', 'shadow', 'highlight']) addShape(prefix + '.' + role); }
    function addTeeth(target, teeth, owner, transform) {
        const refs = [];
        for (const tooth of teeth) {
            if (!tooth.points.length) continue;
            const base = {color: tooth.colors.base, opacity: tooth.visible ? 1 : 0,
                outlineWidth: tooth.outlineWidth, outlineColor: tooth.outlineColor};
            const attrs = attributes(base);
            const config = mouth.options[owner];
            if (config.asset === 'realistic') attrs.texture(require('./realistic/component-paint').toothTexture(pdg, angle,
                owner === 'upperTeeth' ? 'upper' : 'lower', tooth.sourcePoints, config));
            const element = target.addPolygon(polygon(tooth.points.map(transform)), attrs);
            components[owner].elements.set(tooth.id + '.base', element); refs.push(element);
            if (tooth.shadow.length >= 3 && config.asset !== 'realistic') {
                const shadow = target.addPolygon(polygon(tooth.shadow.map(transform)), attributes({color: tooth.colors.shadow,
                    opacity: tooth.visible ? tooth.shadowStrength : 0}));
                components[owner].elements.set(tooth.id + '.shadow', shadow); refs.push(shadow);
            }
            if (tooth.highlight.length >= 3 && config.asset !== 'realistic') {
                const highlight = target.addPolygon(polygon(tooth.highlight.map(transform)), attributes({color: tooth.colors.highlight,
                    opacity: tooth.visible ? tooth.highlightStrength : 0}));
                components[owner].elements.set(tooth.id + '.highlight', highlight); refs.push(highlight);
            }
        }
        return refs;
    }
    addSurface('mouthCavity');
    addSurface('tongue');
    const lowerDrawing = pdg.createDrawing();
    addTeeth(lowerDrawing, prepared.lowerTeeth, 'lowerTeeth', ([x, y]) =>
        [(x - reference.anchor[0]) * frame.scale, (y - reference.anchor[1]) * frame.scale]);
    // An empty/hidden arch still has a stable local frame for its jaw transform.
    if (lowerDrawing.empty()) lowerDrawing.addRect(new pdg.Rect(1, 1), new pdg.Attributes().fillOpacity(0).lineStyle(pdg.lineStyle_None));
    const jaw = animate(drawing.addDrawing(lowerDrawing.getBounds(), lowerDrawing, new pdg.Attributes()).animator);
    addSurface('tongue.front');
    const upperDrawing = pdg.createDrawing();
    const upper = addTeeth(upperDrawing, prepared.upperTeeth, 'upperTeeth', ([x, y]) => [frame.x + x * frame.scale, frame.y + y * frame.scale]);
    if (!upperDrawing.empty()) drawing.addDrawing(upperDrawing.getBounds(), upperDrawing, new pdg.Attributes());
    addShape('mouthCavity.occlusion');
    addSurface('upperLip'); addSurface('lowerLip');
    addSurface('tongue.tip');
    addShape('mouthCavity.exterior');
    const targets = Object.fromEntries(Object.entries(prepared.poses).map(([id, pose]) => [id, {
        ...pose, shapes: Object.fromEntries(Object.entries(pose.shapes).map(([key, shape]) => [key, {...shape, polygon: polygon(shape.points)}]))
    }]));
    const detailPaint = detailed ? require('./realistic/component-paint').createPaint(pdg, scene, mouth, angle,
        {controllers}) : null;
    let pose = 'P01', disposed = false, surfaces = null;
    function requireLive() { if (disposed) throw Error('Mouth rig has been disposed'); }
    function closeSurfaces() {
        if (!surfaces) return;
        pdg.gfx.closeGraphicsPort(surfaces.color);
        pdg.gfx.closeGraphicsPort(surfaces.mask);
        surfaces = null;
    }
    function setPose(id, seconds = 0, resting = false) {
        requireLive();
        if (!Number.isFinite(seconds) || seconds < 0) throw Error('Transition duration must be finite and nonnegative');
        const key = resting && id === 'P01' ? 'rest' : id;
        const target = targets[key];
        if (!target) throw Error('Unknown mouth pose ' + id);
        const easing = pdg.easeInOutQuad;
        for (const [name, controller] of controllers) {
            const shape = target.shapes[name];
            if (seconds === 0) controller.setPolygon(shape.polygon);
            else controller.morph(shape.polygon, seconds, easing);
            controller.changeFillOpacity(shape.opacity, seconds, easing);
            if (shape.outlineWidth) controller.changeLineOpacity(shape.opacity, seconds, easing);
        }
        jaw.moveTo(frame.x + target.jaw.anchor[0] * frame.scale, frame.y + target.jaw.anchor[1] * frame.scale, seconds, easing)
            .rotateTo(target.jaw.angle - reference.angle, seconds, easing);
        jaw.changeFillOpacity(target.jaw.visible ? 1 : 0, seconds, easing)
            .changeLineOpacity(target.jaw.visible ? 1 : 0, seconds, easing);
        if (detailPaint) detailPaint.setPose(key, seconds);
        pose = key;
    }
    function renderOpaque(port, bounds) {
        // Point replay with an explicit transform keeps fitting independent of
        // geometry bounds, including oversized teeth or invisible tongue parts.
        const fit = Math.min(bounds.width / 340, bounds.height / 254);
        const x = bounds.x + (bounds.width - 340 * fit) / 2, y = bounds.y + (bounds.height - 254 * fit) / 2;
        const transformed = (alpha = 1) => new pdg.Attributes().translation(new pdg.Offset(x, y)).scale(fit, fit)
            .fillOpacity(alpha).lineOpacity(alpha);
        const attrs = transformed();
        const clip = port.getClipRect();
        try {
            port.setClipRect(clip.intersection(new pdg.Rect(bounds.x, bounds.y, bounds.x + bounds.width, bounds.y + bounds.height)));
            if (!detailPaint) port.drawDrawing(drawing, new pdg.Point(0, 0), attrs);
            else {
                port.drawRect(new pdg.Rect(340, 254), transformed().fillColor('black').lineStyle(pdg.lineStyle_None));
                const replay = id => {
                    const shape = targets[pose].shapes[id], controller = controllers.get(id);
                    port.drawPolygon(controller.getPolygon(), attributes({...shape, opacity: controller.getFillOpacity()})
                        .translation(new pdg.Offset(x, y)).scale(fit, fit));
                };
                const surface = prefix => {
                    for (const role of ['base', 'shadow', 'highlight']) replay(prefix + '.' + role);
                    detailPaint.surface(port, prefix, transformed);
                };
                surface('mouthCavity'); surface('tongue');
                // Replay the rigid arches over the detailed oral paint, then
                // restore the aperture mask before painting either lip.
                port.drawDrawing(lowerDrawing, new pdg.Point(0, 0), transformed().transform(jaw.getTransform())
                    .fillOpacity(jaw.getFillOpacity()).lineOpacity(jaw.getFillOpacity()));
                surface('tongue.front');
                port.drawDrawing(upperDrawing, new pdg.Point(0, 0), attrs);
                replay('mouthCavity.occlusion');
                surface('upperLip'); surface('lowerLip'); surface('tongue.tip');
                replay('mouthCavity.exterior');
            }
        } finally { port.setClipRect(clip); }
    }
    function renderImage(width = 340, height = 254) {
        requireLive();
        if (!Number.isSafeInteger(width) || !Number.isSafeInteger(height) || width <= 0 || height <= 0)
            throw Error('Mouth image dimensions must be positive integers');
        if (!surfaces || surfaces.width !== width || surfaces.height !== height) {
            closeSurfaces();
            const color = pdg.gfx.createOffscreenPort(new pdg.Rect(width, height));
            if (!color) throw Error('Could not create the mouth color surface');
            let mask;
            try {
                mask = pdg.gfx.createOffscreenPort(new pdg.Rect(width, height));
                if (!mask) throw Error('Could not create the mouth mask surface');
                surfaces = {color, mask, width, height, image: new pdg.Image(color, false).setEdgeClamping(false),
                    maskImage: new pdg.Image(mask, false).setEdgeClamping(false)};
            } catch (error) {
                if (mask) pdg.gfx.closeGraphicsPort(mask);
                pdg.gfx.closeGraphicsPort(color); throw error;
            }
        }
        const {color, mask, image, maskImage} = surfaces;
        color.clear('black');
        renderOpaque(color, {x: 0, y: 0, width, height});
        mask.clear();
        // withHoles() stores the closed four-corner viewport, followed by one
        // closed silhouette and its return bridge. Its live points already
        // include interrupted morphs and the projecting TH tongue.
        const exterior = controllers.get('mouthCavity.exterior').getPolygon(), outline = [];
        for (let i = 5; i < exterior.getPointCount() - 2; ++i) outline.push(exterior.getPoint(i));
        mask.drawPolygon(new pdg.Polygon(outline), new pdg.Attributes().fillColor('white')
            .lineStyle(pdg.lineStyle_None).scale(width / 340, height / 254));
        // Multiply RGBA by the silhouette: dark artwork inside remains opaque,
        // while the old inspection matte outside becomes transparent.
        color.drawRect(new pdg.Rect(width, height), new pdg.Attributes().texture(maskImage).blendMode(pdg.blendMode_Multiply));
        return image;
    }
    function snapshot(width = 340, height = 254) {
        renderImage(width, height);
        return new pdg.Image(surfaces.color, true).setEdgeClamping(false);
    }
    function draw(port, bounds, guides = false, opacity = 1) {
        requireLive();
        if (!Number.isFinite(opacity) || opacity < 0 || opacity > 1) throw Error('Mouth opacity must be between zero and one');
        const fit = Math.min(bounds.width / 340, bounds.height / 254);
        if (!(fit > 0) || opacity === 0) return;
        const x = bounds.x + (bounds.width - 340 * fit) / 2, y = bounds.y + (bounds.height - 254 * fit) / 2;
        const image = renderImage(Math.max(1, Math.ceil(340 * fit)), Math.max(1, Math.ceil(254 * fit)));
        const clip = port.getClipRect();
        try {
            port.setClipRect(clip.intersection(new pdg.Rect(bounds.x, bounds.y, bounds.x + bounds.width, bounds.y + bounds.height)));
            port.drawImage(image, new pdg.Rect(x, y, x + 340 * fit, y + 254 * fit), new pdg.Attributes().fillOpacity(opacity));
        } finally { port.setClipRect(clip); }
        drawGuides(port, bounds, guides);
    }
    function drawGuides(port, bounds, guides = false) {
        requireLive();
        if (!guides) return;
        const fit = Math.min(bounds.width / 340, bounds.height / 254);
        const x = bounds.x + (bounds.width - 340 * fit) / 2, y = bounds.y + (bounds.height - 254 * fit) / 2;
        const clip = port.getClipRect();
        try {
            port.setClipRect(clip.intersection(new pdg.Rect(bounds.x, bounds.y, bounds.x + bounds.width, bounds.y + bounds.height)));
            if (guides === true || guides && guides.jaw) {
                const at = mouth.headFrame(angle, bounds), style = new pdg.Attributes().lineColor('#347a71').lineThickness(1.2);
                for (let gx = -205; gx <= 165; gx += 12) port.drawLine(new pdg.Point(at.x + gx * at.scale, at.y),
                    new pdg.Point(at.x + (gx + 6) * at.scale, at.y), style);
            }
            if (guides && (guides.components || guides.landmarks)) {
                const colors = {upperLip: '#ff7a85', lowerLip: '#edb34d', tongue: '#f49bdc', mouthCavity: '#65c9ef',
                    upperTeeth: '#f6efab', lowerTeeth: '#a2e9b0'};
                for (const [owner, component] of Object.entries(components)) {
                    if (guides.components && owner.endsWith('Teeth')) {
                        const lower = owner === 'lowerTeeth', matrix = lower ? jaw.getTransform() : null;
                        for (const tooth of lower ? prepared.lowerTeeth : prepared.upperTeeth) {
                            if (!tooth.visible) continue;
                            const points = component.elements.get(tooth.id + '.base').getControlPoints().map(p => {
                                const px = lower ? matrix[0] * p.x + matrix[3] * p.y + matrix[6] : p.x;
                                const py = lower ? matrix[1] * p.x + matrix[4] * p.y + matrix[7] : p.y;
                                return new pdg.Point(x + px * fit, y + py * fit);
                            });
                            port.drawPolygon(new pdg.Polygon(points), new pdg.Attributes().fillOpacity(0).lineColor(colors[owner]).lineThickness(.8));
                        }
                    }
                    const controller = component.controllers.get('base');
                    if (!controller) continue;
                    const poly = controller.getPolygon(), points = [];
                    for (let i = 0; i < poly.getPointCount(); ++i) {
                        const p = poly.getPoint(i); points.push(new pdg.Point(x + p.x * fit, y + p.y * fit));
                    }
                    if (guides.components) port.drawPolygon(new pdg.Polygon(points), new pdg.Attributes()
                        .fillColor(colors[owner]).fillOpacity(.2).lineColor(colors[owner]).lineThickness(.8));
                    if (guides.landmarks) for (const i of [0, 16, 32, 33, 49, 65]) {
                        const p = points[i];
                        if (p) port.drawRect(new pdg.Rect(p.x - 2, p.y - 2, p.x + 2, p.y + 2),
                            new pdg.Attributes().fillColor(colors[owner]).lineStyle(pdg.lineStyle_None));
                    }
                }
            }
        } finally { port.setClipRect(clip); }
    }
    function dispose() {
        if (disposed) return;
        disposed = true;
        if (scene && !scene.isDisposed()) for (const controller of [...controllers.values(), jaw]) scene.removeAnimated(controller);
        if (detailPaint) detailPaint.dispose();
        for (const item of [drawing, lowerDrawing, upperDrawing])
            while (!item.empty()) item.getElement(0).remove();
        controllers.clear(); elements.clear(); upper.length = 0;
        for (const component of Object.values(components)) { component.elements.clear(); component.controllers.clear(); }
        closeSurfaces();
    }
    setPose('P01');
    return {drawing, controllers, elements, components, jaw, upper, targets, setPose, draw, drawGuides, snapshot, dispose, get disposed() { return disposed; }, get pose() { return pose; }};
}

module.exports = {createRig, alignFamily, withHoles};
