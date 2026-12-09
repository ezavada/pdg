'use strict';
// Fetch pinned source and prepare build-local fixes. Compilation belongs to gyp.
const fs = require('fs');
const path = require('path');
const cp = require('child_process');
const sourceText = file => fs.readFileSync(file, 'utf8').replace(/\r\n/g, '\n');
const pins = {
  mbedtls: ['https://github.com/Mbed-TLS/mbedtls.git', '068ff080b369adfac81509f9b57b2afabaf82dc5'],
  picotls: ['https://github.com/h2o/picotls.git', 'bfa67875982afc4c24f21e146cef4747fa189c2f'],
  picoquic: ['https://github.com/private-octopus/picoquic.git', '0a847bd58f5dd4f19238876a52f0b8600f066b18'],
};
function git(args, cwd) {
  const result = cp.spawnSync('git', args, {cwd, stdio: 'inherit'});
  if (result.error) throw result.error;
  if (result.status !== 0) throw Error('WebTransport source checkout failed');
}
function replaceChecked(text, pattern, replacement) {
  if (!text.includes(pattern)) throw Error('Review WebTransport compatibility patch after changing pins');
  return text.replaceAll(pattern, replacement);
}
exports.provider = function() {
  const provider = (process.env.npm_config_pdg_webtransport_crypto || process.env.PDG_WEBTRANSPORT_CRYPTO ||
    (process.versions && process.versions.openssl ? 'openssl' : 'mbedtls')).toLowerCase();
  if (!['openssl', 'mbedtls'].includes(provider)) throw Error('WebTransport crypto provider must be openssl or mbedtls');
  if (provider === 'openssl' && !(process.versions && process.versions.openssl))
    throw Error('The target Node runtime must provide OpenSSL');
  return provider;
};
exports.prepare = function(destinationRoot) {
  // A shared configure cache supplies both desktop and iOS consumers.
  const useMbedTLS = Boolean(destinationRoot) || exports.provider() === 'mbedtls';
  const root = destinationRoot || path.join(process.cwd(), 'webtransport-deps');
  fs.mkdirSync(root, {recursive: true});
  for (const [name, [url, pin]] of Object.entries(pins)) {
    if (name === 'mbedtls' && !useMbedTLS) continue;
    const destination = path.join(root, name);
    if (fs.existsSync(path.join(destination, '.pdg-pin')) &&
        fs.readFileSync(path.join(destination, '.pdg-pin'), 'utf8').trim() === pin) continue;
    if (process.env.PDG_WEBTRANSPORT_SOURCES) {
      const source = path.join(process.env.PDG_WEBTRANSPORT_SOURCES, name);
      const revision = cp.spawnSync('git', ['-C', source, 'rev-parse', 'HEAD'], {encoding: 'utf8'});
      if (revision.status !== 0 || revision.stdout.trim() !== pin) throw Error('Incorrect source pin for ' + name);
      // The configured cache may contain directory symlinks or be read-only.
      // Own the copied tree before writing its pin marker.
      fs.cpSync(source, destination, {recursive: true, dereference: true});
    } else {
      fs.mkdirSync(destination, {recursive: true});
      git(['init'], destination);
      git(['fetch', '--depth=1', url, pin], destination);
      git(['checkout', '--detach', 'FETCH_HEAD'], destination);
      git(['submodule', 'update', '--init', '--recursive'], destination);
    }
    fs.writeFileSync(path.join(destination, '.pdg-pin'), pin + '\n');
  }
  if (useMbedTLS) {
    let sign = sourceText(path.join(root, 'picoquic/picoquic_mbedtls/ptls_mbedtls_sign.c'));
    sign = replaceChecked(sign, 'mbedtls_x509_crt_free(chain_head);\n    }\n    return ret;',
      'mbedtls_x509_crt_free(chain_head);\n        free(chain_head);\n    }\n    return ret;');
    fs.writeFileSync(path.join(root, 'ptls_mbedtls_sign.c'), sign);
  }
  let header = sourceText(path.join(root, 'picotls/include/picotls.h'));
  for (const type of ['ptls_log_getsni_t', 'ptls_buffer_t', 'ptls_hash_context_t']) {
    header = replaceChecked(header, '(' + type + '){', type + '{');
  }
  const compat = path.join(root, 'picotls-cxx-compat');
  fs.mkdirSync(compat, {recursive: true});
  fs.writeFileSync(path.join(compat, 'picotls.h'), header);
  if (!destinationRoot && process.platform === 'win32' && exports.provider() === 'openssl') {
    // Node's Windows import library exports cipher lookup but omits the two
    // legacy ChaCha getters. Look up the same borrowed EVP_CIPHER definitions.
    let openssl = sourceText(path.join(root, 'picotls/lib/openssl.c'));
    openssl = replaceChecked(openssl, 'EVP_chacha20()', 'EVP_get_cipherbyname("chacha20")');
    openssl = replaceChecked(openssl, 'EVP_chacha20_poly1305()', 'EVP_get_cipherbyname("chacha20-poly1305")');
    fs.writeFileSync(path.join(root, 'picotls-openssl-node.c'), openssl);
  }
  fs.copyFileSync('src/sys/webtransport/THIRD_PARTY_NOTICES.txt', destinationRoot ? path.join(root, 'WebTransport-Licenses.txt') : 'WebTransport-Licenses.txt');
};
if (require.main === module) exports.prepare(process.env.PDG_WEBTRANSPORT_DESTINATION);
