/** Exhaustive binary-terrain transition templates. Bits run clockwise from east.
 * Square blob diagonals only matter when both adjoining sides match.
 * Hex direction order is the native axial neighbor order. */
export type Topology = 'square-edges' | 'square-blob' | 'hex';
export type Symmetry = 'none' | 'rotation' | 'flip' | 'rotation-flip';
export interface Variant { index:number; rotation:number; flipH:boolean; flipV:boolean; word:number }
export interface Template { topology:Topology; symmetry:Symmetry; sheetSide:number; masks:number[]; lookup:Variant[]; pointy:boolean }
export function normalizeMask(mask:number, topology:Topology):number {
    const n=topology==='square-blob'?8:topology==='hex'?6:4;
    if(!Number.isInteger(mask)||mask<0||mask>=2**n)throw new RangeError('Invalid transition mask');
    if(topology==='square-blob')for(let i=1;i<8;i+=2)if(!(mask&(1<<(i-1)))||!(mask&(1<<((i+1)%8))))mask&=~(1<<i);
    return mask;
}
export function transformMask(mask:number,topology:Topology,rotation:number,flipH=false,flipV=false,pointy=true):number {
    const n=topology==='square-blob'?8:topology==='hex'?6:4,step=topology==='square-blob'?2:1;
    let out=0;
    for(let i=0;i<n;++i)if(mask&(1<<i)){
        let j=i;
        if(flipH)j=((topology==='hex'&&!pointy?2:n/2)-j+n)%n;
        if(flipV)j=((topology==='hex'&&!pointy?5:0)-j+n)%n;
        j=(j+rotation*step)%n;out|=1<<j;
    }return out;
}
export function createTransitionTemplate(topology:Topology,symmetry:Symmetry='none',pointy=true):Template {
    const n=topology==='square-blob'?8:topology==='hex'?6:4;
    const rotations=symmetry==='rotation'||symmetry==='rotation-flip'?(topology==='hex'?6:4):1;
    const flips=symmetry==='flip'||symmetry==='rotation-flip'?[0,1,2,3]:[0];
    const masks:number[]=[],lookup:Variant[]=new Array(2**n);
    for(let input=0;input<2**n;++input){
        const target=normalizeMask(input,topology);let found:Variant|undefined;
        for(let index=0;index<masks.length&&!found;++index)for(let r=0;r<rotations&&!found;++r)for(const f of flips){
            const h=!!(f&1),v=!!(f&2);
            if(transformMask(masks[index],topology,r,h,v,pointy)===target){found={index,rotation:r,flipH:h,flipV:v,word:index|(r<<(topology==='hex'?11:12))|(h?0x8000:0)|(v?0x4000:0)};break;}
        }
        if(!found){const index=masks.length;masks.push(target);found={index,rotation:0,flipH:false,flipV:false,word:index};}
        lookup[input]=found;
    }
    const sheetSide=masks.length<=64?8:masks.length<=256?16:32;
    return {topology,symmetry,sheetSide,masks,lookup,pointy};
}
/** Coverage along side i. Endpoints are shared by neighboring tiles; square
 * edges mode fixes all corners to background. Blob mode resolves corner holes.
 * Hex vertex coverage depends on the three cells meeting at that vertex. */
export function edgeCoverage(mask:number,topology:Topology,side:number):[number,number]|null {
    mask=normalizeMask(mask,topology);const n=topology==='hex'?6:4,bit=(i:number)=>!!(mask&(1<<((i+n)%n*(topology==='square-blob'?2:1))));
    if(!bit(side))return null;
    const corner=(i:number)=>topology==='square-edges'?false:bit(i-1)&&bit(i)&&(topology!=='square-blob'||!!(mask&(1<<((2*i+7)%8))));
    return [corner(side)?0:.25,corner((side+1)%n)?1:.75];
}
/** Binary-terrain sheets with identical edge ports and rounded internal joins.
 * Render above a background terrain layer. Templates include all mask cases;
 * artist replacements must preserve these boundary coverage intervals. */
export function templateSvg(t:Template,tileSize=128,guide=true):string {
    if(!Number.isInteger(tileSize)||tileSize<32||tileSize>1024||(tileSize&(tileSize-1)))throw new RangeError('Tile size must be a power of two from 32..1024');
    const side=t.sheetSide,size=side*tileSize,n=t.topology==='hex'?6:4,c=tileSize/2;
    const parts=[`<svg xmlns="http://www.w3.org/2000/svg" width="${size}" height="${size}" viewBox="0 0 ${size} ${size}">`];
    t.masks.forEach((mask,index)=>{
        const x=(index%side)*tileSize,y=Math.floor(index/side)*tileSize;
        parts.push(`<g transform="translate(${x},${y})">`);
        const vertices:[number,number][]=[];
        for(let i=0;i<n;++i){const a=n===4?(i-.5)*Math.PI/2:(i+(t.pointy?-.5:0))*Math.PI/3;
            const rx=n===4?Math.SQRT2:n===6&&t.pointy?2/Math.sqrt(3):1,ry=n===4?Math.SQRT2:n===6&&!t.pointy?2/Math.sqrt(3):1;
            vertices.push([c+c*rx*Math.cos(a),c+c*ry*Math.sin(a)]);
        }
        const starts:[number,number][]=[],ends:[number,number][]=[];
        for(let i=0;i<n;++i){const a=vertices[i],b=vertices[(i+1)%n],coverage=edgeCoverage(mask,t.topology,i);
            const lerp=(f:number):[number,number]=>[a[0]+(b[0]-a[0])*f,a[1]+(b[1]-a[1])*f];
            if(coverage){starts.push(lerp(coverage[0]));ends.push(lerp(coverage[1]));}
            else{const inset=(p:[number,number]):[number,number]=>[c+(p[0]-c)*.35,c+(p[1]-c)*.35];starts.push(inset(lerp(.25)));ends.push(inset(lerp(.75)));}
        }
        let d=`M${starts[0].join(',')}`;
        for(let i=0;i<n;++i){d+=` L${ends[i].join(',')}`;const next=(i+1)%n,coverage=edgeCoverage(mask,t.topology,i),following=edgeCoverage(mask,t.topology,next);
            if(coverage?.[1]===1&&following?.[0]===0)d+=` L${starts[next].join(',')}`;
            else{const e=ends[i],s=starts[next],a=vertices[i],b=vertices[next],z=vertices[(next+1)%n],scale=.12;
                d+=` C${e[0]+(b[0]-a[0])*scale},${e[1]+(b[1]-a[1])*scale} ${s[0]-(z[0]-b[0])*scale},${s[1]-(z[1]-b[1])*scale} ${s.join(',')}`;}
        }
        parts.push(`<path d="${d}Z" fill="#65a87a"/>`);
        if(guide){parts.push(`<rect width="${tileSize}" height="${tileSize}" fill="none" stroke="#888"/><text x="4" y="13" font-size="10">${index}: ${mask.toString(2).padStart(t.topology==='square-blob'?8:n,'0')}</text>`);
            for(let i=0;i<n;++i){const coverage=edgeCoverage(mask,t.topology,i);if(coverage)parts.push(`<path d="M${starts[i].join(',')}L${ends[i].join(',')}" stroke="#28543a" stroke-width="2"/>`);}}
        parts.push('</g>');
    });return parts.join('')+'</svg>';
}
