import pdg = require('../../types');

const point = new pdg.Point(10, 20);
declare const queryScene: pdg.Scene;
const queryHits: pdg.CollisionQueryHit[] = queryScene.overlapCircle(point, 20, {maxHits: 32});
const nearestHit: pdg.CollisionQueryHit | null = queryScene.nearestPoint(point, 100);
const firstHit: pdg.CollisionQueryHit | null = queryScene.raycast(point, new pdg.Point(30, 20));
const sweepHit: pdg.CollisionQueryHit | null = queryScene.sweepCircle(point, 1, new pdg.Vector(20, 0), {layerMask: 4});
const castHits: pdg.CollisionQueryHit[] = queryScene.raycast(point, new pdg.Point(30, 20), 8, {layerMask: 4});
const queryCollider: pdg.Collider = queryHits[0].collider;
// @ts-expect-error result buffers are internal
new pdg.CollisionQueryBuffer();
// @ts-expect-error query predicates must return boolean
queryScene.overlapPoint(point, {predicate: collider => 1});
point.x = 30;
// @ts-expect-error coordinates are numeric
point.y = '20';

declare const sprite: pdg.Sprite;
const concrete: pdg.Sprite = sprite.moveTo(10, 20, 0.5).repeat(2).pauseIt().resumeIt();
const lifecycleSprite: pdg.Sprite = sprite.moveBy(10, 0, 1).on('finished', event => {
    const name: string = event.scriptName;
    const iteration: number = event.iteration;
}).moveBy(0, 10, 1);
const spriteEventHandler: pdg.IEventHandler = sprite.on(2, event => true);
sprite.moveBy(10, 0, 1).on('finished', event => event.target.moveBy(0, 10, 1));
const helperSprite: pdg.Sprite = sprite.onMark(event => console.log(event.markName))
    .onYoyo(event => console.log(event.reverse))
    .onRepeat(event => console.log(event.iteration))
    .onFinished(event => event.target.moveBy(0, 10, 1))
    .onStarted(event => console.log(event.type))
    .onScriptFinished(event => console.log(event.scriptName))
    .onUntilFired(event => console.log(event.elapsedSeconds))
    .on("customSignal", event => console.log(event.type)).triggerEvent("customSignal");
concrete.findPart('hand');
const part = sprite.findPart('hand');
// @ts-expect-error lookup is nullable
const requiredPart: pdg.Part = part;
if (part) part.getLocation();

declare const client: pdg.NetClient;
if (client.connection !== false) {
    const connection: pdg.NetConnection = client.connection;
}
// @ts-expect-error the disconnected state must be narrowed
const connection: pdg.NetConnection = client.connection;

sprite.addAnimationDrawable(context => {
    const transform: pdg.AnimationTransform = context.getTransform();
    return null;
}, {bone: 'hand'});
// @ts-expect-error drawing callbacks are synchronous
sprite.addAnimationDrawable(async () => null, {bone: 0});
// @ts-expect-error options require a bone
sprite.addAnimationDrawable(() => null, {});
// @ts-expect-error a record is not a native drawing
sprite.addAnimationDrawable({x: 0, y: 0}, {bone: 0});
const evaluator: pdg.AnimationEvaluator = context => context.elapsedSeconds > 1;
sprite.until(evaluator);
// @ts-expect-error evaluators return booleans synchronously
const asyncEvaluator: pdg.AnimationEvaluator = async () => true;
new pdg.Sprite();
// @ts-expect-error unresolved options must not become an any overload
sprite.matchCutTo({});
// @ts-expect-error the nominal marker is not a runtime export
pdg.nativeIdentity;

