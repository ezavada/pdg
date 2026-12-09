import {Template} from './transitions';
export interface Cell {q:number;r:number;userData?:number}
export interface TransitionCell {q:number;r:number;word:number}
const directions={
 'square-edges':[[1,0],[0,1],[-1,0],[0,-1]],
 'square-blob':[[1,0],[1,1],[0,1],[-1,1],[-1,0],[-1,-1],[0,-1],[1,-1]],
 'hex':[[1,0],[0,1],[-1,1],[-1,0],[0,-1],[1,-1]]
};
/** Build one foreground overlay. Other terrain materials use other layers.
 * Occupancy is separate from artwork words; transforms never consume user bits. */
export function autotile(cells:Iterable<Cell>,template:Template):TransitionCell[]{
    const input=[...cells],keys=new Set<string>(),userBits=template.topology==='hex'?5:6;
    for(const c of input){if(!Number.isInteger(c.q)||!Number.isInteger(c.r)||c.q<-2147483648||c.q>2147483647||c.r<-2147483648||c.r>2147483647)throw new RangeError('Invalid cell');const key=`${c.q},${c.r}`;if(keys.has(key))throw new Error('Duplicate foreground cell');keys.add(key);}
    return input.map(c=>{const user=c.userData??0;if(!Number.isInteger(user)||user<0||user>=2**userBits)throw new RangeError('User data exceeds default 8x8 encoding');const mask=directions[template.topology].reduce((m,[q,r],i)=>m|(keys.has(`${c.q+q},${c.r+r}`)?1<<i:0),0);return {q:c.q,r:c.r,word:template.lookup[mask].word|(user<<6)};});
}
