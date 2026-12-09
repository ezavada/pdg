#!/usr/bin/env node
'use strict';
// Provision this locked tooling workspace before builds generate any artifacts.
const fs = require('fs');
const path = require('path');
const {execFileSync} = require('child_process');
const root = path.resolve(__dirname, '../..');

function missingDependencies(directory = __dirname) {
    const manifest = JSON.parse(fs.readFileSync(path.join(directory, 'package.json'), 'utf8'));
    const missing = [];
    for (const [name, version] of Object.entries(manifest.devDependencies)) {
        const installed = path.join(directory, 'node_modules', name, 'package.json');
        try {
            const actual = JSON.parse(fs.readFileSync(installed, 'utf8'));
            if (actual.version !== version) missing.push(name + '@' + version);
            else if (name === 'typescript' && !fs.existsSync(path.join(path.dirname(installed), 'bin/tsc')))
                missing.push(name + '@' + version);
        } catch (_) {
            missing.push(name + '@' + version);
        }
    }
    return missing;
}

function ensureDependencies(directory = __dirname, run = execFileSync) {
    const missing = missingDependencies(directory);
    if (!missing.length) return;
    const candidates = [
        process.env.npm_execpath,
        path.join(root, 'tools/npm/bin/npm-cli.js'),
        path.join(root, 'deps/node/deps/npm/bin/npm-cli.js'),
    ];
    const npm = candidates.find(candidate => candidate && /\.[cm]?js$/i.test(candidate) && fs.existsSync(candidate));
    const manual = 'npm ci --prefix tools/typescript --include=dev --ignore-scripts';
    if (!npm) throw Error('Missing TypeScript build dependencies: ' + missing.join(', ') + '. Run: ' + manual);
    console.log('Installing locked TypeScript build dependencies: ' + missing.join(', '));
    try {
        run(process.execPath, [npm, 'ci', '--prefix', directory, '--include=dev', '--ignore-scripts',
            '--no-audit', '--no-fund', '--cache', path.join(root, 'build/typescript/npm-cache')], {stdio: 'inherit'});
    } catch (error) {
        throw Error('TypeScript dependency installation failed. Retry: ' + manual, {cause: error});
    }
    const remaining = missingDependencies(directory);
    if (remaining.length) throw Error('TypeScript dependencies still missing after installation: ' + remaining.join(', ') + '. Run: ' + manual);
}

module.exports = {missingDependencies, ensureDependencies};
if (require.main === module) {
    try { ensureDependencies(); }
    catch (error) { console.error(error.message); process.exitCode = 1; }
}