const nativeSprite = new pdg.Sprite();
const attributes: pdg.Attributes = new pdg.AnimatedAttributes();
const animated: pdg.NativeInstance<pdg.Animated> = nativeSprite;
// @ts-expect-error unrelated native instances are not interchangeable
const notAttributes: pdg.Attributes = new pdg.Animated();
new pdg.Polygon(new pdg.Point(0, 0), new pdg.Point(10, 10));
// @ts-expect-error factory-only native objects cannot be constructed
new pdg.Part();
// @ts-expect-error managers are singletons
new pdg.TimerManager();

pdg.on(pdg.eventType_KeyPress, event => {
    const unicode: number = event.unicode;
    // @ts-expect-error keypress payloads do not have mouse coordinates
    event.mousePos;
    return true;
}).cancel();
pdg.on(pdg.eventType_PortResized, event => {
    event.port.getDrawingArea();
    // @ts-expect-error resize payloads do not have draw-frame numbers
    event.frameNum;
    return false;
});
// @ts-expect-error native event handlers must return boolean
pdg.onKeyPress(event => { event.unicode; });
// @ts-expect-error event handlers are synchronous
pdg.onTimer(async () => true);
pdg.tm.onTimeout(event => { const elapsed: number = event.msElapsed; }, 20).cancel();

const snapshot = sprite.getAnimationPose();
const parent: number | null = snapshot.rigObjects[0].parent;
const kind: number = snapshot.rigObjects[0].kind;
sprite.addAnimationModifier((pose, context) => {
    pose.rotateLocal('hand', context.deltaSeconds);
    const saved: pdg.AnimationPose = pose.copy();
});
// @ts-expect-error modifiers cannot return promises
sprite.addAnimationModifier(async () => {});
const ikController: pdg.IKController = sprite.createIK(['upper', 'lower', 'hand']);
const ikResult: pdg.IKResult = ikController.setTarget(point).solve();
// @ts-expect-error registered IK chains use Parts, Bones or names
sprite.createIK([42]);
const armPart = sprite.createPart('arm');
const handPart = sprite.createPart('hand').setParentPart(armPart);
const joint = handPart.getJoint();
if (joint) joint.attachBodies(armPart.setupPhysicsBody(1, 2), handPart.setupPhysicsBody(1, 2));
// @ts-expect-error the competing rig IK API has been retired
sprite.addAnimationIK({root: 'upper', middle: 'lower', tip: 'hand'});
// @ts-expect-error rig physics now uses Parts and shared joints
sprite.setupAnimationPhysics({bodies: [{bone: 'arm', mass: 1, length: 10, radius: 2}]});
const settings = sprite.getRigPhysicsDriveSettings('arm');
if (settings) settings.dampingRatio.toFixed(2);

declare const sourceCamera: pdg.Camera, targetCamera: pdg.Camera;
sourceCamera.matchCutTo(targetCamera, {matchSource: sprite, matchTarget: nativeSprite, mode: pdg.matchSource});
// @ts-expect-error match cuts need both source and destination subjects
sourceCamera.matchCutTo(targetCamera, {matchSource: sprite});

const search = pdg.fs.findFirst('*.png');
pdg.fs.findClose(search);
// @ts-expect-error search handles contain native state and cannot be fabricated
pdg.fs.findClose({found: true, nodeName: 'a.png', isDirectory: false});
new pdg.NetClient({noDatagram: true}).connect({host: 'localhost', port: 5000}, connection => {
    connection.onMessage((message, sender, transport) => { const protocol: 'tcp' | 'udp' = transport; });
});
const secureAddress: pdg.NetServerAddress = {
    host: 'localhost', tls: {caFile: 'ca.pem', rejectUnauthorized: true},
    serverCertificateHashes: [
        {algorithm: 'sha-256', value: new Uint8Array(32)},
        {algorithm: 'sha-256', value: new ArrayBuffer(32)}
    ]
};
// @ts-expect-error certificate hashes use SHA-256
const invalidHash: pdg.NetCertificateHash = {algorithm: 'sha-1', value: new Uint8Array(32)};
// @ts-expect-error certificate hashes require binary data
const invalidHashBytes: pdg.NetCertificateHash = {algorithm: 'sha-256', value: 'hex'};
// @ts-expect-error toBuffer was removed; convert the portable snapshot explicitly
new pdg.MemBlock().toBuffer();
// @ts-expect-error use getData() for the Uint8Array snapshot
new pdg.MemBlock().toUint8();
const portableBytes: Uint8Array = new pdg.MemBlock().getData();
portableBytes.subarray(0, 1);
// @ts-expect-error portable byte arrays do not expose Node Buffer methods
portableBytes.readUInt32LE(0);
// @ts-expect-error registration invokes a constructor, so arrows are invalid
pdg.registerSerializableClass(() => new pdg.ISerializable(() => 0, () => {}, () => {}, () => 1));
// @ts-expect-error top-level numeric network messages are rejected by the runtime
connection.send(42);
connection.send(new pdg.MemBlock().getData());
declare const candidate: unknown;
if (candidate instanceof pdg.Part) candidate.getTransform();
const partPrototype: pdg.Part = pdg.Part.prototype;

