// Custom adapters only. Routine registrations come from source metadata.

// @pdg-custom Sound
#ifndef PDG_NO_SOUND
.function("_getNativeIdentity", optional_override([](const Sound& s) { return reinterpret_cast<uintptr_t>(&s); }))
.function("_addNativeEventBridge", optional_override([](Sound& s,long type,const val& object) { emscriptenEventEmitterAddBridge(s,type,object); }))
#endif
// @pdg-end-custom

// @pdg-custom SoundGroup
#ifndef PDG_NO_SOUND
.function("_getNativeIdentity", optional_override([](const SoundGroup& s) { return reinterpret_cast<uintptr_t>(&s); }))
.function("_addNativeEventBridge", optional_override([](SoundGroup& s,long type,const val& object) { emscriptenEventEmitterAddBridge(s,type,object); }))
#endif
// @pdg-end-custom

// @pdg-custom SoundEmitter
#ifndef PDG_NO_SOUND
.function("_getNativeIdentity", optional_override([](const SoundEmitter& s) { return reinterpret_cast<uintptr_t>(&s); }))
.function("_addNativeEventBridge", optional_override([](SoundEmitter& s,long type,const val& object) { emscriptenEventEmitterAddBridge(s,type,object); }))
#endif
// @pdg-end-custom

// @pdg-custom Serializer
.function("_syncSnapshotObjects", optional_override([](Serializer& self,val values,bool sizing) {
    std::vector<const ISerializable*> pointers;
    for(unsigned i=0;i<values["length"].as<unsigned>();++i) pointers.push_back(browserSnapshotPointer(values[i]));
    self.snapshotInstances(std::move(pointers),sizing);
}))
.function("_snapshotObjects", optional_override([](Serializer& self,bool sizing) {
    val result=val::array(); for(auto* object:self.snapshotInstances(sizing)) result.call<void>("push",browserSnapshotObject(object)); return result;
}))
.function("_measureObjectBody", emscripten::optional_override([](pdg::Serializer& self, emscripten::val measure) {
return self.measureObjectBody([&] { return measure().as<uint32>(); });
}))
// @pdg-end-custom

// @pdg-custom Animated
.function("getSerializedSize", emscripten::optional_override([](const pdg::AnimatedBase& owner,pdg::Serializer& serializer) { return pdg::browserPartCall([&] { return owner.getSerializedSize(&serializer); }); }))
.function("serialize", emscripten::optional_override([](const pdg::AnimatedBase& owner,pdg::Serializer& serializer) { pdg::browserPartCall([&] { owner.serialize(&serializer); }); }))
.function("deserialize", emscripten::optional_override([](pdg::AnimatedBase& owner,pdg::Deserializer& deserializer) { pdg::browserPartCall([&] { owner.deserialize(&deserializer); }); }))

// @pdg-end-custom

// @pdg-custom Sprite
.function("_readRig",&pdg::browserSpriteReadRig)
#ifdef PDG_SPRITER_SUPPORT
#endif
.smart_ptr_constructor("SpriteHandle", &pdg::browserNewSprite)
.function("_readCollider", emscripten::optional_override([](pdg::Sprite& p) { return pdg::browserPartCall([&] { return pdg::browserRetain(&static_cast<pdg::Collider&>(p.collider)); }); }))
.function("_readPhysics", emscripten::optional_override([](pdg::Sprite& s) { return pdg::browserPartCall([&] { return pdg::browserRetain(&static_cast<pdg::PhysicsBody&>(s.physics)); }); }))
.function("getPartNames", emscripten::optional_override([](const pdg::Sprite& s) { return pdg::browserPartCall([&] { return pdg::browserPartNames(s); }); }))
.function("getSerializedSize", emscripten::optional_override([](pdg::Sprite& s, pdg::Serializer& ser) { return pdg::browserPartCall([&] { return s.getSerializedSize(&ser); }); }))
.function("serialize", emscripten::optional_override([](pdg::Sprite& s, pdg::Serializer& ser) { return pdg::browserPartCall([&] { s.serialize(&ser); }); }))
.function("deserialize", emscripten::optional_override([](pdg::Sprite& s, pdg::Deserializer& des) { return pdg::browserPartCall([&] { s.deserialize(&des); }); }))

