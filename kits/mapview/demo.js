'use strict';
global._pdgNoAutoExit = true;
const pdg = require('pdg'), fs = require('fs'), path = require('path');
const {DemoView, PRESETS} = require('./src/demo-view');
const {createPDGPainter} = require('./src/pdg-painter');
const world = require('./assets/world.json');
const london = require('./assets/london-1862.json');
const drawing = require('./assets/london-1862-drawing.json');
const demo = new DemoView(world, {detail: london, drawing}), args = process.argv.slice(2), smoke = args.includes('--smoke');
const capture = args.find(a => a.startsWith('--capture='))?.slice(10);
const clock = () => Number(process.hrtime.bigint()) / 1e6;
const bounds = new pdg.Rect(1280, 900); bounds.center(pdg.gfx.getScreenBounds());
const port = pdg.gfx.createWindowPort(bounds, 'PDG Mapview · World atlas');
if (!port) throw Error('A graphics-enabled PDG runtime is required');
pdg.gfx.setTargetFPS(60);
const painter = createPDGPainter(pdg, port);
let offscreen = null, mapPainter = null, image = null, imageRevision = -1, mapW = 0, mapH = 0;
let imageCrosshair = false;
let imageRenderRevision = -1;
let lastTime = clock(), frames = 0, finished = false, lastClick = null;
function releaseMap() {
    if (image?.delete) image.delete(); image = null;
    if (mapPainter) mapPainter.dispose(); mapPainter = null;
    if (offscreen) pdg.gfx.closeGraphicsPort(offscreen); offscreen = null;
}
function draw() {
    const area = port.getDrawingArea();
    if (demo.width !== area.width() || demo.height !== area.height()) {
        demo.resize(area.width(), area.height()); releaseMap(); imageRevision = -1;
    }
    const now = clock(); demo.camera.tick(now - lastTime); lastTime = now;
    demo.draw(painter, (p, f) => {
        if (!offscreen || f.width !== mapW || f.height !== mapH) {
            releaseMap(); mapW = f.width; mapH = f.height;
            offscreen = pdg.gfx.createOffscreenPort(new pdg.Rect(mapW, mapH));
            mapPainter = createPDGPainter(pdg, offscreen); imageRevision = -1;
        }
        if (!image || imageRevision !== demo.camera.revision || imageCrosshair !== demo.crosshair || imageRenderRevision !== demo.renderRevision) {
            demo.atlas.draw(mapPainter, demo.camera, demo.mapOptions());
            if (image?.delete) image.delete();
            image = new pdg.Image(offscreen); imageRevision = demo.camera.revision; imageCrosshair = demo.crosshair;
            imageRenderRevision = demo.renderRevision;
        }
        port.drawImage(image, new pdg.Point(f.x, f.y), new pdg.Attributes().lineStyle(pdg.lineStyle_None));
    });
    frames++;
}
const belongs = event => !event.port || event.port === port;
const pos = e => ({x: e.mousePos.x, y: e.mousePos.y});
const id = e => e.deviceKind === 1 ? e.contactId : 0;
pdg.onMouseDown(e => {
    if (!belongs(e) || (e.deviceKind !== 1 && e.buttonNumber !== 0)) return false;
    const p = pos(e), now = clock();
    if (e.deviceKind !== 1 && lastClick && now - lastClick.time < 320 && Math.hypot(p.x - lastClick.x, p.y - lastClick.y) < 5 && demo.inside(p)) {
        demo.input.cancel(); demo.doubleClick(p); lastClick = null; return true;
    }
    lastClick = {...p, time: now}; return demo.down(p, now, id(e));
});
pdg.onMouseMove(e => {
    if (!belongs(e)) return false;
    if (e.mousePos.x < 0 || e.mousePos.y < 0) { demo.input.cancel(); lastClick = null; return false; }
    return demo.move(pos(e), clock(), id(e));
});
pdg.onMouseUp(e => belongs(e) && demo.up(clock(), id(e), e.cancelled));
pdg.on(pdg.eventType_ScrollWheel, e => {
    const mouse = pdg.gfx.getMouse();
    // PDG reports wheel notches/gesture deltas, whereas the kit uses CSS-style pixels.
    return demo.wheel(e.vertDelta * 44, mouse, e.shift, e.horizDelta * 30);
});
pdg.onKeyPress(e => {
    if (e.unicode === pdg.key_Escape) { close(); return true; }
    const special = new Map([[pdg.key_Home, 'Home'], [pdg.key_LeftArrow, 'ArrowLeft'],
        [pdg.key_RightArrow, 'ArrowRight'], [pdg.key_UpArrow, 'ArrowUp'], [pdg.key_DownArrow, 'ArrowDown']]);
    return demo.key(special.get(e.unicode) || String.fromCodePoint(e.unicode));
});
pdg.on(pdg.eventType_PortDraw, e => {
    if (e.port !== port || finished) return false;
    try { draw(); } catch (error) { console.error(error.stack); process.exitCode = 1; close(); }
    return false;
});
function close() {
    if (finished) return;
    finished = true; releaseMap(); painter.dispose(); pdg.gfx.closeGraphicsPort(port); pdg.quit();
}
if (smoke) setTimeout(() => {
    try {
        const assert = require('assert');
        assert(frames > 0, 'Window receives real PDG draw events');
        if (capture) fs.mkdirSync(capture, {recursive: true});
        const views = [...PRESETS, {id: 'north-grid', center: {lon: 17, lat: 78}, zoom: 12},
            {id: 'north-pole-grid', center: {lon: 0, lat: 90}, zoom: 15},
            {id: 'south-pole-grid', center: {lon: 0, lat: -90}, zoom: 15}];
        for (const preset of views) {
            demo.input.cancel(); demo.camera.setView(preset.center, preset.zoom);
            const target = pdg.gfx.createOffscreenPort(new pdg.Rect(demo.width, demo.height));
            const pp = createPDGPainter(pdg, target); demo.draw(pp);
            const snapshot = new pdg.Image(target), colors = new Set();
            for (let y = demo.frame.y + 10; y < demo.frame.y + demo.frame.height - 10; y += 9)
                for (let x = 40; x < demo.width - 40; x += 9) {
                    const p = snapshot.getPixel(x, y);
                    colors.add([p.red, p.green, p.blue].map(n => Math.round(n * 31)).join(','));
                }
            assert(colors.size > 10, preset.id + ' draws coastline, graticule, labels and sea');
            if (preset.id === 'london') {
                assert(demo.detailLayer.lastDrawnPaths > 50, 'London draws map primitives');
                assert(demo.detailLayer.lastDrawnBlocks > 20, 'London draws semantic city blocks');
                assert(demo.detailLayer.lastDrawnLabels > 0, 'London uses native text');
                console.log('PASS native London:', demo.detailLayer.lastDrawnBlocks, 'blocks,', demo.detailLayer.lastDrawnRoads, 'roads,', demo.detailLayer.lastDrawnLabels, 'text labels');
            }
            if (preset.id.endsWith('pole-grid')) assert(demo.atlas.grid.metric.caption.includes('UPS'));
            if (capture) {
                const pixels = Buffer.alloc(demo.width * demo.height * 3); let at = 0;
                for (let y = 0; y < demo.height; y++) for (let x = 0; x < demo.width; x++) {
                    const p = snapshot.getPixel(x, y);
                    pixels[at++] = Math.round(p.red * 255); pixels[at++] = Math.round(p.green * 255); pixels[at++] = Math.round(p.blue * 255);
                }
                fs.writeFileSync(path.join(capture, preset.id + '.ppm'), Buffer.concat([
                    Buffer.from('P6\n' + demo.width + ' ' + demo.height + '\n255\n'), pixels]));
            }
            if (snapshot.delete) snapshot.delete(); pp.dispose(); pdg.gfx.closeGraphicsPort(target);
            console.log('PASS PDG atlas:', preset.id, 'blend', demo.camera.blend.toFixed(3), 'sampled colors', colors.size);
        }
        demo.action('europe');
        const point = {x: demo.frame.x + demo.frame.width * .55, y: demo.frame.y + demo.frame.height * .45};
        const anchor = demo.camera.unproject(demo.local(point));
        demo.wheel(-160, point); for (let i = 0; i < 90; i++) demo.camera.tick(16);
        const projected = demo.camera.project(anchor), local = demo.local(point);
        assert(Math.hypot(projected.x - local.x, projected.y - local.y) < .1, 'Native demo retains cursor anchor during morph');
        demo.down(point, 1000); demo.move({x: point.x + 50, y: point.y + 20}, 1030); demo.up(1040);
        assert(demo.camera.moving, 'Native input route starts inertia');
        demo.input.cancel(); demo.input.key('Home'); assert.strictEqual(demo.camera.zoom, 0);
        demo.action('europe'); demo.camera.zoomBy(.8);
        const startFrames = frames, startRevision = imageRevision;
        setTimeout(() => {
            try {
                assert(frames > startFrames + 1, 'Live window continues drawing during animated zoom');
                assert(imageRevision !== startRevision && imageRevision === demo.camera.revision,
                    'Live offscreen map cache follows the moving camera');
                console.log('PASS native mapview: 7 presets and northern/polar kilometre grids, London vectors, labels, pixel readback, navigation and live image cache');
            } catch (error) { console.error(error.stack); process.exitCode = 1; }
            finally { close(); }
        }, 450);
    } catch (error) { console.error(error.stack); process.exitCode = 1; close(); }
}, 350);
pdg.run();
