// Mac-host JavaScript peers for the actual iOS C++ simulator app.
'use strict';
const fs=require('fs'),path=require('path'),assert=require('assert');
require('../spec/fixtures/websocket/message_types');
const directory=path.resolve(process.argv[2]);
const certificate=require('../spec/fixtures/webtransport/certificate');
const trusted=certificate.create(),wrong=certificate.create({subjectAltName:'DNS:wrong.example'});
fs.copyFileSync(trusted.tls.certFile,path.join(directory,'trusted.pem'));
fs.copyFileSync(wrong.tls.certFile,path.join(directory,'wrong.pem'));
const servers=[],cases=[],stats={};
const blocked=require('dgram').createSocket('udp4');
// Count raw TCP accepts: a TLS-rejected fallback would never reach a PDG
// server's authenticated connection callback, and must still fail this check.
const forbidden=require('net').createServer(socket=>{
    stats['forbidden-certificate-fallback'].connections++;save();socket.destroy();
});
function save(){fs.writeFileSync(path.join(directory,'server-results.json'),JSON.stringify(stats,null,2));}
async function listen(name,kind,cert=trusted,datagrams=false){
    const opts={native:kind==='native',serverAddr:'127.0.0.1',serverPort:0,noDatagram:!datagrams,reservationRequired:true};
    if(kind!=='native')opts[kind==='wt'?'webTransport':'webSocket']={port:0,secure:kind!=='ws',allowedOrigins:['*'],tls:cert.tls};
    const server=new pdg.NetServer(opts);servers.push(server);
    stats[name]={connections:0,messages:0,datagrams:0,drains:0,errors:[]};
    server.expectClient('interop').onError(e=>{stats[name].errors.push(e.code || e.message);save();}).listen(peer=>{
        stats[name].connections++;save();
        peer.onMessage((message,_,carrier)=>{
            stats[name].messages++;
            if(message==='drain-before-close')stats[name].drains++;
            else if(carrier==='udp'){stats[name].datagrams++;peer.sendDgram(message);}else peer.send(message);
            save();
        });return true;
    });
    await server.ready();
    return kind==='native'?server.serverPort:server.listeners[kind==='wt'?'webtransport':'websocket'].port;
}
(async()=>{
    for(const kind of ['native','ws','wss','wt']){
        const port=await listen(kind,kind);
        cases.push({name:kind+'-serialization-and-fallback',kind,port,...(['wss','wt'].includes(kind)?{ca:'trusted'}:{})});
    }
    cases.push({...cases[0],name:'native-asynchronous-localhost-DNS',host:'localhost'});
    cases.push({...cases[0],name:'established-runtime-teardown-suppresses-callbacks',destroyRuntime:true});
    for(const kind of ['native','wt']){
        const port=await listen(kind+'-datagrams',kind,trusted,true);
        cases.push({name:kind+'-actual-datagrams',kind,port,datagrams:true,...(kind==='wt'?{ca:'trusted'}:{})});
    }
    stats['forbidden-certificate-fallback']={connections:0};
    await new Promise((resolve,reject)=>{forbidden.once('error',reject);forbidden.listen(0,'127.0.0.1',resolve);});
    const trap=forbidden.address().port;
    for(const kind of ['wss','wt']){
        const port=cases.find(c=>c.kind===kind).port;
        cases.push({name:kind+'-untrusted-certificate',kind,port,error:'ERR_TLS_CERTIFICATE',automatic:kind==='wt',fallbackPort:kind==='wt'?trap:undefined});
        const wrongPort=await listen(kind+'-wrong-host',kind,wrong);
        cases.push({name:kind+'-wrong-hostname',kind,port:wrongPort,ca:'wrong',error:'ERR_TLS_CERTIFICATE',automatic:kind==='wt',fallbackPort:kind==='wt'?trap:undefined});
    }
    // A free TCP port can already host a QUIC/UDP listener. Reserve both
    // protocols, retrying collisions, before releasing TCP for refusal checks.
    for(let attempt=0;attempt<50;attempt++){
        const probe=require('net').createServer();
        await new Promise((resolve,reject)=>{probe.once('error',reject);probe.listen(0,'127.0.0.1',resolve);});
        try{
            await new Promise((resolve,reject)=>{blocked.once('error',reject);blocked.bind(probe.address().port,'127.0.0.1',resolve);});
            break;
        }catch(error){if(error.code!=='EADDRINUSE' || attempt===49)throw error;}
        finally{await new Promise(resolve=>probe.close(resolve));}
    }
    cases.push({name:'native-connect-refusal',kind:'native',port:blocked.address().port,error:'ERR_NETWORK_CONNECT'});
    cases.push({name:'WT-timeout-to-secure-WebSocket',kind:'wt',port:blocked.address().port,ca:'trusted',automatic:true,fallbackPort:cases.find(c=>c.kind==='wss').port});
    save();fs.writeFileSync(path.join(directory,'network-config.json'),JSON.stringify(cases,null,2));
    console.log('READY');
})().catch(e=>{console.error(e);process.exitCode=1;pdg.quit();});
function shutdown(){
    try{
        assert.equal(stats['forbidden-certificate-fallback'].connections,0,'certificate errors must never downgrade');
        save();
    }finally{
        for(const server of servers)server.shutdown(true,true);
        forbidden.close();
        blocked.close();trusted.remove();wrong.remove();pdg.quit();
    }
}
process.on('SIGTERM',shutdown);process.on('SIGINT',shutdown);
