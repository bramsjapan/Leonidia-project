import pefile,struct
from unicorn import Uc,UC_ARCH_X86,UC_MODE_64
from unicorn.x86_const import UC_X86_REG_RSP,UC_X86_REG_RAX,UC_X86_REG_RCX,UC_X86_REG_RDX,UC_X86_REG_RIP
pe=pefile.PE('Leonida.dll')
h=pe.OPTIONAL_HEADER
assert pe.FILE_HEADER.Machine==0x8664 and pe.FILE_HEADER.Characteristics&0x2000
assert not h.DATA_DIRECTORY[1].Size and not h.DATA_DIRECTORY[13].Size
exports={e.name.decode():e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols}
assert h.AddressOfEntryPoint==exports['DllMainCRTStartup']
u=Uc(UC_ARCH_X86,UC_MODE_64)
base=h.ImageBase
u.mem_map(base,h.SizeOfImage)
u.mem_write(base,pe.get_memory_mapped_image())
u.mem_map(0x100000,0x10000)
def call(name,reason=0):
    sp=0x10ff08
    u.mem_write(sp,struct.pack('<Q',0x100000))
    u.reg_write(UC_X86_REG_RSP,sp)
    u.reg_write(UC_X86_REG_RCX,base)
    u.reg_write(UC_X86_REG_RDX,reason)
    u.emu_start(base+exports[name],0x100000,count=100000)
    assert u.reg_read(UC_X86_REG_RIP)==0x100000
    return u.reg_read(UC_X86_REG_RAX)&0xffffffff
assert call('LeonidaStatus')==0xffffffff
assert call('DllMainCRTStartup',1)==1
assert call('LeonidaStatus')==0 and call('LeonidaSelfTest')==0
for reason in (2,3,0): assert call('DllMainCRTStartup',reason)==1
print('PASS PE64 / no imports / attach / self-test / thread events / detach (Unicorn)')
import json,sys
from unicorn.x86_const import UC_X86_REG_R8,UC_X86_REG_R9
def invoke(name,*args):
    sp=0x10ff08
    u.mem_write(sp,struct.pack('<Q',0x100000))
    u.reg_write(UC_X86_REG_RSP,sp)
    for reg,val in zip([UC_X86_REG_RCX,UC_X86_REG_RDX,UC_X86_REG_R8,UC_X86_REG_R9],args):
        u.reg_write(reg,val)
    for i,val in enumerate(args[4:]):
        u.mem_write(sp+40+8*i,struct.pack('<q',val))
    u.emu_start(base+exports[name],0x100000,count=150000)
    assert u.reg_read(UC_X86_REG_RIP)==0x100000
    return u.reg_read(UC_X86_REG_RAX)
rows=json.load(open('catalog.json'))[1]
assert invoke('ModelCount')==len(rows)==4774
for idx in (1,1986,2405,4774):
    assert invoke('ModelHash',idx)==int(rows[idx-1][0],16)
    assert invoke('FindModel',int(rows[idx-1][0],16))==idx
assert invoke('SetItem',0,0,1,100,100,0,15)==1
assert invoke('SetItem',0,1,2,100,100,0,30)==0
assert invoke('SetItem',1,1,2,100,100,0,30)==1
assert invoke('ReadItem',1,1,4)==30
assert invoke('RemoveItem',0,0)==1
assert invoke('HistoryStep',0)==0 and invoke('ReadItem',0,0,0)==1
assert invoke('HistoryStep',1)==0 and invoke('ReadItem',0,0,0)==0
invoke('BeginLayout')
assert invoke('StageItem',0,0,4775,10,20,30,40)==0
assert invoke('EndLayout',1)==0 and invoke('ReadItem',1,1,0)==2
print("PASS native layout, catalogue, history, rollback")
if len(sys.argv)>1:
    plan=json.load(open(sys.argv[1]))
    assert plan['format']=='Leonida-1' and len(plan['homes'])==3
    invoke('BeginLayout')
    expected={}
    for h,room in enumerate(plan['homes']):
        for s,key,x,y,z,yaw in room:
            assert len(key)==16 and all(type(v)==int and abs(v)<=10000 for v in [s,x,y,z,yaw])
            mid=invoke('FindModel',int(key,16))
            assert mid and invoke('StageItem',h,s,mid,x,y,z,yaw)==1
            expected[h,s]=[mid,x,y,z,yaw]
    assert invoke('EndLayout',1)==1
    for h in range(3):
        for s in range(64):
            for i,v in enumerate(expected.get((h,s),[0]*5)):
                assert invoke('ReadItem',h,s,i)&0xffffffff==v&0xffffffff
    print("PASS JSON -> Python -> emulated DLL, 192 slots,",len(expected),"items")
