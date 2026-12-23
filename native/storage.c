/* Explicit, local rehearsal save. Two rotating copies, newest valid one wins.
 * No GTA story-save access. File names never come from the plan or user text. */
enum { FILE_ERROR=-1, MISSING=0, BAD_FILE=-2 };
static const char *slot_name(int slot){
#ifdef LEONIDA_STANDALONE
    return slot==0?"Leonida-Plan-A.lnd":slot==1?"Leonida-Plan-B.lnd":"Leonida-Plan.tmp";
#else
    return slot==0?"Leonida-A.lnd":slot==1?"Leonida-B.lnd":"Leonida-write.tmp";
#endif
}
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
static int file_path(int slot,wchar_t *out){
#ifdef LEONIDA_STANDALONE
    DWORD n=GetModuleFileNameW(plan_module,out,480);
    if(!n||n>=480)return 0;
    while(n&&out[n-1]!=L'\\')n--;
    if(!n)return 0;
#else
    if(!sdk->mod_dir)return 0;
    const char *root=sdk->mod_dir(me);
    if(!root || !root[0])return 0;
    int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,root,-1,out,480);
    if(n<4 || out[1]!=L':' || (out[2]!=L'/'&&out[2]!=L'\\'))return 0;
    out[n-1]=L'\\';
#endif
    for(const char *p=slot_name(slot);*p;p++)out[n++]=(wchar_t)*p;
    out[n]=0;return 1;
}
static int read_slot(int slot){
    wchar_t file[512];
    if(!file_path(slot,file))return FILE_ERROR;
    HANDLE h=CreateFileW(file,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,
                         FILE_FLAG_OPEN_REPARSE_POINT,NULL);
    if(h==INVALID_HANDLE_VALUE)return GetLastError()==ERROR_FILE_NOT_FOUND?MISSING:FILE_ERROR;
    DWORD got=0;
    BOOL ok=ReadFile(h,transfer,PLAN_BYTES,&got,NULL);
    CloseHandle(h);
    if(!ok)return FILE_ERROR;
    return got>0 && got<PLAN_BYTES?(int)got:BAD_FILE;
}
static int write_slot(int slot,unsigned n){
    wchar_t temp[512],target[512];
    if(!file_path(2,temp)||!file_path(slot,target))return 0;
    HANDLE h=CreateFileW(temp,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
    if(h==INVALID_HANDLE_VALUE)return 0;
    DWORD written=0;
    BOOL ok=WriteFile(h,transfer,n,&written,NULL)&&written==n&&FlushFileBuffers(h);
    if(!CloseHandle(h))ok=0;
    if(ok && MoveFileExW(temp,target,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))return 1;
    DeleteFileW(temp);return 0;
}
#else
/* The Linux fake host supplies its own isolated, fault-injectable storage. */
static int read_slot(int slot);
static int write_slot(int slot,unsigned n);
#endif
static int disk_action(int load,Person current){
    unsigned seq[2]={0};
    int bad=0;
    for(int i=0;i<2;i++){
        int n=read_slot(i);
        if(n==FILE_ERROR)return -1;
        if(n>0)seq[i]=decode((unsigned)n,FIELD,VALIDATE,current);
        if(n!=MISSING&&!seq[i])bad++;
    }
    int latest=seq[1]>seq[0];
    unsigned v=seq[latest];
    if(!v&&bad)return -2;
    if(load){
        if(!v)return 0;
        int n=read_slot(latest);
        if(n<=0||decode((unsigned)n,FIELD,VALIDATE,current)!=v||
           !decode((unsigned)n,FIELD,APPLY_ALL,current))return -1;
        return bad?2:1;
    }
    unsigned n=SaveSnapshot(FIELD,v+1);
    if(!n||decode(n,FIELD,VALIDATE,current)!=v+1)return -1;
    return write_slot(v?1-latest:0,n)?1:-1;
}
