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
# Keep display names in the compiled file without addresses or pointer tables.
if any(not r[1].isascii() or not re.fullmatch('[a-zA-Z0-9_]+',r[1]) for r in rows):
    raise ValueError('invalid model name')
(out/'names.inc').write_text(''.join(f'"{r[1]}",\n' for r in rows))
(out/'groups.inc').write_text(','.join(str(r[3]) for r in rows))
# Split long categories to keep the runtime choice controls under 256 lines.
from itertools import groupby
shelves=[]
start=1
for g,part in groupby(rows,lambda r:r[3]):
    n=sum(1 for _ in part)
    for pos in range(0,n,100):
        shelves.append((g,groups[g]+' '+str(1+pos//100)+'/'+str((n+99)//100),start+pos,min(n-pos,100)))
    start+=n
shelves.sort(key=lambda t:({6:0,8:1,9:2,4:3,7:4}.get(t[0],5),t[0],t[2]))
(out/'shelves.inc').write_text(''.join(f'{{{json.dumps(name,ensure_ascii=False)},{first},{n}}},\n' for _,name,first,n in shelves))
