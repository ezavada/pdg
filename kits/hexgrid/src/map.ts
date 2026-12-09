import {PackedCell,encodePackedMap,decodePackedMap} from './packing';
interface Chunk {words:Uint16Array;occupied:Uint8Array;count:number}
/** Authoritative cell words in a sparse axial map. Graphics-independent. */
export class HexMap {
    private chunks=new Map<string,Chunk>();
    set(q:number,r:number,word:number):void {
        this.check(q,r);if(!Number.isInteger(word)||word<0||word>65535)throw new RangeError('Expected uint16 word');
        const [key,index]=this.address(q,r);let c=this.chunks.get(key);if(!c){c={words:new Uint16Array(1024),occupied:new Uint8Array(128),count:0};this.chunks.set(key,c);}if(!(c.occupied[index>>3]&(1<<(index&7))))++c.count;c.words[index]=word;c.occupied[index>>3]|=1<<(index&7);
    }
    get(q:number,r:number):number|undefined {this.check(q,r);const [key,i]=this.address(q,r),c=this.chunks.get(key);return c&&(c.occupied[i>>3]&(1<<(i&7)))?c.words[i]:undefined;}
    delete(q:number,r:number):void {this.check(q,r);const [key,i]=this.address(q,r),c=this.chunks.get(key);if(c&&(c.occupied[i>>3]&(1<<(i&7)))){c.occupied[i>>3]&=~(1<<(i&7));if(!--c.count)this.chunks.delete(key);}}
    *cells():IterableIterator<PackedCell>{for(const [key,c] of this.chunks){const [q,r]=key.split(',').map(Number);for(let i=0;i<1024;++i)if(c.occupied[i>>3]&(1<<(i&7)))yield {q:q*32+i%32,r:r*32+Math.floor(i/32),word:c.words[i]};}}
    *rawChunks():IterableIterator<{q:number;r:number;data:Uint8Array}>{for(const [key,c] of this.chunks){const [q,r]=key.split(",").map(Number),data=new Uint8Array(2176),view=new DataView(data.buffer);data.set(c.occupied);for(let i=0;i<1024;++i)view.setUint16(128+i*2,c.words[i],true);yield {q,r,data};}}
    upload(layer:{clearGrid():void;loadGridChunk(q:number,r:number,data:Uint8Array):void}):void{layer.clearGrid();for(const chunk of this.rawChunks())layer.loadGridChunk(chunk.q,chunk.r,chunk.data);}
    save():Uint8Array{return encodePackedMap(this.cells());}
    static load(data:Uint8Array):HexMap {const result=new HexMap();for(const c of decodePackedMap(data))result.set(c.q,c.r,c.word);return result;}
    private address(q:number,r:number):[string,number]{const x=Math.floor(q/32),y=Math.floor(r/32);return [`${x},${y}`,q-x*32+32*(r-y*32)];}
    private check(q:number,r:number){if(!Number.isInteger(q)||!Number.isInteger(r)||q<-2147483648||q>2147483647||r<-2147483648||r>2147483647)throw new RangeError('Expected int32 axial coordinates');}
}
