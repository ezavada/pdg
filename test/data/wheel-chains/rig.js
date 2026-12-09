// Centimeter geometry, kilogram masses. The wheel is the only animated body.
'use strict';
const radius=50,linkLength=35,linksPerChain=4,chainCount=3;
const colors=['#eea34a','#55bbc4','#ae91df'];
function createWheelRig(pdg,layer,location,rootMode=pdg.rigRoot_Follow) {
    const sprite=layer.createSpriteFromSpriterFile(process.cwd()+'/data/wheel-chains/wheel.scml');
    if(!sprite || !sprite.enableAnimationPose('reference'))throw Error('Could not load wheel skeleton');
    sprite.pauseAnimation();sprite.setLocation(location);
    const bodies=[{bone:'wheel',mass:12,length:0,radius}],joints=[],links=[];
    for(let chain=0;chain<chainCount;chain++)for(let link=0;link<=linksPerChain;link++) {
        const weight=link===linksPerChain,name=`chain${chain+1}_${weight?'weight':'link'+(link+1)}`;
        const index=bodies.length,parent=link?index-1:0;
        const angle=(-90+chain*120)*Math.PI/180;
        bodies.push({bone:name,mass:weight?2:.5,length:weight?0:linkLength,radius:weight?10:4,
            offsetX:weight?0:linkLength/2,friction:.7,elasticity:0});
        joints.push({parent,child:index,parentX:link?linkLength/2:radius*Math.cos(angle),
            parentY:link?0:radius*Math.sin(angle),childX:weight?0:-linkLength/2});
        links.push({name,chain,link,weight,parent:link?bodies[parent].bone:'wheel'});
    }
    // This mechanism has deliberately authored circle/capsule geometry rather
    // than inferred limb capsules. Use ordinary bodies and createJoint with exact Chipmunk pivot attributes.
    const frames=bodies.map(b=>sprite.getAnimationBoneTransform(b.bone,pdg.animationSpace_World));
    const parts=bodies.map(b=>sprite.findPart(b.bone));
    parts.forEach(part=>part.unbindFromBone().setParentPart());
    bodies.forEach((body,i)=> {
        const part=parts[i],frame=frames[i],offset=body.offsetX||0;
        part.setLocation(frame.x-location.x+Math.cos(frame.rotation)*offset,
            frame.y-location.y+Math.sin(frame.rotation)*offset).setRotation(frame.rotation);
        part.setupPhysicsBody(body.mass,body.mass*(body.length*body.length/12+body.radius*body.radius/2))
            .setAngularDamping(.15);
        const collider=part.setupCollider();
        if(body.length)collider.setCapsule(new pdg.Point(-body.length/2,0),new pdg.Point(body.length/2,0),body.radius);
        else collider.setCircle(body.radius);
        collider.setCategory(1).setCollisionMask(2).setRestitution(0).setFriction(.7);
    });
    const wheel=parts[0].physics,members=parts.map(p=>p.physics);
    const pivots=joints.map(j=>members[j.parent].createJoint(members[j.child],
        pdg.chipmunk.pivotJoint(new pdg.Point(j.parentX,j.parentY),new pdg.Point(j.childX,j.childY))));
    let debug=false;
    const point=(x,y)=>new pdg.Point(x,y);
    const toWorld=(body,p)=> {
        const s=body.getState(),c=Math.cos(s.rotation),n=Math.sin(s.rotation);
        return {x:s.x+c*p.x-n*p.y,y:s.y+n*p.x+c*p.y};
    };
    return {sprite,wheel,links,bodies,members,radius,linkLength,
        updateFrame() {if(rootMode===pdg.rigRoot_Follow){const state=wheel.getState();sprite.setLocation(state.x,state.y);}},
        getMass() {return members.reduce((sum,b)=>sum+b.getMass(),0);},
        getMomentOfInertia() {
            const mass=this.getMass(),states=members.map(b=>b.getState());
            const x=states.reduce((v,s,i)=>v+s.x*members[i].getMass(),0)/mass;
            const y=states.reduce((v,s,i)=>v+s.y*members[i].getMass(),0)/mass;
            return members.reduce((v,b,i)=>v+b.getMomentOfInertia()+b.getMass()*((states[i].x-x)**2+(states[i].y-y)**2),0);
        },
        getAngularMomentum() {
            const mass=this.getMass(),states=members.map(b=>b.getState());
            const x=states.reduce((v,s,i)=>v+s.x*members[i].getMass(),0)/mass;
            const y=states.reduce((v,s,i)=>v+s.y*members[i].getMass(),0)/mass;
            return members.reduce((v,b,i)=>v+b.getMomentOfInertia()*states[i].angularVelocity+
                b.getMass()*((states[i].x-x)*states[i].velocityY-(states[i].y-y)*states[i].velocityX),0);
        },
        flip(axis) {
            const center=wheel.getState(),states=members.map(b=>b.getState());
            if(axis==='x')sprite.setFlipX(!sprite.isFlippedX());else sprite.setFlipY(!sprite.isFlippedY());
            members.forEach((body,i)=>{const state=states[i];
                body.teleport(point(axis==='x'?2*center.x-state.x:state.x,axis==='y'?2*center.y-state.y:state.y),
                    axis==='x'?Math.PI-state.rotation:-state.rotation)
                    .setVelocity(axis==='x'?-state.velocityX:state.velocityX,axis==='y'?-state.velocityY:state.velocityY)
                    .setAngularVelocity(-state.angularVelocity);
            });
            pivots.forEach((joint,i)=>{const geometry=joints[i];geometry.parentY=-geometry.parentY;geometry.childY=-geometry.childY;
                joint.resetAttributes(pdg.chipmunk.pivotJoint(point(geometry.parentX,geometry.parentY),point(geometry.childX,geometry.childY)));
            });
            this.updateFrame();
        },
        setDebug(enabled) {debug=enabled;},
        drawDebug(port) {
            if(!debug)return;
            const ink=new pdg.Attributes().lineColor('#80ffc2').lineThickness(1);
            for(const joint of this.jointErrors())port.drawLine(layer.layerToPortPoint(joint.a),layer.layerToPortPoint(joint.b),ink);
            for(const body of members){const s=body.getState(),p=layer.layerToPortPoint(point(s.x,s.y));
                port.drawLine(point(p.x-3,p.y),point(p.x+3,p.y),ink);port.drawLine(point(p.x,p.y-3),point(p.x,p.y+3),ink);}
        },
        jointErrors() {
            return joints.map((j,i)=>{
                const a=toWorld(members[j.parent],point(j.parentX,j.parentY));
                const b=toWorld(members[j.child],point(j.childX,j.childY));
                return {bone:bodies[j.child].bone,error:Math.hypot(a.x-b.x,a.y-b.y),a,b};
            });
        },
        jointError() {return Math.max(...this.jointErrors().map(j=>j.error));},
        extension() {
            const center=wheel.getState();
            return links.filter(link=>link.weight).reduce((sum,link)=>{
                const p=sprite.findPart(link.name).physics.getState();
                return sum+Math.hypot(p.x-center.x,p.y-center.y);
            },0)/chainCount;
        },
        addArtwork() {
            const fill=color=>new pdg.Attributes().fillColor(color);
            const stroke=(color,width)=>new pdg.Attributes().lineColor(color).lineThickness(width);
            const wheelArt=pdg.createDrawing();
            wheelArt.addEllipse(point(0,0),radius,radius,fill('#263d50'));
            wheelArt.addEllipse(point(0,0),radius-7,radius-7,stroke('#7694a5',3));
            for(let chain=0;chain<chainCount;chain++) {
                const a=(-90+chain*120)*Math.PI/180,c=Math.cos(a),s=Math.sin(a);
                const spoke=new pdg.Polygon();
                for(const [x,y] of [[0,-2.5],[radius,-2.5],[radius,2.5],[0,2.5]])
                    spoke.addPoint(point(c*x-s*y,s*x+c*y));
                wheelArt.addPolygon(spoke,fill(colors[chain]));
            }
            wheelArt.addEllipse(point(0,0),9,9,fill('#dfe9ef'));
            parts[0].setDrawing(wheelArt);
            for(const link of links) {
                const drawing=pdg.createDrawing(),color=colors[link.chain];
                if(link.weight)drawing.addEllipse(point(0,0),10,10,fill(color));
                else {
                    // Filled geometry stays legible on WebGL implementations
                    // whose native line width is restricted to one pixel.
                    drawing.addRect(new pdg.Rect(-linkLength/2,-4,linkLength/2,4),fill(color).roundedCorners(4));
                    drawing.addEllipse(point(-linkLength/2,0),4,4,fill('#263d50'));
                    drawing.addEllipse(point(linkLength/2,0),4,4,fill('#263d50'));
                }
                const index=bodies.findIndex(b=>b.bone===link.name),part=parts[index];
                part.setDrawing(drawing);
            }
        }
    };
}
module.exports={createWheelRig,radius,linkLength,linksPerChain,chainCount};
