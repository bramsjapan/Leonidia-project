// Only built into the isolated test directory. No native implementation.
#include <windows.h>
#include <cstdint>
#include <cstring>
#define API extern "C" __declspec(dllexport)
using Script=void(*)();
static Script run=nullptr,cleanup=nullptr;
static HMODULE registered=nullptr,owner=nullptr;
static void* host=nullptr;
static unsigned waits=0,natives=0;
static uint32_t version=0;
static bool rejected=false,started=false;
API void scriptRegister(HMODULE m,Script f){registered=m;run=f;}
API void unloadHandlerRegister(HMODULE m,Script f){owner=m;cleanup=f;}
API void scriptUnregister(HMODULE m){if(m==registered){registered=nullptr;run=nullptr;}}
API void scriptWait(DWORD){++waits;SwitchToFiber(host);}
API uint32_t getGameVersion(){return version;}
API void logLine(const char* line){
    if(std::strstr(line,"incompatible"))rejected=true;
    if(std::strstr(line,"F6 menu"))started=true;
}
API BOOL getMouseState(void*){return FALSE;}
API void drawRect(float,float,float,float,uint32_t){}
API void drawText(const char*,float,float,float,uint32_t,int){}
API void blockGameKey(int){}
API void blockGameInput(uint32_t){}
API void nativeInit(uint64_t){++natives;}
API void nativePush64(uint64_t){}
API uint64_t* nativeCall(){static uint64_t zero[2]={};return zero;}
static void WINAPI invoke(void*){
    run();
    SwitchToFiber(host);
}
API int exercise(HMODULE m){
    if(!m)return registered||run?8:0;
    if(registered!=m||owner!=m||!run||!cleanup)return 2;
    host=ConvertThreadToFiber(nullptr);
    if(!host)return 3;
    auto wrong=CreateFiber(0,invoke,nullptr);
    if(!wrong)return 4;
    SwitchToFiber(wrong);
    DeleteFiber(wrong);
    if(!rejected||waits||started||natives)return 5;
    version=1794606036;
    auto tick=CreateFiber(0,invoke,nullptr);
    if(!tick)return 6;
    SwitchToFiber(tick);
    if(waits!=1||!started)return 7;
    SwitchToFiber(tick);
    cleanup();
    DeleteFiber(tick);
    ConvertFiberToThread();
    return waits==2&&!natives?0:10;
}
