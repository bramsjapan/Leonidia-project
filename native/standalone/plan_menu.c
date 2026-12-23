/* Private session, owned by the UI thread. No game writes or GTA wallet. */
#define DllMainCRTStartup LeonidaCoreInit
#include "../portable.c"
#undef DllMainCRTStartup
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <stdio.h>
#include <wchar.h>
static HMODULE plan_module;
#define LEONIDA_STANDALONE
#include "../storage.c"
#include "player.c"

#define LEN(a) ((int)(sizeof(a)/sizeof((a)[0])))
static const char initial[]=
#include "salon.inc"
;
static const char models_text[][41]={
#include "names.inc"
};
static const struct {const char *name; int first,count;} pages[]={
#include "shelves.inc"
};
static const wchar_t *lots[]={L"Studio",L"Maison",L"Villa"};
enum Row { LOT,OBJECT,XPOS,YPOS,ZPOS,ANGLE,CATEGORY,MODEL,ADD,SWAP,REMOVE,UNDO,REDO,SAVE,LOAD,ROWS };
static const wchar_t *titles[ROWS]={
    L"Bien",L"Objet du plan",L"Position X",L"Position Y",L"Hauteur",L"Rotation",
    L"Catégorie",L"Référence",L"Ajouter au plan",L"Remplacer la sélection",
    L"Retirer du plan",L"Annuler",L"Rétablir",L"Enregistrer les plans",L"Recharger les plans"
};
typedef struct {
    int lot,slot[HOMES],page,index,row,dirty,armed,visible,tour,choice;
    ULONGLONG until;
    const wchar_t *notice;
} Menu;
static Menu menu;
static int selected(void){return menu.slot[menu.lot];}
static Item active_item(void){return rooms[menu.lot].slots[selected()];}
static int reference(void){return pages[menu.page].first+menu.index;}
static void select_item(int step){
    int *s=&menu.slot[menu.lot],origin=*s;
    for(int n=0;n<LIMIT;n++){
        *s=(*s+step+LIMIT)%LIMIT;
        if(active_item().model)return;
    }
    *s=origin;
}
static void reset_menu(void){
    CancelVisit();
    menu=(Menu){.armed=-1,.tour=1};
    refresh_at=0;
    for(int i=0;i<HOMES;i++){
        menu.lot=i;
        if(!active_item().model)select_item(1);
    }
    menu.lot=0;
}
static void close_menu(void){
    CancelVisit();refresh_at=0;
    menu.visible=0;menu.armed=-1;menu.notice=NULL;
}
static void changed(void){
    menu.dirty=1;menu.notice=L"Plan modifié";
}
static void edit(int row,int d){
    Item a=active_item();
    int slot=selected();
    if(row==ADD){
        for(slot=0;slot<LIMIT && rooms[menu.lot].slots[slot].model;slot++){}
        if(slot==LIMIT){menu.notice=L"Plan complet";return;}
        /* Offer a free anchor on a grid, never claim physical clearance. */
        for(int i=0;i<=LIMIT;i++){
            if(SetItem(menu.lot,slot,reference(),100+100*(i%9),50+100*(i/9),0,0)){
                menu.slot[menu.lot]=slot;changed();return;
            }
        }
        menu.notice=L"Aucun point libre";return;
    }
    if(!a.model){menu.notice=L"Ajoute un objet au plan";return;}
    switch(row){
    case REMOVE:
        if(RemoveItem(menu.lot,slot)){select_item(1);changed();}
        return;
    case SWAP: if(a.model==reference())return;a.model=reference();break;
    case XPOS:a.x+=d*5;break;
    case YPOS:a.y+=d*5;break;
    case ZPOS:a.z+=d*5;break;
    case ANGLE:a.yaw=(a.yaw+d*15+360)%360;break;
    default:return;
    }
    if(SetItem(menu.lot,slot,a.model,a.x,a.y,a.z,a.yaw))changed();
    else menu.notice=L"Hors limites ou point occupé";
}
#include "tour.c"
static void command(int k,ULONGLONG now){
    int r=menu.row,prior=menu.armed;
    menu.armed=-1;menu.notice=NULL;
    if(k==VK_HOME){
        if(menu.visible)close_menu();
        else {menu.visible=1;refresh_at=0;}
        return;
    }
    if(!menu.visible)return;
    if(k==VK_END){
        CancelVisit();menu.tour=!menu.tour;refresh_at=0;
        return;
    }
    if(menu.tour){tour_command(k,prior,now);return;}
    if(k==VK_UP||k==VK_DOWN){
        menu.row=(r+ROWS+(k==VK_UP?-1:1))%ROWS;return;
    }
    if(k==VK_LEFT||k==VK_RIGHT||k==VK_PRIOR||k==VK_NEXT){
        int d=(k==VK_LEFT||k==VK_PRIOR)?-1:1;
        if(k==VK_PRIOR||k==VK_NEXT){
            if(r!=MODEL)return;
            d*=10;
        }
        switch(r){
        case LOT:menu.lot=(menu.lot+d+HOMES)%HOMES;break;
        case OBJECT:select_item(d);break;
        case CATEGORY:menu.page=(menu.page+d+LEN(pages))%LEN(pages);menu.index=0;break;
        case MODEL:{
            int n=pages[menu.page].count;
            menu.index=((menu.index+d)%n+n)%n;break;
        }
        default:if(r>=XPOS&&r<=ANGLE)edit(r,d);
        }
        return;
    }
    if(k!=VK_RETURN||r<ADD)return;
    if((r==REMOVE||r==LOAD||r==SWAP||r==SAVE)&&(prior!=r||now>=menu.until)){
        menu.armed=r;menu.until=now+5000;
        menu.notice=L"Entrée à nouveau pour confirmer";return;
    }
    if(r==UNDO||r==REDO){
        int target=HistoryStep(r==REDO);
        if(target<0){menu.notice=L"Historique vide";return;}
        menu.lot=target/LIMIT;menu.slot[menu.lot]=target%LIMIT;
        if(!active_item().model)select_item(1);
        changed();return;
    }
    if(r==SAVE||r==LOAD){
        int state=disk_action(r==LOAD,(Person){0});
        if(state<=0){
            menu.notice=state==0?L"Aucune sauvegarde":state==-2?L"Copie invalide, plans conservés":L"Échec disque, plans conservés";
            return;
        }
        if(r==LOAD){
            reset_menu();menu.visible=1;menu.tour=0;
            menu.notice=state==2?L"Copie précédente récupérée":L"Plans restaurés";
        }else {menu.dirty=0;menu.notice=L"Plans enregistrés";}
        return;
    }
    edit(r,0);
}
