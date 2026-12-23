// Isolated test of the actual ASI. The test directory contains only our
// inert API double and the plugin. No VODKA or real ViceHook in this process.
#include <windows.h>
#include <cstdio>
extern "C" __declspec(dllimport) int exercise(HMODULE);
int main(){
    HMODULE plugin=LoadLibraryW(L".\\LeonidaToolz.asi");
    if(!plugin){
        std::printf("LoadLibrary error %lu\n",GetLastError());
        return 1;
    }
    int result=exercise(plugin);
    if(!FreeLibrary(plugin)||exercise(nullptr)!=0)return 9;
    if(!result)std::puts("PASS: plugin imports, registration, version check, two waits, cleanup and unload");
    return result;
}
