import re, json, pathlib, sys
from pathlib import Path
src=Path(sys.argv[1]).read_text()
groups=re.findall(r'\{"([^"]+)", (\d+)u, (\d+)u\}',src)
items=re.findall(r'\{0x([A-F0-9]{16})ULL, "([^"]+)", "([^"]+)"\}',src)
fr="Plage et eau|Matériaux|Rangements et caisses|Portes et fenêtres|Électronique et bureau|Alimentation|Mobilier|Jardin|Maison et déco|Éclairage|Divers|Travaux et barrières|Toits et équipements|Commerces|Panneaux et drapeaux|Sport|Atelier|Objets de valeur et contrebande|Véhicules et pièces".split('|')
assert len(groups)==len(fr) and len(items)==4774==len(set(r[0] for r in items))==len(set(r[1] for r in items))
data=[]
for i,(_,start,n) in enumerate(groups):
 assert int(start)==len(data)
 data.extend([*r,i] for r in items[int(start):int(start)+int(n)])
assert len(data)==len(items)
Path('catalog.json').write_text(json.dumps([fr,data],ensure_ascii=False))
