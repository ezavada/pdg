// Subprocess fixture, exercised by test/unit node_runtime.
const pdg = require('pdg');
const assert = require('assert');
require('v8').setFlagsFromString('--expose-gc');
const collect = require('vm').runInNewContext('gc');
async function collectWrappers() {
    for (let i = 0; i < 6; ++i) {
        await new Promise(resolve => setImmediate(resolve));
        collect();
    }
}
function polygon(size) {
    return new pdg.Polygon([
        new pdg.Point(0, 0), new pdg.Point(size, 0),
        new pdg.Point(size, size), new pdg.Point(0, size)
    ]);
}
(async function() {
    let drawing = pdg.createDrawing();
    const drawingGone = new WeakRef(drawing);
    let element = drawing.addPolygon(polygon(10), new pdg.Attributes());
    const elementGone = new WeakRef(element);
    let controller = element.animator;
    const controllerGone = new WeakRef(controller);
    const scene = new pdg.Scene();
    scene.setManual(true);
    scene.addAnimated(controller);
    controller.morph(polygon(30), 1, pdg.linearTween);
    assert.strictEqual(drawing.getElement(0).animator, controller);

    let snapshot = controller.getPolygon();
    const snapshotGone = new WeakRef(snapshot);
    let original = polygon(20);
    const originalGone = new WeakRef(original);
    original = snapshot = element = controller = null;
    await collectWrappers();
    assert.strictEqual(elementGone.deref(), undefined, 'native Drawing does not pin ElementRef wrappers');
    assert.strictEqual(controllerGone.deref(), undefined, 'native element does not pin its controller wrapper');
    assert.strictEqual(snapshotGone.deref(), undefined, 'native factory Polygon snapshots are collectible');
    assert.strictEqual(originalGone.deref(), undefined, 'constructor Polygon wrappers are collectible');

    controller = drawing.getElement(0).animator;
    scene.advance(.25);
    assert.strictEqual(controller.getPolygon().getPoint(1).x, 15, 'native schedule survives wrapper collection');
    drawing = null;
    await collectWrappers();
    assert.strictEqual(drawingGone.deref(), undefined, 'controller does not retain its Drawing in a cycle');
    assert.throws(() => controller.getPolygon(), /removed/);
    assert.strictEqual(controller.hasScheduledAnimations(), false);
    scene.dispose();
    console.log('Element controller GC: passed');
    pdg.quit();
})().catch(error => { console.error(error.stack || error); process.exit(1); });
pdg.run();
