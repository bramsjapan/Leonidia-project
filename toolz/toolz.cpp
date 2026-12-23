#include "natives.h"
#include "records.h"
#include <cstdio>
#include <string>
#include <limits>
#include <iterator>

namespace toolz {
static HMODULE self;
static Vector3 vec(Point p){return {p.x,p.y,p.z};}
static Point point(Vector3 v){return {v.x,v.y,v.z};}
struct Game {
    Ped ped{};
    bool exists()const{return ped.valid()&&ENTITY::DOES_ENTITY_EXIST(ped);}
    bool sameActor()const{
        return exists()&&ped==PLAYER::PLAYER_PED_ID()&&!ENTITY::IS_ENTITY_DEAD(ped)&&
            !PED::IS_PED_IN_ANY_VEHICLE(ped,FALSE,FALSE,FALSE)&&!STREAMING::IS_PLAYER_SWITCH_IN_PROGRESS();
    }
    bool available()const{
        return sameActor()&&CAM::IS_GAMEPLAY_CAM_RENDERING()&&!PED::IS_PED_RAGDOLL(ped)&&
            !ENTITY::GET_ENTITY_COLLISION_DISABLED(ped)&&!ENTITY::_IS_ENTITY_FROZEN(ped)&&
            !ENTITY::IS_ENTITY_IN_AIR(ped)&&!ENTITY::IS_ENTITY_IN_WATER(ped)&&loaded();
    }
    Point position()const{return point(ENTITY::GET_ENTITY_COORDS(ped,FALSE));}
    bool loaded()const{return ENTITY::HAS_COLLISION_LOADED_AROUND_ENTITY(ped)!=FALSE;}
    void request(Point p){STREAMING::REQUEST_COLLISION_AT_COORD(vec(p));}
    void freeze(bool on){ENTITY::FREEZE_ENTITY_POSITION(ped,on);}
    void collide(bool on){ENTITY::SET_ENTITY_COLLISION(ped,on,on,FALSE);}
    void move(Point p){
        ENTITY::SET_ENTITY_VELOCITY(ped,Vector3{});
        ENTITY::SET_ENTITY_COORDS_NO_OFFSET(ped,vec(p),FALSE,FALSE,FALSE,0.f);
    }
    bool ground(Point p,float& z){
        alignas(16) float height[4]={std::numeric_limits<float>::quiet_NaN()};
        alignas(16) float normal[4]={};
        p.z=1000.f;
        bool ok=MISC::GET_GROUND_Z_AND_NORMAL_FOR_3D_COORD(vec(p),
              reinterpret_cast<Any>(height),reinterpret_cast<Any>(normal))!=FALSE;
        z=height[0];return ok&&std::isfinite(z);
    }
};
static Travel trip;
static Game game;
static Favorites fav;
static Homes homes;
static std::wstring dir;
static DWORD readFile(const wchar_t* name,void* data,DWORD capacity){
    if(dir.empty())return 0;
    HANDLE h=CreateFileW((dir+name).c_str(),GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_DELETE,
        nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);
    if(h==INVALID_HANDLE_VALUE)return 0;
    DWORD size=0;
    LARGE_INTEGER n{};
    if(!GetFileSizeEx(h,&n)||n.QuadPart<=0||n.QuadPart>capacity||
       !ReadFile(h,data,capacity,&size,nullptr)||size!=n.QuadPart)size=0;
    CloseHandle(h);return size;
}
static void readHomes(){
    static uint8_t bytes[12288];
    unsigned latest=0;homes={};
    for(auto name:{L"Leonida-Plan-A.lnd",L"Leonida-Plan-B.lnd"}){
        Homes candidate;
        unsigned seq=doors(bytes,readFile(name,bytes,sizeof bytes),candidate);
        if(seq>latest){homes=candidate;latest=seq;}
    }
}
static bool save(int index,Point p){
    if(dir.empty()||!valid(p))return false;
    auto tmp=dir+L"LeonidaToolz.tmp",path=dir+L"LeonidaToolz.fav";
    HANDLE h=CreateFileW(tmp.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
    if(h==INVALID_HANDLE_VALUE)return false;
    auto next=fav;next.points[index]=p;next.checksum=next.hash();
    DWORD n=0;
    bool ok=WriteFile(h,&next,sizeof next,&n,nullptr)&&n==sizeof next&&FlushFileBuffers(h);
    if(!CloseHandle(h))ok=false;
    if(ok&&MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){
        fav=next;return true;
    }
    DeleteFileW(tmp.c_str());return false;
}

enum Row { GPS,LANDMARK,HOME,FAVORITE,SAVE,BACK,FLY,SPEED,ROWS };
static const char* labels[]={"Point GPS","Destinations","Entrees A2","Mes reperes","Sauver ici","Position precedente","NoClip","Vitesse de vol"};
static const char* properties[]={"Studio","Maison","Villa"};
static const float speeds[]={1.5f,4.f,10.f,25.f,60.f};
static int row=0,place=0,slot=0,home=1,speed=1;
static bool panel=false;
static Time noticeEnd=0,confirmEnd=0;
static void message(const char* s,Time t){trip.message=s;noticeEnd=t+3500;}
static bool down(int key){return (GetAsyncKeyState(key)&0x8000)!=0;}
static bool held[256]{};
static bool pressed(int k){
    bool v=down(k),fresh=v&&!held[k];held[k]=v;return fresh;
}
static void cycle(int d){
    if(row==LANDMARK)place=(place+d+count)%count;
    if(row==HOME)home=(home+d+3)%3;
    if(row==SAVE||row==FAVORITE)slot=(slot+d+8)%8;
    if(row==SPEED)speed=(speed+d+5)%5;
}
static void action(Time now){
    game.ped=PLAYER::PLAYER_PED_ID();
    Point target{};
    switch(row){
    case GPS:
        if(!HUD::IS_WAYPOINT_ACTIVE()){message("Place un point sur la carte",now);return;}
        target=point(MAP::_GET_WAYPOINT_COORDS());target.z=0;break;
    case LANDMARK:target=places[place].point;break;
    case HOME:target=homes[home];break;
    case FAVORITE:target=fav.points[slot];break;
    case BACK:target=trip.previous;break;
    case SAVE:
        if(!game.available()){message("A pied, au sol, en mode libre",now);return;}
        if(valid(fav.points[slot])&&now>=confirmEnd){
            confirmEnd=now+4000;message("Entree a nouveau pour remplacer",now);return;
        }
        confirmEnd=0;
        message(save(slot,game.position())?"Repere enregistre":"Echec de sauvegarde",now);return;
    case SPEED:cycle(1);return;
    case FLY:break;
    default:return;
    }
    if(row!=FLY&&!valid(target)){message("Aucune position disponible",now);return;}
    bool recorded=row==FAVORITE||row==BACK||row==HOME||(row==LANDMARK&&place==0);
    trip.begin(game,target,row==FLY,recorded,now);
    noticeEnd=now+3500;
    if(trip.active())panel=false;
}
static void paint(Time now){
    constexpr uint32_t mint=0x5DE5BAFF,ink=0x101923FF,white=0xEDF6FFFF;
    char line[128];
    if(panel){
        drawRect(.025f,.14f,.298f,.474f,ink);
        drawRect(.025f,.14f,.003f,.474f,mint);
        drawText("LEONIDA   /   TOOLZ",.041f,.155f,.026f,mint,0);
        drawText("SOLO     T1",.308f,.16f,.015f,white,2);
        for(int i=0;i<ROWS;i++){
            float y=.201f+.042f*i;
            if(row==i)drawRect(.034f,y,.28f,.039f,mint);
            auto color=row==i?ink:white;
            drawText(labels[i],.042f,y+.008f,.018f,color,0);
            line[0]=0;
            switch(i){
            case LANDMARK:std::snprintf(line,sizeof line,"< %s >",places[place].title);break;
            case HOME:std::snprintf(line,sizeof line,"%s%s",properties[home],valid(homes[home])?"":"  -");break;
            case FAVORITE:case SAVE:std::snprintf(line,sizeof line,"%02d   %s",slot+1,valid(fav.points[slot])?"memorise":"vide");break;
            case BACK:if(!valid(trip.previous))std::snprintf(line,sizeof line,"-");break;
            case FLY:std::snprintf(line,sizeof line,"F3");break;
            case SPEED:std::snprintf(line,sizeof line,"%.1f m/s",speeds[speed]);break;
            }
            if(line[0])drawText(line,.305f,y+.008f,.016f,color,2);
        }
        auto p=PLAYER::PLAYER_PED_ID();
        if(p.valid()&&ENTITY::DOES_ENTITY_EXIST(p)){
            auto at=ENTITY::GET_ENTITY_COORDS(p,FALSE);
            std::snprintf(line,sizeof line,"X %.2f     Y %.2f     Z %.2f",at.x,at.y,at.z);
            drawText(line,.042f,.546f,.016f,mint,0);
        }
        drawText("Fleches : choisir     Entree : valider     F6 : fermer",.042f,.58f,.015f,white,0);
    }
    if(trip.active()||now<noticeEnd){
        drawRect(.265f,.075f,.47f,.078f,ink);
        if(trip.mode==Mode::flight){
            std::snprintf(line,sizeof line,"NOCLIP    %.1f m/s    |    %s",speeds[speed],trip.message);
            drawText(line,.5f,.081f,.018f,mint,1);
            drawText("ZQSD   Espace / Ctrl   Maj x3   Molette   F3 poser   Retour arriere : origine",.5f,.114f,.016f,white,1);
        }else{
            drawText(trip.message,.5f,.09f,.019f,mint,1);
            if(trip.active())drawText("Retour arriere : annuler",.5f,.12f,.015f,white,1);
        }
    }
}
static void cleanup(){trip.emergency(game);}
static void run(){
    if(getGameVersion()!=1794606036u){
        logLine("Leonida Toolz T1: version incompatible, module inactif");
        return;
    }
    logLine("Leonida Toolz T1: F6 menu / F3 NoClip");
    wchar_t path[1024];
    DWORD size=GetModuleFileNameW(self,path,1024);
    if(size&&size<1024){
        dir.assign(path,size);dir.resize(dir.find_last_of(L"\\/")+1);
        Favorites temp;
        if(readFile(L"LeonidaToolz.fav",&temp,sizeof temp)==sizeof temp&&temp.ok())fav=temp;
    }
    Time last=GetTickCount64();
    int wheel=0;
    bool focused=false;
    for(;;){
        WAIT(0);
        Time now=GetTickCount64();
        float dt=float(now-last)*.001f;last=now;
        DWORD pid=0;GetWindowThreadProcessId(GetForegroundWindow(),&pid);
        VhMouse mouse{};mouse.size=sizeof mouse;
        bool mouseOk=getMouseState(&mouse)!=FALSE;
        if(pid!=GetCurrentProcessId()){
            if(trip.active()){trip.back(game,now);trip.tick(game,now);}
            panel=false;focused=false;confirmEnd=0;continue;
        }
        if(!focused){
            for(int key:{VK_F6,VK_F3,VK_BACK,VK_UP,VK_DOWN,VK_LEFT,VK_RIGHT,VK_RETURN})held[key]=down(key);
            wheel=mouse.wheel;focused=true;
        }
        bool toggle=pressed(VK_F6),fly=pressed(VK_F3),back=pressed(VK_BACK);
        bool up=pressed(VK_UP),dn=pressed(VK_DOWN),left=pressed(VK_LEFT),right=pressed(VK_RIGHT),ok=pressed(VK_RETURN);
        if(trip.active()){
            blockGameInput(VH_BLOCK_KEYBOARD|VH_BLOCK_MOUSE);
            if(back)trip.back(game,now);
            if(trip.mode==Mode::flight&&game.sameActor()){
                if(fly)trip.land(game,now);
                else{
                    if(mouseOk&&wheel!=mouse.wheel)speed=std::clamp(speed+(mouse.wheel>wheel?1:-1),0,4);
                    if(right||left)speed=std::clamp(speed+(right?1:-1),0,4);
                    float yaw=CAM::GET_GAMEPLAY_CAM_ROT(2).z;
                    trip.target=step(trip.target,yaw,float((down('Z')||down('W'))-down('S')),
                        float(down('D')-(down('Q')||down('A'))),float(down(VK_SPACE)-down(VK_CONTROL)),
                        speeds[speed]*(down(VK_SHIFT)?3.f:1.f),dt);
                }
            }
            trip.tick(game,now);noticeEnd=now+2600;
        }else if(fly){
            row=FLY;confirmEnd=0;action(now);
        }else if(toggle||(back&&panel)){
            panel=!panel;confirmEnd=0;
            if(panel)readHomes();
        }else if(panel){
            for(int k:{VK_UP,VK_DOWN,VK_LEFT,VK_RIGHT,VK_BACK,VK_RETURN})blockGameKey(k);
            if(up||dn||left||right)confirmEnd=0;
            if(up||dn)row=(row+(dn?1:ROWS-1))%ROWS;
            else if(left||right)cycle(right?1:-1);
            else if(ok)action(now);
        }
        if(mouseOk)wheel=mouse.wheel;
        paint(now);
    }
}
}
BOOL APIENTRY DllMain(HMODULE m,DWORD reason,LPVOID){
    if(reason==DLL_PROCESS_ATTACH){
        toolz::self=m;
        scriptRegister(m,toolz::run);
        unloadHandlerRegister(m,toolz::cleanup);
    }
    if(reason==DLL_PROCESS_DETACH)scriptUnregister(m);
    return TRUE;
}
