// A field save may supply geometry and plans; it never replaces demo doors or money.
const cacheKey='leonida:0.5:', bytesMax=12288;
const startingPlan=snapshot();
function takeBytes(){
 const n=e.SaveSnapshot(1,1);
 if(n<143||n>=bytesMax)throw Error('session');
 return new Uint8Array(e.memory.buffer,e.PlanBuffer(),n).slice()
}
const newSession=takeBytes();
function loadBytes(bytes){
 if(bytes.length<143||bytes.length>=bytesMax)return 0;
 new Uint8Array(e.memory.buffer,e.PlanBuffer(),bytes.length).set(bytes);
 return e.LoadDemo(bytes.length)
}
function downloadSession(){
 const link=document.createElement('a');link.download='Leonida-visite.lnd';
 link.href=URL.createObjectURL(new Blob([takeBytes()],{type:'application/octet-stream'}));
 link.click();setTimeout(()=>URL.revokeObjectURL(link.href),10000);
 $('cache').textContent='Session exportée · les favoris sont inclus dans le JSON du plan.'
}
$('session').onclick=downloadSession;
const cacheStatus=s=>$('cache').textContent=s;
let serial=0,lastCached='',canSave=true;
function record(){
 if(!canSave)return;
 try{
  const state=JSON.stringify({bin:btoa(String.fromCharCode(...takeBytes())),fav:[...stars],active:home});
  if(state===lastCached)return;
  const next=serial+1;
  localStorage.setItem(cacheKey+(next%2),JSON.stringify({serial:next,state}));
  lastCached=state;serial=next;
  cacheStatus('Enregistré sur ce navigateur · garde une copie avec « Session ».')
 }catch{cacheStatus('Stockage local indisponible · exporte ta session avant de fermer.')}
}
function afterLoad(msg){
 cancelQuote();drag=null;finishSwap();
 slot=all(home)[0]?.[0]??0;
 draw();render();refreshOffer();tell(msg);$('notice').textContent=msg
}
let cached=[null,null];
try{cached=cached.map((_,n)=>localStorage.getItem(cacheKey+n))}catch{canSave=false}
const candidates=[];
for(const raw of cached)if(raw){
 try{
  const c=JSON.parse(raw);
  if(Number.isSafeInteger(c.serial)&&c.serial>0&&typeof c.state==='string')candidates.push(c)
 }catch{}
}
for(const c of candidates.sort((a,b)=>b.serial-a.serial)){
 try{
  const st=JSON.parse(c.state);
  if(![0,1,2].includes(st.active)||!Array.isArray(st.fav)||st.fav.some(k=>!lookup.has(k))||st.bin.length>17000)continue;
  const data=Uint8Array.from(atob(st.bin),ch=>ch.charCodeAt(0));
  if(data[4]!==1||loadBytes(data)!==1)continue;
  serial=c.serial;lastCached=c.state;stars=new Set(st.fav);home=st.active;break
 }catch{}
}
function annotate(){
 const id=get(slot)[0],c=e.Clearance(home,slot);
 const caption=$('bounds');
 caption.style.color=c===-3||c>0?'#ffbf90':'#b8cbd1';
 if(!id){caption.textContent='Plan vide · ajoute un objet depuis le catalogue.';return}
 for(const [s,k] of all(home)){
  if(e.Measure(k,0)===-9999)continue;
  const g=$('scene').querySelector('[data-s="'+s+'"]');
  const box=document.createElementNS('http://www.w3.org/2000/svg','rect');
  for(const [key,value] of Object.entries({
   x:e.Measure(k,0),y:-e.Measure(k,4),width:e.Measure(k,3)-e.Measure(k,0),
   height:e.Measure(k,4)-e.Measure(k,1),fill:'none',stroke:e.Clearance(home,s)>0?'#ff966b':'#daf7ec',
   'stroke-width':3,'stroke-dasharray':'9 6','pointer-events':'none'
  }))box.setAttribute(key,value);
  g.append(box)
 }
 if(c===-4){caption.textContent='Dimensions inconnues · symbole indicatif';return}
 const dims=[0,1,2].map(n=>e.Measure(id,n+3)-e.Measure(id,n));
 caption.textContent=dims.join(' × ')+' cm · '+(c>0?'chevauche l’objet '+c:c===-3?'dépasse le plan':c===-2?'contrôle partiel':'aucun chevauchement mesuré')
}
const drawVisit=draw;
draw=function(){drawVisit();annotate();record()};
$('list').addEventListener('click',()=>record());
$('buy').addEventListener('click',()=>record());
$('resetVisit').onclick=()=>{
 if(!confirm('Recommencer la visite avec le budget initial et les trois plans de départ ?'))return;
 if(loadBytes(newSession)!==1)return;
 stars=new Set(startingPlan.favorites);home=0;afterLoad('Nouvelle visite.')
};
const loadJSON=$('file').onchange;
$('file').onchange=async()=>{
 const file=$('file').files[0];if(!file)return;
 if(!file.name.toLowerCase().endsWith('.lnd')){
  finishSwap();await loadJSON();cancelQuote();refreshOffer();return
 }
 try{
  if(file.size>=bytesMax)throw Error();
  const bytes=new Uint8Array(await file.arrayBuffer());
  const message=bytes[4]===2?'Importer les plans et les mesures du PC en conservant le budget de la démo ?':'Remplacer les biens, les plans et le budget de cette visite ?';
  if(!confirm(message))return;
  const kind=loadBytes(bytes);
  if(!kind)throw Error();
  home=0;afterLoad(kind===2?'Plans du PC importés · budget de démo conservé.':'Session restaurée.')
 }catch{cacheStatus('Fichier invalide · rien n’a été remplacé.')}
 finally{$('file').value=''}
};
if(serial)afterLoad('Reprise de la dernière session valide.');
else annotate();
if(!canSave)cacheStatus('Stockage bloqué · exporte avec « Session ».');
else if(!serial&&cached.some(Boolean))cacheStatus('Aucune copie exploitable. Tu peux importer une session.');
else if(serial)cacheStatus('Session locale restaurée · les achats restent fictifs.');
