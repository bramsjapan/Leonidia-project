set -eu
zig cc -target x86_64-windows-gnu -O1 -fno-stack-protector -ffreestanding -c leonida.c -o leonida.obj
zig lld-link /dll /noimplib /nodefaultlib /entry:DllMainCRTStartup /out:Leonida.dll leonida.obj
