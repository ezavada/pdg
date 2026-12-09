// Included inside namespace pdg. Rendering and explicit preparation share this cache.
Part& Part::setDrawingUpdater(DrawingUpdater callback, const std::vector<BoneId>& bones, const Rect& bounds) {
    if (AnimationPipeline::isInsideCallback()) throw std::logic_error("Install drawing updaters outside callbacks");
    if (!callback || !mSprite) throw std::invalid_argument("An attached Part and drawing updater are required");
    for (double value : {double(bounds.left),double(bounds.top),double(bounds.right),double(bounds.bottom)})
        if (!std::isfinite(value)) throw std::invalid_argument("Drawing envelope must be finite");
    if (bounds.right <= bounds.left || bounds.bottom <= bounds.top)
        throw std::invalid_argument("Drawing envelope must have positive width and height");
    std::shared_ptr<const AnimationRigDefinition> rig;
    if (!bones.empty()) {
        rig=mSprite->getAnimationRig();
        if (!rig) throw std::logic_error("Twist dependencies require an enabled animation rig");
        std::set<BoneId> unique;
        for (auto id : bones) {
            if (id >= rig->getBoneCount() || !unique.insert(id).second)
                throw std::invalid_argument("Drawing dependencies must be unique valid bone IDs");
            mSprite->getBone(id); // Retain stable native controls before rendering.
        }
    }
    mDrawingUpdater=std::move(callback);mDrawingBones=bones;mDrawingRig=std::move(rig);
    mDrawingEnvelope=bounds;mDrawingSamples.clear();mDrawingInitial=true;
    return invalidateDrawing();
}
Part& Part::clearDrawingUpdater() {
    if (!mDetaching && AnimationPipeline::isInsideCallback()) throw std::logic_error("Clear drawing updaters outside callbacks");
    mDrawingUpdater={};mDrawingBones.clear();mDrawingSamples.clear();mDrawingRig.reset();
    mDrawingUpdateError.clear();mDrawingInitial=true;mDrawingDirty=true;
    return *this;
}
Part& Part::invalidateDrawing() {
    mDrawingDirty=true;mDrawingUpdateError.clear();return *this;
}
bool Part::updateDrawing() {
    if (mDrawingUpdating || AnimationPipeline::isInsideCallback())
        throw std::logic_error("Drawing preparation cannot nest inside a callback");
    if (!mDrawingUpdater || !mSprite || !mDrawingUpdateError.empty()) return false;
    try {
        PartDrawingUpdate update;update.initial=mDrawingInitial;update.drawing=mDrawing;
        update.cameraFacing=mSprite->getCameraFacing();
        if (mDrawingRig && mDrawingRig != mSprite->getAnimationRig())
            throw std::logic_error("Drawing dependencies belong to a replaced rig; reinstall the updater");
        for (auto id : mDrawingBones) {
            const auto* bone=mSprite->getBone(id);
            update.bones.push_back({id,bone->getTwist(),bone->getChainTwist(),bone->isTwistBroken()});
        }
        if (!mDrawingDirty && !mDrawingInitial && update.bones==mDrawingSamples && update.cameraFacing==mDrawingCameraFacing) return false;
        update.previousBones=mDrawingInitial?update.bones:mDrawingSamples;
        update.previousCameraFacing=mDrawingInitial?update.cameraFacing:mDrawingCameraFacing;
        // Keep callback/content alive and preserve invalidation requested during invocation.
        auto callback=mDrawingUpdater;
        mDrawingDirty=false;mDrawingUpdating=true;
        struct Reset { bool& flag; ~Reset(){flag=false;} } reset{mDrawingUpdating};
        AnimationCallbackScope scope;
        callback(update);
        mDrawingSamples=std::move(update.bones);mDrawingCameraFacing=update.cameraFacing;mDrawingInitial=false;
        return true;
    } catch (const std::exception& error) {
        mDrawingDirty=true;mDrawingUpdateError=error.what();
    } catch (...) {
        mDrawingDirty=true;mDrawingUpdateError="Drawing updater failed";
    }
    return false;
}