.function("_getNativeIdentity", emscripten::optional_override([](const pdg::Sprite& sprite){return reinterpret_cast<uintptr_t>(&sprite);}))

#ifdef PDG_SPRITER_SUPPORT
.function("isSpriterSprite", &pdg::Sprite::isSpriterSprite)
#endif
#ifdef PDG_SPRITER_SUPPORT
.function("getAttachedSprite", emscripten::optional_override([](const pdg::Sprite& sprite, const std::string& name) { return pdg::browserRetain(pdg::emscriptenSpriteGetAttachedSprite(sprite,name)); }))
#endif
.function("_editProceduralBone", &pdg::browserSpriteEditProceduralBone)
.function("_createIK", &pdg::browserCreateIK)
.function("_getIKControllerCount", &pdg::browserIKCount)
.function("_getIKController", &pdg::browserIKAt)
// @pdg-end-custom

// @pdg-custom SpriteLayer
.function("_getNativeIdentity", emscripten::optional_override([](const pdg::SpriteLayer& layer){return reinterpret_cast<uintptr_t>(&layer);}))

#ifdef PDG_SPRITER_SUPPORT
.function("_createSpriteFromSpriterFile", emscripten::optional_override([](pdg::SpriteLayer& layer, const std::string& path, const std::string& entity) { return pdg::browserRetain(pdg::emscriptenLayerCreateSpriteFromFile(layer,path,entity)); }))
#endif
#ifdef PDG_SPRITER_SUPPORT
.function("createSpriteFromSpriterEntity", emscripten::optional_override([](pdg::SpriteLayer& layer, const std::string& entity) { return pdg::browserRetain(pdg::emscriptenLayerCreateSpriteFromEntity(layer,entity)); }))
#endif
// @pdg-end-custom

// @pdg-custom Image
.class_function("_createImageFromOffscreenPort", &pdg::Image::createImageFromOffscreenPort, emscripten::allow_raw_pointers())
.function("getSerializedSize", emscripten::optional_override([](const pdg::Image& self, pdg::Serializer& writer) { return self.getSerializedSize(&writer); }))
.function("serialize", emscripten::optional_override([](const pdg::Image& self, pdg::Serializer& writer) { self.serialize(&writer); }))
.function("deserialize", emscripten::optional_override([](pdg::Image& self, pdg::Deserializer& reader) { self.deserialize(&reader); }))
.function("_getImageBounds", emscripten::select_overload<pdg::Rect()>(&pdg::Image::getImageBounds))
// @pdg-end-custom

// @pdg-custom AnimatedAttributes
.function("_attributes", &pdg::emscriptenAnimatedAttributesBase, emscripten::return_value_policy::reference())
// @pdg-end-custom

// @pdg-custom Port
// @pdg-end-custom

// @pdg-custom pdg
emscripten::function("_prepareMorph", &pdg::emscriptenPrepareMorph);
emscripten::function("_createElementControllerSnapshot", optional_override([]{return pdg::browserRetain(static_cast<pdg::ElementController*>(pdg::ElementController::CreateInstance()));}));
emscripten::function("_initialize", &pdg::emscriptenInit);
emscripten::function("_isQuitting", &pdg::emscriptenIsQuitting);
emscripten::function("_createSpriteLayerForPort", &pdg::emscriptenCreateSpriteLayerForPort, emscripten::allow_raw_pointers());
emscripten::function("cleanupSpriteLayer", &pdg::cleanupLayer, emscripten::allow_raw_pointers());
emscripten::function("_createTileLayerForPort", &pdg::emscriptenCreateTileLayerForPort, emscripten::allow_raw_pointers());
emscripten::function("_createSnapshotImage", &pdg::emscriptenCreateSnapshotImage, emscripten::allow_raw_pointers());
// @pdg-end-custom

