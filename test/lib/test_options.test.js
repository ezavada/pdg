'use strict';
const assert = require('assert');
const {parse, visualPages, pageIndex} = require('./test_options');
const fs = require('fs');
const path = require('path');
const catalog = require('./ui_test_catalog');
assert.deepStrictEqual(parse('unit', ['--node','color','point']).suites, ['color','point']);
assert.throws(() => parse('ui', ['--bogus']), /Unknown option/);
assert.throws(() => parse('ui', ['--web','--ios']), /only one/);
assert.throws(() => parse('unit', ['--page','2']), /applies to/);
assert.throws(() => parse('ui', ['--page']), /requires/);
assert.throws(() => visualPages(parse('ui', ['astra'])), /Unknown ui suite/);
const shapes = visualPages(parse('ui', ['shape']));
assert.strictEqual(shapes.length, 13);
assert.strictEqual(pageIndex(shapes, 'transforms'), 12);
assert.strictEqual(pageIndex(shapes, 'pentagram'), 7);
assert.strictEqual(pageIndex(shapes, '8'), 7);
assert.throws(() => pageIndex(shapes, '0'), /Unknown page/);
assert.throws(() => pageIndex(shapes, '14'), /Unknown page/);
assert.deepStrictEqual(visualPages(parse('ui', ['compositing'])).map(p => p.id),
    ['compositing/stroke-opacity', 'compositing/blend-modes']);
assert.strictEqual(visualPages(parse('demo', [])).length, 12);
assert.strictEqual(visualPages(parse('ui', [])).length, 56);
const allSpecs = fs.readdirSync(path.resolve(__dirname, '../spec')).filter(n => /\.spec\.js$/.test(n)).map(n => n.slice(0, -8)).sort();
const units = require('./unit_spec_catalog');
const sharedSpecs = allSpecs.filter(name => name !== 'fullscreen'); // Connected native monitors only.
assert.deepStrictEqual(units.web.slice().sort(), sharedSpecs, 'Browser suite catalog is stale');
assert.deepStrictEqual(units.ios.slice().sort(), sharedSpecs, 'iOS suite catalog is stale');
catalog.forEach(entry => assert(fs.existsSync(path.resolve(__dirname, entry.workingDir === 'repo' ? '../..' : '..', entry.scriptPath)), entry.id));
const specRunner = require('./spec_runner');
const config = specRunner.parseRunnerArgs(['pdg','color','point'], path.resolve(__dirname,'../spec'), fs);
const jasmine = specRunner.createJasmineOptions({specDir:'.',reportDir:'.'}, config, {exit:function(){}});
assert(jasmine.regExpSpec.test('color.spec.js'));
assert(jasmine.regExpSpec.test('point.spec.js'));
assert(!jasmine.regExpSpec.test('sprite.spec.js'));
console.log('PASS: runner selection, catalog and multi-suite filtering');

assert.strictEqual(visualPages(parse('demo',['control-gallery']))[0].suite,'mvc');

assert.strictEqual(visualPages(parse('ui',['bones']))[0].id,'bones/controls');
assert.strictEqual(visualPages(parse('demo',['bone-controls']))[0].suite,'bone-controls');

