#!/usr/bin/env node

'use strict';

const { spawn } = require('child_process');
const fs = require('fs');
const path = require('path');
const os = require('os');

function availableJobCount() {
  if (typeof os.availableParallelism === 'function') {
    return os.availableParallelism();
  }
  const cpus = os.cpus();
  return Array.isArray(cpus) && cpus.length > 0 ? cpus.length : 1;
}

function defaultJobCount() {
  const jobs = availableJobCount();
  return process.platform === 'win32' ? Math.min(jobs, 8) : jobs;
}

function parseJobCount(value) {
  if (!value) {
    return null;
  }
  if (value === 'max') {
    return availableJobCount();
  }
  const parsed = Number.parseInt(value, 10);
  return Number.isFinite(parsed) && parsed > 0 ? parsed : null;
}

function hasInheritedJobserver() {
  const makeFlags = process.env.MAKEFLAGS || '';
  return /(?:^|\s)--jobserver-(?:auth|fds)=/.test(makeFlags);
}

function inheritedJobCount() {
  const makeFlags = process.env.MAKEFLAGS || '';
  const shortForm = makeFlags.match(/(?:^|\s)-j(\d+)(?=\s|$)/);
  if (shortForm) return parseJobCount(shortForm[1]);
  const longForm = makeFlags.match(/(?:^|\s)--jobs(?:=(\d+)|\s+(\d+))(?=\s|$)/);
  return longForm ? parseJobCount(longForm[1] || longForm[2]) : null;
}

function withoutMakeJobserver(env) {
  const childEnv = { ...env };
  const makeFlags = (childEnv.MAKEFLAGS || '')
      .replace(/(?:^|\s)--jobserver-(?:auth|fds)=\S+/g, ' ')
      .replace(/(?:^|\s)-j\d*(?=\s|$)/g, ' ')
      .replace(/(?:^|\s)--jobs(?:=\d+|\s+\d+)?(?=\s|$)/g, ' ')
      .trim();
  if (makeFlags) childEnv.MAKEFLAGS = makeFlags;
  else delete childEnv.MAKEFLAGS;
  return childEnv;
}

// npm 11 bundles an older node-gyp that cannot run under Python 3.15.
// Use this package's declared build dependency instead of npm's injected path.
function resolveNodeGypCommand() {
  return {
    command: process.execPath,
    args: [require.resolve('node-gyp/bin/node-gyp.js')],
    useShell: false,
  };
}

const configuredJobs = parseJobCount(process.env.PDG_NODE_GYP_JOBS) ||
    parseJobCount(process.env.npm_config_jobs);
const makeJobs = inheritedJobCount();
const inheritedJobserver = process.platform !== 'win32' && hasInheritedJobserver();
const jobs = configuredJobs || makeJobs || defaultJobCount();
try { if (process.env.PDG_GYP_WEBTRANSPORT !== '0') require('./prepare-webtransport').prepare(); }
catch(error) { console.error('[pdg] '+error.message); process.exit(1); }
const nodeGyp = resolveNodeGypCommand();
// Official Node binaries can expose their own PGO build settings through
// process.config. Their private node.profdata is not an addon build input.
const args = nodeGyp.args.concat(['rebuild', '--jobs', String(jobs),
    '--enable_pgo_generate=false', '--enable_pgo_use=false']);
// A Node source checkout has no installed-header config.gypi. Explicitly use
// the running Node's configuration, which node-gyp otherwise falls back to
// after printing an ENOENT warning. Installed header distributions keep theirs.
const nodeDir = process.env.npm_config_nodedir;
if (nodeDir && fs.existsSync(path.join(nodeDir, 'src', 'node_version.h')) &&
    !fs.existsSync(path.join(nodeDir, 'include', 'node', 'config.gypi'))) {
  args.push('--force-process-config');
}
for (const feature of ['SOUND', 'CHIPMUNK', 'SPRITER', 'WEBTRANSPORT']) {
  const value = process.env['PDG_GYP_' + feature];
  if (value !== undefined) {
    if (!/^[01]$/.test(value)) throw Error('Invalid PDG_GYP_' + feature);
    args.push('--pdg_' + feature.toLowerCase() + '=' + value);
  }
}
if (process.env.PDG_NODE_BUILD_CONFIG === 'Release') args.push('--release');
else if (process.env.PDG_NODE_BUILD_CONFIG === 'Debug') args.push('--debug');

const parallelism = !configuredJobs && makeJobs ?
    `${jobs} parallel job(s) inherited from GNU make` : `${jobs} parallel job(s)`;
console.log(`[pdg] Building native module with node-gyp using ${parallelism}...`);
console.log(`[pdg] Working directory: ${process.cwd()}`);

const start = Date.now();
const child = spawn(nodeGyp.command, args, {
  stdio: 'inherit',
  env: inheritedJobserver ? withoutMakeJobserver(process.env) : process.env,
  shell: nodeGyp.useShell,
});

const heartbeat = setInterval(() => {
  const elapsedSeconds = Math.floor((Date.now() - start) / 1000);
  console.log(`[pdg] Native build still running after ${elapsedSeconds}s using ${parallelism}...`);
}, 30000);

child.on('error', (error) => {
  clearInterval(heartbeat);
  console.error(`[pdg] Failed to launch node-gyp: ${error.message}`);
  process.exit(1);
});

child.on('exit', (code, signal) => {
  clearInterval(heartbeat);
  if (signal) {
    console.error(`[pdg] node-gyp exited from signal ${signal}.`);
    process.exit(1);
  }
  process.exit(code === null ? 1 : code);
});
