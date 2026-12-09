#ifndef PDG_ANIMATION_RIG_H_INCLUDED
#define PDG_ANIMATION_RIG_H_INCLUDED
#include "pdg/sys/animationpose.h"
#include "pdg/sys/serializable.h"
#include "pdg/sys/jointattributes.h"
#include <map>
namespace pdg {
class Sprite;
/** Editable, serializable skeleton definition. Poses and artwork belong to Sprites. */
class AnimationRig : public ISerializable {
    friend class Sprite;
    friend class SpriteAnimationSnapshot;
public:
    AnimationRig();
    ~AnimationRig() override;
    AnimationRig(const AnimationRig&)=delete;
    AnimationRig& operator=(const AnimationRig&)=delete;
    static AnimationRig NoRig;
    void addRef()const noexcept override {if(!mSentinel)RefCountedObj::addRef();}
    void release()const noexcept override {if(!mSentinel)RefCountedObj::release();}
    bool isPresent()const{return mPresent;}
    bool isAttached()const{return mOwner!=nullptr;}
    bool isEditable()const;
    bool isProcedural()const;
    uint64_t getRevision()const;
    uint32 getBoneCount()const;
    std::vector<std::string> getBoneNames()const;
    AnimationBone getBoneDefinition(const std::string& name)const;
    AnimationRig& createBone(const std::string& name,const std::string& parent={},const AnimationTransform& reference={},double length=0);
    AnimationRig& setBoneDefinition(const std::string& name,const std::string& parent,const AnimationTransform& reference,double length);
    AnimationRig& removeBone(const std::string& name,bool includeDescendants=false);
    /// Return an owned detached definition copy; native callers release it.
    AnimationRig* clone()const;
    uint32 getMyClassTag()const override{return CLASSTAG_ANIMATION_RIG;}
    uint32 getSerializedSize(ISerializer*)const override;
    void serialize(ISerializer*)const override;
    void deserialize(IDeserializer*)override;
#ifdef PDG_COMPILING_FOR_SCRIPT_BINDINGS
    SCRIPT_OBJECT_REF mAnimationRigScriptObj;
#endif
private:
    std::shared_ptr<const AnimationRigDefinition> definition()const;
    std::map<std::string,JointAttributes> jointDefinitions()const;
    void commit(std::shared_ptr<const AnimationRigDefinition> definition);
    void requireEditable()const;
    uint32 record(ISerializer*,bool)const;
    std::shared_ptr<const AnimationRigDefinition> mDefinition;
    std::map<std::string,JointAttributes> mJoints;
    Sprite* mOwner=nullptr;
    bool mPresent=true,mSentinel=false;
};
/** Read-only owner association, matching PhysicsBodyRef. */
template<class Owner> class AnimationRigRef {
    friend Owner;
    Owner* mOwner;
    explicit AnimationRigRef(Owner* owner):mOwner(owner){}
public:
    AnimationRigRef(const AnimationRigRef&)=delete;
    AnimationRigRef& operator=(const AnimationRigRef&)=delete;
    operator AnimationRig&()const{return mOwner->getRig();}
    AnimationRig* operator->()const{return &mOwner->getRig();}
    bool operator==(const AnimationRig& value)const{return &mOwner->getRig()==&value;}
    bool operator!=(const AnimationRig& value)const{return !(*this==value);}
    bool isPresent()const{return mOwner->getRig().isPresent();}
    bool isAttached()const{return mOwner->getRig().isAttached();}
    friend bool operator==(const AnimationRig& value,const AnimationRigRef& ref){return ref==value;}
    friend bool operator!=(const AnimationRig& value,const AnimationRigRef& ref){return !(ref==value);}
};
}
#endif
