// Practical angular envelopes for this 2D silhouette, in bone-local degrees.
'use strict';
const {bones}=require('./human');
const degrees=Math.PI/180;
const bind=name=>bones.find(b=>b.name===name).local.angle/degrees;
const limits=[
    {name:'torso',min:-25,max:25},
    {name:'neck',min:-20,max:20},
    {name:'head',min:-25,max:25}
];
for(const side of ['left','right']) {
    const left=side==='left';
    limits.push(
        {name:side+'_upper_arm',min:bind(side+'_upper_arm')+(left?-150:-25),max:bind(side+'_upper_arm')+(left?25:150)},
        {name:side+'_forearm',min:left?-150:2,max:left?-2:150},
        {name:side+'_hand',min:-55,max:55},
        {name:side+'_thigh',min:bind(side+'_thigh')-75,max:bind(side+'_thigh')+75},
        {name:side+'_shin',min:left?0:-150,max:left?150:0},
        {name:side+'_foot',min:bind(side+'_foot')-50,max:bind(side+'_foot')+50}
    );
}
function installJointLimits(pdg,sprite) {
    return limits.map(limit=> {
        const bone=bones.find(b=>b.name===limit.name);
        const parent=sprite.findPart(bone.parent).physics,child=sprite.findPart(bone.name).physics;
        // Keep the native body's angular branch and its capsule-axis offset.
        const offset=child.getState().rotation-parent.getState().rotation-bone.local.angle;
        const logicalOffset=-bone.local.angle;
        const joint=sprite.findPart(bone.name).getJoint();
        const minimum=logicalOffset+limit.min*degrees,maximum=logicalOffset+limit.max*degrees;
        joint.updateAttributes(new pdg.JointAttributes().setAngleLimits(minimum,maximum));
        return {...limit,joint,offset,logicalOffset};
    });
}
// Read the physical coordinate independently of the solver's fitted state.
function readJointCoordinate(record) {
    const {joint,offset,logicalOffset}=record,motion=joint.getAttributes().getSegments()[0].motion;
    const center=(motion.getMinimum()+motion.getMaximum())/2;
    const angle=joint.getBodyB().getState().rotation-joint.getBodyA().getState().rotation-offset+logicalOffset;
    return center+Math.atan2(Math.sin(angle-center),Math.cos(angle-center));
}
module.exports={limits,installJointLimits,readJointCoordinate};