// Specialized methods and lifecycle support for generated retained classes.

// @pdg-custom Camera
.function("_getNativeIdentity", optional_override([](const Camera& c) { return reinterpret_cast<uintptr_t>(&c); }))
.function("_addNativeEventBridge", optional_override([](Camera& c,long type,const val& emitter) { emscriptenEventEmitterAddBridge(c,type,emitter); }))
.function("getMyClassTag", &Camera::getMyClassTag)
.function("getSerializedSize", optional_override([](const Camera& c,Serializer& s) { return browserPartCall([&] { return c.getSerializedSize(&s); }); }))
.function("serialize", optional_override([](const Camera& c,Serializer& s) { browserPartCall([&] { c.serialize(&s); }); }))
.function("deserialize", optional_override([](Camera& c,Deserializer& s) { browserPartCall([&] { c.deserialize(&s); }); }))

.function("_matchCutTo",optional_override([](Camera& c,std::shared_ptr<Camera> destination,Sprite& source,Sprite& target,int mode,double approach,double settle,bool restore,int approachEasing,int settleEasing) {
            browserPartCall([&]{if(!destination)throw std::invalid_argument("Expected destination Camera");CameraMatchOptions options;
                options.matchSource=&source;options.matchTarget=&target;options.mode=static_cast<CameraMatchMode>(mode);options.approachSeconds=approach;options.settleSeconds=settle;
                options.settleReturnsCamera=restore;options.approachEasing=easingIdToFunc(approachEasing);options.settleEasing=easingIdToFunc(settleEasing);c.matchCutTo(*destination,options);});
        }))

.function("_matchFadeTo",optional_override([](Camera& c,std::shared_ptr<Camera> destination,Sprite& source,Sprite& target,int mode,double approach,double settle,bool restore,int approachEasing,int settleEasing,double fade,int fadeEasing) {
            browserPartCall([&]{if(!destination)throw std::invalid_argument("Expected destination Camera");CameraMatchOptions options;
                options.matchSource=&source;options.matchTarget=&target;options.mode=static_cast<CameraMatchMode>(mode);options.approachSeconds=approach;options.settleSeconds=settle;
                options.settleReturnsCamera=restore;options.approachEasing=easingIdToFunc(approachEasing);options.settleEasing=easingIdToFunc(settleEasing);options.fadeSeconds=fade;options.fadeEasing=easingIdToFunc(fadeEasing);c.matchFadeTo(*destination,options);});
        }))

.function("_cameraStopIt",optional_override([](Camera& c){browserPartCall([&]{c.stopIt();});}))
.function("_cameraRestartIt",optional_override([](Camera& c){browserPartCall([&]{c.restartIt();});}))
// @pdg-end-custom

// @pdg-custom Part
.function("_readIK", optional_override([](Part& p){return browserPartCall([&]{return browserRetain(&static_cast<pdg::IKTarget&>(p.ik));});}))

.function("_getNativeIdentity", emscripten::optional_override([](const Part& p) { return pdg::browserPartCall([&] { return reinterpret_cast<uintptr_t>(&p); }); }))

.function("_getTransform", emscripten::optional_override([](const Part& p, int space) { return pdg::browserPartCall([&] { return p.getTransform(space); }); }))


.function("_readCollider", emscripten::optional_override([](pdg::Part& p) { return pdg::browserPartCall([&] { return pdg::browserRetain(&static_cast<pdg::Collider&>(p.collider)); }); }))

.function("_readPhysics", emscripten::optional_override([](Part& p) { return pdg::browserPartCall([&] { return browserRetain(&static_cast<PhysicsBody&>(p.physics)); }); }))
.function("_setIKTargetSimple", &pdg::browserPartIKTarget)
// @pdg-end-custom

// @pdg-custom Collider
.function("_getNativeIdentity", optional_override([](const Collider& p) { return reinterpret_cast<uintptr_t>(&p); }))
.function("getId", optional_override([](const Collider& p) { return double(p.getId()); }))

