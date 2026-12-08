#!/usr/bin/env node
'use strict';
const path = require('path');
const fs = require('fs');
const {execFileSync} = require('child_process');
const root = path.resolve(__dirname,'../..');
async function main() {
    require('./dependencies').ensureDependencies();
    require('./generate').run(true);
    execFileSync(process.execPath,[require.resolve('typescript/bin/tsc'),'-p',path.join(root,'src/typescript/mvc-app'),'--noEmit'],{stdio:'inherit'});
    const {Application} = await import('typedoc');
    const output = process.argv[2] ? path.resolve(process.argv[2]) : path.join(root,'docs/typescript/html');
    const work = path.join(root,'build/typescript/docs');
    fs.rmSync(work,{recursive:true,force:true}); fs.mkdirSync(work,{recursive:true});
    const api = JSON.parse(fs.readFileSync(path.join(root,'docs/javascript/pdg-js.json'),'utf8'));
    const {xml,importProse} = require('./prose');
    const prose = importProse(api,xml(path.join(work,'doxygen')),work);
    fs.writeFileSync(path.join(work,'index.d.ts'),require('./generate').generate(api,{prose}).text);
    fs.cpSync(path.join(root,'src/typescript/mvc-app'),path.join(work,'mvc-app'),{recursive:true});
    for (const name of fs.readdirSync(path.join(work,'mvc-app')).filter(name=>name.endsWith('.ts'))) {
        const file = path.join(work,'mvc-app',name);
        fs.writeFileSync(file,fs.readFileSync(file,'utf8').replace(/(['"])\.\.\/\.\.\/\.\.\/types\1/g,'"../index"'));
    }
    const config = JSON.parse(fs.readFileSync(path.join(root,'src/typescript/mvc-app/tsconfig.json'),'utf8'));
    config.compilerOptions.typeRoots = [path.join(__dirname,'node_modules/@types')];
    fs.writeFileSync(path.join(work,'mvc-app/tsconfig.json'),JSON.stringify(config,null,2));
    const app = await Application.bootstrapWithPlugins({
        name:'PDG TypeScript',
        entryPoints:[path.join(work,'index.d.ts'),path.join(work,'mvc-app/index.ts')],
        tsconfig:path.join(work,'mvc-app/tsconfig.json'),
        readme:path.join(root,'docs/typescript/README.md'),
        externalSymbolLinkMappings:{global:{game_kits:'../../javascript/html/game_kits.html'}},
        excludePrivate:true, excludeProtected:true, disableSources:true,
        includeVersion:false, sort:['source-order'],
        validation:{notExported:false,invalidLink:true,notDocumented:false},
        out:output
    });
    const project = await app.convert();
    if (!project) throw Error('TypeDoc conversion failed');
    app.validate(project);
    if (app.logger.hasErrors() || app.logger.hasWarnings()) throw Error('TypeDoc validation failed');
    // Recreate the generated reference so removed pages and copied assets cannot survive.
    fs.rmSync(output,{recursive:true,force:true});
    await app.generateDocs(project,output);
    if (!fs.existsSync(path.join(output,'index.html'))) throw Error('TypeDoc entry page is missing');
    fs.cpSync(path.join(root,'docs/typescript/examples'),path.join(output,'examples'),{recursive:true});
    console.log('TypeScript reference: '+path.join(output,'index.html'));
}
main().catch(error=>{console.error(error);process.exitCode=1;});
