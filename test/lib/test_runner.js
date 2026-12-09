#!/usr/bin/env node
'use strict';
const fs = require('fs');
const path = require('path');
const cp = require('child_process');
const http = require('http');
const optionsAPI = require('./test_options');
const specRunner = require('./spec_runner');
const root = path.resolve(__dirname, '../..');
const testDir = path.join(root, 'test');

function run(command, args, opts) {
    const result = cp.spawnSync(command, args, Object.assign({cwd: root, stdio: 'inherit'}, opts));
    if (result.error) throw result.error;
    return result.status === null ? 1 : result.status;
}
function nativeExecutable() {
    const names = process.platform === 'win32' ? ['test/pdg-run.exe', 'pdg.exe', 'test/pdg.exe'] : ['pdg', 'test/pdg'];
    const executable = process.env.PDG_EXECUTABLE ? path.resolve(process.env.PDG_EXECUTABLE)
        : names.map(n => path.join(root, n)).find(p => fs.existsSync(p));
    if (!executable) throw Error('No current PDG build. Run configure and make pdg, or choose --node, --web, or --ios.');
    return executable;
}
function executableDigest(filename) {
    const hash = require('crypto').createHash('sha256');
    const buffer = Buffer.alloc(1024 * 1024);
    const fd = fs.openSync(filename, 'r');
    try {
        let count;
        while ((count = fs.readSync(fd, buffer, 0, buffer.length, null))) hash.update(buffer.subarray(0, count));
        return hash.digest('hex');
    } finally { fs.closeSync(fd); }
}
function copiedWindowsBuild(executable) {
    if (process.platform !== 'win32' || !['test/pdg-run.exe', 'pdg.exe', 'pdg-debug.exe', 'test/pdg.exe']
        .some(name => path.resolve(root, name).toLowerCase() === executable.toLowerCase())) return null;
    const buildRoot = path.join(root, 'build', 'win32');
    if (!fs.existsSync(buildRoot)) return null;
    // Include the older unscoped build layout, as well as current architecture directories.
    const dirs = [path.join(buildRoot, 'pdg'), ...fs.readdirSync(buildRoot, {withFileTypes:true})
        .filter(entry => entry.isDirectory()).map(entry => path.join(buildRoot, entry.name, 'pdg'))]
        .filter(dir => fs.existsSync(path.join(dir, 'CMakeCache.txt')));
    const size = fs.statSync(executable).size;
    let digest;
    const matches = [];
    for (const dir of dirs) {
        const cache = fs.readFileSync(path.join(dir, 'CMakeCache.txt'), 'utf8');
        const configs = (cache.match(/^CMAKE_CONFIGURATION_TYPES:STRING=(.+)$/m) || [null, ''])[1].trim();
        const buildType = (cache.match(/^CMAKE_BUILD_TYPE:STRING=(.+)$/m) || [null, ''])[1].trim();
        for (const config of configs ? configs.split(';') : ['']) {
            const filename = path.join(dir, 'src', config, (config || buildType) === 'Debug' ? 'pdg-debug.exe' : 'pdg.exe');
            if (!fs.existsSync(filename) || fs.statSync(filename).size !== size) continue;
            if (!digest) digest = executableDigest(executable);
            if (executableDigest(filename) === digest) matches.push({dir, config});
        }
    }
    if (matches.length === 1) return matches[0];
    if (dirs.length) throw Error('Cannot uniquely match the copied PDG executable to a Windows build. ' +
        'Run make.ps1 -Target pdg for the desired build, or set PDG_TEST_BUILD_DIR and PDG_TEST_CONFIG.');
    return null;
}
function currentCTest() {
    let dir = process.env.PDG_TEST_BUILD_DIR && path.resolve(process.env.PDG_TEST_BUILD_DIR);
    let copiedConfig;
    if (!dir) {
        try { dir = path.dirname(fs.realpathSync(nativeExecutable())); } catch (_) { return null; }
        while (!fs.existsSync(path.join(dir, 'CMakeCache.txt'))) {
            const parent = path.dirname(dir);
            if (parent === dir) {
                const copied = copiedWindowsBuild(fs.realpathSync(nativeExecutable()));
                if (!copied) return null;
                dir = copied.dir;
                copiedConfig = copied.config;
                break;
            }
            dir = parent;
        }
    }
    const cache = fs.readFileSync(path.join(dir, 'CMakeCache.txt'), 'utf8');
    if (!/^BUILD_TESTING:BOOL=ON$/m.test(cache)) return null;
    const ctest = (cache.match(/^CMAKE_CTEST_COMMAND:INTERNAL=(.+)$/m) || [null, 'ctest'])[1].trim();
    const cmake = (cache.match(/^CMAKE_COMMAND:INTERNAL=(.+)$/m) || [null, 'cmake'])[1].trim();
    const sourceDir = (cache.match(/^CMAKE_HOME_DIRECTORY:INTERNAL=(.+)$/m) || [null, root])[1].trim();
    const configurations = (cache.match(/^CMAKE_CONFIGURATION_TYPES:STRING=(.+)$/m) || [null, ''])[1].trim().split(';').filter(Boolean);
    let config = process.env.PDG_TEST_CONFIG || process.env.CTEST_CONFIGURATION_TYPE;
    if (!config && configurations.length) {
        const parts = fs.realpathSync(nativeExecutable()).split(path.sep);
        config = copiedConfig || configurations.find(name => parts.includes(name)) || 'Release';
    }
    const configArgs = config ? ['-C', config] : [];
    const result = cp.spawnSync(ctest, ['--test-dir', dir, ...configArgs, '--show-only=json-v1'], {encoding: 'utf8'});
    if (result.error || result.status) throw Error('Could not list C++ tests: ' + (result.error || result.stderr));
    return {dir, ctest, cmake, sourceDir, config, configArgs, names: JSON.parse(result.stdout).tests.map(t => t.name)};
}
function runCTest(cpp, names, noBuild) {
    if (!noBuild) {
        console.log('Building selected C++ tests...');
        // Refresh existing build trees so newly registered test targets are
        // available. Keep the generator, toolchain and options from the cache.
        let status = run(cpp.cmake, ['-S', cpp.sourceDir, '-B', cpp.dir]);
        if (status) return status;
        status = run(cpp.cmake, ['--build', cpp.dir,
            ...(cpp.config ? ['--config', cpp.config] : []),
            '--target', ...names.map(name => 'test-' + name)]);
        if (status) return status;
    }
    return run(cpp.ctest, ['--test-dir', cpp.dir, ...cpp.configArgs, '--output-on-failure', '-R',
        '^(' + names.map(n => n.replace(/[.*+?^${}()|[\]\\]/g, '\\$&')).join('|') + ')$']);
}
function unitSuites(target) {
    if (target === 'web' || target === 'ios') return require('./unit_spec_catalog')[target];
    return fs.readdirSync(path.join(testDir, 'spec')).filter(n => /\.spec\.js$/.test(n)).map(n => n.slice(0, -8)).sort();
}
function envFor(options) {
    process.env.PDG_ROOT = root;
    process.env.PDG_TEST_MODE = options.kind;
    process.env.PDG_TEST_PLATFORM = options.target === 'native' ? process.platform : options.target;
    return specRunner.ensureTestEnvironment(process, fs);
}
function buildWeb(options, configuration = 'test') {
    if (!options['no-build']) {
        const code = run('bash', ['test/lib/build_web.sh', configuration]);
        if (code) throw Error('Web build failed (' + code + ').');
    }
    ['js', 'wasm'].forEach(ext => {
        if (!fs.existsSync(path.join(root, 'build/wasm/wasm32', configuration === 'release' ? 'release' : '', 'libpdg.' + ext))) throw Error('Missing web build; retry without --no-build.');
    });
}
function browserPath() {
    if (process.env.PDG_BROWSER) return process.env.PDG_BROWSER;
    const candidates = process.platform === 'darwin' ? ['/Applications/Google Chrome.app/Contents/MacOS/Google Chrome'] :
        process.platform === 'win32' ? [process.env.PROGRAMFILES, process.env['PROGRAMFILES(X86)'], process.env.LOCALAPPDATA]
            .filter(Boolean).map(p => path.join(p, 'Google/Chrome/Application/chrome.exe')) : [];
    const found = candidates.find(p => fs.existsSync(p));
    if (found) return found;
    for (const name of ['google-chrome', 'chromium', 'chromium-browser']) {
        const result = cp.spawnSync('which', [name], {encoding: 'utf8'});
        if (result.status === 0) return result.stdout.trim();
    }
    throw Error('Chrome/Chromium not found. Set PDG_BROWSER to its executable.');
}
function serve() {
    const types = {'.js':'text/javascript', '.html':'text/html', '.css':'text/css', '.wasm':'application/wasm', '.json':'application/json', '.png':'image/png'};
    const realRoot = fs.realpathSync(root) + path.sep;
    const server = http.createServer((req, res) => {
        try {
            const file = fs.realpathSync(path.join(root, decodeURIComponent(new URL(req.url, 'http://localhost').pathname)));
            if (!file.startsWith(realRoot) || !fs.statSync(file).isFile()) throw Error('Not a file');
            res.setHeader('Content-Type', types[path.extname(file)] || 'application/octet-stream');
            res.setHeader('Cache-Control', 'no-store');
            fs.createReadStream(file).pipe(res);
        } catch (_) { res.writeHead(404); res.end('Not found'); }
    });
    return new Promise((resolve, reject) => {
        server.on('error', reject);
        server.listen(Number(process.env.PDG_TEST_PORT || 0), '127.0.0.1', () => resolve(server));
    });
}
function spawnAsync(command, args, opts) {
    return new Promise((resolve, reject) => {
        const child = cp.spawn(command, args, Object.assign({cwd: root, stdio: 'inherit'}, opts));
        child.on('error', reject);
        child.on('exit', (code) => resolve(code === null ? 1 : code));
    });
}
async function networkHost(options, env, origin, suites) {
    if (options.kind !== 'unit' || !suites.some(name=>name==='net_websocket' || name==='net_webtransport')) return null;
    const endpointFile = path.join(env.tempDir, 'websocket-endpoint.json');
    fs.rmSync(endpointFile, {force:true});
    const fixture = path.join(testDir, 'spec/fixtures/websocket');
    const child = cp.spawn(nativeExecutable(), [path.join(fixture, 'echo_host.js')], {
        cwd:root, stdio:['ignore','pipe','pipe'],
        env:Object.assign({}, process.env, {PDG_TEST_NETWORK_ORIGIN:origin, PDG_TEST_NETWORK_ENDPOINT_FILE:endpointFile})
    });
    const log = fs.createWriteStream(path.join(env.logDir, 'websocket-host.log'));
    child.stdout.pipe(log, {end:false}); child.stderr.pipe(log, {end:false});
    let failure;
    child.on('error', error=>{failure=error;});
    child.on('exit', code=>{failure=Error('Standalone WebSocket host exited: '+code);log.end();});
    const deadline=Date.now()+15000;
    try {
        while (!fs.existsSync(endpointFile)) {
            if (failure) throw failure;
            if (Date.now()>deadline) throw Error('Standalone WebSocket host startup timed out; see websocket-host.log');
            await new Promise(resolve=>setTimeout(resolve,50));
        }
        const endpoint=JSON.parse(fs.readFileSync(endpointFile,'utf8'));
        const crypto=require('crypto');
        const certificate=new crypto.X509Certificate(fs.readFileSync(path.join(fixture,'localhost.crt')));
        const spki=crypto.createHash('sha256').update(certificate.publicKey.export({format:'der',type:'spki'})).digest('base64');
        fs.writeFileSync(path.join(env.reportDir,'websocket-transport.json'),JSON.stringify(endpoint,null,2)+'\n');
        return {endpoint:endpoint.webSocketUrl,webTransport:endpoint,spki,close:()=>{child.kill('SIGTERM');}};
    } catch (error) {child.kill('SIGTERM');throw error;}
}
async function web(options, env, suites, pages) {
    buildWeb(options);
    const server = await serve();
    const base = 'http://127.0.0.1:' + server.address().port + '/test/';
    var host, networkBrowser;
    try {
        host = await networkHost(options, env, new URL(base).origin, suites);
        if (options.automated) {
            const urls = options.kind === 'unit' ? [base + 'unit.html?specs=' + encodeURIComponent(suites.join(',')) + (process.env.PDG_MVC_MODULE ? '&mvc=typescript' : '') + (host ? '&webSocketEndpoint='+encodeURIComponent(host.endpoint)+'&webTransportEndpoint='+encodeURIComponent(JSON.stringify(host.webTransport)) : '')]
                : suites.map(id => base + 'ui.html?test=' + encodeURIComponent(id) + '&automated=1');
            let failed = 0;
            for (let i = 0; i < urls.length; ++i) {
                const report = path.join(env.reportDir, (options.kind === 'unit' ? 'unit' : suites[i]) + '.html');
                const entry = options.kind === 'unit' ? null : pages.find(page => page.suite === suites[i]).entry;
                const timeout = Math.max(120000, entry && entry.smokeTimeoutMs ? entry.smokeTimeoutMs + 30000 : 0);
                const code = await spawnAsync(process.execPath, [path.join(testDir, 'emscripten/run_ui_browser.js'),
                    browserPath(), urls[i], report, options.kind === 'unit' ? 'pdg-result-json' : 'pdg-ui-result-json', String(timeout), ...(entry && entry.browserAudio ? ['--audio-no-gesture'] : []), ...(host ? ['--certificate-spki='+host.spki] : [])]);
                console.log((code ? 'FAIL ' : 'PASS ') + (options.kind === 'unit' ? 'browser unit suites' : suites[i]) + '\nReport: ' + report);
                failed = failed || code;
            }
            return failed;
        }
        const query = options.kind === 'unit' ? new URLSearchParams({specs: suites.join(',')}) :
            new URLSearchParams({kind: options.kind, suites: suites.join(','), page: String(optionsAPI.pageIndex(pages, options.page) + 1), interactive: '1'});
        if (host) {query.set('webSocketEndpoint',host.endpoint);query.set('webTransportEndpoint',JSON.stringify(host.webTransport));}
        const url = base + (options.kind === 'unit' ? 'unit.html?' : 'ui.html?') + query;
        console.log('Open ' + url + '\n' + (options.kind === 'unit' ? 'Results stay open for inspection. ' :
            'Left/Right: page. Space/background click: pause. ') + 'Ctrl+C stops the server.');
        if (host) {
            networkBrowser = cp.spawn(browserPath(), ['--user-data-dir='+path.join(env.tempDir,'websocket-browser'),
                '--no-first-run', '--no-default-browser-check', '--ignore-certificate-errors-spki-list='+host.spki, url], {stdio:'ignore'});
            networkBrowser.on('error', error=>console.error(error.message));
        } else if (process.platform === 'darwin') run('open', [url]);
        else if (process.platform === 'win32') run('powershell.exe', ['-NoProfile', '-Command', 'Start-Process -FilePath $env:PDG_TEST_URL'],
            {env: Object.assign({}, process.env, {PDG_TEST_URL: url})});
        else run('xdg-open', [url]);
        await new Promise(resolve => { process.once('SIGINT', resolve); process.once('SIGTERM', resolve); });
        return 0;
    } finally { if (networkBrowser) networkBrowser.kill(); if (host) host.close(); server.close(); }
}

