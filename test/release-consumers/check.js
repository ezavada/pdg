'use strict';
// Consumer projects live outside the checkout and install their own npm tools.
const fs=require('fs'),path=require('path'),cp=require('child_process'),assert=require('assert/strict'),crypto=require('crypto');
const root=path.resolve(__dirname,'../..');
const [mode,workArg,assetsArg]=process.argv.slice(2);
const work=path.resolve(workArg || '');
assert(workArg && path.relative(root,work).startsWith('..'), 'Consumer directory must be outside its source checkout');
const windows=process.platform==='win32';
function cleanEnvironment() {
    const env={...process.env};
    for(const key of Object.keys(env))
        if(/^(PDG_|NODE_PATH$|NODE_OPTIONS$|npm_config_(nodedir|devdir|debug|arch|target|runtime|msvs_version)$|GYP_)/i.test(key))delete env[key];
    env.npm_config_cache=path.join(work,'npm-cache');
    env.PDG_NODE_GYP_JOBS='2';
    const pathKey=Object.keys(env).find(key=>key.toUpperCase()==='PATH');
    const inheritedPath=pathKey?env[pathKey]:'';
    if(pathKey)delete env[pathKey];
    env.PATH=path.dirname(process.execPath)+path.delimiter+inheritedPath;
    return env;
}
const env=cleanEnvironment();
function run(command,args,cwd=work,environment=env) {
    const result=cp.spawnSync(command,args,{cwd,env:environment,stdio:'inherit',timeout:60*60*1000});
    if(result.error)throw result.error;
    assert.equal(result.status,0,command+' failed: '+args.join(' '));
}
function npm(args,cwd) {
    const prefix=path.dirname(fs.realpathSync(process.execPath));
    const cli=[path.join(prefix,'node_modules/npm/bin/npm-cli.js'),path.resolve(prefix,'../lib/node_modules/npm/bin/npm-cli.js'),'/usr/share/nodejs/npm/bin/npm-cli.js'].find(p=>fs.existsSync(p));
    assert(cli,'Cannot find the running Node installation npm CLI');
    run(process.execPath,[cli,...args],cwd);
}
function project(directory,runtime) {
    fs.mkdirSync(directory,{recursive:true});
    fs.copyFileSync(path.join(__dirname,'app.ts'),path.join(directory,'app.ts'));
    fs.writeFileSync(path.join(directory,'package.json'),JSON.stringify({private:true,devDependencies:{typescript:'5.9.3','@types/node':'26.6.11'}}));
    const compilerOptions={target:'ES2022',module:'CommonJS',strict:true,skipLibCheck:false};
    if(runtime)compilerOptions.paths={pdg:[path.join(runtime,'types/index.d.ts')]};
    fs.writeFileSync(path.join(directory,'tsconfig.json'),JSON.stringify({compilerOptions,include:['*.ts']}));
}
fs.mkdirSync(work,{recursive:true});
if(mode==='node') {
    const stage=path.join(work,'npm-stage');
    if(windows)run('powershell',['-NoProfile','-ExecutionPolicy','Bypass','-File',path.join(root,'tools/copy-node-module-source.ps1'),'-TargetDir',stage,'-NodeExecutable',process.execPath],root,process.env);
    else run('bash',[path.join(root,'tools/copy-node-module-source.sh'),stage],root,process.env);
    npm(['pack','--pack-destination',work],stage);
    const archive=fs.readdirSync(work).find(n=>/^pdg-.*\.tgz$/.test(n));
    assert(archive,'Source npm archive was not produced');
    const directory=path.join(work,'node-app');
    project(directory);
    // No nodedir override or development addon: fetch official headers and build
    // the package's source via its real npm installation script.
    npm(['install','--foreground-scripts','--no-audit','--no-fund',path.join(work,archive)],directory);
    // The package's smoke test forces immediate ELF symbol resolution and
    // checks normal child-process shutdown, beyond the app's exercised subset.
    npm(['test'],path.join(directory,'node_modules/pdg'));
    run(process.execPath,[path.join(directory,'node_modules/typescript/bin/tsc'),'-p','.'],directory);
    run(process.execPath,['app.js'],directory);
    console.log('PASS: packed source installed, compiled and ran with ordinary Node '+process.version);
} else if(mode==='cpp') {
    const platform=windows?'win32':'linux';
    const arch=process.arch==='arm64'?'arm64':'x86_64';
    for(const dependency of ['glfw','chipmunk',...(windows?['libjpeg-turbo']:[])])
        run('cmake',['--build',path.join(root,'build',platform,arch,dependency),'--config','Release','--parallel','2']);
    const directory=path.join(work,'cpp-app');
    fs.cpSync(path.join(__dirname,'cpp'),directory,{recursive:true});
    run('cmake',['-S',directory,'-B',path.join(directory,'build'),'-DPDG_CHECKOUT='+root,'-DCMAKE_BUILD_TYPE=Release']);
    run('cmake',['--build',path.join(directory,'build'),'--config','Release','--target','consumer','--parallel','2']);
    run(path.join(directory,'build',windows?'Release/consumer.exe':'consumer'),[],directory);
} else if(mode==='native-prepare') {
    const assets=path.resolve(assetsArg);
    const projects=[];
    for(const archive of fs.readdirSync(assets).filter(n=>n.endsWith('.zip'))) {
        const archivePath=path.join(assets,archive);
        const expected=fs.readFileSync(archivePath+'.sha256','utf8').trim().split(/\s+/)[0];
        assert.equal(crypto.createHash('sha256').update(fs.readFileSync(archivePath)).digest('hex'),expected);
        const debug=archive.startsWith('pdg-debug-');
        const directory=path.join(work,debug?'native-debug':'native-release');
        const unpack=path.join(directory,'unpack');fs.mkdirSync(unpack,{recursive:true});
        run('cmake',['-E','tar','xf',archivePath],unpack);
        const executable=windows?(debug?'pdg-debug.exe':'pdg.exe'):(debug?'pdg-debug':'pdg');
        const packageRoot=fs.existsSync(path.join(unpack,executable))?unpack:path.join(unpack,fs.readdirSync(unpack)[0]);
        const runtime=path.join(directory,'runtime');fs.renameSync(packageRoot,runtime);
        assert(fs.existsSync(path.join(runtime,executable)));
        project(directory,runtime);
        fs.writeFileSync(path.join(directory,'mvc-types.ts'),`import {NoManagerError} from './runtime/mvc-app/Application';\nif(new NoManagerError().message!=='no_manager')throw Error('MVC package import');\n`);
        fs.writeFileSync(path.join(directory,'runtime-smoke.js'),fs.readFileSync(path.join(root,'test/lib/release_runtime_smoke.js'),'utf8').replace('process.exit(0);',''));
        fs.writeFileSync(path.join(directory,'runtime-check.js'),`'use strict';\nrequire('./app.js');\nrequire('./mvc-types.js');\nrequire('./runtime-smoke.js');\nconst fs=require('fs'),path=require('path'),assert=require('assert/strict');\nconst base=fs.realpathSync('./runtime');\nfor(const module of Object.values(require.cache))assert(!module.filename.includes('node_modules'),'Unexpected external module: '+module.filename);\nconst objects=process.report.getReport().sharedObjects;\nconsole.log('Loaded shared objects: '+JSON.stringify(objects));\nif(process.platform==='win32')for(const file of objects){const resolved=path.resolve(file).toLowerCase();assert(resolved.startsWith(base.toLowerCase()+path.sep)||resolved.startsWith(process.env.SystemRoot.toLowerCase()+path.sep),'Non-system runtime dependency: '+file);}\nprocess.exit(0);\n`);
        npm(['install','--ignore-scripts','--no-audit','--no-fund'],directory);
        run(process.execPath,[path.join(directory,'node_modules/typescript/bin/tsc'),'-p','.'],directory);
        projects.push({directory,executable});
    }
    assert.equal(projects.length,2,'Expected Release and Debug packages');
    fs.writeFileSync(path.join(work,'native-projects.json'),JSON.stringify(projects,null,2));
    console.log('PASS: extracted Release/Debug checksums and standalone TypeScript/MVC compilation');
} else if(mode==='native-windows') {
    assert(windows);
    const environment={SystemRoot:process.env.SystemRoot,WINDIR:process.env.WINDIR,COMSPEC:process.env.COMSPEC,TEMP:process.env.TEMP,TMP:process.env.TMP,PATH:path.join(process.env.SystemRoot,'System32'),PDG_CONSUMER_PROFILE:'native'};
    for(const {directory,executable} of JSON.parse(fs.readFileSync(path.join(work,'native-projects.json'),'utf8')))
        run(path.join(directory,'runtime',executable),['runtime-check.js'],directory,environment);
} else if(mode==='native-linux') {
    assert(!windows);
    const context=path.join(work,'container');
    fs.mkdirSync(path.join(context,'payload'),{recursive:true});
    fs.copyFileSync(path.join(__dirname,'runtime.Dockerfile'),path.join(context,'Dockerfile'));
    const commands=['set -euo pipefail'];
    for(const {directory,executable} of JSON.parse(fs.readFileSync(path.join(work,'native-projects.json'),'utf8'))) {
        const name=path.basename(directory),destination=path.join(context,'payload',name);
        fs.mkdirSync(destination,{recursive:true});
        fs.cpSync(path.join(directory,'runtime'),path.join(destination,'runtime'),{recursive:true});
        for(const file of ['app.js','mvc-types.js','runtime-check.js','runtime-smoke.js'])
            fs.copyFileSync(path.join(directory,file),path.join(destination,file));
        commands.push(`cd /consumer/${name}`,`ldd runtime/${executable} > dependencies.txt`,`cat dependencies.txt`,
            `if grep -q 'not found' dependencies.txt; then exit 1; fi`,
            `xvfb-run -a env -i PATH=/usr/bin:/bin HOME=/tmp ALSOFT_DRIVERS=null LIBGL_ALWAYS_SOFTWARE=1 PDG_CONSUMER_PROFILE=native LD_BIND_NOW=1 ./runtime/${executable} runtime-check.js`);
    }
    fs.writeFileSync(path.join(context,'payload/check.sh'),commands.join('\n')+'\n');
    const image='pdg-clean-consumer:'+process.arch;
    run('docker',['build','--network','host','--tag',image,context]);
    run('docker',['run','--rm','--network','none',image]);
} else throw Error('Unknown mode: '+mode);
