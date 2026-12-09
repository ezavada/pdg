/** Version 1 little-endian chunk payload, independent of PDG initialization.
 * Raw includes an occupancy mask; sparse and RLE omit holes entirely.
 * Pick the smallest representation independently for each 32x32 chunk. */
export interface PackedCell {q:number;r:number;word:number}
export interface PackedChunk {q:number;r:number;codec:'raw'|'sparse'|'rle';data:Uint8Array}
function valid(v:number,min:number,max:number){if(!Number.isInteger(v)||v<min||v>max)throw new RangeError('Invalid packed grid value');}
export function packCells(cells:Iterable<PackedCell>):PackedChunk[]{
    const chunks=new Map<string,{q:number;r:number;words:Map<number,number>}>();
    for(const c of cells){valid(c.q,-2147483648,2147483647);valid(c.r,-2147483648,2147483647);valid(c.word,0,65535);
        const q=Math.floor(c.q/32),r=Math.floor(c.r/32),key=`${q},${r}`;let chunk=chunks.get(key);if(!chunk){chunk={q,r,words:new Map()};chunks.set(key,chunk);}const offset=(c.q-q*32)+32*(c.r-r*32);if(chunk.words.has(offset))throw new Error('Duplicate packed cell');chunk.words.set(offset,c.word);
    }
    return [...chunks.values()].sort((a,b)=>a.q-b.q||a.r-b.r).map(c=>{
        const pairs=[...c.words].sort((a,b)=>a[0]-b[0]),raw=new Uint8Array(2176),rv=new DataView(raw.buffer),sparse=new Uint8Array(pairs.length*4),sv=new DataView(sparse.buffer),runs:number[][]=[];
        pairs.forEach(([offset,word],i)=>{raw[offset>>3]|=1<<(offset&7);rv.setUint16(128+offset*2,word,true);sv.setUint16(i*4,offset,true);sv.setUint16(i*4+2,word,true);const previous=runs[runs.length-1];if(previous&&previous[0]+previous[1]===offset&&previous[2]===word)++previous[1];else runs.push([offset,1,word]);});
        const rle=new Uint8Array(runs.length*6),vv=new DataView(rle.buffer);runs.forEach((run,i)=>run.forEach((v,j)=>vv.setUint16(i*6+j*2,v,true)));
        const options:[PackedChunk['codec'],Uint8Array][]=[['raw',raw],['sparse',sparse],['rle',rle]];options.sort((a,b)=>a[1].length-b[1].length);return {q:c.q,r:c.r,codec:options[0][0],data:options[0][1]};
    });
}
export function unpackChunk(c:PackedChunk):PackedCell[]{
    valid(c.q,-67108864,67108863);valid(c.r,-67108864,67108863);const out:PackedCell[]=[],seen=new Set<number>(),v=new DataView(c.data.buffer,c.data.byteOffset,c.data.byteLength);
    const add=(o:number,word:number)=>{valid(o,0,1023);if(seen.has(o))throw new Error('Overlapping packed cells');seen.add(o);out.push({q:c.q*32+o%32,r:c.r*32+Math.floor(o/32),word});};
    if(c.codec==='raw'){if(c.data.length!==2176)throw new Error('Invalid raw chunk');for(let i=0;i<1024;++i)if(c.data[i>>3]&(1<<(i&7)))add(i,v.getUint16(128+i*2,true));}
    else if(c.codec==='sparse'||c.codec==='rle'){const step=c.codec==='sparse'?4:6;if(c.data.length%step)throw new Error('Truncated packed chunk');for(let i=0;i<c.data.length;i+=step){const o=v.getUint16(i,true),count=step===4?1:v.getUint16(i+2,true),word=v.getUint16(i+step-2,true);if(!count||count>1024)throw new Error('Invalid run');for(let j=0;j<count;++j)add(o+j,word);}}
    else throw new Error('Unknown chunk codec');return out;
}
/** Portable cell stream: HXM1 magic, uint32 chunk count, then 16-byte
 * descriptors (int32 chunk q/r, codec byte + 3 reserved bytes, uint32 length).
 * Layout, resource references and terrain metadata belong to the map envelope. */
export function encodePackedMap(cells:Iterable<PackedCell>):Uint8Array {
    const chunks=packCells(cells),size=8+chunks.reduce((n,c)=>n+16+c.data.length,0);
    if(size>256*1024*1024)throw new RangeError('Packed map exceeds 256 MiB');
    const bytes=new Uint8Array(size),v=new DataView(bytes.buffer);bytes.set([72,88,77,49]);v.setUint32(4,chunks.length,true);let offset=8;
    for(const c of chunks){v.setInt32(offset,c.q,true);v.setInt32(offset+4,c.r,true);bytes[offset+8]=['raw','sparse','rle'].indexOf(c.codec);v.setUint32(offset+12,c.data.length,true);bytes.set(c.data,offset+16);offset+=16+c.data.length;}return bytes;
}
export function decodePackedMap(bytes:Uint8Array):PackedCell[]{
    if(bytes.length<8||bytes.length>256*1024*1024||bytes[0]!==72||bytes[1]!==88||bytes[2]!==77||bytes[3]!==49)throw new Error('Invalid HXM1 map');
    const v=new DataView(bytes.buffer,bytes.byteOffset,bytes.byteLength),count=v.getUint32(4,true),keys=new Set<string>(),out:PackedCell[]=[];let offset=8;
    if(count>Math.floor((bytes.length-8)/16))throw new Error('Invalid chunk count');
    for(let i=0;i<count;++i){if(offset+16>bytes.length)throw new Error('Truncated chunk header');const q=v.getInt32(offset,true),r=v.getInt32(offset+4,true),length=v.getUint32(offset+12,true),codec=(['raw','sparse','rle'] as const)[bytes[offset+8]],key=`${q},${r}`;
        if(!codec||bytes[offset+9]||bytes[offset+10]||bytes[offset+11]||keys.has(key)||offset+16+length>bytes.length)throw new Error('Invalid chunk descriptor');keys.add(key);const cells=unpackChunk({q,r,codec,data:bytes.subarray(offset+16,offset+16+length)});if(out.length+cells.length>16777216)throw new RangeError("Decoded map exceeds 16 million cells");out.push(...cells);offset+=16+length;
    }if(offset!==bytes.length)throw new Error('Trailing map data');return out;
}
