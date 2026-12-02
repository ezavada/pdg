'use strict';
const fs = require('fs');
const path = require('path');
const cp = require('child_process');
const crypto = require('crypto');

const inputs = [
    'configure', 'configure.ps1', 'tools/configure-makefile.py',
    'tools/build-node.sh', 'tools/make_ps1',
    '.github/actions/node-build/action.yml', '.github/actions/node-build/cache.js'
];
const flags = ['CC', 'CXX', 'CPP', 'AR', 'AS', 'NM', 'LINK', 'CL', '_CL_', 'CFLAGS', 'CXXFLAGS',
    'CPPFLAGS', 'LDFLAGS', 'GYP_DEFINES', 'GYP_MSVS_VERSION',
    'MACOSX_DEPLOYMENT_TARGET', 'SDKROOT', 'VCToolsInstallDir',
    'WindowsSDKVersion', 'WindowsTargetPlatformVersion', 'RUSTC', 'CARGO',
    'RUSTFLAGS', 'CARGO_ENCODED_RUSTFLAGS', 'RUSTUP_TOOLCHAIN', 'CARGO_BUILD_TARGET', 'config_flags'];
function run(command, args) {
    return cp.execFileSync(command, args, {encoding:'utf8', stdio:['ignore', 'pipe', 'pipe']}).trim();
}
function nasmVersion(env) {
    // Chocolatey's install can precede a PATH refresh in the current job.
    const candidates = ['nasm', ...[env.LOCALAPPDATA && path.join(env.LOCALAPPDATA, 'bin/NASM'),
        env.ProgramFiles && path.join(env.ProgramFiles, 'NASM'),
        env['ProgramFiles(x86)'] && path.join(env['ProgramFiles(x86)'], 'NASM')]
        .filter(Boolean).map(directory => path.join(directory, 'nasm.exe'))];
    for (const candidate of candidates) {
        try { return run(candidate, ['-v']); }
        catch (error) { if (error.code !== 'ENOENT') throw error; }
    }
    return 'not installed';
}
function layout(platform = process.platform, architecture = process.arch) {
    const arch = {x64:'x86_64', arm64:'arm64'}[architecture];
    if (!arch || !['linux', 'darwin', 'win32'].includes(platform))
        throw Error('Unsupported native Node cache platform: ' + platform + '/' + architecture);
    const release = `build/${platform}/${arch}/node/out/Release`;
    const windows = platform === 'win32';
    return {release, executable:release + (windows ? '/node.exe' : '/node'),
        libraries:windows ? ['lib/libnode.lib', 'lib/node_base.lib', 'lib/libffi.lib', 'lib/liblief.lib', 'lib/node_crates.lib'] :
            ['libnode.a', 'libnode_base.a', 'libffi.a', 'liblief.a', 'libnode_crates.a'],
        paths:[release + (windows ? '/node.exe' : '/node'), release + '/.pdg-node-version.h',
            ...(windows ? [release + '/lib', release + '/*.pdb'] : [release + '/*.a']),
            // GNU thin archives refer to objects in these trees. Darwin/MSVC
            // archives contain their objects, so omit their duplicate build trees.
            ...(platform === 'linux' ? [release + '/obj.target', release + '/obj'] : [])]};
}
function toolchain(platform, env) {
    if (platform === 'win32') {
        const programFiles = env['ProgramFiles(x86)'];
        const vswhere = path.join(programFiles, 'Microsoft Visual Studio/Installer/vswhere.exe');
        const installs = JSON.parse(run(vswhere, ['-latest', '-products', '*', '-requires',
            'Microsoft.VisualStudio.Component.VC.Tools.x86.x64', '-format', 'json']));
        if (!installs.length) throw Error('No Visual Studio C++ toolchain found');
        const vs = installs[0];
        const versionFile = path.join(vs.installationPath, 'VC/Auxiliary/Build/Microsoft.VCToolsVersion.default.txt');
        return {visualStudio:vs.installationVersion, msvc:fs.readFileSync(versionFile, 'utf8').trim(),
            sdks:fs.readdirSync(path.join(programFiles, 'Windows Kits/10/Include')).sort(),
            nasm:nasmVersion(env), rustc:run(env.RUSTC || 'rustc', ['--version']),
            cargo:run(env.CARGO || 'cargo', ['--version'])};
    }
    const compiler = {cc:run(env.CC || 'cc', ['--version']), cxx:run(env.CXX || 'c++', ['--version']),
        nasm:nasmVersion(env), rustc:run(env.RUSTC || 'rustc', ['--version']),
            cargo:run(env.CARGO || 'cargo', ['--version'])};
    return platform === 'darwin' ? {...compiler, xcode:run('xcodebuild', ['-version']),
        sdk:run('xcrun', ['--sdk', 'macosx', '--show-sdk-version'])} :
        {...compiler, linker:run('ld', ['--version']), libc:run('ldd', ['--version']).split('\n')[0]};
}
function metadata(root, options = {}) {
    const platform = options.platform || process.platform;
    const architecture = options.architecture || process.arch;
    const env = options.env || process.env;
    const runnerImage = options.runnerImage || env.PDG_NODE_CACHE_RUNNER;
    if (!runnerImage || !/^[a-zA-Z0-9._-]+$/.test(runnerImage)) throw Error('A runner image label is required');
    const hash = crypto.createHash('sha256');
    hash.update(JSON.stringify({platform, architecture, runnerImage, configuration:'Release',
        // Thin archive paths and generated build paths are checkout-relative.
        workspace:path.resolve(root),
        nodeRevision:options.nodeRevision || run('git', ['-C', path.join(root, 'deps/node'), 'rev-parse', 'HEAD']),
        toolchain:options.toolchain || toolchain(platform, env),
        flags:Object.fromEntries(flags.map(name => [name, env[name] || '']))}));
    for (const file of [...inputs, 'deps/node/src/node_version.h']) {
        hash.update(file + '\0');
        hash.update(fs.readFileSync(path.join(root, file)));
    }
    return {key:`pdg-node-v2-${runnerImage}-${platform}-${architecture}-${hash.digest('hex')}`,
        ...layout(platform, architecture)};
}
function verify(root, options = {}) {
    const platform = options.platform || process.platform;
    const build = layout(platform, options.architecture || process.arch);
    const execute = options.run || run;
    const source = fs.readFileSync(path.join(root, 'deps/node/src/node_version.h'));
    const stamp = fs.readFileSync(path.join(root, build.release, '.pdg-node-version.h'));
    if (!source.equals(stamp)) throw Error('Node cache version stamp differs from pinned source');
    const numbers = ['MAJOR', 'MINOR', 'PATCH'].map(part => {
        const match = source.toString().match(new RegExp('^#define NODE_' + part + '_VERSION (\\d+)', 'm'));
        if (!match) throw Error('Missing Node version component: ' + part);
        return match[1];
    });
    for (const file of [build.executable, ...build.libraries.map(name => build.release + '/' + name)]) {
        if (!fs.statSync(path.join(root, file)).size) throw Error('Empty Node cache artifact: ' + file);
    }
    const binary = path.join(root, build.executable);
    if (execute(binary, ['--version']) !== 'v' + numbers.join('.')) throw Error('Cached Node reports the wrong version');
    execute(binary, ['-e', 'if (typeof Temporal !== "object") throw Error("Temporal support is required");']);
    if (platform !== 'win32') {
        const directory = path.join(root, build.release);
        for (const name of fs.readdirSync(directory).filter(name => name.endsWith('.a'))) {
            const archive = path.join(directory, name);
            const fd = fs.openSync(archive, 'r'), magic = Buffer.alloc(8);
            try { fs.readSync(fd, magic, 0, 8, 0); } finally { fs.closeSync(fd); }
            if (magic.toString() !== '!<thin>\n') continue;
            if (platform !== 'linux') throw Error('Thin archive object trees are only cached on Linux');
            for (const member of execute('ar', ['t', archive]).split('\n').filter(Boolean)) {
                const object = path.resolve(directory, member);
                if (!fs.statSync(object).isFile()) throw Error('Missing thin archive member: ' + object);
                const relative = path.relative(fs.realpathSync(directory), fs.realpathSync(object));
                if (!['obj.target', 'obj'].includes(relative.split(path.sep)[0]))
                    throw Error('Thin archive member is outside cached object trees: ' + object);
            }
        }
    }
    return build;
}
module.exports = {metadata, layout, verify};
if (require.main === module) {
    try {
        const root = process.cwd();
        if (process.argv[2] === 'metadata') {
            const result = metadata(root);
            const output = `key=${result.key}\npaths<<PDG_NODE_CACHE_PATHS\n${result.paths.join('\n')}\nPDG_NODE_CACHE_PATHS\n`;
            fs.appendFileSync(process.env.GITHUB_OUTPUT, output);
            console.log('Node cache key: ' + result.key);
        } else if (process.argv[2] === 'verify') {
            const result = verify(root);
            console.log('Verified pinned Node runtime, static libraries and thin archive members: ' + result.release);
        } else throw Error('Usage: cache.js metadata|verify');
    } catch (error) { console.error(error.message); process.exitCode = 1; }
}
