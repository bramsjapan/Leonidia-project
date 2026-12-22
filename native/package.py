"""Pack only the compiled DLL, manifest, user guide and license notices."""
import hashlib
from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED
import tomllib

base=Path(__file__).resolve().parent
out=base/'out'
manifest=(base/'mod.toml').read_bytes()
version=tomllib.loads(manifest.decode())['version']
assert version.endswith('.0')
dll=(out/'Leonida.dll').read_bytes()
contents={
    'GUIDE.txt':(base/'README.md').read_bytes(),
    'leonida/Leonida.dll':dll,
    'leonida/mod.toml':manifest,
    'SHA256.txt':(hashlib.sha256(dll).hexdigest()+'  leonida/Leonida.dll\n').encode(),
    'licences/ModSDK.txt':(base/'vendor/LICENSE').read_bytes(),
    **{f'licences/{name}.txt':(base.parent/f'v03/{name}-LICENSE').read_bytes()
       for name in ['VISE','Kerosene']},
}
target=out/f'Leonida-{version[:-2]}-Windows-x64.zip'
with ZipFile(target,'w') as archive:
    for name,value in contents.items():
        archive.writestr(ZipInfo(name),value,compress_type=ZIP_DEFLATED)
with ZipFile(target) as archive:
    assert archive.testzip() is None
    assert {name:archive.read(name) for name in archive.namelist()}==contents
print(target.name,hashlib.sha256(target.read_bytes()).hexdigest())