// Native events reach the most recently registered handler first. The arm page
// must leave navigation and pause keys for the shared visual session.
{
    const {Rect, Point} = require('../../src/js/coordinates');
    const keys = [], navigation = [], twists = [], windows = [], footers = [];
    const screen = new Rect(1200, -200, 3120, 880), port = {};
    let drawComplete;
    const bone = {moveTo() {}, setTwistChain() { return this; }, setTwistLimits() { return this; },
        twistTo(angle) { twists.push(angle); }};
    const sprite = {enableAnimationPose() {}, pauseAnimation() {}, setLocation() {}, setScale() {},
        getBone() { return bone; }, addAnimationDrawable() {}};
    const layer = {setUseChipmunkPhysics() {}, createSpriteFromSpriterFile() { return sprite; },
        onErasePort() {}, onPostDrawLayer() {}, onDrawPortComplete(callback) { drawComplete = callback; }};
    const pdg = {
        key_LeftArrow:28, key_RightArrow:29, key_Escape:27, linearTween:0,
        tm:{getMilliseconds() { return 0; }, pause() { this.paused = true; },
            unpause() { this.paused = false; }, isPaused() { return !!this.paused; }},
        gfx:{getScreenBounds() { return screen; }, createWindowPort(...args) {
            assert.strictEqual(this, pdg.gfx);
            windows.push(args); return port;
        }, closeGraphicsPort() {}},
        Rect, Point,
        createSpriteLayer() { return layer; }, createTwistArmDrawing() { return {dispose() {}}; },
        on() { return {cancel() {}}; }, onKeyPress(callback) { keys.push(callback); },
        onMouseDown() {}, onMouseMove() {}, cleanupLayer() {}, quit() {}, run() {}
    };
    const session = require('./visual_session').install(pdg,
        {title:'twist-drawing/arm', navigate(action) { navigation.push(action); }});
    require('vm').runInNewContext(fs.readFileSync(path.join(__dirname, '../ui_tests/twist_drawing_test.js'), 'utf8'),
        {pdg, process:{argv:['pdg', '--wait'], cwd() { return path.resolve(__dirname, '..'); }},
            setTimeout(callback) { callback(); }});
    assert.deepStrictEqual(windows[0][0].centerPoint(), screen.centerPoint(), 'Arm window opens centered');
    const requested = new Rect(600, 400);
    assert.strictEqual(pdg.gfx.createWindowPort(requested, 'Default position', 24), port);
    assert.deepStrictEqual(windows[1][0].centerPoint(), screen.centerPoint());
    assert.deepStrictEqual(requested, new Rect(600, 400), 'Centering must not mutate the caller rectangle');
    assert.deepStrictEqual(windows[1].slice(1), ['Default position', 24]);
    const positioned = new Rect(800, 600).center(new Rect(-1920, 0, 0, 1080));
    pdg.gfx.createWindowPort(positioned, 'Secondary monitor');
    assert.strictEqual(windows[2][0], positioned, 'Explicit multi-monitor positions stay intact');
    session.draw = target => footers.push(target);
    assert.strictEqual(drawComplete(), false);
    assert.deepStrictEqual(footers, [port], 'Arm footer draws after the sprite layers complete');
    function press(unicode) {
        return keys.slice().reverse().some(callback => callback({unicode}));
    }
    assert(press(pdg.key_RightArrow));
    assert(press(pdg.key_LeftArrow));
    assert.deepStrictEqual(navigation, ['next', 'previous']);
    assert(press(32));
    assert(session.paused, 'Space still pauses the arm page');
    assert(press(32));
    assert(!session.paused, 'Space resumes the arm page');
    for (let key = 48; key <= 51; ++key) assert(press(key));
    assert.deepStrictEqual(twists, [0, Math.PI / 2, Math.PI, -Math.PI / 2]);
    assert(!press(65), 'Unrecognized keys remain unhandled');
    assert(press(pdg.key_Escape));
    assert.deepStrictEqual(navigation, ['next', 'previous', 'quit']);
}

