'use strict';
// Verify the real npm artifact and addon without using checkout module paths.
const fs = require('fs');
const path = require('path');
const os = require('os');
const assert = require('assert/strict');
const {execFileSync} = require('child_process');
const root = path.resolve(__dirname,'../..');
const temporary = fs.mkdtempSync(path.join(os.tmpdir(),'pdg-npm-types-'));
try {
    const stage = path.join(temporary,'stage'); fs.mkdirSync(stage);
    const installed = path.join(root,'node_modules/pdg');
    for (const name of ['lib','LICENSE','package.json']) fs.cpSync(path.join(installed,name),path.join(stage,name),{recursive:true});
    fs.mkdirSync(path.join(stage,'build/Release'),{recursive:true});
    fs.copyFileSync(path.join(installed,'build/Release/pdg.node'),path.join(stage,'build/Release/pdg.node'));
    require('./stage').stage('node',stage);
    const npm = process.platform === 'win32' ? 'npm.cmd' : 'npm';
    const packed = JSON.parse(execFileSync(npm,['pack','--json','--ignore-scripts','--cache',path.join(temporary,'cache')],{cwd:stage,encoding:'utf8'}))[0];
    assert(packed.files.some(file=>file.path==='types/index.d.ts'));
    assert(packed.files.some(file=>file.path==='lib/pdg.d.ts'));
    assert(!packed.files.some(file=>file.path.startsWith('mvc-app/') || file.path.startsWith('types/mvc-app/')));
    const consumer = path.join(temporary,'consumer');
    fs.mkdirSync(path.join(consumer,'node_modules/pdg'),{recursive:true});
    execFileSync('tar',['-xzf',path.join(stage,packed.filename),'--strip-components=1','-C',path.join(consumer,'node_modules/pdg')]);
    fs.cpSync(path.join(__dirname,'node_modules/@types/node'),path.join(consumer,'node_modules/@types/node'),{recursive:true});
    fs.cpSync(path.join(__dirname,'node_modules/undici-types'),path.join(consumer,'node_modules/undici-types'),{recursive:true});
    fs.writeFileSync(path.join(consumer,'index.ts'),`import pdg = require('pdg');\nimport deep = require('pdg/lib/pdg');\nconst p: pdg.Point = new deep.Point(10,20);\nnew pdg.Serializer().serialize_mem(new Uint8Array([255]));\n// @ts-expect-error headless graphics is unavailable\npdg.gfx;\n`);
    execFileSync(process.execPath,[require.resolve('typescript/bin/tsc'),'--strict','--noEmit','--target','ES2022','--module','commonjs',path.join(consumer,'index.ts')],{cwd:consumer,stdio:'inherit'});
    const node = process.env.PDG_NODE || path.join(root,'tools/node');
    execFileSync(node,['-e',`const assert=require('assert/strict'),p=require('pdg');assert.equal(p.hasGraphics,false);assert.equal(new p.Point(10,20).x,10);assert.equal(require('pdg/lib/pdg'),p);const writer=new p.Serializer();writer.serialize_mem(new Uint8Array([0,255]));assert(writer.getDataPtr().getData() instanceof Uint8Array);process.exit();`],{cwd:consumer,stdio:'inherit'});
    console.log('Real npm tarball passed isolated automatic root/deep type resolution and Node addon loading.');
} finally {fs.rmSync(temporary,{recursive:true,force:true});}