const bytePayload = new Uint8Array([0, 128, 255]);
new pdg.Serializer().serialize_mem(bytePayload);
new pdg.Serializer().sizeof_mem(bytePayload);
new pdg.Deserializer().setDataPtr(bytePayload);
const blockBytes: Uint8Array = new pdg.MemBlock().getData();
const resourceBytes: Uint8Array | false = pdg.res.getResource('bytes.bin');
// @ts-expect-error binary strings are no longer accepted
new pdg.Serializer().serialize_mem('bytes');
// @ts-expect-error binary strings are no longer accepted
new pdg.Deserializer().setDataPtr('bytes');

// Color alternatives come from METHOD_SIGNATURE, including mixed gradients.
const colored = new pdg.AnimatedAttributes();
for (const color of [new pdg.Color('red')]) colored.changeFillColor(color,1);
colored.changeFillColor('blue',1).changeLineColor(0xff0000ff,1).changeAmbientLight('white',1);
colored.fillColor('red').lineColor(0xff0000ff).ambientLight('white');
colored.fillGradient(point,'red',point,0xff0000ff);
colored.fillRadialGradient(point,0xff0000ff,10,'blue');
colored.changeFillGradient(point,'red',point,0xff0000ff,1);
colored.changeFillRadialGradient(point,0xff0000ff,10,'blue',1);
const colorSerializer = new pdg.Serializer();
colorSerializer.serialize_color('red');
colorSerializer.sizeof_color(0xff0000ff);
declare const colorPort: pdg.Port;
colorPort.clear().clear('blue').clear(0xff0000ff).clear(new pdg.Color('red'));
// @ts-expect-error null is not a color
colored.changeFillColor(null,1);
// @ts-expect-error boolean is not a gradient color
colored.fillGradient(point,'red',point,true);

// Named and collective recorders expose semantic subclass commands with fluent identity.
const appearanceScript: pdg.AnimationScript = pdg.Animated.defineScript('typed-appearance')
    .series().fillColor('red').changeFillOpacity(.25, 1, pdg.linearTween)
    .lineThickness(3).setFrame(0).endSeries().endScript();
const appearanceTroupe: pdg.Troupe = queryScene.createSpriteLayer().createTroupe().fillColor(new pdg.Color('blue')).fadeTo(.5, 1);
// @ts-expect-error recorder argument types match the native command contract
appearanceTroupe.changeFillOpacity('opaque', 1);
// @ts-expect-error clip playback is not a recorded semantic command
appearanceScript.startAnimation('walk');

// Ribbon configuration is shared by particles and both semantic recorders.
const trailOptions: pdg.ParticleTrailOptions = {lifetime:.4, width:6, endWidth:0,
    endOpacity:0, color:'orange', maxPoints:32, minDistance:2, sampleInterval:1/60};
