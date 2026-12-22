#!/bin/sh
set -eu
cd "$(dirname "$0")"
python3 prepare.py
zig cc -target x86_64-windows-gnu -O2 -Wall -Wextra -Werror -fno-stack-protector -ffreestanding -fno-math-errno -Iout -c plugin.c -o out/leonida.obj
zig dlltool -m i386:x86-64 -d windows.def -l out/windows.lib
zig lld-link /dll /noimplib /nodefaultlib /timestamp:0 /entry:DllMainCRTStartup /out:out/Leonida.dll out/leonida.obj out/windows.lib
zig cc -target wasm32-freestanding -Oz -fno-math-errno -Iout -nostdlib -Wl,--no-entry,--export=ModelCount,--export=ModelHash,--export=FindModel,--export=ReadItem,--export=SetItem,--export=RemoveItem,--export=HistoryStep,--export=BeginLayout,--export=StageItem,--export=EndLayout,--export=Visit,--export=HouseState,--export=DistanceCm,--export=Balance,--export=Quote,--export=WorldField,--export=MoveHere,--export=CancelVisit,--export=PlanBuffer,--export=AcceptPlan,--export=SaveSnapshot,--export=LoadDemo,--export=Measure,--export=Clearance -o out/layout.wasm portable.c
python3 assemble.py
