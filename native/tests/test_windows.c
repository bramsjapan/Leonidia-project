/* Compile and run beside the built DLL. No game, SDK runtime or user files. */
#ifdef NDEBUG
#undef NDEBUG
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../vendor/modsdk.h"
#define COUNT(a) (sizeof(a)/sizeof((a)[0]))
#include "fake_sdk.h"

static char directory[MAX_PATH*4];
static const char *path_for_mod(modsdk_mod *m){assert(m);return directory;}
typedef int (*Load)(const modsdk_api *,modsdk_mod *);
typedef int (*Read)(int,int,int);
typedef int (*Query)(void);
static modsdk_api api;
static Query balance;
static Read item;
static HMODULE start(const wchar_t *path){
    count=0;on_tick=NULL;
    HMODULE lib=LoadLibraryW(path);
    assert(lib);
    Query result=(Query)(void *)GetProcAddress(lib,"LeonidaStatus");
    Load load=(Load)(void *)GetProcAddress(lib,"modsdk_mod_load");
    balance=(Query)(void *)GetProcAddress(lib,"Balance");
    item=(Read)(void *)GetProcAddress(lib,"ReadItem");
    assert(load&&balance&&item&&result&&result()==0);
    api=fake_api();api.mod_dir=path_for_mod;
    assert(!load(&api,(modsdk_mod *)&g)&&on_tick&&balance()==200000);
    return lib;
}
int main(void){
    wchar_t path[MAX_PATH],root[MAX_PATH],folder[MAX_PATH],initial[MAX_PATH];
    DWORD n=GetFullPathNameW(L"Leonida.dll",MAX_PATH,path,NULL);assert(n&&n<MAX_PATH);
    n=GetCurrentDirectoryW(MAX_PATH,initial);assert(n&&n<MAX_PATH);
    n=GetTempPathW(MAX_PATH,root);assert(n&&n<MAX_PATH-48);
    assert(GetTempFileNameW(root,L"LND",0,folder)&&DeleteFileW(folder));
    wcscat(folder,L" - pi\u00e8ce");
    assert(CreateDirectoryW(folder,NULL));
    assert(WideCharToMultiByte(CP_UTF8,0,folder,-1,directory,sizeof(directory),NULL,NULL));
    assert(SetCurrentDirectoryW(folder));
    HMODULE lib=start(path);
    run("mark");run("quote");run("confirm");assert(balance()==155000);
    run("store");assert(GetFileAttributesW(L"Leonida-A.lnd")!=INVALID_FILE_ATTRIBUTES);
    run("rotate");run("store");assert(item(0,0,4)==15);
    assert(GetFileAttributesW(L"Leonida-B.lnd")!=INVALID_FILE_ATTRIBUTES);
    assert(FreeLibrary(lib));
    lib=start(path);
    run("recall");run("restore");assert(balance()==155000&&item(0,0,4)==15);
    FILE *f=fopen("Leonida-B.lnd","wb");assert(f&&fwrite("BAD",1,3,f)==3&&!fclose(f));
    run("recall");run("restore");assert(item(0,0,4)==0&&strstr(message,"recuperee"));
    f=fopen("Leonida-write.tmp","wb");assert(f&&!fclose(f));
    run("rotate");run("store");assert(strstr(message,"Echec"));
    assert(DeleteFileW(L"Leonida-write.tmp"));
    run("store");assert(strstr(message,"enregistree"));
    run("rotate");run("store");assert(item(0,0,4)==30);
    assert(FreeLibrary(lib));
    lib=start(path);
    run("recall");run("restore");assert(balance()==155000&&item(0,0,4)==30);
    assert(FreeLibrary(lib));
    assert(DeleteFileW(L"Leonida-A.lnd")&&DeleteFileW(L"Leonida-B.lnd"));
    assert(SetCurrentDirectoryW(initial)&&RemoveDirectoryW(folder));
    puts("PASS Win64 LoadLibrary, menu mock, Unicode path, A/B rotation, reload, corruption, busy temp");
    return 0;
}
