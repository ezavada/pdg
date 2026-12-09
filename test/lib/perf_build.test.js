'use strict';
// Exercise cache recovery and Windows toolchain selection without compiling PDG.
const assert = require('assert');
const fs = require('fs');
const os = require('os');
const path = require('path');
const vm = require('vm');
const root = path.resolve(__dirname, '../..');
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'pdg-perf-build-'));
const mainCache = path.join(root, 'build/win32/x86_64/pdg/CMakeCache.txt');
const instance = path.join(dir, 'Visual Studio Build Tools');
const cmakeRoot = path.join(dir, 'cmake-4.5');
const configured = {
    CMAKE_GENERATOR:'Visual Studio 17 2022', CMAKE_GENERATOR_INSTANCE:instance,
    CMAKE_GENERATOR_PLATFORM:'x64', CMAKE_GENERATOR_TOOLSET:''
};
const warm = {...configured, CMAKE_ROOT:cmakeRoot, CMAKE_HOME_DIRECTORY:root,
    CMAKE_CACHE_MAJOR_VERSION:'4', CMAKE_CACHE_MINOR_VERSION:'5', CMAKE_CACHE_PATCH_VERSION:'0',
    CMAKE_BUILD_TYPE:'Release', BUILD_TESTING:'ON', CAN_BUILD_INTERFACES:'OFF', CAN_BUILD_JSC_INTERFACES:'OFF'};
const serialize = values => Object.entries(values).map(([key, value]) => key + ':STRING=' + value).join('\n');
const calls = [];
try {
    fs.mkdirSync(cmakeRoot);
    fs.mkdirSync(path.join(dir, 'src/Release'), {recursive:true});
    const executable = path.join(dir, 'src/Release/pdg.exe');
    fs.writeFileSync(executable, 'fixture');
    const context = {__dirname, module:{exports:{}}, console,
        process:{platform:'win32', arch:'x64', env:{PDG_PERF_BUILD_DIR:dir}}, require(name) {
            if (name === 'fs') return {...fs,
                existsSync(file) { return file === mainCache || fs.existsSync(file); },
                readFileSync(file, ...args) { return file === mainCache ? serialize(configured) : fs.readFileSync(file, ...args); }};
            if (name === 'child_process') return {spawnSync(command, args) {
                calls.push({command, args:Array.from(args)});
                if (command === 'cmake') return {status:0, stdout:'cmake version 4.5.0\n'};
                assert.strictEqual(command, executable);
                return {status:0, stdout:'PDG_PERF_BUILD:{"configuration":"Release","hasGraphics":true}\n'};
            }};
            return require(name);
        }};
    vm.runInNewContext(fs.readFileSync(path.join(__dirname, 'perf_build.js'), 'utf8'), context);
    const builds = context.module.exports;
    function run(values) {
        calls.length = 0;
        if (values) fs.writeFileSync(path.join(dir, 'CMakeCache.txt'), serialize(values));
        else fs.rmSync(path.join(dir, 'CMakeCache.txt'), {force:true});
        builds.native({});
        return calls.find(call => call.args.includes('-S'));
    }
    const cold = run(null);
    assert(cold.args.includes('Visual Studio 17 2022'));
    assert(cold.args.includes('-DCMAKE_GENERATOR_INSTANCE=' + instance));
    assert(cold.args.includes('x64'));
    assert(!cold.args.includes('--fresh'));
    assert.strictEqual(run(warm), undefined, 'A current cache should skip configuration');
    assert(run({...warm, CMAKE_CACHE_MINOR_VERSION:'4'}).args.includes('--fresh'));
    assert(run({...warm, CMAKE_ROOT:path.join(dir, 'removed-cmake')}).args.includes('--fresh'));
    const changed = run({...warm, CMAKE_GENERATOR:'Visual Studio 18 2026'});
    assert(changed.args.includes('--fresh'));
    assert(changed.args.includes('Visual Studio 17 2022'));
    assert(!changed.args.includes('Visual Studio 18 2026'));
    calls.length = 0;
    builds.native({'no-build':true});
    assert(!calls.some(call => call.command === 'cmake'), '--no-build must not reconfigure');
    console.log('PASS: performance cold/warm builds, CMake upgrade recovery and configured Windows toolchain reuse');
} finally { fs.rmSync(dir, {recursive:true, force:true}); }
