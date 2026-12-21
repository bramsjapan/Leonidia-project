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