// Visual Studio's CTest discovery is empty unless the executable's build
// configuration is selected. Exercise discovery without launching a runtime.
{
    const vm = require('vm');
    const os = require('os');
    const fixture = fs.realpathSync(fs.mkdtempSync(path.join(os.tmpdir(), 'pdg-ctest-config-')));
    const executable = path.join(fixture, 'src', 'Debug', 'pdg.exe');
    fs.mkdirSync(path.dirname(executable), {recursive:true});
    fs.writeFileSync(executable, 'fixture');
    fs.writeFileSync(path.join(fixture, 'CMakeCache.txt'),
        'BUILD_TESTING:BOOL=ON\nCMAKE_CONFIGURATION_TYPES:STRING=Debug;Release\n');
    let received;
    let calls = [];
    let failStep;
    const context = {__dirname, exports:{}, module:{}, process:{env:{PDG_EXECUTABLE:executable}, platform:'win32'},
        require(name) {
            if (name === 'child_process') return {spawnSync(command, args) {
                received = args;
                calls.push({command, args:Array.from(args)});
                if (args.includes(failStep)) return {status:17};
                return {status:0, stdout:JSON.stringify({tests:args.includes('-C') ? [{name:'example'}] : []})};
            }};
            return require(name);
        }};
    try {
        vm.runInNewContext(fs.readFileSync(path.join(__dirname, 'test_runner.js'), 'utf8'), context);
        assert.deepStrictEqual(Array.from(context.currentCTest().names), ['example']);
        assert.strictEqual(received[received.indexOf('-C') + 1], 'Debug');
        const cpp = context.currentCTest();
        calls = [];
        assert.strictEqual(context.runCTest(cpp, ['example', 'shared.variant'], false), 0);
        assert.deepStrictEqual(calls.map(call => call.command), ['cmake', 'cmake', 'ctest']);
        assert.deepStrictEqual(calls[0].args, ['-S', path.resolve(__dirname, '../..'), '-B', fixture]);
        assert.deepStrictEqual(calls[1].args, ['--build', fixture, '--config', 'Debug',
            '--target', 'test-example', 'test-shared.variant']);
        assert(calls[2].args.includes('^(example|shared\\.variant)$'));
        calls = [];
        assert.strictEqual(context.runCTest(cpp, ['example'], true), 0);
        assert.deepStrictEqual(calls.map(call => call.command), ['ctest']);
        for (const step of ['-S', '--build']) {
            calls = [];
            failStep = step;
            assert.strictEqual(context.runCTest(cpp, ['example'], false), 17);
            assert(!calls.some(call => call.command === 'ctest'), 'Must not test stale binaries after build failure');
        }
        failStep = undefined;
        context.process.env.PDG_TEST_CONFIG = 'Release';
        assert.deepStrictEqual(Array.from(context.currentCTest().configArgs), ['-C', 'Release']);
        delete context.process.env.PDG_TEST_CONFIG;
        fs.writeFileSync(path.join(fixture, 'CMakeCache.txt'), 'BUILD_TESTING:BOOL=ON\nCMAKE_BUILD_TYPE:STRING=Debug\n');
        assert.deepStrictEqual(Array.from(context.currentCTest().configArgs), []);
        const singleConfig = context.currentCTest();
        calls = [];
        assert.strictEqual(context.runCTest(singleConfig, ['example'], false), 0);
        assert.deepStrictEqual(calls[1].args, ['--build', fixture, '--target', 'test-example']);

        // macOS launchers point into app bundles; CTest discovery must still
        // find the CMake build above Contents/MacOS.
        const bundledExecutable = path.join(fixture, 'src', 'pdg.app', 'Contents', 'MacOS', 'pdg');
        fs.mkdirSync(path.dirname(bundledExecutable), {recursive:true});
        fs.writeFileSync(bundledExecutable, 'fixture');
        context.process.platform = 'darwin';
        context.process.env.PDG_EXECUTABLE = bundledExecutable;
        assert.strictEqual(context.nativeExecutable(), bundledExecutable);
        const bundledBuild = context.currentCTest();
        assert.strictEqual(bundledBuild.dir, fixture, 'Discover CTest above the macOS app bundle');
        assert.deepStrictEqual(Array.from(bundledBuild.configArgs), []);
        if (process.platform !== 'win32') {
            const launcher = path.join(fixture, 'pdg');
            fs.symlinkSync(bundledExecutable, launcher);
            context.process.env.PDG_EXECUTABLE = launcher;
            assert.strictEqual(context.nativeExecutable(), launcher, 'Preserve the test launcher path');
            assert.strictEqual(context.currentCTest().dir, fixture, 'Discover CTest through the bundle launcher');
        }
    } finally { fs.rmSync(fixture, {recursive:true, force:true}); }
}

