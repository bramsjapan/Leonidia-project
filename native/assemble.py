"""Reuse the frozen 0.3 editor. A missing insertion point fails the build."""
from pathlib import Path
import base64
src=Path('../v03')
out=Path('out')
page=(src/'template.html').read_text()
def replace(token,new):
    global page
    assert page.count(token)==1, token
    page=page.replace(token,new)
replace('Atelier immobilier','Maisons & intérieurs')
replace('Plan hors jeu · 0.3 · Vue schématique','Essai hors jeu · 0.5 · Aucun argent réel')
replace('<article><section>', Path('visit.html').read_text()+'<article><section>')
replace('<div id="nums"', '<small id="projection"></small><div id="nums"')
replace('<footer>', '''<footer><details id="advanced"><summary>Transfert vers la DLL expérimentale</summary>
Le fichier JSON conserve les plans et les favoris. La configuration du module facultatif contient seulement les placements.
Les positions du jeu restent à vérifier. Le TOML ne contient aucun achat. Pour retrouver les changements après le rechargement sur PC, utilise « Importer ce bien » dans le menu du plan.<br>
<button id="sdk">Exporter config.toml</button></details><button id="resetVisit">Recommencer la visite</button> ''')
replace("const e=new WebAssembly.Instance(new WebAssembly.Module(Uint8Array.from(atob('WASM_DATA'),c=>c.charCodeAt(0)))).exports;",
        "const wasmModule=new WebAssembly.Module(Uint8Array.from(atob('WASM_DATA'),c=>c.charCodeAt(0)));const e=new WebAssembly.Instance(wasmModule).exports;")
replace('accept=".json,application/json"','accept=".json,.lnd,application/json,application/octet-stream"')
replace('Exporter le plan</button>', 'Plan JSON</button><button id="session">Session</button>')
replace('<div id="nums"', '<small style="display:block;margin:0 0 10px" id="bounds"></small><div id="nums"')
replace('Les modifications restent dans cette page jusqu’à l’export JSON. Pense à exporter avant de fermer.',
        'Les sessions locales de cet atelier dépendent du navigateur. « Session » exporte les achats et le mobilier. « Plan JSON » conserve les placements et les favoris. « Importer » accepte les deux formats.')
replace('Les dimensions réelles restent à mesurer.', 'Les pointillés indiquent les volumes mesurés disponibles. Un chevauchement est un avertissement.')
replace('Modification en mémoire · exporte pour la conserver.', 'Position mise à jour.')
replace('<div id="name">', '<select id="objects" aria-label="Objet du plan" style="width:100%;margin-top:8px"></select><div id="name" hidden>')
replace('<button id="copy">','<button id="swap" aria-pressed="false">Remplacer</button><button id="copy">')
replace('<input class="wide" type="search"', '<div id="swapNotice" hidden><span id="swapName"></span> <button id="keep">Annuler</button></div><input class="wide" type="search"')
replace("b.onclick=()=>add(r.id)", "b.onclick=()=>selectModel(r.id)")
replace("b.textContent='+ '+r.name", "b.textContent=(document.getElementById('swapNotice').hidden?'+ ':'↔ ')+r.name")
replace("+' résultat(s) · touche un nom pour ajouter'", "+($('swapNotice').hidden?' résultat(s) · touche un nom pour ajouter':' résultat(s) · choisis le nouveau modèle')")
replace('</script>',Path('visit.js').read_text()+'\n'+Path('editing.js').read_text()+'\n'+Path('resume.js').read_text()+'\n</script>')
replace('CATALOG_DATA',(src/'catalog.json').read_text().replace('</','<\\/'))
replace('CREDITS_DATA','\n'.join((src/f).read_text() for f in ['VISE-LICENSE','Kerosene-LICENSE']))
replace('WASM_DATA',base64.b64encode((out/'layout.wasm').read_bytes()).decode())
(out/'Leonida-Visite.html').write_text(page)