const ribbonParticle: pdg.Particle = new pdg.Particle().setTrail(trailOptions).breakTrail();
const ribbonScript: pdg.AnimationScript = pdg.Animated.defineScript('typed-trail')
    .setTrail(trailOptions).clearTrail().endScript();
const ribbonTroupe: pdg.Troupe = queryScene.createSpriteLayer().createTroupe().setTrail({color:0xff9900ff});
const ribbonPoints: number = ribbonParticle.getTrailPointCount();
const ribbonEnabled: boolean = ribbonParticle.hasTrail();
// @ts-expect-error color is a Color, CSS string or packed RGBA number
ribbonParticle.setTrail({color:true});
// @ts-expect-error interval is numeric
ribbonScript.setTrail({sampleInterval:'fast'});

// These helpers own methods on instances rather than their prototypes.
const springTarget = new pdg.AnimationSpringTarget();
springTarget.setState({x:0,y:0,velocityX:0,velocityY:0});
springTarget.applyImpulse(1,0);
const springState: pdg.AnimationSpringState = springTarget.update(4,8,0.1);
const contactTarget = new pdg.AnimationContactTarget();
contactTarget.lockWorld(4,8);
contactTarget.release(0.2);
const contactState: pdg.AnimationContactState = contactTarget.getState();

// Rig selectors accept handles without extracting their names or IDs.
declare const rigBone: pdg.Bone;
declare const rigPart: pdg.Part;
sprite.createIK([rigBone, rigPart, 'hand'], pdg.solverFABRIK);
sprite.getBone(rigPart);
sprite.getBone(rigBone);
sprite.findPart(rigBone);
sprite.getPart(rigPart);
rigPart.bindToBone(rigBone).bindToBone(rigPart).bindToBone('hand');
sprite.getAnimationBoneTransform(rigBone);
sprite.setAnimationBoneTransform(rigPart, sprite.getAnimationBoneTransform(rigBone));
sprite.setRigPhysicsRoot(rigPart);
sprite.setRigPhysicsMode(pdg.rigPhysics_Dynamic, rigBone);
sprite.getRigPhysicsMode(rigPart);
sprite.setRigPhysicsDriveSettings({maxForce: 100, maxTorque: 20}, rigBone);
sprite.getRigPhysicsDriveSettings(rigPart);
sprite.addAnimationDrawable(() => null, {bone: rigPart});
rigPart.setDrawingUpdater(() => {}, {bones: [rigBone, rigPart], bounds: new pdg.Rect(-1,-1,1,1)});
sprite.addAnimationModifier(view => { view.rotateLocal(rigPart, 0.1); return undefined; });
// @ts-expect-error implementation transports are not public
pdg._createGear;
// @ts-expect-error implementation transports are not public
rigPart.ik._activate(true);
// @ts-expect-error named records are not rig handles
sprite.getBone({name: 'hand'});

// Joint factories return attribute values; their names omit the Attributes suffix.
const armDefinition: pdg.JointAttributes = pdg.armJoint(new pdg.Point(3, 0));
const hingeDefinition: pdg.JointAttributes = pdg.hingeJoint();
const fixedDefinition: pdg.JointAttributes = pdg.fixedJoint();
if (pdg.chipmunk) {
    const pinDefinition: pdg.JointAttributes = pdg.chipmunk.pinJoint(point, point);
    const motorDefinition: pdg.JointAttributes = pdg.chipmunk.motor(1, 10);
    // @ts-expect-error factory names no longer include Attributes
    pdg.chipmunk.pinJointAttributes(point, point);
}
// @ts-expect-error factory names no longer include Attributes
pdg.armJointAttributes(point);

const physicalRig: pdg.Sprite = sprite.setupRigPhysics(70, 100);
const hasPhysicalRig: boolean = sprite.hasRigPhysics();
sprite.removeRigPhysics(0.5);
pdg.Animated.defineScript('rig-setup').setupRigPhysics(70);
// @ts-expect-error rig lifecycle uses setup/has/remove names
sprite.setupPhysicsFromAnimationRig(70);
// @ts-expect-error rig lifecycle uses setup/has/remove names
sprite.isAnimationPhysicsEnabled();
// @ts-expect-error rig lifecycle uses setup/has/remove names
sprite.disableAnimationPhysics();

