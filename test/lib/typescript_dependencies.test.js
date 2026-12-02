'use strict';
const assert = require('assert');
const fs = require('fs');
const os = require('os');
const path = require('path');
const {missingDependencies, ensureDependencies} = require('../../tools/typescript/dependencies');
const manifest = require('../../tools/typescript/package.json');
const temporary = fs.mkdtempSync(path.join(os.tmpdir(), 'pdg-typescript-dependencies-'));
const previousNpm = process.env.npm_execpath;
function installPackage(name, version) {
    const directory = path.join(temporary, 'node_modules', name);
    fs.mkdirSync(directory, {recursive: true});
    fs.writeFileSync(path.join(directory, 'package.json'), JSON.stringify({version}));
    if (name === 'typescript') {
        fs.mkdirSync(path.join(directory, 'bin'), {recursive: true});
        fs.writeFileSync(path.join(directory, 'bin/tsc'), '');
    }
}
try {
    fs.writeFileSync(path.join(temporary, 'package.json'), JSON.stringify(manifest));
    process.env.npm_execpath = path.join(temporary, 'npm-cli.js');
    fs.writeFileSync(process.env.npm_execpath, '');
    assert.deepEqual(missingDependencies(temporary), Object.entries(manifest.devDependencies).map(([name, version]) => name + '@' + version));
    let installations = 0;
    ensureDependencies(temporary, (command, args) => {
        installations++;
        assert.equal(command, process.execPath);
        assert.equal(args[0], process.env.npm_execpath);
        assert.equal(args[1], 'ci');
        assert.equal(args[args.indexOf('--prefix') + 1], temporary);
        assert(args.includes('--include=dev'));
        assert(args.includes('--ignore-scripts'));
        for (const [name, version] of Object.entries(manifest.devDependencies)) installPackage(name, version);
    });
    assert.equal(installations, 1);
    ensureDependencies(temporary, () => assert.fail('Cached dependencies should not be reinstalled'));
    installPackage('typescript', '0.0.0');
    assert.deepEqual(missingDependencies(temporary), ['typescript@' + manifest.devDependencies.typescript]);
    assert.throws(() => ensureDependencies(temporary, () => { throw Error('offline'); }), /installation failed.*npm ci/);
    assert.throws(() => ensureDependencies(temporary, () => {}), /still missing after installation.*typescript@/);
    installPackage('typescript', manifest.devDependencies.typescript);
    fs.unlinkSync(path.join(temporary, 'node_modules/typescript/bin/tsc'));
    assert.deepEqual(missingDependencies(temporary), ['typescript@' + manifest.devDependencies.typescript]);
    console.log('PASS TypeScript dependency provisioning, pinned versions, cache reuse and installation failures');
} finally {
    if (previousNpm === undefined) delete process.env.npm_execpath;
    else process.env.npm_execpath = previousNpm;
    fs.rmSync(temporary, {recursive: true, force: true});
}
