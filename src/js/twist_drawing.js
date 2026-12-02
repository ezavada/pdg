'use strict';

// Stylized orthographic arm artwork. All coordinates are derived from fixed
// cross-sections in the bone-local +x frame, never from last frame's vertices.
exports.createArmDrawing=function(pdg,sprite,options) {
    options=options||{};
    if(!pdg.Part || typeof pdg.Part.prototype.setDrawing!=='function')throw new Error('Twist arm artwork requires drawing support');
    const forearmBone=sprite.getBone(options.forearm || 'left_forearm');
    const handBone=sprite.getBone(options.hand || 'left_hand');
    const length=positive(options.forearmLength,24), handLength=positive(options.handLength,10);
    const width=positive(options.forearmRadius,3), handWidth=positive(options.handRadius,3.5);
    const prefix=options.namePrefix || 'twist_arm';
    if(typeof prefix!=='string'||!prefix)throw new TypeError('A nonempty Part name prefix is required');
    const restAngle=options.restAngle===undefined?0:options.restAngle;
    if(typeof restAngle!=='number'||!Number.isFinite(restAngle))throw new TypeError('Rest angle must be finite radians');
    const skin=options.skin || '#d9a078', outline=options.outline || '#583d32';
    const lineWidth=positive(options.lineWidth,.15);
    const edge=new pdg.Attributes().lineColor(outline).lineThickness(lineWidth).fillColor(skin);
    const detail=new pdg.Attributes().lineColor(outline).lineThickness(lineWidth);
    const shade=new pdg.Attributes().fillColor('#ae745c').lineOpacity(0);
    function positive(value,fallback){value=value===undefined?fallback:value;if(typeof value!=='number'||!Number.isFinite(value)||value<=0)throw new TypeError('Arm dimensions must be finite positive numbers');return value;}
    function polygon(drawing,points,attrs) {const poly=new pdg.Polygon();points.forEach(p=>poly.addPoint(new pdg.Point(p[0],p[1])));return drawing.addPolygon(poly,attrs);}
    function write(element,points){points.forEach((p,i)=>element.changeControlPoint(i,new pdg.Point(p[0],p[1])));}
    function surface(x,y,z,angle){return [x,y*Math.cos(angle)-z*Math.sin(angle)];}
    function radius(y,z,angle){return Math.hypot(y*Math.cos(angle),z*Math.sin(angle));}
    const forearmDrawing=pdg.createDrawing(),handDrawing=pdg.createDrawing();
    const sections=[[0,width,width*.75],[length*.3,width*.95,width*.65],[length*.7,width*.7,width*.5],[length,width*.5,width*.4]];
    function contours(angleAt){const upper=sections.map(([x,y,z])=>[x,-radius(y,z,angleAt(x))]);return upper.concat(sections.slice().reverse().map(([x,y,z])=>[x,radius(y,z,angleAt(x))]));}
    const armShape=polygon(forearmDrawing,contours(()=>0),edge);
    const armShade=polygon(forearmDrawing,[[0,0],[length,0],[length,width*.4],[0,width*.75]],shade);
    const armLine=forearmDrawing.addLine(new pdg.Point(0,0),new pdg.Point(length,0),detail);
    const handSections=[[0,handWidth*.45,handWidth*.3],[handLength*.35,handWidth,handWidth*.35],[handLength,handWidth*.7,handWidth*.25]];
    function handContour(angle){return handSections.map(([x,y,z])=>[x,-radius(y,z,angle)]).concat(handSections.slice().reverse().map(([x,y,z])=>[x,radius(y,z,angle)]));}
    const handShape=polygon(handDrawing,handContour(0),edge);
    const crease=handDrawing.addLine(new pdg.Point(handLength*.35,-handWidth*.65),new pdg.Point(handLength*.6,handWidth*.6),detail);
    const nailRest=[[handLength*.72,-handWidth*.35],[handLength*.92,-handWidth*.35],[handLength*.92,handWidth*.35],[handLength*.72,handWidth*.35]];
    const nailStyle=new pdg.Attributes().fillColor('#efd0b6').lineColor(outline).lineThickness(lineWidth);
    const nail=polygon(handDrawing,nailRest,nailStyle);
    let forearm,hand;
    try {
        forearm=sprite.createPart(prefix+'_forearm').bindToBone(forearmBone.getId()).setDrawing(forearmDrawing);
        hand=sprite.createPart(prefix+'_hand').bindToBone(handBone.getId()).setDrawing(handDrawing);
        forearm.setDrawingUpdater(context=> {
            const sample=context.bones[0],proximal=restAngle+sample.chainTwist-sample.twist;
            const angleAt=x=>proximal+sample.twist*x/length;
            write(armShape,contours(angleAt));
            const a=angleAt(0),b=angleAt(length);
            write(armShade,[surface(0,0,width*.75,a),surface(length,0,width*.4,b),surface(length,width*.4,0,b),surface(0,width*.75,0,a)]);
            write(armLine,[surface(0,0,width*.6,a),surface(length,0,width*.3,b)]);
        },{bones:[forearmBone.getId()],bounds:new pdg.Rect(-lineWidth,-width-lineWidth,length+lineWidth,width+lineWidth)});
        hand.setDrawingUpdater(context=> {
            const angle=restAngle+context.bones[0].chainTwist;
            write(handShape,handContour(angle));
            write(crease,[surface(handLength*.35,-handWidth*.65,handWidth*.3,angle),surface(handLength*.6,handWidth*.6,handWidth*.3,angle)]);
            crease.resetAttributes(new pdg.Attributes().lineColor(outline).lineThickness(lineWidth).lineOpacity(Math.max(0,Math.cos(angle))));
            write(nail,nailRest.map(([x,y])=>surface(x,y,-handWidth*.25,angle)));
            nail.resetAttributes(new pdg.Attributes().fillColor('#efd0b6').lineColor(outline).lineThickness(lineWidth).lineOpacity(Math.max(0,-Math.cos(angle))).fillOpacity(Math.max(0,-Math.cos(angle))));
        },{bones:[handBone.getId()],bounds:new pdg.Rect(-lineWidth,-handWidth-lineWidth,handLength+lineWidth,handWidth+lineWidth)});
    } catch(error) {
        if(hand)sprite.removePart(hand.getId());if(forearm)sprite.removePart(forearm.getId());throw error;
    }
    return {forearm,hand,forearmDrawing,handDrawing,
        dispose:function(){if(hand.isAttached())hand.getSprite().removePart(hand.getId());if(forearm.isAttached())forearm.getSprite().removePart(forearm.getId());}};
};