.function("_addCircle", optional_override([](Collider& p, double radius, const Point& center) { return browserPartCall([&] { return p.addCircle(radius,center); }); }))
.function("_getCapsuleStart", optional_override([](Collider& p, uint32_t id) { return browserPartCall([&] { return p.getCapsuleStart(id); }); }))
.function("_getCapsuleEnd", optional_override([](Collider& p, uint32_t id) { return browserPartCall([&] { return p.getCapsuleEnd(id); }); }))
.function("_getCapsuleRadius", optional_override([](Collider& p, uint32_t id) { return browserPartCall([&] { return p.getCapsuleRadius(id); }); }))
.function("_removeShape", optional_override([](Collider& p, uint32_t id) { return browserPartCall([&] { return p.removeShape(id); }); }))
.function("_getShapeId", optional_override([](Collider& p, uint32_t index) { return browserPartCall([&] { return p.getShapeId(index); }); }))
.function("_addPolygon", optional_override([](Collider& p, emscripten::val vertices) { return browserPartCall([&] { const unsigned count=vertices["length"].as<unsigned>(); if(count<3||count>4096)throw std::invalid_argument("Expected 3 to 4096 vertices");
            std::vector<Point> points;for(unsigned i=0;i<count;++i)points.push_back(vertices[i].as<Point>());return p.addPolygon(points); }); }))
.function("_setPolygon", optional_override([](Collider& p, emscripten::val vertices) { return browserPartCall([&] { const unsigned count=vertices["length"].as<unsigned>(); if(count<3||count>4096)throw std::invalid_argument("Expected 3 to 4096 vertices");
            std::vector<Point> points;for(unsigned i=0;i<count;++i)points.push_back(vertices[i].as<Point>());p.setPolygon(points); }); }))
.function("_isSourceShape", optional_override([](Collider& p, uint32_t id) { return browserPartCall([&] { return p.isSourceShape(id); }); }))
.function("_getShapeName", optional_override([](Collider& p, uint32_t id) { return browserPartCall([&] { return p.getShapeName(id); }); }))
.function("_getShapeType", optional_override([](Collider& p, uint32_t id) { return browserPartCall([&] { return p.getShapeType(id); }); }))
.function("_getCircleRadius", optional_override([](Collider& p, uint32_t id) { return browserPartCall([&] { return p.getCircleRadius(id); }); }))
.function("_setContactHandler", optional_override([](Collider& p, emscripten::val callback) {
            return browserPartCall([&] {
                if(callback.isNull()) {p.setContactHandler({});return;}
                if(callback.typeOf().as<std::string>()!="function")throw std::invalid_argument("Expected a callback or null");
                p.setContactHandler([callback](const ColliderContact& c) {
                    auto event=emscripten::val::object();event.set("collider",browserRetain(c.collider));event.set("other",browserRetain(c.other));
                    event.set("shape",c.shape);event.set("otherShape",c.otherShape);event.set("phase",c.phase);
                    event.set("point",c.point);event.set("normal",c.normal);event.set("impulse",c.impulse);
                    event.set("penetration",c.penetration);event.set("sensor",c.sensor);callback(event);
                });
            });
        }))
.function("_setCollisionFilter", optional_override([](Collider& p, emscripten::val callback) {
            return browserPartCall([&] {
                if(callback.isNull()) {p.setCollisionFilter({});return;}
                if(callback.typeOf().as<std::string>()!="function")throw std::invalid_argument("Expected a callback or null");
                p.setCollisionFilter([callback](const Collider& a,const Collider& b) {
                    auto result=callback(browserRetain(const_cast<Collider*>(&a)),browserRetain(const_cast<Collider*>(&b)));
                    if(result.typeOf().as<std::string>()!="boolean")throw std::invalid_argument("Collision filter must return a boolean");
                    return result.as<bool>();
                });
            });
        }))
