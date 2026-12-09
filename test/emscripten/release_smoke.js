'use strict';
// Exercise packaged Release/Debug runtimes without their excluded test payloads.
const fs=require('fs'),path=require('path'),http=require('http'),cp=require('child_process');
const [release,debug,reports]=process.argv.slice(2);
if(!release || !debug || !reports)throw Error('Usage: release_smoke.js release-directory debug-directory report-directory');
function browser() {
    if(process.env.PDG_BROWSER)return process.env.PDG_BROWSER;
    const mac='/Applications/Google Chrome.app/Contents/MacOS/Google Chrome';
    if(fs.existsSync(mac))return mac;
    for(const name of ['google-chrome','chromium','chromium-browser']) {
        const found=cp.spawnSync('which',[name],{encoding:'utf8'});
        if(found.status===0)return found.stdout.trim();
    }
    throw Error('Chrome/Chromium not found; set PDG_BROWSER');
}
async function check(directory,name,lifecycle=false) {
    const server=http.createServer((request,response)=>{
        const url=new URL(request.url,'http://localhost').pathname;
        const file=url==='/'?path.join(__dirname,lifecycle?'audio_lifecycle.html':'release_smoke.html'):
            /^\/runtime\/libpdg\.(js|wasm|wasm\.map)$/.test(url)?path.join(directory,path.basename(url)):null;
        if(!file || !fs.existsSync(file)){response.writeHead(404);response.end();return;}
        response.setHeader('Content-Type',file.endsWith('.wasm')?'application/wasm':file.endsWith('.js')?'text/javascript':'text/html');
        fs.createReadStream(file).pipe(response);
    });
    await new Promise((resolve,reject)=>{server.once('error',reject);server.listen(0,'127.0.0.1',resolve);});
    try {
        await new Promise((resolve,reject)=>{
            const child=cp.spawn(process.execPath,[path.join(__dirname,'run_ui_browser.js'),browser(),
                'http://127.0.0.1:'+server.address().port+'/',path.join(reports,name+'.html'),
                lifecycle?'pdg-audio-lifecycle':'pdg-ui-result-json','90000',
                lifecycle?'--audio-gesture-required':'--audio-no-gesture'],{stdio:'inherit'});
            child.once('error',reject);child.once('exit',code=>code===0?resolve():reject(Error(name+' runtime smoke failed: '+code)));
        });
    } finally {await new Promise(resolve=>server.close(resolve));}
}
(async()=>{
    for(const [directory,name] of [[release,'release'],[debug,'debug']]) {
        await check(path.resolve(directory),name);
        await check(path.resolve(directory),name+'-audio-lifecycle',true);
    }
})()
    .catch(error=>{console.error(error);process.exitCode=1;});