async function main(args) {
    const options = optionsAPI.parse(args[0], args.slice(1));
    if (options.help) {
        console.log('Usage: test/' + options.kind + ' [--web | --ios | --node] [--list] [suite ...]' +
            (options.kind === 'unit' ? '' : ' [--page number|name]') + '\n' +
            'Default: current native build. --web/--ios build incrementally when needed.\n' +
            '--no-build skips C++ test and web/iOS builds. --verbose prints spec progress.\n' +
            (options.kind === 'unit' ? 'Includes JavaScript specs and configured CTest suites (cpp:name) in the current native build.\n' +
                '--web opens browser results; --automated runs headlessly, saves a report, and exits with the test status.\n' :
                'Left/Right: previous/next page; Space/background click: pause/resume; Escape: quit.\n--automated runs the selected suites as smoke checks instead of interactive pages.\n') +
            '--ios supports --iphone/--ipad or PDG_IOS_DEVICE_ID (requires macOS/Xcode).');
        return 0;
    }
    const cpp = options.kind === 'unit' && options.target === 'native' ? currentCTest() : null;
    const available = options.kind === 'unit' ? unitSuites(options.target).concat(cpp ? cpp.names.map(n => 'cpp:' + n) : []) : [];
    const pages = options.kind === 'unit' ? [] : optionsAPI.visualPages(options);
    if (options.list) {
        if (options.kind === 'unit') available.forEach(name => console.log(name));
        else pages.forEach((p, i) => console.log((i + 1) + '\t' + p.id + '\t' + p.entry.name));
        return 0;
    }
    let suites;
    if (options.kind === 'unit') {
        options.suites.forEach(name => { if (!available.includes(name)) throw Error('Unknown unit suite: ' + name + '. Use --list.'); });
        suites = options.suites.length ? [...new Set(options.suites)] : available;
    } else {
        optionsAPI.pageIndex(pages, options.page); // Validate before building or launching.
        suites = [...new Set(pages.map(p => p.suite))];
    }
    const env = envFor(options);
    if (options.target === 'web') return web(options, env, suites, pages);
    if (options.target === 'ios') {
        if (process.platform !== 'darwin') throw Error('--ios requires macOS with Xcode and an iOS Simulator.');
        if (options.kind !== 'unit' && !options.automated) return require('./ios_visual_runner').run(options, pages, env);
        const iosArgs = options.kind === 'unit' ? ['--unit'].concat(suites) : ['--ui'];
        if (options.kind === 'unit' && options.verbose) iosArgs.push('--verbose');
        if (options.iphone) iosArgs.unshift('--iphone');
        if (options.ipad) iosArgs.unshift('--ipad');
        if (options['no-build']) iosArgs.unshift('--no-build');
        if (options.kind === 'unit') return run(path.join(testDir, 'ios'), iosArgs);
        let failed = 0;
        suites.forEach(id => { failed = run(path.join(testDir, 'ios'), iosArgs.concat(id)) || failed; });
        return failed;
    }
    if (options.kind !== 'unit') {
        let executable = options.target === 'node' ? process.execPath : nativeExecutable();
        if (options.target === 'node') {
            const probe = cp.spawnSync(executable, ['-e', 'const p=require("pdg");process.exit(p.hasGraphics?0:3)'], {cwd: root, encoding:'utf8'});
            if (probe.status !== 0) throw Error('The current Node plugin has no graphics. Use the native GUI build or --web/--ios for visual tests.');
        }
        if (options.automated) return run(process.execPath, [path.join(__dirname, 'ui_runner.js')].concat(suites),
            {env: Object.assign({}, process.env, {PDG_EXECUTABLE: executable})});
        let index = optionsAPI.pageIndex(pages, options.page);
        while (true) {
            const page = pages[index];
            const code = run(executable, [path.join(__dirname, 'visual_entry.js'), page.suite, String(page.localPage),
                (index + 1) + '/' + pages.length + '  ' + page.id, '--wait'], {cwd: page.entry.workingDir === 'repo' ? root : testDir});
            if (code !== 90 && code !== 91) return code;
            index = (index + (code === 90 ? 1 : -1) + pages.length) % pages.length;
        }
    }
    let failed = 0;
    const cppNames = suites.filter(n => n.startsWith('cpp:')).map(n => n.slice(4));
    if (cppNames.length) failed = runCTest(cpp, cppNames, options['no-build']);
    const jsNames = suites.filter(n => !n.startsWith('cpp:'));
    if (jsNames.length) {
        const echo = cp.spawn(process.execPath, [path.join(root, 'tools/echo_tcp.js')], {cwd: root, stdio: 'ignore'});
        echo.on('error', error => console.error('Echo server:', error.message));
        try {
            // Async spawn lets the echo server run while the runtime executes tests.
            failed = (await spawnAsync(options.target === 'node' ? process.execPath : nativeExecutable(),
                [path.join(testDir, 'js', options.target === 'node' ? 'unit_node_test.js' : 'unit_test.js')]
                    .concat(jsNames, options.verbose ? ['--verbose'] : []), {cwd: testDir})) || failed;
        } finally { echo.kill(); }
    }
    return failed;
}
exports.main = main;
exports.nativeExecutable = nativeExecutable;
exports.envFor = envFor;
exports.buildWeb = buildWeb;
exports.serve = serve;
exports.browserPath = browserPath;
if (require.main === module) main(process.argv.slice(2)).then(code => { process.exitCode = code; }, error => {
    console.error('Error: ' + error.message); process.exitCode = 2;
});
