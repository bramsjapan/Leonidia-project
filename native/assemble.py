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
replace('Plan hors jeu · 0.3 · Vue schématique','Essai hors jeu · 0.4 · Aucun argent réel')
replace('<article><section>', Path('visit.html').read_text()+'<article><section>')
replace('<div id="nums"', '<small id="projection"></small><div id="nums"')
replace('<footer>', '''<footer><details id="advanced"><summary>Transfert vers la DLL expérimentale</summary>
Le fichier JSON conserve les plans et les favoris. La configuration du module facultatif contient seulement les placements.
Les positions du jeu restent à vérifier. Les achats de test ne sont jamais exportés.<br>
<button id="sdk">Exporter config.toml</button></details>''')
replace("const e=new WebAssembly.Instance(new WebAssembly.Module(Uint8Array.from(atob('WASM_DATA'),c=>c.charCodeAt(0)))).exports;",
        "const wasmModule=new WebAssembly.Module(Uint8Array.from(atob('WASM_DATA'),c=>c.charCodeAt(0)));const e=new WebAssembly.Instance(wasmModule).exports;")
replace('</script>',Path('visit.js').read_text()+'\n</script>')
replace('CATALOG_DATA',(src/'catalog.json').read_text().replace('</','<\\/'))
replace('CREDITS_DATA','\n'.join((src/f).read_text() for f in ['VISE-LICENSE','Kerosene-LICENSE']))
replace('WASM_DATA',base64.b64encode((out/'layout.wasm').read_bytes()).decode())
(out/'Leonida-Visite.html').write_text(page)
