#ifdef NDEBUG
#undef NDEBUG
#endif
#define LEONIDA_TEST
#include "../standalone/Leonida.c"
#include <assert.h>

typedef int (*Query)(void);
static int check_library(void){
    /* Non-game processes must only run the 0.6 self-test. */
    wchar_t path[1024];
    DWORD n=GetFullPathNameW(L"Leonida-A2.dll",LEN(path),path,NULL);
    assert(n&&n<LEN(path));
    HMODULE dll=LoadLibraryW(path);
    if(!dll){
        fprintf(stderr,"LoadLibraryW failed, Windows error %lu\n",GetLastError());
        return 0;
    }
    Query status=(Query)(void *)GetProcAddress(dll,"LeonidaStatus");
    Query models_count=(Query)(void *)GetProcAddress(dll,"ModelCount");
    assert(status&&status()==0&&models_count&&models_count()==4774);
    assert(!GetProcAddress(dll,"modsdk_mod_load"));
    assert(FreeLibrary(dll));
    return 1;
}
static void press(int row,int key){menu.row=row;command(key,100);}
static void accept(int row){press(row,VK_RETURN);press(row,VK_RETURN);}
static void test_menu(void){
    assert(host_name(L"C:\\Games\\VODKA.EXE")&&!host_name(L"vodka-launcher.exe"));
    assert(parse_plan(initial));
    reset_menu();
    press(LOT,VK_RIGHT);assert(menu.lot==0);
    command(VK_HOME,0);assert(menu.visible);
    command(VK_END,0);assert(!menu.tour);
    command(VK_UP,1);assert(menu.row==LOAD);
    command(VK_DOWN,2);assert(menu.row==LOT);
    command(VK_RIGHT,3);assert(menu.lot==1);
    int total=0;
    for(int p=0;p<LEN(pages);p++){
        int n=pages[p].count;
        for(int i=0;i<n;i++){
            int id=reference();
            assert(id>=1&&id<=ModelCount()&&models_text[id-1][0]);
            press(MODEL,VK_RIGHT);
        }
        total+=n;
        press(MODEL,VK_PRIOR);press(MODEL,VK_NEXT);
        assert(menu.index==0);press(CATEGORY,VK_RIGHT);
    }
    assert(total==4774&&menu.page==0);
    press(ADD,VK_RETURN);assert(active_item().model==reference());
    press(ANGLE,VK_LEFT);assert(active_item().yaw==345);
    press(XPOS,VK_RIGHT);press(YPOS,VK_LEFT);press(ZPOS,VK_LEFT);
    assert(active_item().x==105&&active_item().y==45&&active_item().z==-5);
    press(MODEL,VK_RIGHT);accept(SWAP);assert(active_item().model==reference());
    press(REMOVE,VK_RETURN);command(VK_RETURN,5100);assert(active_item().model);
    close_menu();command(VK_HOME,0);press(REMOVE,VK_RETURN);assert(active_item().model);
    press(REMOVE,VK_RETURN);assert(!active_item().model);
    press(UNDO,VK_RETURN);assert(active_item().model);
    press(REDO,VK_RETURN);assert(!active_item().model);
    for(int i=0;i<LIMIT;i++)press(ADD,VK_RETURN);
    press(ADD,VK_RETURN);assert(!wcscmp(menu.notice,L"Plan complet"));
    assert(Balance()==200000&&!HouseState(0)&&ReadItem(0,0,4)==0);
}
static void test_disk(void){
    /* build_standalone.py stages the host in an empty, disposable folder. */
    assert(GetFileAttributesW(L"Leonida-Plan-A.lnd")==INVALID_FILE_ATTRIBUTES);
    assert(GetFileAttributesW(L"Leonida-Plan-B.lnd")==INVALID_FILE_ATTRIBUTES);
    accept(SAVE);assert(!menu.dirty);
    press(ANGLE,VK_RIGHT);accept(SAVE);assert(!menu.dirty);
    press(LOT,VK_RIGHT);accept(LOAD);assert(ReadItem(1,LIMIT-1,4)==15);
    FILE *f=fopen("Leonida-Plan-B.lnd","wb");
    assert(f&&fwrite("BAD",1,3,f)==3&&!fclose(f));
    accept(LOAD);
    assert(ReadItem(1,LIMIT-1,4)==0&&!wcscmp(menu.notice,L"Copie précédente récupérée"));
    assert(GetFileAttributesW(L"Leonida-A.lnd")==INVALID_FILE_ATTRIBUTES);
}
static void test_surface(void){
    (void)run_panel;
    HDC dc=CreateCompatibleDC(NULL);
    BITMAPINFO info={.bmiHeader={.biSize=sizeof(BITMAPINFOHEADER),.biWidth=WIDTH,
        .biHeight=-HEIGHT,.biPlanes=1,.biBitCount=32,.biCompression=BI_RGB}};
    void *pixels=NULL;
    HBITMAP buffer=CreateDIBSection(dc,&info,DIB_RGB_COLORS,&pixels,NULL,0);
    HFONT title=font(34,700),body=font(17,500);
    assert(dc&&buffer&&pixels&&title&&body);
    HGDIOBJ old=SelectObject(dc,buffer);
    reset_menu();menu.visible=1;
    paint(dc,title,body);GdiFlush();
    assert(GetPixel(dc,1,1)==TEAL&&GetPixel(dc,18,195)==TEAL);
    FILE *f=fopen("surface.bgra","wb");
    assert(f&&fwrite(pixels,4,WIDTH*HEIGHT,f)==WIDTH*HEIGHT&&!fclose(f));
    SelectObject(dc,old);DeleteObject(buffer);DeleteObject(title);DeleteObject(body);DeleteDC(dc);
}
#include "test_tour.h"
int main(void){
    test_menu();test_disk();test_tour();test_surface();
    puts("PASS host filter, 4774 models, edit, undo, A/B recovery, offscreen panel");
    if(!check_library())return 2;
    puts("PASS Win64 DLL");
    return 0;
}
