# PDG v1.3.0 release notes

PDG 1.3.0 adds a unified joint, IK and rig-physics model, input actions and rebinding,
animated spatial sound, Drawing element animation and polygon morphing,
experimental packed square/hex grids, and runtime-specific TypeScript delivery.
It extends character artwork with twist and viewpoint controls and improves
desktop lifecycle, browser bindings, networking and build tooling.

These notes cover public changes since **v1.2.0** (public tag commit
`9d93b4070bd9df44984ec79c5286d3d420234a7c`), including the subsequent v1.2
browser and macOS fixes. See the [v1.2.0 notes](RELEASE_NOTES_1.2.md) for
features already available in that release.

## General Animation

- **Named numeric properties.** Use `registerAnimatedValue()` to bind an application
  value, then `animateValueTo()` / `animateValueBy()` in the same scripts, sequences,
  batches, conditions and Troupes as engine animation. JavaScript supports object
  properties or getter/setter callbacks; C++ supports borrowed floats or accessors.
  Keep borrowed values alive and unregister bindings before copying or saving
  their owners. Script definitions containing property names remain portable.
- **Configurable stagger.** `stagger(seconds, options)` supports grid dimensions,
  first/last/center/index origins and eased distance distribution. Scalar stagger
  retains member-index timing; successors wait for the final member.
- **Drawing element animation.** `element.animator` exposes a retained
  `ElementController` for appearance, transforms and polygon geometry using the
  existing sequences, scripts, repeats and Scene clocks. `morph()` interpolates
  compatible polygons; `prepareMorph()` prepares correspondence with optional
  landmarks. Prepare geometry once before playback. Part-attached Drawings use
  the owning Scene; register standalone controllers with `scene.addAnimated()`.
  [Element animator reference](javascript/dox/element-controller.dox).

## Sound

- **Independent voices and groups.** Reuse Sound resources through animated
  `SoundEmitter` voices. Hierarchical `SoundGroup` controls provide volume,
  mute, pause and fades. Controls participate in animation chains and recorded
  scripts, with explicit Scene/real clocks and pause policies.
- **Spatial audio.** Scene listeners and emitters attached to Sprites, Parts
  or Particles support distance attenuation, normalized pan and Doppler.
  Duration-preserving pitch controls and portable WAV/MP3/FLAC decoding extend
  playback on supported builds. Linux sound uses OpenAL and FFmpeg; Windows
  uses XAudio2 and browser audio uses a worklet.
- **Playback speed.** `Sound.setPlaybackRate()` and
  `SoundEmitter.setPlaybackRate()` change media speed while preserving pitch.
  Opt in with `setFollowAnimClock(true)` to follow nested animation speed and
  Scene scaling. Seeking and playback ranges stay in original-resource seconds;
  animation-clock tracking is disabled by default.
- **Drawing sound definitions.** Shared Drawings can store reusable sound
  definitions, including rate and clock-follow settings. Sound-free graphical
  builds preserve definitions without playing them. Browser resource handles
  remain valid after playback stops.
