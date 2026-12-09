#!/usr/bin/env python3
"""Build the pinned Signalsmith worklet using the locally configured Emscripten.
No SDK/dependency downloads; generated output belongs in the build tree.
"""
from pathlib import Path
import argparse, json, os, subprocess

root=Path(__file__).resolve().parent.parent
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('output',type=Path)
args=parser.parse_args()
output=args.output.resolve();output.parent.mkdir(parents=True,exist_ok=True)
temporary=output.with_suffix('.wasm-module.js')
upstream=root/'deps/signalsmith-stretch/web'
subprocess.run([os.environ.get('EMXX','em++'),str(upstream/'emscripten/main.cpp'),'-o',str(temporary),
    '-I'+str(root/'deps'),'-std=c++17','-O3','-fno-exceptions','-fno-rtti',
    '--pre-js',str(upstream/'emscripten/pre.js'),'-sEXPORT_NAME=SignalsmithStretch',
    '-sSINGLE_FILE=1','-sMODULARIZE=1','-sENVIRONMENT=web,worker','-sNO_EXIT_RUNTIME=1',
    '-sFILESYSTEM=0','-sEXPORTED_RUNTIME_METHODS=HEAP8,UTF8ToString',
    '-sINITIAL_MEMORY=524288','-sALLOW_MEMORY_GROWTH=1','-sABORTING_MALLOC=1',
    '-sDYNAMIC_EXECUTION=0'],check=True)
module=temporary.read_text().split("if (typeof exports === 'object' && typeof module === 'object') {")[0]
wrapper=(upstream/'web-wrapper.js').read_text().split('// register as a CommonJS/AMD module')[0]
# A per-voice pause must preserve DSP history while other voices/context continue.
# Keep the vendor file unchanged and assert pinned integration anchors on upgrades.
remote='let remoteMethods = {'
process='process(inputList, outputList, parameters) {'
assert wrapper.count(remote)==1 and wrapper.count(process)==1
wrapper=wrapper.replace(remote,remote+'\n                pdgFreeze: paused => { this.pdgFrozen = paused; },\n                pdgReset: _ => { this.wasmModule._reset(); },')
# Worklet failures must reject startup instead of leaving every voice pending.
wrapper=wrapper.replace("let requestMap = {};", "let requestMap = {}; let startupReject; audioNode.onprocessorerror = () => startupReject?.(Error('sound worklet processor failed')); ")
wrapper=wrapper.replace("return new Promise(resolve => {\n\t\t\trequestMap['ready']", "return new Promise((resolve, reject) => {\n            startupReject = reject;\n\t\t\trequestMap['ready']")
wrapper=wrapper.replace("pendingMessages = null;\n\t\t\t});", "pendingMessages = null;\n            }).catch(error => this.port.postMessage(['pdgError', String(error?.stack || error)]));")
wrapper=wrapper.replace("let id = data[0], value = data[1];", "let id = data[0], value = data[1]; if (id === 'pdgError') { startupReject?.(Error(value)); return; }")
wrapper=wrapper.replace(process,process+'\n            if (this.pdgFrozen) { outputList.forEach(o => o.forEach(c => c.fill(0))); return true; }')
# Keep the independently compiled module opaque to the outer Emscripten
# optimizer. Its export/import helpers otherwise collide with the host runtime's
# DCE graph. AudioWorklet.addModule parses this source in its own global scope;
# no eval or Function constructor is needed.
worklet_branch='''if (typeof AudioWorkletProcessor === "function" && typeof registerProcessor === "function") {
		// AudioWorklet side
		registerWorkletProcessor(Module, audioNodeKey);
		return {};
	}'''
worklet_code='let moduleCode = `(${registerWorkletProcessor})((_scriptName=>${Module})(),${JSON.stringify(audioNodeKey)})`;'
assert wrapper.count(worklet_branch)==1 and wrapper.count(worklet_code)==1
wrapper=wrapper.replace(worklet_branch,'')
wrapper=wrapper.replace(worklet_code,
    'let moduleCode = pdgSignalsmithModuleSource + "\\n(" + registerWorkletProcessor.toString() + ")(SignalsmithStretch," + JSON.stringify(audioNodeKey) + ");";')
output.write_text('// Generated from pinned Signalsmith Stretch + Linear; see deps/PDG_AUDIO_PROVENANCE.md.\n'
    +'var pdgSignalsmithModuleSource='+json.dumps(module)+';\nvar SignalsmithStretch;\n'
    +wrapper+'\nModule.pdgSignalsmithStretch=SignalsmithStretch;\n')
temporary.unlink()
print(output)