.function("_setImageMask", optional_override([](Collider& p, Image* image,const Rect& bounds,int threshold) { return browserPartCall([&] { if(!image)throw std::invalid_argument("Expected an Image");p.setImageMask(*image,bounds,threshold); }); }),allow_raw_pointers())
.function("_addImageMask", optional_override([](Collider& p, Image* image,const Rect& bounds,int threshold) { return browserPartCall([&] { if(!image)throw std::invalid_argument("Expected an Image");return p.addImageMask(*image,bounds,threshold); }); }),allow_raw_pointers())
// @pdg-end-custom

// @pdg-custom PhysicsBody
.function("getState", &PhysicsBody::getState)
.function("getDriveState", &PhysicsBody::getDriveState)

.function("_getNativeIdentity", emscripten::optional_override([](const PhysicsBody& p) { return pdg::browserPartCall([&] { return reinterpret_cast<uintptr_t>(&p); }); }))
.function("_setVelocity", emscripten::optional_override([](PhysicsBody& p, const Vector& v) { return pdg::browserPartCall([&] { p.setVelocity(v); }); }))
.function("_applyImpulse", emscripten::optional_override([](PhysicsBody& p, const Vector& v) { return pdg::browserPartCall([&] { p.applyImpulse(v); }); }))
.function("_applyImpulseAt", emscripten::optional_override([](PhysicsBody& p, const Vector& v, const Point& at) { return pdg::browserPartCall([&] { p.applyImpulse(v,at); }); }))
.function("_applyForce", emscripten::optional_override([](PhysicsBody& p, const Vector& v, double seconds, double delay) { return pdg::browserPartCall([&] { return p.applyForce(v,seconds,delay); }); }))
.function("_applyForceAt", emscripten::optional_override([](PhysicsBody& p, const Vector& v, double seconds, double delay, const Point& at) { return pdg::browserPartCall([&] { return p.applyForce(v,at,seconds,delay); }); }))
.function("_applyTorque", emscripten::optional_override([](PhysicsBody& p, double torque, double seconds, double delay) { return pdg::browserPartCall([&] { return p.applyTorque(torque,seconds,delay); }); }))
.function("removeForce", emscripten::optional_override([](PhysicsBody& p, uint32_t id) { return pdg::browserPartCall([&] { return p.removeForce(id); }); }))


.function("_createJoint", &pdg::browserCreateJoint)
// @pdg-end-custom


// @pdg-custom Particle
.function("_getNativeIdentity", optional_override([](const Particle& p) { return reinterpret_cast<uintptr_t>(&p); }))
.function("_addNativeEventBridge", optional_override([](Particle& p,long type,const val& self) { emscriptenEventEmitterAddBridge(p,type,self); }))
.function("_readPhysics", optional_override([](Particle& p) { return browserPartCall([&] { return browserRetain(&static_cast<PhysicsBody&>(p.physics)); }); }))
.function("_readCollider", optional_override([](Particle& p) { return browserPartCall([&] { return browserRetain(&static_cast<Collider&>(p.collider)); }); }))
// @pdg-end-custom

// @pdg-custom ParticleEmitter
.function("_getNativeIdentity", optional_override([](const ParticleEmitter& p) { return reinterpret_cast<uintptr_t>(&p); }))

.function("_setParticleSpeed", optional_override([](ParticleEmitter& p,double lo,double hi) { browserPartCall([&] { p.setParticleSpeed(lo,hi); }); }))
.function("_emit", optional_override([](ParticleEmitter& p,uint32_t count) { return browserPartCall([&] { return p.emit(count); }); }))
// @pdg-end-custom

// @pdg-custom Deserializer
.function("_syncSnapshotObjects", optional_override([](Deserializer& self,val values) {
    std::vector<ISerializable*> pointers;
    for(unsigned i=0;i<values["length"].as<unsigned>();++i) pointers.push_back(browserSnapshotPointer(values[i]));
    self.snapshotInstances(std::move(pointers));
}))
.function("_snapshotObjects", optional_override([](Deserializer& self) {
    val result=val::array(); for(auto* object:self.snapshotInstances()) result.call<void>("push",browserSnapshotObject(object)); return result;
}))
// @pdg-end-custom