// Body connections use the unified Joint API.
declare const otherBody: pdg.PhysicsBody;
const bodyJoint: pdg.Joint = rigPart.physics.createJoint(otherBody, pdg.hingeJoint());
const connectionCount: number = rigPart.physics.getJointCount();
const indexedConnection: pdg.Joint = rigPart.physics.getJoint(0);
// @ts-expect-error legacy body entry points are internal
rigPart.physics.createPinJoint;
// @ts-expect-error legacy body entry points are internal
rigPart.physics.createSlideJoint;
// @ts-expect-error legacy body entry points are internal
rigPart.physics.createPivotJoint;
// @ts-expect-error legacy body entry points are internal
rigPart.physics.createGrooveJoint;
// @ts-expect-error legacy body entry points are internal
rigPart.physics.createSpring;
// @ts-expect-error legacy body entry points are internal
rigPart.physics.createRotarySpring;
// @ts-expect-error legacy body entry points are internal
rigPart.physics.createRotaryLimit;
// @ts-expect-error legacy body entry points are internal
rigPart.physics.createRatchet;
// @ts-expect-error legacy body entry points are internal
rigPart.physics.createGear;
// @ts-expect-error legacy body entry points are internal
rigPart.physics.createMotor;
// @ts-expect-error legacy body entry points are internal
rigPart.physics.getConstraintCount;
// @ts-expect-error legacy body entry points are internal
rigPart.physics.getConstraint;

const mechanicalSolution = new pdg.JointIKChain([bodyJoint]).solve({x: 3, y: 2});
// @ts-expect-error geometric IK queries belong to JointIKChain
bodyJoint.solveIK({x: 3, y: 2});

// Common angular tuning is inherited by BoneJointAttributes, with fluent types.
const sharedAngles = new pdg.JointAttributes().setAngleLimits(-1, 1);
const minimumAngle: number | undefined = sharedAngles.getMinimumAngle();
const angleBoundsEnabled: boolean | undefined = sharedAngles.clearAngleLimits().getAngleLimitsEnabled();
new pdg.BoneJointAttributes(hingeDefinition).setAngleLimits(-.2, .3).setTwistChain(1, 4).setBreakTorque(20).clearAngleLimits();

// Common angle methods select the primary pivot without a coordinate argument.
// @ts-expect-error select other pivots through motion attributes
sharedAngles.setAngleLimits(-1, 1, 'pivotB');
// @ts-expect-error angular getters take no coordinate argument
sharedAngles.getMinimumAngle('pivotB');
sharedAngles.setSegmentAttributes('pivotB', new pdg.PivotMotionAttributes().setLimits(-.3, .4));

// Rig terminology covers supporting controls, settings, constants and events.
const rigWarnings: string[] = sprite.getRigPhysicsSetupWarnings();
const rigPhysicsAvailable: boolean = pdg.chipmunk !== undefined;
const rigDriveSettings: pdg.RigPhysicsDriveSettings = {maxForce: 50, maxTorque: 10, frequency: 4, dampingRatio: 1, direction: pdg.rotationDirection_Shortest};
sprite.setRigPhysicsDriveSettings(rigDriveSettings);
sprite.setRigPhysicsRootMode(pdg.rigRoot_Follow);
sprite.onRigPhysicsRecoveryComplete(event => { const mode: number = event.mode; return false; });
// @ts-expect-error rig physics names replace AnimationPhysics spellings
sprite.getAnimationPhysicsSetupWarnings();
// @ts-expect-error mode constants use rigPhysics
pdg.animationPhysics_Dynamic;

