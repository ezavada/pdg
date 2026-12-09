'use strict';
const assert = require('assert');
const net = require('net');
const {NetClient} = require('../../src/js/netclient');
const {NetServer} = require('../../src/js/netserver');
const {NetConnection} = require('../../src/js/netconnection');
const {WebSocket, WebSocketServer} = require('../../src/js/net_ws_bundle');
const {protocolOptions} = require('../../src/js/net_transport');
const delay = ms => new Promise(resolve => setTimeout(resolve, ms));
const packet = Buffer.from([0, 65, 75, 86, 255, 0, 127, 1]);
const banner = Buffer.from([255, 0, 86, 65]);
function bounded(promise) {
    let timer;
    return Promise.race([promise, new Promise((_, reject) => {
        timer = setTimeout(() => reject(Error('Raw network test timed out')), 4000);
    })]).finally(() => clearTimeout(timer));
}
async function tcpClient() {
    let peer, connection, timer;
    const unexpected = [];
    const host = net.createServer(socket => {
        peer = socket;
        socket.on('data', bytes => unexpected.push(Buffer.from(bytes)));
        // An external server can speak first. PDG must send no greeting or UDP probe.
        timer = setTimeout(() => socket.write(banner), 35);
    });
    await new Promise(resolve => host.listen(0, '127.0.0.1', resolve));
    try {
        await bounded(new Promise((resolve, reject) => {
            const client = new NetClient({noFraming:true});
            client.onError(reject).connect({host:'127.0.0.1', port:host.address().port}, c => {
                connection = c;
                assert.equal(c.hasDgram, false);
                assert.equal(c._dgramSock, false);
                assert.throws(() => c.send('not bytes'), /binary bytes/);
                const received = [];
                c.onMessage((bytes, _, delivery) => {
                    assert.equal(delivery, 'tcp'); received.push(Buffer.from(bytes));
                    if (Buffer.concat(received).length < banner.length) return;
                    assert.deepEqual(Buffer.concat(received), banner);
                    assert.equal(unexpected.length, 0);
                    // Non-zero byte offsets must not send unrelated backing-buffer bytes.
                    const backing = Buffer.concat([Buffer.of(99), packet, Buffer.of(88)]);
                    c.send(backing.subarray(1, -1)); c.sendDgram(packet);
                    setTimeout(resolve, 35);
                });
            });
        }));
        assert.deepEqual(Buffer.concat(unexpected), Buffer.concat([packet, packet]));
    } finally {
        clearTimeout(timer); if (connection) connection.close(true); if (peer) peer.destroy();
        await new Promise(resolve => host.close(resolve));
    }
}
async function tcpServer() {
    let peer;
    const received = [];
    const server = new NetServer({serverAddr:'127.0.0.1', serverPort:0, noFraming:true});
    server.onError(error => { throw error; }).listen(c => {
        c.maxFrameSize = 2; // Coalesced TCP data is split, never mistaken for an oversized frame.
        c.onMessage(bytes => { assert(bytes.length <= 2); received.push(Buffer.from(bytes)); c.send(bytes); });
        assert.equal(c.hasDgram, false); c.send(banner.subarray(0, 2)); c.send(banner.subarray(2));
        return true;
    });
    try {
        await server.ready();
        assert.equal(server._dgramSock, false);
        const result = await bounded(new Promise((resolve, reject) => {
            const chunks = [];
            peer = net.connect(server.serverPort, '127.0.0.1'); peer.on('error', reject);
            peer.on('connect', () => { peer.write(packet.subarray(0, 3)); peer.write(packet.subarray(3)); });
            peer.on('data', data => {
                chunks.push(data); const bytes = Buffer.concat(chunks);
                if (bytes.length === banner.length + packet.length) resolve(bytes);
            });
        }));
        assert.deepEqual(result, Buffer.concat([banner, packet]));
        assert.deepEqual(Buffer.concat(received), packet);
        assert.equal(server._pendingConnections.size, 0);
    } finally { if (peer) peer.destroy(); server.shutdown(true, true); await delay(20); }
}
async function websocketClient() {
    let connection, peer;
    const host = new WebSocketServer({host:'127.0.0.1', port:0});
    await new Promise(resolve => host.on('listening', resolve));
    const echoed = [];
    host.on('connection', (socket, request) => {
        peer = socket;
        assert.equal(request.headers['sec-websocket-protocol'], undefined);
        socket.on('message', (bytes, binary) => { assert(binary); echoed.push(Buffer.from(bytes)); socket.send(bytes); });
    });
    try {
        await bounded(new Promise((resolve, reject) => {
            new NetClient({noFraming:true}).onError(reject).connect({webSocketUrl:'ws://127.0.0.1:'+host.address().port, secure:false}, c => {
                connection = c;
                const replies = [];
                c.onMessage(bytes => {
                    replies.push(Buffer.from(bytes));
                    if (replies.length === 3) {
                        assert.deepEqual(replies, [packet, Buffer.alloc(0), banner]); resolve();
                    }
                });
                c.send(packet); c.send(new Uint8Array(0)); c.sendDgram(banner);
            });
        }));
        assert.deepEqual(echoed, [packet, Buffer.alloc(0), banner]);
    } finally { if (connection) connection.close(true); if (peer) peer.terminate(); await new Promise(resolve => host.close(resolve)); }
}
async function websocketServer() {
    let peer;
    const server = new NetServer({native:false, noFraming:true,
        webSocket:{port:0, secure:false, allowedOrigins:['https://raw.example']}});
    server.onError(error => { throw error; }).listen(c => { c.onMessage(bytes => c.send(bytes)); return true; });
    try {
        await server.ready();
        await bounded(new Promise((resolve, reject) => {
            peer = new WebSocket('ws://127.0.0.1:'+server.listeners.websocket.port+'/pdg', [], {origin:'https://raw.example'});
            peer.on('error', reject);
            peer.on('open', () => { assert.equal(peer.protocol, ''); peer.send(packet); });
            peer.on('message', (bytes, binary) => { assert(binary); assert.deepEqual(bytes, packet); resolve(); });
        }));
        assert.equal(server._pendingConnections.size, 0);
    } finally { if (peer) peer.terminate(); server.shutdown(true, true); await delay(20); }
}
module.exports = async function rawNetworkTests() {
    assert.deepEqual(protocolOptions({noFraming:true}), {noFraming:true, noHandshake:true, noDatagram:true});
    assert.deepEqual(protocolOptions({noHandshake:true}), {noFraming:false, noHandshake:true, noDatagram:true});
    assert.throws(() => new NetClient({noFraming:'yes'}), /boolean/);
    assert.throws(() => new NetServer({noHandshake:true, reservationRequired:true}), /Reservations/);
    assert.throws(() => new NetClient({noHandshake:true}).connect({}, () => {}, 'key'), /Client keys/);
    // Handshake-only mode leaves the existing application frame format intact.
    const {EventEmitter} = require('events'); const socket = new EventEmitter(); const writes = [];
    Object.assign(socket, {address:()=>({}), setKeepAlive:()=>{}, write:data=>writes.push(data)});
    let opened = 0; const c = new NetConnection(socket);
    c._clientInit({_noHandshake:true, _noFraming:false, _allowDatagram:false, _connectCallback:()=>opened++}, '');
    assert.equal(opened, 1); assert.equal(writes.length, 0);
    assert.deepEqual(Array.from(c._frameTcpData(packet)), [65, 0, 0, 0, packet.length, ...packet]);
    const raw = new NetConnection(socket);
    raw._clientInit({_noHandshake:true, _noFraming:true, _allowDatagram:false, _connectCallback:()=>{}}, '');
    const mutable = Uint8Array.from(packet);
    raw.send(mutable); mutable.fill(99);
    assert.deepEqual(Array.from(writes[0]), Array.from(packet), 'Raw sends must own queued bytes');
    await tcpClient(); await tcpServer(); await websocketClient(); await websocketServer();
    console.log('PASS raw TCP/WebSocket interoperability, byte accuracy, framing options and datagram suppression');
};
