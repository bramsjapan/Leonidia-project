"""Generate lookup tables and a tiny demonstration plan. No network access."""
from pathlib import Path
import json,re
base=Path('../v03')
out=Path('out')
out.mkdir(exist_ok=True)
groups,rows=json.loads((base/'catalog.json').read_text())
hashes=[r[0] for r in rows]
if len(hashes)!=4774 or len(set(hashes))!=len(hashes) or not all(re.fullmatch('[A-F0-9]{16}',k) for k in hashes):
    raise ValueError('catalogue incohérent')
(out/'models.inc').write_text(''.join(f'0x{k}ULL,\n' for k in hashes))
# Use hashes, never depend on the ordering of the catalogue.
table={model:hash for hash,model,title,category in rows}
parts=['L1;']
for s,(m,x,y,a) in enumerate([('sofa_01a_3s',500,540,0),('table_coffee_01a',500,400,0),
                            ('tv_01a',500,130,180),('light_floor_lamp_01a',250,540,0)]):
    parts.append(f"{0},{s},{table['prop_am_'+m]},{x},{y},0,{a};")
(out/'salon.inc').write_text(json.dumps(''.join(parts))+'\n')