// Endpoint motion and diagnostics have one public owner.
rigPart.ik.setLocation(point).moveTo(point, .5).clearTarget(0);
const endpointError: string = rigPart.ik.getError();
const chainPresent: boolean = ikController.isPresent();
ikController.clearTarget(.25);
pdg.Animated.defineScript('reach-right-hand').getPart('right_hand').ik.moveTo(point, .5, pdg.easeInOutQuad);
// @ts-expect-error Part target helpers have moved to part.ik
rigPart.setIKTarget(point);
// @ts-expect-error controller registration is queried with isPresent
ikController.isActive();

if (pdg.chipmunk) {
    const nativeConstraints: pdg.ChipmunkConstraint[] = pdg.chipmunk.getConstraints(bodyJoint);
    nativeConstraints.forEach(constraint => constraint.setErrorBias(.1));
    const nativeSpace: pdg.ChipmunkSpace | null = pdg.chipmunk.getSpace(queryScene.createSpriteLayer());
    nativeSpace?.setCollisionSlop(.1);
}

const scriptedPhysics: pdg.PhysicsScript = pdg.Animated.defineScript('typed-body-commands').getPart('hand').physics;
scriptedPhysics.setMass(2).applyForce(new pdg.Vector(10, 0), .2).andThen().stopAllForces().endScript();
// @ts-expect-error A recorder does not query a future body state
scriptedPhysics.getMass();
// @ts-expect-error Physics script commands return the recorder, not a force ID
const scriptedForceId: number = scriptedPhysics.applyForce(new pdg.Vector(10, 0), .2);
// @ts-expect-error Body topology is edited through live handles
scriptedPhysics.createJoint(bodyJoint.getBodyB(), pdg.hingeJoint());

const standaloneClockedStyle=new pdg.AnimatedAttributes();
queryScene.addAnimated(standaloneClockedStyle).removeAnimated(standaloneClockedStyle);
const layerOwnedTroupe=queryScene.createSpriteLayer().createTroupe();
layerOwnedTroupe.add(standaloneClockedStyle).setLayer(queryScene.createSpriteLayer());
// @ts-expect-error Troupes are layer-factored.
new pdg.Troupe();
// @ts-expect-error Scene owns ordinary animation clocks.
standaloneClockedStyle.animate(.1);
// @ts-expect-error Body stepping is an engine operation.
pdg.NoPhysics.step(.1);
// @ts-expect-error IK endpoints advance with their Part's Scene.
pdg.NoIK.animate(.1);

for(const member of layerOwnedTroupe){const animatedMember: pdg.Animated=member;void animatedMember;}
const directTroupeMember: pdg.Animated | null=layerOwnedTroupe.getNthMember(0);
// @ts-expect-error Rig binding is performed explicitly on members.
layerOwnedTroupe.bindToBone(0);
// @ts-expect-error Rig assembly belongs to individual Sprites.
layerOwnedTroupe.attachRigPhysicsPart(part);

queryScene.setPhysicsSolverBudget(2);
const physicsSolverMilliseconds: number=queryScene.getPhysicsSolverBudget();
void physicsSolverMilliseconds;

const applicationState = {heat: 0};
sprite.registerAnimatedValue('heat', applicationState, 'heat')
    .animateValueTo('heat', 1, .5, pdg.linearTween).andThen()
    .animateValueBy('heat', -.25, .2);
sprite.registerAnimatedValue('other', () => applicationState.heat, value => { applicationState.heat = value; });
sprite.moveBy(0, 20, .4).stagger(.1, {rows: 3, columns: 4, origin: 'center', easing: pdg.easeInQuad});
sprite.createIK([rigBone, rigPart, 'hand'], pdg.solverCCDIK);
// @ts-expect-error property getters must return numeric values
sprite.registerAnimatedValue('bad', () => 'hot', value => {});
// @ts-expect-error stagger origins are named origins or a member index
sprite.stagger(.1, {origin: 'random'});
