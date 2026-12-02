// Native definitions precede Part bindings; Bone controls follow the Part graph.
static uint32 nativeRigRecord(const Sprite& s,ISerializer* writer,bool emit){
    SnapshotWriter out(writer,emit);
    if(!out.flag(s.hasProceduralRig()))return out.size();
    if(s.mAnimationPipeline && !s.mAnimationPipeline->mEntries.empty())
        throw std::runtime_error("Cannot save procedural pose modifier callbacks");
    const auto& asset=s.getRig();
    uint32 definitionBytes=0;if(emit)asset.serialize(writer);else definitionBytes=asset.getSerializedSize(writer);
    auto transform=[&](const AnimationTransform& t){for(double x:{t.x,t.y,t.rotation,t.scaleX,t.scaleY,t.alpha})out.real(x);};
    const auto& overrides=s.mAnimationPoseAdapter->mOverrides;out.integer(overrides.size());
    for(const auto& [id,t]:overrides){out.integer(id);transform(t);}
    return out.size()+definitionBytes;
}
static void readNativeRig(Sprite& s,IDeserializer* reader,bool completeDefinition){
    SnapshotReader in(reader);if(!in.flag())return;
    auto transform=[&]{AnimationTransform t;for(auto* x:{&t.x,&t.y,&t.rotation,&t.scaleX,&t.scaleY,&t.alpha}){*x=in.real();if(!std::isfinite(*x))throw std::runtime_error("Invalid native pose");}return t;};
    std::shared_ptr<const AnimationRigDefinition> rig;
    if(completeDefinition){
        AnimationRig asset;asset.deserialize(reader);
        if(!asset.isPresent())throw std::runtime_error("Invalid native rig asset");
        rig=asset.definition();
    }else{
        const uint64_t high=in.integer(),low=in.integer();const auto revision=(high<<32)|low;
        auto count=in.integer();if(count>65536)throw std::runtime_error("Too many native bones");std::vector<AnimationBone> bones;
        for(uint32_t i=0;i<count;++i){AnimationBone b;b.name=in.text();b.parent=in.integer();b.reference=transform();b.length=in.real();bones.push_back(std::move(b));}
        rig=AnimationRigDefinition::create(std::move(bones),{},revision);
    }
    std::map<AnimationBoneId,AnimationTransform> overrides;
    auto count=in.integer();if(count>rig->getBoneCount())throw std::runtime_error("Too many native overrides");
    for(uint32_t i=0;i<count;++i){auto id=in.integer();rig->getBone(id);if(!overrides.emplace(id,transform()).second)throw std::runtime_error("Duplicate native override");}
    s.mRestoringAnimationRig=true;
    try{s.replaceProceduralRig(std::move(rig));}catch(...){s.mRestoringAnimationRig=false;throw;}
    s.mRestoringAnimationRig=false;s.mAnimationPoseAdapter->mOverrides=std::move(overrides);
}
static uint32 boneRecord(const Sprite& s,ISerializer* writer,bool emit){
    SnapshotWriter out(writer,emit);uint32 nested=0;
    out.integer(s.mBones.size());
    for(const auto& [id,b]:s.mBones){
        out.integer(id);
        for(int mode:b->mModes)out.signedInteger(mode);
        out.real(b->mReferenceWidth);out.real(b->mReferenceHeight);out.real(b->mInfluence);out.real(b->mTwist);out.real(b->mTwistTorque);out.flag(b->mTwistBroken);
        if(emit)b->AnimatedBase::serialize(writer);else nested+=b->AnimatedBase::getSerializedSize(writer);
    }
    return out.size()+nested;
}
static void readBones(Sprite& s,IDeserializer* reader){
    SnapshotReader in(reader);const auto count=in.integer();auto rig=s.getAnimationRig();
    if(count>(rig?rig->getBoneCount():0))throw std::runtime_error("Too many saved Bone controls");
    std::set<AnimationBoneId> ids;
    for(uint32_t i=0;i<count;++i){auto id=in.integer();if(!ids.insert(id).second)throw std::runtime_error("Duplicate Bone controls");auto* bone=s.getBone(id);
        for(auto& mode:bone->mModes){mode=in.signedInteger();if(mode < -1 || mode>2)throw std::runtime_error("Invalid Bone channel mode");}
        bone->mReferenceWidth=in.real();bone->mReferenceHeight=in.real();bone->mInfluence=in.real();bone->mTwist=in.real();bone->mTwistTorque=in.real();bone->mTwistBroken=in.flag();
        if(!std::isfinite(bone->mReferenceWidth)||bone->mReferenceWidth<=0||!std::isfinite(bone->mReferenceHeight)||bone->mReferenceHeight<=0||!std::isfinite(bone->mInfluence)||bone->mInfluence<0||bone->mInfluence>1||!std::isfinite(bone->mTwist)||!std::isfinite(bone->mTwistTorque))throw std::runtime_error("Invalid Bone state");
        bone->AnimatedBase::deserialize(reader);
    }
    s.invalidateSpriterPose();s.refreshSpriterPose();
}
