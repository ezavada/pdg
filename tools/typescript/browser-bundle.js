'use strict';
const fs = require('fs');
const path = require('path');
function bundle(directory) {
    const modules = [];
    for (const folder of ['mvc-app','examples']) for (const name of fs.readdirSync(path.join(directory,folder))) {
        if (!name.endsWith('.js') || name === 'browser.js') continue;
        const id = folder+'/'+name.slice(0,-3);
        modules.push(JSON.stringify(id)+': function(require,module,exports) {\n'+fs.readFileSync(path.join(directory,folder,name),'utf8')+'\n}');
    }
    return `// Generated CommonJS bundle. Load after the graphical PDG runtime initializes.
(function(global) {
'use strict';
const modules = {${modules.join(',\n')}};
const cache = {};
function load(id) {
    if (id === 'pdg') return global.pdg;
    if (cache[id]) return cache[id].exports;
    if (!modules[id]) throw Error('Unknown TypeScript MVC module: '+id);
    const module = cache[id] = {exports:{}};
    const require = function(request) {
        const parts = request[0] === '.' ? id.split('/').slice(0,-1).concat(request.split('/')) : request.split('/');
        const resolved = []; for (const part of parts) { if (part === '..') resolved.pop(); else if (part && part !== '.') resolved.push(part); }
        return load(resolved.join('/').replace(/\\.js$/,''));
    };
    try { modules[id](require,module,module.exports); } catch (error) { delete cache[id]; throw error; }
    return module.exports;
}
global.PDGTypeScriptMVC = load('mvc-app/index');
global.PDGTypeScriptExamples = load('examples/runtime-screen');
})(globalThis);
`;
}
module.exports = {bundle};
