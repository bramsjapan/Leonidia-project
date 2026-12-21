// Synthetic points only. The optional game host samples the actual player.
const money=n=>n.toLocaleString('fr-FR')+' $';
let pendingUntil=0,clockId;
const doors=[[100,100,10,0,1],[120,90,9,1,0],[150,70,6,0,-1]];
function sampleHouse(h,cmd,dist){
 const [x,y,z,fx,fy]=doors[h];
 return e.Visit(h,cmd,1n,0n,Math.floor(performance.now())>>>0,x-fx*dist,y-fy*dist,z,fx,fy);
}
function cancelQuote(){
 pendingUntil=0;clearInterval(clockId);e.CancelVisit();$('back').hidden=true
}
function showProjection(){
 const selected=get(slot)[0],owned=e.HouseState(home)===2;
 $('projection').textContent=owned&&selected?
  'Cible fictive en mètres · '+[0,1,2].map(i=>(e.WorldField(home,slot,i)/100).toFixed(2)).join(' / '):
  'Atelier libre · prépare un plan avant ou après achat.';
}
function refreshOffer(){
 const owned=e.HouseState(home)===2;
 const cost=e.Quote(home);
 $('quote').textContent=(owned?'Revente · ':'À vendre · ')+money(cost);
 $('wallet').textContent='Budget fictif '+money(e.Balance())+'   ·   '+[0,1,2].filter(h=>e.HouseState(h)===2).length+' / 3 acquis';
 $('meters').textContent=(+$('walk').value).toLocaleString('fr-FR')+' m';
 document.querySelectorAll('#market button').forEach((b,h)=>b.setAttribute('aria-pressed',String(h===home)));
 $('back').hidden=!pendingUntil;
 $('buy').textContent=pendingUntil?'Confirmer · '+Math.max(0,Math.ceil((pendingUntil-performance.now())/1000))+' s':
   (owned?'Revendre à 80 %':'Acheter ce bien');
 showProjection()
}
function resetOffer(msg){
 cancelQuote();refreshOffer();$('notice').textContent=msg
}
for(let h=0;h<3;h++)sampleHouse(h,1,0);
$('buy').onclick=()=>{
 const confirmed=!!pendingUntil;
 const r=sampleHouse(home,confirmed?3:2,+$('walk').value);
 if(r===12){
  pendingUntil=performance.now()+12000;
  $('notice').textContent=(e.HouseState(home)===2?'Revente de test · ':'Achat de test · ')+money(e.Quote(home))+' à confirmer.';
  refreshOffer();
  clockId=setInterval(()=>performance.now()>=pendingUntil?resetOffer('Offre expirée. Aucune transaction.'):refreshOffer(),250)
 }else if(r===0&&confirmed){
  resetOffer(e.HouseState(home)===2?'Achat simulé. Déplace un meuble pour voir sa cible.':'Bien revendu. Le plan reste disponible dans l’atelier.')
 }else resetOffer(({5:'Approche-toi à 3 m maximum avec le curseur.',6:'Budget insuffisant. Essaie un bien moins cher.',14:'Offre expirée.'})[r]||'Opération refusée.')
};
$('walk').oninput=()=>resetOffer(+$('walk').value>3?'Trop loin de l’entrée. Rapproche-toi à 3 m ou moins.':'À portée de la porte. Demande une nouvelle offre.');
$('back').onclick=()=>resetOffer('Offre annulée.');
document.querySelectorAll('#market button').forEach((b,h)=>b.onclick=()=>{
 $('home').selectedIndex=h;$('home').onchange()
});
const previousDraw=draw;
let lastHome=home;
draw=function(){
 previousDraw();
 if(lastHome!==home){lastHome=home;resetOffer('Bien changé. Le plan est indépendant.')}
 else showProjection()
};
$('sdk').onclick=()=>{
 // Check the transport with a second instance to avoid resetting undo history.
 const tmp=new WebAssembly.Instance(wasmModule).exports;
 const value='L1;'+snapshot().homes.map((room,h)=>room.map(a=>[h,...a].join(',')+';').join('')).join('');
 const bytes=new TextEncoder().encode(value);
 new Uint8Array(tmp.memory.buffer,tmp.PlanBuffer(),bytes.length).set(bytes);
 if(!tmp.AcceptPlan(bytes.length))return tell('Transfert refusé. Vérifie le plan.');
 const link=document.createElement('a');link.download='config.toml';
 link.href=URL.createObjectURL(new Blob(['plan = "'+value+'"\n'],{type:'text/plain'}));
 link.click();setTimeout(()=>URL.revokeObjectURL(link.href),10000);
 tell('Plan exporté pour la passerelle facultative. Les achats restent fictifs.')
};
resetOffer('Approche-toi à 3 m ou moins. Les achats ne durent que cette session.');
