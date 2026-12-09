// Single-bone release and temporary physical IK through the hand endpoint.
'use strict';
function createHandControl(pdg,sprite,rig) {
    const handPart=sprite.findPart('left_hand');
    const names=sprite.getAnimationBoneNames(),chain=['left_upper_arm','left_forearm','left_hand'];
    const state={mode:'animation',target:null,limpCompletions:0,dragCompletions:0};
    let returnMode,pending=null,grabOffset,dragController=null,dragReturnState,dragRecoveryBones;
    const point=()=>{const s=sprite.getAnimationBoneTransform('left_hand',pdg.animationSpace_World);return {x:s.x,y:s.y};};
    state.getPoint=point;
    state.canStart=()=>rig.mode==='standing' && (state.mode==='animation' || state.mode==='limp');
    state.hitTest=p=>state.canStart() && Math.hypot(p.x-point().x,p.y-point().y)<=24;
    state.toggleLimp=()=> {
        if(!state.canStart())return false;
        if(state.mode==='limp') {
            pending={kind:'limp',bone:'left_hand',descendants:false,mode:returnMode};
            state.mode='recovering';
            sprite.setRigPhysicsMode(returnMode,'left_hand',false,.5,pdg.rotationDirection_Shortest);
        } else {
            returnMode=sprite.getRigPhysicsMode('left_hand');
            sprite.setRigPhysicsMode(pdg.rigPhysics_Dynamic,'left_hand',false,0);
            state.mode='limp';
        }
        return true;
    };
    state.beginDrag=p=> {
        if(!state.canStart())return false;
        const before=point();dragReturnState=state.mode;
        if(!handPart.ik.isPresent())dragController=sprite.createIK(chain);
        dragRecoveryBones=chain.filter(name=>sprite.getRigPhysicsMode(name)!==pdg.rigPhysics_Dynamic);
        handPart.ik.setPhysicsMode(pdg.rigPhysics_Driven);
        pending=null;state.mode='dragging';
        grabOffset={x:before.x-p.x,y:before.y-p.y};
        state.moveDrag(p);return true;
    };
    state.moveDrag=p=> {
        if(state.mode!=='dragging')return false;
        state.target={x:p.x+grabOffset.x,y:p.y+grabOffset.y};
        rig.armTwist.setTarget('left',state.target);
        // The rig's existing limb settings supply the force and torque budgets.
        handPart.ik.moveTo(new pdg.Point(state.target.x,state.target.y));
        return true;
    };
    state.endDrag=()=> {
        if(state.mode!=='dragging')return false;
        pending={kind:'drag',bones:new Set(dragRecoveryBones.map(name=>names.indexOf(name))),returnState:dragReturnState};
        handPart.ik.clearTarget(.5);
        if(dragController){dragController.dispose();dragController=null;}
        rig.armTwist.setTarget('left',null);
        state.target=null;state.mode='recovering';
        return true;
    };
    // Used before whole-rig pushes/recovery or a new blocker sequence. The
    // caller selects the next mode after this releases any current controller.
    state.release=()=> {
        rig.armTwist.setTarget('left',null);
        if(state.mode==='dragging'){handPart.ik.clearTarget(0);if(dragController){dragController.dispose();dragController=null;}}
        if(pending){if(pending.bones){for(const id of pending.bones)sprite.setRigPhysicsMode(pdg.rigPhysics_Dynamic,names[id],false,0);}else sprite.setRigPhysicsMode(pdg.rigPhysics_Dynamic,pending.bone,pending.descendants,0);}
        state.mode='animation';state.target=null;pending=null;
    };
    sprite.onRigPhysicsRecoveryComplete(event=> {
        if(!pending || event.wholeRig || event.disabled || event.includeDescendants)return false;
        if(pending.bones){if(!pending.bones.delete(event.bone))return false;if(pending.bones.size)return true;}
        else if(event.bone!==names.indexOf(pending.bone) || (pending.mode!==undefined && event.mode!==pending.mode))return false;
        state[pending.kind+'Completions']++;state.mode=pending.returnState||'animation';pending=null;
        return true;
    });
    return state;
}
module.exports={createHandControl};