- **Seconds and chaining.** Sound timing arguments now use seconds, and playback,
  fades and animated changes return the receiver for chaining. Review the
  [Sound migration table](#sound-migration) before updating existing calls.

## Character animation, joints and physics

- **Part artwork opacity.** Part drawings now inherit alpha from their Bone,
  socket or rig-object attachment, including through parented Parts. This
  multiplies Sprite and artwork opacity, matching Spriter hierarchy behavior.
- **Serializable rig definitions.** Create an `AnimationRig`, define Bones on it,
  and call `sprite.setupRig(rig)` to give each Sprite an independent editable copy.
  `sprite.rig` exposes that definition or `pdg.NoRig`; pose controls remain on
  `sprite.getBone()`. Rig assets preserve skeletons and Joint defaults. Artwork,
  clips, playback, IK and physical state remain on the Sprite. Enabled Spriter
  pose rigs expose read-only definitions that can be exported as native assets.
  Remove rig physics before structural edits and reacquire Bone handles afterward.
- **Shared pose and physical joints.** Rig setup creates shared joints and bone
  Parts. Joint geometry and motion attributes connect pose control, registered IK
  and physical bodies, reducing separate limit definitions and competing APIs.
  Retained Part/Bone references replace public binding internals.
- **Mechanical joints.** Compose alternating slides/pivots, fixed offsets,
  body-local anchors and slots. Factories provide common presets. Creation copies
  definitions; `updateAttributes()` applies atomic tuning patches and
  `resetAttributes()` replaces structure. Inspect attributes through getters.
  Responses include limits, springs, damping, friction, motors, ratchets,
  effort caps and break budgets. Shared angular controls select a primary pivot.
- **Stock Chipmunk composition.** Built-in physical joints compile to stock
  constraints without adding bodies. Hinges, fixed connections and representable
  rails use corresponding constraints; complex paths use endpoint reach/distance
  envelopes and angle bounds. Their internal physical coordinates and force
  balance are approximate even though IK retains authored path geometry.
  Basic remains a separate backend. Explicit custom solver extensions remain
  available. Checked backend access is exposed through `pdg.chipmunk`.
- **Registered IK.** Choose default FABRIK, `solverCCDIK` or a custom solver.
  Builtin CCD respects joint limits and retains solver identity in snapshots.
  Retained chains, endpoint controls, prefix ownership,
  diagnostics and solver callbacks share joint geometry. Animated endpoints and
  fluent joint effects support lag, tremor and seeded imprecision. With physical
  bodies, these desired-motion effects feed drives or joint spring targets and
  participate in configured collider/contact response. IK computes
  desired poses; physical controls apply response rather than teleporting bodies.
- **Rotation gears.** Retained gears couple animated and physical endpoints,
  with checked identity and shared rig integration.
- **Rig lifecycle and time.** Public controls use RigPhysics terminology and
  setup/has/remove lifecycle naming. Scenes own standalone animation clocks,
  and layer-owned Troupes transfer to their Scene. Public per-object animation
  and body stepping has been retired in favor of owner clocks.
- **Animation scripts and groups.** Record body actions and relative selectors;
  Troupes expose curated group actions and typed direct-member iteration.
  Shared command recording no longer depends on a particular playback backend.
- **Directional artwork.** Bone twist and torque-driven chains combine with
  per-Sprite yaw/pitch inputs in cached Part drawing updates. Artwork can select
  directional views or reshape retained geometry. These controls do not infer
  unseen artwork or provide weighted mesh skinning.
- **Lifetime and portability fixes.** Detached Parts can be released safely
  during callbacks; empty Sprite callback cleanup is supported. Browser fixes
  cover retained animation handles, Bone exception translation, gear identity,
  IK callbacks and rig pose records. Joint snapshots preserve accumulated swivel
  turns and 64-bit revisions on wasm32.
- **Rig demo and profiling.** The animation/physics demo is now `rig`. New stage
  instrumentation and joint benchmarks help isolate animation and physics costs.

## Input, cameras and application lifecycle

- Input actions, contexts, rebinding and input-stream replay build on normalized
  input feeds. Replay does not establish deterministic game or physics simulation.
  Replay restores the live context stack when it ends, axis bindings honor their
  selected component, and browser mouse chords report matching button transitions.
  Help-key bindings, browser input callbacks and injected macOS modifier state
  also receive fixes.
- Camera-aware pointer coordinates, view queries and explicit camera-scoped
  picking support overlapping views. Hover is opt-in per layer; consumed events
  propagate through Sprite/layer/Scene routes, with focus/suspension cancellation
  and matching press/release safeguards.
- Applications can defer native quit requests for save/discard decisions, inspect
  graphics focus and request window focus subject to desktop activation policy.
- GLFW fullscreen transitions, minimized-window restoration, default-port
  restoration and initialization-failure recovery receive fixes and tests.

## Experimental grids and procedural content

- Packed 16-bit square and hex layers add sparse chunks, bulk uploads, source
  sheets, scene-time tile animation and callbacks. Scene-owned LayerGroups provide
  ordering, visibility, camera and input controls.
- Tilegrid/hexgrid kits add transition templates, symmetry lookup, autotiling and
  compressed hex-cell persistence. **The modern grid APIs and formats remain
  experimental and unstable.** Tiled import, general collision metadata and native
  grid snapshot/resource restoration are unfinished.
- The [planets kit](../kits/planets/README.md) adds seeded procedural texture
  generation. The [mapview kit](../kits/mapview/README.md) adds an offline vector
  atlas, Mercator/local projection blending, pan/zoom/pinch controls, metric grids
  and a historical London example with a reusable map reader. Bundled geographic
  and historical source data include provenance and public-domain credits.
- A local illustration converter and pose Drawing viewer support layered Drawing
  workflows, native stream round trips and opening artwork in Skrybble. Skrybble
  remains a separate application.
- The experimental [lip-sync kit](../kits/lipsync/README.md) provides four
  configurable mouth styles, three views, phoneme/rest navigation, native audio
  rate controls, transparent character compositing and weighted dissolves.
  Character-owned caches and explicit rig/mouth disposal bound resource lifetimes.
  It ships the IPA reference, CSV mapping and sample-asset provenance. Bundled
  phoneme timing is estimated; exact Kokoro voice/model revisions were not retained.

## TypeScript, graphics and UI

- Complete runtime-specific TypeScript declarations, strict contract checks,
  distribution staging and extended references; cross-platform graphical MVC
  consumers now have recorded validation. Delivery and metadata generation work
  across Windows checkouts and CI without an initialized Node submodule.
  [TypeScript guide](typescript/README.md).
- Retained MVC text layout/reflow and text-editing navigation/selection improve
  message views and controls. Open strokes are tessellated beyond hardware OpenGL
  line-width limits. Drawing stream codecs are exposed to JavaScript where the
  graphical runtime supports them.
- Browser generation and adapters cover grids, input and the expanded rig APIs;
  automated checks report uncaught browser exceptions and handle slow WASM frames
  and Chrome profile cleanup more reliably.

## Networking, dependencies and builds

- Embedded Node.js advances from **24.21.0 to 26.13.1**, with Temporal enabled.
  Reinitialize the pinned submodule and rebuild the runtime and addon. Node
  builds now require Rust/Cargo 1.86+ and Python 3.10–3.15; see the
  [build requirements](../README.md#build-requirements) for platform toolchains.
  Native release CI caches Node/V8 by source revision, platform, toolchain and
  build flags. TypeScript tooling uses matching Node 26 declarations.
- Raw TCP and binary WebSocket connections: `noHandshake` skips PDG version/key
  negotiation and disables datagrams; `noFraming` also bypasses PDG serialization
  and framing, and implies `noHandshake`. C++ and JavaScript clients/servers share
  these options. Raw WebSockets use the standard upgrade without `pdg-net-v1`.
  Raw sends accept binary bytes; TCP delivers arbitrary stream chunks and
  WebSockets preserve binary message boundaries. Existing defaults are unchanged.

- Native WebTransport and C++ WebSockets reuse OpenSSL. Native JSON uses a shared
  nlohmann implementation; unused pugixml is removed from builds and Node packages.
  Patched-source WebTransport cache configuration is repaired.
- Windows Release/Debug dependency, CRT, library-path and native-network archive
  handling are corrected. Tests build selected native executables before CTest
  and discover copied Windows test binaries.
- Linux audio discovery/prerequisites, platform path handling, web release
  linking and sound-enabled/headless test separation receive fixes. Dependency
  warnings and configure/make workflows are cleaned up.

## Performance

- **Animation and physics bookkeeping.** Ordinary setters and body publication
  skip script-channel lookups when there is no script to cancel. Objects without
  registered numeric properties skip callback guards.
- **Pose snapshots and publication.** JavaScript snapshots reuse property keys.
  Pose evaluation reuses parent-ordered Bone controls and world transform scratch
  storage for each thread, removes redundant pose copies, and reads Bone transform
  channels without building temporary field lists.
- **Idle joint effects.** Sprites skip copying and sorting their Part hierarchy
  when no active joint uses jiggle. Live settings and newly created Parts are
  checked on each update.
- **Stroke rendering.** Two-point lines use allocation-free geometry. Longer
  strokes reuse scratch buffers and batch triangle strips, retaining draw order,
  joins, wide-line coverage and antialiasing.

## Compatibility and migration

This release contains **breaking C++ and JavaScript API changes** to **Sound**, **Physics**,
and **Animation**. Animation changes are largely around character animation, Troupes, and
manual animation stepping. Review your use of the API calls below before upgrading.
Rebuild C++ applications, native plugins and the Node addon against the new headers
and libraries.

### General Animation and Drawing

| v1.2 usage | v1.3 replacement |
|---|---|
| Call `animate(seconds)` on Animated objects, Cameras, Bones, Parts, Particles, ParticleEmitters, AnimatedAttributes or Troupes | Let their owning Scene advance them. Register standalone objects with `scene.addAnimated(object)` and unregister with `removeAnimated(object)`. For manual simulation, use `scene.setManual(true)` and `scene.advance(seconds)`. Owned Parts/Bones already advance with their Sprite. MVC `View.animate()` remains the UI entry point. |
| Call `physicsBody.step(seconds)` | Advance its owning Scene with `scene.advance(seconds)`; do not step individual attached bodies. |
| Construct `new pdg.Troupe()` or a C++ `Troupe` directly | Use `layer.createTroupe()`. Attach a restored Troupe to a Scene-owned layer with `troupe.setLayer(layer)` before playback. |
| Put the same object in multiple Troupes, or combine members governed by different Scene clocks | Use one direct Troupe membership per object, with members in the same Scene. `troupe.setLayer(layer)` transfers the group; independently moving a Sprite to another Scene removes its old memberships. |
| Advance live Drawing attributes yourself | Part-attached Drawings automatically register their live animated sources with the Scene. For unattached sources use `scene.addAnimated(attributes)`. A live source can belong to only one Scene clock. |
| `element.setAttributes(attributes)` | `element.resetAttributes(attributes)`. Use `setLiveAttributes(attributes)` when the element should continue following the source. |
| Broadcast every subclass method through Troupe | Use the supported group-action subset. For member-specific configuration, iterate direct members with `getMemberCount()` / `getNthMember(index)` and call the appropriate type. Removed group forwarders are listed below. |

The removed Troupe forwarders are `attachAnimationPhysicsPart`,
`bindToAnimationBinding`, `bindToAnimationSocket`, `bindToBone`,
`clearAnimationPhysicsRoot`, `clearIKLimits`, `clearIKTarget`, `clearViewBounds`,
`cutTo`, `detachAnimationPhysicsPart`, `detachSprite`, `follow`, `lumaFadeTo`,
`matchCutTo`, `matchFadeTo`, `setAnimationPhysicsDriveSettings`,
`setAnimationPhysicsMode`, `setAnimationPhysicsRoot`, `setDeadzone`, `setEmissionRate`,
`setFollowOffset`, `setFrameCollisionMask`, `setIKDriveTarget`, `setIKLimits`,
`setIKTarget`, `setLookAhead`, `setMouseDetectMode`, `setParentPart`,
`setParticleSpeed`, `setParticleTemplate`, `setPixelSnapping`, `setSeed`,
`setSmoothing`, `setSpread`, `setTransform`, `setVelocityInheritance`, `setViewBounds`,
`setViewport`, `setWantsAnimEndEvents`, `setWantsAnimLoopEvents`, `setWantsClickEvents`,
`setWantsCollideWallEvents`, `setWantsMouseOverEvents`, `setWantsOffscreenEvents`,
`setupPhysicsFromAnimationRig`, `stopFollowing`, `transitionTo`, `unbindFromBone`,
`whipPanTo`. Use the current renamed equivalent on each member where applicable.

### Character Animation and rig physics

| v1.2 usage | v1.3 replacement |
|---|---|
| `setupPhysicsFromAnimationRig(totalMass, unitsPerMeter)` | `setupRigPhysics(totalMass, unitsPerMeter)`; customize generated geometry through the bone-named Parts' colliders, bodies and shared Joints. |
| `setupAnimationPhysics(definition)` with explicit body/joint arrays | There is no public definition overload. Use `setupRigPhysics(totalMass, unitsPerMeter)`, then configure generated Parts/Joints; use ordinary Part/body/joint creation and rig membership calls for custom assemblies. |
| `isAnimationPhysicsEnabled()` / `disableAnimationPhysics(recoveryTime, direction)` | `hasRigPhysics()` / `removeRigPhysics(recoveryTime, direction)`. |
| `attachAnimationPhysicsPart`, `detachAnimationPhysicsPart`, `isAnimationPhysicsPartAttached` | `attachRigPhysicsPart`, `detachRigPhysicsPart`, `isRigPhysicsPartAttached`, respectively. |
| `setAnimationPhysicsRoot`, `getAnimationPhysicsRoot`, `clearAnimationPhysicsRoot`, `getAnimationPhysicsSetupWarnings` | `setRigPhysicsRoot`, `getRigPhysicsRoot`, `clearRigPhysicsRoot`, `getRigPhysicsSetupWarnings`, respectively. |
| `setAnimationPhysicsMode`, `getAnimationPhysicsMode`, `setAnimationPhysicsDriveSettings`, `getAnimationPhysicsDriveSettings` | Replace `AnimationPhysics` with `RigPhysics` in each method name. Bone/Part references are also accepted where a bone selector is needed. |
| `supportsAnimationPhysics()` | In JavaScript, check whether `pdg.chipmunk` is available. In C++, select the physics-enabled build using `PDG_USE_CHIPMUNK_PHYSICS`; the old Sprite capability query is no longer public. |
| `onAnimationPhysicsRecoveryComplete`, `action_AnimationPhysicsRecoveryComplete`, `SpriteAnimationPhysicsRecoveryInfo` | `onRigPhysicsRecoveryComplete`, `action_RigPhysicsRecoveryComplete`, `SpriteRigPhysicsRecoveryInfo`. |
| `AnimationPhysicsMode`, `AnimationPhysicsDriveSettings`, `animationPhysics_Kinematic/Dynamic/Driven/Mixed` | `RigPhysicsMode`, `RigPhysicsDriveSettings`, `rigPhysics_Kinematic/Dynamic/Driven/Mixed`. For direct native rig integrations, the `AnimationPhysicsBody`, `AnimationPhysicsJoint`, `AnimationPhysicsDefinition`, `AnimationPhysicsRecovery` and `AnimationPhysicsRig` type names likewise become `RigPhysicsBody`, `RigPhysicsJoint`, `RigPhysicsDefinition`, `RigPhysicsRecovery` and `RigPhysicsRig`; `animationBody_*` / `animationRoot_*` become `rigBody_*` / `rigRoot_*`. |
| `getAnimationBindingNames()` / `getAnimationBindingTransform()` | `getRigObjectNames()` / `getRigObjectTransform()`. JavaScript pose records expose `rigObjects` in place of `bindings`. |
| Part `bindToAnimationBinding`, `getAnimationBindingName`, `bindToAnimationSocket`, `getAnimationSocketName` | `bindToRigObject`, `getRigObjectName`, `bindToSocket`, `getSocketName`. |
| Native `AnimationBindingId`, `AnimationBindingKind`, `AnimationBinding`, `animation_NoBinding`, `animationBinding_*` | `RigObjectId`, `RigObjectKind`, `RigObject`, `rigObject_None`, `rigObject_*`. Replace `getBindingCount`, `findBinding`, `getBinding`, `getBindingLocalTransform`, `setBindingLocalTransform`, `getBindingTransform`, `getWorldBindingTransform` with their `RigObject` equivalents. `AnimationSocket.binding` becomes `rigObject`. |
| Sprite `addAnimationIK`, `setAnimationIKTarget`, `getAnimationIKResult`; `addAnimationFABRIK` / `getAnimationFABRIKResult`; Part `solveIK`, `setIKTarget`, `solveFABRIK`, `setFABRIKTarget`, `getFABRIKResult` | Register the root-to-tip Part/Bone chain once with `sprite.createIK(chain, solver, options)`. Choose `solverFABRIK`, `solverCCDIK` or a callback. Set a persistent target with `controller.setTarget(point, space)` or the endpoint's `part.ik.setLocation(point)` / `moveTo(...)`. Use `controller.solve()` for an explicit solve and `controller.getResult()` for diagnostics; set influence on the controller. |
| Part `clearIKTarget`, `hasIKTarget`, `isIKTargetReached`, `getIKError` | Endpoint `part.ik.clearTarget(recoverySeconds)`, `hasTarget()`, `isTargetReached()`, `getError()`. Use `controller.dispose()` to remove the chain registration. |
| Part `setIKDriveTarget(...)` / `isIKDriven()` | Register the chain, set the endpoint target, and select its physical control with `part.ik.setPhysicsMode(mode, recoverySeconds)`. Configure force/torque/frequency/damping through rig drive settings or the bodies' drive controls; inspect those controls rather than the removed `isIKDriven()` alias. |
| Bone/Part `setIKLimits`, `clearIKLimits`, `hasIKLimits`, `getIKMinAngle`, `getIKMaxAngle` | Obtain `getJoint()`. Apply `joint.updateAttributes(new pdg.JointAttributes().setAngleLimits(min, max))` or `.clearAngleLimits()`; inspect `joint.getAttributes().getAngleLimitsEnabled()`, `getMinimumAngle()` and `getMaximumAngle()`. Limits now belong to the shared joint used by IK and physics. |
| Sprite `addAnimationJiggle`, `getAnimationJiggleOptions`, `setAnimationJiggleSettings`, enable/influence/reset/kick/result/state/remove helpers; Part `setJiggle`, `clearJiggle`, `hasJiggle`, options/settings/enable/influence/reset/kick/result/state/error helpers | Configure secondary motion on `getJoint()`: `setLag`, `setTremor`, `setImprecision`, `setCorrectionRate`, `setJiggleSeed`, `setJiggleEnabled`, `resetJiggle`, or per-coordinate `JointAttributes.setJiggle(JiggleAttributes, coordinate)`. Inspect copied settings with `joint.getAttributes().getJiggle(coordinate)` and joint state/diagnostics. These replace the old controller model, not its numerical tuning one-for-one. Use body impulses for physical kicks and endpoint animation for target motion; old influence fades and velocity/state records have no direct public equivalents. |
| C++ standalone `solveAnimationTwoBoneIK`, `solveAnimationFABRIK`, `solveAnimationJiggle`, `stepJiggleTarget` | Use the public registered IK/joint controls above; pure chain solving uses `solverFABRIK(IKInput)` / `solverCCDIK(IKInput)`. The old procedural functions/configuration types are internal. |
| Record the old Part target aliases in AnimationScript | Select the playback-relative Part and its endpoint: `script.getPart(name).ik.moveTo(...)` in JavaScript, or `script.getPart(name).getIK().moveTo(...)` in C++. Body commands similarly use `.physics` / `getPhysics()`. Update renamed rig and binding commands in stored script definitions. |

See the [registered IK reference](../src/inc/pdg/sys/ik.h) and
[mechanical joint guide](javascript/dox/mechanical-joints.dox) for options and
ownership rules. Registering a chain includes its root and endpoint; the old Part
FABRIK `following` array excluded the receiver. Preserve that distinction when
constructing replacement chains.

### Physical connections and Chipmunk access

| v1.2 usage | v1.3 replacement |
|---|---|
| `body.createPinJoint`, `createPivotJoint`, `createSlideJoint`, `createGrooveJoint`, `createSpring`, `createRotarySpring`, `createRotaryLimit`, `createRatchet`, `createGear`, `createMotor` returning `PhysicsConstraint` | Use `body.createJoint(otherBody, attributes)` returning `Joint`. Compose ordinary connections with `JointAttributes`; for the exact old Chipmunk primitive semantics use the factory mapping below. |
| `body.getConstraintCount()` / `getConstraint(index)` | `body.getJointCount()` / `getJoint(index)`. A logical Joint can contain multiple native constraints. |
| `PhysicsConstraint` state, endpoint, tuning and disconnect calls | Use `Joint.isActive/isBroken/getBodyA/getBodyB/disconnect`; `getState()` / `getDiagnostics()` for motion and loads; `getAttributes()` to inspect copied settings; `updateAttributes()` for tuning and `resetAttributes()` for structural edits. Anchors, slots, collision flags, force/break budgets and coordinate limits belong in attributes. Do not mutate a returned copy and expect the live Joint to change. |
| Read primitive impulse/type/groove values directly from `PhysicsConstraint` | In JavaScript use `pdg.chipmunk.getConstraints(joint)` and inspect the checked native facades. Impulse is per native constraint; logical loads are in Joint diagnostics. Native type checks use primitive predicates rather than a portable `PhysicsConstraint` type enum. |
| `layer.getSpace()` | In JavaScript use `pdg.chipmunk.getSpace(layer)`. Keep backend-specific tuning in this explicit namespace. |

For exact primitive connections, pass the returned attributes to
`body.createJoint(otherBody, attributes)`. In C++, the corresponding factories
are in `pdg::chipmunk` with the same factory names:

| Old body factory | JavaScript attribute factory |
|---|---|
| `createPinJoint` | `pdg.chipmunk.pinJoint(anchorA, anchorB)` |
| `createPivotJoint` | `pdg.chipmunk.pivotJoint(anchorA, anchorB)` |
| `createSlideJoint` | `pdg.chipmunk.slideJoint(anchorA, anchorB, minimum, maximum)` |
| `createGrooveJoint` | `pdg.chipmunk.grooveJoint(start, end, anchorB)` |
| `createSpring` | `pdg.chipmunk.springJoint(anchorA, anchorB, rest, stiffness, damping)` |
| `createRotarySpring` | `pdg.chipmunk.rotarySpring(restAngle, stiffness, damping)` |
| `createRotaryLimit` | `pdg.chipmunk.rotaryLimit(minimumAngle, maximumAngle)` |
| `createRatchet` | `pdg.chipmunk.ratchet(step, phase)` |
| `createGear` | `pdg.chipmunk.gear(ratio, phase)` |
| `createMotor` | `pdg.chipmunk.motor(speed, torque)` |

### Sound migration

| v1.2 usage | v1.3 replacement |
|---|---|
| Millisecond durations/positions in `fadeIn`, `fadeOut`, `changeVolume`, `changePitch`, `changeOffsetX`, `skip`, `skipTo`, and the `from`/`length` arguments of `play` | Pass seconds. For example, `fadeOut(500)` becomes `fadeOut(0.5)` and `skipTo(1500)` becomes `skipTo(1.5)`. Preserve `play`'s `length = -1` sentinel. There is no automatic unit detection. |
| Platform-dependent pixel balance with `setOffsetX` / `changeOffsetX` | Use normalized `setPan(-1…1)` / `changePan(...)` for portable balance. If retaining pixel offsets, configure their center-to-edge span with `setPanSpanPixels(...)`; an absent viewport requires an explicit span. |
| C++ Sound overrides returning `void` for playback, pause/resume, fades and animated changes | Update them to return `Sound&`: `play`, `start`, `stop`, `pause`, `resume`, `changePitch`, `changeOffsetX`, `fadeIn`, `fadeOut`, `changeVolume`. For a custom backend, also implement the new pure virtual `setPan(float)`, `applyOutputGain(float)` and `createVoiceCopy()` hooks, and change `skip` / `skipTo` arguments to `double` seconds. |
| Assume all playback follows one pause policy | Nonlooping `Sound.play()` continues through Scene pause by default; `start()`, looping and animated playback follow Scene pause. Set `setPausePolicy(...)` explicitly when another behavior is required. |

### Saved artwork and scripts

New Drawing records use version 6 for sound elements. The reader accepts versions
4, 5 and 6; older runtimes cannot read version 6. Re-export generated artwork for
older consumers when necessary. Update renamed rig, IK, joint and attribute
commands in saved animation script definitions. Runtime callbacks and native
handles are not portable asset definitions; experimental grid formats remain
subject to change.
