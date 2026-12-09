// Run on a native graphics runtime with a connected monitor.
if (pdg.hasGraphics && typeof window === 'undefined') {
    describe('Native fullscreen transitions', function() {
        if (!pdg.gfx.getNumScreens()) {
            console.log('Native fullscreen transition checks require a connected monitor.');
            it('rejects fullscreen without a monitor and retains the window', function() {
                const port=pdg.gfx.createWindowPort(new pdg.Rect(800,600),'PDG fullscreen regression');
                expect(pdg.gfx.switchToFullScreenMode(false,port)).toBe(false);
                expect(pdg.gfx.inFullScreenMode()).toBe(false);
                expect(pdg.gfx.switchToWindowMode()).toBe(true);
                expect(port.getDrawingArea().width()).toBe(800);
                expect(port.getDrawingArea().height()).toBe(600);
                pdg.gfx.closeGraphicsPort(port);
            });
            xit('restores the main window after entering fullscreen', function() {});
        } else {
            it('restores the main window size through the default-port API', function(done) {
                // A hidden offscreen context created first can cause Windows to
                // auto-minimize the fullscreen window during the transition.
                const offscreen=pdg.gfx.createOffscreenPort(new pdg.Rect(16,16));
                pdg.gfx.closeGraphicsPort(offscreen);
                const port=pdg.gfx.createWindowPort(new pdg.Rect(800,600),'PDG fullscreen regression');
                const before=port.getDrawingArea();
                expect(pdg.gfx.switchToFullScreenMode(false,port)).toBe(true);
                setTimeout(function() {
                    expect(pdg.gfx.inFullScreenMode()).toBe(true);
                    const full=port.getDrawingArea(),mode=pdg.gfx.getCurrentScreenMode();
                    expect(full.width()).toBe(mode.width);
                    expect(full.height()).toBe(mode.height);
                    expect(pdg.gfx.switchToWindowMode()).toBe(true);
                    setTimeout(function() {
                        expect(pdg.gfx.inFullScreenMode()).toBe(false);
                        const after=port.getDrawingArea();
                        expect(after.width()).toBe(before.width());
                        expect(after.height()).toBe(before.height());
                        pdg.gfx.closeGraphicsPort(port);done();
                    },300);
                },300);
            });
        }
    });
}
