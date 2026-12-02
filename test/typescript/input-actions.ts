import pdg = require('../../types');
const input: pdg.InputManager = pdg.getInputManager();
const game = input.createContext('game');
const jump: number = game.defineAction('jump', {type:'button'});
game.bind('jump', {id:'keyboard', source:'key', code:'Space'});
game.bind('move', {id:'touch', source:'touchStick', bounds:{left:0,top:0,right:100,bottom:100}, radius:40});
input.pushContext(game, {modal:false});
const controls: pdg.InputSnapshot = input.advance();
const pressed: boolean = controls.pressed(jump);
const vector: pdg.InputVector = controls.vector('move');
const reason: string = controls.state(jump).cancellationReason;
input.feed({kind:'key', code:'Space', down:true, displayLabel:'Space'}).submit('ui.jump', true);
input.beginCapture({devices:['keyboard','touch'],timeoutSeconds:10,movementThreshold:12});
const capture: pdg.InputCaptureResult = input.captureResult();
if(capture.binding)game.overrideBinding('jump','keyboard',capture.binding);
game.overrideBinding('jump','keyboard',null).updateBounds('move','touch',{left:0,top:0,right:200,bottom:100});
const overrides: pdg.InputOverrides = input.exportOverrides();
const unsupported: string[] = input.importOverrides(overrides);
const conflicts: pdg.InputConflict[] = input.conflicts({id:'keyboard',source:'key',code:'Space'});
const detach: () => void = input.attachBrowser(document.createElement('canvas'));
// @ts-expect-error InputManager is a singleton.
new pdg.InputManager();
// @ts-expect-error source must name a supported input binding.
game.bind('jump',{id:'keyboard',source:'gamepad'});
// @ts-expect-error contact IDs are numeric.
input.feed({kind:'touchBegin',contact:'finger'});

// @ts-expect-error snapshot vectors are immutable.
controls.vector('move').x = 1;
// @ts-expect-error action snapshot states are immutable.
controls.state('jump').held = true;

input.beginRecording();
const recordedControls: pdg.InputSnapshot = input.advance(1/60);
const header: pdg.InputStream = input.getRecording();
const chunks: pdg.InputRecordedFrame[] = input.drainRecordedFrames();
const recording: pdg.InputStream = input.endRecording();
header.frames = chunks.concat(recording.frames);
input.beginReplay(header);
const replayControls: pdg.InputSnapshot = input.advance();
const replayStatus: pdg.InputReplayStatus = input.getReplayStatus();
const replayDelta: number = replayStatus.deltaSeconds;
input.cancelReplay();
// @ts-expect-error stream versions are checked, not arbitrary numeric values.
input.beginReplay({format:'pdg-input-stream',version:99,configuration:{},initial:{},frames:[]});
