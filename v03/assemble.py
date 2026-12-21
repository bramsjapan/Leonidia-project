from pathlib import Path
from base64 import b64encode
read=lambda p:Path(p).read_text()
def tpl(tag,p):return read(p).replace('</','<\\/')
Path('Leonida-Atelier.html').write_text(read('template.html').replace('CATALOG_DATA',tpl('', 'catalog.json')).replace('WASM_DATA',b64encode(Path('layout.wasm').read_bytes()).decode()).replace('CREDITS_DATA',read('VISE-LICENSE')+'\n'+read('Kerosene-LICENSE')))
