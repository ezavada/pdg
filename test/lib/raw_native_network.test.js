'use strict';
const assert = require('assert');
const path = require('path');
const net = require('net');
const cp = require('child_process');
const {WebSocket, WebSocketServer} = require('../../src/js/net_ws_bundle');
const packet = Buffer.from([0,65,75,86,255,0,127,1]), banner = Buffer.from([255,0,86,65]);
module.exports = async function rawNativeTests(driver) {
    const children = new Set();
    function launch(args) {
        const child = cp.spawn(driver, args, {stdio:['ignore','pipe','pipe']}); children.add(child);
        child.output = '';
        for (const stream of [child.stdout, child.stderr]) stream.on('data', data => { child.output += data; });
        child.completed = new Promise((resolve, reject) => {
            const timer = setTimeout(() => { child.kill('SIGKILL'); reject(Error('Native raw test timeout: '+child.output)); }, 12000);
            child.on('error', reject); child.on('exit', code => { clearTimeout(timer); children.delete(child); code===0?resolve():reject(Error('Native raw test failed: '+child.output)); });
        });
        child.completed.catch(() => {});
        return child;
    }
    function port(child) {
        return new Promise((resolve, reject) => {
            const lines = require('readline').createInterface({input:child.stdout});
            lines.on('line', line => { if (/^\d+$/.test(line)) resolve(Number(line)); });
            child.completed.then(() => reject(Error('Raw server exited before readiness')), reject);
        });
    }
    try {
        for (const kind of ['native','ws','wss']) {
            const tls = kind==='wss'?{cert:require('fs').readFileSync(path.join(__dirname,'../spec/fixtures/websocket/localhost.crt')),key:require('fs').readFileSync(path.join(__dirname,'../spec/fixtures/websocket/localhost.key'))}:null;
            let host, https, peer, timer, incoming = [];
            const accept = socket => {
                peer = socket;
                if (kind==='native') socket.on('error', () => {});
                socket.on(kind==='native'?'data':'message', bytes => {
                    incoming.push(Buffer.from(bytes));
                    kind==='native'?socket.write(bytes):socket.send(bytes);
                });
                timer = setTimeout(() => { assert.equal(incoming.length,0,'Client emitted a PDG greeting');kind==='native'?socket.write(banner):socket.send(banner); },35);
            };
            if(kind==='native') { host=net.createServer(accept); await new Promise(resolve=>host.listen(0,'127.0.0.1',resolve)); }
            else {
                if(tls){https=require('https').createServer(tls);await new Promise(resolve=>https.listen(0,'127.0.0.1',resolve));}
                host=new WebSocketServer(https?{server:https}:{host:'127.0.0.1',port:0});
                host.on('connection',(socket,request)=>{assert.equal(request.headers['sec-websocket-protocol'],undefined);accept(socket);});
                if(!https)await new Promise(resolve=>host.on('listening',resolve));
            }
            try {
                const child=launch(['--raw-client',kind,String(host.address().port),path.join(__dirname,'../spec/fixtures/websocket/localhost.crt')]);
                await child.completed;assert.deepEqual(Buffer.concat(incoming),Buffer.concat([packet,packet]));
            } finally {clearTimeout(timer);if(peer)kind==='native'?peer.destroy():peer.terminate();await new Promise(resolve=>host.close(resolve));if(https)await new Promise(resolve=>https.close(resolve));}
            const child=launch(['--raw-server',kind,path.join(__dirname,'../spec/fixtures/websocket/localhost.crt'),path.join(__dirname,'../spec/fixtures/websocket/localhost.key')]);
            const number=await port(child);let socket;
            try {
                await new Promise((resolve,reject)=>{
                    const received=[];let sent=false;
                    socket=kind==='native'?net.connect(number,'127.0.0.1'):new WebSocket((kind==='wss'?'wss':'ws')+'://127.0.0.1:'+number+'/pdg',[],tls?{ca:tls.cert}:{});
                    socket.on('error',reject);
                    socket.on(kind==='native'?'data':'message',bytes=>{
                        received.push(Buffer.from(bytes));const all=Buffer.concat(received);
                        if(!sent && all.length>=banner.length){assert.deepEqual(all.subarray(0,banner.length),banner);sent=true;if(kind==='native'){socket.write(packet.subarray(0,2));socket.write(Buffer.concat([packet.subarray(2),packet]));}else{socket.send(packet);socket.send(packet);}}
                        if(all.length===banner.length+packet.length*2){assert.deepEqual(all,Buffer.concat([banner,packet,packet]));resolve();}
                    });
                    child.completed.catch(reject);
                });
                await child.completed;
            } finally {if(socket)kind==='native'?socket.destroy():socket.terminate();if(children.has(child))child.kill();}
            console.log('PASS native C++ raw '+kind+' with independent non-PDG peers in both directions');
        }
    } finally {for(const child of children)child.kill('SIGKILL');}
};
if(require.main===module)module.exports(path.resolve(process.argv[2])).catch(error=>{console.error(error);process.exitCode=1;});
