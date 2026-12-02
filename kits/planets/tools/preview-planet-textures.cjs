'use strict';
// Developer gallery. Runs the same PDG drawing path through a Canvas Port adapter.
const fs = require('node:fs'), path = require('node:path');
const output = process.argv[2] || '/tmp/pdg-planet-textures.html';
const source = fs.readFileSync(path.join(__dirname,'../src/planet-textures.js'),'utf8');
const labels = {
    en:['Planet texture kit','Seed','Generate','Unlit maps and spheres. Lighting belongs to the sphere renderer.','Detailed','Anime','Generating…','Ready'],
    de:['Planetentexturen','Seed','Erzeugen','Unbeleuchtete Karten und Kugeln. Der Kugelrenderer übernimmt die Beleuchtung.','Detailliert','Anime','Wird erzeugt…','Bereit'],
    es:['Texturas de planetas','Semilla','Generar','Mapas y esferas sin iluminación. El renderizador de esferas aplica la luz.','Detallado','Anime','Generando…','Listo'],
    fr:['Textures de planètes','Graine','Générer','Cartes et sphères sans éclairage. Le moteur de rendu des sphères applique la lumière.','Détaillé','Anime','Génération…','Prêt'],
    ja:['惑星テクスチャキット','シード','生成','照明なしのマップと球体。照明は球体レンダラーが処理します。','詳細','アニメ','生成中…','完了'],
    ru:['Текстуры планет','Сид','Создать','Карты и сферы без освещения. Свет применяется рендерером сфер.','Детальный','Аниме','Создание…','Готово']
};
const html = `<!doctype html>
<html><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Planet texture kit</title>
<style>
body{background:#141923;color:#edf1f6;font:16px system-ui;margin:24px auto;padding:0 20px;max-width:1150px}
header{position:sticky;top:0;background:#141923ee;padding:12px 0;z-index:1}h1{font-size:24px;margin:0 0 8px}p{color:#aebacd}
input,button,select{font:inherit;background:#253146;color:#fff;border:1px solid #53637a;border-radius:5px;padding:6px}button{cursor:pointer}
#gallery{display:grid;grid-template-columns:repeat(auto-fit,minmax(320px,1fr));gap:16px}
article{background:#1b2330;padding:16px;border-radius:8px}h2{font-size:17px;margin:0 0 12px}
.row{display:flex;align-items:center;gap:8px;margin:10px 0}.map{width:210px;height:105px}.sphere{width:88px;height:88px}small{color:#aebacd}
</style><body><header><h1 id="title"></h1><label id="seedLabel" for="seed"></label> <input id="seed" value="PDG 42" size="18">
<button id="generate"></button> <select id="language" aria-label="Language"></select> <small id="status"></small><p id="note"></p></header><main id="gallery"></main>
<script>
const kit=(function(){const module={exports:{}};\n${source.replace(/<\/script/gi,'<\\/script')}\nreturn module.exports;})();
const translations=${JSON.stringify(labels)};
const language=document.getElementById('language');
for(const code of Object.keys(translations)){const option=document.createElement('option');option.value=code;option.textContent=code;language.append(option);}
language.value=Object.hasOwn(translations,navigator.language.slice(0,2))?navigator.language.slice(0,2):'en';
function labels(){const t=translations[language.value];document.documentElement.lang=language.value;document.title=t[0];
 document.getElementById('title').textContent=t[0];document.getElementById('seedLabel').textContent=t[1];
 document.getElementById('generate').textContent=t[2];document.getElementById('note').textContent=t[3];return t;}
class Rect{constructor(l,t,r,b){Object.assign(this,{left:l,top:t,right:r,bottom:b});}}
class Color{constructor(r,g,b,a){Object.assign(this,{red:r,green:g,blue:b,alpha:a});}}
class Attributes{lineStyle(){return this;}fillOpacity(){return this;}fillColor(c){this.color=c;return this;}}
const backend={Rect,Color,Attributes,lineStyle_None:0};
let generation=0;
async function render(){const current=++generation,t=labels();const status=document.getElementById('status');status.textContent=t[6];
 const gallery=document.getElementById('gallery');gallery.replaceChildren();const seed=document.getElementById('seed').value;
 for(const type of Object.keys(kit.TYPES)){
  if(current!==generation)return;
  const card=document.createElement('article'),heading=document.createElement('h2');heading.textContent=type;card.append(heading);
  for(const style of ['realistic','anime']){
   const caption=document.createElement('small');caption.textContent=t[style==='realistic'?4:5];card.append(caption);
   const row=document.createElement('div');row.className='row';const map=document.createElement('canvas'),ball=document.createElement('canvas');
   const width=style==='realistic'?512:256,height=width/2;
   caption.textContent+=' · '+width+'×'+height;
   map.width=width;map.height=height;map.className='map';ball.width=96;ball.height=96;ball.className='sphere';
   const ctx=map.getContext('2d');kit.createGenerator({type,style,seed,width,height}).draw({drawRect(r,a){
    const c=a.color;ctx.fillStyle='rgb('+[c.red,c.green,c.blue].map(n=>Math.round(n*255)).join(',')+')';
    ctx.fillRect(r.left,r.top,r.right-r.left,r.bottom-r.top);
   }},backend);
   // Orthographic sphere preview with no illumination, highlights or rim glow.
   const data=ctx.getImageData(0,0,width,height).data,bctx=ball.getContext('2d'),out=bctx.createImageData(96,96);
   for(let y=0;y<96;y++)for(let x=0;x<96;x++){
    const nx=(x+.5-48)/46,ny=(y+.5-48)/46,d=nx*nx+ny*ny;if(d>=1)continue;
    const nz=Math.sqrt(1-d),u=(Math.atan2(nz,nx)/(2*Math.PI)+1)%1,v=Math.acos(-ny)/Math.PI;
    const sx=Math.min(width-1,Math.floor(u*width)),sy=Math.min(height-1,Math.floor(v*height)),i=(y*96+x)*4,j=(sy*width+sx)*4;
    out.data[i]=data[j];out.data[i+1]=data[j+1];out.data[i+2]=data[j+2];out.data[i+3]=255;
   }bctx.putImageData(out,0,0);row.append(map,ball);card.append(row);
  }gallery.append(card);await new Promise(requestAnimationFrame);
 }if(current===generation)status.textContent=t[7];
}
document.getElementById('generate').onclick=render;language.onchange=render;
document.getElementById('seed').onkeydown=event=>{if(event.key==='Enter')render();};render();
</script></body></html>`;
fs.writeFileSync(output,html);
console.log(output);
