// Pick a different existing reference while retaining the complete transform.
// A change of selection must never silently retarget a replacement.
let target=null;
function finishSwap(){
 target=null;
 $('swapNotice').hidden=true;
 $('swap').setAttribute('aria-pressed','false');
 render()
}
function currentSwap(){
 return target&&target.home===home&&target.slot===slot&&target.id===get(slot)[0]
}
function selectModel(id){
 if(!target){add(id);return}
 const a=get(slot),valid=currentSwap();finishSwap();
 if(!valid){tell('Sélection modifiée. Choisis de nouveau le meuble.');return}
 if(a[0]===id)tell('Ce modèle est déjà en place.');
 else {
  a[0]=id;set(a);
  if(get(slot)[0]===id)tell('Modèle remplacé. Position et orientation conservées.')
 }
 $('plan').scrollIntoView({block:'nearest'})
}
$('swap').onclick=()=>{
 if(target){finishSwap();return}
 const id=get(slot)[0];if(!id)return;
 target={home,slot,id};$('swap').setAttribute('aria-pressed','true');
 $('swapName').textContent='Remplacer le n° '+(slot+1)+' · '+data[id-1].name;
 $('swapNotice').hidden=false;
 render();$('swapNotice').scrollIntoView({block:'nearest'})
};
$('keep').onclick=finishSwap;
$('objects').onchange=()=>{
 slot=Number($('objects').value);draw();tell('Objet sélectionné.')
};
const drawEditor=draw;
draw=function(){
 drawEditor();
 if(target&&!currentSwap())finishSwap();
 const items=all(home);
 $('objects').replaceChildren(...items.map(([s,id])=>new Option((s+1)+' · '+data[id-1].name,s)));
 $('objects').value=String(slot);$('objects').disabled=!items.length;
 $('swap').disabled=!get(slot)[0]
};
draw();
