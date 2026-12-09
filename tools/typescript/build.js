#!/usr/bin/env node
'use strict';
const fs = require('fs');
const path = require('path');
const {execFileSync} = require('child_process');
const root = path.resolve(__dirname, '../..');
const output = path.join(root, 'build/typescript');
const packageDir = path.join(output, 'package');
require('./dependencies').ensureDependencies();
require('./generate').run();
require('./profiles').run();
fs.rmSync(path.join(output, 'mvc-app'), {recursive:true, force:true});
execFileSync(process.execPath, [require.resolve('typescript/bin/tsc'), '-p', path.join(root, 'src/typescript/mvc-app')], {stdio:'inherit'});
// This directory is owned entirely by this build. Recreate it to remove stale modules.
fs.rmSync(packageDir, {recursive:true, force:true});
fs.mkdirSync(path.join(packageDir, 'mvc-app'), {recursive:true});
for (const name of ['index.d.ts', 'coverage.json']) fs.copyFileSync(path.join(root, 'types', name), path.join(packageDir, name));
for (const name of fs.readdirSync(path.join(output, 'mvc-app'))) {
    if (!/\.(js|d\.ts)$/.test(name)) continue;
    const source = fs.readFileSync(path.join(output, 'mvc-app', name), 'utf8');
    // Relocate the one engine declaration dependency into the distribution.
    // Runtime code contains no import of this type-only dependency.
    const relocated = name.endsWith('.d.ts')
        ? source.replace(/(['"])\.\.\/\.\.\/\.\.\/types\1/g, '"../index"')
        : source.replace(/^\/\/# sourceMappingURL=.*$/gm, '');
    fs.writeFileSync(path.join(packageDir, 'mvc-app', name), relocated);
}
const coverage = JSON.parse(fs.readFileSync(path.join(root,'types/coverage.json'),'utf8'));
const ts = require('typescript');
const examples = path.join(output,'examples');
fs.rmSync(examples,{recursive:true,force:true}); fs.mkdirSync(examples,{recursive:true});
for (const name of fs.readdirSync(path.join(root,'docs/typescript/examples')).filter(name=>name.endsWith('.ts'))) {
    const source = fs.readFileSync(path.join(root,'docs/typescript/examples',name),'utf8')
        .replace(/(['"])\.\.\/\.\.\/\.\.\/src\/typescript\/mvc-app\//g,'$1../mvc-app/');
    fs.writeFileSync(path.join(examples,name),source.replace(/(['"])\.\.\/\.\.\/\.\.\/types\1/g,'"../index"'));
    fs.writeFileSync(path.join(examples,name.replace(/\.ts$/,'.js')),ts.transpileModule(source,{compilerOptions:{target:ts.ScriptTarget.ES2022,module:ts.ModuleKind.CommonJS,useDefineForClassFields:false}}).outputText);
}
fs.cpSync(examples,path.join(packageDir,'examples'),{recursive:true});
fs.copyFileSync(path.join(root,'docs/typescript/examples/browser-screen.html'),path.join(packageDir,'examples/browser-screen.html'));
fs.writeFileSync(path.join(packageDir,'mvc-app/browser.js'),require('./browser-bundle').bundle(packageDir));
const tooling = require('./package.json');
const dependencies = Object.fromEntries(coverage.typePackages.map(name => {
    const dependency = '@types/' + name;
    if (!tooling.devDependencies[dependency]) throw Error('Unpinned type dependency: ' + dependency);
    return [dependency,tooling.devDependencies[dependency]];
}));
fs.writeFileSync(path.join(packageDir, 'package.json'), JSON.stringify({
    name:'pdg-typescript', version:fs.readFileSync(path.join(root,'VERSION'),'utf8').trim(),
    private:true, description:'PDG engine declarations and separate TypeScript MVC implementation',
    types:'index.d.ts', license:'MIT', dependencies
}, null, 2) + '\n');
for (const [source, target] of [['LICENSE','LICENSE'],['docs/typescript/README.md','README.md']]) {
    fs.copyFileSync(path.join(root,source), path.join(packageDir,target));
}
console.log('Built TypeScript distribution: ' + packageDir);
for (const runtime of ['native','node','browser','ios']) {
    const destination = path.join(output, runtime);
    fs.rmSync(destination,{recursive:true,force:true});
    fs.mkdirSync(destination,{recursive:true});
    for (const name of ['index.d.ts','host.d.ts','coverage.json'])
        fs.copyFileSync(path.join(root,'types',runtime,name),path.join(destination,name));
    // Explicit host augmentation also has a harmless runtime entry so a normal
    // side-effect import is safe. The engine's existing imports remain intact.
    fs.writeFileSync(path.join(destination,'host.js'),"'use strict';\n");
    const runtimeCoverage = require(path.join(root,'types',runtime,'coverage.json'));
    const runtimeDependencies = Object.fromEntries(runtimeCoverage.typePackages.map(name=>['@types/'+name,tooling.devDependencies['@types/'+name]]));
    const manifest = {name:'pdg-'+runtime+'-types',version:coverage.version,private:true,types:'index.d.ts',license:'MIT',dependencies:runtimeDependencies};
    if (runtimeCoverage.profile === 'gui') {
        fs.cpSync(path.join(packageDir,'mvc-app'),path.join(destination,'mvc-app'),{recursive:true});
        fs.cpSync(examples,path.join(destination,'examples'),{recursive:true});
        fs.copyFileSync(path.join(root,'docs/typescript/examples/browser-screen.html'),path.join(destination,'examples/browser-screen.html'));
    }
    fs.writeFileSync(path.join(destination,'package.json'),JSON.stringify(manifest,null,2)+'\n');
    fs.copyFileSync(path.join(root,'docs/typescript/README.md'),path.join(destination,'README.md'));
    fs.copyFileSync(path.join(root,'LICENSE'),path.join(destination,'LICENSE'));
}
