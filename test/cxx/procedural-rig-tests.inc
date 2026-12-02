void proceduralRigRoundTrip(){
    using namespace pdg;
    Sprite sprite;sprite.createRig();
    expect(sprite.hasProceduralRig(),"Empty procedural rig exists");
    auto* root=sprite.createBone("root",nullptr,{},20);root->addRef();
    AnimationTransform local;local.x=20;
    sprite.createBone("elbow",root,local,15);
    expect(!root->isAttached(),"Topology edits invalidate retained Bone handles");root->release();
    local.x=15;sprite.createBone("hand",sprite.getBone("elbow"),local,0);
    expect(sprite.getAnimationBoneNames().size()==3,"Native bone inventory");
    auto* joint=sprite.getBone("elbow")->getJoint();expect(joint!=nullptr,"Bone exposes shared Joint");
    joint->updateAttributes(JointAttributes().setAngleLimits(-1,1));
    auto* artwork=sprite.createPart("sleeve");artwork->bindToBone(sprite.getBone("elbow"));

#ifndef PDG_NO_GUI
    auto drawing=std::shared_ptr<Drawing>(Drawing::create());drawing->addPolygon(pdg::Polygon(std::vector<pdg::Point>{pdg::Point(0,0),pdg::Point(8,0),pdg::Point(0,4)}),Attributes());artwork->setDrawing(*drawing);
#endif
    sprite.getBone("root")->rotateTo(.6,1,linearTween);step(sprite,100);
    near(sprite.getAnimationBoneTransform("root").rotation,.06,"Native Bone schedules advance");
    Serializer writer;writer.setSendTags(false);auto expected=sprite.getSerializedSize(&writer);sprite.serialize(&writer);
    expect(writer.getDataSize()==expected,"Native rig snapshot size matches bytes");
    auto reader=snapshotReader(writer);Sprite restored;restored.deserialize(reader.get());
    expect(restored.getAnimationRig()->getRevision()==sprite.getAnimationRig()->getRevision(),"Native rig revision restored");
    expect(restored.hasProceduralRig(),"Native rig source restored without Spriter");
    expect(restored.findPart("sleeve")->getBoneId()==restored.getBone("elbow")->getId(),"Artwork binding restored");
    expect(restored.getBone("elbow")->getJoint()!=nullptr,"Shared Joint restored");
    near(*restored.getBone("elbow")->getJoint()->getAttributes().getMinimumAngle(),-1,"Joint tuning restored");
    step(sprite,100);step(restored,100);
    near(restored.getAnimationBoneTransform("root").rotation,sprite.getAnimationBoneTransform("root").rotation,"Bone schedule resumes after snapshot");
    auto* asset=sprite.createRigAsset();
    near(asset->getAnimationBoneTransform("root").rotation,0,"Asset uses reference pose");

#ifndef PDG_NO_GUI
    expect(asset->findPart("sleeve")->hasContent(),"Asset retains artwork");
#endif
    expect(!asset->hasRigPhysics(),"Asset excludes live physical rig");
    asset->release();
    bool failed=false;try{sprite.setBoneDefinition("root",sprite.getBone("hand"),{},20);}catch(const std::invalid_argument&){failed=true;}
    expect(failed && sprite.getAnimationBoneNames().size()==3,"Cyclic edits rejected without losing rig");
    sprite.removeBone("elbow",true);expect(sprite.getAnimationBoneNames().size()==1,"Subtree removal rebuilds native skeleton");
    expect(sprite.findPart("sleeve")!=nullptr,"Topology edit retains artwork Parts");
}

void proceduralRigPhysicsRoundTrip(){
#ifdef PDG_USE_CHIPMUNK_PHYSICS
    using namespace pdg;
    auto* manager=SpriteManager::getSingletonInstance();auto* layer=SpriteManager::createSpriteLayer();manager->addLayer(layer);
    layer->setUseChipmunkPhysics(true);layer->setGravity(0);layer->setSerializationFlags(ser_Full);
    auto* source=layer->createSprite();source->createRig();source->createBone("root",nullptr,{},20);
    AnimationTransform local;local.x=20;source->createBone("tip",source->getBone("root"),local,10);
    source->setupRigPhysics(3);expect(source->hasRigPhysics(),"Native rig creates physical assembly");
    bool failed=false;try{source->createBone("forbidden");}catch(const std::logic_error&){failed=true;}expect(failed,"Physical topology edits rejected");
    source->findPart("tip")->physics.applyImpulse(Vector(0,1));manager->stepRigPhysics(10);
    Serializer writer;writer.setSendTags(false);source->serialize(&writer);auto reader=snapshotReader(writer);
    auto* restored=layer->createSprite();restored->deserialize(reader.get());
    expect(restored->hasRigPhysics(),"Native physical rig restores without Spriter");
    expect(restored->findPart("tip")->physics.isPresent(),"Mapped native body restored");
    expect(restored->getBone("tip")->getJoint()->isActive(),"Mapped native Joint active after restore");
    auto* asset=source->createRigAsset();expect(!asset->hasRigPhysics(),"Physical source exports a reference asset");asset->release();
    source->removeRigPhysics(0);source->createBone("extra");expect(source->getBone("extra")->isAttached(),"Editing resumes after physical teardown");
    cleanupLayer(layer);
#endif
}

void animationRigAssetRoundTrip(){
    using namespace pdg;
    Sprite a,b;expect(a.rig==AnimationRig::NoRig,"Sprite starts at NoRig");
    AnimationRig asset;asset.createBone("root",{}, {},20);AnimationTransform t;t.x=20;t.alpha=.5;asset.createBone("tip","root",t,10);
    a.setupRig(asset);b.setupRig(asset);expect(&a.getRig()!=&b.getRig(),"Sprite rig associations have independent identities");
    auto* art=a.createPart("sleeve");art->bindToBone(a.getBone("tip"));
    a.getBone("tip")->getJoint()->updateAttributes(JointAttributes().setAngleLimits(-.8,.9));
    auto* view=&a.getRig();view->addRef();view->createBone("extra","root",{},4);
    expect(b.rig->getBoneCount()==2&&asset.getBoneCount()==2,"Editing one rig leaves asset and other Sprite unchanged");
    expect(art->getBoneId()==a.getBone("tip")->getId(),"Rig edit preserves artwork binding");
    a.getBone("root")->rotateTo(.5);expect(b.getBone("root")->getRotation()==0,"Bone controls remain per Sprite");
    Serializer writer;writer.setSendTags(false);const auto bytes=writer.sizeof_obj(&a.getRig());writer.serialize_obj(&a.getRig());expect(writer.getDataSize()==bytes,"Rig serialized size matches output");
    auto reader=snapshotReader(writer);auto* loaded=dynamic_cast<AnimationRig*>(reader->deserialize_obj());expect(loaded&&loaded->isPresent()&&!loaded->isAttached(),"Rig object decodes detached");
    Sprite c;c.setupRig(*loaded);near(c.getBone("tip")->getJoint()->getAttributes().getMinimumAngle().value(),-.8,"Rig asset preserves Joint defaults");
    near(c.getAnimationBoneTransform("root").rotation,0,"Rig asset excludes runtime pose");loaded->release();
    a.removeRig();expect(a.rig==AnimationRig::NoRig&&!view->isAttached(),"Removal detaches retained rig handles");view->createBone("detached",{}, {},2);expect(a.rig==AnimationRig::NoRig,"Detached edits do not resurrect owner");view->release();
    bool rejected=false;try{AnimationRig::NoRig.createBone("bad");}catch(...){rejected=true;}expect(rejected,"NoRig cannot be edited");
}
