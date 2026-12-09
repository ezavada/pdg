'use strict';
// Called by the existing release packagers after their runtime artifacts exist.
const fs = require('fs');
const path = require('path');
const {execFileSync} = require('child_process');
const os = require('os');
const root = path.resolve(__dirname,'../..');
function stage(runtime, destination) {
    if (!['native','node','browser','ios'].includes(runtime)) throw Error('Unknown runtime: '+runtime);
    const source = path.join(root,'build/typescript',runtime);
    if (!fs.existsSync(path.join(source,'index.d.ts'))) throw Error('Build TypeScript first: npm ci --prefix tools/typescript --ignore-scripts && npm run build --prefix tools/typescript');
    require('./profiles').run(true,[runtime]);
    for (const file of ['index.d.ts','host.d.ts','coverage.json'])
        if (fs.readFileSync(path.join(source,file),'utf8') !== fs.readFileSync(path.join(root,'types',runtime,file),'utf8'))
            throw Error('Stale TypeScript build; run npm run build --prefix tools/typescript');
    destination = path.resolve(destination);
    fs.mkdirSync(destination,{recursive:true});
    const types = path.join(destination,'types');
    fs.rmSync(types,{recursive:true,force:true});
    fs.cpSync(source,types,{recursive:true});
    if (runtime === 'native') {
        const candidates = ['pdg','pdg-debug','pdg.exe','pdg-debug.exe','pdg.app/Contents/MacOS/pdg','pdg-debug.app/Contents/MacOS/pdg-debug'];
        const executable = candidates.map(name=>path.join(destination,name)).find(file=>fs.existsSync(file));
        if (executable) {
            const temporary = fs.mkdtempSync(path.join(os.tmpdir(),'pdg-release-types-'));
            try {
                const captured = path.join(temporary,'inventory.json');
                execFileSync(executable,[path.join(__dirname,'capture.js'),captured],{cwd:destination,stdio:'inherit'});
                const {compact,inventory,render} = require('./profiles');
                const files = render(inventory(compact(JSON.parse(fs.readFileSync(captured,'utf8')))));
                for (const [name,content] of Object.entries(files)) fs.writeFileSync(path.join(types,name),content);
            } finally { fs.rmSync(temporary,{recursive:true,force:true}); }
        }
    }
    // MVC runtime modules belong beside the application's engine declarations.
    if (runtime !== 'node') {
        fs.rmSync(path.join(destination,'mvc-app'),{recursive:true,force:true});
        fs.cpSync(path.join(source,'mvc-app'),path.join(destination,'mvc-app'),{recursive:true});
        for (const file of fs.readdirSync(path.join(destination,'mvc-app'))) if (file.endsWith('.d.ts')) {
            const target = path.join(destination,'mvc-app',file);
            fs.writeFileSync(target,fs.readFileSync(target,'utf8').replace(/(['"])\.\.\/index\1/g,'"../types/index"'));
        }
        fs.rmSync(path.join(types,'mvc-app'),{recursive:true,force:true});
        fs.rmSync(path.join(destination,'examples'),{recursive:true,force:true});
        fs.cpSync(path.join(source,'examples'),path.join(destination,'examples'),{recursive:true});
        for (const name of fs.readdirSync(path.join(destination,'examples'))) if (name.endsWith('.ts')) {
            const target = path.join(destination,'examples',name);
            fs.writeFileSync(target,fs.readFileSync(target,'utf8').replace(/(['"])\.\.\/index\1/g,'"../types/index"'));
        }
        fs.rmSync(path.join(types,'examples'),{recursive:true,force:true});
    } else {
        const file = path.join(destination,'package.json');
        const manifest = JSON.parse(fs.readFileSync(file,'utf8'));
        manifest.types = 'types/index.d.ts';
        manifest.dependencies = {...manifest.dependencies,...JSON.parse(fs.readFileSync(path.join(source,'package.json'),'utf8')).dependencies};
        fs.writeFileSync(file,JSON.stringify(manifest,null,2)+'\n');
        fs.mkdirSync(path.join(destination,'lib'),{recursive:true});
        fs.writeFileSync(path.join(destination,'lib/pdg.d.ts'),"import pdg = require('../types');\nexport = pdg;\n");
    }
    fs.copyFileSync(path.join(root,'docs/typescript/README.md'),path.join(destination,'TYPESCRIPT.md'));
    console.log('Staged '+runtime+' TypeScript support in '+destination);
}
module.exports = {stage};
if (require.main === module) stage(process.argv[2],process.argv[3]);
