"""Consume the actual mobile editor output directly in the Windows image."""
import json,struct,tomllib
from pathlib import Path
import pefile
from unicorn import Uc,UC_ARCH_X86,UC_MODE_64
from unicorn.x86_const import (UC_X86_REG_RSP,UC_X86_REG_RAX,UC_X86_REG_RCX,
    UC_X86_REG_RDX,UC_X86_REG_R8,UC_X86_REG_R9,UC_X86_REG_RIP)
out=Path('out')
def instance():
    pe=pefile.PE(str(out/'Leonida.dll'))
    header=pe.OPTIONAL_HEADER
    assert pe.FILE_HEADER.Machine==0x8664 and pe.FILE_HEADER.Characteristics&0x2000
    assert not header.DATA_DIRECTORY[13].Size and len(pe.DIRECTORY_ENTRY_IMPORT)==1
    kernel=pe.DIRECTORY_ENTRY_IMPORT[0]
    assert kernel.dll.upper()==b'KERNEL32.DLL'
    assert {i.name.decode() for i in kernel.imports}==set(Path("windows.def").read_text().splitlines()[2:])
    exports={e.name.decode():e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols}
    assert header.AddressOfEntryPoint==exports['DllMainCRTStartup']
    emu=Uc(UC_ARCH_X86,UC_MODE_64)
    base=header.ImageBase
    emu.mem_map(base,header.SizeOfImage)
    emu.mem_write(base,pe.get_memory_mapped_image())
    emu.mem_map(0x100000,0x10000)
    def call(name,*args):
        sp=0x10fe08
        emu.mem_write(sp,struct.pack('<Q',0x100000))
        emu.reg_write(UC_X86_REG_RSP,sp)
        for reg,val in zip([UC_X86_REG_RCX,UC_X86_REG_RDX,UC_X86_REG_R8,UC_X86_REG_R9],args):
            emu.reg_write(reg,val)
        for i,val in enumerate(args[4:]):
            emu.mem_write(sp+40+8*i,struct.pack('<d' if isinstance(val,float) else '<Q',val))
        emu.emu_start(base+exports[name],0x100000,count=10000000)
        assert emu.reg_read(UC_X86_REG_RIP)==0x100000,name
        return emu.reg_read(UC_X86_REG_RAX)
    return emu,call

emu,call=instance()
assert call('DllMainCRTStartup',0,1,0)==1 and call('LeonidaStatus')==0
assert call('modsdk_mod_api')==0x10007 and call('modsdk_mod_load',0,0)==1
assert call('ModelCount')==4774
model_ids={row[0]:i+1 for i,row in enumerate(json.loads(Path('../v03/catalog.json').read_text())[1])}
ptr=call('PlanBuffer')
def send(data):
    emu.mem_write(ptr,data)
    return call('AcceptPlan',len(data))
plan=tomllib.loads((out/'config.toml').read_text())['plan'].encode('ascii')
assert send(plan)==1
assert send(plan+b'2,0,NOTAHASH;')==0
expected={}
for h,room in enumerate(json.loads((out/'plan.json').read_text())['homes']):
    for s,k,x,y,z,yaw in room:expected[h,s]=[model_ids[k],x,y,z,yaw]
assert len(expected)==5
for h in range(3):
    for s in range(64):
        for i,v in enumerate(expected.get((h,s),[0]*5)):
            assert call('ReadItem',h,s,i)&0xffffffff==v&0xffffffff
def visit(cmd,t):
    return call('Visit',0,cmd,123,456,t,100.,100.,5.,0.,1.)
assert visit(1,100)==0 and visit(2,200)==12 and visit(3,350)==0
assert call('Balance')==155000
assert [call('WorldField',0,0,i) for i in range(3)]==[10030,10260,500]
assert visit(3,355)==13 and call('Balance')==155000
size=call('SaveSnapshot',1,27)
assert 143<=size<12288
saved=bytes(emu.mem_read(ptr,size))
assert visit(2,420)==12 and visit(3,500)==0 and call('Balance')==191000
emu.mem_write(ptr,saved[:30]+b'!'+saved[31:])
assert not call('LoadDemo',size) and call('Balance')==191000
emu.mem_write(ptr,saved)
assert call('LoadDemo',size)==1 and call('Balance')==155000
mobile=(out/'mobile.lnd').read_bytes()
emu.mem_write(ptr,mobile)
assert call('LoadDemo',len(mobile))==1 and call('Balance')==66000 and call('HouseState',1)==2
assert call('DllMainCRTStartup',0,0,0)==1
print('PASS PE64 / Kernel32 file API only / self-test / browser TOML -> 192 slots / rollback / offer / projection')
