// One owner-checked selector for APIs that address bones in a Sprite's rig.
function rigBoneId(sprite, value, names) {
    if(!sprite)throw new Error('Bone selection requires an attached Sprite');
    if(bindings.Bone && value instanceof bindings.Bone){
        if(!value.isAttached() || value.getSprite()!==sprite)throw new TypeError('Bone must belong to this Sprite and current rig');
        value=value.getId();
    }else if(bindings.Part && value instanceof bindings.Part){
        if(value.getSprite()!==sprite)throw new TypeError('Part must belong to this Sprite');
        value=value.getBoneId();
    }
    names=names || sprite.getAnimationBoneNames();
    if(typeof value==='string')value=names.indexOf(value);
    if(!Number.isInteger(value)||value<0||value>=names.length)throw new RangeError('Expected a bone name, ID, Bone or bound Part in this Sprite');
    return value;
}

// Native transport functions are kept in closure storage after setup.
const privateBindingMethods = new WeakMap();
function privateBindingMethod(receiver, name) {
    for (let owner=receiver;owner;owner=Object.getPrototypeOf(owner)) {
        const saved=privateBindingMethods.get(owner);
        if(saved && saved.has(name))return saved.get(name);
    }
    return receiver[name];
}
function invokePrivateBinding(receiver, name, ...args) {
    const method=privateBindingMethod(receiver,name);
    if(typeof method!=='function')throw new Error('Missing internal binding '+name);
    return Reflect.apply(method,receiver,args);
}
function hidePrivateBinding(owner, name) {
    if(!owner)return;
    const descriptor=Object.getOwnPropertyDescriptor(owner,name);
    if(!descriptor)return;
    if(typeof descriptor.value==='function'){
        let saved=privateBindingMethods.get(owner);
        if(!saved){saved=new Map();privateBindingMethods.set(owner,saved);}
        saved.set(name,descriptor.value);
    }
    if(!Reflect.deleteProperty(owner,name))throw new Error('Cannot hide internal binding '+name);
}

// -----------------------------------------------
/* @pdg-contract
{
  "name": "AnimationContactTarget.update",
  "value": {
    "returns": {
      "ownership": "owned"
    },
    "params": {
      "frame": {
        "condition": "Required and validated only while a platform lock remains active; otherwise ignored."
      }
    }
  }
}
*/
// @pdg-contract {"name":"AnimationContactTarget.getState","value":{"returns":{"ownership":"owned"}}}
// @pdg-contract {"name":"AnimationSpringTarget.update","value":{"returns":{"ownership":"owned"}}}
// @pdg-contract {"name":"AnimationSpringTarget.getState","value":{"returns":{"ownership":"owned"}}}
// @pdg-member {"name":"pdg.argv","type":"string[]"}
// @pdg-member {"name":"pdg.SharedSurface","type":"boolean","readonly":true}
// @pdg-member {"name":"pdg.CopyPixels","type":"boolean","readonly":true}
/* @pdg-member
{
  "name": "AnimationContactTarget.update",
  "type": "function",
  "instance": true,
  "brief": "update a contact lock or fade its influence",
  "returns": "object AnimationContactState",
  "params": [
    {
      "name": "deltaSeconds",
      "type": "number"
    },
    {
      "name": "contactActive",
      "type": "boolean"
    },
    {
      "name": "withinReach",
      "type": "boolean"
    },
    {
      "name": "support",
      "type": "number",
      "optional": true,
      "default_value": "0"
    },
    {
      "name": "frame",
      "type": "object AnimationTransform",
      "optional": true,
      "default_value": "undefined"
    },
    {
      "name": "releaseSeconds",
      "type": "number",
      "optional": true,
      "default_value": "0"
    }
  ]
}
*/
// @pdg-member {"name":"AnimationContactTarget.release","type":"function","brief":"release a contact with an optional fade","params":[{"name":"fadeSeconds","type":"number","optional":true,"default_value":"0"}],"instance":true}
/* @pdg-member
{
  "name": "AnimationContactTarget.lockPlatform",
  "type": "function",
  "instance": true,
  "brief": "lock a contact to a moving platform",
  "params": [
    {
      "name": "x",
      "type": "number"
    },
    {
      "name": "y",
      "type": "number"
    },
    {
      "name": "support",
      "type": "number"
    },
    {
      "name": "frame",
      "type": "object AnimationTransform"
    }
  ]
}
*/
// @pdg-member {"name":"AnimationContactTarget.lockWorld","type":"function","brief":"lock a contact in world coordinates","params":[{"name":"x","type":"number"},{"name":"y","type":"number"}],"instance":true}
// @pdg-member {"name":"AnimationContactTarget.getState","type":"function","brief":"copy contact position and influence","returns":"object AnimationContactState","params":[],"instance":true}
/* @pdg-member
{
  "name": "AnimationSpringTarget.update",
  "type": "function",
  "instance": true,
  "brief": "advance the spring toward a target",
  "returns": "object AnimationSpringState",
  "params": [
    {
      "name": "targetX",
      "type": "number"
    },
    {
      "name": "targetY",
      "type": "number"
    },
    {
      "name": "deltaSeconds",
      "type": "number"
    }
  ]
}
*/
// @pdg-member {"name":"AnimationSpringTarget.setState","type":"function","brief":"replace spring position and velocity","params":[{"name":"state","type":"object AnimationSpringState"}],"instance":true}
// @pdg-member {"name":"AnimationSpringTarget.getState","type":"function","brief":"copy spring position and velocity","returns":"object AnimationSpringState","params":[],"instance":true}
// pdg.js
//
// main include file for Javascript version of PDG
//
// Written by Ed Zavada, 2012
// Copyright (c) 2012, Dream Rock Studios, LLC
//
// Permission is hereby granted, free of charge, to any person obtaining a
// copy of this software and associated documentation files (the
// "Software"), to deal in the Software without restriction, including
// without limitation the rights to use, copy, modify, merge, publish,
// distribute, sublicense, and/or sell copies of the Software, and to permit
// persons to whom the Software is furnished to do so, subject to the
// following conditions:
//
// The above copyright notice and this permission notice shall be included
// in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
// OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
// MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
// NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
// DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
// OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
// USE OR OTHER DEALINGS IN THE SOFTWARE.
//
// -----------------------------------------------

// Set up debug logging
_debug_log = function() {};
if (typeof process === 'object' && process.env && process.env.NODE_DEBUG && /pdg/.test(process.env.NODE_DEBUG)) {
  _debug_log = function(x) {
    console.error(x);
  };
}
_debug_log('[PDG] pdg.js: Module loaded');

var bindings;
var coordinates;
var embedded_pdg = (typeof process == "object") && (typeof process.pdg == "object");
var jsc = (typeof process == "object") && (typeof process.versions['jsc'] != "undefined");
var inbrowser = (typeof document != "undefined");
var netclient;
var netconnection;
var netserver;
var color;
var Module;

//console.log('[PDG] pdg.js: Starting - process.pdg available?', !!process.pdg);
//console.log('[PDG] pdg.js: process.pdg object identity:', process.pdg ? (void 0) : 'undefined');

if (embedded_pdg || jsc) {
	// special case for pdg embedded directly into custom standalone application
	// unfortunately, since we are using a linked binding, we can't use require here
	// for actual node.js modules.
	_debug_log('[PDG] pdg.js: Using embedded process.pdg');
	bindings = process.pdg;
	//console.log('[PDG] pdg.js: bindings === process.pdg?', bindings === process.pdg);
	require('dump');
	coordinates = require('coordinates');
	_debug_log('[PDG] pdg.js: Coordinates module loaded: ' + typeof coordinates);
	_debug_log('[PDG] pdg.js: coordinates.Quad: ' + typeof coordinates.Quad);
	color = require('color');
	_debug_log('[PDG] pdg.js: Color module loaded: ' + typeof color);
	_debug_log('[PDG] pdg.js: color.Color: ' + typeof color.Color);
    netconnection = require('netconnection');
    netclient = require('netclient');
    if (!jsc) netserver = require('netserver');
	// DON'T delete process.pdg - we want to keep using it as our single source of truth
	Module = global.module; // || publicRequire('module');
} else if (inbrowser) {

    // running in a browser via emscripten
    // everything is crammed into a single binding called pdg_bind

    bindings = pdg_bind;
    netconnection = require('netconnection');
    netclient = require('netclient');
    coordinates = require('coordinates');
    color = require('color');

    // dump.js installs console.dump from our simulated file system.
    require('dump');
	Module = require('module');
} else {
	// normal case, for pdg as a node JS add-on
	_debug_log('[PDG] pdg.js: Using normal node.js add-on approach');
	bindings = require('../build/Release/pdg');
	require('./dump');
	coordinates = require('./coordinates');
	color = require('./color');
	netconnection = require('./netconnection');
	netclient = require('./netclient');
	netserver = require('./netserver');
	Module = require('module');
}
_debug_log('[PDG] pdg.js: modules require complete');

// Browser builds provide a minimal process shim; initialize their shared
// binding namespace after environment detection so they are not mistaken
// for an embedded native runtime.
if (inbrowser) {
    process.pdg = bindings;
} else {
    process.pdg = process.pdg || {};
}

// Use process.pdg as our single source of truth
_debug_log('[PDG] pdg.js: process.pdg has getResourceManager? ' + typeof bindings.getResourceManager);

// Make sure process.pdg has all the bindings
if (bindings !== process.pdg) {
    _debug_log('[PDG] pdg.js: bindings !== process.pdg, copying properties');
    for (var key in bindings) {
        if (bindings.hasOwnProperty(key)) {
            process.pdg[key] = bindings[key];
        }
    }
} else {
    _debug_log('[PDG] pdg.js: bindings === process.pdg, no copying needed');
}

// Set global pdg to point to process.pdg
global.pdg = process.pdg;
_debug_log('[PDG] pdg.js: Set global.pdg to process.pdg');
_debug_log('[PDG] pdg.js: global.pdg === process.pdg? ' + (global.pdg === process.pdg));

// For debugging
bindings._debug_log = _debug_log;

// setup class hierarchy
bindings.EventManager.superclass = bindings.EventEmitter;
if (typeof bindings.Sound != "undefined") {  // might be non-gui build
	bindings.Sound.superclass = bindings.EventEmitter;
}
bindings.EventManager.superclass = bindings.EventEmitter;
bindings.TimerManager.superclass = bindings.EventEmitter;
if (bindings.Particle) bindings.Particle.superclass = [bindings.Animated, bindings.EventEmitter];
if (bindings.ParticleEmitter) bindings.ParticleEmitter.superclass = bindings.Animated;
if (bindings.SoundEmitter) bindings.SoundEmitter.superclass = [bindings.Animated,bindings.EventEmitter];
if (bindings.SoundGroup) bindings.SoundGroup.superclass = [bindings.Animated,bindings.EventEmitter];
bindings.Sprite.superclass = new Array( bindings.Animated, bindings.EventEmitter, bindings.ISerializable );
bindings.SpriteLayer.superclass = new Array( bindings.EventEmitter, bindings.ISerializable );
if (bindings._defineAnimationScript) {
// @pdg-contract {"name":"Animated.defineScript","value":{"returns":{"type":"object AnimationScript","ownership":"library"}}}
// @pdg-member {"name":"Animated.defineScript","type":"function","native":false,"static":true,"brief":"create a library-owned named animation recorder","returns":"object AnimationScript","params":[{"name":"name","type":"string"}]}
    bindings.Animated.defineScript = function(name) { return bindings._defineAnimationScript(name); };
// @pdg-member {"name":"Animated.deleteScript","type":"function","native":false,"static":true,"brief":"remove a named definition; running copies continue","returns":"boolean","params":[{"name":"name","type":"string"}]}
    bindings.Animated.deleteScript = function(name) { return bindings._deleteAnimationScript(name); };
    for (const className of ['AnimationScript','Camera','Sprite','Bone','IKTarget','Part','Particle','ParticleEmitter','AnimatedAttributes','Troupe']) {
        if (bindings[className]) {
            bindings[className].defineScript = bindings.Animated.defineScript;
            bindings[className].deleteScript = bindings.Animated.deleteScript;
        }
    }
    bindings.AnimationScript.superclass = bindings.Animated;
}
if (bindings.Camera) bindings.Camera.superclass = [bindings.Animated, bindings.EventEmitter];
if (bindings.Bone) bindings.Bone.superclass = bindings.Animated;

bindings.TileLayer.superclass = bindings.SpriteLayer;
bindings.ImageStrip.superclass = bindings.Image;


// @pdg-member {"name":"pdg.running","type":"boolean"}
bindings.running = false;
// @pdg-member {"name":"pdg.quitting","type":"boolean"}
bindings.quitting = false;

// Add a flag to track when pdg.run() is actively running
bindings._pdgRunLoopActive = false;
var performanceRunChannel = null;

// @pdg-member {"name":"pdg.quit","type":"function","brief":"","params":[],"native_binding":{"adapter":"pdg.quit","browser":{"generate":true},"binding_name":"_quit"}}
bindings.quit = function() {
	pdg._debug_log("bindings.quit");
	bindings.quitting = true;
	// Clear the run loop active flag when quitting
	bindings._pdgRunLoopActive = false;
}

// @pdg-member {"name":"pdg.run","type":"function","brief":"","params":[]}
bindings.run = function() {
	if (!bindings.running) {
		bindings.__run();
	}
	bindings.running = true;
	// Set the run loop active flag
	bindings._pdgRunLoopActive = true;
}

bindings.__run = function() {
	if (!bindings.quitting && !bindings._isQuitting() ) {
		bindings.idle();
		if (inbrowser) {
			if (process.env.PDG_PERF_UNCAPPED === '1' && typeof MessageChannel === 'function') {
				// Quick benchmarks must not inherit the browser's nested-timer delay.
				// Yield between frames so input, painting and browser controls still run.
				if (!performanceRunChannel) {
					performanceRunChannel = new MessageChannel();
					performanceRunChannel.port1.onmessage = bindings.__run;
				}
				performanceRunChannel.port2.postMessage(null);
			} else {
				setTimeout(bindings.__run, 0);
			}
		} else {
			setImmediate(bindings.__run);
		}
	} else {
		if (performanceRunChannel) {
			performanceRunChannel.port1.close();
			performanceRunChannel.port2.close();
			performanceRunChannel = null;
		}
		bindings._quit();
		// Clear the run loop active flag when stopping
		bindings._pdgRunLoopActive = false;
		if (!inbrowser) {
			process.nextTick(process.exit);
		}
	}
}

// @pdg-member {"name":"pdg.idle","type":"function","brief":"","params":[],"native_binding":{"adapter":"pdg.idle","browser":{"generate":true},"binding_name":"_idle"}}
bindings.idle = function() {
//	pdg._debug_log("bindings.idle");
	bindings._idle();
}

if (!jsc && !inbrowser) {

    // debugger support
    var _debuggerRunning = false;
    //var exec = require('child_process').exec;
	//var path = require('path');

// @pdg-member {"name":"pdg.openDebugger","type":"function","brief":"start node-inspector and open a debugger window in your browser","params":[],"scope":"host","runtimes":["native","node"]}
    bindings.openDebugger = function() {
		var exec = require('child_process').exec;
		var path = require('path');
        if (!_debuggerRunning) {
            _debuggerRunning = true;
            process._debugProcess(process.pid);
            var child = exec('node-inspector --web-port=5859',
			  function (error, stdout, stderr) {
				pdg._debug_log('stdout: ' + stdout);
				pdg._debug_log('stderr: ' + stderr);
				if (error !== null) {
				  console.error('exec error: ' + error);
				}
				_debuggerRunning = false;
			  });
            var dir = path.dirname(process.execPath);
            var openCmd = 'open ';
            if (process.platform == 'win32') {
                openCmd = 'start ';
            }
            var openChild = exec(openCmd + path.join(dir, 'debug.html'),
			  function (error, stdout, stderr) {
				pdg._debug_log('stdout: ' + stdout);
				pdg._debug_log('stderr: ' + stderr);
				if (error !== null) {
				  console.error('exec error: ' + error);
				}
			  });
        }
    }

    bindings._commandPort = 0;

    // console support
// @pdg-member {"name":"pdg.openConsole","type":"function","brief":"open a pdg console window","params":[],"scope":"host","runtimes":["native","node"]}
    bindings.openConsole = function() {
		var exec = require('child_process').exec;
		var path = require('path');

        if (!bindings._commandPort) {
        	bindings.openCommandPort();
        }
		var dir = path.dirname(process.execPath);
		var pdg_dir = process.env['PDG_ROOT'];
		if (pdg_dir) {
			pdg_dir = path.join(pdg_dir, 'tools');
		}
		var repl_script;
		if (pdg_dir) {
			repl_script = path.join(pdg_dir, 'repl');
		}
		var nodeCmd = path.join(pdg_dir, 'node');
		nodeCmd += ' ' + repl_script + ' ' + bindings._commandPort;
		var openCmd;
		if (process.platform == 'darwin') {
			openCmd = 'osascript -e \'tell app "Terminal" to do script "'+nodeCmd+'"\'';
		} else if (process.platform == 'win32') {
			openCmd = 'start '+nodeCmd;
		} else {
			openCmd = 'xterm '+nodeCmd;
		}
		var openChild = exec(openCmd,
		  function (error, stdout, stderr) {
			pdg._debug_log('stdout: ' + stdout);
			pdg._debug_log('stderr: ' + stderr);
			if (error !== null) {
			  console.error('exec error: ' + error);
			}
		  });
    }

    // net/stream stuff not working on JSC yet
// @pdg-member {"name":"pdg.openCommandPort","type":"function","brief":"start a REPL server on a TCP port","params":[{"name":"port","type":"number int","optional":true,"default_value":"5757"}],"scope":"host","runtimes":["native","node"]}
	bindings.openCommandPort = function (port) {

		if (typeof(port) == 'undefined') {
			port = 5757;
		}

		var opts = { prompt: 'pdg '+process.versions['pdg']+'> ', useGlobal: true, ignoreUndefined: true, terminal: true};
		var repl = require('net-repl');
		var srv = repl.createServer(opts).listen(port);
		// TODO: emit pdg welcome; expose same globals as running pdg to repl
		bindings._commandPort = port;
	}
} // end !jsc && !inbrowser

if (!inbrowser) {

// save the original version of require
bindings._base_require = require;

// The standalone JSC runtime loads the application's main script from the
// bundle after pdg.js has initialized. Compile that source through the JSC
// CommonJS module implementation so relative require() calls keep working.
if (jsc) {
	var JSCModule = bindings._base_require('module');

	bindings._loadScript = function(contents, file) {
		var loadedModule = new JSCModule(file, module);
		JSCModule._cache[file] = loadedModule;
		loadedModule.require = bindings._custom_require;
		try {
			loadedModule._compile(contents, file);
			if (file === 'main.js') {
				process.mainModule = loadedModule;
				loadedModule.id = '.';
			}
		} catch (error) {
			delete JSCModule._cache[file];
			throw error;
		}
		return loadedModule.exports;
	};

	bindings._custom_require = function(file) {
		var extensionIndex = file.lastIndexOf('.');
		var extension = extensionIndex >= 0 ? file.substring(extensionIndex) : '';
		var resourceManager = bindings.getResourceManager();
		var scriptSize = resourceManager.getResourceSize(file);
		if ((extension === '.js' || extension === '.jsi') && scriptSize > 0) {
			var cachedModule = JSCModule._cache[file];
			if (cachedModule) return cachedModule.exports;
			return bindings._loadScript(decodeURIComponent(Array.prototype.map.call(resourceManager.getResource(file), function(byte) {
                return "%" + byte.toString(16).padStart(2, "0");
            }).join("")), file);
		}

		var relativeModule = new JSCModule(file, module);
		try {
			return relativeModule.require(file);
		} catch (error) {
			return relativeModule.require('./' + file);
		}
	};
}

}  // end !inbrowser


console.binaryDump = function(buf, len, bytesPerLine) {
	var dumpStr;
	if (typeof bytesPerLine == "undefined") {
		dumpStr = bindings.getLogManager().binaryDump(buf, len);
	} else {
		dumpStr = bindings.getLogManager().binaryDump(buf, len, bytesPerLine);
	}
	console.log(dumpStr);
}

if (inbrowser && typeof bindings.LogManager !== "undefined" &&
        typeof bindings.LogManager.prototype.binaryDump !== "function") {
    bindings.LogManager.prototype.binaryDump = function(buf, len, bytesPerLine) {
        if (buf instanceof bindings.MemBlock) buf = buf.getData();
        if (!(buf instanceof Uint8Array)) throw new TypeError("binaryDump requires Uint8Array or MemBlock");
        bytesPerLine = bytesPerLine === undefined ? 20 : bytesPerLine;
        if (!Number.isInteger(bytesPerLine) || bytesPerLine <= 0) throw new RangeError("invalid bytesPerLine");
        len = len === undefined || len === 0 ? buf.length : len;
        if (!Number.isInteger(len) || len < 0 || len > buf.length) throw new RangeError("invalid length");
        var lines = [];
        for (var offset = 0; offset < len; offset += bytesPerLine) {
            var bytes = [];
            for (var i = offset; i < Math.min(offset + bytesPerLine, len); ++i) {
                bytes.push(buf[i].toString(16).padStart(2, "0"));
            }
            lines.push(offset.toString(16).padStart(6, "0") + ": " + bytes.join(" "));
        }
        return lines.join("\n");
    };
}

// basic coordinates - add to process.pdg
bindings.Point = coordinates.Point;
bindings.Offset = coordinates.Offset;
bindings.Vector = coordinates.Vector;
bindings.Rect = coordinates.Rect;
bindings.Quad = coordinates.Quad;
bindings.RotatedRect = coordinates.RotatedRect;

// @pdg-member {"name":"pdg.lftTop","type":"number","readonly":true}
bindings.lftTop = coordinates.lftTop;
// @pdg-member {"name":"pdg.rgtTop","type":"number","readonly":true}
bindings.rgtTop = coordinates.rgtTop;
// @pdg-member {"name":"pdg.rgtBot","type":"number","readonly":true}
bindings.rgtBot = coordinates.rgtBot;
// @pdg-member {"name":"pdg.lftBot","type":"number","readonly":true}
bindings.lftBot = coordinates.lftBot;
Object.defineProperty(bindings, 'lftTop', { writable: false });
Object.defineProperty(bindings, 'rgtTop', { writable: false });
Object.defineProperty(bindings, 'rgtBot', { writable: false });
Object.defineProperty(bindings, 'lftBot', { writable: false });

// color
bindings.Color = color.Color;

// Type-level IDL rules supply public values and borrowed argument views before
// browser adapters and mixins capture these methods. Policies are finalized below.
var browserGeneratedBindings = inbrowser ? require('pdg_em_generated') : null;
if(inbrowser)require('pdg_em_runtime').setPrivateBindingLookup(privateBindingMethod);
if (inbrowser) browserGeneratedBindings.installReturns(bindings);

if (!inbrowser) {

// save off the pdg items that are pure JavaScript so they
// can be assigned as prototypes for newly created Javascript Objects when necessary
process._pdgScriptClasses = [];
process._pdgScriptClasses['Color'] = (new color.Color).__proto__;
process._pdgScriptClasses['Offset'] = (new coordinates.Offset).__proto__;
process._pdgScriptClasses['Point'] = (new coordinates.Point).__proto__;
process._pdgScriptClasses['Vector'] = (new coordinates.Vector).__proto__;
process._pdgScriptClasses['Rect'] = (new coordinates.Rect).__proto__;
process._pdgScriptClasses['Quad'] = (new coordinates.Quad).__proto__;
process._pdgScriptClasses['RotatedRect'] = (new coordinates.RotatedRect).__proto__;
process._pdgScriptClasses['MemBlock'] = bindings.MemBlock.prototype;

} // !inbrowser


bindings._getRotatedRectConstructorSignature = function() {
    return bindings.describeInterface("RotatedRect", "RotatedRect");
}

bindings._getRotatedRectConstructorSignature = function() {
    return bindings.describeInterface("RotatedRect", "RotatedRect");
}

bindings._getQuadConstructorSignature = function() {
    return bindings.describeInterface("Quad", "Quad");
}

bindings._getRectConstructorSignature = function() {
    return bindings.describeInterface("Rect", "Rect");
}

bindings._getOffsetConstructorSignature = function() {
    return bindings.describeInterface("Offset", "Offset");
}

bindings._getPointConstructorSignature = function() {
    return bindings.describeInterface("Point", "Point");
}

bindings._getVectorConstructorSignature = function() {
    return bindings.describeInterface("Vector", "Vector");
}

bindings._getColorConstructorSignature = function() {
    return bindings.describeInterface("Color", "Color");
}

bindings._getNetConnectionConstructorSignature = function() {
    return bindings.describeInterface("NetConnection", "NetConnection");
}

bindings._getNetClientConstructorSignature = function() {
    return bindings.describeInterface("NetClient", "NetClient");
}

bindings._getNetServerConstructorSignature = function() {
    return bindings.describeInterface("NetServer", "NetServer");
}

// network

if (!jsc && !inbrowser) {

	bindings.NetConnection = netconnection.NetConnection;
	bindings.NetClient = netclient.NetClient;
	bindings.NetServer = netserver.NetServer;

	process._pdgScriptClasses['NetConnection'] = (new netconnection.NetConnection).__proto__;
	process._pdgScriptClasses['NetClient'] = (new netclient.NetClient).__proto__;
	process._pdgScriptClasses['NetServer'] = (new netserver.NetServer).__proto__;


	bindings.openCommandPort = bindings.openCommandPort;
// @pdg-member {"name":"pdg.hasNetwork","type":"boolean"}
	bindings.hasNetwork = true;
} else if (inbrowser || jsc) {
    bindings.NetConnection = netconnection.NetConnection;
    bindings.NetClient = netclient.NetClient;
    bindings.hasNetwork = true;
} else {
    bindings.hasNetwork = false;
}
// @pdg-member {"name":"pdg.hasNetworkClient","type":"boolean"}
bindings.hasNetworkClient = !!bindings.NetClient;
// @pdg-member {"name":"pdg.hasNetworkServer","type":"boolean"}
bindings.hasNetworkServer = !!bindings.NetServer;

var _nativeGetFileManager = bindings.getFileManager;
var _nativeGetEventManager = bindings.getEventManager;
var _nativeGetTimerManager = bindings.getTimerManager;
var _nativeGetResourceManager = bindings.getResourceManager;
var _nativeGetConfigManager = bindings.getConfigManager;
var _nativeGetLogManager = bindings.getLogManager;

// @pdg-member {"name":"pdg.fs","type":"object FileManager"}
bindings.fs = _nativeGetFileManager();
// @pdg-member {"name":"pdg.evt","type":"object EventManager"}
bindings.evt = _nativeGetEventManager();
// @pdg-member {"name":"pdg.tm","type":"object TimerManager"}
bindings.tm = _nativeGetTimerManager();
// @pdg-member {"name":"pdg.res","type":"object ResourceManager"}
bindings.res = _nativeGetResourceManager();
// @pdg-member {"name":"pdg.cfg","type":"object ConfigManager"}
bindings.cfg = _nativeGetConfigManager();
// @pdg-member {"name":"pdg.lm","type":"object LogManager"}
bindings.lm = _nativeGetLogManager();

// Embind creates a fresh JavaScript handle each time a singleton pointer is
// returned. Preserve the public API's singleton identity by returning the
// canonical handles initialized above.
function singletonGetter(nativeGetter, singleton) {
	var getter = function() {
		// Native functions return their documentation signature when probed with
		// a single null argument. Preserve that behavior through this wrapper.
		if (arguments.length === 1 && arguments[0] === null) {
			return nativeGetter.call(bindings, null);
		}
		return singleton;
	};
	getter._pdgNativeWrapper = true;
	return getter;
}

bindings.getFileManager = singletonGetter(_nativeGetFileManager, bindings.fs);
bindings.getEventManager = singletonGetter(_nativeGetEventManager, bindings.evt);
bindings.getTimerManager = singletonGetter(_nativeGetTimerManager, bindings.tm);
bindings.getResourceManager = singletonGetter(_nativeGetResourceManager, bindings.res);
bindings.getConfigManager = singletonGetter(_nativeGetConfigManager, bindings.cfg);
bindings.getLogManager = singletonGetter(_nativeGetLogManager, bindings.lm);


if (inbrowser && typeof bindings.Spline !== "undefined") {
    var NativeSpline = bindings.Spline;


    bindings.Spline = function Spline(type) {
        return new NativeSpline(typeof type === "undefined" ? bindings.spline_CubicBezier : type);
    };
    bindings.Spline.prototype = NativeSpline.prototype;
}

if (inbrowser && typeof bindings.Polygon !== "undefined") {
    var NativePolygon = bindings.Polygon;

    var nativePolygonAddSpline = NativePolygon.prototype.addSpline;

    bindings.Polygon = function Polygon() {
        var polygon = new NativePolygon();
        var points = (arguments.length === 1 && Array.isArray(arguments[0]))
            ? arguments[0] : Array.prototype.slice.call(arguments);
        for (var i = 0; i < points.length; i++) polygon.insertPoint(i,points[i]);
        return polygon;
    };
    bindings.Polygon.prototype = NativePolygon.prototype;
    NativePolygon.prototype.addSpline = function(spline, step) {
        return nativePolygonAddSpline.call(this, spline, typeof step === "undefined" ? 0.01 : step);
    };
    NativePolygon.prototype.moveTo = function(first, second) {
        return arguments.length === 1 ? this._moveToPoint(first) : this._moveToXY(first, second);
    };
    NativePolygon.prototype.center = function(target) {
        return typeof target.left === "number" ? this._centerRect(target) : this._centerPoint(target);
    };
}

if (inbrowser && typeof bindings.Animated !== "undefined") {
    (function(Animated) {
        const proto = Animated.prototype;
        function finite(value) {
            if (typeof value !== "number" || !Number.isFinite(value)) throw new TypeError("Expected a finite number");
            return value;
        }
        function xy(value, y) {
            if (typeof value === "number") return { x: finite(value), y: finite(y) };
            if (!value) throw new TypeError("Expected a coordinate value");
            return { x: finite(Array.isArray(value) ? value[0] : value.x), y: finite(Array.isArray(value) ? value[1] : value.y) };
        }
        function chain(self, method, args) { self[method].apply(self, args); return self; }
        function timing(value) {
            finite(value);
            if (value < 0) throw new RangeError("Duration must be nonnegative seconds");
            return value;
        }
        function easing(value, fallback) {
            if (value === undefined) return fallback;
            if (!Number.isInteger(value)) throw new TypeError("Expected an easing constant");
            return value;
        }
        function vectorMethod(name, timed, optional, rate) {
            proto[name] = function(...args) {
                const count = typeof args[0] === "number" ? 2 : 1;
                const value = xy(args[0], args[1]);
                if (!timed || (optional && args.length === count)) {
                    if (args.length !== count) throw new TypeError("Immediate setters do not accept a duration");
                    return chain(this, "_" + name, name === "setSize" ? [value.x, value.y] : [value]);
                }
                return chain(this, "_" + name + (optional ? "Timed" : ""),
                    [value, timing(args[count]), easing(args[count + 1], rate ? bindings.linearTween : bindings.easeInOutQuad)]);
            };
        }
        function numberMethod(name, count, timed, optional, rate, rotation) {
            proto[name] = function(...args) {
                const values = Array.from({ length: count }, (_, i) => finite(args[i]));
                if (!timed || (optional && args.length === count)) {
                    if (args.length !== count) throw new TypeError("Immediate setters do not accept a duration");
                    return chain(this, "_" + name, values);
                }
                values.push(timing(args[count]), easing(args[count + 1], rate ? bindings.linearTween : bindings.easeInOutQuad));
                if (rotation) {
                    const direction = args[count + 2] === undefined ? bindings.rotationDirection_AsSpecified : args[count + 2];
                    if (!Number.isInteger(direction) || direction < 0 || direction > 3) throw new TypeError("Invalid rotation direction constant");
                    values.push(direction);
                }
                return chain(this, "_" + name + (optional ? "Timed" : ""), values);
            };
        }
        vectorMethod("setLocation", false);
        vectorMethod("setSize", false);
        vectorMethod("setMovement", false);
        vectorMethod("setCenterOffset", false);
        vectorMethod("moveTo", true, true, false);
        vectorMethod("moveBy", true, true, false);
        vectorMethod("changeMovementTo", true, false, true);
        vectorMethod("changeMovementBy", true, false, true);
        vectorMethod("changeCenterOffsetTo", true, false, false);
        vectorMethod("changeCenterOffsetBy", true, false, false);
        numberMethod("setWidth", 1, false);
        numberMethod("setHeight", 1, false);
        numberMethod("setRotation", 1, false);
        numberMethod("setSpin", 1, false);
        numberMethod("setGrowing", 1, false);
        numberMethod("setStretching", 2, false);
        numberMethod("grow", 1, true, true, false, false);
        numberMethod("rotateTo", 1, true, true, false, true);
        numberMethod("rotateBy", 1, true, true, false, true);
        numberMethod("changeSpinTo", 1, true, false, true, false);
        numberMethod("changeSpinBy", 1, true, false, true, false);
        numberMethod("changeGrowingTo", 1, true, false, true, false);
        numberMethod("changeGrowingBy", 1, true, false, true, false);
        numberMethod("stretch", 2, true, true, false, false);
        numberMethod("resizeTo", 2, true, false, false, false);
        numberMethod("resizeBy", 2, true, true, false, false);
        numberMethod("changeScaleTo", 2, true, false, false, false);
        numberMethod("changeScaleBy", 2, true, false, false, false);
        numberMethod("changeStretchingTo", 2, true, false, true, false);
        numberMethod("changeStretchingBy", 2, true, false, true, false);
        proto.setScale = function(x, y = x) { return chain(this, "_setScale", [finite(x), finite(y)]); };
        proto.setFlipX = function(flip) { return chain(this, "_setFlipX", [flip]); };
        proto.setFlipY = function(flip) { return chain(this, "_setFlipY", [flip]); };
        proto.wait = function(seconds) { return chain(this, "_wait", [timing(seconds)]); };
    })(bindings.Animated);
}

Object.defineProperties(bindings, {
    CopyPixels: {value: true, enumerable: true, writable: false, configurable: false},
    SharedSurface: {value: false, enumerable: true, writable: false, configurable: false}
});

if (bindings.Image) {
    (function(NativeImage) {
        function Image(source, copyPixels = bindings.CopyPixels) {
            if (!new.target) throw new TypeError("Image requires new");
            var image;
            if (bindings.Port && source instanceof bindings.Port) {
                if (arguments.length > 2) throw new TypeError("Expected a Port and optional copyPixels flag");
                if (typeof copyPixels !== 'boolean') throw new TypeError("copyPixels must be a boolean");
                image = inbrowser ? NativeImage._createImageFromOffscreenPort(source, copyPixels) :
                    bindings.gfx._createImageFromOffscreenPort(source, copyPixels);
                if (!image) throw new Error("Image requires an open offscreen Port");
            } else {
                // Preserve filename construction and the native null introspection sentinel.
                image = Reflect.construct(NativeImage, Array.prototype.slice.call(arguments));
            }
            if (new.target !== Image) Object.setPrototypeOf(image, new.target.prototype);
            return image;
        }
        // Native images and ImageStrips keep their existing prototypes/instanceof behavior.
        Image.prototype = NativeImage.prototype;
        Object.setPrototypeOf(Image, NativeImage);
        bindings.Image = Image;
    })(bindings.Image);
}

if (inbrowser && typeof bindings.Image !== "undefined") {
    (function(Image) {
        var proto = Image.prototype;

        function pointValue(first, second) {
            if (first === null || typeof first === "undefined") throw new TypeError("Expected a Point or numeric coordinates");
            if (typeof first === "number") return { x: first, y: second };
            return { x: first.x, y: first.y };
        }


        proto.getImageBounds = function(point) {
            var bounds = arguments.length === 0
                ? this._getImageBounds()
                : this._getImageBoundsAt(pointValue(point));
            return new bindings.Rect(bounds);
        };
        proto.getSubsection = function(section) {
            var rect = (section && typeof section.getBounds === "function")
                ? section.getBounds() : section;
            return this._getSubsection(rect);
        };
        proto.setTransparentColor = function(value) {
            this._setTransparentColor(value);
            return this;
        };
        proto.setOpacity = function(value) {
            var opacity = Number(value);
            if (!isFinite(opacity)) opacity = 0;
            if (opacity <= 1) opacity = Math.floor(255 * opacity);
            opacity = Math.max(0, Math.min(255, Math.round(opacity)));
            this._setOpacity(opacity);
            return this;
        };
        proto.getOpacity = function() {
            return this._getOpacity() / 255;
        };
        proto.getAlphaValue = function(first, second) {
            var point = pointValue(first, second);
            return this._getAlphaValue(point.x || 0, point.y || 0);
        };
        var nativeGetPixel = proto.getPixel;
        proto.getPixel = function(first, second) {
            var point = pointValue(first, second);
            return nativeGetPixel.call(this, point.x || 0, point.y || 0);
        };
    })(bindings.Image);
}


if (inbrowser && typeof bindings.ImageStrip !== "undefined") {
    bindings.ImageStrip.prototype.setFrameWidth = function(width) {
        this._setFrameWidth(width);
        return this;
    };
    bindings.ImageStrip.prototype.setNumFrames = function(count) {
        this._setNumFrames(count);
        return this;
    };
}

if (inbrowser && typeof bindings.Attributes !== "undefined") {
    (function(proto) {
        function chain(self, nativeName, args) {
            self[nativeName].apply(self, args);
            return self;
        }
        function point(value) {
            if (value === null || typeof value === "undefined") return { x: 0, y: 0 };
            return { x: value.x, y: value.y };
        }
        function nativeColor(value) {
            var converted = typeof value === "string" || typeof value === "number"
                ? new bindings.Color(value) : value;
            return {
                red: converted.red,
                green: converted.green,
                blue: converted.blue,
                alpha: converted.alpha
            };
        }

        proto.lineColor = function(value) { return chain(this, "_lineColor", [nativeColor(value)]); };
        proto.lineThickness = function(value) { return chain(this, "_lineThickness", [value]); };
        proto.lineOpacity = function(value) { return chain(this, "_lineOpacity", [value]); };
        proto.lineStyle = function(value) { return chain(this, "_lineStyle", [value]); };
        proto.fillColor = function(value) { return chain(this, "_fillColor", [nativeColor(value)]); };
        proto.fillOpacity = function(value) { return chain(this, "_fillOpacity", [value]); };
        proto.fillGradient = function(start, startColor, end, endColor) {
            return chain(this, "_fillGradient", [point(start), nativeColor(startColor), point(end), nativeColor(endColor)]);
        };
        proto.fillRadialGradient = function(center, centerColor, radius, endColor) {
            return chain(this, "_fillRadialGradient", [point(center), nativeColor(centerColor), radius, nativeColor(endColor)]);
        };
        proto.texture = function(value) { return chain(this, "_texture", [value]); };
        proto.fitType = function(value) { return chain(this, "_fitType", [value]); };
        proto.font = function(value) { return chain(this,"_font",[value]); };
        proto.withAppearance = function(overrides, textOnly) { return this._withAppearance(browserAttributes(overrides), !!textOnly); };
        proto.clipOverflow = function(value) { return chain(this, "_clipOverflow", [value]); };
        proto.roundedCorners = function(value) { return chain(this, "_roundedCorners", [value]); };
        proto.translation = function(value) { return chain(this, "_translation", [point(value)]); };
        proto.rotation = function(radians, center) { return chain(this, "_rotation", [radians, point(center)]); };
        proto.scale = function(xFactor, yFactor, center) {
            if (typeof yFactor !== "number") {
                center = yFactor;
                yFactor = xFactor;
            }
            return chain(this, "_scale", [xFactor, yFactor, point(center)]);
        };
        proto.skew = function(xSkew, ySkew, center) {
            return chain(this, "_skew", [xSkew, ySkew, point(center)]);
        };
        proto.transform = function(matrix) {
            if (!Array.isArray(matrix) || matrix.length !== 9 || matrix.some(function(value) {
                return typeof value !== "number";
            })) {
                throw new TypeError("Attributes.transform requires an array of 9 numbers");
            }
            return chain(this, "_transform", [matrix]);
        };
        proto.setTransform = function(matrix) { return chain(this, "_setTransform", [matrix]); };
        proto.blendMode = function(value) { return chain(this, "_blendMode", [value]); };
        proto.textSize = function(value) { return chain(this, "_textSize", [value]); };
        proto.textStyle = function(value) { return chain(this, "_textStyle", [value]); };
        proto.frame = function(value) { return chain(this, "_frame", [value]); };
        proto.subsection = function(value) { return chain(this, "_subsection", [value]); };
        proto.sphereRotation = function(value) { return chain(this, "_sphereRotation", [value]); };
        proto.polarOffset = function(value) { return chain(this, "_polarOffset", [point(value)]); };
        proto.lightOffset = function(value) { return chain(this, "_lightOffset", [point(value)]); };
        proto.ambientLight = function(value) { return chain(this, "_ambientLight", [nativeColor(value)]); };

    })(bindings.Attributes.prototype);
}

// Embind supports one native base: AnimatedAttributes inherits Animated there.
// Attribute calls borrow its adjusted second-base pointer for the duration of
// the call; no copied state and no independently owned Attributes allocation.
function browserAttributes(value) {
    return browserGeneratedBindings.adaptArgument(bindings, 'Attributes', value);
}

if (inbrowser && bindings.AnimatedAttributes) {
    (function(NativeAnimatedAttributes) {
        var proto = Object.create(NativeAnimatedAttributes.prototype);
        function AnimatedAttributes(source) {
            if (!new.target) throw new TypeError("AnimatedAttributes requires new");
            if (arguments.length > 1) throw new TypeError("Expected an optional Attributes snapshot");
            var native = source != null ? new NativeAnimatedAttributes(browserAttributes(source))
                : new NativeAnimatedAttributes();
            // Embind returns a native handle from its constructor. Restore the
            // actual JS subclass (View, Button, etc.) after super() constructs it.
            Object.setPrototypeOf(native, new.target.prototype);
            return native;
        }
        AnimatedAttributes.prototype = proto;
        Object.defineProperty(proto, "constructor", { value: AnimatedAttributes, writable: true, configurable: true });
        Object.setPrototypeOf(AnimatedAttributes, NativeAnimatedAttributes);
        bindings.AnimatedAttributes = AnimatedAttributes;

        Object.getOwnPropertyNames(bindings.Attributes.prototype).forEach(function(name) {
            if (name === "constructor" || name.charAt(0) === "_") return;
            var method = bindings.Attributes.prototype[name];
            if (typeof method !== "function") return;
            proto[name] = function() {
                var attributes = browserAttributes(this);
                var result = method.apply(attributes, arguments);
                return result === attributes ? this : result;
            };
        });

        function finite(value, name) {
            if (typeof value !== "number" || !Number.isFinite(value))
                throw new TypeError(name + " must be a finite number");
            return value;
        }
        function integer(value, name) {
            finite(value, name);
            if (!Number.isInteger(value) || value < -2147483648 || value > 2147483647)
                throw new TypeError(name + " must be an integer");
            return value;
        }
        function seconds(value) {
            finite(value, "duration");
            if (value < 0) throw new RangeError("Duration must be nonnegative seconds");
            return value;
        }
        function easing(value) {
            return value === undefined ? bindings.linearTween : integer(value, "easing");
        }
        function direction(value) {
            return value === undefined ? bindings.rotationDirection_AsSpecified : integer(value, "direction");
        }
        function point(value) { return { x: finite(value.x, "x"), y: finite(value.y, "y") }; }
        function color(value) {
            if (typeof value === "string" || typeof value === "number") value = new bindings.Color(value);
            return { red: finite(value.red, "red"), green: finite(value.green, "green"),
                blue: finite(value.blue, "blue"), alpha: finite(value.alpha, "alpha") };
        }
        function rect(value) {
            return { left: finite(value.left, "left"), top: finite(value.top, "top"),
                right: finite(value.right, "right"), bottom: finite(value.bottom, "bottom") };
        }
        var channels = {
            changeLineColor: color, changeLineThickness: finite, changeLineOpacity: finite,
            changeFillColor: color, changeFillOpacity: finite, changeRoundedCorners: finite, changeTextSize: finite,
            changeSubsection: rect, changePolarOffset: point, changeLightOffset: point, changeAmbientLight: color
        };
        Object.keys(channels).forEach(function(name) {
            proto[name] = function(target, duration, curve) {
                this["_" + name](channels[name](target, name), seconds(duration), easing(curve));
                return this;
            };
        });
        proto.changeSkew = function(x, y, duration, curve) {
            this._changeSkew(finite(x, "x"), finite(y, "y"), seconds(duration), easing(curve));
            return this;
        };
        proto.changeSphereRotation = function(radians, duration, curve, travel) {
            this._changeSphereRotation(finite(radians, "radians"), seconds(duration), easing(curve), direction(travel));
            return this;
        };
        proto.changeFrames = function(first, last, duration, curve) {
            this._changeFrames(integer(first, "first frame"), integer(last, "last frame"), seconds(duration), easing(curve));
            return this;
        };
        proto.changeFillGradient = function(start, startColor, end, endColor, duration, curve) {
            this._changeFillGradient(point(start), color(startColor), point(end), color(endColor), seconds(duration), easing(curve));
            return this;
        };
        proto.changeFillRadialGradient = function(center, centerColor, radius, endColor, duration, curve) {
            this._changeFillRadialGradient(point(center), color(centerColor), finite(radius, "radius"), color(endColor), seconds(duration), easing(curve));
            return this;
        };
        proto.changeTransform = function(matrix, duration, curve) {
            this._changeTransform(matrix, seconds(duration), easing(curve));
            return this;
        };
    })(bindings.AnimatedAttributes);
}

bindings.prepareMorph=function(polygons,options) {
    if(!Array.isArray(polygons) || !polygons.length)throw new TypeError("Expected a nonempty Polygon array");
    options=options===undefined?{}:options;
    if(!options || typeof options!=="object")throw new TypeError("Expected morph preparation options");
    if(options.maxPoints!==undefined && (!Number.isInteger(options.maxPoints) || options.maxPoints<3 || options.maxPoints>1000000))throw new RangeError("maxPoints must be an integer between 3 and 1000000");
    if(options.landmarks!==undefined && (!Array.isArray(options.landmarks) || options.landmarks.length!==polygons.length || options.landmarks.some(row=>!Array.isArray(row) || row.some(i=>!Number.isInteger(i) || i<0 || i>1000000))))throw new TypeError("Expected one array of unsigned landmark indices per Polygon");
    return invokePrivateBinding(bindings,"_prepareMorph",polygons,options);
};

if (bindings.ElementRef && bindings.ElementController) {
    Object.defineProperty(bindings.ElementRef.prototype, "animator", {
        enumerable: true, get: function() { return this.getAnimator(); }
    });
    if (inbrowser) {
        Object.setPrototypeOf(bindings.ElementController.prototype,bindings.AnimatedAttributes.prototype);
        // Copy public wrappers so Embind's native inheritance also exposes the
        // attribute adapters installed on the public AnimatedAttributes prototype.
        Object.getOwnPropertyNames(bindings.AnimatedAttributes.prototype).forEach(function(name) {
            if(name!=="constructor")Object.defineProperty(bindings.ElementController.prototype,name,
                Object.getOwnPropertyDescriptor(bindings.AnimatedAttributes.prototype,name));
        });
    }

}

if (inbrowser && typeof bindings.Drawing !== "undefined") {

    bindings.ElementRef.prototype.getControlPoints = function() {
        return this._getControlPoints().map(function(value) { return new bindings.Point(value); });
    };

}

if (inbrowser && typeof bindings.SpriteLayer !== "undefined") {
    (function() {
        var layerSprites = new WeakMap();
        const handles = require('pdg_em_runtime');
        function remember(object) { return handles.rememberObject(bindings, object); }
        bindings._emscriptenRememberObject = remember;
        bindings._emscriptenObjectForIdentity = function(identity) {
            return handles.objectForIdentity(bindings, identity);
        };
        // Native destruction also covers groups, scenes and deferred cleanup.
        bindings._invalidateLayer = function(identity) {
            var layer = handles.objectForIdentity(bindings, identity);
            if (!layer) return;
            handles.forgetObject(bindings, identity);
            layerSprites.delete(layer);
            // The engine owns this borrowed handle; never call its destructor.
            layer.$$.ptr = undefined;
        };
        var nativeCleanupLayer = bindings.cleanupLayer;
        bindings.cleanupLayer = function(layer) {
            if (!layer) return nativeCleanupLayer(layer);
            var identity = invokePrivateBinding(layer, "_getNativeIdentity");
            var sprites = layerSprites.get(layer) || [];
            var spriteIdentities = sprites.filter(function(sprite) { return sprite && !sprite.isDeleted(); })
                .map(function(sprite) { return invokePrivateBinding(sprite, "_getNativeIdentity"); });
            nativeCleanupLayer(layer);
            handles.forgetObject(bindings, identity);
            spriteIdentities.forEach(function(id) { handles.forgetObject(bindings, id); });
            layerSprites.delete(layer);
        };
        var layerProto = bindings.SpriteLayer.prototype;
        var spriteProto = bindings.Sprite.prototype;
        spriteProto.addFramesImage = function(image, first, count) {
            this._addFramesImage(image, first === undefined ? -1 : first, count === undefined ? 0 : count);
        };
        spriteProto.startFrameAnimation = function(fps, first, count, flags) {
            this._startFrameAnimation(fps, first === undefined ? -1 : first,
                count === undefined ? 0 : count, flags === undefined ? 4 : flags);
        };
        var nativeGetFrameRotatedBounds = spriteProto.getFrameRotatedBounds;
        spriteProto.getFrameRotatedBounds = function(frame) {
            return nativeGetFrameRotatedBounds.call(this, frame === undefined ? -1 : frame);
        };


        var createSprite = layerProto.createSprite;
        layerProto.createSprite = function() {
            var sprite = createSprite.call(this);
            var sprites = layerSprites.get(this);
            if (!sprites) {
                sprites = [];
                layerSprites.set(this, sprites);
            }
            sprites.push(sprite);
            return sprite;
        };
        if (typeof layerProto._createSpriteFromSpriterFile === "function") {
            layerProto.createSpriteFromSpriterFile = function(path, entity) {
                remember(this);
                var sprite = remember(this._createSpriteFromSpriterFile(path,
                    typeof entity === "undefined" || entity === null ? "" : entity));
                if (sprite) {
                    var sprites = layerSprites.get(this) || [];
                    if (!layerSprites.has(this)) layerSprites.set(this, sprites);
                    sprites.push(sprite);
                }
                return sprite;
            };

            var nativeCreateFromEntity = layerProto.createSpriteFromSpriterEntity;
            layerProto.createSpriteFromSpriterEntity = function(name) {
                remember(this);
                var sprite = remember(nativeCreateFromEntity.call(this, name));
                if (sprite) {
                    var sprites = layerSprites.get(this) || [];
                    if (!layerSprites.has(this)) layerSprites.set(this, sprites);
                    sprites.push(sprite);
                }
                return sprite;
            };

            spriteProto.setAnimationDebugDraw = function(flags) {
                if (typeof flags !== "number" || !isFinite(flags) || Math.floor(flags) !== flags ||
                    flags < bindings.animationDebug_None || flags > bindings.animationDebug_All) {
                    throw new RangeError("Expected animationDebug integer flag bits");
                }
                this._setAnimationDebugDraw(flags);
            };
            var nativeSampleAnimationPose = spriteProto.sampleAnimationPose;
            spriteProto.sampleAnimationPose = function(clip, timeSeconds) {
                if (typeof timeSeconds !== "number") throw new TypeError("Sample time must be floating-point seconds");
                return nativeSampleAnimationPose.call(this, clip, timeSeconds);
            };
            ["getAnimationBoneTransform", "getRigObjectTransform"].forEach(function(method) {
                spriteProto[method] = function(name, space) {
                    if (typeof space === "undefined") space = bindings.animationSpace_Local;
                    if (typeof space !== "number" || (space !== bindings.animationSpace_Local &&
                        space !== bindings.animationSpace_Rig && space !== bindings.animationSpace_World)) {
                        throw new RangeError("Expected an animationSpace integer constant");
                    }
                    return invokePrivateBinding(this,"_" + method,name,space);
                };
            });

            var nativeHasAttachPoint = spriteProto.hasAttachPoint;
            var nativeAttachSprite = spriteProto.attachSprite;
            var nativeActivateSubEntity = spriteProto.activateSubEntity;
            spriteProto.hasAttachPoint = function(name) {
                if (typeof name !== "string") throw new TypeError("AttachPoint name must be a string");
                return nativeHasAttachPoint.call(this, name);
            };
            spriteProto.attachSprite = function(sprite, name) {
                if (typeof name === "undefined" || name === null) {
                    throw new TypeError("AttachPoint name is required");
                }
                nativeAttachSprite.call(this, sprite, name);
            };
            spriteProto.activateSubEntity = function(entity, animation) {
                if (typeof entity === "undefined" || animation === null) {
                    throw new TypeError("Sub-entity and animation names are required");
                }
                nativeActivateSubEntity.call(this, entity,
                    typeof animation === "undefined" ? "idle" : animation);
            };
        }
        if(typeof layerProto._setGravity==='function')layerProto.setGravity=function(gravity,keepItDownward){
            if(typeof gravity!=='number'||!isFinite(gravity))throw new TypeError('Gravity must be finite');
            this._setGravity(gravity);return this;
        };
        layerProto.setUseChipmunkPhysics = function(useIt) {
            if (typeof this._setUseChipmunkPhysics === "function") {
                this._setUseChipmunkPhysics(useIt !== false);
            }
            return this;
        };
        var nativeSetWantsCollideWallEvents = spriteProto.setWantsCollideWallEvents;
        spriteProto.setWantsCollideWallEvents = function(wantsThem) {
            nativeSetWantsCollideWallEvents.call(this, wantsThem !== false);
            return this;
        };
    })();
}

if (inbrowser && typeof bindings.TileLayer !== "undefined") {
    bindings.TileLayer.prototype.defineTileSet = function(tileWidth, tileHeight, image, hasTransparency, flipTiles) {
        this._defineTileSet(tileWidth, tileHeight, image, hasTransparency===undefined?true:hasTransparency, flipTiles===undefined?false:flipTiles);
        return this;
    };
    bindings.TileLayer.prototype.setWorldSize = function(width, height, repeatingX, repeatingY) {
        this._setWorldSize(width, height, repeatingX===undefined?false:repeatingX, repeatingY===undefined?false:repeatingY);
        return this;
    };

}

if (inbrowser && typeof bindings.Serializer !== "undefined") {
    (function(proto) {
        function requireNumber(value, name) {
            if (typeof value !== "number") throw new TypeError(name + " requires a number");
            return value;
        }
        function fixedSize(size) {
            return function(value) {
                requireNumber(value, "sizeof");
                return size;
            };
        }

        proto.serialize_str = function(value) {
            if (typeof value !== "string") throw new TypeError("serialize_str requires a string");
            return this._serialize_str(value);
        };
        proto.serialize_rotr = function(value) { return this._serialize_rotr(value); };
        proto.serialize_quad = function(value) { return this._serialize_quad(value); };

        proto.setResourceMode = function(mode) {
            if (!Number.isInteger(mode)) throw new TypeError("Expected an integer serialization resource mode");
            if (this._pdgSerializedObjects && this._pdgSerializedObjects.length && mode !== this.getResourceMode())
                throw new Error("Set the resource mode before serializing objects");
            this._setResourceMode(mode);
            this._pdgSizedObjects = [];
            return this;
        };
        proto.sizeof_8 = proto.sizeof_8u = fixedSize(8);
        proto.sizeof_str = function(value) { return this._sizeof_str(value); };
        proto.sizeof_rotr = function(value) { return this._sizeof_rotr(value); };
        proto.sizeof_quad = function(value) { return this._sizeof_quad(value); };
    })(bindings.Serializer.prototype);


    // Embind cannot directly instantiate the V8-specific ScriptSerializable
    // implementation. Keep the native byte stream, but bridge JavaScript-owned
    // serializable objects and their constructor registry in JavaScript.
    (function() {
        var serializableClasses = Object.create(null);
        var tagObject = 0x6f626a;
        var tagObjectNil = 0x6e696c;
        var tagObjectRef = 0x726566;

        function BrowserSerializable(getSize, serialize, deserialize, getTag) {
            if (!(this instanceof BrowserSerializable)) {
                throw new TypeError("ISerializable must be constructed with new");
            }
            if (typeof getSize !== "function" || typeof serialize !== "function" ||
                    typeof deserialize !== "function" || typeof getTag !== "function") {
                throw new TypeError("ISerializable requires four function arguments");
            }
            Object.defineProperties(this, {
                _pdgSizeCallback: { value: getSize },
                _pdgSerializeCallback: { value: serialize },
                _pdgDeserializeCallback: { value: deserialize },
                _pdgTagCallback: { value: getTag }
            });
        }
        BrowserSerializable.prototype.getSerializedSize = function(serializer) {
            return this._pdgSizeCallback.call(this, serializer);
        };
        BrowserSerializable.prototype.serialize = function(serializer) {
            return this._pdgSerializeCallback.call(this, serializer);
        };
        BrowserSerializable.prototype.deserialize = function(deserializer) {
            return this._pdgDeserializeCallback.call(this, deserializer);
        };
        BrowserSerializable.prototype._pdgGetClassTag = function() {
            return this._pdgTagCallback.call(this);
        };
        bindings.ISerializable = BrowserSerializable;

        function classTagOf(obj) {
            var tag;
            if (obj && typeof obj._pdgGetClassTag === "function") tag = obj._pdgGetClassTag();
            else if (obj && typeof obj.getMyClassTag === "function") tag = obj.getMyClassTag();
            else throw new TypeError("Serializable object must provide getMyClassTag");
            if (!Number.isInteger(tag) || tag < 0 || tag > 0xffffffff) {
                throw new RangeError("Serializable class tag must be a 32-bit unsigned integer");
            }
            return tag;
        }
        function getSizeOf(obj, serializer) {
            if (!obj || typeof obj.getSerializedSize !== "function") {
                throw new TypeError("Serializable object must provide getSerializedSize");
            }
            return obj.getSerializedSize(serializer);
        }
        function serializeObjectData(obj, serializer) {
            if (!obj || typeof obj.serialize !== "function") {
                throw new TypeError("Serializable object must provide serialize");
            }
            return obj.serialize(serializer);
        }
        function deserializeObjectData(obj, deserializer) {
            if (!obj || typeof obj.deserialize !== "function") {
                throw new TypeError("Serializable object must provide deserialize");
            }
            return obj.deserialize(deserializer);
        }

        bindings.registerSerializableClass = function(constructor) {
            if (typeof constructor !== "function") throw new TypeError("Serializable constructor must be a function");
// @pdg-member {"name":"AnimationContactTarget.AnimationContactTarget","type":"constructor","brief":"create an unlocked contact target","returns":"object AnimationContactTarget","params":[]}
/* @pdg-member
{
  "name": "AnimationSpringTarget.AnimationSpringTarget",
  "type": "constructor",
  "brief": "create a damped spring target",
  "returns": "object AnimationSpringTarget",
  "params": [
    {
      "name": "mass",
      "type": "number",
      "optional": true,
      "default_value": "1"
    },
    {
      "name": "stiffness",
      "type": "number",
      "optional": true,
      "default_value": "100"
    },
    {
      "name": "damping",
      "type": "number",
      "optional": true,
      "default_value": "20"
    }
  ]
}
*/
            var instance = new constructor();
            if (!instance) throw new TypeError("Serializable constructor must return an object");
            var tag = classTagOf(instance);
            if (typeof instance.getSerializedSize !== "function" ||
                    typeof instance.serialize !== "function" || typeof instance.deserialize !== "function") {
                throw new TypeError("Serializable object is missing required methods");
            }
            if (instance._pdgRequiresExplicitRegistration) instance._pdgRegistered = true;
            serializableClasses[tag] = constructor;
        };

        // Images are native resources and share a single class tag. Restore a
        // strip-capable image so saved frame layout remains directly accessible.
        if (bindings._createSnapshotImage) {
            serializableClasses[0xffffff08] = function() { return bindings._createSnapshotImage(); };
        }

        if (bindings.Animated) {
            serializableClasses[0xffffff04] = function() { return new bindings.Animated(); };
            serializableClasses[0xffffff16] = function() { return invokePrivateBinding(bindings,"_createElementControllerSnapshot"); };
        }
        if(bindings.AnimationRig)serializableClasses[0xffffff15]=function(){return new bindings.AnimationRig();};
        if (bindings.Sprite) {
            serializableClasses[0xffffff01] = function() { return new bindings.Sprite(); };
        }

        function snapshotIndex(objects, value) {
            for(var i=0;i<objects.length;++i) {
                var candidate=objects[i];
                if(candidate===value || (candidate && value && candidate.$$ && value.$$ && candidate.isAliasOf(value))) return i;
            }
            return -1;
        }
        function mergeSnapshotObjects(known, nativeObjects) {
            for(var i=0;i<nativeObjects.length;++i) if(!known[i]) known[i]=nativeObjects[i];
            return known;
        }
        if(bindings.Troupe) serializableClasses[0xffffff0c]=function(){return invokePrivateBinding(bindings,"_restoreTroupe");};
        [bindings.SpriteLayer,bindings.TileLayer].forEach(function(type) {
            if(!type) return;
            ['serialize','deserialize','getSerializedSize'].forEach(function(name) {
                if(!Object.prototype.hasOwnProperty.call(type.prototype,name)) return;
                var native=type.prototype[name];
                type.prototype[name]=function(stream) {
                    var reading=name==='deserialize', sizing=name==='getSerializedSize';
                    var key=reading?'_pdgDeserializedObjects':sizing?'_pdgSizedObjects':'_pdgSerializedObjects';
                    var objects=stream[key] || (stream[key]=[]);
                    if(reading) stream._syncSnapshotObjects(objects); else stream._syncSnapshotObjects(objects,sizing);
                    var result=native.call(this,stream);
                    mergeSnapshotObjects(objects,reading?stream._snapshotObjects():stream._snapshotObjects(sizing));
                    return result;
                };
            });
        });
        var serializerProto = bindings.Serializer.prototype;
        serializerProto.sizeof_obj = function(obj) {
            if (obj === null) return 3;
            classTagOf(obj);
            this._pdgSizedObjects = this._pdgSizedObjects || [];
            var referenceIndex = snapshotIndex(this._pdgSizedObjects,obj);
            if (referenceIndex >= 0) return 3 + this.sizeof_uint(referenceIndex);
            this._pdgSizedObjects.push(obj);
            this._syncSnapshotObjects(this._pdgSizedObjects,true);
            var objectSize = getSizeOf(obj, this);
            mergeSnapshotObjects(this._pdgSizedObjects,this._snapshotObjects(true));
            return 3 + 4 + 2 + this.sizeof_uint(objectSize) + objectSize;
        };
        serializerProto.serialize_obj = function(obj) {
            if (obj === null) {
                this.serialize_3u(tagObjectNil);
                return;
            }
            classTagOf(obj);
            this._pdgSerializedObjects = this._pdgSerializedObjects || [];
            var referenceIndex = snapshotIndex(this._pdgSerializedObjects,obj);
            if (referenceIndex >= 0) {
                this.serialize_3u(tagObjectRef);
                this.serialize_uint(referenceIndex);
                return;
            }
            this._pdgSerializedObjects.push(obj);
            this._syncSnapshotObjects(this._pdgSerializedObjects,false);
            this.serialize_3u(tagObject);
            this.serialize_4u(classTagOf(obj));
            this.serialize_2u(obj._pdgRequiresExplicitRegistration && !obj._pdgRegistered
                ? 0 : this._pdgSerializedObjects.length);
            var writer = this, priorSized = this._pdgSizedObjects, objectSize;
            this._pdgSizedObjects = this._pdgSerializedObjects.slice();
            this._syncSnapshotObjects(this._pdgSizedObjects,true);
            try {
                objectSize = this._measureObjectBody(function() { return getSizeOf(obj, writer); });
            } finally {
                this._pdgSizedObjects = priorSized;
            }
            this.serialize_uint(objectSize);
            serializeObjectData(obj, this);
            mergeSnapshotObjects(this._pdgSerializedObjects,this._snapshotObjects(false));
        };

        var deserializerProto = bindings.Deserializer.prototype;
        var nativeSetDataPtr = deserializerProto.setDataPtr;
        deserializerProto.setDataPtr = function(data) {
            this._pdgDeserializedObjects = [];
            return nativeSetDataPtr.call(this, data);
        };
        deserializerProto.deserialize_obj = function() {
            var serializationType = this.deserialize_3u();
            if (serializationType === tagObjectNil) return null;
            this._pdgDeserializedObjects = this._pdgDeserializedObjects || [];
            if (serializationType === tagObjectRef) {
                var referenceIndex = this.deserialize_uint();
                if (referenceIndex < 0 || referenceIndex >= this._pdgDeserializedObjects.length) {
                    throw new Error("Invalid serialized object reference");
                }
                return this._pdgDeserializedObjects[referenceIndex];
            }
            if (serializationType !== tagObject) throw new Error("Serialized data does not contain an object");
            var classTag = this.deserialize_4u();
            var serializedClassCount = this.deserialize_2u();
            this.deserialize_uint();
            if (serializedClassCount === 0) throw new Error("Unregistered serializable class tag " + classTag);
            var constructor = serializableClasses[classTag];
            if (!constructor) throw new Error("Unregistered serializable class tag " + classTag);
            var obj = new constructor();
            if (!obj) throw new TypeError("Serializable constructor must return an object");
            this._pdgDeserializedObjects.push(obj);
            this._syncSnapshotObjects(this._pdgDeserializedObjects);
            deserializeObjectData(obj, this);
            mergeSnapshotObjects(this._pdgDeserializedObjects,this._snapshotObjects());
            return obj;
        };
    })();
}

if (typeof bindings.GraphicsManager != "undefined") {  // might be non-gui build
// @pdg-member {"name":"pdg.gfx","type":"object GraphicsManager"}
	bindings.gfx = bindings.getGraphicsManager();
// @pdg-member {"name":"pdg.hasGraphics","type":"boolean"}
	bindings.hasGraphics = true;
} else {
	bindings.hasGraphics = false;
}
if (typeof bindings.SoundManager != "undefined") {  // might be non-gui build
// @pdg-member {"name":"pdg.snd","type":"object SoundManager"}
	bindings.snd = bindings.getSoundManager();
// @pdg-member {"name":"pdg.hasSound","type":"boolean"}
	bindings.hasSound = true;
} else {
	bindings.hasSound = false;
}

// Note: Get these AFTER fixing prototype chains so we get the correct prototypes
//var fileManagerProto;
//var timerManagerProto;

// Fix constructor relationships and toString() behavior for instanceof checks and make-idl.js
// This approach preserves native method bindings while fixing type identification

function fixManagerConstructorAndToString(instance, ConstructorClass, className) {
    // Fix the constructor property on the instance to point to the correct constructor
    Object.defineProperty(instance, 'constructor', {
        value: ConstructorClass,
        writable: true,
        configurable: true
    });

    // Set Symbol.toStringTag for proper toString() behavior
    if (typeof Symbol !== 'undefined' && Symbol.toStringTag) {
        // Set it on the actual prototype that the instance uses
        var instanceProto = Object.getPrototypeOf(instance);
        if (instanceProto && !instanceProto.hasOwnProperty(Symbol.toStringTag)) {
            Object.defineProperty(instanceProto, Symbol.toStringTag, {
                value: className,
                configurable: true
            });
        }

        // Also set it on the public constructor's prototype for new instances
        if (ConstructorClass.prototype && !ConstructorClass.prototype.hasOwnProperty(Symbol.toStringTag)) {
            Object.defineProperty(ConstructorClass.prototype, Symbol.toStringTag, {
                value: className,
                configurable: true
            });
        }
    }

    // Fix instanceof by making the public constructor's prototype the same object
    // as the instance's prototype. This ensures instanceof works properly.
    var instanceProto = Object.getPrototypeOf(instance);
    var publicProto = ConstructorClass.prototype;

    if (instanceProto && publicProto && instanceProto !== publicProto) {
        // Replace the public constructor's prototype with the instance's prototype
        // This makes instanceof work: instance instanceof Constructor
        ConstructorClass.prototype = instanceProto;

        // Ensure the constructor property on the prototype points back to the constructor
        if (!instanceProto.hasOwnProperty('constructor')) {
            Object.defineProperty(instanceProto, 'constructor', {
                value: ConstructorClass,
                writable: true,
                configurable: true
            });
        }
    }
}

// Fix all manager instances
fixManagerConstructorAndToString(bindings.fs, bindings.FileManager, 'FileManager');
fixManagerConstructorAndToString(bindings.tm, bindings.TimerManager, 'TimerManager');
fixManagerConstructorAndToString(bindings.evt, bindings.EventManager, 'EventManager');
fixManagerConstructorAndToString(bindings.res, bindings.ResourceManager, 'ResourceManager');
fixManagerConstructorAndToString(bindings.cfg, bindings.ConfigManager, 'ConfigManager');
fixManagerConstructorAndToString(bindings.lm, bindings.LogManager, 'LogManager');

// @pdg-member {"name":"LogManager.init_CreateUniqueNewFile","type":"number","readonly":true,"value":0}
bindings.lm.init_CreateUniqueNewFile = bindings.init_CreateUniqueNewFile;
// @pdg-member {"name":"LogManager.init_OverwriteExisting","type":"number","readonly":true,"value":1}
bindings.lm.init_OverwriteExisting = bindings.init_OverwriteExisting;
// @pdg-member {"name":"LogManager.init_AppendToExisting","type":"number","readonly":true,"value":2}
bindings.lm.init_AppendToExisting = bindings.init_AppendToExisting;
// @pdg-member {"name":"LogManager.init_StdOut","type":"number","readonly":true,"value":3}
bindings.lm.init_StdOut = bindings.init_StdOut;
// @pdg-member {"name":"LogManager.init_StdErr","type":"number","readonly":true,"value":4}
bindings.lm.init_StdErr = bindings.init_StdErr;

if (inbrowser) {
    (function(proto) {
        proto.setLanguage = function(language) {
            if (typeof language !== "string") throw new TypeError("language must be a string");
            this._setLanguage(language);
            return this;
        };
        proto.openResourceFile = function(filename) {
            if (typeof filename !== "string") throw new TypeError("filename must be a string");
            return this._openResourceFile(filename);
        };
        proto.getString = function(id, substring) {
            return this._getString(id, typeof substring === "undefined" ? -1 : substring);
        };
        proto.getResourceSize = function(resourceName) {
            return this._getResourceSize(resourceName);
        };
        proto.getResource = function(resourceName, maxSize) {
            return this._getResource(resourceName, typeof maxSize === "undefined" ? -1 : maxSize);
        };
        proto.getImage = function(imageName) {
            return this._getImage(imageName);
        };
        proto.getImageStrip = function(imageName) {
            return this._getImageStrip(imageName);
        };
        if (typeof proto._getSound === "function") {
            proto.getSound = function(soundName) { return this._getSound(soundName); };
        }
    })(bindings.ResourceManager.prototype);
}

if (bindings.hasGraphics) {
    fixManagerConstructorAndToString(bindings.gfx, bindings.GraphicsManager, 'GraphicsManager');

    if (inbrowser) {
        (function() {
            bindings._emscriptenPortsById = new Map();
            function rememberPort(port) {
                if (port && typeof port._getNativeIdentity === "function") {
                    var identity = invokePrivateBinding(port, "_getNativeIdentity");
                    bindings._emscriptenPortsById.set(identity, port);
                }
                return port;
            }
            var graphicsProto = bindings.GraphicsManager.prototype;
            var nativeRequestWindowFocus = graphicsProto.requestWindowFocus;
            graphicsProto.requestWindowFocus = function(port) {
                return nativeRequestWindowFocus.call(this, arguments.length ? port : null);
            };
            var nativeGetMainPort = graphicsProto.getMainPort;
            graphicsProto.getMainPort = function() {
                var port = nativeGetMainPort.call(this);
                return port ? bindings._emscriptenPortsById.get(invokePrivateBinding(port, "_getNativeIdentity")) || rememberPort(port) : null;
            };
            var nativeCreateWindowPort = graphicsProto._createWindowPort;
            var nativeCreateOffscreenPort = graphicsProto.createOffscreenPort;
            graphicsProto.createOffscreenPort = function() {
                return rememberPort(nativeCreateOffscreenPort.apply(this, arguments));
            };
            var nativeCreateFont = graphicsProto._createFont;
            const fontHandles = new Map();
            function canonicalFont(font) {
                if (!font) return font;
                const identity = font.$$.ptr, existing = fontHandles.get(identity)?.deref();
                if (existing && !existing.isDeleted()) return existing;
                fontHandles.set(identity, new WeakRef(font));return font;
            }
            var nativeGetCurrentScreenMode = graphicsProto.getCurrentScreenMode;
            var nativeGetScreenBounds = graphicsProto.getScreenBounds;
            var nativeGetNumSupportedScreenModes = graphicsProto.getNumSupportedScreenModes;
            var nativeGetNthSupportedScreenMode = graphicsProto.getNthSupportedScreenMode;
            var nativeGetMouse = graphicsProto.getMouse;
            var nativeSetTargetFPS = graphicsProto.setTargetFPS;
            graphicsProto.createWindowPort = function(rect, name, bpp) {
                return rememberPort(nativeCreateWindowPort.call(this, rect,
                    typeof name === "undefined" ? "" : name,
                    typeof bpp === "undefined" ? 0 : bpp));
            };
            graphicsProto.createFont = function(name, scalingFactor) {
                return canonicalFont(nativeCreateFont.call(this, name,
                    typeof scalingFactor === "undefined" ? 1.0 : scalingFactor));
            };
            graphicsProto.getCurrentScreenMode = function(screenNum) {
                return nativeGetCurrentScreenMode.call(this,
                    typeof screenNum === "undefined" ? -1 : screenNum);
            };
            graphicsProto.getScreenBounds = function(screenNum) {
                return nativeGetScreenBounds.call(this,
                    typeof screenNum === "undefined" ? -1 : screenNum);
            };
            graphicsProto.getNumSupportedScreenModes = function(screenNum) {
                return nativeGetNumSupportedScreenModes.call(this,
                    typeof screenNum === "undefined" ? -1 : screenNum);
            };
            graphicsProto.getNthSupportedScreenMode = function(n, screenNum) {
                return nativeGetNthSupportedScreenMode.call(this, n,
                    typeof screenNum === "undefined" ? -1 : screenNum);
            };
            graphicsProto.getMouse = function(mouseNumber) {
                return nativeGetMouse.call(this,
                    typeof mouseNumber === "undefined" ? 0 : mouseNumber);
            };
            graphicsProto.setTargetFPS = function(fps) {
                nativeSetTargetFPS.call(this, fps);
                return this;
            };

            var portProto = bindings.Port.prototype;
            portProto.clear = function(color) { this._clear(color || new bindings.Color(0,0,0,0)); };
            portProto.setDrawingOrigin = function(origin) { this._setDrawingOrigin(origin); };

            var nativeGetTextWidth = portProto._getTextWidth;
            var nativeSetClipRect = portProto.setClipRect;
            var nativeGetCurrentFont = portProto.getCurrentFont;
            var nativeSetFontForStyle = portProto.setFontForStyle;
            var nativeSetFont = portProto.setFont;

            portProto.getTextWidth = function(text, size, style, len) {
                return nativeGetTextWidth.call(this, text, size,
                    typeof style === "undefined" ? bindings.textStyle_Plain : style,
                    typeof len === "undefined" ? -1 : len);
            };
            portProto.getCurrentFont = function(style) {
                return canonicalFont(nativeGetCurrentFont.call(this,
                    typeof style === "undefined" ? bindings.textStyle_Plain : style));
            };
            portProto.setFontForStyle = function(style, font) {
                nativeSetFontForStyle.call(this, font, style);
                return this;
            };
            portProto.setFont = function(font) {
                nativeSetFont.call(this, typeof font === "undefined" ? null : font);
                return this;
            };
            portProto.setClipRect = function(rect) {
                nativeSetClipRect.call(this, rect);
                return this;
            };

            var fontProto = bindings.Font.prototype;
            ["Height", "Leading", "Ascent", "Descent", "CapHeight"].forEach(function(metric) {
                var nativeMetric = fontProto["_getFont" + metric];
                fontProto["getFont" + metric] = function(size, style) {
                    return nativeMetric.call(this, size,
                        typeof style === "undefined" ? bindings.textStyle_Plain : style);
                };
            });
        })();
        bindings.getGraphicsManager = function() { return bindings.gfx; };
        var nativeCreateSpriteLayer = bindings.createSpriteLayer;
        bindings.createSpriteLayer = function(port) {
            return require("pdg_em_runtime").rememberObject(bindings, typeof port === "undefined"
                ? nativeCreateSpriteLayer()
                : bindings._createSpriteLayerForPort(port));
        };
        var nativeCreateTileLayer = bindings.createTileLayer;
        bindings.createTileLayer = function(port) {
            return require("pdg_em_runtime").rememberObject(bindings, typeof port === "undefined"
                ? nativeCreateTileLayer()
                : bindings._createTileLayerForPort(port));
        };
    }
}
if (bindings.hasSound) {
    fixManagerConstructorAndToString(bindings.snd, bindings.SoundManager, 'SoundManager');
    if (inbrowser) {
        bindings.getSoundManager = function() { return bindings.snd; };
        bindings.Sound.prototype.play = function(volume, offsetX, pitch, fromSeconds, lengthSeconds) {
            this._play(typeof volume === "undefined" ? 1.0 : volume,
                typeof offsetX === "undefined" ? 0 : offsetX,
                typeof pitch === "undefined" ? 0.0 : pitch,
                typeof fromSeconds === "undefined" ? 0 : fromSeconds,
                typeof lengthSeconds === "undefined" ? -1 : lengthSeconds);
            return this;
        };
    }
}

// Now get the prototype references (after fixing, these should be the same objects)
var fileManagerProto = bindings.FileManager.prototype;
var timerManagerProto = bindings.TimerManager.prototype;

if (inbrowser) {
    (function() {
        var emitterStates = new WeakMap();
        var emitterTypes = [
            bindings.EventEmitter,
            bindings.EventManager,
            bindings.TimerManager,
            bindings.Sprite,
            bindings.Particle,
            bindings.Camera,
            bindings.Scene,
            bindings.SpriteLayer,
            bindings.TileLayer
        ];

        if (typeof bindings.Sound !== "undefined") {
            emitterTypes.push(bindings.Sound);
        }

        function BrowserEventHandler(callback) {
            if (!(this instanceof BrowserEventHandler)) {
                return new BrowserEventHandler(callback);
            }
            if (typeof callback !== "function") {
                throw new TypeError("IEventHandler requires a callback function");
            }
            this.callback = callback;
        }

        BrowserEventHandler.prototype.handleEvent = function(event) {
            var handled = this.callback.call(this, event);
            if (typeof handled !== "boolean") {
                throw new TypeError("event handlers must return true or false");
            }
            return handled;
        };

        function getEmitterState(emitter) {
            var state = emitterStates.get(emitter);
            if (!state) {
                state = {
                    handlers: Object.create(null),
                    blocked: Object.create(null),
                    nativeBridges: Object.create(null)
                };
                emitterStates.set(emitter, state);
            }
            return state;
        }

        function addHandler(handler, eventType) {
            if (!handler || typeof handler.handleEvent !== "function") {
                throw new TypeError("addHandler requires an IEventHandler");
            }
            if (typeof eventType === "undefined") eventType = bindings.all_events;
            var state = getEmitterState(this);
            var handlers = state.handlers;
            var list = handlers[eventType] || (handlers[eventType] = []);
            if (!state.nativeBridges[eventType] && typeof this._addNativeEventBridge === "function") {
                this._addNativeEventBridge(eventType, this);
                state.nativeBridges[eventType] = true;
            }
            list.push(handler);
        }

        function removeHandler(handler, eventType) {
            var handlers = getEmitterState(this).handlers;
            var types = (typeof eventType === "undefined") ? Object.keys(handlers) : [String(eventType)];
            types.forEach(function(type) {
                var list = handlers[type];
                if (!list) return;
                handlers[type] = list.filter(function(candidate) {
                    return candidate !== handler;
                });
                if (handlers[type].length === 0) delete handlers[type];
            });
        }

        function clearHandlers() {
            getEmitterState(this).handlers = Object.create(null);
        }

        function blockEvent(eventType) {
            getEmitterState(this).blocked[eventType] = true;
        }

        function unblockEvent(eventType) {
            delete getEmitterState(this).blocked[eventType];
        }

        function dispatchHandlers(list, event) {
            if (!list) return false;
            // Work on a snapshot so callbacks may safely add or remove handlers.
            list = list.slice();
            for (var i = 0; i < list.length; i++) {
                if (list[i].handleEvent(event)) return true;
            }
            return false;
        }

function postEvent(eventType, event) {
    if (!event || typeof event !== "object") {
        event = {};
    }
    event.eventType = eventType;
    if (event && typeof event.portIdentity !== "undefined" &&
        bindings._emscriptenPortsById) {
        event.port = bindings._emscriptenPortsById.get(event.portIdentity) || null;
    }
            if (event.camera) event.camera = require('pdg_em_runtime').canonicalRetained(bindings,event.camera);
            ['inLayer', 'targetSprite', 'touchedSprite'].forEach(function(field) {
                if (typeof event[field + 'Identity'] !== 'undefined')
                    event[field] = bindings._emscriptenObjectForIdentity(event[field + 'Identity']);
            });
            if (eventType === bindings.eventType_SpriteCollide) {
                if (event.normal) event.normal = new bindings.Vector(event.normal.x, event.normal.y);
                if (event.impulse) event.impulse = new bindings.Vector(event.impulse.x, event.impulse.y);
            }
            var state = getEmitterState(this);
            if (state.blocked[eventType]) return false;
            if (dispatchHandlers(state.handlers[eventType], event)) return true;
            if (eventType !== bindings.all_events) {
                return dispatchHandlers(state.handlers[bindings.all_events], event);
            }
            return false;
        }

        bindings.IEventHandler = BrowserEventHandler;
        emitterTypes.forEach(function(EmitterType) {
            if (!EmitterType || !EmitterType.prototype) return;
            EmitterType.prototype.addHandler = addHandler;
            EmitterType.prototype.removeHandler = removeHandler;
            EmitterType.prototype.clear = clearHandlers;
            EmitterType.prototype.blockEvent = blockEvent;
            EmitterType.prototype.unblockEvent = unblockEvent;
            EmitterType.prototype.postEvent = postEvent;
            EmitterType.prototype.__dispatchNativeEvent = postEvent;
        });

        browserGeneratedBindings.installEvents(bindings);

        var spriterEventStates = new WeakMap();
        var nativeSpriteEnableSpriterEvents = bindings.Sprite.prototype.enableSpriterEvents;
        var nativeSpriteAreSpriterEventsEnabled = bindings.Sprite.prototype.areSpriterEventsEnabled;
        var nativeLayerEnableSpriterEvents = bindings.SpriteLayer.prototype.enableSpriterEvents;
        bindings.Sprite.prototype.enableSpriterEvents = function(enable) {
            var enabled = enable !== false;
            if (typeof nativeSpriteEnableSpriterEvents === "function") {
                nativeSpriteEnableSpriterEvents.call(this, enabled);
            }
            spriterEventStates.set(this, enabled);
            return this;
        };
        bindings.Sprite.prototype.areSpriterEventsEnabled = function() {
            if (typeof nativeSpriteAreSpriterEventsEnabled === "function") {
                return nativeSpriteAreSpriterEventsEnabled.call(this);
            }
            return spriterEventStates.get(this) === true;
        };
        bindings.SpriteLayer.prototype.enableSpriterEvents = function(enable) {
            if (typeof nativeLayerEnableSpriterEvents === "function") {
                nativeLayerEnableSpriterEvents.call(this, enable !== false);
            }
            return this;
        };

        bindings.EventManager.prototype.getDeviceOrientation = function() {
            return { roll: 0, pitch: 0, yaw: 0 };
        };
        bindings.EventManager.prototype.isButtonDown = function() { return false; };
        bindings.EventManager.prototype.isKeyDown = function() { return false; };
        bindings.EventManager.prototype.isRawKeyDown = function() { return false; };
    })();
}

// add methods to the file manager prototypes

function compareFoundNodeNames(left, right) {
	if (left < right) {
		return -1;
	}
	if (left > right) {
		return 1;
	}
	return 0;
}

// file system manager
// @pdg-member {"name":"FileManager.findFiles","type":"function","brief":"","returns":"string[]","params":[{"name":"name","type":"string"}]}
fileManagerProto.findFiles = function(name) {
	var files = new Array;
	var fileMgr = bindings.getFileManager();
	var findInfo = fileMgr.findFirst(name);
	if (findInfo && findInfo.found) {
		do {
			if (findInfo.isDirectory == false) {
				files.push(findInfo.nodeName);
			}
		} while (fileMgr.findNext(findInfo));
		fileMgr.findClose(findInfo);
	}
	// Keep results deterministic across platforms for the high-level helpers.
	return files.sort(compareFoundNodeNames);
}
bindings.FileManager.prototype.findFiles = fileManagerProto.findFiles;

// @pdg-member {"name":"FileManager.findDirs","type":"function","brief":"","returns":"string[]","params":[{"name":"name","type":"string"}]}
fileManagerProto.findDirs = function(name) {
	var dirs = new Array;
	var fileMgr = bindings.getFileManager();
	var findInfo = fileMgr.findFirst(name);
	if (findInfo && findInfo.found) {
		do {
			if ( (findInfo.isDirectory == true)
			   && (findInfo.nodeName != '.')
			   && (findInfo.nodeName != '..') ) {
				dirs.push(findInfo.nodeName);
			}
		} while (fileMgr.findNext(findInfo));
		fileMgr.findClose(findInfo);
	}
	return dirs.sort(compareFoundNodeNames);
}
bindings.FileManager.prototype.findDirs = fileManagerProto.findDirs;

// simple log writer
// @pdg-member {"name":"pdg.log","type":"function","brief":"","params":[{"name":"msg","type":"string"}]}
bindings.log = function(msg) {
	bindings.getLogManager().writeLogEntry(4, "LOG", msg);
}
// @pdg-member {"name":"pdg.info","type":"function","brief":"","params":[{"name":"msg","type":"string"}]}
bindings.info = function(msg) {
	bindings.getLogManager().writeLogEntry(5, "INFO", msg);
}
// @pdg-member {"name":"pdg.warn","type":"function","brief":"","params":[{"name":"msg","type":"string"}]}
bindings.warn = function(msg) {
	bindings.getLogManager().writeLogEntry(3, "WARN", msg);
}
// @pdg-member {"name":"pdg.fatal","type":"function","brief":"","params":[{"name":"msg","type":"string"}]}
bindings.fatal = function(msg) {
	bindings.getLogManager().writeLogEntry(0, "FATAL", msg);
}
// @pdg-member {"name":"pdg.error","type":"function","brief":"","params":[{"name":"msg","type":"string"}]}
bindings.error = function(msg) {
	bindings.getLogManager().writeLogEntry(1, "ERROR", msg);
}
// @pdg-member {"name":"pdg.debug","type":"function","brief":"","params":[{"name":"msg","type":"string"}]}
bindings.debug = function(msg) {
	bindings.getLogManager().writeLogEntry(7, "DEBUG", msg);
}
// @pdg-member {"name":"pdg.trace","type":"function","brief":"","params":[{"name":"msg","type":"string"}]}
bindings.trace = function(msg) {
	bindings.getLogManager().writeLogEntry(9, "TRACE", msg);
}

// replace console log
// @pdg-member {"name":"pdg.captureConsole","type":"function","brief":"","params":[],"scope":"host","runtimes":["native","node"]}
bindings.captureConsole = function() {
	console.log = bindings.log
	console.info = bindings.info
	console.warn = bindings.warn
	console.error = bindings.error
}

// serialization utilities

// createSerializableObject(obj, classTag)
// Creates a pdg.ISerializable object from a JavaScript object with serialization methods
//
// Parameters:
//   obj - JavaScript object with getSerializedSize, serialize, and deserialize methods
//   classTag - uint32 class tag for the serializable object
//
// Returns:
//   pdg.ISerializable object that can be registered with pdg.registerSerializableClass
//
// Example:
//   var obj = {
//     data: "hello",
//     getSerializedSize: function(serializer) { return serializer.sizeof_str(this.data); },
//     serialize: function(serializer) { serializer.serialize_str(this.data); },
//     deserialize: function(deserializer) { this.data = deserializer.deserialize_str(); }
//   };
//   var serializable = pdg.createSerializableObject(obj, 0x12345678);
//   pdg.registerSerializableClass(function() { return serializable; });
/* @pdg-member
{
  "name": "pdg.createSerializableObject",
  "type": "function",
  "brief": "Creates a pdg.ISerializable object from a JavaScript object with serialization methods",
  "returns": "object ISerializable",
  "params": [
    {
      "name": "obj",
      "type": "object"
    },
    {
      "name": "classTag",
      "type": "number uint"
    }
  ]
}
*/
bindings.createSerializableObject = function(obj, classTag) {

	// Validate the object parameter
	if (obj === null || typeof obj !== 'object') {
		throw new Error("First parameter must be an object");
	}

	// Check if the object has the required function properties
	if (typeof obj.getSerializedSize !== 'function' ||
		typeof obj.serialize !== 'function' ||
		typeof obj.deserialize !== 'function') {
		throw new Error("Object must have getSerializedSize, serialize, and deserialize function properties");
	}

	// Validate the classTag parameter
	if (typeof classTag !== 'number') {
		throw new Error("Class tag must be a number");
	}

	if (!Number.isInteger(classTag)) {
		throw new Error("Class tag must be an integer");
	}

	if (classTag < 0) {
		throw new Error("Class tag must be a non-negative integer");
	}

	if (classTag > 0xFFFFFFFF) {
		throw new Error("Class tag must be a 32-bit unsigned integer (0 to 4294967295)");
	}

	// Create the underlying ISerializable object
	var serializable = new bindings.ISerializable(
		obj.getSerializedSize.bind(obj),
		obj.serialize.bind(obj),
		obj.deserialize.bind(obj),
		function() { return classTag; }
	);
	if (inbrowser) {
		Object.defineProperty(serializable, "_pdgRequiresExplicitRegistration", {
			value: true,
			writable: true
		});
	}

	// Add the getMyClassTag method as a property
	serializable.getMyClassTag = function() {
		return classTag;
	};

	// Copy all properties from the original object
	for (var prop in obj) {
		if (obj.hasOwnProperty(prop)) {
			serializable[prop] = obj[prop];
		}
	}

	return serializable;
}


// event manager

// create an IEventHandler with the function and add it to the Event Manager
/* @pdg-member
{
  "name": "pdg.on",
  "type": "function",
  "brief": "",
  "returns": "object IEventHandler",
  "params": [
    {
      "name": "eventType",
      "type": "number int"
    },
    {
      "name": "func",
      "type": "function"
    }
  ],
  "event_map": {
    "schema": "EventMap",
    "selector": "eventType",
    "callback": "func",
    "returns": {
      "type": "boolean"
    },
    "fallback": {
      "schema": "Event"
    }
  }
}
*/
// @pdg-member {"name":"SoundManager.on","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"eventCode","type":"number int"},{"name":"func","type":"function"}]}
// @pdg-member {"name":"Sound.on","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"eventCode","type":"number int"},{"name":"func","type":"function"}]}
bindings.on = function(eventType, func) {
	var handler = new bindings.IEventHandler(func);
	bindings.getEventManager().addHandler(handler, eventType);
	handler.cancel = function() {
		bindings.getEventManager().removeHandler(handler, eventType);
	};
	return handler;
}

// onStartup(function)
// module.exports.onStartup = function(func) {
// 	return this.on(bindings.eventType_Startup, func);
// }
// onShutdown(function)
// @pdg-member {"name":"pdg.onShutdown","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"func","type":"function"}]}
bindings.onShutdown = function(func) {
	return bindings.on(bindings.eventType_Shutdown, func);
}
// onTimer(function)
// @pdg-member {"name":"pdg.onTimer","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"func","type":"function"}]}
bindings.onTimer = function(func) {
	return bindings.on(bindings.eventType_Timer, func);
}
// onKeyDown(function)
// @pdg-member {"name":"pdg.onKeyDown","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"func","type":"function"}]}
bindings.onKeyDown = function(func) {
	return bindings.on(bindings.eventType_KeyDown, func);
}
// onKeyUp(function)
// @pdg-member {"name":"pdg.onKeyUp","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"func","type":"function"}]}
bindings.onKeyUp = function(func) {
	return bindings.on(bindings.eventType_KeyUp, func);
}
// onKeyPress(function)
// @pdg-member {"name":"pdg.onKeyPress","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"func","type":"function"}]}
bindings.onKeyPress = function(func) {
	return bindings.on(bindings.eventType_KeyPress, func);
}
// onMouseDown(function)
// @pdg-member {"name":"pdg.onMouseDown","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"func","type":"function"}]}
bindings.onMouseDown = function(func) {
	return bindings.on(bindings.eventType_MouseDown, func);
}
// onMouseUp(function)
// @pdg-member {"name":"pdg.onMouseUp","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"func","type":"function"}]}
bindings.onMouseUp = function(func) {
	return bindings.on(bindings.eventType_MouseUp, func);
}
// onMouseMove(function)
// @pdg-member {"name":"pdg.onMouseMove","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"func","type":"function"}]}
bindings.onMouseMove = function(func) {
	return bindings.on(bindings.eventType_MouseMove, func);
}


var _lastAutoTimerId = 0x7000000;
var _autoTimerHandlers = Object.create(null);

function removeAutoTimerHandler(timerManager, timerId) {
	var handler = _autoTimerHandlers[timerId];
	if (!handler) return;
	timerManager.removeHandler(handler, bindings.eventType_Timer);
	delete _autoTimerHandlers[timerId];
}

var _nativeCancelTimer = timerManagerProto.cancelTimer;
var _nativeCancelAllTimers = timerManagerProto.cancelAllTimers;

timerManagerProto.cancelTimer = function(timerId) {
	removeAutoTimerHandler(this, timerId);
	return _nativeCancelTimer.call(this, timerId);
};
timerManagerProto.cancelTimer._pdgNativeWrapper = true;

timerManagerProto.cancelAllTimers = function() {
	if (arguments.length === 1 && arguments[0] === null) {
		return _nativeCancelAllTimers.call(this, null);
	}
	var timerManager = this;
	Object.keys(_autoTimerHandlers).forEach(function(timerId) {
		removeAutoTimerHandler(timerManager, timerId);
	});
	return _nativeCancelAllTimers.call(this);
};
timerManagerProto.cancelAllTimers._pdgNativeWrapper = true;

// add methods to the timer manager prototypes
// TimerManager.onTimeout(function, delayMs)
// @pdg-member {"name":"TimerManager.onTimeout","type":"function","brief":"setup handler to be called once after delay ms","returns":"object IEventHandler","params":[{"name":"func","type":"function"},{"name":"delay","type":"number int"}]}
timerManagerProto.onTimeout = function(func, delay) {
	var timerId = _lastAutoTimerId++;
	this.startTimer(timerId, delay, bindings.timer_OneShot);
	var handler = new bindings.IEventHandler(function(event) {
		if (event.id != timerId) return false; // timer event was not for us
		try {
			func(event);
		} finally {
			removeAutoTimerHandler(this, timerId);
		}
		return true;  // we are the only handler to handle this event
	}.bind(this));
	_autoTimerHandlers[timerId] = handler;
	this.addHandler(handler, bindings.eventType_Timer);
	handler.cancel = function() {
		this.cancelTimer(timerId);
	}.bind(this);
	handler.timer = timerId;  // so we can pass it to timer manager functions
	return handler;
}
bindings.TimerManager.prototype.onTimeout = timerManagerProto.onTimeout;

// TimerManager.onInterval(function, intervalMs)
/* @pdg-member
{
  "name": "TimerManager.onInterval",
  "type": "function",
  "brief": "setup handler to be called regularly at interval ms",
  "returns": "object IEventHandler",
  "params": [
    {
      "name": "func",
      "type": "function"
    },
    {
      "name": "interval",
      "type": "number int"
    }
  ]
}
*/
timerManagerProto.onInterval = function(func, interval) {
	var timerId = _lastAutoTimerId++;
	this.startTimer(timerId, interval, bindings.timer_Repeating);
	var handler = new bindings.IEventHandler(function(event) {
		if (event.id != timerId) return false; // timer event was not for us
		func(event);
		return true; // we are the only handler to handle this event
	}.bind(this));
	_autoTimerHandlers[timerId] = handler;
	this.addHandler(handler, bindings.eventType_Timer);
	handler.cancel = function() {
		this.cancelTimer(timerId);
	}.bind(this);
	handler.timer = timerId;  // so we can pass it to timer manager functions
	return handler;
}
bindings.TimerManager.prototype.onInterval = timerManagerProto.onInterval;

// Scene helpers register native logical timers, never host-time timers.
if (bindings.Scene) {
    (function(proto) {
        var nextTimer = 1000000;
        if (inbrowser) {
            var browserStartTimer=proto.startTimer;
            proto.startTimer=function(id,delayMs,oneShot) {
                if (!Number.isInteger(id) || !id || !Number.isFinite(delayMs) || delayMs<0 || (oneShot!==undefined && typeof oneShot!=='boolean')) throw new TypeError('Expected timer ID, finite delay and optional boolean');
                browserStartTimer.call(this,id,delayMs,oneShot===undefined?true:oneShot);
            };
        }
        var nativeCancel = proto.cancelTimer, nativeCancelAll = proto.cancelAllTimers;
        var nativeDispose = proto.dispose;
        function removeTimerHandler(scene, id) {
            var handlers = scene._sceneTimerHandlers;
            if (handlers && handlers[id]) {
                scene.removeHandler(handlers[id], bindings.eventType_Timer);
                delete handlers[id];
            }
        }
        proto.cancelTimer = function(id) { nativeCancel.call(this, id); removeTimerHandler(this, id); };
        proto.cancelAllTimers = function() {
            nativeCancelAll.call(this);
            var scene = this;
            Object.keys(this._sceneTimerHandlers || {}).forEach(function(id) { removeTimerHandler(scene, id); });
        };
        function timer(scene, callback, delay, once) {
            if (typeof callback !== 'function') throw new TypeError('Expected timer callback');
            var id = ++nextTimer;
            scene.startTimer(id, delay, once);
            var handler = new bindings.IEventHandler(function(event) {
                if (event.id !== id || scene.isDisposed()) return false;
                try { callback(event); }
                finally { if (once) removeTimerHandler(scene, id); }
                return true;
            });
            if (!scene._sceneTimerHandlers) scene._sceneTimerHandlers = Object.create(null);
            scene._sceneTimerHandlers[id] = handler;
            scene.addHandler(handler, bindings.eventType_Timer);
            handler.timer = id;
            handler.cancel = function() { scene.cancelTimer(id); };
            return handler;
        }
// @pdg-member {"name":"Scene.onTimeout","type":"function","native":false,"brief":"Create a scene-owned one-shot timer; pause and scale follow the scene.","returns":"object IEventHandler","params":[{"name":"callback","type":"function"},{"name":"delayMs","type":"number"}]}
        proto.onTimeout = function(callback, delayMs) { return timer(this, callback, delayMs, true); };
// @pdg-member {"name":"Scene.onInterval","type":"function","native":false,"brief":"Create a scene-owned repeating timer, cancelled on scene disposal.","returns":"object IEventHandler","params":[{"name":"callback","type":"function"},{"name":"intervalMs","type":"number"}]}
        proto.onInterval = function(callback, intervalMs) { return timer(this, callback, intervalMs, false); };
// @pdg-member {"name":"Scene.on","type":"function","native":false,"brief":"Subscribe to scene events with an idempotent cancellation handle.","returns":"object IEventHandler","params":[{"name":"eventType","type":"number int"},{"name":"callback","type":"function"}]}
        proto.on = function(eventType, callback) {
            if (this.isDisposed()) throw new Error('Scene is disposed');
            var scene = this, cancelled = false;
            var handler = new bindings.IEventHandler(function(event) {
                return !cancelled && !scene.isDisposed() && !!callback(event);
            });
            this.addHandler(handler, eventType);
            handler.cancel = function() { if (!cancelled) { cancelled = true; scene.removeHandler(handler, eventType); } };
            return handler;
        };
// @pdg-member {"name":"Scene.subscribe","type":"function","native":false,"brief":"Own an exact subscription to an external emitter; raw events can run while paused.","returns":"object IEventHandler","params":[{"name":"emitter","type":"object EventEmitter"},{"name":"eventType","type":"number int"},{"name":"callback","type":"function"}]}
        proto.subscribe = function(emitter, eventType, callback) {
            if (this.isDisposed()) throw new Error('Scene is disposed');
            var scene = this, cancelled = false;
            var handler = new bindings.IEventHandler(function(event) {
                return !cancelled && !scene.isDisposed() && !!callback(event);
            });
            emitter.addHandler(handler, eventType);
            handler.cancel = function() { if (!cancelled) { cancelled = true; emitter.removeHandler(handler, eventType); } };
            if (!this._sceneSubscriptions) this._sceneSubscriptions = [];
            this._sceneSubscriptions.push(handler);
            return handler;
        };
        proto.dispose = function() {
            var subscriptions = this._sceneSubscriptions || [];
            this._sceneSubscriptions = [];
            try { nativeDispose.call(this); }
            finally {
                this._sceneTimerHandlers = Object.create(null);
                subscriptions.forEach(function(handler) { handler.cancel(); });
            }
        };
    }(bindings.Scene.prototype));
}
// @pdg-contract {"name":"Scene.onTimeout","value":{"params":{"callback":{"schema":"TimerNotification"}},"returns":{"schema":"TimerSubscription"}}}
// @pdg-contract {"name":"Scene.onInterval","value":{"params":{"callback":{"schema":"TimerNotification"}},"returns":{"schema":"TimerSubscription"}}}
// @pdg-contract {"name":"Scene.on","value":{"params":{"callback":{"schema":"EventCallback"}},"returns":{"schema":"EventSubscription"}}}
// @pdg-contract {"name":"Scene.subscribe","value":{"params":{"callback":{"schema":"EventCallback"}},"returns":{"schema":"EventSubscription"}}}

if (inbrowser) {
    (function(timerManager) {
        var timers = Object.create(null);
        var managerPaused = false;

        function now() {
            return Date.now();
        }

        function clearScheduled(timer) {
            if (timer.handle !== null) {
                clearTimeout(timer.handle);
                timer.handle = null;
            }
        }

        function schedule(timer, delay) {
            clearScheduled(timer);
            timer.remaining = Math.max(0, delay);
            timer.nextFire = now() + timer.remaining;
            timer.generation++;
            if (timer.paused || managerPaused) return;
            timer.handle = setTimeout(function() { fire(timer.id); }, timer.remaining);
        }

        function fire(id) {
            var timer = timers[id];
            if (!timer || timer.paused || managerPaused) return;
            timer.handle = null;
            var firedAt = now();
            var elapsed = Math.max(1, firedAt - timer.lastFire);
            timer.lastFire = firedAt;
            var generation = timer.generation;
            timer.firing = true;
            if (timer.callback) {
                timer.callback({ emitter: timerManager, eventType: bindings.eventType_Timer,
                    id: timer.id, millisec: firedAt, msElapsed: elapsed });
            }
            timer.firing = false;
            if (timers[id] !== timer) return;
            if (timer.generation !== generation) return;
            if (timer.oneShot) {
                delete timers[id];
            } else {
                schedule(timer, timer.delay);
            }
        }

        timerManager.getMilliseconds = now;

        timerManager.startTimer = function(id, delay, oneShot) {
            var timer = timers[id];
            if (!timer) {
                timer = timers[id] = {
                    id: id,
                    callback: null,
                    handle: null,
                    generation: 0,
                    paused: false,
                    firing: false,
                    lastFire: now(),
                    remaining: delay,
                    nextFire: 0
                };
            }
            timer.delay = Math.max(0, delay);
            timer.oneShot = oneShot !== false && oneShot !== bindings.timer_Repeating;
            timer.paused = false;
            timer.lastFire = now();
            schedule(timer, timer.delay);
        };

        timerManager.cancelTimer = function(id) {
            var timer = timers[id];
            if (!timer) return;
            clearScheduled(timer);
            delete timers[id];
        };

        timerManager.cancelAllTimers = function() {
            Object.keys(timers).forEach(function(id) { timerManager.cancelTimer(id); });
            managerPaused = false;
        };

        timerManager.delayTimer = function(id, additionalDelay) {
            var timer = timers[id];
            if (!timer) return;
            var baseDelay = timer.handle !== null
                ? Math.max(0, timer.nextFire - now())
                : timer.delay;
            schedule(timer, baseDelay + Math.max(0, additionalDelay));
        };

        timerManager.delayTimerUntil = function(id, fireTime) {
            var timer = timers[id];
            if (!timer) return;
            schedule(timer, Math.max(0, fireTime - now()));
            timer.nextFire = fireTime;
        };

        timerManager.pauseTimer = function(id) {
            var timer = timers[id];
            if (!timer || timer.paused) return;
            timer.remaining = Math.max(0, timer.nextFire - now());
            timer.paused = true;
            timer.generation++;
            clearScheduled(timer);
        };

        timerManager.unpauseTimer = function(id) {
            var timer = timers[id];
            if (!timer || !timer.paused) return;
            timer.paused = false;
            schedule(timer, timer.remaining);
        };

        timerManager.isTimerPaused = function(id) {
            var timer = timers[id];
            return !!timer && (timer.paused || managerPaused);
        };

        timerManager.pause = function() {
            if (managerPaused) return;
            managerPaused = true;
            Object.keys(timers).forEach(function(id) {
                var timer = timers[id];
                timer.remaining = Math.max(0, timer.nextFire - now());
                timer.generation++;
                clearScheduled(timer);
            });
        };

        timerManager.unpause = function() {
            if (!managerPaused) return;
            managerPaused = false;
            Object.keys(timers).forEach(function(id) {
                var timer = timers[id];
                if (!timer.paused) schedule(timer, timer.remaining);
            });
        };

        timerManager.isPaused = function() {
            return managerPaused;
        };

        timerManager.getWhenTimerFiresNext = function(id) {
            var timer = timers[id];
            return (!timer || timer.paused || managerPaused) ? bindings.timer_Never : timer.nextFire;
        };

        timerManager.onTimeout = function(callback, delay) {
            var id = _lastAutoTimerId++;
            timerManager.startTimer(id, delay, true);
            timers[id].callback = callback;
            return {
                timer: id,
                cancel: function() { timerManager.cancelTimer(id); }
            };
        };

        timerManager.onInterval = function(callback, delay) {
            var id = _lastAutoTimerId++;
            timerManager.startTimer(id, delay, false);
            timers[id].callback = callback;
            return {
                timer: id,
                cancel: function() { timerManager.cancelTimer(id); }
            };
        };
    })(bindings.tm);
}

if (typeof bindings.Sound != "undefined") {  // might be non-gui build

	// add methods to the sound manager prototypes
	var soundManagerProto = bindings.snd.constructor.prototype;

    // Sound.on(eventCode, function)
    //
    // creates an IEventHander for the sound events with the function
    // and add it to the sound.
    soundManagerProto.on = function(eventCode, func) {
        var handler = new bindings.IEventHandler(function(event) {
                                                 if (event.eventCode != eventCode) return false;
                                                 return func(event);
                                                 }.bind(this));
        var owner = this.addHandler ? this : bindings.evt;
        owner.addHandler(handler, bindings.eventType_SoundEvent);
        handler.cancel = function() {
            owner.removeHandler(handler, bindings.eventType_SoundEvent);
        };
        return handler;
    }
	bindings.Sound.prototype.on = soundManagerProto.on;
    soundManagerProto.onSound = bindings.Sound.prototype.onSound = soundManagerProto.on;
    if(bindings.SoundEmitter)bindings.SoundEmitter.prototype.onSound=soundManagerProto.on;
// @pdg-member {"name":"SoundEmitter.onSound","type":"function","native":false,"brief":"Subscribe to one sound event code; cancel() removes the subscription.","returns":"object IEventHandler","params":[{"name":"eventCode","type":"number int"},{"name":"callback","type":"function"}]}
// @pdg-member {"name":"SoundEmitter.onDonePlaying","type":"function","native":false,"brief":"Subscribe to audible completion of this emitter's voice.","returns":"object IEventHandler","params":[{"name":"callback","type":"function"}]}
// @pdg-member {"name":"SoundEmitter.onFailedToPlay","type":"function","native":false,"brief":"Subscribe to a rejected or failed playback request.","returns":"object IEventHandler","params":[{"name":"callback","type":"function"}]}
// @pdg-member {"name":"SoundEmitter.onLooping","type":"function","native":false,"brief":"Subscribe to source loop boundaries.","returns":"object IEventHandler","params":[{"name":"callback","type":"function"}]}

    // Sound.onDonePlaying(function)
// @pdg-member {"name":"SoundManager.onDonePlaying","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"func","type":"function"}]}
// @pdg-member {"name":"Sound.onDonePlaying","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"func","type":"function"}]}
    soundManagerProto.onDonePlaying = function(func) {
        return this.onSound(bindings.soundEvent_DonePlaying, func);
    }
	bindings.Sound.prototype.onDonePlaying = soundManagerProto.onDonePlaying;
    if(bindings.SoundEmitter)bindings.SoundEmitter.prototype.onDonePlaying=soundManagerProto.onDonePlaying;

    // Sound.onLooping(function)
// @pdg-member {"name":"SoundManager.onLooping","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"func","type":"function"}]}
// @pdg-member {"name":"Sound.onLooping","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"func","type":"function"}]}
    soundManagerProto.onLooping = function(func) {
        return this.onSound(bindings.soundEvent_Looping, func);
    }
	bindings.Sound.prototype.onLooping = soundManagerProto.onLooping;
    if(bindings.SoundEmitter)bindings.SoundEmitter.prototype.onLooping=soundManagerProto.onLooping;

    // Sound.onFailedToPlay(function)
// @pdg-member {"name":"SoundManager.onFailedToPlay","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"func","type":"function"}]}
// @pdg-member {"name":"Sound.onFailedToPlay","type":"function","brief":"","returns":"object IEventHandler","params":[{"name":"func","type":"function"}]}
    soundManagerProto.onFailedToPlay = function(func) {
        return this.onSound(bindings.soundEvent_FailedToPlay, func);
    }
	bindings.Sound.prototype.onFailedToPlay = soundManagerProto.onFailedToPlay;
    if(bindings.SoundEmitter)bindings.SoundEmitter.prototype.onFailedToPlay=soundManagerProto.onFailedToPlay;

} // !sound undefined


// debugger support

if (!jsc && !inbrowser) {
    bindings.onKeyPress(function(evt) {
        if (evt.ctrl && evt.unicode == bindings.key_Delete) {
            // start the debugger
            bindings.openDebugger();
            return true; // we handled this event, don't pass it on
        } else if (evt.alt && evt.unicode == bindings.key_Escape) {
            // open up a console
            bindings.openConsole();
            return true; // we handled this event, don't pass it on
        }
        return false;
    });
}

// Copy everything from process.pdg to module.exports for compatibility
_debug_log('[PDG] pdg.js: Final step - copying from bindings to module.exports');
_debug_log('[PDG] pdg.js: process.pdg has ' + Object.keys(process.pdg).length + ' properties before copy');
_debug_log('[PDG] pdg.js: bindings has ' + Object.keys(bindings).length + ' properties before copy');
// console.log('[PDG] pdg.js: process.pdg has tm?', typeof bindings.tm);
// console.log('[PDG] pdg.js: process.pdg has getResourceManager?', typeof bindings.getResourceManager);

// Shared borrowed-pose facade for V8, JSC and WebAssembly.
(function() {
var proto = bindings.Sprite && bindings.Sprite.prototype;
if (!proto || typeof proto.addAnimationModifier !== 'function') return;
var depth = 0;
function integer(value, low, high, label) {
    if (typeof value !== 'number' || !isFinite(value) || Math.floor(value) !== value ||
        value < low || value > high)
        throw new RangeError('Invalid ' + label);
    return value;
}
function transform(value) {
    var result = {};
    ['x', 'y', 'rotation', 'scaleX', 'scaleY', 'alpha'].forEach(function(key) {
        if (!value || typeof value[key] !== 'number' || !isFinite(value[key]))
            throw new TypeError('Invalid transform ' + key);
        result[key] = value[key];
    });
    if (result.alpha < 0 || result.alpha > 1) throw new RangeError('Invalid transform alpha');
    return result;
}
function compose(parent, local) {
    var c = Math.cos(parent.rotation), s = Math.sin(parent.rotation);
    return transform({
        x: parent.x + local.x * parent.scaleX * c - local.y * parent.scaleY * s,
        y: parent.y + local.x * parent.scaleX * s + local.y * parent.scaleY * c,
        rotation: parent.rotation +
            (parent.scaleX * parent.scaleY < 0 ? -local.rotation : local.rotation),
        scaleX: parent.scaleX * local.scaleX,
        scaleY: parent.scaleY * local.scaleY,
        alpha: parent.alpha * local.alpha
    });
}


['seekAnimation', 'transitionToAnimation'].forEach(function(name) {
    var original = proto[name];
    proto[name] = function(clip, seconds, duration) {
        if (arguments.length === 1 && clip === null) return original.call(this, null);
        if (depth) throw new Error(name + ' must occur outside an animation modifier');
        if (typeof clip !== 'string' || typeof seconds !== 'number' || !isFinite(seconds))
            throw new TypeError('Animation clip and finite seconds are required');
        if (name === 'transitionToAnimation') {
            if (typeof duration !== 'number' || !isFinite(duration) || duration < 0)
                throw new TypeError('Transition duration must be nonnegative seconds');
            return original.call(this, clip, seconds, duration);
        }
        return original.call(this, clip, seconds);
    };
});


function finiteTarget(value, label) {
    if (typeof value !== 'number' || !isFinite(value)) throw new TypeError('Invalid ' + label);
    return value;
}
function positiveTime(value) {
    finiteTarget(value, 'seconds');
    if (value < 0) throw new RangeError('Seconds must be nonnegative');
    return value;
}
// @pdg-class {"name":"AnimationSpringTarget"}
bindings.AnimationSpringTarget = function AnimationSpringTarget(mass, stiffness, damping) {
    if (!(this instanceof bindings.AnimationSpringTarget))
        return new bindings.AnimationSpringTarget(mass, stiffness, damping);
    if (arguments.length === 1 && mass === null)
        mass = undefined;  // runtime API metadata inspection
    mass = typeof mass === 'undefined' ? 1 : finiteTarget(mass, 'mass');
    stiffness = typeof stiffness === 'undefined' ? 100 : finiteTarget(stiffness, 'stiffness');
    damping = typeof damping === 'undefined' ? 20 : finiteTarget(damping, 'damping');
    if (mass <= 0 || stiffness < 0 || damping < 0 || !isFinite(stiffness / mass) ||
        !isFinite(damping / mass) || !isFinite(Math.pow(damping / (2 * mass), 2)))
        throw new RangeError('Invalid spring coefficients');
    var state = {x: 0, y: 0, velocityX: 0, velocityY: 0};
    function copy() {
        return {x: state.x, y: state.y, velocityX: state.velocityX, velocityY: state.velocityY};
    }
    function setState(value) {
        var next = {};
        Object.keys(state).forEach(function(key) {
            next[key] = finiteTarget(value[key], 'spring ' + key);
        });
        state = next;
    }
    function step(position, velocity, target, dt) {
        var a = damping / (2 * mass), w2 = stiffness / mass, disc = a * a - w2,
            y = position - target, v = velocity, nextY, nextV;
        if (stiffness === 0) {
            if (damping === 0) {
                nextY = y + v * dt;
                nextV = v;
            } else {
                var factor = Math.exp(-damping / mass * dt);
                nextY = y + v * (-Math.expm1(-damping / mass * dt)) / (damping / mass);
                nextV = v * factor;
            }
        } else if (Math.abs(disc) <= 1e-12 * Math.max(1, w2)) {
            var b = v + a * y, e = Math.exp(-a * dt);
            nextY = e * (y + b * dt);
            nextV = e * (v - a * b * dt);
        } else if (disc < 0) {
            var w = Math.sqrt(-disc), c = Math.cos(w * dt), s = Math.sin(w * dt),
                e = Math.exp(-a * dt);
            nextY = e * (y * c + (v + a * y) * s / w);
            nextV = e * (v * c - (a * v + w2 * y) * s / w);
        } else {
            var d = Math.sqrt(disc), r1 = -w2 / (a + d), r2 = -a - d, c1 = (v - r2 * y) / (r1 - r2),
                c2 = y - c1, e1 = Math.exp(r1 * dt), e2 = Math.exp(r2 * dt);
            nextY = c1 * e1 + c2 * e2;
            nextV = r1 * c1 * e1 + r2 * c2 * e2;
        }
        return [target + nextY, nextV];
    }
    Object.assign(this, {
        getState: copy,
        setState: setState,
        applyImpulse: function(x, y) {
            finiteTarget(x, 'impulse');
            finiteTarget(y, 'impulse');
            var next = copy();
            next.velocityX += x / mass;
            next.velocityY += y / mass;
            setState(next);
        },
        update: function(x, y, deltaSeconds) {
            finiteTarget(x, 'target');
            finiteTarget(y, 'target');
            positiveTime(deltaSeconds);
            if (deltaSeconds === 0) return copy();
            var px = step(state.x, state.velocityX, x, deltaSeconds),
                py = step(state.y, state.velocityY, y, deltaSeconds);
            setState({x: px[0], y: py[0], velocityX: px[1], velocityY: py[1]});
            return copy();
        }
    });
};
// @pdg-class {"name":"AnimationContactTarget"}
bindings.AnimationContactTarget = function AnimationContactTarget() {
    if (!(this instanceof bindings.AnimationContactTarget))
        return new bindings.AnimationContactTarget();
    var state = {x: 0, y: 0, influence: 0, locked: false}, support = 0, localX = 0, localY = 0,
        remaining = 0, duration = 0;
    function copy() {
        return {x: state.x, y: state.y, influence: state.influence, locked: state.locked};
    }
    function world(x, y) {
        finiteTarget(x, 'contact');
        finiteTarget(y, 'contact');
        state = {x: x, y: y, influence: 1, locked: true};
        support = 0;
        remaining = duration = 0;
    }
    function release(seconds) {
        seconds = typeof seconds === 'undefined' ? 0 : positiveTime(seconds);
        if (!state.locked) return;
        state.locked = false;
        support = 0;
        remaining = duration = seconds;
        if (seconds === 0) state.influence = 0;
    }
    Object.assign(this, {
        getState: copy,
        lockWorld: world,
        lockPlatform: function(x, y, id, frame) {
            integer(id, 1, 9007199254740991, 'support ID');
            frame = transform(frame);
            if (!frame.scaleX || !frame.scaleY) throw new RangeError('Singular platform frame');
            finiteTarget(x, 'contact');
            finiteTarget(y, 'contact');
            var dx = x - frame.x, dy = y - frame.y, c = Math.cos(frame.rotation),
                s = Math.sin(frame.rotation);
            var lx = finiteTarget((c * dx + s * dy) / frame.scaleX, 'platform x'),
                ly = finiteTarget((-s * dx + c * dy) / frame.scaleY, 'platform y');
            world(x, y);
            support = id;
            localX = lx;
            localY = ly;
        },
        release: release,
        update: function(deltaSeconds, contactActive, withinReach, id, frame, releaseSeconds) {
            positiveTime(deltaSeconds);
            releaseSeconds =
                typeof releaseSeconds === 'undefined' ? 0 : positiveTime(releaseSeconds);
            if (typeof contactActive !== 'boolean' || typeof withinReach !== 'boolean')
                throw new TypeError('Contact and reach flags must be boolean');
            id = typeof id === 'undefined' ? 0 : integer(id, 0, 9007199254740991, 'support ID');
            if (state.locked && (!contactActive || !withinReach || (support && support !== id)))
                release(releaseSeconds);
            if (state.locked && support) {
                frame = transform(frame);
                if (!frame.scaleX || !frame.scaleY) throw new RangeError('Singular platform frame');
                var point = compose(
                    frame, {x: localX, y: localY, rotation: 0, scaleX: 1, scaleY: 1, alpha: 1});
                state.x = point.x;
                state.y = point.y;
            }
            if (!state.locked && duration > 0) {
                remaining = Math.max(0, remaining - deltaSeconds);
                state.influence = remaining / duration;
            }
            return copy();
        }
    });
};
/* @pdg-member
{
  "name": "pdg.animationHasTag",
  "type": "function",
  "brief": "test an authored tag in an owned pose snapshot",
  "returns": "boolean",
  "params": [
    {
      "name": "pose",
      "type": "object"
    },
    {
      "name": "object",
      "type": "string"
    },
    {
      "name": "tag",
      "type": "string"
    }
  ]
}
*/
bindings.animationHasTag = function(pose, object, tag) {
    if (!pose || !Array.isArray(pose.tags) || typeof object !== 'string' || typeof tag !== 'string')
        throw new TypeError('Expected owned pose metadata and tag names');
    return pose.tags.some(function(group) {
        return group.object === object && group.tags.indexOf(tag) >= 0;
    });
};

var nativeDrawing = proto.addAnimationDrawable;
proto.addAnimationDrawable = function(callback, options) {
    if (arguments.length === 1 && callback === null) return nativeDrawing.call(this, null);
    if ((typeof callback !== 'function' && !(bindings.Drawing && callback instanceof bindings.Drawing)) || !options || typeof options !== 'object')
        throw new TypeError('Drawing or callback and options are required');
    var bone = rigBoneId(this,options.bone);
    var placement = typeof options.placement === 'undefined' ?
        bindings.animationDraw_AfterAll :
        integer(options.placement, 0, 4, 'drawing placement');
    var order = typeof options.order === 'undefined' ?
        0 :
        integer(options.order, -2147483648, 2147483647, 'drawing order');
    var slot = typeof options.slot === 'undefined' ? '' : options.slot;
    if (typeof slot !== 'string') throw new TypeError('Drawing slot must be a name');
    var bounds = options.bounds,
        uncullable = typeof options.uncullable === 'undefined' ? !bounds : options.uncullable;
    if (typeof uncullable !== 'boolean')
        throw new TypeError('Drawing uncullable flag must be boolean');
    var data = [bone, placement, order, uncullable ? 1 : 0];
    ['left', 'top', 'right', 'bottom'].forEach(function(key) {
        data.push(bounds ? finiteTarget(bounds[key], 'drawing bounds') : 0);
    });
    data.push(typeof options.strokeSpace === 'undefined' ? bindings.animationStroke_PortPixels :
        integer(options.strokeSpace, 0, 1, 'drawing stroke space'));
    if (typeof callback !== 'function') return nativeDrawing.call(this, callback, data, slot);
    function bridge(snapshot, local, rig, world) {
        var active = true;
        function check() {
            if (!active) throw new Error('Animation drawing context has expired');
        }
        var context = Object.freeze({
            getTransform: function(space) {
                check();
                space = typeof space === 'undefined' ? bindings.animationSpace_World :
                    integer(space, 0, 2, 'drawing coordinate space');
                return transform([local, rig, world][space]);
            },
            copyPose: function() { check(); return JSON.parse(JSON.stringify(snapshot)); }
        });
        ++depth;
        try {
            var result = callback(context);
            if (result && typeof result.then === 'function') {
                if (typeof result.catch === 'function') result.catch(function() {});
                throw new Error('Animation drawing callbacks must be synchronous');
            }
            if (result !== null && !(bindings.Drawing && result instanceof bindings.Drawing))
                throw new TypeError('Animation drawing callback must return a Drawing or null');
            return result;
        } catch (error) {
            return String(error && error.message ? error.message : error);
        } finally {
            active = false;
            --depth;
        }
    }
    return nativeDrawing.call(this, bridge, data, slot);
};
['removeAnimationDrawable', 'getAnimationDrawableError'].forEach(function(name) {
    var original = proto[name];
    proto[name] = function(id) {
        if (arguments.length === 1 && id === null) return original.call(this, null);
        return original.call(this, integer(id, 1, 4294967295, 'drawable ID'));
    };
});
var nativeDrawingEnabled = proto.setAnimationDrawableEnabled;
proto.setAnimationDrawableEnabled = function(id, enabled) {
    if (arguments.length === 1 && id === null) return nativeDrawingEnabled.call(this, null);
    integer(id, 1, 4294967295, 'drawable ID');
    if (typeof enabled !== 'boolean') throw new TypeError('Drawable enabled flag must be boolean');
    return nativeDrawingEnabled.call(this, id, enabled);
};


var nativeGeneratedPhysical = proto.setupRigPhysics;
proto.setupRigPhysics = function(totalMass, unitsPerMeter) {
    if (arguments.length === 1 && totalMass === null) return nativeGeneratedPhysical.call(this, null);
    unitsPerMeter = typeof unitsPerMeter === 'undefined' ? 1 : unitsPerMeter;
    if (typeof totalMass !== 'number' || !isFinite(totalMass) || totalMass <= 0 ||
        typeof unitsPerMeter !== 'number' || !isFinite(unitsPerMeter) || unitsPerMeter <= 0)
        throw new TypeError('Total mass and unitsPerMeter must be finite positive numbers');
    if (depth) throw new Error('Physical rig changes must occur outside modifiers');
    nativeGeneratedPhysical.call(this,totalMass,unitsPerMeter); return this;
};
var nativePhysicalRoot = proto.setRigPhysicsRoot;
var nativeAttachPhysicalPart=proto.attachRigPhysicsPart;
proto.attachRigPhysicsPart=function(part,parent) {
    if(arguments.length===1 && part===null)return nativeAttachPhysicalPart.call(this,null);
    if(!(part instanceof bindings.Part) || (parent!=null && !(parent instanceof bindings.Part)))throw new TypeError('Expected Part objects');
    if(depth)throw new Error('Change rig membership outside modifiers');
    nativeAttachPhysicalPart.call(this,part,parent==null?null:parent);return this;
};
var nativeDetachPhysicalPart=proto.detachRigPhysicsPart;
proto.detachRigPhysicsPart=function(part,includeDescendants) {
    if(arguments.length===1 && part===null)return nativeDetachPhysicalPart.call(this,null);
    if(!(part instanceof bindings.Part))throw new TypeError('Expected a Part');
    if(typeof includeDescendants==='undefined')includeDescendants=true;
    if(typeof includeDescendants!=='boolean')throw new TypeError('includeDescendants must be boolean');
    if(depth)throw new Error('Change rig membership outside modifiers');
    nativeDetachPhysicalPart.call(this,part,includeDescendants);return this;
};
var nativeIsPhysicalPartAttached=proto.isRigPhysicsPartAttached;
proto.isRigPhysicsPartAttached=function(part) {
    if(arguments.length===1 && part===null)return nativeIsPhysicalPartAttached.call(this,null);
    if(!(part instanceof bindings.Part))throw new TypeError('Expected a Part');
    return nativeIsPhysicalPartAttached.call(this,part);
};
proto.setRigPhysicsRoot = function(bone) {
    if (arguments.length === 1 && bone === null) return nativePhysicalRoot.call(this,null);
    bone=rigBoneId(this,bone);
    if (depth) throw new Error('Physical root changes must occur outside modifiers');
    nativePhysicalRoot.call(this,bone); return this;
};
var nativeClearPhysicalRoot = proto.clearRigPhysicsRoot;
proto.clearRigPhysicsRoot = function() {
    if (arguments.length === 1 && arguments[0] === null) return nativeClearPhysicalRoot.call(this,null);
    if (depth) throw new Error('Physical root changes must occur outside modifiers');
    nativeClearPhysicalRoot.call(this); return this;
};

function physicalNumber(value, fallback) {
    if(value===undefined)value=fallback;
    if(typeof value!=='number'||!isFinite(value))throw new TypeError('Physical values must be finite numbers');
    return value;
}
function physicalSelection(sprite, bone, descendants, required) {
    if (typeof descendants !== 'undefined' && typeof descendants !== 'boolean') throw new TypeError('includeDescendants must be boolean');
    if (bone === undefined && !required) return -1;
    return rigBoneId(sprite,bone);
}
var nativePhysicalMode=proto.setRigPhysicsMode;
proto.setRigPhysicsMode=function(mode,bone,descendants,seconds,direction) {
    if(arguments.length===1 && mode===null)return nativePhysicalMode.call(this,null);
    integer(mode,0,2,'animation physics mode');
    bone=physicalSelection(this,bone,descendants,false);
    seconds=seconds===undefined?0.5:physicalNumber(seconds);
    if(seconds<0)throw new TypeError('Recovery duration must be nonnegative seconds');
    direction=direction===undefined?bindings.rotationDirection_AsSpecified:integer(direction,0,3,'rotation direction');
    if(depth)throw new Error('Physical control changes must occur outside modifiers');
    nativePhysicalMode.call(this,mode,bone,descendants===true,seconds,direction);return this;
};
var nativeGetPhysicalMode=proto.getRigPhysicsMode;
proto.getRigPhysicsMode=function(bone,descendants) {
    if(arguments.length===1 && bone===null)return nativeGetPhysicalMode.call(this,null);
    return nativeGetPhysicalMode.call(this,physicalSelection(this,bone,descendants,false),descendants===true);
};
var nativeDriveSettings=proto.setRigPhysicsDriveSettings;
proto.setRigPhysicsDriveSettings=function(settings,bone,descendants) {
    if(arguments.length===1 && settings===null)return nativeDriveSettings.call(this,null);
    if(!settings || typeof settings!=='object' || Array.isArray(settings))throw new TypeError('Drive settings object required');
    bone=physicalSelection(this,bone,descendants,false);
    var force=physicalNumber(settings.maxForce),torque=physicalNumber(settings.maxTorque),frequency=physicalNumber(settings.frequency,4),damping=physicalNumber(settings.dampingRatio,1);
    if(force<0 || torque<0 || frequency<=0 || damping<0)throw new TypeError('Invalid drive settings');
    var direction=settings.direction===undefined?bindings.rotationDirection_Shortest:integer(settings.direction,0,3,'rotation direction');
    if(depth)throw new Error('Physical control changes must occur outside modifiers');
    nativeDriveSettings.call(this,force,torque,frequency,damping,direction,bone,descendants===true);return this;
};
var nativeGetDriveSettings=proto.getRigPhysicsDriveSettings;
proto.getRigPhysicsDriveSettings=function(bone) {
    if(arguments.length===1 && bone===null)return nativeGetDriveSettings.call(this,null);
    var values=nativeGetDriveSettings.call(this,physicalSelection(this,bone,undefined,true));
    return values===null?null:{maxForce:values[0],maxTorque:values[1],frequency:values[2],dampingRatio:values[3],direction:values[4]};
};
var nativeDisablePhysical = proto.removeRigPhysics;
proto.removeRigPhysics = function(seconds,direction) {
    if (arguments.length===1 && seconds === null) return nativeDisablePhysical.call(this, null);
    seconds = typeof seconds === 'undefined' ? 0.5 : seconds;
    if (typeof seconds !== 'number' || !isFinite(seconds) || seconds < 0)
        throw new TypeError('Recovery duration must be nonnegative seconds');
    direction=direction===undefined?bindings.rotationDirection_AsSpecified:integer(direction,0,3,'rotation direction');
    if (depth) throw new Error('Physical rig changes must occur outside modifiers');
    return nativeDisablePhysical.call(this, seconds,direction);
};







var nativeAdd = proto.addAnimationModifier;
proto.addAnimationModifier = function(callback, stage, order) {
    if (arguments.length === 1 && callback === null) return nativeAdd.call(this, null);
    if (typeof callback !== 'function') throw new TypeError('A modifier callback is required');
    stage = typeof stage === 'undefined' ? bindings.animationStage_PreConstraint :
                                           integer(stage, 0, 2, 'modifier stage');
    order = typeof order === 'undefined' ?
        0 :
        integer(order, -2147483648, 2147483647, 'modifier order');
    var sprite=this;
    return nativeAdd.call(this, function(snapshot, context) {
        var active = true;
        function valid() {
            if (!active) throw new Error('Animation pose view has expired; retain copy() instead');
        }
        function boneId(id) {
            valid();
            return rigBoneId(sprite,id,snapshot.bones.map(function(bone){return bone.name;}));
        }
        var view = {
            copy: function() {
                valid();
                return JSON.parse(JSON.stringify(snapshot));
            },
            getLocalTransform: function(id) {
                return transform(snapshot.bones[boneId(id)]);
            },
            setLocalTransform: function(id, value) {
                id = boneId(id);
                var next = transform(value);
                Object.keys(next).forEach(function(key) {
                    snapshot.bones[id][key] = next[key];
                });
            },
            rotateLocal: function(id, angle) {
                if (typeof angle !== 'number' || !isFinite(angle))
                    throw new TypeError('Invalid angle');
                var value = this.getLocalTransform(id);
                value.rotation += angle;
                this.setLocalTransform(id, value);
            },
            getTransform: function(id, space) {
                id = boneId(id);
                space = typeof space === 'undefined' ? bindings.animationSpace_Local :
                                                       integer(space, 0, 2, 'animation space');
                if (space === bindings.animationSpace_Local) return transform(snapshot.bones[id]);
                var chain = [], parent = id;
                while (parent !== null) {
                    chain.push(snapshot.bones[parent]);
                    parent = snapshot.bones[parent].parent;
                }
                var result = space === bindings.animationSpace_World ?
                    transform(context.root) :
                    {x: 0, y: 0, rotation: 0, scaleX: 1, scaleY: 1, alpha: 1};
                for (var i = chain.length - 1; i >= 0; --i) result = compose(result, chain[i]);
                return result;
            }
        };
        Object.freeze(context.root);
        Object.freeze(context);
        Object.freeze(view);
        ++depth;
        try {
            var result = callback(view, context);
            if (result && typeof result.then === 'function') {
                if (typeof result.catch === 'function') result.catch(function() {});
                throw new TypeError('Animation modifiers must be synchronous');
            }
            return snapshot.bones;
        } catch (error) {
            // Catch before crossing the WebAssembly import boundary so native
            // rollback and RAII always run, even when JavaScript throws.
            try {
                return String(error && error.message || error);
            } catch (ignored) {
                return 'Animation modifier script failed';
            }
        } finally {
            active = false;
            --depth;
        }
    }, stage, order);
};
// Destructive owner/playback changes cannot invalidate an executing callback.
// Registration and source changes use the native deferred mutation queue.
function guard(owner, names) {
    names.forEach(function(name) {
        var original = owner[name];
        if (typeof original !== 'function') return;
        owner[name] = function() {
            if (depth) throw new Error(name + ' must occur outside an animation modifier');
            return original.apply(this, arguments);
        };
    });
}
guard(bindings, ['cleanupLayer']);
guard(bindings.SpriteLayer.prototype, [
    'addSprite', 'addSpriteInFrontOf', 'removeSprite', 'removeAllSprites', 'createSprite',
    'createSpriteFromSpriterFile', 'createSpriteFromSpriterEntity'
]);
guard(proto, [
    'enableAnimationPose', 'disableAnimationPose', 'activateSubEntity', 'startAnimation',
    'blendToAnimation', 'pauseAnimation', 'resumeAnimation', 'stopAnimation',
    'setAnimationBoneTransform', 'clearAnimationBoneTransforms', 'getAttachPoint', 'hasAttachPoint',
    'getSpriterCollisionBox', 'isSpriterCollisionActive', 'checkSpriterCollisionBoxPointCollision'
]);
var nativeSource = proto.setAnimationSource;
proto.setAnimationSource = function(source) {
    if (arguments.length === 1 && source === null) return nativeSource.call(this, null);
    return nativeSource.call(this, integer(source, 0, 2, 'animation source'));
};
['removeAnimationModifier', 'getAnimationModifierError'].forEach(function(name) {
    var original = proto[name];
    proto[name] = function(id) {
        if (arguments.length === 1 && id === null) return original.call(this, null);
        return original.call(this, integer(id, 1, 4294967295, 'modifier ID'));
    };
});
})();

if (inbrowser && bindings.Animated) {
    (function() {
        const registrations = new WeakMap();
        function IAnimationHelper(callback) {
            if (!new.target || typeof callback !== 'function')
                throw new TypeError('IAnimationHelper requires an animation callback');
            this.animate = callback;
        }
        bindings.IAnimationHelper = IAnimationHelper;
        const proto = bindings.Animated.prototype;
        proto.addAnimationHelper = function(helper) {
            if (!(helper instanceof IAnimationHelper)) throw new TypeError('Expected IAnimationHelper');
            let active = registrations.get(this);
            if (!active) { active = new Map(); registrations.set(this, active); }
            if (active.has(helper)) return this;
            const owner = this;
            const id = this._addBrowserAnimationHelper(function(seconds) {
                let keep = false;
                try { keep = Boolean(helper.animate.call(helper, owner, seconds)); }
                catch (error) { console.error('Animation helper failed:', error); }
                if (!keep && active.get(helper) === id) active.delete(helper);
                return keep;
            });
            active.set(helper, id);
            return this;
        };
        proto.removeAnimationHelper = function(helper) {
            const active = registrations.get(this), id = active && active.get(helper);
            if (id !== undefined) { this._removeBrowserAnimationHelper(id); active.delete(helper); }
            return this;
        };
        proto.clearAnimationHelpers = function() {
            this._clearAnimationHelpers();
            const active = registrations.get(this);
            if (active) active.clear();
            return this;
        };
        const easingIds = new Map();
        bindings.registerEasingFunction = function(callback) {
            if (typeof callback !== 'function') throw new TypeError('Expected an easing callback');
            if (easingIds.has(callback)) return easingIds.get(callback);
            const id = bindings._registerBrowserEasing(function(t, begin, change, duration) {
                try {
                    const result = callback(t, begin, change, duration);
                    if (typeof result === 'number' && Number.isFinite(result)) return result;
                    throw new TypeError('Easing callback must return a finite number');
                } catch (error) {
                    console.error('Easing callback failed:', error);
                    return duration > 0 ? begin + change * t / duration : begin + change;
                }
            });
            easingIds.set(callback, id);
            return id;
        };
    })();
}

// Retain one JavaScript identity for each native Part/body. Factories hand back
// retained handles; discard duplicate handles, never the owner's reference.
if (inbrowser && bindings.Part && bindings.PhysicsBody) {
    (function() {
        function canonical(value) { return require('pdg_em_runtime').canonicalRetained(bindings, value); }
        bindings._canonicalPhysicsOwner = canonical;
        const NativeSprite = bindings.Sprite;
        function Sprite() {
            if (!new.target) throw new TypeError('Sprite requires new');
            return canonical(new NativeSprite());
        }
        Sprite.prototype = NativeSprite.prototype;
        Object.setPrototypeOf(Sprite, NativeSprite);
        bindings.Sprite = Sprite;
        function integer(value, min, max, label) {
            if (!Number.isInteger(value) || value < min || value > max)
                throw new RangeError('Expected ' + label + ' integer');
            return value;
        }
        function space(value) { return integer(value === undefined ? 0 : value, 0, 2, 'partSpace'); }
        function id(value) { return integer(value, 0, 4294967295, 'ID'); }
        const sprite = Sprite.prototype, part = bindings.Part.prototype, body = bindings.PhysicsBody.prototype;
        const getAttachedSprite = sprite.getAttachedSprite;
        if (getAttachedSprite) sprite.getAttachedSprite = function(name) {
            return canonical(getAttachedSprite.call(this, name));
        };
        body.setBreakAngularSpeed = function(speed, reference) {
            if (arguments.length < 1 || arguments.length > 2 || typeof speed !== 'number' || !Number.isFinite(speed))
                throw new TypeError('Expected an angular speed and optional PhysicsBody');
            if (reference != null && !(reference instanceof bindings.PhysicsBody)) throw new TypeError('Expected PhysicsBody reference');
            this._setBreakAngularSpeed(speed, reference == null ? null : reference);
            return this;
        };
        body.setDriveTarget = function(point, radians, maxForce, maxTorque, frequency, dampingRatio, direction) {
            if (arguments.length < 4) throw new TypeError('setDriveTarget requires position, angle and both force limits');
            [radians, maxForce, maxTorque, frequency === undefined ? 4 : frequency, dampingRatio === undefined ? 1 : dampingRatio].forEach(function(value) {
                if (typeof value !== 'number' || !Number.isFinite(value)) throw new TypeError('Expected finite drive numbers');
            });
            this._setDriveTarget(point,radians,maxForce,maxTorque,frequency === undefined ? 4 : frequency,
                dampingRatio === undefined ? 1 : dampingRatio,integer(direction === undefined ? 1 : direction,0,3,'rotationDirection'));
            return this;
        };
        const removePart = sprite.removePart, removeForce = body.removeForce;
        sprite.transferPart = function(value, descendants) {
            if (!(value instanceof bindings.Part)) throw new TypeError('Expected a Part');
            if (descendants !== undefined && typeof descendants !== 'boolean') throw new TypeError('Expected includeDescendants boolean');
            return canonical(this._transferPart(value, descendants === undefined ? true : descendants));
        };
        sprite.removePart = function(value) { return removePart.call(this, id(value)); };
        body.removeForce = function(value) { return removeForce.call(this, id(value)); };
        const getPart = sprite.getPart;
        sprite.getPart = function(value) { return getPart.call(this, id(value)); };

        part.bindToBone = function(value) { this._bindToBone(id(value)); return this; };
        part.setParentPart = function(parent) { this._setParentPart(parent || null); return this; };
        part.getTransform = function(value) { return this._getTransform(space(value)); };
        part.getContentBounds = function(value) { return new bindings.Rect(this._getContentBounds(space(value))); };
        part.attachSprite = function(child, placement, mount) {
            return canonical(this._attachSprite(child, integer(placement === undefined ? 0 : placement, 0, 1, 'placement'), mount || null));
        };






        [sprite, part, bindings.Particle && bindings.Particle.prototype].filter(Boolean).forEach(function(proto) {
            const read = proto._readPhysics;
            proto._readPhysics = function() { return canonical(read.call(this)); };
        });

        body.setMode = function(mode) { this._setMode(integer(mode, 1, 3, 'body mode')); return this; };

        body.setVelocity = function(x, y) { this._setVelocity(typeof x === 'number' ? { x: x, y: y } : x); return this; };
// @pdg-member {"name":"AnimationSpringTarget.applyImpulse","type":"function","brief":"apply an impulse to the spring target","params":[{"name":"x","type":"number"},{"name":"y","type":"number"}],"instance":true}
        body.applyImpulse = function(value, point) {
            if (point === undefined) this._applyImpulse(value); else this._applyImpulseAt(value, point);
            return this;
        };
        body.applyForce = function(value, seconds, delay, point) {
            return point === undefined ? this._applyForce(value, seconds, delay === undefined ? 0 : delay)
                : this._applyForceAt(value, seconds, delay === undefined ? 0 : delay, point);
        };
        body.applyTorque = function(value, seconds, delay) { return this._applyTorque(value, seconds, delay === undefined ? 0 : delay); };
    })();
}

if (inbrowser && bindings.Collider) {
    const canonical = bindings._canonicalPhysicsOwner;
    const collider = bindings.Collider.prototype;
    function unsigned(value) {
        if (!Number.isInteger(value) || value < 0 || value > 4294967295)
            throw new RangeError('Expected an unsigned 32-bit integer');
        return value;
    }
    [bindings.Sprite, bindings.Part, bindings.Particle].filter(Boolean).forEach(function(type) {
        const read = type.prototype._readCollider;
        type.prototype._readCollider = function() { return canonical(read.call(this)); };
    });
    ["setCategory", "setCollisionMask", "setGroup", "setPolygon"].forEach(function(name) {
        collider[name] = function() { this['_' + name].apply(this, arguments); return this; };
    });
    ['setCircle','addCircle'].forEach(function(name) {
        collider[name] = function(radius, center) { const result = this['_' + name](radius, center === undefined ? {x:0,y:0} : center); return name === 'setCircle' ? this : result; };
    });
    ["addPolygon", "removeShape", "getShapeId"].forEach(function(name) {
        collider[name] = function() { return this['_' + name].apply(this, arguments); };
    });
    ['setCategory','setCollisionMask','setGroup'].forEach(function(name) {
        collider[name] = function(value) { this['_' + name](unsigned(value)); return this; };
    });
    ['getShapeId','removeShape','isSourceShape','getShapeName','getShapeType','getCircleRadius','getCapsuleRadius'].forEach(function(name) {
        collider[name] = function(value) { return this['_' + name](unsigned(value)); };
    });
    ['getCapsuleStart','getCapsuleEnd'].forEach(function(name) {
        collider[name] = function(value) { return new bindings.Point(this['_' + name](unsigned(value))); };
    });
    collider.addPolygon = function(vertices) {
        if (!Array.isArray(vertices)) throw new TypeError('Expected an array of Points');
        return this._addPolygon(vertices);
    };
    function alphaThreshold(value) {
        if(value===undefined)return 128;
        if(!Number.isInteger(value)||value<1||value>255)throw new RangeError('Expected an integer alpha threshold from 1 to 255');
        return value;
    }
    ['setImageMask','addImageMask'].forEach(function(name) {
        collider[name]=function(image,bounds,threshold) {
            const result=this['_'+name](image,bounds,alphaThreshold(threshold));
            return name==='setImageMask'?this:result;
        };
    });
    bindings.Part.prototype.setupFrameCollider=bindings.Sprite.prototype.setupFrameCollider=function(mode,threshold) {
        return canonical(this._setupFrameCollider(mode===undefined?1:unsigned(mode),alphaThreshold(threshold)));
    };
    bindings.Sprite.prototype.setFrameCollisionMask=function(image,mask) { this._setFrameCollisionMask(image,mask);return this; };
    collider.setContactHandler=function(callback) {
        if(callback!==null && typeof callback!=='function') throw new TypeError('Expected a function or null');
        this._setContactHandler(callback===null?null:function(event) {
// @pdg-member {"name":"Sprite.collider","type":"object Collider","readonly":true}
// @pdg-member {"name":"Particle.collider","type":"object Collider","readonly":true}
// @pdg-member {"name":"Part.collider","type":"object Collider","readonly":true}
            event.collider=canonical(event.collider);event.other=canonical(event.other);callback(event);
        });return this;
    };
    collider.setCollisionFilter=function(callback) {
        if(callback!==null && typeof callback!=='function') throw new TypeError('Expected a function or null');
        this._setCollisionFilter(callback===null?null:function(a,b) {return callback(canonical(a),canonical(b));});return this;
    };



}

// Particle constructors and factories preserve one identity per live native object.
if (bindings.Particle && bindings.ParticleEmitter) {
    if (inbrowser) {
        const canonical = bindings._canonicalPhysicsOwner;
        function uint(value) {
            if (!Number.isInteger(value) || value < 0 || value > 4294967295) throw new RangeError('Expected uint32');
            return value;
        }
        ['Particle', 'ParticleEmitter'].forEach(function(name) {
            const Native = bindings[name];
            const Construct = function() {
                if (!new.target) throw new TypeError(name + ' requires new');
                return canonical(new Native());
            };
            Construct.prototype = Native.prototype; Object.setPrototypeOf(Construct, Native); bindings[name] = Construct;
        });
        const particle = bindings.Particle.prototype, emitter = bindings.ParticleEmitter.prototype;


        emitter.setSeed = function(seed) { this._setSeed(uint(seed)); return this; };
        emitter.setParticleSpeed = function(min, max) { this._setParticleSpeed(min, max === undefined ? min : max); return this; };
        emitter.emit = function(count) { return this._emit(uint(count === undefined ? 1 : count)); };
        const layer = bindings.SpriteLayer.prototype;
        const getNthParticle = layer.getNthParticle;
        layer.getNthParticle = function(index) { return getNthParticle.call(this, uint(index)); };
        layer.setMaxParticles = function(count) { this._setMaxParticles(uint(count)); return this; };
    }
// @pdg-member {"name":"Particle.emitter","type":"object ParticleEmitter","readonly":true}
    Object.defineProperty(bindings.Particle.prototype, 'emitter', {
        get: function() { return this.getParticleEmitter(); }, enumerable: true
    });
}

// Collision ownership is optional and read-only, like body ownership.
if (bindings.Collider && bindings.Sprite) {
    const noCollider = new bindings.Sprite()._readCollider();
// @pdg-member {"name":"Collider.NoCollider","type":"object Collider","readonly":true,"static":true}
    Object.defineProperty(bindings.Collider, 'NoCollider', { value: noCollider, enumerable: true });
    [bindings.Sprite, bindings.Part, bindings.Particle].filter(Boolean).forEach(function(type) {
        if (!type) return;
        Object.defineProperty(type.prototype, 'collider', {
            get: function() { return this._readCollider(); }, enumerable: true
        });
    });
}
// Optional Animated IK endpoint. Reading never registers an IK chain.
if(bindings.IKTarget && bindings.Part){
    const owner=new bindings.Sprite(),part=inbrowser?owner._createPart('_NoIK'):owner.createPart('_NoIK');
    const retainIK=value=>inbrowser?require('pdg_em_runtime').canonicalRetained(bindings,value):value;
    const noIK=retainIK(invokePrivateBinding(part, "_readIK"));if(inbrowser)owner._removePart(part.getId());else owner.removePart(part.getId());
    for(const name of ['moveTo','moveBy','rotateTo','rotateBy','setLocation','setRotation','playScript']){
        const method=bindings.IKTarget.prototype[name];
        bindings.IKTarget.prototype[name]=function(...args){if(!this.isPresent())return this;const result=method.apply(this,args);invokePrivateBinding(this, "_activate", name==='rotateTo'||name==='rotateBy'||name==='setRotation');return result;};
    }
    Object.defineProperty(bindings.IKTarget,'NoIK',{value:noIK,enumerable:true});
    Object.defineProperty(bindings,'NoIK',{value:noIK,enumerable:true});
    Object.defineProperty(bindings.Part.prototype,'ik',{get:function(){return retainIK(invokePrivateBinding(this, "_readIK"));},enumerable:true});
}
// @pdg-member {"name":"Part.ik","type":"object IKTarget","readonly":true}
// @pdg-member {"name":"IKTarget.NoIK","type":"object IKTarget","readonly":true,"static":true}
// Body ownership is deliberately absent from Animated and SpriteLayer.
if (bindings.PhysicsBody && bindings.Sprite) {
    const noPhysics = new bindings.Sprite()._readPhysics();
// @pdg-member {"name":"PhysicsBody.NoPhysics","type":"object PhysicsBody","readonly":true,"static":true}
    Object.defineProperty(bindings.PhysicsBody, 'NoPhysics', {
        value: noPhysics, enumerable: true
    });
    Object.defineProperty(bindings, 'NoPhysics', { value: noPhysics, enumerable: true });
    [bindings.Sprite, bindings.Part, bindings.Particle].filter(Boolean).forEach(function(type) {
        if (!type) return;
        const read = type.prototype._readPhysics;
// @pdg-member {"name":"Sprite.physics","type":"object PhysicsBody","readonly":true}
// @pdg-member {"name":"Particle.physics","type":"object PhysicsBody","readonly":true}
// @pdg-member {"name":"Part.physics","type":"object PhysicsBody","readonly":true}
        Object.defineProperty(type.prototype, 'physics', {
            get: function() { return read.call(this); },
            enumerable: true
        });
    });
}

if (typeof module !== 'undefined' && module.exports) {
    for (var key in process.pdg) {
        if (bindings.hasOwnProperty(key)) {
            // Copy property descriptor to preserve readonly/writable attributes
            var descriptor = Object.getOwnPropertyDescriptor(bindings, key);
            if (descriptor) {
                Object.defineProperty(module.exports, key, descriptor);
            } else {
                // Fallback to simple assignment if descriptor not available
                module.exports[key] = process.pdg[key];
            }
        }
    }
    _debug_log(
        '[PDG] pdg.js: Copied ' + Object.keys(process.pdg).length +
        ' properties to module.exports');
    _debug_log('[PDG] pdg.js: module.exports has tm? ' + typeof module.exports.tm);
    _debug_log('[PDG] pdg.js: typeof tm.onTimeout is ' + typeof module.exports.tm.onTimeout);
}

// Call scriptSetupCompleted after all JavaScript modules are loaded and prototypes are set up
_debug_log(
    '[PDG] pdg.js: About to call _finishedScriptSetup, bindings._finishedScriptSetup is ' +
    typeof bindings._finishedScriptSetup);
if (typeof bindings._finishedScriptSetup === 'function') {
    _debug_log('[PDG] pdg.js: Calling _finishedScriptSetup after modules loaded...');
    bindings._finishedScriptSetup();
    _debug_log('[PDG] pdg.js: _finishedScriptSetup completed');
} else {
    _debug_log('[PDG] pdg.js: _finishedScriptSetup is not available');
}

if(bindings.Collider) {
    ['addPolygon','setPolygon'].forEach(function(name) {
        const native=bindings.Collider.prototype[name];
        bindings.Collider.prototype[name]=function(polygon) {
            if(bindings.Polygon && polygon instanceof bindings.Polygon) {
                const points=[];for(let i=0;i<polygon.getPointCount();++i)points.push(polygon.getPoint(i));
                return native.call(this,points);
            }
            return native.apply(this,arguments);
        };
    });
}

// Camera browser handles share native identity across port attachments.
if (inbrowser && bindings.Camera) {
    (function() {
        const Native = bindings.Camera;
        function canonical(handle) { return require('pdg_em_runtime').canonicalRetained(bindings, handle); }
        function Camera() { return canonical(new Native()); }
        Camera.prototype=Native.prototype; Object.setPrototypeOf(Camera,Native); bindings.Camera=Camera;

        Camera.prototype.cutTo=function(destination) {
            if (arguments.length!==1 || !(destination instanceof Camera)) throw new TypeError('Expected one destination Camera');
            this._cutTo(destination);return this;
        };
        Camera.prototype.matchCutTo=function(destination,options) {
            if (!(destination instanceof Camera) || !options || typeof options!=='object') throw new TypeError('Expected destination Camera and matching options');
            if (!(options.matchSource instanceof bindings.Sprite) || !(options.matchTarget instanceof bindings.Sprite)) throw new TypeError('Expected matchSource and matchTarget Sprites');
            function number(name,fallback) {var value=options[name]===undefined?fallback:options[name];if(typeof value!=='number' || !Number.isFinite(value))throw new TypeError('Expected finite '+name);return value;}
            function boolean(name) {var value=options[name]===undefined?false:options[name];if(typeof value!=='boolean')throw new TypeError('Expected boolean '+name);return value;}
            var mode=number('mode',bindings.matchSource);
            if (!Number.isInteger(mode) || mode<bindings.matchSource || mode>bindings.matchTargetAndSize) throw new TypeError('Invalid camera match mode');
            var approach=number('approachEasing',bindings.easeInQuad),settle=number('settleEasing',bindings.easeOutQuad);
            if (!Number.isInteger(approach) || !Number.isInteger(settle)) throw new TypeError('Expected integer easing identifiers');
            this._matchCutTo(destination,options.matchSource,options.matchTarget,mode,number('approachSeconds',.4),number('settleSeconds',.4),boolean('settleReturnsCamera'),approach,settle);return this;
        };
        Camera.prototype.matchFadeTo=function(destination,options) {
            if (!(destination instanceof Camera) || !options || typeof options!=='object') throw new TypeError('Expected destination Camera and matching options');
            if (!(options.matchSource instanceof bindings.Sprite) || !(options.matchTarget instanceof bindings.Sprite)) throw new TypeError('Expected matchSource and matchTarget Sprites');
            function number(name,fallback) {var value=options[name]===undefined?fallback:options[name];if(typeof value!=='number' || !Number.isFinite(value))throw new TypeError('Expected finite '+name);return value;}
            function boolean(name) {var value=options[name]===undefined?false:options[name];if(typeof value!=='boolean')throw new TypeError('Expected boolean '+name);return value;}
            var mode=number('mode',bindings.matchSource);
            if (!Number.isInteger(mode) || mode<bindings.matchSource || mode>bindings.matchTargetAndSize) throw new TypeError('Invalid camera match mode');
            var approach=number('approachEasing',bindings.easeInQuad),settle=number('settleEasing',bindings.easeOutQuad);
            if (!Number.isInteger(approach) || !Number.isInteger(settle)) throw new TypeError('Expected integer easing identifiers');
            var fade=number('fadeEasing',bindings.linearTween);if (!Number.isInteger(fade)) throw new TypeError('Expected integer fadeEasing');
            this._matchFadeTo(destination,options.matchSource,options.matchTarget,mode,number('approachSeconds',.4),number('settleSeconds',.4),boolean('settleReturnsCamera'),approach,settle,number('fadeSeconds',.4),fade);return this;
        };
        Camera.prototype.transitionTo=function(destination,seconds,style,easing) {
            if (!(destination instanceof Camera)) throw new TypeError('Expected a destination Camera');
            if (typeof seconds!=='number') throw new TypeError('Expected numeric seconds');
            style=style===undefined?bindings.camera_Crossfade:style;
            easing=easing===undefined?bindings.easeInOutQuad:easing;
            if (!Number.isInteger(style) || !Number.isInteger(easing)) throw new TypeError('Expected integer style and easing');
            this._transitionTo(destination,seconds,style,easing);return this;
        };
        Camera.prototype.lumaFadeTo=function(destination,seconds,mask,softness,darkFirst,easing) {
            if (!(destination instanceof Camera)) throw new TypeError('Expected a destination Camera');
            mask=mask===undefined?null:mask; softness=softness===undefined?.1:softness; darkFirst=darkFirst===undefined?false:darkFirst; easing=easing===undefined?bindings.easeInOutQuad:easing;
            if (typeof seconds!=='number' || typeof softness!=='number' || typeof darkFirst!=='boolean' || !Number.isInteger(easing)) throw new TypeError('Invalid luma arguments');
            this._lumaFadeTo(destination,seconds,mask,softness,darkFirst,easing);return this;
        };
        Camera.prototype.whipPanTo=function(destination,seconds,style,blur,easing) {
            if (!(destination instanceof Camera)) throw new TypeError('Expected a destination Camera');
            style=style===undefined?bindings.camera_WhipLeft:style; blur=blur===undefined?0:blur; easing=easing===undefined?bindings.easeInOutQuad:easing;
            if (typeof seconds!=='number' || typeof blur!=='number' || !Number.isInteger(style) || !Number.isInteger(easing)) throw new TypeError('Invalid whip arguments');
            this._whipPanTo(destination,seconds,style,blur,easing);return this;
        };
        Camera.prototype.stopIt=function() {this._cameraStopIt();return this;};
        Camera.prototype.restartIt=function() {this._cameraRestartIt();return this;};
        Camera.prototype.setPixelSnapping=function(snap) {
            snap=snap===undefined?true:snap;
            if (typeof snap!=='boolean') throw new TypeError('Expected boolean pixel snapping');
            this._setPixelSnapping(snap); return this;
        };

        const setLayerCamera = bindings.SpriteLayer.prototype.setCamera;
        bindings.SpriteLayer.prototype.setCamera=function(camera) {
            if (camera!=null && !(camera instanceof Camera)) throw new TypeError('Expected a Camera or null');
            setLayerCamera.call(this, camera || null);
        };
        ['setCameraAnchor','setCameraDrawingEnabled'].forEach(function(name) {
            const native=bindings.Port.prototype[name];
            bindings.Port.prototype[name]=function(value) { native.call(this,value); return this; };
        });

        bindings.registerSerializableClass(Camera);
    })();
}

if (bindings.Camera) {
// @pdg-member {"name":"Camera.onZoomComplete","type":"function","brief":"listen for completion of camera zoom operations","returns":"object IEventHandler","params":[{"name":"callback","type":"function"}]}
    bindings.Camera.prototype.onZoomComplete = function(callback) {
        if (typeof callback !== 'function') throw new TypeError('onZoomComplete requires a callback');
        var camera = this;
        var handler = new bindings.IEventHandler(function(event) { return callback.call(camera, event); });
        camera.addHandler(handler, bindings.eventType_ZoomComplete);
        handler.cancel = function() { camera.removeHandler(handler, bindings.eventType_ZoomComplete); };
        return handler;
    };
}

if(bindings.AnimationScript){Object.defineProperty(bindings.AnimationScript.prototype,'ik',{get:function(){return invokePrivateBinding(this,'_getIKSelector');},enumerable:true});}
// @pdg-member {"name":"AnimationScript.ik","type":"object AnimationScript","readonly":true,"brief":"Record actions on the selected Part's optional IK endpoint."}

// Named definitions and collective recorders share the native command inventory.
// Argument values are captured by C++ before a graph is modified. No live target
// is manufactured merely to validate or record a subclass operation.
if (bindings.AnimationScript && bindings.Troupe) {
    const commands = require((embedded_pdg || jsc || inbrowser) ? 'interface_metadata_data' : './interface_metadata_data').animation_commands;
    function acceptsRecorderArgument(value, param) {
        if (value === null) return param.type.includes('*');
        if (param.kind === 'number' || param.kind === 'EasingFunc') return typeof value === 'number' && Number.isFinite(value);
        if (param.kind === 'boolean' || param.kind === 'string') return typeof value === param.kind;
        if (param.kind === 'Color' && (typeof value === 'string' || typeof value === 'number')) return true;
        if (['AffineTransform','CameraMatchOptions','RigPhysicsDriveSettings','ParticleTrailOptions'].includes(param.kind)) return typeof value === 'object' && value !== null;
        return typeof bindings[param.kind] === 'function' && value instanceof bindings[param.kind];
    }
    for (const Type of [bindings.AnimationScript, bindings.Troupe]) {
        for (const name of new Set(commands.filter(command=>Type!==bindings.Troupe || command.troupe).map(command => command.name))) {
            if (typeof Type.prototype[name] === 'function') continue;
            const variants = commands.filter(command => command.name === name);
            Type.prototype[name] = function() {
                const args=Array.from(arguments);
                // Omitted trailing optionals keep each playback target's native defaults.
                while(args.length && args[args.length-1] === undefined) args.pop();
                const command=variants.find(command => args.length <= command.params.length &&
                    command.params.every((param,index) => index < args.length
                        ? acceptsRecorderArgument(args[index],param) : !!param.default));
                if (!command) throw new TypeError(name + ': arguments do not match a recorder overload');
                if (inbrowser) {
                    const values=args.map((value,i)=>command.params[i].kind==='Color' && (typeof value==='string' || typeof value==='number') ? new bindings.Color(value) : value);
                    invokePrivateBinding(bindings,"_recordAnimationCommand",this,command.id,values);
                } else invokePrivateBinding(this,"_recordAnimationCommand",command.id,...args);
                return this;
            };
        }
    }
}

if(bindings.Troupe) {
    if(inbrowser) {
        const add=bindings.Troupe.prototype.add;
        bindings.Troupe.prototype.add=function(member){
            const result=add.call(this,member);
            require('pdg_em_runtime').rememberObject(bindings,member);return result;
        };
    }
    Object.defineProperty(bindings.Troupe.prototype,Symbol.iterator,{value:function(){
        const members=[];
        for(let i=0,member;(member=this.getNthMember(i))!==null;++i)members.push(member);
        return members[Symbol.iterator]();
    }});
}

// Browser scripts bind the same native graph executor as the native runtimes.
if (inbrowser && bindings.AnimationScript) {
    (function() {
        var prototype=bindings.Animated.prototype;
        var remember=require('pdg_em_runtime').rememberAnimationOwner;
        prototype.playScript=function(name) { remember(this)._playScript(name); return this; };
        ['batch','endBatch','series','endSeries','andAlso','otherwise','endWhen','endOtherwise','yoyo',
         'stopIt','restartIt','pauseIt','resumeIt'].forEach(function(name) {
            prototype[name]=function() { remember(this)['_' + name](); return this; };
        });
        ['mark','jumpToMark'].forEach(function(name) {
            prototype[name]=function(label, state) {
                if (arguments.length<1 || arguments.length>2 || typeof label!=='string' || (arguments.length===2 && typeof state!=='boolean'))
                    throw new TypeError(name+' requires a name and an optional boolean');
                remember(this)['_'+name](label, arguments.length===1?true:state); return this;
            };
        });
        if(bindings.Troupe) {
            var add=bindings.Troupe.prototype.add;
            bindings.Troupe.prototype.add=function(member) {
                var result=add.apply(this,arguments);
                remember(this); remember(member); return result;
            };
        }
        prototype.repeat=function(count) {
            if (arguments.length>1 || (arguments.length && (!Number.isInteger(count) || count<0 || count>2147483647))) throw new TypeError('repeat count must be a nonnegative integer');
            this._repeat(arguments.length?count:-1); return this;
        };
        ['getLocation','getBoundingBox','getRotatedBounds','getSize','getWidth','getHeight','getScale','getRotation','getCenterOffset','getMovement','getStretching','getSpin','isFlippedX','isFlippedY','isSchedulePaused','hasScheduledAnimations'].forEach(function(name) {
            bindings.AnimationScript.prototype[name]=function() { throw new Error('Animation definitions have no live target state'); };
        });

    })();
}

// Apply IDL-generated browser defaults, overload checks and receiver returns.
if (inbrowser) browserGeneratedBindings.install(bindings);
if(inbrowser && bindings.ElementController){
    const nativeMorph=bindings.ElementController.prototype.morph;
    bindings.ElementController.prototype.morph=function(target,seconds,easing){
        return nativeMorph.call(this,target,seconds,easing===undefined?bindings.easeInOutQuad:easing);
    };
}


// Install after all helpers and wrappers have registered their public exports.
var interfaceMetadata = require((embedded_pdg || jsc || inbrowser) ? 'interface_metadata' : './interface_metadata');
var interfaceMetadataData = require((embedded_pdg || jsc || inbrowser) ? 'interface_metadata_data' : './interface_metadata_data');
interfaceMetadata.install(bindings, interfaceMetadataData, {
    runtime: inbrowser ? 'browser' : jsc ? 'ios' : embedded_pdg ? 'native' : 'node',
    capabilities: {graphics: bindings.hasGraphics, sound: bindings.hasSound, network: bindings.hasNetwork},
    scope: 'Captured root exports, build capabilities and prototype descriptors; signatures are source-owned contracts.'
});
if (typeof module !== 'undefined' && module.exports && module.exports !== bindings) {
    module.exports.getInterfaceMetadata = bindings.getInterfaceMetadata;
    module.exports.describeInterface = bindings.describeInterface;
}

/* @pdg-schema
{
  "name": "EventSubscription",
  "value": {
    "kind": "record",
    "fields": {},
    "extends": [
      "object IEventHandler"
    ],
    "methods": {
      "cancel": {
        "params": [],
        "returns": {
          "type": "void"
        },
        "description": "Unregister this handler."
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "TimerSubscription",
  "value": {
    "kind": "record",
    "fields": {
      "timer": {
        "type": "number"
      }
    },
    "extends": [
      "EventSubscription"
    ]
  }
}
*/

/* @pdg-contract
{
  "name": "pdg.on",
  "value": {
    "returns": {
      "schema": "EventSubscription"
    },
    "params": {
      "func": {
        "schema": "EventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "pdg.onShutdown",
  "value": {
    "returns": {
      "schema": "EventSubscription"
    },
    "params": {
      "func": {
        "schema": "ShutdownEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "pdg.onTimer",
  "value": {
    "returns": {
      "schema": "EventSubscription"
    },
    "params": {
      "func": {
        "schema": "TimerEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "pdg.onKeyDown",
  "value": {
    "returns": {
      "schema": "EventSubscription"
    },
    "params": {
      "func": {
        "schema": "KeyEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "pdg.onKeyUp",
  "value": {
    "returns": {
      "schema": "EventSubscription"
    },
    "params": {
      "func": {
        "schema": "KeyEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "pdg.onKeyPress",
  "value": {
    "returns": {
      "schema": "EventSubscription"
    },
    "params": {
      "func": {
        "schema": "KeyPressEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "pdg.onMouseDown",
  "value": {
    "returns": {
      "schema": "EventSubscription"
    },
    "params": {
      "func": {
        "schema": "MouseEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "pdg.onMouseUp",
  "value": {
    "returns": {
      "schema": "EventSubscription"
    },
    "params": {
      "func": {
        "schema": "MouseEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "pdg.onMouseMove",
  "value": {
    "returns": {
      "schema": "EventSubscription"
    },
    "params": {
      "func": {
        "schema": "MouseEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "TimerManager.onTimeout",
  "value": {
    "returns": {
      "schema": "TimerSubscription"
    },
    "params": {
      "func": {
        "schema": "TimerNotification"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "TimerManager.onInterval",
  "value": {
    "returns": {
      "schema": "TimerSubscription"
    },
    "params": {
      "func": {
        "schema": "TimerNotification"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sound.on",
  "value": {
    "params": {
      "func": {
        "schema": "SoundEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sound.onDonePlaying",
  "value": {
    "params": {
      "func": {
        "schema": "SoundEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sound.onFailedToPlay",
  "value": {
    "params": {
      "func": {
        "schema": "SoundEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sound.onLooping",
  "value": {
    "params": {
      "func": {
        "schema": "SoundEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SoundManager.on",
  "value": {
    "params": {
      "func": {
        "schema": "SoundEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SoundManager.onDonePlaying",
  "value": {
    "params": {
      "func": {
        "schema": "SoundEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SoundManager.onFailedToPlay",
  "value": {
    "params": {
      "func": {
        "schema": "SoundEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SoundManager.onLooping",
  "value": {
    "params": {
      "func": {
        "schema": "SoundEventCallback"
      }
    }
  }
}
*/

/* @pdg-member
{
  "name": "Sprite.on",
  "type": "function",
  "brief": "Register a numeric Sprite event or a string animation lifecycle event.",
  "returns": "object IEventHandler",
  "returns_contract": {
    "one_of": [
      {
        "type": "object IEventHandler"
      },
      {
        "type": "this"
      }
    ],
    "by_parameter": {
      "eventCode": {
        "type": "object IEventHandler"
      },
      "event": {
        "type": "this"
      }
    }
  }
}
*/
/* @pdg-contract
{
  "name": "Sprite.on",
  "value": {
    "params": {
      "func": {
        "schema": "EventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onAnimationBlendComplete",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onAnimationEnd",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onAnimationLoop",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onRigPhysicsRecoveryComplete",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteRecoveryEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onCollideSprite",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteCollisionEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onCollideWall",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteCollisionEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onExitLayer",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onFadeComplete",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onFadeInComplete",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onFadeOutComplete",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onMouseClick",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteTouchNotificationCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onMouseDown",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteTouchNotificationCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onMouseEnter",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteTouchNotificationCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onMouseLeave",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteTouchNotificationCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onMouseUp",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteTouchNotificationCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onOffscreen",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.onOnscreen",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.on",
  "value": {
    "params": {
      "func": {
        "schema": "EventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onAnimationComplete",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteLayerEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onAnimationEnd",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onAnimationLoop",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onAnimationStart",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteLayerEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onCollideSprite",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteCollisionEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onCollideWall",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteCollisionEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onDrawPortComplete",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteLayerEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onErasePort",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteLayerEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onExitLayer",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onFadeComplete",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onFadeInComplete",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onFadeOutComplete",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onLayerFadeInComplete",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteLayerEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onLayerFadeOutComplete",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteLayerEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onMouseClick",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteTouchNotificationCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onMouseDown",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteTouchNotificationCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onMouseEnter",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteTouchNotificationCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onMouseLeave",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteTouchNotificationCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onMouseUp",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteTouchNotificationCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onOffscreen",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onOnscreen",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteAnimationEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onPostAnimateLayer",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteLayerEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onPostDrawLayer",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteLayerEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onPreAnimateLayer",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteLayerEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "SpriteLayer.onPreDrawLayer",
  "value": {
    "params": {
      "func": {
        "schema": "SpriteLayerEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Camera.onZoomComplete",
  "value": {
    "returns": {
      "schema": "EventSubscription"
    },
    "params": {
      "callback": {
        "schema": "CameraZoomEventCallback"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "pdg.animationHasTag",
  "value": {
    "params": {
      "pose": {
        "schema": "AnimationPose"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.setAnimationBoneTransform",
  "value": {
    "params": {
      "transform": {
        "schema": "AnimationTransform"
      },
      "name": {
        "one_of": [
          {
            "type": "string"
          },
          {
            "type": "number uint"
          },
          {
            "type": "object Bone"
          },
          {
            "type": "object Part"
          }
        ]
      }
    }
  }
}
*/





/* @pdg-schema
{
  "name": "AnimationModifierContext",
  "value": {
    "kind": "record",
    "fields": {
      "simulationDeltaSeconds": {"type": "number"},
      "deltaSeconds": {
        "type": "number"
      },
      "root": {
        "schema": "AnimationTransform"
      },
      "revision": {
        "type": "string"
      }
    },
    "lifetime": "Borrowed and frozen for the duration of the synchronous callback."
  }
}
*/

/* @pdg-schema
{
  "name": "AnimationPoseView",
  "value": {
    "kind": "context",
    "fields": {},
    "lifetime": "Valid only during the modifier callback. Retain copy() instead.",
    "methods": {
      "copy": {
        "params": [],
        "returns": {
          "schema": "AnimationPose"
        }
      },
      "getLocalTransform": {
        "params": [
          {
            "name": "id",
            "one_of": [
              {
                "type": "string"
              },
              {
                "type": "number"
              },
              {
                "type": "object Bone"
              },
              {
                "type": "object Part"
              }
            ]
          }
        ],
        "returns": {
          "schema": "AnimationTransform"
        }
      },
      "setLocalTransform": {
        "params": [
          {
            "name": "id",
            "one_of": [
              {
                "type": "string"
              },
              {
                "type": "number"
              },
              {
                "type": "object Bone"
              },
              {
                "type": "object Part"
              }
            ]
          },
          {
            "name": "transform",
            "schema": "AnimationTransform"
          }
        ],
        "returns": {
          "type": "void"
        }
      },
      "rotateLocal": {
        "params": [
          {
            "name": "id",
            "one_of": [
              {
                "type": "string"
              },
              {
                "type": "number"
              },
              {
                "type": "object Bone"
              },
              {
                "type": "object Part"
              }
            ]
          },
          {
            "name": "angle",
            "type": "number"
          }
        ],
        "returns": {
          "type": "void"
        }
      },
      "getTransform": {
        "params": [
          {
            "name": "id",
            "one_of": [
              {
                "type": "string"
              },
              {
                "type": "number"
              },
              {
                "type": "object Bone"
              },
              {
                "type": "object Part"
              }
            ]
          },
          {
            "name": "space",
            "type": "number",
            "optional": true
          }
        ],
        "returns": {
          "schema": "AnimationTransform"
        }
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "AnimationModifierCallback",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "pose",
        "schema": "AnimationPoseView"
      },
      {
        "name": "context",
        "schema": "AnimationModifierContext"
      }
    ],
    "returns": {
      "type": "undefined"
    },
    "synchronous": true
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.addAnimationModifier",
  "value": {
    "params": {
      "callback": {
        "schema": "AnimationModifierCallback"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "RigPhysicsBodyDefinition",
  "value": {
    "kind": "record",
    "fields": {
      "bone": {
        "one_of": [
          {
            "type": "string"
          },
          {
            "type": "number"
          }
        ]
      },
      "mass": {
        "type": "number"
      },
      "length": {
        "type": "number"
      },
      "radius": {
        "type": "number"
      },
      "mode": {
        "type": "number",
        "optional": true
      },
      "offsetX": {
        "type": "number",
        "optional": true
      },
      "offsetY": {
        "type": "number",
        "optional": true
      },
      "offsetRotation": {
        "type": "number",
        "optional": true
      },
      "friction": {
        "type": "number",
        "optional": true
      },
      "elasticity": {
        "type": "number",
        "optional": true
      },
      "categories": {
        "type": "number",
        "optional": true
      },
      "mask": {
        "type": "number",
        "optional": true
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "RigPhysicsJointDefinition",
  "value": {
    "kind": "record",
    "fields": {
      "parent": {
        "type": "number"
      },
      "child": {
        "type": "number"
      },
      "parentX": {
        "type": "number",
        "optional": true
      },
      "parentY": {
        "type": "number",
        "optional": true
      },
      "childX": {
        "type": "number",
        "optional": true
      },
      "childY": {
        "type": "number",
        "optional": true
      },
      "minAngle": {
        "type": "number",
        "optional": true
      },
      "maxAngle": {
        "type": "number",
        "optional": true
      },
      "maxForce": {
        "type": "number",
        "optional": true
      },
      "collide": {
        "type": "boolean",
        "optional": true
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "RigPhysicsDefinition",
  "value": {
    "kind": "record",
    "fields": {
      "version": {
        "literal": 1,
        "optional": true
      },
      "rootMode": {
        "type": "number",
        "optional": true
      },
      "rootBody": {
        "type": "number",
        "optional": true
      },
      "selfCollisions": {
        "type": "boolean",
        "optional": true
      },
      "bodies": {
        "items": {
          "schema": "RigPhysicsBodyDefinition"
        }
      },
      "joints": {
        "items": {
          "schema": "RigPhysicsJointDefinition"
        },
        "optional": true
      }
    }
  }
}
*/



/* @pdg-schema
{
  "name": "RigPhysicsDriveOptions",
  "value": {
    "kind": "record",
    "fields": {
      "maxForce": {
        "type": "number"
      },
      "maxTorque": {
        "type": "number"
      },
      "frequency": {
        "type": "number",
        "optional": true
      },
      "dampingRatio": {
        "type": "number",
        "optional": true
      },
      "direction": {
        "type": "number",
        "optional": true
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "RigPhysicsDriveSettings",
  "value": {
    "kind": "record",
    "fields": {
      "maxForce": {
        "type": "number"
      },
      "maxTorque": {
        "type": "number"
      },
      "frequency": {
        "type": "number"
      },
      "dampingRatio": {
        "type": "number"
      },
      "direction": {
        "type": "number"
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.setRigPhysicsDriveSettings",
  "value": {
    "params": {
      "settings": {
        "schema": "RigPhysicsDriveOptions"
      },
      "bone": {
        "when_type": "string",
        "one_of": [
          {
            "type": "string"
          },
          {
            "type": "object Bone"
          },
          {
            "type": "object Part"
          }
        ]
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "Sprite.getRigPhysicsDriveSettings",
  "value": {
    "returns": {
      "schema": "RigPhysicsDriveSettings",
      "nullable": true
    },
    "params": {
      "bone": {
        "when_type": "string",
        "one_of": [
          {
            "type": "string"
          },
          {
            "type": "object Bone"
          },
          {
            "type": "object Part"
          }
        ]
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "SerializableImplementation",
  "value": {
    "kind": "record",
    "fields": {},
    "methods": {
      "getSerializedSize": {
        "params": [
          {
            "name": "serializer",
            "type": "object Serializer"
          }
        ],
        "returns": {
          "type": "number"
        }
      },
      "serialize": {
        "params": [
          {
            "name": "serializer",
            "type": "object Serializer"
          }
        ],
        "returns": {
          "type": "void"
        }
      },
      "deserialize": {
        "params": [
          {
            "name": "deserializer",
            "type": "object Deserializer"
          }
        ],
        "returns": {
          "type": "void"
        }
      }
    }
  }
}
*/

/* @pdg-contract
{
  "name": "pdg.createSerializableObject",
  "value": {
    "params": {
      "obj": {
        "schema": "SerializableImplementation"
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "TimerNotification",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "event",
        "schema": "TimerEvent"
      }
    ],
    "returns": {
      "type": "void"
    }
  }
}
*/

// Each scene reuses one result array and a pool of hit records.
if (bindings.Scene && bindings.CollisionQueryBuffer) {
    (function() {
        var NativeBuffer = bindings.CollisionQueryBuffer, states = new WeakMap(), ALL = 4294967295;
        function mask(value, fallback) {
            if (value === undefined) return fallback;
            if (typeof value !== 'number' || !Number.isInteger(value) || value < 0 || value > ALL)
                throw new RangeError('Expected an unsigned 32-bit query mask');
            return value;
        }
        function reset(state) {
            for (var i = 0; i < state.active; ++i) state.pool[i].collider = null;
            state.active = 0; state.hits.length = 0; state.buffer.clear();
        }
        function prepare(scene, capacity) {
            var state = states.get(scene);
            if (!state) {
                state = {buffer: new NativeBuffer(capacity), capacity: capacity, pool: [], hits: [], active: 0, busy: false};
                states.set(scene, state);
            }
            if (state.busy) throw new Error('Cannot query a scene from a query predicate');
            reset(state);
            if (capacity > state.capacity) {
                if (inbrowser) state.buffer.delete();
                state.buffer = new NativeBuffer(capacity); state.capacity = capacity;
            }
            while (state.pool.length < capacity) state.pool.push({collider: null, shapeId: 0,
                point: new bindings.Point(), normal: new bindings.Vector(), fraction: 0, distance: 0, initialOverlap: false});
            return state;
        }
        var methods = {raycast: ['raycast', 2, true], sweepCircle: ['sweepCircle', 3, true],
            overlapPoint: ['overlapPoint', 1, false], overlapCircle: ['overlapCircle', 2, false],
            overlapBox: ['overlapBox', 1, false], overlapCapsule: ['overlapCapsule', 3, false],
            nearestPoint: ['nearestPoint', 2, true]};
        Object.keys(methods).forEach(function(name) {
            var entry = methods[name], nativeQuery = bindings.Scene.prototype['_' + entry[0]], arity = entry[1];
            bindings.Scene.prototype[name] = function() {
                var cast = name === 'raycast' || name === 'sweepCircle';
                var multiple = cast && typeof arguments[arity] === 'number';
                var single = entry[2] && !multiple;
                if (arguments.length < arity || arguments.length > arity + (multiple ? 2 : 1))
                    throw new TypeError('Expected geometry, optional maxHits for casts, and optional query options');
                var options = arguments[arity + (multiple ? 1 : 0)];
                if (options === undefined) options = {};
                if (!options || typeof options !== 'object' || Array.isArray(options) || options instanceof NativeBuffer)
                    throw new TypeError('Expected query options');
                var maxHits = multiple ? arguments[arity] : (single ? 1 : (options.maxHits === undefined ? 16 : options.maxHits));
                if (!Number.isInteger(maxHits) || maxHits < 0 || maxHits > 1048576) throw new RangeError('maxHits must be an integer from 0 to 1048576');
                var sensors = options.includeSensors === undefined ? true : options.includeSensors;
                if (typeof sensors !== 'boolean') throw new TypeError('includeSensors must be boolean');
                var layerMask = mask(options.layerMask, ALL), categoryMask = mask(options.categoryMask, ALL);
                var state = prepare(this, single ? 1 : maxHits), results = state.buffer;
                results.configure(layerMask, categoryMask, sensors); state.busy = true;
                var predicateFailure;
                try {
                    if (options.layers !== undefined) {
                        if (!Array.isArray(options.layers)) throw new TypeError('layers must be an array');
                        results.selectLayers(); options.layers.forEach(function(layer) { results.addLayer(layer); });
                    }
                    [['excludedColliders','excludeCollider'],['excludedBodies','excludeBody']].forEach(function(pair) {
                        var values = options[pair[0]];
                        if (values === undefined) return;
                        if (!Array.isArray(values)) throw new TypeError(pair[0] + ' must be an array');
                        values.forEach(function(value) { results[pair[1]](value); });
                    });
                    if (options.predicate !== undefined) {
                        if (typeof options.predicate !== 'function') throw new TypeError('predicate must be a function');
                        results.setPredicate(function(collider) {
                            if (predicateFailure) return false;
                            try {
                                if (inbrowser) collider = require('pdg_em_runtime').canonicalRetained(bindings, collider);
                                var accepted = options.predicate(collider);
                                if (typeof accepted !== 'boolean') throw new TypeError('Query predicate must return a boolean');
                                return accepted;
                            } catch (error) { predicateFailure = error; return false; }
                        });
                    }
                    var args = Array.prototype.slice.call(arguments, 0, arity); args.push(results);
                    var count = nativeQuery.apply(this, args);
                    if (predicateFailure) throw predicateFailure;
                    count = Math.min(count, single ? 1 : maxHits);
                    for (var i = 0; i < count; ++i) {
                        var hit = state.pool[i], collider = results.getCollider(i);
                        if (inbrowser) collider = require('pdg_em_runtime').canonicalRetained(bindings, collider);
                        hit.collider = collider; hit.shapeId = results.getShapeId(i);
                        hit.point.x = results.getPointX(i); hit.point.y = results.getPointY(i);
                        hit.normal.x = results.getNormalX(i); hit.normal.y = results.getNormalY(i);
                        hit.fraction = results.getFraction(i); hit.distance = results.getDistance(i);
                        hit.initialOverlap = results.getInitialOverlap(i); state.hits.push(hit); state.active++;
                    }
                    return single ? (count ? state.pool[0] : null) : state.hits;
                } catch (error) { reset(state); throw error; }
                finally { results.configure(ALL, ALL, true); results.clear(); state.busy = false; }
            };
        });
        var nativeDispose = bindings.Scene.prototype.dispose;
        bindings.Scene.prototype.dispose = function() {
            nativeDispose.call(this);
            var state = states.get(this);
            if (state) {
                reset(state);
                if (inbrowser) state.buffer.delete();
                states.delete(this);
            }
        };
        delete bindings.CollisionQueryBuffer;
        if (typeof module !== 'undefined' && module.exports) delete module.exports.CollisionQueryBuffer;
    }());
}
// @pdg-member {"name":"Scene.raycast","type":"function","native":false,"brief":"Return scene-owned query results, valid until the next query or disposal.","returns":"object CollisionQueryHit","params":[[{"name":"start","type":"object Point"},{"name":"end","type":"object Point"},{"name":"options","type":"object CollisionQueryOptions","optional":true}],[{"name":"start","type":"object Point"},{"name":"end","type":"object Point"},{"name":"maxHits","type":"number uint"},{"name":"options","type":"object CollisionQueryOptions","optional":true}]],"returns_contract":{"schema":"CollisionQueryHit","nullable":true,"by_parameter":{"maxHits":{"type":"array","items":{"schema":"CollisionQueryHit"}}}}}
// @pdg-contract {"name":"Scene.raycast","value":{"params":{"options":{"schema":"CollisionQueryOptions"}}}}
// @pdg-member {"name":"Scene.sweepCircle","type":"function","native":false,"brief":"Return scene-owned query results, valid until the next query or disposal.","returns":"object CollisionQueryHit","params":[[{"name":"center","type":"object Point"},{"name":"radius","type":"number"},{"name":"delta","type":"object Vector"},{"name":"options","type":"object CollisionQueryOptions","optional":true}],[{"name":"center","type":"object Point"},{"name":"radius","type":"number"},{"name":"delta","type":"object Vector"},{"name":"maxHits","type":"number uint"},{"name":"options","type":"object CollisionQueryOptions","optional":true}]],"returns_contract":{"schema":"CollisionQueryHit","nullable":true,"by_parameter":{"maxHits":{"type":"array","items":{"schema":"CollisionQueryHit"}}}}}
// @pdg-contract {"name":"Scene.sweepCircle","value":{"params":{"options":{"schema":"CollisionQueryOptions"}}}}
// @pdg-member {"name":"Scene.overlapPoint","type":"function","native":false,"brief":"Return scene-owned query results, valid until the next query or disposal.","returns":"object CollisionQueryHit[]","params":[{"name":"point","type":"object Point"},{"name":"options","type":"object CollisionQueryOptions","optional":true}],"returns_contract":{"type":"array","items":{"schema":"CollisionQueryHit"}}}
// @pdg-contract {"name":"Scene.overlapPoint","value":{"params":{"options":{"schema":"CollisionQueryOptions"}}}}
// @pdg-member {"name":"Scene.overlapCircle","type":"function","native":false,"brief":"Return scene-owned query results, valid until the next query or disposal.","returns":"object CollisionQueryHit[]","params":[{"name":"center","type":"object Point"},{"name":"radius","type":"number"},{"name":"options","type":"object CollisionQueryOptions","optional":true}],"returns_contract":{"type":"array","items":{"schema":"CollisionQueryHit"}}}
// @pdg-contract {"name":"Scene.overlapCircle","value":{"params":{"options":{"schema":"CollisionQueryOptions"}}}}
// @pdg-member {"name":"Scene.overlapBox","type":"function","native":false,"brief":"Return scene-owned query results, valid until the next query or disposal.","returns":"object CollisionQueryHit[]","params":[{"name":"box","type":"object RotatedRect"},{"name":"options","type":"object CollisionQueryOptions","optional":true}],"returns_contract":{"type":"array","items":{"schema":"CollisionQueryHit"}}}
// @pdg-contract {"name":"Scene.overlapBox","value":{"params":{"options":{"schema":"CollisionQueryOptions"}}}}
// @pdg-member {"name":"Scene.overlapCapsule","type":"function","native":false,"brief":"Return scene-owned query results, valid until the next query or disposal.","returns":"object CollisionQueryHit[]","params":[{"name":"start","type":"object Point"},{"name":"end","type":"object Point"},{"name":"radius","type":"number"},{"name":"options","type":"object CollisionQueryOptions","optional":true}],"returns_contract":{"type":"array","items":{"schema":"CollisionQueryHit"}}}
// @pdg-contract {"name":"Scene.overlapCapsule","value":{"params":{"options":{"schema":"CollisionQueryOptions"}}}}
// @pdg-member {"name":"Scene.nearestPoint","type":"function","native":false,"brief":"Return scene-owned query results, valid until the next query or disposal.","returns":"object CollisionQueryHit","params":[{"name":"point","type":"object Point"},{"name":"maxDistance","type":"number"},{"name":"options","type":"object CollisionQueryOptions","optional":true}],"returns_contract":{"schema":"CollisionQueryHit","nullable":true}}
// @pdg-contract {"name":"Scene.nearestPoint","value":{"params":{"options":{"schema":"CollisionQueryOptions"}}}}

/* @pdg-schema
{
  "name": "CollisionQueryOptions",
  "value": {
    "kind": "record",
    "fields": {
      "maxHits": {"type":"number uint","optional":true,"default_value":16},
      "layerMask": {
        "type": "number uint",
        "optional": true
      },
      "categoryMask": {
        "type": "number uint",
        "optional": true
      },
      "includeSensors": {
        "type": "boolean",
        "optional": true
      },
      "layers": {
        "items": {
          "type": "object SpriteLayer"
        },
        "optional": true
      },
      "excludedColliders": {
        "items": {
          "type": "object Collider"
        },
        "optional": true
      },
      "excludedBodies": {
        "items": {
          "type": "object PhysicsBody"
        },
        "optional": true
      },
      "predicate": {
        "schema": "CollisionQueryPredicate",
        "optional": true
      }
    }
  }
}
*/

/* @pdg-schema
{
  "name": "CollisionQueryPredicate",
  "value": {
    "kind": "callback",
    "params": [
      {
        "name": "collider",
        "type": "object Collider"
      }
    ],
    "returns": {
      "type": "boolean"
    },
    "lifetime": "Synchronous; do not mutate geometry or scene membership, advance scenes, or recursively query."
  }
}
*/

/* @pdg-schema
{
  "name": "CollisionQueryHit",
  "value": {
    "kind": "record",
    "fields": {
      "collider": {
        "type": "object Collider"
      },
      "shapeId": {
        "type": "number uint"
      },
      "point": {
        "type": "object Point"
      },
      "normal": {
        "type": "object Vector"
      },
      "fraction": {
        "type": "number"
      },
      "distance": {
        "type": "number"
      },
      "initialOverlap": {
        "type": "boolean"
      }
    }
  }
}
*/

// Apparent viewpoint is independent of gameplay and screen-plane transforms.
(function() {
    if (!bindings.Sprite || !bindings.Sprite.prototype.setCameraFacing) return;
    var proto=bindings.Sprite.prototype, nativeFacing=proto.setCameraFacing;
    proto.setCameraFacing=function(facing) {
        if (arguments.length===1 && facing===null) return nativeFacing.call(this,null);
        if (arguments.length!==1 || !facing || typeof facing!=='object' ||
            typeof facing.yaw!=='number' || !Number.isFinite(facing.yaw) ||
            typeof facing.pitch!=='number' || !Number.isFinite(facing.pitch))
            throw new TypeError('Camera facing requires finite yaw and pitch radians');
        return nativeFacing.call(this,facing.yaw,facing.pitch);
    };
})();
// @pdg-schema {"name":"CameraFacing","value":{"kind":"record","fields":{"yaw":{"type":"number"},"pitch":{"type":"number"}}}}
// @pdg-member {"name":"Sprite.setCameraFacing","native_binding":{"adapter":"browser.emscriptenSpriteSetCameraFacing"}}
// @pdg-member {"name":"Sprite.getCameraFacing","native_binding":{"adapter":"browser.emscriptenSpriteGetCameraFacing"}}

// Cached twist-driven artwork preparation. Numeric transport stays private.
(function() {
    if (!bindings.Part || !bindings.Part.prototype.setDrawingUpdater) return;
    var proto=bindings.Part.prototype, nativeUpdater=proto.setDrawingUpdater;
    proto.setDrawingUpdater=function(callback, options) {
        if(arguments.length===1 && callback===null)return nativeUpdater.call(this,null);
        if (typeof callback !== 'function' || !options || typeof options !== 'object' || !Array.isArray(options.bones) || !options.bounds)
            throw new TypeError('Drawing updater requires a callback, bones array and bounds');
        var part=this, owner=part.getSprite();
        if (!owner) throw new Error('Drawing updater requires an attached Part');
        var names=options.bones.length?owner.getAnimationBoneNames():[];
        var ids=options.bones.map(function(bone) {
            return rigBoneId(owner,bone,names);
        });
        if (new Set(ids).size!==ids.length) throw new RangeError('Drawing dependencies must be unique');
        var b=options.bounds;
        ['left','top','right','bottom'].forEach(function(key){if(typeof b[key]!=='number'||!Number.isFinite(b[key]))throw new TypeError('Drawing bounds must be finite');});
        var envelope=new bindings.Rect(b.left,b.top,b.right,b.bottom);
        return nativeUpdater.call(this,function(values) {
            var bones=[];
            for(var i=5;i<values.length;i+=7)bones.push(Object.freeze({id:values[i],twist:values[i+1],chainTwist:values[i+2],broken:!!values[i+3],previousTwist:values[i+4],previousChainTwist:values[i+5],previousBroken:!!values[i+6]}));
            var context=Object.freeze({part:part,initial:!!values[0],cameraFacing:Object.freeze({yaw:values[1],pitch:values[2]}),previousCameraFacing:Object.freeze({yaw:values[3],pitch:values[4]}),bones:Object.freeze(bones)});
            try {
                var result=callback(context);
                if(result && typeof result.then==='function') {
                    if(typeof result.catch==='function')result.catch(function(){});
                    throw new TypeError('Drawing updaters must be synchronous');
                }
                if(typeof result!=='undefined')throw new TypeError('Drawing updaters must return undefined');
            } catch(error) { return String(error && error.message ? error.message : error); }
        },ids,envelope);
    };
})();
// @pdg-member {"name":"Part.setDrawingUpdater","brief":"Prepare retained artwork when twist dependencies change.","native_binding":{"adapter":"browser.emscriptenPartSetDrawingUpdater"}}
// @pdg-schema {"name":"PartDrawingUpdateOptions","value":{"kind":"record","fields":{"bones":{"type":"array","items":{"one_of":[{"type":"string"},{"type":"number uint"},{"type":"object Bone"},{"type":"object Part"}]}},"bounds":{"type":"object Rect"}}}}
// @pdg-schema {"name":"PartDrawingTwistSample","value":{"kind":"record","fields":{"id":{"type":"number uint"},"twist":{"type":"number"},"chainTwist":{"type":"number"},"broken":{"type":"boolean"},"previousTwist":{"type":"number"},"previousChainTwist":{"type":"number"},"previousBroken":{"type":"boolean"}}}}
// @pdg-schema {"name":"PartDrawingUpdate","value":{"kind":"record","fields":{"part":{"type":"object Part"},"initial":{"type":"boolean"},"cameraFacing":{"schema":"CameraFacing"},"previousCameraFacing":{"schema":"CameraFacing"},"bones":{"type":"array","items":{"schema":"PartDrawingTwistSample"}}}}}
// @pdg-schema {"name":"PartDrawingUpdateCallback","value":{"kind":"callback","synchronous":true,"params":[{"name":"context","schema":"PartDrawingUpdate"}],"returns":{"type":"void"}}}

// @pdg-member {"name":"pdg.createTwistArmDrawing","type":"function","native":false,"brief":"Create independent forearm and hand drawings that follow axial twist.","returns":"object TwistArmDrawing","params":[{"name":"sprite","type":"object Sprite"},{"name":"options","type":"object TwistArmDrawingOptions","optional":true}]}
bindings.createTwistArmDrawing=function(sprite,options){return require((embedded_pdg || jsc || inbrowser)?'twist_drawing':'./twist_drawing').createArmDrawing(bindings,sprite,options);};
if(typeof module!=='undefined'&&module.exports)module.exports.createTwistArmDrawing=bindings.createTwistArmDrawing;
// @pdg-schema {"name":"TwistArmDrawingOptions","value":{"kind":"record","fields":{"forearm":{"type":"string","optional":true},"hand":{"type":"string","optional":true},"namePrefix":{"type":"string","optional":true},"forearmLength":{"type":"number","optional":true},"handLength":{"type":"number","optional":true},"forearmRadius":{"type":"number","optional":true},"handRadius":{"type":"number","optional":true},"restAngle":{"type":"number","optional":true},"lineWidth":{"type":"number","optional":true},"skin":{"type":"string","optional":true},"outline":{"type":"string","optional":true}}}}
// @pdg-schema {"name":"TwistArmDrawing","value":{"kind":"record","fields":{"forearm":{"type":"object Part"},"hand":{"type":"object Part"},"forearmDrawing":{"type":"object Drawing"},"handDrawing":{"type":"object Drawing"},"dispose":{"schema":"DisposeCallback"}}}}

// @pdg-contract {"name":"SoundEmitter.onSound","value":{"params":{"callback":{"schema":"SoundEventCallback"}}}}

// @pdg-contract {"name":"SoundEmitter.onDonePlaying","value":{"params":{"callback":{"schema":"SoundEventCallback"}}}}

// @pdg-contract {"name":"SoundEmitter.onFailedToPlay","value":{"params":{"callback":{"schema":"SoundEventCallback"}}}}

// @pdg-contract {"name":"SoundEmitter.onLooping","value":{"params":{"callback":{"schema":"SoundEventCallback"}}}}

// @pdg-schema {"name":"DisposeCallback","value":{"kind":"callback","params":[],"returns":{"type":"void"}}}

// Named actions resolve in the native core in every runtime. Raw event dispatch
// feeds that core before handlers; this facade owns only descriptors and snapshots.
(function() {
    if (!bindings._inputCommand && (!bindings.EventManager || !bindings.EventManager.prototype._inputCommand)) return;
    var singleton;
    function command(data) {
        var payload=JSON.stringify(data);
        var response = JSON.parse(bindings._inputCommand ? bindings._inputCommand(payload) : bindings.getEventManager()._inputCommand(payload));
        if (response.error) throw new TypeError(response.error);
        return response.result;
    }
    var snapshotRecords=new WeakMap();
    var zeroState=Object.freeze({held:false,pressed:false,released:false,value:0,vector:Object.freeze({x:0,y:0}),cancellationReason:''});
    function InputSnapshot(payload) {
        var states=payload.states;
        Object.keys(states).forEach(function(name) {Object.freeze(states[name].vector);Object.freeze(states[name]);});
        snapshotRecords.set(this,{states:Object.freeze(states),names:Object.freeze(payload.names)});
        Object.freeze(this);
    }
    InputSnapshot.prototype.state=function(action) {
        var record=snapshotRecords.get(this);return record.states[typeof action==='number'?action:record.names[action]] || zeroState;
    };
    InputSnapshot.prototype.pressed = function(action) { return this.state(action).pressed; };
    InputSnapshot.prototype.held = function(action) { return this.state(action).held; };
    InputSnapshot.prototype.released = function(action) { return this.state(action).released; };
    InputSnapshot.prototype.axis = function(action) { return this.state(action).value; };
    InputSnapshot.prototype.vector = function(action) { return this.state(action).vector; };
    function InputContext(manager, name) { this.manager=manager; Object.defineProperty(this,'name',{value:name,enumerable:true}); }
    InputContext.prototype.defineAction = function(name, options) {
        options=options || {};
        var handle=command({op:'defineAction',context:this.name,action:name,type:options.type,mode:options.mode});
        this.manager.handles[handle]=this.name+'/'+name; return handle;
    };
    InputContext.prototype.bind = function(action, binding) { command({op:'bind',context:this.name,action:action,binding:binding}); return this; };
    InputContext.prototype.overrideBinding = function(action, slot, binding) {
        command({op:'overrideBinding',context:this.name,action:action,slot:slot,binding:binding===null?null:Object.assign({},binding,{id:slot})}); return this;
    };
    InputContext.prototype.updateBounds = function(action, slot, bounds) {command({op:'updateBounds',context:this.name,action:action,slot:slot,bounds:bounds});return this;};
    InputContext.prototype.resetOverrides = function(action) {command({op:'resetOverrides',context:this.name,action:action});return this;};
    var managerToken={};
    function InputManager(token) { if(token!==managerToken)throw new TypeError('Use pdg.getInputManager()');this.handles=Object.create(null); this.contexts=Object.create(null); }
    InputManager.prototype.createContext = function(name) {
        command({op:'createContext',context:name}); var context=new InputContext(this,name);this.contexts[name]=context;return context;
    };
    InputManager.prototype.pushContext = function(context, options) {
        if (!(context instanceof InputContext) || context.manager!==this) throw new TypeError('Expected a context owned by this manager');
        command({op:'pushContext',context:context.name,modal:options && options.modal});return this;
    };
    InputManager.prototype.popContext = function(context) {
        if (!(context instanceof InputContext) || context.manager!==this) throw new TypeError('Expected a context owned by this manager');
        command({op:'popContext',context:context.name});return this;
    };
    InputManager.prototype.advance = function(deltaSeconds) {return new InputSnapshot(command({op:'advance',deltaSeconds:deltaSeconds}));};
    InputManager.prototype.beginRecording=function(){command({op:'beginRecording'});return this;};
    InputManager.prototype.isRecording=function(){return command({op:'isRecording'});};
    InputManager.prototype.getRecording=function(){return command({op:'getRecording'});};
    InputManager.prototype.drainRecordedFrames=function(){return command({op:'drainRecordedFrames'});};
    InputManager.prototype.endRecording=function(){return command({op:'endRecording'});};
    InputManager.prototype.beginReplay=function(stream){command({op:'beginReplay',stream:typeof stream==='string'?JSON.parse(stream):stream});return this;};
    InputManager.prototype.cancelReplay=function(reason){command({op:'cancelReplay',reason:reason});return this;};
    InputManager.prototype.getReplayStatus=function(){return command({op:'getReplayStatus'});};
    InputManager.prototype.feed = function(sample) {
        if (!sample || typeof sample !== 'object') throw new TypeError('Expected an input sample');
        ['x','y','contact','modifiers','button'].forEach(function(key) {
            if (sample[key]!==undefined && (!Number.isFinite(sample[key]) ||
                (['contact','modifiers','button'].indexOf(key)>=0 && (!Number.isSafeInteger(sample[key]) || sample[key]<0)))) throw new TypeError('Invalid input '+key);
        });
        command(Object.assign({},sample,{op:'feed'}));return this;
    };
    InputManager.prototype.submit = function(name, value) {
        if (typeof value==='boolean') value=value?1:0;
        return this.feed({kind:'programmatic',name:name,x:typeof value==='number'?value:value.x,y:typeof value==='number'?0:value.y});
    };
    InputManager.prototype.cancel = function(reason) {command({op:'cancel',reason:reason});return this;};
    InputManager.prototype.beginCapture = function(options) {command(Object.assign({},options,{op:'beginCapture'}));return this;};
    InputManager.prototype.cancelCapture = function() {command({op:'cancelCapture'});return this;};
    InputManager.prototype.captureResult = function() {return command({op:'captureResult'});};
    InputManager.prototype.conflicts = function(binding) {return command({op:'conflicts',binding:binding});};
    InputManager.prototype.bindingLabel = function(binding) {return command({op:'bindingLabel',binding:binding});};
    InputManager.prototype.exportOverrides = function() {return command({op:'exportOverrides'});};
    InputManager.prototype.importOverrides = function(data) {return command({op:'importOverrides',data:typeof data==='string'?JSON.parse(data):data});};
    InputManager.prototype.resetOverrides = function() {command({op:'resetOverrides'});return this;};
    // Browser contact coordinates match the canvas's port coordinate system.
    // DOM listeners normalize actions before GLFW dispatches raw browser events.
    InputManager.prototype.attachBrowser = function(canvas) {
        if (!canvas || typeof canvas.addEventListener!=='function') throw new TypeError('Expected a canvas');
        if (this.browserDetach) this.browserDetach();
        var input=this, attached=[], activeTouches=Object.create(null),activeMouse=Object.create(null),heldKeys=Object.create(null);
        function position(event){var bounds=canvas.getBoundingClientRect();return {x:(event.clientX-bounds.left)*canvas.width/bounds.width,y:(event.clientY-bounds.top)*canvas.height/bounds.height};}
        function button(event){return event.button==null || event.button<0?0:event.button===1?2:event.button===2?1:event.button;}
        function modifiers(e) {return (e.shiftKey?1:0)|(e.ctrlKey?2:0)|(e.altKey?4:0)|(e.metaKey?8:0);}
        function listen(target,type,fn) { target.addEventListener(type,fn,true);attached.push([target,type,fn]); }
        function touch(kind) { return function(event) {
            if(event.pointerType!=='touch') {
                if(kind==='touchCancel'){if(activeMouse[event.pointerId]){delete activeMouse[event.pointerId];input.cancel('pointerCancelled');}return;}
                var pt=position(event);
                var previous=activeMouse[event.pointerId] || 0;
                var buttons=typeof event.buttons==='number'?event.buttons:previous;
                if(typeof event.buttons!=='number' && kind!=='touchMove') {
                    var bit=1<<button(event);
                    buttons=kind==='touchBegin'?previous|bit:previous&~bit;
                }
                if(kind==='touchBegin')canvas.setPointerCapture(event.pointerId);
                // Chord changes arrive as pointermove, not additional down/up events.
                if(kind==='touchMove')input.feed({kind:'pointer',x:pt.x,y:pt.y,modifiers:modifiers(event)});
                if(buttons)activeMouse[event.pointerId]=buttons;else delete activeMouse[event.pointerId];
                for(var mouseButton=0;mouseButton<32;++mouseButton) {
                    var mask=1<<mouseButton;
                    if((previous&mask)!==(buttons&mask))input.feed({kind:'mouseButton',x:pt.x,y:pt.y,
                        button:mouseButton,down:!!(buttons&mask),modifiers:modifiers(event)});
                }
                return;
            }
            if(kind!=='touchBegin' && !activeTouches[event.pointerId])return;
            if(kind==='touchBegin')activeTouches[event.pointerId]=true;
            if(kind==='touchEnd' || kind==='touchCancel')delete activeTouches[event.pointerId];
            var bounds=canvas.getBoundingClientRect();
            if(kind==='touchBegin') canvas.setPointerCapture(event.pointerId);
            input.feed({kind:kind,contact:event.pointerId,x:(event.clientX-bounds.left)*canvas.width/bounds.width,
                y:(event.clientY-bounds.top)*canvas.height/bounds.height,coordinateSpace:'port'});
        }; }
        listen(canvas,'pointerdown',touch('touchBegin'));listen(canvas,'pointermove',touch('touchMove'));
        listen(canvas,'pointerup',touch('touchEnd'));listen(canvas,'pointercancel',touch('touchCancel'));
        listen(canvas,'lostpointercapture',touch('touchCancel'));
        listen(canvas,'wheel',function(e){input.feed({kind:'wheel',x:e.deltaX,y:e.deltaY,modifiers:modifiers(e)});});
        var win=canvas.ownerDocument.defaultView;
        function keyboard(down) {return function(e) {
            if(!e.code)return;
            try {
                if(down && !e.repeat && !heldKeys[e.code])input.feed({kind:'key',code:e.code,down:false,modifiers:modifiers(e)});
                if(down)heldKeys[e.code]=true;else delete heldKeys[e.code];
                input.feed({kind:'key',code:e.code,displayLabel:e.key===' '?e.code:e.key.length===1?e.key.toUpperCase():e.code,down:down,modifiers:modifiers(e)});
            }catch(error){if(error.message.indexOf('Unsupported physical key')<0)throw error;}
        };}
        listen(win,'keydown',keyboard(true));listen(win,'keyup',keyboard(false));
        listen(win,'blur',function(){heldKeys=Object.create(null);if(bindings._cancelPointerInput)bindings._cancelPointerInput();input.cancel('focusLost');input.cancelCapture();});
        listen(canvas.ownerDocument,'visibilitychange',function(){if(canvas.ownerDocument.hidden){heldKeys=Object.create(null);if(bindings._cancelPointerInput)bindings._cancelPointerInput();input.cancel('suspended');input.cancelCapture();}});
        var detached=false;
        var detach=function() {if(detached)return;detached=true;attached.forEach(function(e){e[0].removeEventListener(e[1],e[2],true);});input.cancel('browserDetached');if(input.browserDetach===detach)input.browserDetach=null;};
        this.browserDetach=detach;return detach;
    };
    bindings.InputManager=InputManager; bindings.InputContext=InputContext;bindings.InputSnapshot=InputSnapshot;
    bindings.getInputManager=function() {
        if(!singleton){singleton=new InputManager(managerToken);if(typeof window!=='undefined' && bindings.canvas)singleton.attachBrowser(bindings.canvas);}
        return singleton;
    };
    if (typeof module!=='undefined' && module.exports) {
        ['InputManager','InputContext','InputSnapshot','getInputManager'].forEach(function(name){module.exports[name]=bindings[name];});
    }
})();

// @pdg-schema {"name":"InputVector","value":{"kind":"record","fields":{"x":{"type":"number","readonly":true},"y":{"type":"number","readonly":true}}}}
// @pdg-schema {"name":"InputBounds","value":{"kind":"record","fields":{"left":{"type":"number"},"top":{"type":"number"},"right":{"type":"number"},"bottom":{"type":"number"}}}}
// @pdg-schema {"name":"InputActionOptions","value":{"kind":"record","fields":{"type":{"one_of":[{"literal":"button"},{"literal":"axis"},{"literal":"vector2"}]},"mode":{"one_of":[{"literal":"direction"},{"literal":"position"},{"literal":"delta"}],"optional":true}}}}
// @pdg-schema {"name":"InputBinding","value":{"kind":"record","fields":{"id":{"type":"string"},"source":{"one_of":[{"literal":"key"},{"literal":"mouseButton"},{"literal":"keyAxis"},{"literal":"keyVector"},{"literal":"pointerPosition"},{"literal":"pointerDelta"},{"literal":"pointerDrag"},{"literal":"wheel"},{"literal":"touchButton"},{"literal":"touchDrag"},{"literal":"touchStick"},{"literal":"programmatic"}]},"code":{"type":"string","optional":true},"negative":{"type":"string","optional":true},"positive":{"type":"string","optional":true},"left":{"type":"string","optional":true},"right":{"type":"string","optional":true},"up":{"type":"string","optional":true},"down":{"type":"string","optional":true},"name":{"type":"string","optional":true},"button":{"one_of":[{"type":"number"},{"one_of":[{"literal":"left"},{"literal":"right"},{"literal":"middle"}]}],"optional":true},"modifiers":{"type":"number","optional":true},"normalize":{"type":"boolean","optional":true},"share":{"type":"boolean","optional":true},"bounds":{"schema":"InputBounds","optional":true},"coordinateSpace":{"one_of":[{"literal":"port"}],"optional":true},"radius":{"type":"number","optional":true},"component":{"one_of":[{"literal":"x"},{"literal":"y"}],"optional":true}}}}
// @pdg-schema {"name":"InputActionState","value":{"kind":"record","fields":{"held":{"type":"boolean","readonly":true},"pressed":{"type":"boolean","readonly":true},"released":{"type":"boolean","readonly":true},"value":{"type":"number","readonly":true},"vector":{"schema":"InputVector","readonly":true},"cancellationReason":{"type":"string","readonly":true}}}}
// @pdg-schema {"name":"InputSample","value":{"kind":"record","fields":{"kind":{"one_of":[{"literal":"key"},{"literal":"mouseButton"},{"literal":"pointer"},{"literal":"wheel"},{"literal":"touchBegin"},{"literal":"touchMove"},{"literal":"touchEnd"},{"literal":"touchCancel"},{"literal":"programmatic"},{"literal":"focusLost"}]},"code":{"type":"string","optional":true},"name":{"type":"string","optional":true},"down":{"type":"boolean","optional":true},"x":{"type":"number","optional":true},"y":{"type":"number","optional":true},"button":{"type":"number","optional":true},"contact":{"type":"number","optional":true},"modifiers":{"type":"number","optional":true},"coordinateSpace":{"one_of":[{"literal":"port"}],"optional":true},"displayLabel":{"type":"string","optional":true}}}}
// @pdg-schema {"name":"InputCaptureOptions","value":{"kind":"record","fields":{"devices":{"items":{"one_of":[{"literal":"keyboard"},{"literal":"mouse"},{"literal":"touch"},{"literal":"programmatic"}]},"optional":true},"timeoutSeconds":{"type":"number","optional":true},"movementThreshold":{"type":"number","optional":true}}}}
// @pdg-schema {"name":"InputCaptureResult","value":{"kind":"record","fields":{"status":{"one_of":[{"literal":"idle"},{"literal":"waiting"},{"literal":"candidate"},{"literal":"cancelled"},{"literal":"timeout"}]},"binding":{"schema":"InputBinding","nullable":true}}}}
// @pdg-schema {"name":"InputConflict","value":{"kind":"record","fields":{"context":{"type":"string"},"action":{"type":"string"},"slot":{"type":"string"}}}}
// @pdg-schema {"name":"InputOverride","value":{"kind":"record","fields":{"context":{"type":"string"},"action":{"type":"string"},"slot":{"type":"string"},"binding":{"schema":"InputBinding","nullable":true}}}}
// @pdg-schema {"name":"InputOverrides","value":{"kind":"record","fields":{"version":{"literal":1},"overrides":{"items":{"schema":"InputOverride"}}}}}
// @pdg-schema {"name":"InputContextOptions","value":{"kind":"record","fields":{"modal":{"type":"boolean","optional":true}}}}
// @pdg-class {"name":"InputManager","construction":{"kind":"singleton","access":"pdg.getInputManager"}}
// @pdg-class {"name":"InputContext","construction":{"kind":"factory","access":"InputManager.createContext"}}
// @pdg-class {"name":"InputSnapshot","construction":{"kind":"factory","access":"InputManager.advance"}}
// @pdg-member {"name":"pdg.getInputManager","type":"function","native":false,"params":[],"returns":"object InputManager"}
// @pdg-member {"name":"InputManager.createContext","type":"function","native":false,"params":[{"type":"string","name":"name"}],"returns":"object InputContext"}
// @pdg-member {"name":"InputManager.pushContext","type":"function","native":false,"params":[{"type":"object InputContext","name":"context"},{"name":"options","type":"object","contract":{"schema":"InputContextOptions"},"optional":true}],"returns":"this"}
// @pdg-member {"name":"InputManager.popContext","type":"function","native":false,"params":[{"type":"object InputContext","name":"context"}],"returns":"this"}
// @pdg-member {"name":"InputManager.advance","type":"function","native":false,"params":[{"name":"deltaSeconds","type":"number","optional":true}],"returns":"object InputSnapshot"}
// @pdg-member {"name":"InputManager.feed","type":"function","native":false,"params":[{"name":"sample","type":"object","contract":{"schema":"InputSample"}}],"returns":"this"}
// @pdg-member {"name":"InputManager.submit","type":"function","native":false,"params":[{"type":"string","name":"name"},{"name":"value","type":"object","contract":{"one_of":[{"type":"number"},{"type":"boolean"},{"schema":"InputVector"}]}}],"returns":"this"}
// @pdg-member {"name":"InputManager.cancel","type":"function","native":false,"params":[{"type":"string","name":"reason","optional":true}],"returns":"this"}
// @pdg-member {"name":"InputManager.beginCapture","type":"function","native":false,"params":[{"name":"options","type":"object","contract":{"schema":"InputCaptureOptions"},"optional":true}],"returns":"this"}
// @pdg-member {"name":"InputManager.cancelCapture","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"InputManager.captureResult","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"schema":"InputCaptureResult"}}
// @pdg-member {"name":"InputManager.conflicts","type":"function","native":false,"params":[{"name":"binding","type":"object","contract":{"schema":"InputBinding"}}],"returns":"object","returns_contract":{"items":{"schema":"InputConflict"}}}
// @pdg-member {"name":"InputManager.bindingLabel","type":"function","native":false,"params":[{"name":"binding","type":"object","contract":{"schema":"InputBinding"}}],"returns":"string"}
// @pdg-member {"name":"InputManager.exportOverrides","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"schema":"InputOverrides"}}
// @pdg-member {"name":"InputManager.importOverrides","type":"function","native":false,"params":[{"name":"data","type":"object","contract":{"one_of":[{"type":"string"},{"schema":"InputOverrides"}]}}],"returns":"string[]"}
// @pdg-member {"name":"InputManager.resetOverrides","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"InputManager.attachBrowser","type":"function","native":false,"params":[{"name":"canvas","type":"object","contract":{"builtin":"object"}}],"returns":"function","returns_contract":{"schema":"DisposeCallback"}}
// @pdg-member {"name":"InputContext.name","type":"string","readonly":true}
// @pdg-member {"name":"InputContext.defineAction","type":"function","native":false,"params":[{"type":"string","name":"name"},{"name":"options","type":"object","contract":{"schema":"InputActionOptions"}}],"returns":"number"}
// @pdg-member {"name":"InputContext.bind","type":"function","native":false,"params":[{"type":"string","name":"action"},{"name":"binding","type":"object","contract":{"schema":"InputBinding"}}],"returns":"this"}
// @pdg-member {"name":"InputContext.overrideBinding","type":"function","native":false,"params":[{"type":"string","name":"action"},{"type":"string","name":"slot"},{"name":"binding","type":"object","contract":{"schema":"InputBinding","nullable":true}}],"returns":"this"}
// @pdg-member {"name":"InputContext.updateBounds","type":"function","native":false,"params":[{"type":"string","name":"action"},{"type":"string","name":"slot"},{"name":"bounds","type":"object","contract":{"schema":"InputBounds"}}],"returns":"this"}
// @pdg-member {"name":"InputContext.resetOverrides","type":"function","native":false,"params":[{"type":"string","name":"action","optional":true}],"returns":"this"}
// @pdg-member {"name":"InputSnapshot.state","type":"function","native":false,"params":[{"name":"action","type":"object","contract":{"one_of":[{"type":"string"},{"type":"number"}]}}],"returns":"object","returns_contract":{"schema":"InputActionState"}}
// @pdg-member {"name":"InputSnapshot.pressed","type":"function","native":false,"params":[{"name":"action","type":"object","contract":{"one_of":[{"type":"string"},{"type":"number"}]}}],"returns":"boolean"}
// @pdg-member {"name":"InputSnapshot.held","type":"function","native":false,"params":[{"name":"action","type":"object","contract":{"one_of":[{"type":"string"},{"type":"number"}]}}],"returns":"boolean"}
// @pdg-member {"name":"InputSnapshot.released","type":"function","native":false,"params":[{"name":"action","type":"object","contract":{"one_of":[{"type":"string"},{"type":"number"}]}}],"returns":"boolean"}
// @pdg-member {"name":"InputSnapshot.axis","type":"function","native":false,"params":[{"name":"action","type":"object","contract":{"one_of":[{"type":"string"},{"type":"number"}]}}],"returns":"number"}
// @pdg-member {"name":"InputSnapshot.vector","type":"function","native":false,"params":[{"name":"action","type":"object","contract":{"one_of":[{"type":"string"},{"type":"number"}]}}],"returns":"object","returns_contract":{"schema":"InputVector"}}
// @pdg-schema {"name":"InputRecordedSample","value":{"kind":"record","fields":{"kind":{"one_of":[{"literal":"key"},{"literal":"mouseButton"},{"literal":"pointer"},{"literal":"wheel"},{"literal":"touchBegin"},{"literal":"touchMove"},{"literal":"touchEnd"},{"literal":"touchCancel"},{"literal":"programmatic"},{"literal":"focusLost"}]},"code":{"type":"string","optional":true},"name":{"type":"string","optional":true},"down":{"type":"boolean","optional":true},"x":{"type":"number","optional":true},"y":{"type":"number","optional":true},"button":{"type":"number","optional":true},"contact":{"one_of":[{"type":"number"},{"type":"string"}],"optional":true},"modifiers":{"type":"number","optional":true},"coordinateSpace":{"one_of":[{"literal":"port"}],"optional":true},"displayLabel":{"type":"string","optional":true}}}}
// @pdg-schema {"name":"InputRecordedSampleEvent","value":{"kind":"record","fields":{"sample":{"schema":"InputRecordedSample"}}}}
// @pdg-schema {"name":"InputRecordedCancelEvent","value":{"kind":"record","fields":{"cancel":{"type":"string"}}}}
// @pdg-schema {"name":"InputRecordedCaptureEvent","value":{"kind":"record","fields":{"captureStatus":{"one_of":[{"literal":"cancelled"},{"literal":"timeout"}]}}}}
// @pdg-schema {"name":"InputRecordedFrame","value":{"kind":"record","fields":{"deltaSeconds":{"type":"number"},"events":{"items":{"one_of":[{"schema":"InputRecordedSampleEvent"},{"schema":"InputRecordedCancelEvent"},{"schema":"InputRecordedCaptureEvent"}]}}}}}
// @pdg-schema {"name":"InputStream","value":{"kind":"record","fields":{"format":{"literal":"pdg-input-stream"},"version":{"literal":1},"configuration":{"builtin":"object"},"initial":{"builtin":"object"},"frames":{"items":{"schema":"InputRecordedFrame"}}}}}
// @pdg-schema {"name":"InputReplayStatus","value":{"kind":"record","fields":{"playing":{"type":"boolean"},"finished":{"type":"boolean"},"frame":{"type":"number"},"totalFrames":{"type":"number"},"deltaSeconds":{"type":"number"}}}}
// @pdg-member {"name":"InputManager.beginRecording","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"InputManager.isRecording","type":"function","native":false,"params":[],"returns":"boolean"}
// @pdg-member {"name":"InputManager.getRecording","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"schema":"InputStream"}}
// @pdg-member {"name":"InputManager.drainRecordedFrames","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"items":{"schema":"InputRecordedFrame"}}}
// @pdg-member {"name":"InputManager.endRecording","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"schema":"InputStream"}}
// @pdg-member {"name":"InputManager.beginReplay","type":"function","native":false,"params":[{"name":"stream","type":"object","contract":{"one_of":[{"type":"string"},{"schema":"InputStream"}]}}],"returns":"this"}
// @pdg-member {"name":"InputManager.cancelReplay","type":"function","native":false,"params":[{"name":"reason","type":"string","optional":true}],"returns":"this"}
// @pdg-member {"name":"InputManager.getReplayStatus","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"schema":"InputReplayStatus"}}

// BEGIN MECHANICAL JOINT VALUES
(function(pdg) {
    'use strict';
    const motionValues=new WeakMap(), boneValues=new WeakMap(), jointValues=new WeakMap(), jiggleValues=new WeakMap();
    const motionData=a=>motionValues.get(a), boneData=a=>boneValues.get(a), jointData=a=>jointValues.get(a);
    const fields=['minimum','maximum','initial','rest','stiffness','damping','friction','speed','maxEffort','ratchetStep','ratchetPhase','motorEffort'];
    const finite=v=>{if(typeof v!=='number'||!Number.isFinite(v))throw new TypeError('Expected a finite joint value');return v;};
    const nonnegative=(v,unlimited=false)=>{if(typeof v!=='number'||Number.isNaN(v)||v<0||(!unlimited&&!Number.isFinite(v)))throw new RangeError('Expected a nonnegative joint value');return v;};
    const point=p=>({x:finite(p.x),y:finite(p.y)});
    const axis=p=>{const v=point(p),n=Math.hypot(v.x,v.y);if(!n)throw new RangeError('Joint direction must be nonzero');return {x:v.x/n,y:v.y/n};};
    const jiggleFields=['lag','tremor','tremorFrequency','imprecision','correctionRate','seed','enabled'];
    class JiggleAttributes {
        constructor(source){if(source!==undefined&&!(source instanceof JiggleAttributes))throw new TypeError('Expected JiggleAttributes');jiggleValues.set(this,source?{...jiggleValues.get(source)}:{});}
        setLag(seconds){jiggleValues.get(this).lag=nonnegative(seconds);jiggleValues.get(this).enabled=true;return this;}
        setTremor(amplitude,frequency=8){nonnegative(amplitude);nonnegative(frequency);Object.assign(jiggleValues.get(this),{tremor:amplitude,tremorFrequency:frequency,enabled:true});return this;}
        setImprecision(amplitude,correctionRate=4){nonnegative(amplitude);nonnegative(correctionRate);Object.assign(jiggleValues.get(this),{imprecision:amplitude,correctionRate,enabled:true});return this;}
        setCorrectionRate(rate){jiggleValues.get(this).correctionRate=nonnegative(rate);return this;}
        setSeed(seed){if(!Number.isInteger(seed)||seed<0||seed>4294967295)throw new RangeError('Expected uint32 jiggle seed');jiggleValues.get(this).seed=seed;return this;}
        setEnabled(enabled){if(typeof enabled!=='boolean')throw new TypeError('Expected jiggle enabled boolean');jiggleValues.get(this).enabled=enabled;return this;}
        getLag(){return jiggleValues.get(this).lag;}
        getTremor(){return jiggleValues.get(this).tremor;}
        getTremorFrequency(){return jiggleValues.get(this).tremorFrequency;}
        getImprecision(){return jiggleValues.get(this).imprecision;}
        getCorrectionRate(){return jiggleValues.get(this).correctionRate;}
        getSeed(){return jiggleValues.get(this).seed;}
        getEnabled(){return jiggleValues.get(this).enabled;}
        clone(){return new JiggleAttributes(this);}
    }
    class JointMotionAttributes {
        constructor(source) {motionValues.set(this,{});if(source){if(!(source instanceof JointMotionAttributes))throw new TypeError('Expected motion attributes');Object.assign(motionData(this),motionData(source));}}
        getMinimum(){return motionData(this).minimum;}
        getMaximum(){return motionData(this).maximum;}
        getPosition(){return motionData(this).initial;}
        getRestPosition(){return motionData(this).rest;}
        getStiffness(){return motionData(this).stiffness;}
        getDamping(){return motionData(this).damping;}
        getFriction(){return motionData(this).friction;}
        getMotorSpeed(){return motionData(this).speed;}
        getMaxEffort(){return motionData(this).maxEffort;}
        getRatchetStep(){return motionData(this).ratchetStep;}
        getRatchetPhase(){return motionData(this).ratchetPhase;}
        getMotorEffort(){return motionData(this).motorEffort;}
        setLimits(a,b){finite(a);finite(b);if(a>b)throw new RangeError('Unordered joint limits');motionData(this).minimum=a;motionData(this).maximum=b;return this;}
        clearLimits(){motionData(this).minimum=-Infinity;motionData(this).maximum=Infinity;return this;}
        setPosition(v){motionData(this).initial=finite(v);return this;}
        setSpring(r,k,d){finite(r);nonnegative(k);nonnegative(d);motionData(this).rest=r;motionData(this).stiffness=k;motionData(this).damping=d;return this;}
        disableSpring(){motionData(this).stiffness=0;return this;}
        setDamping(v){motionData(this).damping=nonnegative(v);return this;}
        setFriction(v){motionData(this).friction=nonnegative(v);return this;}
        setMotor(v,b){finite(v);nonnegative(b);motionData(this).speed=v;motionData(this).motorEffort=b;return this;}
        disableMotor(){motionData(this).motorEffort=0;return this;}
        setMaxEffort(v){motionData(this).maxEffort=nonnegative(v,true);return this;}
        setRatchet(s,p=0){finite(s);finite(p);if(!s)throw new RangeError('Ratchet step must be nonzero');motionData(this).ratchetStep=s;motionData(this).ratchetPhase=p;return this;}
        disableRatchet(){motionData(this).ratchetStep=0;return this;}
        clone(){return new this.constructor(this);}
    }
    class SlideAttributes extends JointMotionAttributes {}
    class PivotMotionAttributes extends JointMotionAttributes {}
    const primaryMotion=a=>jointData(a).segments.find(s=>s.kind===1)||jointData(a).segments.find(s=>s.kind===0&&!s.fixed);
    const primaryPivot=a=>jointData(a).segments.find(s=>s.kind===1)||jointData(a).segments.find(s=>s.kind===-1&&s.id==='@primaryPivot');
    const setPrimaryPivotAttributes=(a,motion)=>{const pivot=primaryPivot(a);
        if(pivot)return a.setSegmentAttributes(pivot.id,motion);
        if(jointData(a).nativeConstraint||jointData(a).segments.some(s=>s.kind>=0))throw new Error('Joint has no angular pivot');
        return a.setSegmentAttributes('@primaryPivot',motion);
    };
    const importLegacyAngles=a=>{const bone=jointData(a).bone;if(!bone)return a;
        if(a.getMinimumAngle()===undefined&&a.getMaximumAngle()===undefined){
            if(bone.angleLimitsEnabled===false)a.clearAngleLimits();
            else if(bone.minimumAngle!==undefined&&bone.maximumAngle!==undefined)a.setAngleLimits(bone.minimumAngle,bone.maximumAngle);
            else if(bone.minimumAngle!==undefined||bone.maximumAngle!==undefined||bone.angleLimitsEnabled)throw new TypeError('Missing bone angle limits');
        }
        delete bone.minimumAngle;delete bone.maximumAngle;delete bone.angleLimitsEnabled;return a;
    };
    const legacyBoneValue=(a,k)=>k==='minimumAngle'?(a.getAngleLimitsEnabled()?a.getMinimumAngle():undefined):k==='maximumAngle'?(a.getAngleLimitsEnabled()?a.getMaximumAngle():undefined):k==='angleLimitsEnabled'?a.getAngleLimitsEnabled():boneData(a)[k];
    const boneFields=['minimumAngle','maximumAngle','minimumTwist','maximumTwist','twistWeight','twistStiffness','twistBreakTorque','angleLimitsEnabled','twistLimitsEnabled','twistChainEnabled'];
    function segment(id,kind,motion,frame={x:0,y:0,angle:0},direction={x:1,y:0},fixed=false){
        if(typeof id!=='string'||!id.length||unescape(encodeURIComponent(id)).length>128||id.includes('\0')||id==='closure'||id==='ik'||id==='@primaryMotion'||(id==='@primaryPivot'&&kind!==-1)||(kind!==-1&&(id==='slotA'||id==='slotB')))throw new TypeError('Invalid joint segment ID');
        if(!(motion instanceof JointMotionAttributes))throw new TypeError('Expected motion attributes');
        return {id,kind,frame,direction,fixed,motion:motion.clone()};
    }
    const copySegment=s=>({...s,frame:{...s.frame},direction:{...s.direction},motion:s.motion.clone()});
    const copySlot=s=>s && {...s,direction:{...s.direction},motion:s.motion.clone()};
    class JointAttributes {
        constructor(source){jointValues.set(this,{segments:[],jiggle:new Map()});if(source){if(!(source instanceof JointAttributes))throw new TypeError("Expected JointAttributes");const d=jointData(source);jointValues.set(this,{...d,segments:d.segments.map(copySegment),anchorA:d.anchorA&&{...d.anchorA},anchorB:d.anchorB&&{...d.anchorB},slotA:copySlot(d.slotA),slotB:copySlot(d.slotB),nativeConstraint:d.nativeConstraint&&d.nativeConstraint.slice(),bone:d.bone&&{...d.bone},jiggle:new Map(Array.from(d.jiggle,([coordinate,settings])=>[coordinate,settings.clone()]))});}}
        setJiggle(settings,coordinate){
            if(!(settings instanceof JiggleAttributes))throw new TypeError('Expected JiggleAttributes');
            if(coordinate===undefined){const primary=primaryMotion(this);
                if(primary)coordinate=primary.id;
                else if(jointData(this).nativeConstraint||jointData(this).segments.some(s=>s.kind>=0))throw new TypeError('Joint has no motion for jiggle');
                else coordinate='@primaryMotion';
            }
            if(typeof coordinate!=='string'||coordinate.length===0||coordinate.length>128||coordinate.includes('\0'))throw new TypeError('Invalid jiggle coordinate');
            let existing=jointData(this).jiggle.get(coordinate);if(!existing){existing=new JiggleAttributes();jointData(this).jiggle.set(coordinate,existing);}
            Object.assign(jiggleValues.get(existing),jiggleValues.get(settings));return this;
        }
        getJiggle(coordinate){
            let result;
            if(coordinate===undefined){const pending=jointData(this).jiggle.get('@primaryMotion');if(pending)result=pending.clone();const primary=primaryMotion(this);coordinate=primary?primary.id:'@primaryMotion';}
            const settings=jointData(this).jiggle.get(coordinate);if(settings){if(!result)result=settings.clone();else Object.assign(jiggleValues.get(result),jiggleValues.get(settings));}return result;
        }
        getSegments(){return jointData(this).segments.map(copySegment);}
        getAnchorA(){return jointData(this).anchorA && new pdg.Point(jointData(this).anchorA.x,jointData(this).anchorA.y);}
        getAnchorB(){return jointData(this).anchorB && new pdg.Point(jointData(this).anchorB.x,jointData(this).anchorB.y);}
        getSlotA(){return copySlot(jointData(this).slotA);}
        getSlotB(){return copySlot(jointData(this).slotB);}
        getBreakForce(){return jointData(this).breakForce;}
        getBreakTorque(){return jointData(this).breakTorque;}
        getMaxForce(){return jointData(this).maxForce;}
        getMaxTorque(){return jointData(this).maxTorque;}
        getCollideBodies(){return jointData(this).collideBodies;}
        addFixed(id,offset,frameAngle=0){const p=point(offset);jointData(this).segments.push(segment(id,0,new JointMotionAttributes().setLimits(0,0).setPosition(0),{...p,angle:finite(frameAngle)},{x:1,y:0},true));return this;}
        addSlide(id,direction,motion=new JointMotionAttributes(),origin={x:0,y:0},frameAngle=0){const p=point(origin);jointData(this).segments.push(segment(id,0,motion,{...p,angle:finite(frameAngle)},axis(direction)));return this;}
        addPivot(id,motion=new JointMotionAttributes(),referenceAngle=0){const s=segment(id,1,motion,{x:0,y:0,angle:finite(referenceAngle)}),pivot=primaryPivot(this);
            if(!pivot||pivot.kind===-1){const pending=jointData(this).segments.findIndex(s=>s.id==='@primaryPivot');if(pending!==-1){s.motion=jointData(this).segments[pending].motion.clone();Object.assign(motionData(s.motion),motionData(motion));jointData(this).segments.splice(pending,1);}}
            jointData(this).segments.push(s);return this;
        }
        setAnchorA(p){jointData(this).anchorA=point(p);return this;}
        setAnchorB(p){jointData(this).anchorB=point(p);return this;}
        setSlotA(v,length){return invokePrivateBinding(this, "_slot", 'slotA',v,length);}
        setSlotB(v,length){return invokePrivateBinding(this, "_slot", 'slotB',v,length);}
        _slot(k,v,length){const direction=axis(v);nonnegative(length);jointData(this)[k]={direction,length,motion:new JointMotionAttributes().setLimits(0,length).setPosition(0)};return this;}
        clearSlotA(){delete jointData(this).slotA;return this;}
        clearSlotB(){delete jointData(this).slotB;return this;}
        setSlotAttributesA(m){return invokePrivateBinding(this, "_slotMotion", 'slotA',m);}
        setSlotAttributesB(m){return invokePrivateBinding(this, "_slotMotion", 'slotB',m);}
        _slotMotion(k,m){if(!(m instanceof JointMotionAttributes))throw new TypeError('Expected motion attributes');if(!jointData(this)[k])return this.setSegmentAttributes(k,m);Object.assign(motionData(jointData(this)[k].motion),motionData(m));if(m.getMinimum()===-Infinity&&m.getMaximum()===Infinity){jointData(this)[k].motion.setLimits(0,jointData(this)[k].length);}return this;}
        setSegmentAttributes(id,m){if(!(m instanceof JointMotionAttributes))throw new TypeError('Expected motion attributes');const existing=jointData(this).segments.find(s=>s.id===id);if(existing)Object.assign(motionData(existing.motion),motionData(m));else jointData(this).segments.push(segment(id,-1,m));return this;}
        setBreakForce(v){jointData(this).breakForce=nonnegative(v);return this;}
        setBreakTorque(v){jointData(this).breakTorque=nonnegative(v);return this;}
        setMaxForce(v){jointData(this).maxForce=nonnegative(v,true);return this;}
        setMaxTorque(v){jointData(this).maxTorque=nonnegative(v,true);return this;}
        setAngleLimits(min,max){return setPrimaryPivotAttributes(this,new PivotMotionAttributes().setLimits(min,max));}
        clearAngleLimits(){return setPrimaryPivotAttributes(this,new PivotMotionAttributes().clearLimits());}
        getMinimumAngle(){const pivot=primaryPivot(this);return pivot?pivot.motion.getMinimum():undefined;}
        getMaximumAngle(){const pivot=primaryPivot(this);return pivot?pivot.motion.getMaximum():undefined;}
        getAngleLimitsEnabled(){const lo=this.getMinimumAngle(),hi=this.getMaximumAngle();return lo===undefined&&hi===undefined?undefined:(lo!==undefined&&Number.isFinite(lo))||(hi!==undefined&&Number.isFinite(hi));}
        setCollideBodies(v){if(typeof v!=='boolean')throw new TypeError('Expected boolean');jointData(this).collideBodies=v;return this;}
        _nativeConstraint(type,values){if(values.length!==9 || values.some(v=>typeof v!=='number'||!Number.isFinite(v)))throw new TypeError('Invalid native constraint values');jointData(this).nativeConstraint=[type,...values];return this;}
        clone(){return invokePrivateBinding(JointAttributes, "_decode", invokePrivateBinding(this, "_encode"));}
        _encode(){
            const v=[5],optional=x=>{v.push(x===undefined?0:1);if(x!==undefined)v.push(x);};
            const p=x=>{v.push(x?1:0);if(x)v.push(x.x,x.y);};
            const m=x=>{for(const k of fields)optional(motionData(x)[k]);};
            p(jointData(this).anchorA);p(jointData(this).anchorB);
            for(const s of [jointData(this).slotA,jointData(this).slotB]){v.push(s?1:0);if(s){v.push(s.direction.x,s.direction.y,s.length);m(s.motion);}}
            for(const k of ['breakForce','breakTorque','maxForce','maxTorque'])optional(jointData(this)[k]);optional(jointData(this).collideBodies===undefined?undefined:Number(jointData(this).collideBodies));
            v.push(jointData(this).segments.length);for(const s of jointData(this).segments){const bytes=unescape(encodeURIComponent(s.id));v.push(bytes.length);for(let i=0;i<bytes.length;++i)v.push(bytes.charCodeAt(i));v.push(s.kind,s.frame.x,s.frame.y,s.frame.angle,s.direction.x,s.direction.y,Number(s.fixed));m(s.motion);}
            const primitive=jointData(this).nativeConstraint;v.push(primitive?1:0);if(primitive)v.push(...primitive);const bone=jointData(this).bone;v.push(bone?1:0);if(bone)for(const k of boneFields)optional(typeof bone[k]==='boolean'?Number(bone[k]):bone[k]);v.push(jointData(this).jiggle.size);for(const [coordinate,settings] of jointData(this).jiggle){const bytes=unescape(encodeURIComponent(coordinate));v.push(bytes.length,...Array.from(bytes,c=>c.charCodeAt(0)));for(const k of jiggleFields){const x=jiggleValues.get(settings)[k];optional(typeof x==='boolean'?Number(x):x);}}return v;
        }
        static _decode(v){
            let i=0;const n=()=>{if(i===v.length||typeof v[i]!=='number'||Number.isNaN(v[i]))throw new TypeError('Invalid joint packet');return v[i++];};
            const integer=(lo,hi)=>{const x=n();if(!Number.isInteger(x)||x<lo||x>hi)throw new TypeError('Invalid joint packet integer');return x;};
            const optional=()=>integer(0,1)?n():undefined;
            const p=()=>integer(0,1)?{x:finite(n()),y:finite(n())}:undefined;
            let version;const m=()=>{const a=new JointMotionAttributes();for(const k of (version>=2?fields:fields.slice(0,-1))){const x=optional();if(x!==undefined)motionData(a)[k]=x;}return a;};
            version=integer(1,5);let a=new JointAttributes();jointData(a).anchorA=p();jointData(a).anchorB=p();
            for(const k of ['slotA','slotB'])if(integer(0,1))jointData(a)[k]={direction:{x:n(),y:n()},length:n(),motion:m()};
            for(const k of ['breakForce','breakTorque','maxForce','maxTorque']){const x=optional();if(x!==undefined)jointData(a)[k]=x;}const c=optional();if(c!==undefined){if(c!==0&&c!==1)throw new TypeError('Invalid collision flag');jointData(a).collideBodies=!!c;}
            const count=integer(0,5);for(let k=0;k<count;++k){let id='';const bytes=integer(1,128);for(let b=0;b<bytes;++b)id+=String.fromCharCode(integer(0,255));id=decodeURIComponent(escape(id));const kind=integer(-1,1),frame={x:n(),y:n(),angle:n()},direction={x:n(),y:n()},fixed=!!integer(0,1);jointData(a).segments.push(segment(id,kind,m(),frame,direction,fixed));}
            if(version>=3 && integer(0,1)){jointData(a).nativeConstraint=[];for(let k=0;k<10;++k)jointData(a).nativeConstraint.push(n());}
            if(version>=4&&integer(0,1)){a=new BoneJointAttributes(a);for(const k of boneFields){const x=optional();if(x!==undefined){if(k.endsWith('Enabled')){if(x!==0&&x!==1)throw new TypeError('Invalid bone attribute boolean');boneData(a)[k]=!!x;}else boneData(a)[k]=finite(x);}}}
            if(version>=5){const count=integer(0,5);for(let index=0;index<count;++index){let coordinate='',length=integer(1,128);while(length--)coordinate+=String.fromCharCode(integer(0,255));coordinate=decodeURIComponent(escape(coordinate));if(jointData(a).jiggle.has(coordinate))throw new TypeError('Duplicate jiggle coordinate');const settings=new JiggleAttributes();for(const k of jiggleFields){const x=optional();if(x!==undefined){if(k==='enabled'){if(x!==0&&x!==1)throw new TypeError('Invalid jiggle enabled flag');jiggleValues.get(settings)[k]=!!x;}else jiggleValues.get(settings)[k]=nonnegative(x);}}a.setJiggle(settings,coordinate);}}
            if(i!==v.length)throw new TypeError('Trailing joint packet values');return importLegacyAngles(a);
        }
    }
    class BoneJointAttributes extends JointAttributes {
        constructor(source){super(source);jointData(this).bone=jointData(this).bone||{};boneValues.set(this,jointData(this).bone);}
        getMinimumTwist(){return boneData(this).minimumTwist;}
        getMaximumTwist(){return boneData(this).maximumTwist;}
        getTwistWeight(){return boneData(this).twistWeight;}
        getTwistStiffness(){return boneData(this).twistStiffness;}
        getTwistBreakTorque(){return boneData(this).twistBreakTorque;}
        getTwistLimitsEnabled(){return boneData(this).twistLimitsEnabled;}
        getTwistChainEnabled(){return boneData(this).twistChainEnabled;}
        setTwistLimits(a,b){finite(a);finite(b);if(a>b)throw new RangeError('Invalid twist range');boneData(this).minimumTwist=a;boneData(this).maximumTwist=b;boneData(this).twistLimitsEnabled=true;return this;}
        clearTwistLimits(){boneData(this).twistLimitsEnabled=false;return this;}
        setTwistChain(weight=1,stiffness=1){nonnegative(weight);finite(stiffness);if(stiffness<=0||!Number.isFinite(weight/stiffness)||!Number.isFinite(1/stiffness))throw new RangeError('Invalid twist stiffness');boneData(this).twistWeight=weight;boneData(this).twistStiffness=stiffness;boneData(this).twistChainEnabled=true;return this;}
        clearTwistChain(){boneData(this).twistChainEnabled=false;return this;}
        setTwistBreakTorque(v){boneData(this).twistBreakTorque=nonnegative(v);return this;}
        clone(){return new BoneJointAttributes(this);}
        _encodeBone(){const v=[1];for(const k of boneFields){const x=legacyBoneValue(this,k);v.push(x===undefined?0:1);if(x!==undefined)v.push(typeof x==='boolean'?Number(x):x);}return v;}
        static _decodeBone(v){if(v[0]!==1)throw new TypeError('Invalid bone attribute version');let i=1;const a=new BoneJointAttributes();for(const k of boneFields){const flag=v[i++];if(flag!==0&&flag!==1)throw new TypeError('Invalid bone attribute flag');if(flag){const x=v[i++];finite(x);if(k.endsWith('Enabled')){if(x!==0&&x!==1)throw new TypeError('Invalid bone attribute flag');boneData(a)[k]=!!x;}else boneData(a)[k]=x;}}if(i!==v.length)throw new TypeError('Trailing bone attributes');return importLegacyAngles(a);}
    }
    const presets={
        fixedJoint:(offset=new pdg.Point(),angle=0)=>new JointAttributes().addFixed('fixed',offset,angle),
        slideJoint:(direction,motion=new SlideAttributes(),origin=new pdg.Point(),angle=0)=>new JointAttributes().addSlide('slide',direction,motion,origin,angle),
        hingeJoint:(a=new pdg.Point(),b=new pdg.Point(),motion=new PivotMotionAttributes(),angle=0)=>new JointAttributes().addPivot('hinge',motion,angle).setAnchorA(a).setAnchorB(b),
        armJoint:(arm,motion=new PivotMotionAttributes(),a=new pdg.Point(),angle=0)=>new JointAttributes().addPivot('hinge',motion).addFixed('arm',arm,angle).setAnchorA(a),
        grooveJoint:(start,direction,length,b=new pdg.Point(),travel=new SlideAttributes(),motion=new PivotMotionAttributes())=>presets.hingeJoint(start,b,motion).setSlotA(direction,length).setSlotAttributesA(travel),
        swivelJoint:(length,a=new pdg.Point(),b=new pdg.Point(),ma=new PivotMotionAttributes(),mb=new PivotMotionAttributes())=>{finite(length);if(length<=0)throw new RangeError('Swivel length must be positive');return new JointAttributes().addPivot('pivotA',ma).addFixed('connector',new pdg.Point(length,0)).addPivot('pivotB',mb).setAnchorA(a).setAnchorB(b);},
        slideSwivelJoint:(extension,a=new pdg.Point(),b=new pdg.Point(),ma=new PivotMotionAttributes(),mb=new PivotMotionAttributes())=>{if(!(extension instanceof JointMotionAttributes)||!(extension.getMinimum()>0))throw new RangeError('Swivel extension needs a positive minimum');return new JointAttributes().addPivot('pivotA',ma).addSlide('extension',new pdg.Vector(1,0),extension).addPivot('pivotB',mb).setAnchorA(a).setAnchorB(b);},
        grooveSwivelJoint:(length,start,direction,track,b=new pdg.Point(),travel=new SlideAttributes(),ma=new PivotMotionAttributes(),mb=new PivotMotionAttributes())=>presets.swivelJoint(length,start,b,ma,mb).setSlotA(direction,track).setSlotAttributesA(travel)
    };
    Object.assign(pdg,presets);if(typeof module!=='undefined'&&module.exports)Object.assign(module.exports,presets);
    for(const [key,value] of Object.entries({JointAttributes,JointMotionAttributes,SlideAttributes,PivotMotionAttributes,BoneJointAttributes,JiggleAttributes})){
        pdg[key]=value;if(typeof module!=='undefined'&&module.exports)module.exports[key]=value;
    }
})(typeof bindings==='undefined'?module.exports:bindings);

// END MECHANICAL JOINT VALUES

// BEGIN MECHANICAL JOINT HANDLES
(function(pdg){
    'use strict';
    if(!pdg.PhysicsBody||!pdg.Joint)return;
    pdg.PhysicsBody.prototype.createJoint=function(other,attributes){
        if(!(attributes instanceof pdg.JointAttributes))throw new TypeError('Expected JointAttributes');
        const joint=invokePrivateBinding(this, "_createJoint", other,invokePrivateBinding(attributes, "_encode"));return typeof pdg._emscriptenRememberObject==='function'?pdg._emscriptenRememberObject(joint):joint;
    };
    const p=pdg.Joint.prototype,facades=new WeakMap();
    p.getAttributes=function(){return invokePrivateBinding(pdg.JointAttributes, "_decode", invokePrivateBinding(this, "_command", 0,[]));};
    p.updateAttributes=function(a){if(!(a instanceof pdg.JointAttributes))throw new TypeError('Expected JointAttributes');invokePrivateBinding(this, "_command", 1,invokePrivateBinding(a, "_encode"));return this;};
    p.resetAttributes=function(a){if(!(a instanceof pdg.JointAttributes))throw new TypeError('Expected JointAttributes');invokePrivateBinding(this, "_command", 2,invokePrivateBinding(a, "_encode"));return this;};
    p.getState=function(){const v=invokePrivateBinding(this, "_command", 3,[]),n=v[3];return {active:!!v[0],broken:!!v[1],revision:v[2],coordinates:v.slice(4,4+n),velocities:v.slice(4+n)};};
    p.isActive=function(){return this.getState().active;};p.isBroken=function(){return this.getState().broken;};
    p.getDiagnostics=function(){const v=invokePrivateBinding(this, "_command", 4,[]);return {positionError:v[0],angleError:v[1],force:v[2],torque:v[3],rank:v[4],saturated:!!v[5],error:String.fromCharCode(...v.slice(6))};};
    function jointIKMatch(target,options){if(!target||typeof target!=='object'||!options||typeof options!=='object')throw new TypeError('Expected IK target and options');if(options.matchOrientation!==undefined&&typeof options.matchOrientation!=='boolean')throw new TypeError('Expected matchOrientation boolean');return options.matchOrientation===undefined?(target.angle===undefined?0:1):(options.matchOrientation?1:0);}
    p.clearSlotA=function(){invokePrivateBinding(this, "_command", 12,[0]);return this;};
    p.clearSlotB=function(){invokePrivateBinding(this, "_command", 12,[1]);return this;};
    p.onBreak=function(callback){if(callback===undefined){invokePrivateBinding(this, "_break", undefined);return this;}if(typeof callback!=='function')throw new TypeError('Expected break handler');const joint=this,bodyA=this.getBodyA(),bodyB=this.getBodyB();invokePrivateBinding(this, "_break", (reason,force,torque)=>{try{const a=joint.getAttributes();callback({joint,bodyA,bodyB,reason:reason?'torque':'force',force,torque,threshold:reason?a.breakTorque:a.breakForce});return 0;}catch(error){return NaN;}});return this;};
    p.resetJiggle=function(){invokePrivateBinding(this, "_command", 15,[]);return this;};
    p.setLag=function(seconds){return this.updateAttributes(new pdg.JointAttributes().setJiggle(new pdg.JiggleAttributes().setLag(seconds)));};
    p.setTremor=function(amplitude,frequency=8){return this.updateAttributes(new pdg.JointAttributes().setJiggle(new pdg.JiggleAttributes().setTremor(amplitude,frequency)));};
    p.setImprecision=function(amplitude,correctionRate=4){return this.updateAttributes(new pdg.JointAttributes().setJiggle(new pdg.JiggleAttributes().setImprecision(amplitude,correctionRate)));};
    p.setCorrectionRate=function(perSecond){return this.updateAttributes(new pdg.JointAttributes().setJiggle(new pdg.JiggleAttributes().setCorrectionRate(perSecond)));};
    p.setJiggleSeed=function(seed){return this.updateAttributes(new pdg.JointAttributes().setJiggle(new pdg.JiggleAttributes().setSeed(seed)));};
    p.setJiggleEnabled=function(enabled){return this.updateAttributes(new pdg.JointAttributes().setJiggle(new pdg.JiggleAttributes().setEnabled(enabled)));};
    p.disconnect=function(){invokePrivateBinding(this, "_command", 6,[]);return this;};
    function JointSolvers(joint){if(!(joint instanceof pdg.Joint))throw new TypeError('Solver facade requires a Joint');let rate=.2,iterations=12;Object.assign(this,{
        list(){const v=invokePrivateBinding(joint, "_command", 8,[]);let i=1;const text=()=>{let s='',n=v[i++];while(n--)s+=String.fromCharCode(v[i++]);return decodeURIComponent(escape(s));};const list=[];for(let k=0;k<v[0];++k)list.push({role:text(),implementation:text(),required:!!v[i++]});return list;},
        setCorrectionRate(value){invokePrivateBinding(joint, "_command", 7,[value,iterations]);rate=value;return this;},
        setIterations(value){invokePrivateBinding(joint, "_command", 7,[rate,value]);iterations=value;return this;},
        setResponse(coordinate,callback){if(typeof callback!=='function')throw new TypeError('Expected response callback');invokePrivateBinding(joint, "_response", coordinate,(position,velocity,seconds)=>{try{return callback({position,velocity,seconds});}catch(error){return NaN;}});return this;},
        reset(coordinate){invokePrivateBinding(joint, "_response", coordinate,undefined);return this;},
        replace(coordinate,implementation,parameters=[]){const encode=s=>{if(typeof s!=='string')throw new TypeError('Expected solver name');const b=unescape(encodeURIComponent(s));return [b.length,...Array.from(b,c=>c.charCodeAt(0))];};invokePrivateBinding(joint, "_command", 9,[...encode(coordinate),...encode(implementation),...parameters]);return this;},
        selectIK(implementation){return this.replace('ik',implementation);}
    });}
    Object.defineProperty(p,'solvers',{get:function(){let f=facades.get(this);if(!f){f=new JointSolvers(this);facades.set(this,f);}return f;}});
    class JointIKChain {
        constructor(joints){if(!Array.isArray(joints)||!joints.length||joints.length>64)throw new TypeError('Expected one to 64 joints');this.joints=joints.slice();invokePrivateBinding(this, "_validate");this._implementation='pdg.dls.v1';const owner=this;Object.defineProperty(this,'solvers',{value:{select(implementation){if(typeof implementation!=='string')throw new TypeError('Expected solver name');const bytes=unescape(encodeURIComponent(implementation));invokePrivateBinding(owner.joints[0], "_command", 14,[bytes.length,...Array.from(bytes,c=>c.charCodeAt(0))]);owner._implementation=implementation;return this;},list(){return [{role:'ik',implementation:owner._implementation,required:true}];},reset(){return this.select('pdg.dls.v1');}}});}
        _validate(){for(let i=0;i<this.joints.length;++i){const j=this.joints[i];if(!(j instanceof pdg.Joint)||!j.isActive())throw new TypeError('Expected active mechanical joints');if(i){const a=this.joints[i-1].getBodyB(),b=j.getBodyA();if(a!==b&&!(typeof a.isAliasOf==='function'&&a.isAliasOf(b)))throw new Error('Joint IK chain must be contiguous in A to B order');}}}
        solve(target,options={}){invokePrivateBinding(this, "_validate");const packet=[target.x,target.y,target.angle===undefined?0:target.angle,jointIKMatch(target,options),options.tolerance===undefined?1e-6:options.tolerance,options.maxIterations===undefined?128:options.maxIterations,this.joints.length];
            for(const j of this.joints){const a=invokePrivateBinding(j.getAttributes(), "_encode"),q=j.getState().coordinates;packet.push(a.length,...a,q.length,...q);}
            const bytes=unescape(encodeURIComponent(this._implementation));packet.push(bytes.length,...Array.from(bytes,c=>c.charCodeAt(0)));
            const v=invokePrivateBinding(this.joints[0], "_command", 10,packet);let i=6;const frames=[],coordinates=[];for(let k=0;k<v[5];++k){frames.push({x:v[i++],y:v[i++],angle:v[i++]});const n=v[i++];coordinates.push(v.slice(i,i+n));i+=n;}return {converged:!!v[0],limited:!!v[1],positionError:v[2],angleError:v[3],iterations:v[4],frames,coordinates};}
    }
    pdg.JointSolvers=JointSolvers;if(typeof module!=='undefined'&&module.exports)module.exports.JointSolvers=JointSolvers;
    pdg.JointIKChain=JointIKChain;if(typeof module!=='undefined'&&module.exports)module.exports.JointIKChain=JointIKChain;
    if(typeof module!=='undefined'&&module.exports)module.exports.Joint=pdg.Joint;
})(bindings);
// END MECHANICAL JOINT HANDLES

// Mechanical joint public contracts. Value objects are copied at creation/update.
// @pdg-class {"name":"JointAttributes"}
// @pdg-member {"name":"JointAttributes.JointAttributes","type":"constructor","native":false,"params":[],"returns":"object JointAttributes"}
// @pdg-class {"name":"JointMotionAttributes"}
// @pdg-member {"name":"JointMotionAttributes.JointMotionAttributes","type":"constructor","native":false,"params":[],"returns":"object JointMotionAttributes"}
// @pdg-class {"name":"SlideAttributes"}
// @pdg-member {"name":"SlideAttributes.SlideAttributes","type":"constructor","native":false,"params":[],"returns":"object SlideAttributes"}
// @pdg-class {"name":"PivotMotionAttributes"}
// @pdg-member {"name":"PivotMotionAttributes.PivotMotionAttributes","type":"constructor","native":false,"params":[],"returns":"object PivotMotionAttributes"}
// @pdg-class {"name":"JointIKChain"}
// @pdg-class {"name":"JointSolvers","construction":{"kind":"factory","factory":"Joint.solvers"}}
// @pdg-member {"name":"JointMotionAttributes.setLimits","type":"function","native":false,"params":[{"name":"minimum","type":"number"},{"name":"maximum","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JointMotionAttributes.setPosition","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JointMotionAttributes.setSpring","type":"function","native":false,"params":[{"name":"restPosition","type":"number"},{"name":"stiffness","type":"number"},{"name":"damping","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JointMotionAttributes.setDamping","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JointMotionAttributes.setFriction","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JointMotionAttributes.setMotor","type":"function","native":false,"params":[{"name":"speed","type":"number"},{"name":"effort","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JointMotionAttributes.setMaxEffort","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JointMotionAttributes.setRatchet","type":"function","native":false,"params":[{"name":"step","type":"number"},{"name":"phase","type":"number","optional":true}],"returns":"this"}
// @pdg-member {"name":"JointMotionAttributes.disableSpring","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"JointMotionAttributes.disableMotor","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"JointMotionAttributes.disableRatchet","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"JointMotionAttributes.clone","type":"function","native":false,"params":[],"returns":"object JointMotionAttributes"}
// @pdg-member {"name":"SlideAttributes.setLimits","type":"function","native":false,"params":[{"name":"minimum","type":"number"},{"name":"maximum","type":"number"}],"returns":"this"}
// @pdg-member {"name":"SlideAttributes.setPosition","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"SlideAttributes.setSpring","type":"function","native":false,"params":[{"name":"restPosition","type":"number"},{"name":"stiffness","type":"number"},{"name":"damping","type":"number"}],"returns":"this"}
// @pdg-member {"name":"SlideAttributes.setDamping","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"SlideAttributes.setFriction","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"SlideAttributes.setMotor","type":"function","native":false,"params":[{"name":"speed","type":"number"},{"name":"effort","type":"number"}],"returns":"this"}
// @pdg-member {"name":"SlideAttributes.setMaxEffort","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"SlideAttributes.setRatchet","type":"function","native":false,"params":[{"name":"step","type":"number"},{"name":"phase","type":"number","optional":true}],"returns":"this"}
// @pdg-member {"name":"SlideAttributes.disableSpring","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"SlideAttributes.disableMotor","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"SlideAttributes.disableRatchet","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"SlideAttributes.clone","type":"function","native":false,"params":[],"returns":"object SlideAttributes"}
// @pdg-member {"name":"PivotMotionAttributes.setLimits","type":"function","native":false,"params":[{"name":"minimum","type":"number"},{"name":"maximum","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PivotMotionAttributes.setPosition","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PivotMotionAttributes.setSpring","type":"function","native":false,"params":[{"name":"restPosition","type":"number"},{"name":"stiffness","type":"number"},{"name":"damping","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PivotMotionAttributes.setDamping","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PivotMotionAttributes.setFriction","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PivotMotionAttributes.setMotor","type":"function","native":false,"params":[{"name":"speed","type":"number"},{"name":"effort","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PivotMotionAttributes.setMaxEffort","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PivotMotionAttributes.setRatchet","type":"function","native":false,"params":[{"name":"step","type":"number"},{"name":"phase","type":"number","optional":true}],"returns":"this"}
// @pdg-member {"name":"PivotMotionAttributes.disableSpring","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"PivotMotionAttributes.disableMotor","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"PivotMotionAttributes.disableRatchet","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"PivotMotionAttributes.clone","type":"function","native":false,"params":[],"returns":"object PivotMotionAttributes"}
// @pdg-member {"name":"JointAttributes.setBreakForce","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.setBreakTorque","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.setMaxForce","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.setMaxTorque","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.setCollideBodies","type":"function","native":false,"params":[{"name":"value","type":"boolean"}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.setAnchorA","type":"function","native":false,"params":[{"name":"offset","type":"object Point"}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.setAnchorB","type":"function","native":false,"params":[{"name":"offset","type":"object Point"}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.setSlotA","type":"function","native":false,"params":[{"name":"direction","type":"object Vector"},{"name":"length","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.setSlotB","type":"function","native":false,"params":[{"name":"direction","type":"object Vector"},{"name":"length","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.setSlotAttributesA","type":"function","native":false,"params":[{"name":"motion","type":"object SlideAttributes"}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.setSlotAttributesB","type":"function","native":false,"params":[{"name":"motion","type":"object SlideAttributes"}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.addFixed","type":"function","native":false,"params":[{"name":"id","type":"string"},{"name":"offset","type":"object Point"},{"name":"frameAngle","type":"number","optional":true}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.addSlide","type":"function","native":false,"params":[{"name":"id","type":"string"},{"name":"axis","type":"object Vector"},{"name":"motion","type":"object SlideAttributes","optional":true},{"name":"origin","type":"object Point","optional":true},{"name":"frameAngle","type":"number","optional":true}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.addPivot","type":"function","native":false,"params":[{"name":"id","type":"string"},{"name":"motion","type":"object PivotMotionAttributes","optional":true},{"name":"referenceAngle","type":"number","optional":true}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.setSegmentAttributes","type":"function","native":false,"params":[{"name":"id","type":"string"},{"name":"motion","type":"object JointMotionAttributes"}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.clone","type":"function","native":false,"params":[],"returns":"object JointAttributes"}
// @pdg-member {"name":"PhysicsBody.createJoint","type":"function","native":false,"params":[{"name":"other","type":"object PhysicsBody"},{"name":"attributes","type":"object JointAttributes"}],"returns":"object Joint"}
// @pdg-member {"name":"Joint.updateAttributes","type":"function","native":false,"params":[{"name":"attributes","type":"object JointAttributes"}],"returns":"this"}
// @pdg-member {"name":"Joint.resetAttributes","type":"function","native":false,"params":[{"name":"attributes","type":"object JointAttributes"}],"returns":"this"}
// @pdg-member {"name":"Joint.getAttributes","type":"function","native":false,"params":[],"returns":"object JointAttributes"}
// @pdg-member {"name":"Joint.isActive","type":"function","native":false,"params":[],"returns":"boolean"}
// @pdg-member {"name":"Joint.isBroken","type":"function","native":false,"params":[],"returns":"boolean"}
// @pdg-member {"name":"Joint.getState","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"schema":"JointState"}}
// @pdg-member {"name":"Joint.getDiagnostics","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"schema":"JointDiagnostics"}}
// @pdg-member {"name":"Joint.disconnect","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"Joint.solvers","type":"object JointSolvers","native":false,"readonly":true}
// @pdg-member {"name":"JointSolvers.setIterations","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this","instance":true}
// @pdg-member {"name":"JointSolvers.setCorrectionRate","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this","instance":true}
// @pdg-member {"name":"JointSolvers.list","type":"function","native":false,"params":[],"returns":"object[]","instance":true,"returns_contract":{"items":{"schema":"JointSolverInfo"}}}
// @pdg-member {"name":"JointSolvers.reset","type":"function","native":false,"params":[{"name":"coordinate","type":"string"}],"returns":"this","instance":true}
// @pdg-member {"name":"JointSolvers.replace","type":"function","native":false,"params":[{"name":"coordinate","type":"string"},{"name":"implementation","type":"string"},{"name":"parameters","type":"number[]","optional":true}],"returns":"this","instance":true}
// @pdg-member {"name":"JointSolvers.selectIK","type":"function","native":false,"params":[{"name":"implementation","type":"string"}],"returns":"this","instance":true}
// @pdg-member {"name":"JointSolvers.setResponse","type":"function","native":false,"params":[{"name":"coordinate","type":"string"},{"name":"callback","type":"function","contract":{"schema":"JointResponseCallback"}}],"returns":"this","instance":true}
// @pdg-member {"name":"JointIKChain.JointIKChain","type":"constructor","native":false,"params":[{"name":"joints","type":"object Joint[]"}],"returns":"object JointIKChain"}
// @pdg-member {"name":"JointIKChain.solve","type":"function","native":false,"params":[{"name":"target","type":"object","contract":{"schema":"JointIKTarget"}},{"name":"options","type":"object","optional":true,"contract":{"schema":"JointIKOptions"}}],"returns":"object","returns_contract":{"schema":"JointChainIKResult"}}

// @pdg-member {"name":"JointIKChain.solvers","type":"object","native":false,"readonly":true,"value_contract":{"schema":"JointIKSolverSet"}}

// @pdg-member {"name":"JointAttributes.clearSlotA","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"JointAttributes.clearSlotB","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"Joint.clearSlotA","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"Joint.clearSlotB","type":"function","native":false,"params":[],"returns":"this"}

// @pdg-member {"name":"Joint.onBreak","type":"function","native":false,"params":[{"name":"callback","type":"function","optional":true,"contract":{"schema":"JointBreakCallback"}}],"returns":"this"}
// @pdg-schema {"name":"JointFrame","value":{"kind":"record","fields":{"x":{"type":"number"},"y":{"type":"number"},"angle":{"type":"number"}}}}
// @pdg-schema {"name":"JointIKTarget","value":{"kind":"record","fields":{"x":{"type":"number"},"y":{"type":"number"},"angle":{"type":"number","optional":true}}}}
// @pdg-schema {"name":"JointIKOptions","value":{"kind":"record","fields":{"matchOrientation":{"type":"boolean","optional":true},"tolerance":{"type":"number","optional":true},"maxIterations":{"type":"number uint","optional":true}}}}
// @pdg-schema {"name":"JointState","value":{"kind":"record","fields":{"active":{"type":"boolean"},"broken":{"type":"boolean"},"revision":{"type":"number"},"coordinates":{"items":{"type":"number"}},"velocities":{"items":{"type":"number"}}}}}
// @pdg-schema {"name":"JointDiagnostics","value":{"kind":"record","fields":{"positionError":{"type":"number"},"angleError":{"type":"number"},"force":{"type":"number"},"torque":{"type":"number"},"rank":{"type":"number uint"},"saturated":{"type":"boolean"},"error":{"type":"string"}}}}
// @pdg-schema {"name":"JointIKResult","value":{"kind":"record","fields":{"frame":{"schema":"JointFrame"},"positionError":{"type":"number"},"angleError":{"type":"number"},"rank":{"type":"number uint"},"iterations":{"type":"number uint"},"converged":{"type":"boolean"},"limited":{"type":"boolean"},"coordinates":{"items":{"type":"number"}}}}}
// @pdg-schema {"name":"JointChainIKResult","value":{"kind":"record","fields":{"frames":{"items":{"schema":"JointFrame"}},"coordinates":{"items":{"items":{"type":"number"}}},"positionError":{"type":"number"},"angleError":{"type":"number"},"iterations":{"type":"number uint"},"converged":{"type":"boolean"},"limited":{"type":"boolean"}}}}
// @pdg-schema {"name":"JointCoordinateSample","value":{"kind":"record","fields":{"position":{"type":"number"},"velocity":{"type":"number"},"seconds":{"type":"number"}}}}
// @pdg-schema {"name":"JointBreakInfo","value":{"kind":"record","fields":{"joint":{"type":"object Joint"},"bodyA":{"type":"object PhysicsBody"},"bodyB":{"type":"object PhysicsBody"},"reason":{"one_of":[{"literal":"force"},{"literal":"torque"}]},"force":{"type":"number"},"torque":{"type":"number"},"threshold":{"type":"number"}}}}
// @pdg-schema {"name":"JointResponseCallback","value":{"kind":"callback","params":[{"name":"sample","schema":"JointCoordinateSample"}],"returns":{"type":"number"},"synchronous":true}}
// @pdg-schema {"name":"JointBreakCallback","value":{"kind":"callback","params":[{"name":"sample","schema":"JointBreakInfo"}],"returns":{"type":"void"},"synchronous":true}}
// @pdg-class {"name":"BoneJointAttributes"}
// @pdg-member {"name": "BoneJointAttributes.BoneJointAttributes", "type": "constructor", "native": false, "params": [{"name": "source", "type": "object JointAttributes", "optional": true}]}
// @pdg-member {"name":"BoneJointAttributes.setTwistLimits","type":"function","native":false,"params":[{"name":"minimum","type":"number"},{"name":"maximum","type":"number"}],"returns":"this"}
// @pdg-member {"name":"BoneJointAttributes.setTwistChain","type":"function","native":false,"params":[{"name":"weight","type":"number","optional":true},{"name":"stiffness","type":"number","optional":true}],"returns":"this"}
// @pdg-member {"name":"BoneJointAttributes.setTwistBreakTorque","type":"function","native":false,"params":[{"name":"torque","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.clearAngleLimits","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"BoneJointAttributes.clearTwistLimits","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"BoneJointAttributes.clearTwistChain","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"BoneJointAttributes.clone","type":"function","native":false,"params":[],"returns":"object BoneJointAttributes"}
// @pdg-member {"name":"JointMotionAttributes.clearLimits","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"SlideAttributes.clearLimits","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"PivotMotionAttributes.clearLimits","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-schema {"name":"JointSegmentDefinition","value":{"kind":"record","fields":{"id":{"type":"string"},"kind":{"type":"number int"},"frame":{"schema":"JointFrame"},"direction":{"schema":"XY"},"fixed":{"type":"boolean"},"motion":{"type":"object JointMotionAttributes"}}}}
// @pdg-schema {"name":"JointSlotDefinition","value":{"kind":"record","fields":{"direction":{"schema":"XY"},"length":{"type":"number"},"motion":{"type":"object SlideAttributes"}}}}
// @pdg-schema {"name":"JointSolverInfo","value":{"kind":"record","fields":{"role":{"type":"string"},"implementation":{"type":"string"},"required":{"type":"boolean"}}}}
// @pdg-member {"name":"JointMotionAttributes.getMinimum","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointMotionAttributes.getMaximum","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointMotionAttributes.getPosition","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointMotionAttributes.getRestPosition","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointMotionAttributes.getStiffness","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointMotionAttributes.getDamping","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointMotionAttributes.getFriction","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointMotionAttributes.getMotorSpeed","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointMotionAttributes.getMaxEffort","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointMotionAttributes.getMotorEffort","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointMotionAttributes.getRatchetStep","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointMotionAttributes.getRatchetPhase","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"SlideAttributes.getMinimum","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"SlideAttributes.getMaximum","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"SlideAttributes.getPosition","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"SlideAttributes.getRestPosition","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"SlideAttributes.getStiffness","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"SlideAttributes.getDamping","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"SlideAttributes.getFriction","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"SlideAttributes.getMotorSpeed","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"SlideAttributes.getMaxEffort","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"SlideAttributes.getMotorEffort","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"SlideAttributes.getRatchetStep","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"SlideAttributes.getRatchetPhase","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"PivotMotionAttributes.getMinimum","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"PivotMotionAttributes.getMaximum","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"PivotMotionAttributes.getPosition","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"PivotMotionAttributes.getRestPosition","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"PivotMotionAttributes.getStiffness","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"PivotMotionAttributes.getDamping","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"PivotMotionAttributes.getFriction","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"PivotMotionAttributes.getMotorSpeed","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"PivotMotionAttributes.getMaxEffort","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"PivotMotionAttributes.getMotorEffort","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"PivotMotionAttributes.getRatchetStep","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"PivotMotionAttributes.getRatchetPhase","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointAttributes.getSegments","type":"function","native":false,"params":[],"returns":"object JointSegmentDefinition[]","returns_contract":{"items":{"schema":"JointSegmentDefinition"}}}
// @pdg-member {"name":"JointAttributes.getAnchorA","type":"function","native":false,"params":[],"returns":"object Point","returns_contract":{"one_of":[{"type":"object Point"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointAttributes.getAnchorB","type":"function","native":false,"params":[],"returns":"object Point","returns_contract":{"one_of":[{"type":"object Point"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointAttributes.getSlotA","type":"function","native":false,"params":[],"returns":"object JointSlotDefinition","returns_contract":{"one_of":[{"schema":"JointSlotDefinition"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointAttributes.getSlotB","type":"function","native":false,"params":[],"returns":"object JointSlotDefinition","returns_contract":{"one_of":[{"schema":"JointSlotDefinition"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointAttributes.getBreakForce","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointAttributes.getBreakTorque","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointAttributes.getMaxForce","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointAttributes.getMaxTorque","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointAttributes.getCollideBodies","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"boolean"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointAttributes.getMinimumAngle","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointAttributes.getMaximumAngle","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"BoneJointAttributes.getMinimumTwist","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"BoneJointAttributes.getMaximumTwist","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"BoneJointAttributes.getTwistWeight","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"BoneJointAttributes.getTwistStiffness","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"BoneJointAttributes.getTwistBreakTorque","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JointAttributes.getAngleLimitsEnabled","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"boolean"},{"type":"undefined"}]}}
// @pdg-member {"name":"BoneJointAttributes.getTwistLimitsEnabled","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"boolean"},{"type":"undefined"}]}}
// @pdg-member {"name":"BoneJointAttributes.getTwistChainEnabled","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"boolean"},{"type":"undefined"}]}}
// @pdg-schema {"name":"JointIKSolverSet","value":{"kind":"record","fields":{"select":{"schema":"JointIKSelect"},"list":{"schema":"JointIKList"},"reset":{"schema":"JointIKReset"}}}}
// @pdg-schema {"name":"JointIKSelect","value":{"kind":"callback","params":[{"name":"implementation","type":"string"}],"returns":{"schema":"JointIKSolverSet"}}}
// @pdg-schema {"name":"JointIKList","value":{"kind":"callback","params":[],"returns":{"items":{"schema":"JointSolverInfo"}}}}
// @pdg-schema {"name":"JointIKReset","value":{"kind":"callback","params":[],"returns":{"schema":"JointIKSolverSet"}}}

// @pdg-member {"name":"pdg.fixedJoint","type":"function","native":false,"params":[{"name":"offset","type":"object Point","optional":true},{"name":"angle","type":"number","optional":true}],"returns":"object JointAttributes"}
// @pdg-member {"name":"pdg.slideJoint","type":"function","native":false,"params":[{"name":"axis","type":"object Vector"},{"name":"motion","type":"object SlideAttributes","optional":true},{"name":"origin","type":"object Point","optional":true},{"name":"angle","type":"number","optional":true}],"returns":"object JointAttributes"}
// @pdg-member {"name":"pdg.hingeJoint","type":"function","native":false,"params":[{"name":"anchorA","type":"object Point","optional":true},{"name":"anchorB","type":"object Point","optional":true},{"name":"motion","type":"object PivotMotionAttributes","optional":true},{"name":"referenceAngle","type":"number","optional":true}],"returns":"object JointAttributes"}
// @pdg-member {"name":"pdg.armJoint","type":"function","native":false,"params":[{"name":"arm","type":"object Point"},{"name":"motion","type":"object PivotMotionAttributes","optional":true},{"name":"anchorA","type":"object Point","optional":true},{"name":"mountingAngle","type":"number","optional":true}],"returns":"object JointAttributes"}
// @pdg-member {"name":"pdg.grooveJoint","type":"function","native":false,"params":[{"name":"start","type":"object Point"},{"name":"direction","type":"object Vector"},{"name":"length","type":"number"},{"name":"anchorB","type":"object Point","optional":true},{"name":"travel","type":"object SlideAttributes","optional":true},{"name":"motion","type":"object PivotMotionAttributes","optional":true}],"returns":"object JointAttributes"}
// @pdg-member {"name":"pdg.swivelJoint","type":"function","native":false,"params":[{"name":"length","type":"number"},{"name":"anchorA","type":"object Point","optional":true},{"name":"anchorB","type":"object Point","optional":true},{"name":"motionA","type":"object PivotMotionAttributes","optional":true},{"name":"motionB","type":"object PivotMotionAttributes","optional":true}],"returns":"object JointAttributes"}
// @pdg-member {"name":"pdg.slideSwivelJoint","type":"function","native":false,"params":[{"name":"extension","type":"object SlideAttributes"},{"name":"anchorA","type":"object Point","optional":true},{"name":"anchorB","type":"object Point","optional":true},{"name":"motionA","type":"object PivotMotionAttributes","optional":true},{"name":"motionB","type":"object PivotMotionAttributes","optional":true}],"returns":"object JointAttributes"}
// @pdg-member {"name":"pdg.grooveSwivelJoint","type":"function","native":false,"params":[{"name":"connectorLength","type":"number"},{"name":"start","type":"object Point"},{"name":"direction","type":"object Vector"},{"name":"trackLength","type":"number"},{"name":"anchorB","type":"object Point","optional":true},{"name":"travel","type":"object SlideAttributes","optional":true},{"name":"motionA","type":"object PivotMotionAttributes","optional":true},{"name":"motionB","type":"object PivotMotionAttributes","optional":true}],"returns":"object JointAttributes"}
// @pdg-member {"name":"JointAttributes.setAngleLimits","type":"function","native":false,"params":[{"name":"minimum","type":"number"},{"name":"maximum","type":"number"}],"returns":"this"}

if (typeof bindings !== 'undefined' && bindings.Bone) {
    bindings.Bone.prototype.getChildren = function() {
        const sprite=this.getSprite(),id=this.getId();
        return sprite.getAnimationPose().bones.filter(b=>b.parent===id).map(b=>sprite.getBone(b.name));
    };
}
// @pdg-member {"name":"Bone.getChildren","type":"function","native":false,"params":[],"returns":"array","returns_contract":{"items":{"type":"object Bone"}}}
// @pdg-member {"name":"Bone.getJoint","returns_contract":{"type":"object Joint","nullable":true}}
// @pdg-member {"name":"Part.getJoint","returns_contract":{"type":"object Joint","nullable":true}}

// General rotation couplings. Native handles retain endpoints until disposal.
(function(pdg) {
    if(!pdg.Gear || typeof pdg._createGear!=='function')return;
    const modes={auto:0,animated:1,physical:2},names=['auto','animated','physical'];
    function attributes(value) {
        if(!value || typeof value!=='object' || Array.isArray(value))throw new TypeError('Expected gear attributes');
        for(const key of Object.keys(value))if(!['ratio','phase','maxTorque','mode'].includes(key))throw new TypeError('Unknown gear setting: '+key);
        if(value.ratio!==undefined && (typeof value.ratio!=='number'||!Number.isFinite(value.ratio)||value.ratio===0))throw new RangeError('Gear ratio must be finite and nonzero');
        if(value.phase!==undefined && (typeof value.phase!=='number'||!Number.isFinite(value.phase)))throw new RangeError('Gear phase must be finite radians');
        if(value.maxTorque!==undefined && (typeof value.maxTorque!=='number'||Number.isNaN(value.maxTorque)||value.maxTorque<0))throw new RangeError('Gear torque must be nonnegative');
        if(value.mode!==undefined && !Object.prototype.hasOwnProperty.call(modes,value.mode))throw new TypeError('Unknown gear mode');
        return value;
    }
    pdg.gear=function(source,target,options={}) {
        const a=attributes(options);
        const result=invokePrivateBinding(pdg, "_createGear", source,target,a.ratio===undefined?1:a.ratio,a.phase===undefined?0:a.phase,a.maxTorque===undefined?Infinity:a.maxTorque,a.mode===undefined?0:modes[a.mode],a.phase===undefined);
        return typeof pdg._emscriptenRememberObject==='function'?pdg._emscriptenRememberObject(result):result;
    };
    pdg.Gear.prototype.getAttributes=function(){const v=invokePrivateBinding(this, "_control", 0,[]);return {ratio:v[0],phase:v[1],maxTorque:v[2],mode:names[v[3]]};};
    function packet(value){const a=attributes(value),v=[];for(const key of ['ratio','phase','maxTorque','mode']){const supplied=a[key]!==undefined;v.push(Number(supplied),supplied?(key==='mode'?modes[a[key]]:a[key]):0);}return v;}
    pdg.Gear.prototype.updateAttributes=function(a){invokePrivateBinding(this, "_control", 1,packet(a));return this;};
    pdg.Gear.prototype.resetAttributes=function(a){invokePrivateBinding(this, "_control", 2,packet(a));return this;};
    if(typeof module!=='undefined'&&module.exports){module.exports.gear=pdg.gear;module.exports.Gear=pdg.Gear;}
})(typeof bindings==='undefined'?module.exports:bindings);
// @pdg-schema {"name":"GearAttributes","value":{"kind":"record","fields":{"ratio":{"type":"number","optional":true},"phase":{"type":"number","optional":true},"maxTorque":{"type":"number","optional":true},"mode":{"one_of":[{"literal":"auto"},{"literal":"animated"},{"literal":"physical"}],"optional":true}}}}
// @pdg-member {"name":"pdg.gear","type":"function","native":false,"params":[{"name":"source","type":"object Animated"},{"name":"target","type":"object Animated"},{"name":"options","type":"object","optional":true,"contract":{"schema":"GearAttributes"}}],"returns":"object Gear"}
// @pdg-member {"name":"Gear.getAttributes","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"schema":"GearAttributes"}}
// @pdg-member {"name":"Gear.updateAttributes","type":"function","native":false,"params":[{"name":"attributes","type":"object","contract":{"schema":"GearAttributes"}}],"returns":"this"}
// @pdg-member {"name":"Gear.resetAttributes","type":"function","native":false,"params":[{"name":"attributes","type":"object","contract":{"schema":"GearAttributes"}}],"returns":"this"}

(function(pdg){
    const point=p=>{if(!p||!Number.isFinite(p.x)||!Number.isFinite(p.y))throw new TypeError('Expected a finite anchor');return [p.x,p.y];};
    const value=v=>{if(typeof v!=='number'||!Number.isFinite(v))throw new TypeError('Expected a finite constraint value');return v;};
    const nonnegative=v=>{value(v);if(v<0)throw new RangeError('Constraint response must be nonnegative');return v;};
    function make(type,a=[0,0],b=[0,0],groove=[0,0],x=0,y=0,z=0){return invokePrivateBinding(new pdg.JointAttributes().addSlide('x',{x:1,y:0}).addPivot('angle').addSlide('y',{x:0,y:1}), "_nativeConstraint", type,[...a,...b,...groove,value(x),value(y),value(z)]);}
    const factoryToken={};
    // Access objects retain their logical owner and resolve native storage per call.
    // Copy argument values before borrowing a pointer: property getters may edit owners.
    const constraintOwners=new WeakMap(),constraintIndices=new WeakMap(),spaceOwners=new WeakMap(),constraintAccess=new WeakMap(),spaceAccess=new WeakMap();
    function backendArguments(values){return Array.from(values,value=>{
        if(value!==null && typeof value==='object'){
            const x=value.x,y=value.y;if(typeof x!=='number'||!Number.isFinite(x)||typeof y!=='number'||!Number.isFinite(y))throw new TypeError('Expected finite coordinates');
            return new pdg.Offset(x,y);
        }
        if(value!==undefined && (typeof value!=='number'||Number.isNaN(value)))throw new TypeError('Expected a backend number');return value;
    });}
    function constraintPointer(access){const owner=constraintOwners.get(access);if(!owner)throw new TypeError('Expected ChipmunkConstraint access');
        const raw=invokePrivateBinding(owner,'_getChipmunkConstraint',constraintIndices.get(access));if(!raw)throw new Error('Joint has no live Chipmunk constraint');return raw;
    }
    function spacePointer(access){const owner=spaceOwners.get(access);if(!owner)throw new TypeError('Expected ChipmunkSpace access');
        const raw=invokePrivateBinding(owner,'_getChipmunkSpace');if(!raw)throw new Error('Layer has no live Chipmunk space');return raw;
    }
    class ChipmunkConstraint {
        constructor(token,joint,index){if(token!==factoryToken)throw new TypeError('Use pdg.chipmunk.getConstraints(joint)');constraintOwners.set(this,joint);constraintIndices.set(this,index);}
        getBodyA(){constraintPointer(this);return constraintOwners.get(this).getBodyA();}
        getBodyB(){constraintPointer(this);return constraintOwners.get(this).getBodyB();}
    }
    class ChipmunkSpace {
        constructor(token,layer){if(token!==factoryToken)throw new TypeError('Use pdg.chipmunk.getSpace(layer)');spaceOwners.set(this,layer);}
    }
    function forwardBackend(type,names,source,pointer){for(const name of names)Object.defineProperty(type.prototype,name,{value:function(...values){
        const args=backendArguments(values),method=source.prototype[name];if(typeof method!=='function')throw new Error('Backend operation is unavailable: '+name);
        const raw=pointer(this),result=Reflect.apply(method,raw,args);return result===raw?this:result;
    }});}
    if(pdg.CpConstraint)forwardBackend(ChipmunkConstraint,["activateBodies","getAnchor","getErrorBias","getGearInitialAngle","getGearRatio","getGrooveEnd","getGrooveStart","getImpulse","getMaxAngle","getMaxBias","getMaxForce","getMinAngle","getMotorSpinRate","getOtherAnchor","getPinDist","getRatchetAngle","getRatchetInterval","getRatchetPhase","getRotarySpringRestAngle","getSlideMaxDist","getSlideMinDist","getSpringDamping","getSpringRestLength","getSpringStiffness","getType","setAnchor","setErrorBias","setGearInitialAngle","setGearRatio","setGrooveEnd","setGrooveStart","setMaxAngle","setMaxBias","setMaxForce","setMinAngle","setMotorSpinRate","setOtherAnchor","setPinDist","setRatchetAngle","setRatchetInterval","setRatchetPhase","setRotarySpringRestAngle","setSlideMaxDist","setSlideMinDist","setSpringDamping","setSpringRestLength","setSpringStiffness"],pdg.CpConstraint,constraintPointer);
    if(pdg.CpSpace)forwardBackend(ChipmunkSpace,["getCollisionBias","getCollisionPersistence","getCollisionSlop","getIdleSpeedThreshold","getSleepTimeThreshold","reindexStatic","setCollisionBias","setCollisionPersistence","setCollisionSlop","setIdleSpeedThreshold","setSleepTimeThreshold","step","useSpatialHash"],pdg.CpSpace,spacePointer);
    pdg.ChipmunkConstraint=ChipmunkConstraint;pdg.ChipmunkSpace=ChipmunkSpace;
    if(typeof module!=='undefined'&&module.exports){module.exports.ChipmunkConstraint=ChipmunkConstraint;module.exports.ChipmunkSpace=ChipmunkSpace;}
    class ChipmunkFactories {
        constructor(token){if(token!==factoryToken)throw new TypeError('Use pdg.chipmunk');}
        getConstraints(joint){
            if(!(joint instanceof pdg.Joint))throw new TypeError('Expected Joint');
            let access=constraintAccess.get(joint);if(!access){access=[];constraintAccess.set(joint,access);}
            const result=[];for(let index=0;invokePrivateBinding(joint,'_getChipmunkConstraint',index);++index){
                if(!access[index])access[index]=new ChipmunkConstraint(factoryToken,joint,index);result.push(access[index]);
            }return result;
        }
        getSpace(layer){
            if(!(layer instanceof pdg.SpriteLayer))throw new TypeError('Expected SpriteLayer or TileLayer');
            if(!invokePrivateBinding(layer,'_getChipmunkSpace'))return null;
            let access=spaceAccess.get(layer);if(!access){access=new ChipmunkSpace(factoryToken,layer);spaceAccess.set(layer,access);}return access;
        }
        pinJoint(a,b){return make(1,point(a),point(b),[0,0],-1);}
        slideJoint(a,b,min,max){nonnegative(min);nonnegative(max);if(max<min)throw new RangeError('Unordered slide limits');return make(2,point(a),point(b),[0,0],min,max);}
        pivotJoint(a,b){return make(3,point(a),point(b));}
        grooveJoint(start,end,b){const a=point(start),e=point(end);if(a[0]===e[0]&&a[1]===e[1])throw new RangeError('Degenerate groove');return make(4,a,point(b),e);}
        springJoint(a,b,rest,k,d){return make(5,point(a),point(b),[0,0],nonnegative(rest),nonnegative(k),nonnegative(d));}
        rotarySpring(rest,k,d){return make(6,undefined,undefined,undefined,value(rest),nonnegative(k),nonnegative(d));}
        rotaryLimit(min,max){value(min);value(max);if(max<min)throw new RangeError('Unordered angle limits');return make(7,undefined,undefined,undefined,min,max);}
        ratchet(step,phase=0){value(step);if(!step)throw new RangeError('Zero ratchet interval');return make(8,undefined,undefined,undefined,step,value(phase));}
        gear(ratio,phase=0){value(ratio);if(!ratio)throw new RangeError('Zero gear ratio');return make(9,undefined,undefined,undefined,ratio,value(phase));}
        motor(speed,torque){return make(10,undefined,undefined,undefined,value(speed)).setMaxTorque(torque);}
    }
    pdg.ChipmunkFactories=ChipmunkFactories;
    if(typeof module!=='undefined'&&module.exports)module.exports.ChipmunkFactories=ChipmunkFactories;
    if(!pdg._chipmunkIncluded)return;
    pdg.chipmunk=Object.freeze(new ChipmunkFactories(factoryToken));
    if(typeof module!=='undefined' && module.exports)module.exports.chipmunk=pdg.chipmunk;
})(typeof bindings!=='undefined'?bindings:pdg);
// @pdg-class {"name":"ChipmunkConstraint","native":false,"constructible":false,"construction":{"kind":"factory","factory":"pdg.chipmunk.getConstraints"}}
// @pdg-member {"name":"ChipmunkConstraint.activateBodies","type":"function","native":false,"params":[],"returns":"undefined"}
// @pdg-member {"name":"ChipmunkConstraint.getAnchor","type":"function","native":false,"params":[],"returns":"object Offset","returns_contract":{"one_of":[{"type":"object Offset"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getErrorBias","type":"function","native":false,"params":[],"returns":"number"}
// @pdg-member {"name":"ChipmunkConstraint.getGearInitialAngle","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getGearRatio","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getGrooveEnd","type":"function","native":false,"params":[],"returns":"object Offset","returns_contract":{"one_of":[{"type":"object Offset"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getGrooveStart","type":"function","native":false,"params":[],"returns":"object Offset","returns_contract":{"one_of":[{"type":"object Offset"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getImpulse","type":"function","native":false,"params":[],"returns":"number"}
// @pdg-member {"name":"ChipmunkConstraint.getMaxAngle","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getMaxBias","type":"function","native":false,"params":[],"returns":"number"}
// @pdg-member {"name":"ChipmunkConstraint.getMaxForce","type":"function","native":false,"params":[],"returns":"number"}
// @pdg-member {"name":"ChipmunkConstraint.getMinAngle","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getMotorSpinRate","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getOtherAnchor","type":"function","native":false,"params":[],"returns":"object Offset","returns_contract":{"one_of":[{"type":"object Offset"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getPinDist","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getRatchetAngle","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getRatchetInterval","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getRatchetPhase","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getRotarySpringRestAngle","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getSlideMaxDist","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getSlideMinDist","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getSpringDamping","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getSpringRestLength","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getSpringStiffness","type":"function","native":false,"params":[],"returns":"number","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"ChipmunkConstraint.getType","type":"function","native":false,"params":[],"returns":"string"}
// @pdg-member {"name":"ChipmunkConstraint.setAnchor","type":"function","native":false,"params":[{"name":"inAnchor","type":"object Offset"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setErrorBias","type":"function","native":false,"params":[{"name":"inErrorBias","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setGearInitialAngle","type":"function","native":false,"params":[{"name":"inGearInitialAngle","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setGearRatio","type":"function","native":false,"params":[{"name":"inGearRatio","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setGrooveEnd","type":"function","native":false,"params":[{"name":"inGrooveEnd","type":"object Offset"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setGrooveStart","type":"function","native":false,"params":[{"name":"inGrooveStart","type":"object Offset"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setMaxAngle","type":"function","native":false,"params":[{"name":"inMaxAngle","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setMaxBias","type":"function","native":false,"params":[{"name":"inMaxBias","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setMaxForce","type":"function","native":false,"params":[{"name":"inMaxForce","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setMinAngle","type":"function","native":false,"params":[{"name":"inMinAngle","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setMotorSpinRate","type":"function","native":false,"params":[{"name":"inMotorSpinRate","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setOtherAnchor","type":"function","native":false,"params":[{"name":"inOtherAnchor","type":"object Offset"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setPinDist","type":"function","native":false,"params":[{"name":"inPinDist","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setRatchetAngle","type":"function","native":false,"params":[{"name":"inRatchetAngle","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setRatchetInterval","type":"function","native":false,"params":[{"name":"inRatchetInterval","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setRatchetPhase","type":"function","native":false,"params":[{"name":"inRatchetPhase","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setRotarySpringRestAngle","type":"function","native":false,"params":[{"name":"inRotarySpringRestAngle","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setSlideMaxDist","type":"function","native":false,"params":[{"name":"inSlideMaxDist","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setSlideMinDist","type":"function","native":false,"params":[{"name":"inSlideMinDist","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setSpringDamping","type":"function","native":false,"params":[{"name":"inSpringDamping","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setSpringRestLength","type":"function","native":false,"params":[{"name":"inSpringRestLength","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkConstraint.setSpringStiffness","type":"function","native":false,"params":[{"name":"inSpringStiffness","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-class {"name":"ChipmunkSpace","native":false,"constructible":false,"construction":{"kind":"factory","factory":"pdg.chipmunk.getSpace"}}
// @pdg-member {"name":"ChipmunkSpace.getCollisionBias","type":"function","native":false,"params":[],"returns":"number"}
// @pdg-member {"name":"ChipmunkSpace.getCollisionPersistence","type":"function","native":false,"params":[],"returns":"number"}
// @pdg-member {"name":"ChipmunkSpace.getCollisionSlop","type":"function","native":false,"params":[],"returns":"number"}
// @pdg-member {"name":"ChipmunkSpace.getIdleSpeedThreshold","type":"function","native":false,"params":[],"returns":"number"}
// @pdg-member {"name":"ChipmunkSpace.getSleepTimeThreshold","type":"function","native":false,"params":[],"returns":"number"}
// @pdg-member {"name":"ChipmunkSpace.reindexStatic","type":"function","native":false,"params":[],"returns":"undefined"}
// @pdg-member {"name":"ChipmunkSpace.setCollisionBias","type":"function","native":false,"params":[{"name":"inCollisionBias","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkSpace.setCollisionPersistence","type":"function","native":false,"params":[{"name":"inCollisionPersistence","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkSpace.setCollisionSlop","type":"function","native":false,"params":[{"name":"inCollisionSlop","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkSpace.setIdleSpeedThreshold","type":"function","native":false,"params":[{"name":"inIdleSpeedThreshold","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkSpace.setSleepTimeThreshold","type":"function","native":false,"params":[{"name":"inSleepTimeThreshold","type":"number"}],"returns":"this","returns_contract":{"type":"this"}}
// @pdg-member {"name":"ChipmunkSpace.step","type":"function","native":false,"params":[{"name":"dt","type":"number"}],"returns":"undefined"}
// @pdg-member {"name":"ChipmunkSpace.useSpatialHash","type":"function","native":false,"params":[{"name":"dim","type":"number"},{"name":"count","type":"number int"}],"returns":"undefined"}
// @pdg-member {"name":"ChipmunkConstraint.getBodyA","type":"function","native":false,"params":[],"returns":"object PhysicsBody"}
// @pdg-member {"name":"ChipmunkConstraint.getBodyB","type":"function","native":false,"params":[],"returns":"object PhysicsBody"}
// @pdg-member {"name":"ChipmunkFactories.getConstraints","type":"function","native":false,"params":[{"name":"joint","type":"object Joint"}],"returns":"array","returns_contract":{"items":{"type":"object ChipmunkConstraint"}}}
// @pdg-member {"name":"ChipmunkFactories.getSpace","type":"function","native":false,"params":[{"name":"layer","type":"object SpriteLayer"}],"returns":"object ChipmunkSpace","returns_contract":{"type":"object ChipmunkSpace","nullable":true}}
// @pdg-class {"name": "ChipmunkFactories", "native": false, "constructible": false, "construction": {"kind": "singleton", "access": "pdg.chipmunk"}}
// @pdg-member {"name": "pdg.chipmunk", "type": "object ChipmunkFactories", "native": false, "readonly": true, "value_contract": {"one_of": [{"type": "object ChipmunkFactories"}, {"type": "undefined"}]}}
// @pdg-member {"name": "ChipmunkFactories.pinJoint", "type": "function", "native": false, "params": [{"name": "anchorA", "type": "object Point"}, {"name": "anchorB", "type": "object Point"}], "returns": "object JointAttributes"}
// @pdg-member {"name": "ChipmunkFactories.slideJoint", "type": "function", "native": false, "params": [{"name": "anchorA", "type": "object Point"}, {"name": "anchorB", "type": "object Point"}, {"name": "minimum", "type": "number"}, {"name": "maximum", "type": "number"}], "returns": "object JointAttributes"}
// @pdg-member {"name": "ChipmunkFactories.pivotJoint", "type": "function", "native": false, "params": [{"name": "anchorA", "type": "object Point"}, {"name": "anchorB", "type": "object Point"}], "returns": "object JointAttributes"}
// @pdg-member {"name": "ChipmunkFactories.grooveJoint", "type": "function", "native": false, "params": [{"name": "start", "type": "object Point"}, {"name": "end", "type": "object Point"}, {"name": "anchorB", "type": "object Point"}], "returns": "object JointAttributes"}
// @pdg-member {"name": "ChipmunkFactories.springJoint", "type": "function", "native": false, "params": [{"name": "anchorA", "type": "object Point"}, {"name": "anchorB", "type": "object Point"}, {"name": "restLength", "type": "number"}, {"name": "stiffness", "type": "number"}, {"name": "damping", "type": "number"}], "returns": "object JointAttributes"}
// @pdg-member {"name": "ChipmunkFactories.rotarySpring", "type": "function", "native": false, "params": [{"name": "restAngle", "type": "number"}, {"name": "stiffness", "type": "number"}, {"name": "damping", "type": "number"}], "returns": "object JointAttributes"}
// @pdg-member {"name": "ChipmunkFactories.rotaryLimit", "type": "function", "native": false, "params": [{"name": "minimum", "type": "number"}, {"name": "maximum", "type": "number"}], "returns": "object JointAttributes"}
// @pdg-member {"name": "ChipmunkFactories.ratchet", "type": "function", "native": false, "params": [{"name": "interval", "type": "number"}, {"name": "phase", "type": "number", "optional": true}], "returns": "object JointAttributes"}
// @pdg-member {"name": "ChipmunkFactories.gear", "type": "function", "native": false, "params": [{"name": "ratio", "type": "number"}, {"name": "phase", "type": "number", "optional": true}], "returns": "object JointAttributes"}
// @pdg-member {"name": "ChipmunkFactories.motor", "type": "function", "native": false, "params": [{"name": "speed", "type": "number"}, {"name": "maxTorque", "type": "number"}], "returns": "object JointAttributes"}
// @pdg-member {"name":"pdg._chipmunkIncluded","type":"number","readonly":true,"native_binding":{"symbol":"pdg::chipmunkIncluded","browser":{"generate":true}},"internal":true}
(function(pdg){
    if(!pdg.Sprite||!pdg.IKController||!pdg._solverFABRIK)return;
    const owners=new WeakMap();
    const finite=v=>{if(typeof v!=='number'||!Number.isFinite(v))throw new TypeError('Expected a finite IK number');return v;};
    function frame(t){return [finite(t.x),finite(t.y),finite(t.rotation),finite(t.scaleX===undefined?1:t.scaleX),finite(t.scaleY===undefined?1:t.scaleY)];}
    function encode(input){if(!input||!Array.isArray(input.transforms)||!input.target||!Array.isArray(input.minimum)||!Array.isArray(input.maximum))throw new TypeError('Expected IK solver input');const n=input.transforms.length;if(n<2||n>256||input.minimum.length!==n-1||input.maximum.length!==n-1)throw new RangeError('Invalid IK chain size');const o=input.options||{};return [2,n,finite(input.target.x),finite(input.target.y),finite(o.tolerance===undefined?.01:o.tolerance),finite(o.maxIterations===undefined?64:o.maxIterations),finite(o.bendDirection===undefined?0:o.bendDirection),...frame(input.parent),...input.transforms.flatMap(frame),...input.minimum.map(finite),...input.maximum.map(finite)];}
    function decode(v){let i=2;const n=v[1],target={x:v[i++],y:v[i++]},options={tolerance:v[i++],maxIterations:v[i++],bendDirection:v[0]>=2?v[i++]:0};const f=()=>({x:v[i++],y:v[i++],rotation:v[i++],scaleX:v[i++],scaleY:v[i++]});const parent=f(),transforms=[];for(let k=0;k<n;++k)transforms.push(f());const minimum=v.slice(i,i+n-1);i+=n-1;const maximum=v.slice(i,i+n-1);return {transforms,parent,target,minimum,maximum,locked:minimum.map((x,k)=>x===maximum[k]),options};}
    function result(v){return {rotations:v.slice(1),iterations:v[0]};}
    function output(r){if(!r||!Array.isArray(r.rotations))throw new TypeError('IK solver must return rotations');return [finite(r.iterations===undefined?0:r.iterations),...r.rotations.map(finite)];}
    const space=s=>{if(s===undefined||s==='world')return 2;if(s==='sprite'||s==='rig')return 1;if(s==='local')return 0;if(!Number.isInteger(s)||s<0||s>2)throw new RangeError('Invalid IK target space');return s;};
    const builtinSolver=function(input){return result(invokePrivateBinding(pdg, "_solverFABRIK", encode(input)));};
    pdg.solverFABRIK=builtinSolver;
    const ccdSolver=function(input){return result(invokePrivateBinding(pdg,"_solverCCDIK",encode(input)));};
    pdg.solverCCDIK=ccdSolver;
    pdg.Sprite.prototype.createIK=function(chain,solver=pdg.solverFABRIK,options={}){
        if(!Array.isArray(chain)||chain.length<2||chain.length>256)throw new TypeError('Expected a root-to-tip IK chain');if(typeof solver!=='function')throw new TypeError('Expected an IK solver function');if(!options||typeof options!=='object')throw new TypeError('Expected IK options');for(const key of Object.keys(options))if(key!=='tolerance'&&key!=='maxIterations'&&key!=='bendDirection')throw new TypeError('Unknown IK option: '+key);
        const parts=chain.map(item=>{if(pdg.Bone&&item instanceof pdg.Bone)return this.findPart(this.getAnimationBoneNames()[rigBoneId(this,item)]);return typeof item==='string'?this.findPart(item):item;});if(parts.some(part=>!part||!(part instanceof pdg.Part)||part.getSprite()!==this))throw new TypeError('IK chain Parts must belong to this Sprite');
        const tolerance=options.tolerance===undefined?.01:finite(options.tolerance),iterations=options.maxIterations===undefined?64:finite(options.maxIterations);if(tolerance<=0||!Number.isInteger(iterations)||iterations<1||iterations>256)throw new RangeError('Invalid IK solver options');
        const bend=options.bendDirection===undefined?0:finite(options.bendDirection);if(!Number.isInteger(bend)||bend<-1||bend>1)throw new RangeError('Invalid IK bend direction');
        const callback=packet=>{
            if(!inbrowser)return output(solver(decode(packet)));
            // Translate script failures into native exceptions that the IK
            // controller can record without publishing a partial pose.
            try{return {value:output(solver(decode(packet)))};}
            catch(error){return {error:String(error && error.message || error)};}
        };
        const controller=invokePrivateBinding(this, "_createIK", [tolerance,iterations,bend,...parts.map(part=>part.getId())],callback,solver===builtinSolver?1:solver===ccdSolver?2:0);owners.set(controller,this);return controller;
    };
    pdg.Sprite.prototype.getIKControllers=function(){const out=[];for(let i=0;i<invokePrivateBinding(this, "_getIKControllerCount");++i){const controller=invokePrivateBinding(this, "_getIKController", i);owners.set(controller,this);out.push(controller);}return out;};
    const proto=pdg.IKController.prototype;
    proto.setTarget=function(target,targetSpace){if(!target)throw new TypeError('Expected IK target');invokePrivateBinding(this, "_control", 1,[finite(target.x),finite(target.y),space(targetSpace)]);return this;};
    proto.clearTarget=function(recoverySeconds=.5){invokePrivateBinding(this, "_control", 2,[finite(recoverySeconds)]);return this;};
    proto.setInfluence=function(influence){invokePrivateBinding(this, "_control", 3,[finite(influence)]);return this;};
    proto.getInfluence=function(){return invokePrivateBinding(this, "_control", 5,[])[1];};
    proto.setEnabled=function(value){if(typeof value!=='boolean')throw new TypeError('Expected enabled boolean');invokePrivateBinding(this, "_control", 4,[Number(value)]);return this;};
    proto.isEnabled=function(){return !!invokePrivateBinding(this, "_control", 5,[])[0];};
    proto.solve=function(){invokePrivateBinding(this, "_control", 7,[]);return this.getResult();};
    proto.getResult=function(){const v=invokePrivateBinding(this, "_control", 0,[]);return {positionError:v[0],iterations:v[1],reached:!!v[2],limited:!!v[3],blocked:!!v[4],actualError:v[5]};};
    proto.getChain=function(){const owner=owners.get(this);if(!owner)return [];return invokePrivateBinding(this, "_control", 6,[]).map(id=>owner.getPart(id));};
    const dispose=proto.dispose;proto.dispose=function(){dispose.call(this);owners.delete(this);};
    if(typeof module!=='undefined'&&module.exports){module.exports.solverFABRIK=pdg.solverFABRIK;module.exports.solverCCDIK=pdg.solverCCDIK;module.exports.IKController=pdg.IKController;}
})(typeof bindings!=='undefined'?bindings:pdg);
// @pdg-schema {"name":"IKOptions","value":{"kind":"record","fields":{"tolerance":{"type":"number","optional":true},"maxIterations":{"type":"number int","optional":true},"bendDirection":{"type":"number int","optional":true}}}}
// @pdg-schema {"name":"IKSolverInput","value":{"kind":"record","fields":{"transforms":{"items":{"schema":"AnimationTransform"}},"parent":{"schema":"AnimationTransform"},"target":{"schema":"XY"},"minimum":{"items":{"type":"number"}},"maximum":{"items":{"type":"number"}},"locked":{"items":{"type":"boolean"}},"options":{"schema":"IKOptions"}}}}
// @pdg-schema {"name":"IKSolverOutput","value":{"kind":"record","fields":{"rotations":{"items":{"type":"number"}},"iterations":{"type":"number int","optional":true}}}}
// @pdg-schema {"name":"IKSolverCallback","value":{"kind":"callback","params":[{"name":"input","schema":"IKSolverInput"}],"returns":{"schema":"IKSolverOutput"},"synchronous":true}}
// @pdg-schema {"name":"IKResult","value":{"kind":"record","fields":{"actualError":{"type":"number"},"positionError":{"type":"number"},"iterations":{"type":"number int"},"reached":{"type":"boolean"},"limited":{"type":"boolean"},"blocked":{"type":"boolean"}}}}
// @pdg-member {"name":"pdg.solverFABRIK","type":"function","native":false,"params":[{"name":"input","type":"object","contract":{"schema":"IKSolverInput"}}],"returns":"object","returns_contract":{"schema":"IKSolverOutput"}}
// @pdg-member {"name":"pdg.solverCCDIK","type":"function","native":false,"params":[{"name":"input","type":"object","contract":{"schema":"IKSolverInput"}}],"returns":"object","returns_contract":{"schema":"IKSolverOutput"}}
// @pdg-member {"name":"Sprite.createIK","type":"function","native":false,"params":[{"name":"chain","type":"object","contract":{"items":{"one_of":[{"type":"object Part"},{"type":"object Bone"},{"type":"string"}]}}},{"name":"solver","type":"function","optional":true,"contract":{"schema":"IKSolverCallback"}},{"name":"options","type":"object","optional":true,"contract":{"schema":"IKOptions"}}],"returns":"object IKController"}
// @pdg-member {"name": "IKController.setTarget", "type": "function", "native": false, "params": [{"name": "target", "type": "object Point"}, {"name": "space", "type": "number int", "optional": true, "contract": {"schema": "IKTargetSpace"}}], "returns": "this"}
// @pdg-member {"name":"IKController.clearTarget","type":"function","native":false,"params":[{"name":"recoverySeconds","type":"number","optional":true,"default_value":"0.5"}],"returns":"this"}
// @pdg-member {"name":"IKController.setInfluence","type":"function","native":false,"params":[{"name":"influence","type":"number"}],"returns":"this"}
// @pdg-member {"name":"IKController.getInfluence","type":"function","native":false,"params":[],"returns":"number"}
// @pdg-member {"name":"IKController.setEnabled","type":"function","native":false,"params":[{"name":"enabled","type":"boolean"}],"returns":"this"}
// @pdg-member {"name":"IKController.isEnabled","type":"function","native":false,"params":[],"returns":"boolean"}
// @pdg-member {"name":"IKController.getResult","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"schema":"IKResult"}}
// @pdg-member {"name": "IKController.getChain", "type": "function", "native": false, "params": [], "returns": "object", "returns_contract": {"items": {"type": "object Part"}}}
// @pdg-member {"name":"IKController.solve","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"schema":"IKResult"}}
// @pdg-member {"name": "Sprite.getIKControllers", "type": "function", "native": false, "params": [], "returns": "object", "returns_contract": {"items": {"type": "object IKController"}}}
// @pdg-schema {"name":"IKTargetSpace","value":{"kind":"alias","value":{"one_of":[{"type":"number int"},{"literal":"world"},{"literal":"sprite"},{"literal":"rig"},{"literal":"local"}]}}}

// @pdg-class {"name":"JiggleAttributes","type":"class"}
// @pdg-member {"name":"JiggleAttributes.JiggleAttributes","type":"constructor","native":false,"params":[{"name":"source","type":"object JiggleAttributes","optional":true}]}
// @pdg-member {"name":"JiggleAttributes.setLag","type":"function","native":false,"params":[{"name":"seconds","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JiggleAttributes.setTremor","type":"function","native":false,"params":[{"name":"amplitude","type":"number"},{"name":"frequency","type":"number","default_value":"8","optional":true}],"returns":"this"}
// @pdg-member {"name":"JiggleAttributes.setImprecision","type":"function","native":false,"params":[{"name":"amplitude","type":"number"},{"name":"correctionRate","type":"number","default_value":"4","optional":true}],"returns":"this"}
// @pdg-member {"name":"JiggleAttributes.setCorrectionRate","type":"function","native":false,"params":[{"name":"perSecond","type":"number"}],"returns":"this"}
// @pdg-member {"name":"JiggleAttributes.setSeed","type":"function","native":false,"params":[{"name":"seed","type":"number uint"}],"returns":"this"}
// @pdg-member {"name":"JiggleAttributes.setEnabled","type":"function","native":false,"params":[{"name":"enabled","type":"boolean"}],"returns":"this"}
// @pdg-member {"name":"JiggleAttributes.getLag","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JiggleAttributes.getTremor","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JiggleAttributes.getTremorFrequency","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JiggleAttributes.getImprecision","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JiggleAttributes.getCorrectionRate","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JiggleAttributes.getSeed","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"number"},{"type":"undefined"}]}}
// @pdg-member {"name":"JiggleAttributes.getEnabled","type":"function","native":false,"params":[],"returns":"object","returns_contract":{"one_of":[{"type":"boolean"},{"type":"undefined"}]}}
// @pdg-member {"name":"JiggleAttributes.clone","type":"function","native":false,"params":[],"returns":"object JiggleAttributes"}
// @pdg-member {"name":"JointAttributes.setJiggle","type":"function","native":false,"params":[{"name":"settings","type":"object JiggleAttributes"},{"name":"coordinate","type":"string","default_value":"undefined","optional":true}],"returns":"this"}
// @pdg-member {"name":"JointAttributes.getJiggle","type":"function","native":false,"params":[{"name":"coordinate","type":"string","default_value":"undefined","optional":true}],"returns":"object JiggleAttributes","returns_contract":{"one_of":[{"type":"object JiggleAttributes"},{"type":"undefined"}]}}
// @pdg-member {"name":"Joint.resetJiggle","type":"function","native":false,"params":[],"returns":"this"}

// @pdg-member {"name":"Joint.setLag","type":"function","native":false,"params":[{"name":"seconds","type":"number"}],"returns":"this"}
// @pdg-member {"name":"Joint.setTremor","type":"function","native":false,"params":[{"name":"amplitude","type":"number"},{"name":"frequency","type":"number","optional":true,"default_value":"8"}],"returns":"this"}
// @pdg-member {"name":"Joint.setImprecision","type":"function","native":false,"params":[{"name":"amplitude","type":"number"},{"name":"correctionRate","type":"number","optional":true,"default_value":"4"}],"returns":"this"}
// @pdg-member {"name":"Joint.setCorrectionRate","type":"function","native":false,"params":[{"name":"perSecond","type":"number"}],"returns":"this"}
// @pdg-member {"name":"Joint.setJiggleSeed","type":"function","native":false,"params":[{"name":"seed","type":"number"}],"returns":"this"}
// @pdg-member {"name":"Joint.setJiggleEnabled","type":"function","native":false,"params":[{"name":"enabled","type":"boolean"}],"returns":"this"}

// @pdg-schema {"name":"SpriteIKTargetEvent","value":{"kind":"record","extends":["SpriteAnimationEvent"],"fields":{"partId":{"type":"number"},"targetX":{"type":"number"},"targetY":{"type":"number"},"positionError":{"type":"number"},"reason":{"type":"number"}}}}
// @pdg-schema {"name":"SpriteIKTargetEventCallback","value":{"kind":"callback","params":[{"name":"event","schema":"SpriteIKTargetEvent"}],"returns":{"type":"boolean"},"synchronous":true}}
// @pdg-contract {"name":"Sprite.onIKTargetReached","value":{"params":{"func":{"schema":"SpriteIKTargetEventCallback"}}}}
// @pdg-contract {"name":"Sprite.onIKTargetObstructed","value":{"params":{"func":{"schema":"SpriteIKTargetEventCallback"}}}}

// Handle references are normalized before crossing native/backend boundaries.
(function(){
    const proto=bindings.Sprite.prototype;
    for(const name of ['getBone','getPart','findPart']){
        const native=proto[name];if(!native)continue;
        proto[name]=function(value){
            if(bindings.Part && value instanceof bindings.Part){
                if(value.getSprite()!==this)throw new TypeError('Part must belong to this Sprite');
                if(name!=='getBone')return value;
            }
            if((bindings.Bone&&value instanceof bindings.Bone)||(bindings.Part&&value instanceof bindings.Part)){
                const id=rigBoneId(this,value);
                if(name==='getBone')return native.call(this,id);
                return this.findPart(this.getAnimationBoneNames()[id]);
            }
            return native.call(this,value);
        };
    }
    for(const name of ['getAnimationBoneTransform','setAnimationBoneTransform']){
        const native=proto[name];if(!native)continue;
        proto[name]=function(value,...args){
            if(typeof value!=='string')value=this.getAnimationBoneNames()[rigBoneId(this,value)];
            return native.call(this,value,...args);
        };
    }
    const bind=bindings.Part.prototype.bindToBone;
    bindings.Part.prototype.bindToBone=function(value){
        if(value!==bindings.boneId_None)value=rigBoneId(this.getSprite(),value);
        return bind.call(this,value);
    };
})();

// Physics command recorders retain a selector, never a live body.
(function(pdg){
    if(!pdg.AnimationScript)return;
    const token={},owners=new WeakMap(),recorders=new WeakMap();
    const finite=value=>{if(typeof value!=='number'||!Number.isFinite(value))throw new TypeError('Expected a finite physics number');return value;};
    const xy=value=>{if(!value||typeof value!=='object')throw new TypeError('Expected coordinates');return [finite(value.x),finite(value.y)];};
    class PhysicsScript {
        constructor(key,recorder){if(key!==token)throw new TypeError('Use script.physics');owners.set(this,recorder);}
    }
    function record(recorder,operation,values){const owner=owners.get(recorder);if(!owner)throw new TypeError('Expected PhysicsScript');invokePrivateBinding(owner,'_recordPhysics',operation,values);return recorder;}
    PhysicsScript.prototype.setMode=function(value){return record(this,0,[finite(value)]);};
    PhysicsScript.prototype.setMass=function(value){return record(this,1,[finite(value)]);};
    PhysicsScript.prototype.setMomentOfInertia=function(value){return record(this,2,[finite(value)]);};
    PhysicsScript.prototype.setLinearDamping=function(value){return record(this,3,[finite(value)]);};
    PhysicsScript.prototype.setAngularDamping=function(value){return record(this,4,[finite(value)]);};
    PhysicsScript.prototype.setFriction=function(value){return record(this,5,[finite(value)]);};
    PhysicsScript.prototype.setRestitution=function(value){return record(this,6,[finite(value)]);};
    PhysicsScript.prototype.setVelocity=function(velocity,y){return record(this,7,typeof velocity==='number'?[finite(velocity),finite(y)]:xy(velocity));};
    PhysicsScript.prototype.setSpeed=function(value){return record(this,8,[finite(value)]);};
    PhysicsScript.prototype.setVelocityInRadians=function(speed,direction){return record(this,9,[finite(speed),finite(direction)]);};
    PhysicsScript.prototype.setAngularVelocity=function(value){return record(this,10,[finite(value)]);};
    PhysicsScript.prototype.teleport=function(position,radians){return record(this,11,[...xy(position),finite(radians)]);};
    PhysicsScript.prototype.applyImpulse=function(impulse,worldPoint){return record(this,12,worldPoint===undefined?xy(impulse):[...xy(impulse),...xy(worldPoint)]);};
    PhysicsScript.prototype.applyAngularImpulse=function(impulse){return record(this,13,[finite(impulse)]);};
    PhysicsScript.prototype.applyForce=function(force,durationSeconds,delaySeconds=0,worldPoint){return record(this,14,worldPoint===undefined?[...xy(force),finite(durationSeconds),finite(delaySeconds)]:[...xy(force),finite(durationSeconds),finite(delaySeconds),...xy(worldPoint)]);};
    PhysicsScript.prototype.applyTorque=function(torque,durationSeconds,delaySeconds=0){return record(this,15,[finite(torque),finite(durationSeconds),finite(delaySeconds)]);};
    PhysicsScript.prototype.addContinuousForce=function(force){return record(this,16,xy(force));};
    PhysicsScript.prototype.addContinuousTorque=function(torque){return record(this,17,[finite(torque)]);};
    PhysicsScript.prototype.stopAllForces=function(){return record(this,18,[]);};
    PhysicsScript.prototype.stopMoving=function(){return record(this,19,[]);};
    PhysicsScript.prototype.stopSpinning=function(){return record(this,20,[]);};
    PhysicsScript.prototype.setDriveTarget=function(position,radians,maxForce,maxTorque,frequency=4,dampingRatio=1,direction=pdg.rotationDirection_Shortest){return record(this,21,[...xy(position),finite(radians),finite(maxForce),finite(maxTorque),finite(frequency),finite(dampingRatio),finite(direction)]);};
    PhysicsScript.prototype.clearDrive=function(){return record(this,22,[]);};
    PhysicsScript.prototype.setBreakAngularSpeed=function(radiansPerSecond){return record(this,23,[finite(radiansPerSecond)]);};
    for(const name of ["wait","andThen","series","endSeries","batch","endBatch","repeat","endScript"])PhysicsScript.prototype[name]=function(...args){const owner=owners.get(this);owner[name](...args);return this;};
    Object.defineProperty(pdg.AnimationScript.prototype,'physics',{get:function(){let recorder=recorders.get(this);if(!recorder){recorder=new PhysicsScript(token,this);recorders.set(this,recorder);}return recorder;}});
    pdg.PhysicsScript=PhysicsScript;if(typeof module!=='undefined'&&module.exports)module.exports.PhysicsScript=PhysicsScript;
})(bindings);
// @pdg-class {"name":"PhysicsScript","native":false,"constructible":false,"construction":{"kind":"factory","factory":"AnimationScript.physics"}}
// @pdg-member {"name":"AnimationScript.physics","type":"object PhysicsScript","readonly":true,"native":false}
// @pdg-member {"name":"PhysicsScript.setMode","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.setMass","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.setMomentOfInertia","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.setLinearDamping","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.setAngularDamping","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.setFriction","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.setRestitution","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.setVelocity","type":"function","native":false,"params":[[{"name":"velocity","native_qualifiers":{"const":true,"indirection":"reference"},"type":"object Vector"}],[{"name":"xPerSecond","type":"number"},{"name":"yPerSecond","type":"number"}]],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.setSpeed","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.setVelocityInRadians","type":"function","native":false,"params":[{"name":"speed","type":"number"},{"name":"direction","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.setAngularVelocity","type":"function","native":false,"params":[{"name":"value","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.teleport","type":"function","native":false,"params":[{"name":"position","native_qualifiers":{"const":true,"indirection":"reference"},"type":"object Point"},{"name":"radians","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.applyImpulse","type":"function","native":false,"params":[[{"name":"impulse","native_qualifiers":{"const":true,"indirection":"reference"},"type":"object Vector"}],[{"name":"impulse","native_qualifiers":{"const":true,"indirection":"reference"},"type":"object Vector"},{"name":"worldPoint","native_qualifiers":{"const":true,"indirection":"reference"},"type":"object Point"}]],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.applyAngularImpulse","type":"function","native":false,"params":[{"name":"impulse","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.applyForce","type":"function","native":false,"params":[[{"name":"force","native_qualifiers":{"const":true,"indirection":"reference"},"type":"object Vector"},{"name":"durationSeconds","type":"number"},{"default_value":"0","name":"delaySeconds","optional":true,"type":"number"}],[{"name":"force","native_qualifiers":{"const":true,"indirection":"reference"},"type":"object Vector"},{"name":"durationSeconds","type":"number"},{"name":"delaySeconds","type":"number"},{"name":"worldPoint","native_qualifiers":{"const":true,"indirection":"reference"},"type":"object Point"}]],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.applyTorque","type":"function","native":false,"params":[{"name":"torque","type":"number"},{"name":"durationSeconds","type":"number"},{"default_value":"0","name":"delaySeconds","optional":true,"type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.addContinuousForce","type":"function","native":false,"params":[{"name":"force","native_qualifiers":{"const":true,"indirection":"reference"},"type":"object Vector"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.addContinuousTorque","type":"function","native":false,"params":[{"name":"torque","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.stopAllForces","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.stopMoving","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.stopSpinning","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.setDriveTarget","type":"function","native":false,"params":[{"name":"position","native_qualifiers":{"const":true,"indirection":"reference"},"type":"object Point"},{"name":"radians","type":"number"},{"name":"maxForce","type":"number"},{"name":"maxTorque","type":"number"},{"default_value":"4","name":"frequency","optional":true,"type":"number"},{"default_value":"1","name":"dampingRatio","optional":true,"type":"number"},{"default_value":"rotationDirection_Shortest","name":"direction","optional":true,"type":"number int"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.clearDrive","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.setBreakAngularSpeed","type":"function","native":false,"params":[[{"name":"radiansPerSecond","type":"number"}]],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.wait","type":"function","native":false,"params":[{"name":"durationSeconds","type":"number"}],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.andThen","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.series","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.endSeries","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.batch","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.endBatch","type":"function","native":false,"params":[],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.repeat","type":"function","native":false,"params":[[],[{"name":"additionalExecutions","type":"number int"}]],"returns":"this"}
// @pdg-member {"name":"PhysicsScript.endScript","type":"function","native":false,"params":[],"returns":"this"}

// Numeric application properties and spatial stagger share the native scheduler.
(function(){
    const roots=new Set([bindings,process.pdg,module.exports]);
    const wrapped=new Set();
    for(const root of roots) if(root) for(const name of ['Animated','AnimatedAttributes','Particle','ParticleEmitter','Sprite','SpriteLayer','TileLayer','Camera','Part','Bone','IKTarget','AnimationScript','Troupe','SoundEmitter','SoundGroup','Sound','SoundManager']) {
        const type=root[name],prototype=type&&type.prototype;
        if(!prototype || wrapped.has(prototype) || !Object.prototype.hasOwnProperty.call(prototype,'registerAnimatedValue'))continue;
        wrapped.add(prototype);
        const register=prototype.registerAnimatedValue,stagger=prototype.stagger;
        prototype.registerAnimatedValue=function(name,object,property){
            if(typeof object==='function' && typeof property==='function') return register.call(this,name,object,property);
            if(!object || (typeof object!=='object' && typeof object!=='function') || typeof property!=='string' || !property) throw new TypeError('Expected a numeric object property or getter and setter');
            return register.call(this,name,()=>object[property],value=>{'use strict';object[property]=value;});
        };
        prototype.stagger=function(seconds,options){
            if(options===undefined)return stagger.call(this,seconds);
            if(!options || typeof options!=='object' || Array.isArray(options))throw new TypeError('Expected stagger options');
            const integer=(name,value)=>{if(!Number.isInteger(value)||value<0||value>1000000)throw new RangeError('Invalid stagger '+name);return value;};
            const rows=integer('rows',options.rows===undefined?0:options.rows),columns=integer('columns',options.columns===undefined?0:options.columns);
            const origin=options.origin===undefined?'first':options.origin;
            let kind,index=0;
            if(typeof origin==='number'){kind=3;index=integer('origin',origin);}
            else {kind=['first','last','center'].indexOf(origin);if(kind<0)throw new RangeError('Invalid stagger origin');}
            const easing=options.easing===undefined?root.linearTween:options.easing;
            if(!Number.isInteger(easing))throw new TypeError('Expected stagger easing constant');
            return invokePrivateBinding(this,'_staggerOptions',seconds,rows,columns,kind,index,easing);
        };
        hidePrivateBinding(prototype,'_staggerOptions');
    }
})();
// @pdg-schema {"name":"StaggerOptions","value":{"kind":"record","fields":{"rows":{"type":"number","optional":true},"columns":{"type":"number","optional":true},"origin":{"one_of":[{"literal":"first"},{"literal":"last"},{"literal":"center"},{"type":"number"}],"optional":true},"easing":{"type":"number","optional":true}}}}
// @pdg-member {"name":"Animated.stagger","native_binding":{"signature":"pdg::AnimatedBase&(double)"}}
// Keep implementation transports off the application-facing objects/prototypes.
(function(){
    const methods={
        SpriteLayer:['_getChipmunkSpace'],
        TileLayer:['_getChipmunkSpace'],
        Joint:['_getChipmunkConstraint','_command','_response','_break','_getNativeIdentity','_attachBodies','_getBodyA','_getBodyB'],
        Gear:['_control','_getNativeIdentity'],
        IKController:['_control','_getNativeIdentity'],
        IKTarget:['_activate','_getNativeIdentity','_clearTarget','_setPhysicsMode','_setSpace'],
        Troupe:['_recordAnimationCommand'],
        AnimationScript:['_recordAnimationCommand','_recordPhysics','_getIKSelector','__getIKSelector'],
        Part:['_readIK','_setIKTargetSimple','_bindToRigObject','_bindToSocket','_getJoint'],
        PhysicsBody:['_createJoint','_getJoint'],
        Sprite:['_createIK','_getIKControllerCount','_getIKController','_getRigObjectTransform','_setRigPhysicsRootMode'],
        Bone:['_getJoint'],
        JointAttributes:['_slot','_slotMotion','_nativeConstraint','_encode'],
        BoneJointAttributes:['_encodeBone'],
        JointIKChain:['_validate']
    };
    const roots=new Set([bindings,process.pdg,module.exports]);
    for(const root of roots){
        if(!root)continue;
        for(const name of ['_createGear','_solverCCDIK','_solverFABRIK','_chipmunkIncluded','_restoreTroupe','_recordAnimationCommand'])hidePrivateBinding(root,name);
        for(const [type,names] of Object.entries(methods)){
            const constructor=root[type];if(!constructor)continue;
            for(const name of names)hidePrivateBinding(constructor.prototype,name);
        }
        for(const [type,name] of [['JointAttributes','_decode'],['BoneJointAttributes','_decodeBone']])hidePrivateBinding(root[type],name);
    }
})();

// @pdg-contract {"name":"Sprite.getBone","value":{"params":{"name":{"when_type":"string","one_of":[{"type":"string"},{"type":"object Bone"},{"type":"object Part"}]}}}}



// @pdg-contract {"name":"Sprite.getPart","value":{"params":{"id":{"one_of":[{"type":"number uint"},{"type":"object Bone"},{"type":"object Part"}]}}}}



// @pdg-contract {"name":"Part.bindToBone","value":{"params":{"boneId":{"one_of":[{"type":"string"},{"type":"number uint"},{"type":"object Bone"},{"type":"object Part"}]}}}}

// @pdg-contract {"name":"Sprite.setRigPhysicsRoot","value":{"params":{"bone":{"when_type":"string","one_of":[{"type":"string"},{"type":"object Bone"},{"type":"object Part"}]}}}}

// @pdg-contract {"name":"Sprite.setRigPhysicsMode","value":{"params":{"bone":{"when_type":"string","one_of":[{"type":"string"},{"type":"object Bone"},{"type":"object Part"}]}}}}

// @pdg-contract {"name":"Sprite.getRigPhysicsMode","value":{"params":{"bone":{"when_type":"string","one_of":[{"type":"string"},{"type":"object Bone"},{"type":"object Part"}]}}}}

// @pdg-schema {"name":"AnimatedValueGetter","value":{"kind":"callback","params":[],"returns":{"type":"number"},"synchronous":true}}
// @pdg-schema {"name":"AnimatedValueSetter","value":{"kind":"callback","params":[{"name":"value","type":"number"}],"returns":{"type":"void"},"synchronous":true}}

// Native procedural skeleton authoring. Names keep editor selections stable
// across topology revisions, which deliberately invalidate Bone/IK handles.
(function(pdg){
    if(!pdg.Sprite || typeof pdg.Sprite.prototype._editProceduralBone!=='function')return;
    const edit=pdg.Sprite.prototype._editProceduralBone;
    hidePrivateBinding(pdg.Sprite.prototype,'_editProceduralBone');
    function define(sprite,name,options,replace){
        if(typeof name!=='string'||!name.length)throw new TypeError('Expected a nonempty bone name');
        if(!options||typeof options!=='object'||Array.isArray(options))throw new TypeError('Expected a bone definition');
        for(const key of Object.keys(options))if(!['parent','x','y','rotation','scaleX','scaleY','alpha','length'].includes(key))throw new TypeError('Unknown bone definition field: '+key);
        let parent=options.parent;
        if(parent instanceof pdg.Bone){if(parent.getSprite()!==sprite)throw new TypeError('Parent Bone belongs to another Sprite');parent=parent.getName();}
        if(parent==null)parent='';
        if(typeof parent!=='string')throw new TypeError('Expected a parent bone name or Bone');
        const number=(key,fallback)=>{const value=options[key]===undefined?fallback:options[key];if(typeof value!=='number'||!Number.isFinite(value))throw new TypeError('Expected finite '+key);return value;};
        return Reflect.apply(edit,sprite,[name,parent,number('x',0),number('y',0),number('rotation',0),number('scaleX',1),number('scaleY',1),number('alpha',1),number('length',0),replace]);
    }
    pdg.Sprite.prototype.createBone=function(name,options={}){return define(this,name,options,false);};
    pdg.Sprite.prototype.setBoneDefinition=function(name,options){return define(this,name,options,true);};
})(typeof bindings!=='undefined'?bindings:pdg);
// @pdg-schema {"name":"ProceduralBoneOptions","value":{"kind":"record","fields":{"parent":{"one_of":[{"type":"string"},{"type":"object Bone"},{"type":"null"}],"optional":true},"x":{"type":"number","optional":true},"y":{"type":"number","optional":true},"rotation":{"type":"number","optional":true},"scaleX":{"type":"number","optional":true},"scaleY":{"type":"number","optional":true},"alpha":{"type":"number","optional":true},"length":{"type":"number","optional":true}}}}
// @pdg-member {"name":"Sprite.createBone","type":"function","native":false,"params":[{"name":"name","type":"string"},{"name":"options","type":"object","contract":{"schema":"ProceduralBoneOptions"},"optional":true}],"returns":"object Bone"}
// @pdg-member {"name":"Sprite.setBoneDefinition","type":"function","native":false,"params":[{"name":"name","type":"string"},{"name":"options","type":"object","contract":{"schema":"ProceduralBoneOptions"}}],"returns":"object Bone"}

// Independent rig definitions use the same optional-owner pattern as physics.
(function(pdg){
    if(!pdg.AnimationRig || !pdg.Sprite)return;
    const rawRead=pdg.Sprite.prototype._readRig,edit=pdg.AnimationRig.prototype._editBone,setup=pdg.Sprite.prototype.setupRig;
    const retain=value=>inbrowser?require('pdg_em_runtime').canonicalRetained(pdg,value):value;
    const read=function(){return retain(rawRead.call(this));};
    pdg.Sprite.prototype.setupRig=function(source){if(source!==undefined && !(source instanceof pdg.AnimationRig))throw new TypeError('Expected AnimationRig or NoRig');return retain(setup.call(this,source));};
    for(const name of ['serialize','deserialize','getSerializedSize']){const native=pdg.AnimationRig.prototype[name];pdg.AnimationRig.prototype[name]=function(stream){const Stream=name==='deserialize'?pdg.Deserializer:pdg.Serializer;if(!(stream instanceof Stream))throw new TypeError('Expected '+(name==='deserialize'?'Deserializer':'Serializer'));return native.call(this,stream);};}
    const noRig=read.call(new pdg.Sprite());
    for(const root of new Set([pdg,typeof module!=='undefined'?module.exports:null,typeof process!=='undefined'?process.pdg:null]))if(root)Object.defineProperty(root,'NoRig',{value:noRig,enumerable:true});
    Object.defineProperty(pdg.AnimationRig,'NoRig',{value:noRig,enumerable:true});
    Object.defineProperty(pdg.Sprite.prototype,'rig',{get:function(){return read.call(this);},enumerable:true});
    function define(rig,name,options,replace){
        if(typeof name!=='string'||!name)throw new TypeError('Expected a nonempty Bone name');
        if(!options||typeof options!=='object'||Array.isArray(options))throw new TypeError('Expected Bone definition options');
        for(const key of Object.keys(options))if(!['parent','x','y','rotation','scaleX','scaleY','alpha','length'].includes(key))throw new TypeError('Unknown Bone definition field: '+key);
        const parent=options.parent==null?'':options.parent;if(typeof parent!=='string')throw new TypeError('Expected parent Bone name or null');
        const number=(key,fallback)=>{const v=options[key]===undefined?fallback:options[key];if(typeof v!=='number'||!Number.isFinite(v))throw new TypeError('Expected finite '+key);return v;};
        return Reflect.apply(edit,rig,[name,parent,number('x',0),number('y',0),number('rotation',0),number('scaleX',1),number('scaleY',1),number('alpha',1),number('length',0),replace]);
    }
    pdg.AnimationRig.prototype.createBone=function(name,options={}){return define(this,name,options,false);};
    pdg.AnimationRig.prototype.setBoneDefinition=function(name,options){return define(this,name,options,true);};
    const definition=pdg.AnimationRig.prototype.getBoneDefinition;
    pdg.AnimationRig.prototype.getBoneDefinition=function(name){const result=definition.call(this,name);if(result.parent==='')result.parent=null;return result;};
    hidePrivateBinding(pdg.Sprite.prototype,'_readRig');hidePrivateBinding(pdg.AnimationRig.prototype,'_editBone');hidePrivateBinding(pdg.AnimationRig.prototype,'_getNativeIdentity');
})(typeof bindings!=='undefined'?bindings:pdg);
// @pdg-member {"name":"pdg.NoRig","type":"object AnimationRig","readonly":true}
// @pdg-member {"name":"AnimationRig.NoRig","type":"object AnimationRig","readonly":true,"static":true}
// @pdg-member {"name":"Sprite.rig","type":"object AnimationRig","readonly":true}
// @pdg-schema {"name":"RigBoneOptions","value":{"kind":"record","fields":{"parent":{"one_of":[{"type":"string"},{"type":"null"}],"optional":true},"x":{"type":"number","optional":true},"y":{"type":"number","optional":true},"rotation":{"type":"number","optional":true},"scaleX":{"type":"number","optional":true},"scaleY":{"type":"number","optional":true},"alpha":{"type":"number","optional":true},"length":{"type":"number","optional":true}}}}
// @pdg-member {"name":"AnimationRig.createBone","type":"function","native":false,"params":[{"name":"name","type":"string"},{"name":"options","type":"object","contract":{"schema":"RigBoneOptions"},"optional":true}],"returns":"this"}
// @pdg-member {"name":"AnimationRig.setBoneDefinition","type":"function","native":false,"params":[{"name":"name","type":"string"},{"name":"options","type":"object","contract":{"schema":"RigBoneOptions"}}],"returns":"this"}
// @pdg-contract {"name":"AnimationRig.getBoneNames","value":{"returns":{"items":{"type":"string"}}}}
// @pdg-contract {"name":"AnimationRig.getBoneDefinition","value":{"returns":{"schema":"RigBoneDefinition"}}}
// @pdg-schema {"name":"RigBoneDefinition","value":{"kind":"record","fields":{"x":{"type":"number"},"y":{"type":"number"},"rotation":{"type":"number"},"scaleX":{"type":"number"},"scaleY":{"type":"number"},"alpha":{"type":"number"},"length":{"type":"number"},"parent":{"one_of":[{"type":"string"},{"type":"null"}]}}}}

// @pdg-member {"name":"ElementRef.animator","type":"object ElementController","readonly":true,"native":false,"brief":"The element's canonical geometry, appearance and transform controller."}
// @pdg-schema {"name":"MorphPreparationOptions","value":{"kind":"record","fields":{"maxPoints":{"type":"number uint","optional":true},"landmarks":{"type":"array","items":{"type":"array","items":{"type":"number uint"}},"optional":true}}}}
// @pdg-member {"name":"pdg.prepareMorph","type":"function","native":false,"brief":"Prepare compatible exact-outline polygon forms once before playback.","params":[{"name":"polygons","type":"array","contract":{"type":"array","items":{"type":"object Polygon"}}},{"name":"options","type":"object","optional":true,"contract":{"schema":"MorphPreparationOptions"}}],"returns":"array","returns_contract":{"type":"array","items":{"type":"object Polygon"}}}
// @pdg-contract {"name":"ElementController.morph","value":{"params":{"target":{"one_of":[{"type":"object Polygon"},{"type":"object ElementRef"},{"type":"object ElementController"}]}}}}
