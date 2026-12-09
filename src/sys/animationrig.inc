// Public asset facade over the immutable definition used by pose evaluators.
AnimationRig AnimationRig::NoRig;
AnimationRig::AnimationRig():mDefinition(AnimationRigDefinition::create({})) {
    mSentinel=this==&NoRig;mPresent=!mSentinel;
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    INIT_SCRIPT_OBJECT(mAnimationRigScriptObj);
#endif
}
AnimationRig::~AnimationRig()=default;
std::shared_ptr<const AnimationRigDefinition> AnimationRig::definition()const {
    if(mOwner){if(auto value=mOwner->getAnimationRig())return value;}
    return mDefinition;
}
bool AnimationRig::isProcedural()const{return mPresent && (!mOwner || mOwner->hasProceduralRig());}
bool AnimationRig::isEditable()const{return mPresent && (!mOwner || (mOwner->hasProceduralRig()&&!mOwner->hasRigPhysics()));}
void AnimationRig::requireEditable()const {
    if(!isEditable())throw std::logic_error("Cannot edit NoRig, imported rigs, or rigs with active physics");
    if(AnimationPipeline::isInsideCallback())throw std::logic_error("Edit rig definitions outside animation callbacks");
}
uint64_t AnimationRig::getRevision()const{return mPresent?definition()->getRevision():0;}
uint32 AnimationRig::getBoneCount()const{return mPresent?definition()->getBoneCount():0;}
std::vector<std::string> AnimationRig::getBoneNames()const {
    std::vector<std::string> names;auto d=definition();if(mPresent)for(AnimationBoneId i=0;i<d->getBoneCount();++i)names.push_back(d->getBone(i).name);return names;
}
AnimationBone AnimationRig::getBoneDefinition(const std::string& name)const {
    auto d=definition();return d->getBone(d->findBone(name));
}
std::map<std::string,JointAttributes> AnimationRig::jointDefinitions()const {
    auto joints=mJoints;const auto d=definition();
    for(auto it=joints.begin();it!=joints.end();)if(d->findBone(it->first)==animation_NoBone)it=joints.erase(it);else ++it;
    if(mOwner)for(const auto& name:getBoneNames())if(auto* part=mOwner->findPart(name);part && part->mConnection)joints[name]=part->mConnection->getAttributes();
    return joints;
}
void AnimationRig::commit(std::shared_ptr<const AnimationRigDefinition> next) {
    requireEditable();
    auto joints=jointDefinitions();const auto previous=definition();
    for(auto it=joints.begin();it!=joints.end();){
        const auto a=previous->findBone(it->first),b=next->findBone(it->first);
        if(a==animation_NoBone||b==animation_NoBone){it=joints.erase(it);continue;}
        const auto& before=previous->getBone(a);const auto& after=next->getBone(b);
        const auto parent=[](const auto& d,AnimationBoneId id){return id==animation_NoBone?std::string():d->getBone(id).name;};
        if(parent(previous,before.parent)!=parent(next,after.parent)||before.reference.x!=after.reference.x||before.reference.y!=after.reference.y||before.reference.rotation!=after.reference.rotation)it=joints.erase(it);else ++it;
    }
    if(mOwner)mOwner->replaceProceduralRig(next);
    mDefinition=std::move(next);mJoints.clear();
    for(const auto& [name,attributes]:joints)if(mDefinition->findBone(name)!=animation_NoBone)mJoints.emplace(name,attributes);
    // Attached revisions already preserve unchanged connections and reset changed
    // geometry in replaceProceduralRig(). Capture those final reference settings.
    if(mOwner)mJoints=jointDefinitions();
}
AnimationRig& AnimationRig::createBone(const std::string& name,const std::string& parent,const AnimationTransform& reference,double length) {
    requireEditable();auto d=definition();std::vector<AnimationBone> bones;
    for(AnimationBoneId i=0;i<d->getBoneCount();++i)bones.push_back(d->getBone(i));
    const auto id=parent.empty()?animation_NoBone:d->findBone(parent);if(!parent.empty()&&id==animation_NoBone)throw std::invalid_argument("Unknown parent Bone");
    bones.push_back({name,id,reference,length});
    // Topology edits are supported only on native definitions, whose bindings are
    // not externally authored. Imported copies retain sockets/objects until edited.
    std::vector<AnimationSocket> sockets;for(AnimationSocketId i=0;i<d->getSocketCount();++i)sockets.push_back(d->getSocket(i));
    std::vector<RigObject> objects;for(RigObjectId i=0;i<d->getRigObjectCount();++i)objects.push_back(d->getRigObject(i));
    commit(AnimationRigDefinition::create(std::move(bones),std::move(sockets),d->getRevision()+1,std::move(objects)));return *this;
}
AnimationRig& AnimationRig::setBoneDefinition(const std::string& name,const std::string& parent,const AnimationTransform& reference,double length) {
    requireEditable();auto d=definition();const auto id=d->findBone(name);d->getBone(id);
    const auto parentId=parent.empty()?animation_NoBone:d->findBone(parent);if(!parent.empty()&&parentId==animation_NoBone)throw std::invalid_argument("Unknown parent Bone");
    std::vector<AnimationBone> bones;for(AnimationBoneId i=0;i<d->getBoneCount();++i)bones.push_back(d->getBone(i));bones[id]={name,parentId,reference,length};
    std::vector<AnimationSocket> sockets;for(AnimationSocketId i=0;i<d->getSocketCount();++i)sockets.push_back(d->getSocket(i));
    std::vector<RigObject> objects;for(RigObjectId i=0;i<d->getRigObjectCount();++i)objects.push_back(d->getRigObject(i));
    commit(AnimationRigDefinition::create(std::move(bones),std::move(sockets),d->getRevision()+1,std::move(objects)));return *this;
}
AnimationRig& AnimationRig::removeBone(const std::string& name,bool descendants) {
    requireEditable();auto d=definition();const auto id=d->findBone(name);d->getBone(id);
    std::set<AnimationBoneId> removed{id};bool changed=true;while(changed){changed=false;for(AnimationBoneId i=0;i<d->getBoneCount();++i)if(!removed.count(i)&&removed.count(d->getBone(i).parent)){if(!descendants)throw std::logic_error("Bone has children");removed.insert(i);changed=true;}}
    std::vector<AnimationBone> bones;std::map<AnimationBoneId,AnimationBoneId> ids;
    for(AnimationBoneId i=0;i<d->getBoneCount();++i)if(!removed.count(i)){ids[i]=bones.size();bones.push_back(d->getBone(i));}
    for(auto& b:bones)if(b.parent!=animation_NoBone)b.parent=ids.at(b.parent);
    std::vector<RigObject> objects;std::map<RigObjectId,RigObjectId> objectIds;
    for(RigObjectId i=0;i<d->getRigObjectCount();++i){auto b=d->getRigObject(i);if(removed.count(b.bone))continue;if(b.bone!=animation_NoBone)b.bone=ids.at(b.bone);objectIds[i]=objects.size();objects.push_back(b);}
    std::vector<AnimationSocket> sockets;for(AnimationSocketId i=0;i<d->getSocketCount();++i){auto b=d->getSocket(i);if(removed.count(b.bone)||(b.rigObject!=rigObject_None&&!objectIds.count(b.rigObject)))continue;if(b.bone!=animation_NoBone)b.bone=ids.at(b.bone);if(b.rigObject!=rigObject_None)b.rigObject=objectIds.at(b.rigObject);sockets.push_back(b);}
    commit(AnimationRigDefinition::create(std::move(bones),std::move(sockets),d->getRevision()+1,std::move(objects)));return *this;
}
AnimationRig* AnimationRig::clone()const {auto* result=new AnimationRig();result->mDefinition=definition();result->mJoints=jointDefinitions();result->mPresent=mPresent;result->addRef();return result;}
uint32 AnimationRig::record(ISerializer* writer,bool emit)const {
    SnapshotWriter out(writer,emit);out.byte(1);if(!out.flag(mPresent))return out.size();auto d=definition();
    out.integer(uint32(d->getRevision()>>32));out.integer(uint32(d->getRevision()));
    auto transform=[&](const AnimationTransform& t){for(double v:{t.x,t.y,t.rotation,t.scaleX,t.scaleY,t.alpha})out.real(v);};
    out.integer(d->getBoneCount());for(AnimationBoneId i=0;i<d->getBoneCount();++i){const auto& b=d->getBone(i);out.text(b.name);out.integer(b.parent);transform(b.reference);out.real(b.length);}
    out.integer(d->getRigObjectCount());for(RigObjectId i=0;i<d->getRigObjectCount();++i){const auto& b=d->getRigObject(i);out.text(b.name);out.integer(b.kind);out.integer(b.bone);transform(b.reference);out.flag(b.hasImageBounds);for(double x:{b.imageWidth,b.imageHeight,b.pivotX,b.pivotY})out.real(x);}
    out.integer(d->getSocketCount());for(AnimationSocketId i=0;i<d->getSocketCount();++i){const auto& b=d->getSocket(i);out.text(b.name);out.integer(b.bone);transform(b.local);out.integer(b.rigObject);}
    const auto joints=jointDefinitions();out.integer(joints.size());for(const auto& [name,attributes]:joints){out.text(name);const auto values=attributes.encode();out.integer(values.size());for(double v:values)out.real(v);}
    return out.size();
}
uint32 AnimationRig::getSerializedSize(ISerializer* writer)const{return record(writer,false);}
void AnimationRig::serialize(ISerializer* writer)const{record(writer,true);}
void AnimationRig::deserialize(IDeserializer* reader) {
    if(mSentinel||mOwner)throw std::logic_error("Deserialize into a detached AnimationRig, then use Sprite.setupRig()");
    SnapshotReader in(reader);if(in.byte()!=1)throw std::runtime_error("Unsupported AnimationRig version");const bool present=in.flag();
    if(!present){mPresent=false;mDefinition=AnimationRigDefinition::create({});mJoints.clear();return;}
    const uint64_t high=in.integer(),low=in.integer();
    auto count=[&]{const auto n=in.integer();if(n>65536)throw std::runtime_error("AnimationRig collection too large");return n;};
    auto transform=[&]{AnimationTransform t;for(auto* x:{&t.x,&t.y,&t.rotation,&t.scaleX,&t.scaleY,&t.alpha})*x=in.real();return t;};
    std::vector<AnimationBone> bones;for(auto n=count();n--;){AnimationBone b;b.name=in.text();b.parent=in.integer();b.reference=transform();b.length=in.real();bones.push_back(b);}
    std::vector<RigObject> objects;for(auto n=count();n--;){RigObject b;b.name=in.text();b.kind=static_cast<RigObjectKind>(in.integer());b.bone=in.integer();b.reference=transform();b.hasImageBounds=in.flag();b.imageWidth=in.real();b.imageHeight=in.real();b.pivotX=in.real();b.pivotY=in.real();objects.push_back(b);}
    std::vector<AnimationSocket> sockets;for(auto n=count();n--;){AnimationSocket b;b.name=in.text();b.bone=in.integer();b.local=transform();b.rigObject=in.integer();sockets.push_back(b);}
    auto d=AnimationRigDefinition::create(std::move(bones),std::move(sockets),(high<<32)|low,std::move(objects));
    std::map<std::string,JointAttributes> joints;for(auto n=count();n--;){auto name=in.text();if(d->findBone(name)==animation_NoBone)throw std::runtime_error("Unknown Joint Bone");std::vector<double> values;for(auto k=count();k--;)values.push_back(in.real());if(!joints.emplace(name,JointAttributes::decode(values)).second)throw std::runtime_error("Duplicate Joint Bone");}
    mDefinition=std::move(d);mJoints=std::move(joints);mPresent=true;
}
void Sprite::detachRigView(){if(mRigView){mRigView->mDefinition=getAnimationRig()?getAnimationRig():mRigView->mDefinition;mRigView->mJoints=mRigView->jointDefinitions();mRigView->mOwner=nullptr;mRigView->release();mRigView=nullptr;}}
AnimationRig& Sprite::getRig()const {
    const auto d=getAnimationRig();if(!d){const_cast<Sprite*>(this)->detachRigView();return AnimationRig::NoRig;}
    if(!mRigView){mRigView=new AnimationRig();mRigView->addRef();mRigView->mOwner=const_cast<Sprite*>(this);}
    mRigView->mDefinition=d;return *mRigView;
}
AnimationRig& Sprite::setupRig(){AnimationRig empty;return setupRig(empty);}
AnimationRig& Sprite::setupRig(const AnimationRig& source) {
    if(&source==&AnimationRig::NoRig||!source.isPresent()){removeRig();return AnimationRig::NoRig;}
    if(mEntityInstance)throw std::logic_error("Remove the imported entity before assigning a native rig");
    const auto definition=source.definition();const auto joints=source.jointDefinitions();
    const auto previousDefinition=mRigView?mRigView->definition():nullptr;
    const auto previousJoints=mRigView?mRigView->jointDefinitions():std::map<std::string,JointAttributes>();
    replaceProceduralRig(definition);
    for(const auto& [name,attributes]:joints)if(auto* part=findPart(name);part&&part->mConnection)part->mConnection->resetAttributes(attributes);
    if(mRigView){mRigView->mDefinition=previousDefinition;mRigView->mJoints=previousJoints;mRigView->mOwner=nullptr;mRigView->release();mRigView=nullptr;}
    auto& result=getRig();result.mJoints=joints;return result;
}
void Sprite::removeRig(){disableAnimationPose();}