// @pdg-custom Scene
.function("_getNativeIdentity", optional_override([](const Scene& s) { return reinterpret_cast<uintptr_t>(&s); }))
.function("_addNativeEventBridge", optional_override([](Scene& s,long type,const val& emitter) { emscriptenEventEmitterAddBridge(s,type,emitter); }))
// @pdg-end-custom

// @pdg-custom Joint
#ifdef PDG_USE_CHIPMUNK_PHYSICS
.function("_getChipmunkConstraint", optional_override([](const Joint& joint,unsigned index){return static_cast<CpConstraint*>(joint.nativeChipmunkConstraint(index));}), allow_raw_pointers())
#else
.function("_getChipmunkConstraint", optional_override([](const Joint&,unsigned){return emscripten::val::null();}))
#endif
.function("_getNativeIdentity", optional_override([](const Joint& joint){return reinterpret_cast<uintptr_t>(&joint);}))
.function("_command", &pdg::browserJointCommand)
.function("_response", &pdg::browserJointResponse)
.function("_break", &pdg::browserJointBreakHandler)
// @pdg-end-custom

// @pdg-custom Bone
// @pdg-end-custom

// @pdg-custom Gear
.function("_getNativeIdentity", optional_override([](const Gear& gear){return reinterpret_cast<uintptr_t>(&gear);}))
.function("_control", &pdg::browserGearControl)
// @pdg-end-custom

// @pdg-custom IKController
.function("_getNativeIdentity", optional_override([](const IKController& controller){return reinterpret_cast<uintptr_t>(&controller);}))
.function("_control", &pdg::browserIKControl)
// @pdg-end-custom

// @pdg-custom IKTarget
.function("_getNativeIdentity", optional_override([](const pdg::IKTarget& target){return reinterpret_cast<uintptr_t>(&target);}))
// @pdg-end-custom

// @pdg-custom CpConstraint
.function("getType", optional_override([](const CpConstraint& constraint){
    auto* value=&constraint;
    if(cpConstraintIsPinJoint(value))return std::string("PinJoint");
    if(cpConstraintIsSlideJoint(value))return std::string("SlideJoint");
    if(cpConstraintIsPivotJoint(value))return std::string("PivotJoint");
    if(cpConstraintIsGrooveJoint(value))return std::string("GrooveJoint");
    if(cpConstraintIsDampedSpring(value))return std::string("SpringJoint");
    if(cpConstraintIsDampedRotarySpring(value))return std::string("RotarySpring");
    if(cpConstraintIsRotaryLimitJoint(value))return std::string("RotaryLimit");
    if(cpConstraintIsRatchetJoint(value))return std::string("Ratchet");
    if(cpConstraintIsGearJoint(value))return std::string("Gear");
    if(cpConstraintIsSimpleMotor(value))return std::string("Motor");
    return std::string("MechanicalJoint");
}))
// @pdg-end-custom

// @pdg-custom AnimationScript
.function("_recordPhysics", optional_override([](AnimationScript& script,double operation,const emscripten::val& values){
    pdg::browserPartCall([&]{if(!std::isfinite(operation)||operation!=std::floor(operation)||operation<0||operation>100)throw std::invalid_argument("Invalid physics operation");script.recordPhysicsCommand(int(operation),pdg::browserJointValues(values));});
}))
// @pdg-end-custom

// @pdg-custom AnimationRig
.function("_getNativeIdentity",emscripten::optional_override([](const AnimationRig& rig){return reinterpret_cast<uintptr_t>(&rig);}))
.function("_editBone",&pdg::browserRigEditBone,emscripten::return_value_policy::reference())
// @pdg-end-custom

// @pdg-custom ElementController
.function("_attributes", optional_override([](ElementController& self){return static_cast<Attributes*>(&self);}), emscripten::return_value_policy::reference())
// @pdg-end-custom
