#include "plan_menu.c"
#include "panel.c"

/* Windows-owned surface within the host process. No game hooks or focus changes. */
static int host_name(const wchar_t *path){
    const wchar_t *name=wcsrchr(path,L'\\');
    return !_wcsicmp(name?name+1:path,L"vodka.exe");
}
static HWND foreground(RECT *area,POINT *pos){
    HWND w=GetForegroundWindow();
    DWORD pid=0;
    if(!w||!GetWindowThreadProcessId(w,&pid)||pid!=GetCurrentProcessId()||
       IsIconic(w)||!GetClientRect(w,area)||area->right<640||area->bottom<480)return NULL;
    *pos=(POINT){0,0};
    return ClientToScreen(w,pos)?w:NULL;
}
static int draw(HWND panel,POINT origin,RECT area){
    int h=area.bottom-40;
    if(h>HEIGHT*3/2)h=HEIGHT*3/2;
    SIZE size={WIDTH*h/HEIGHT,h};
    POINT target={origin.x+area.right-size.cx-20,origin.y+20},zero={0};
    HDC src=CreateCompatibleDC(NULL),dst=CreateCompatibleDC(NULL);
    HDC screen=GetDC(NULL);
    HBITMAP full=screen?CreateCompatibleBitmap(screen,WIDTH,HEIGHT):NULL;
    HBITMAP fit=screen?CreateCompatibleBitmap(screen,size.cx,size.cy):NULL;
    HFONT title=font(34,700),body=font(17,500);
    int ok=0;
    if(src&&dst&&screen&&full&&fit&&title&&body){
        HGDIOBJ a=SelectObject(src,full),b=SelectObject(dst,fit);
        paint(src,title,body);
        SetStretchBltMode(dst,HALFTONE);
        SetBrushOrgEx(dst,0,0,NULL);
        BLENDFUNCTION blend={AC_SRC_OVER,0,249,0};
        ok=StretchBlt(dst,0,0,size.cx,size.cy,src,0,0,WIDTH,HEIGHT,SRCCOPY)&&
            UpdateLayeredWindow(panel,screen,&target,&size,dst,&zero,0,&blend,ULW_ALPHA);
        SelectObject(src,a);SelectObject(dst,b);
    }
    if(src)DeleteDC(src);
    if(dst)DeleteDC(dst);
    if(screen)ReleaseDC(NULL,screen);
    if(full)DeleteObject(full);
    if(fit)DeleteObject(fit);
    if(title)DeleteObject(title);
    if(body)DeleteObject(body);
    return ok;
}
static int key_edge(int reset){
    static const int keys[]={VK_HOME,VK_UP,VK_DOWN,VK_LEFT,VK_RIGHT,VK_PRIOR,VK_NEXT,VK_RETURN,VK_END};
    static unsigned prev;
    unsigned bits=0;
    int event=0;
    for(int i=0;i<(menu.visible?LEN(keys):1);i++){
        if(GetAsyncKeyState(keys[i])&0x8000){
            bits|=1u<<i;
            if(!reset&&!event&&!(prev&(1u<<i)))event=keys[i];
        }
    }
    prev=bits;
    return event;
}
static DWORD WINAPI run_panel(void *module){
    HWND owner=NULL,panel=NULL;
    POINT prev={0};
    RECT bounds={0};
    MSG msg;
    if(parse_plan(initial)){
        reset_menu();restore_book(1);
        for(;;){
            while(PeekMessageW(&msg,NULL,0,0,PM_REMOVE)){
                if(msg.message==WM_QUIT)goto done;
                DispatchMessageW(&msg);
            }
            POINT pos;
            RECT area;
            HWND w=foreground(&area,&pos);
            if(w!=owner||!w||(panel&&!IsWindow(panel))){
                if(panel&&IsWindow(panel))DestroyWindow(panel);
                panel=NULL;owner=w;close_menu();
                if(w)key_edge(1);
            }
            if(w){
                ULONGLONG now=GetTickCount64();
                int key=key_edge(0);
                if(key)command(key,now);
                if(key==VK_HOME&&menu.visible)key_edge(1);
                int expired=menu.armed>=0&&now>=menu.until;
                if(expired){menu.armed=-1;menu.notice=NULL;CancelVisit();}
                int refresh=menu.visible&&menu.tour&&now>=refresh_at;
                if(refresh)refresh_player(now);
                if(!menu.visible&&panel){DestroyWindow(panel);panel=NULL;}
                if(menu.visible&&(!panel||key||expired||refresh||!EqualRect(&area,&bounds)||pos.x!=prev.x||pos.y!=prev.y)){
                    if(!panel)panel=CreateWindowExW(WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW,
                        L"STATIC",L"",WS_POPUP,0,0,0,0,w,NULL,module,NULL);
                    if(panel&&draw(panel,pos,area)){
                        ShowWindow(panel,SW_SHOWNOACTIVATE);
                        prev=pos;bounds=area;
                    }else{
                        if(panel)DestroyWindow(panel);
                        panel=NULL;close_menu();
                    }
                }
            }
            MsgWaitForMultipleObjectsEx(0,NULL,w?(menu.visible?16:32):200,QS_ALLINPUT,MWMO_INPUTAVAILABLE);
        }
    }
done:
    if(panel)DestroyWindow(panel);
    FreeLibraryAndExitThread(module,0);
}
#ifndef LEONIDA_TEST
BOOL WINAPI DllMain(HINSTANCE dll,DWORD reason,LPVOID reserved){
    if(reason!=DLL_PROCESS_ATTACH)return TRUE;
    if(!LeonidaCoreInit(dll,reason,reserved))return FALSE;
    wchar_t path[1024];
    DWORD n=GetModuleFileNameW(NULL,path,LEN(path));
    if(!n||n>=LEN(path)||!host_name(path))return TRUE;
    /* VODKA loads native mods for the process lifetime. No UI, waits or
       filesystem work under the loader lock. Keep worker code resident. */
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,(LPCWSTR)dll,&plan_module))return FALSE;
    HANDLE t=CreateThread(NULL,0,run_panel,plan_module,0,NULL);
    if(!t)return FALSE;
    CloseHandle(t);
    return TRUE;
}
#endif
