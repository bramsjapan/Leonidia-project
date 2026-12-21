set -eu
python3 -c 'import json;print("".join("0x"+r[0]+"ULL,\n" for r in json.load(open("catalog.json"))[1]))' > models.inc
zig cc -target x86_64-windows-gnu -O1 -fno-stack-protector -ffreestanding -c leonida.c -o leonida.obj
zig lld-link /dll /noimplib /nodefaultlib /entry:DllMainCRTStartup /out:Leonida.dll leonida.obj
zig cc -target wasm32-freestanding -Oz -nostdlib -Wl,--no-entry -Wl,--export-dynamic -o layout.wasm layout.c
python3 assemble.py