// Windows make copies the executable out of the build tree. Match its contents,
// including Debug/Release and architecture, rather than silently omitting CTest.
{
    const vm = require('vm');
    const os = require('os');
    const fixture = fs.realpathSync(fs.mkdtempSync(path.join(os.tmpdir(), 'pdg-copied-ctest-')));
    const build = path.join(fixture, 'build', 'win32', 'x86_64', 'pdg');
    const executable = path.join(fixture, 'test', 'pdg-run.exe');
    const cache = 'BUILD_TESTING:BOOL=ON\nCMAKE_CONFIGURATION_TYPES:STRING=Debug;Release\n';
    fs.mkdirSync(path.dirname(executable), {recursive:true});
    for (const config of ['Debug', 'Release']) {
        const dir = path.join(build, 'src', config);
        fs.mkdirSync(dir, {recursive:true});
        fs.writeFileSync(path.join(dir, config === 'Debug' ? 'pdg-debug.exe' : 'pdg.exe'),
            config === 'Debug' ? 'AAAA' : 'BBBB'); // Same size, different content.
    }
    fs.writeFileSync(path.join(build, 'CMakeCache.txt'), cache);
    fs.writeFileSync(executable, 'AAAA');
    const calls = [];
    const context = {__dirname:path.join(fixture, 'test', 'lib'), Buffer, exports:{}, module:{},
        process:{env:{}, platform:'win32'}, require(name) {
            if (name === 'child_process') return {spawnSync(command, args) {
                calls.push({command, args:Array.from(args)});
                return {status:0, stdout:JSON.stringify({tests:[{name:'copied-build'}]})};
            }};
            return require(name);
        }};
    try {
        vm.runInNewContext(fs.readFileSync(path.join(__dirname, 'test_runner.js'), 'utf8'), context);
        let cpp = context.currentCTest();
        assert.strictEqual(cpp.dir, build);
        assert.strictEqual(cpp.config, 'Debug');
        assert.deepStrictEqual(Array.from(cpp.names), ['copied-build']);
        assert(calls.every(call => call.args.includes('--show-only=json-v1')), 'Discovery must not build');
        context.process.env.PDG_TEST_CONFIG = 'Release';
        assert.strictEqual(context.currentCTest().config, 'Release', 'Explicit configuration wins');
        delete context.process.env.PDG_TEST_CONFIG;
        fs.writeFileSync(executable, 'BBBB');
        assert.strictEqual(context.currentCTest().config, 'Release');
        fs.writeFileSync(executable, 'CCCC');
        assert.throws(() => context.currentCTest(), /PDG_TEST_BUILD_DIR/, 'Stale copies must not silently skip C++');
        context.process.env.PDG_TEST_BUILD_DIR = build;
        assert.strictEqual(context.currentCTest().dir, build, 'Explicit build selection bypasses matching');
        delete context.process.env.PDG_TEST_BUILD_DIR;
        fs.writeFileSync(executable, 'AAAA');
        fs.writeFileSync(path.join(build, 'CMakeCache.txt'), cache.replace('BOOL=ON', 'BOOL=OFF'));
        assert.strictEqual(context.currentCTest(), null, 'Respect BUILD_TESTING=OFF');
        fs.writeFileSync(path.join(build, 'CMakeCache.txt'), cache);
        const otherBuild = path.join(fixture, 'build', 'win32', 'arm64', 'pdg');
        fs.mkdirSync(path.join(otherBuild, 'src', 'Debug'), {recursive:true});
        fs.writeFileSync(path.join(otherBuild, 'CMakeCache.txt'), cache);
        fs.writeFileSync(path.join(otherBuild, 'src', 'Debug', 'pdg-debug.exe'), 'AAAA');
        assert.throws(() => context.currentCTest(), /uniquely match/, 'Do not guess between matching builds');
        context.process.env.PDG_TEST_BUILD_DIR = otherBuild;
        context.process.env.PDG_TEST_CONFIG = 'Debug';
        assert.strictEqual(context.currentCTest().dir, otherBuild);
        delete context.process.env.PDG_TEST_BUILD_DIR;
        delete context.process.env.PDG_TEST_CONFIG;
        const foreign = path.join(fixture, 'external', 'pdg.exe');
        fs.mkdirSync(path.dirname(foreign)); fs.writeFileSync(foreign, 'AAAA');
        context.process.env.PDG_EXECUTABLE = foreign;
        assert.strictEqual(context.currentCTest(), null, 'Do not attach local tests to an external runtime');
        delete context.process.env.PDG_EXECUTABLE;
        fs.writeFileSync(path.join(otherBuild, 'CMakeCache.txt'), 'BUILD_TESTING:BOOL=ON\nCMAKE_BUILD_TYPE:STRING=Debug\n');
        fs.renameSync(path.join(otherBuild, 'src', 'Debug', 'pdg-debug.exe'), path.join(otherBuild, 'src', 'pdg-debug.exe'));
        fs.writeFileSync(path.join(build, 'src', 'Debug', 'pdg-debug.exe'), 'DDDD');
        cpp = context.currentCTest();
        assert.strictEqual(cpp.dir, otherBuild);
        assert.deepStrictEqual(Array.from(cpp.configArgs), [], 'Single-configuration builds need no -C');
        context.process.env.PDG_EXECUTABLE = executable;
        context.process.platform = 'linux';
        assert.strictEqual(context.currentCTest(), null, 'Windows fallback must not attach on other platforms');
        console.log('PASS: copied Windows CTest discovery, configurations, overrides and stale/ambiguous builds');
    } finally { fs.rmSync(fixture, {recursive:true, force:true}); }
}
