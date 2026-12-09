'use strict';
const assert = require('assert');
const fs = require('fs');
const os = require('os');
const path = require('path');
const cp = require('child_process');
const {metadata, layout, verify} = require('../../.github/actions/node-build/cache');
const root = fs.mkdtempSync(path.join(os.tmpdir(), 'pdg node cache '));
const repository = path.resolve(__dirname, '../..');
function write(name, value = 'archive') {
    const file = path.join(root, name);
    fs.mkdirSync(path.dirname(file), {recursive:true});
    fs.writeFileSync(file, value);
}
const header = '#define NODE_MAJOR_VERSION 26\n#define NODE_MINOR_VERSION 13\n#define NODE_PATCH_VERSION 1\n';
try {
    for (const name of ['configure', 'configure.ps1', 'tools/configure-makefile.py',
        'tools/build-node.sh', 'tools/make_ps1', '.github/actions/node-build/action.yml',
        '.github/actions/node-build/cache.js']) write(name, fs.readFileSync(path.join(repository, name)));
    write('deps/node/src/node_version.h', header);
    const options = {platform:'linux', architecture:'x64', runnerImage:'ubuntu-24.04',
        nodeRevision:'a'.repeat(40), toolchain:{compiler:'gcc-14'}, env:{}};
    const base = metadata(root, options);
    assert.strictEqual(base.key, metadata(root, options).key);
    write('src/unrelated-engine.cpp', 'An engine-only change should reuse Node');
    assert.strictEqual(base.key, metadata(root, options).key);
    // A source pin, ABI/toolchain or build option change must never reuse binaries.
    for (const patch of [{nodeRevision:'b'.repeat(40)}, {toolchain:{compiler:'gcc-15'}},
        {architecture:'arm64'}, {runnerImage:'ubuntu-26.04'}, {env:{CXXFLAGS:'-O0'}}, {env:{CL:'/MD'}}, {env:{RUSTFLAGS:'-C target-cpu=native'}},
        {env:{RUSTUP_TOOLCHAIN:'1.86.0'}},
        {env:{MACOSX_DEPLOYMENT_TARGET:'14.0'}}, {platform:'darwin'}, {platform:'win32'}])
        assert.notStrictEqual(base.key, metadata(root, {...options, ...patch}).key);
    write('tools/build-node.sh', 'Changed Node configuration');
    assert.notStrictEqual(base.key, metadata(root, options).key);
    write('tools/build-node.sh', fs.readFileSync(path.join(repository, 'tools/build-node.sh')));
    write('deps/node/src/node_version.h', header.replace(/\n/g, '\r\n'));
    assert.notStrictEqual(base.key, metadata(root, options).key, 'Version stamps are byte-sensitive');
    write('deps/node/src/node_version.h', header);
    assert.throws(() => layout('linux', 'ia32'), /Unsupported/);

    const linux = layout('linux', 'x64');
    const mac = layout('darwin', 'arm64');
    const windows = layout('win32', 'x64');
    assert(linux.paths.includes(linux.release + '/obj.target'), 'Preserve thin archive object trees');
    assert(!mac.paths.some(name => name.includes('obj.')), 'Avoid caching duplicate Darwin objects');
    assert(windows.paths.includes(windows.release + '/lib'));

    // Verify restored artifacts, not just the existence of a cache key.
    let brokenRuntime = false;
    let arMember = 'obj.target/base.o';
    const commands = [];
    function execute(command, args) {
        commands.push([command, args]);
        if (command === 'ar') return arMember;
        if (args[0] === '--version') return 'v26.13.1';
        if (brokenRuntime) throw Error('Cannot initialize V8');
        assert.strictEqual(args[0], '-e');
        assert(args[1].includes('Temporal'), 'Validate the required Temporal-enabled runtime');
        return '';
    }
    for (const build of [linux, mac, windows]) {
        write(build.executable, 'runtime');
        write(build.release + '/.pdg-node-version.h', header);
        for (const lib of build.libraries) write(build.release + '/' + lib, '!<arch>\n');
    }
    const linuxOptions = {platform:'linux', architecture:'x64', run:execute};
    verify(root, linuxOptions);
    verify(root, {...linuxOptions, platform:'darwin', architecture:'arm64'});
    verify(root, {...linuxOptions, platform:'win32'});
    brokenRuntime = true;
    assert.throws(() => verify(root, linuxOptions), /initialize V8/);
    brokenRuntime = false;
    write(linux.release + '/libnode_base.a', '');
    assert.throws(() => verify(root, linuxOptions), /Empty Node cache artifact/);
    write(linux.release + '/libnode_base.a', '!<thin>\n');
    assert.throws(() => verify(root, linuxOptions), /ENOENT/, 'A runnable Node alone does not validate thin archives');
    write(linux.release + '/obj.target/base.o', 'object');
    verify(root, linuxOptions);
    assert(commands.some(([command]) => command === 'ar'));
    arMember = 'uncached/base.o';
    write(linux.release + '/' + arMember, 'object');
    assert.throws(() => verify(root, linuxOptions), /outside cached object trees/);
    arMember = 'obj.target/base.o';
    write(linux.release + '/.pdg-node-version.h', header.replace('13', '12'));
    assert.throws(() => verify(root, linuxOptions), /version stamp/);
    const powershell = process.platform === 'win32' ? 'powershell' : 'pwsh';
    const budget = cp.spawnSync(powershell, ['-NoProfile', '-File',
        path.join(__dirname, 'node_cache_windows.test.ps1'), repository, process.execPath], {encoding:'utf8'});
    if (budget.error && budget.error.code === 'ENOENT' && process.platform !== 'win32')
        console.log('SKIP: Windows cold-build budget check requires PowerShell');
    else assert.strictEqual(budget.status, 0, budget.stdout + budget.stderr + (budget.error || ''));
    console.log('PASS: native Node cache isolation, engine-change reuse, artifact validation and thin archive completeness');
} finally { fs.rmSync(root, {recursive:true, force:true}); }
