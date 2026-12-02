(function() {
    'use strict';
    if (typeof document !== 'undefined' || typeof process === 'undefined' || (process.versions && process.versions.jsc)) return;
    var pdg = require('pdg');
    if (!pdg.hasNetworkServer) return;
    describe('Raw networking', function() {
        it('connects to a TCP peer without PDG negotiation or framing', function() {
            var net = require('net'), host, socket, connection, done = false, failure;
            var packet = Buffer.from([0,65,75,86,255,0,127,1]), received = [];
            runs(function() {
                host = net.createServer(function(peer) {
                    socket = peer;
                    peer.on('error', function(error) { failure = error; done = true; });
                    peer.on('data', function(bytes) { peer.write(bytes); });
                });
                host.on('error', function(error) { failure = error; done = true; });
                host.listen(0, '127.0.0.1', function() {
                    new pdg.NetClient({noFraming:true}).onError(function(error) { failure = error; done = true; })
                        .connect({host:'127.0.0.1', port:host.address().port}, function(peer) {
                            connection = peer;
                            peer.onMessage(function(bytes, _, carrier) {
                                if (!(bytes instanceof Uint8Array) || carrier !== 'tcp') failure = Error('Expected raw reliable bytes');
                                received.push(Buffer.from(bytes));
                                if (Buffer.concat(received).length >= packet.length) done = true;
                            });
                            peer.sendDgram(packet);
                        });
                });
            });
            waitsFor(function() { return done; }, 'Raw TCP echo without PDG handshake', 5000);
            runs(function() {
                if (connection) connection.close(true);
                if (socket) socket.destroy();
                if (host) host.close();
                expect(failure).toBeUndefined();
                expect(Buffer.concat(received).equals(packet)).toBe(true);
                if (connection) expect(connection.hasDgram).toBe(false);
            });
        });
    });
})();
