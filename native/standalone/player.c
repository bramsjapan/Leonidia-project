/* Read-only player transform for the single-player title already loaded by
 * VODKA 0.8.1. Layout adapted from sizzlins/gtavimap-native, src/live.rs
 * (649376450793b6d071e26701f9f4b766ef2c6835), MIT, see GTAVIMap-LICENSE.txt.
 * Never open another process, search memory, write to the title, or call it. */
#include <stdint.h>
#include <string.h>
typedef struct { Point p; Basis forward; Person actor; } Observation;
enum Signal { NO_IMAGE, OTHER_BUILD, NO_PLAYER, UNSTABLE, TRACKING };
static enum Signal signal_state;
static Observation observed;
static ULONGLONG refresh_at;
typedef struct { float x,y,z,pad; } Axis;
typedef struct { Axis axes[3]; float x,y,z; int16_t sx,sy; } Transform;
_Static_assert(sizeof(Transform)==64 && sizeof(uintptr_t)==8,"x64 game layout");

static int supported(const unsigned char header[4096]){
    IMAGE_DOS_HEADER dos;
    IMAGE_NT_HEADERS64 nt;
    memcpy(&dos,header,sizeof dos);
    if(dos.e_magic!=IMAGE_DOS_SIGNATURE||dos.e_lfanew<64||
       (unsigned)dos.e_lfanew>4096-sizeof nt)return 0;
    memcpy(&nt,header+dos.e_lfanew,sizeof nt);
    return nt.Signature==IMAGE_NT_SIGNATURE && nt.FileHeader.Machine==IMAGE_FILE_MACHINE_AMD64 &&
        nt.FileHeader.TimeDateStamp==1794606036u && nt.OptionalHeader.Magic==IMAGE_NT_OPTIONAL_HDR64_MAGIC &&
        nt.OptionalHeader.SizeOfImage==184995840u;
}
static int unpack_player(const unsigned char data[128],uintptr_t id,Observation *out){
    if(!id||data[0x30]!=3)return 0;
    Transform t;
    memcpy(&t,data+0x40,sizeof t);
    for(int i=0;i<3;i++)for(int j=0;j<=i;j++){
        Axis a=t.axes[i],b=t.axes[j];
        double d=a.x*b.x+a.y*b.y+a.z*b.z;
        if(i==j?!(d>=0.85&&d<=1.15):!(d>=-0.08&&d<=0.08))return 0;
    }
    Point p={32.0*t.sx+t.x,32.0*t.sy+t.y,t.z};
    double x=t.axes[1].x,y=t.axes[1].y,len=__builtin_sqrt(x*x+y*y);
    if(!sample_ok(p)||p.x< -15872||p.x>8704||p.y< -11264||p.y>13312||
       p.z< -500||p.z>5000||!(len>0.5))return 0;
    *out=(Observation){p,{x/len,y/len},{id,0}};
    return 1;
}
static int copy_local(uintptr_t address,void *dst,size_t bytes){
    SIZE_T got=0;
    return ReadProcessMemory(GetCurrentProcess(),(const void *)address,dst,bytes,&got)&&got==bytes;
}
static enum Signal read_ped(uintptr_t slot,Observation *out){
    uintptr_t first=0,second=0;
    unsigned char data[128];
    if(!copy_local(slot,&first,sizeof first)||first<65536||(first&7)||
       !copy_local(first,data,sizeof data))return NO_PLAYER;
    if(!copy_local(slot,&second,sizeof second)||first!=second||
       !unpack_player(data,first,out))return UNSTABLE;
    return TRACKING;
}
#ifdef LEONIDA_TEST
static uintptr_t fixture_slot;
#endif
static enum Signal observe(Observation *out){
#ifdef LEONIDA_TEST
    if(fixture_slot)return read_ped(fixture_slot,out);
#endif
    uintptr_t base=(uintptr_t)GetModuleHandleW(L"larp-image-b99f876b74d4a77f.dll");
    if(!base)return NO_IMAGE;
    unsigned char header[4096];
    if(!copy_local(base,header,sizeof header)||!supported(header))return OTHER_BUILD;
    return read_ped(base+0x0ab56e38u,out);
}
static const wchar_t *signal_label(void){
    switch(signal_state){
    case TRACKING:return L"Position reçue";
    case NO_IMAGE:return L"Module du jeu non trouvé";
    case OTHER_BUILD:return L"Version incompatible";
    case NO_PLAYER:return L"Personnage indisponible";
    default:return L"Position non vérifiée";
    }
}
static void refresh_player(ULONGLONG now){
    observed=(Observation){0};
    signal_state=observe(&observed);
    refresh_at=now+250;
    if(offer.active&&(signal_state!=TRACKING||!same(observed.actor,owner)))CancelVisit();
}
