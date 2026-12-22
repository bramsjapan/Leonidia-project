/* Native entry point + optional Mod SDK adapter. The SDK supplies a table at
 * runtime. Direct DLL loading stays a self-test, without side effects. */
#include <stdatomic.h>
#ifndef _WIN32
#define __declspec(x)
#endif
#include "vendor/modsdk.h"
#include "portable.c"

static const char fallback[]=
#include "salon.inc"
;
static const modsdk_api *sdk;
static modsdk_mod *me;
static int home,selected[HOMES];
static atomic_int request,catalog_changed;
static Person current_actor;
#include "storage.c"
enum Action { NEXT_HOME=5,NEXT_OBJECT,INSPECT,MOVE_TO_PLAYER,ROTATE_ITEM,UNDO_MOVE,
    SCAN,CAPTURE,ADD_HERE,REMOVE_ITEM,COPY_ITEM,HIGHER,LOWER,TURN_BACK,REDO_MOVE,
    REPLACE_ITEM,LEFT_5,RIGHT_5,IN_5,OUT_5,IMPORT_ROOM,REVERT_ROOM,EXCHANGE_YES,
    STORE,RECALL,RECALL_YES,SHOW_MAP,HIDE_MAP,LIVE_PICK,LIVE_LEFT,LIVE_RIGHT,LIVE_IN,LIVE_OUT,LIVE_TURN,LIVE_RETURN,LIVE_KEEP,LIVE_END };
static const struct {int op; const char *key,*label;} actions[]={
    {LIVE_PICK,"selectLive","Choisir le meuble proche (60 s)"},
    {LIVE_LEFT,"liveLeft","Gauche 25 cm"},
    {LIVE_RIGHT,"liveRight","Droite 25 cm"},
    {LIVE_IN,"liveIn","Avancer 25 cm"},
    {LIVE_OUT,"liveOut","Reculer 25 cm"},
    {LIVE_TURN,"liveTurn","Tourner 15 degres"},
    {LIVE_RETURN,"liveReturn","Remettre a sa place"},
    {LIVE_KEEP,"liveKeep","Garder et copier dans le plan"},
    {LIVE_END,"liveEnd","Laisser ici et liberer"},
    {SHOW_MAP,"map","Carte | Afficher ce bien (Bayside par defaut)"},
    {HIDE_MAP,"hide","Carte | Masquer ce bien"},
    {NEXT_HOME,"home","Changer de bien"},
    {CHECK_POSITION,"read","Relever la position et la distance"},
    {MARK,"mark","Definir l'entree face a la piece"},
    {OFFER,"quote","Demander un prix (test)"},
    {CONFIRM,"confirm","Confirmer sous 12 secondes"},
    {CANCEL,"cancel","Annuler l'offre"},
    {NEXT_OBJECT,"next","Objet suivant"},
    {INSPECT,"inspect","Verifier le modele et sa position"},
    {MOVE_TO_PLAYER,"move","Placer le repere ici"},
    {ROTATE_ITEM,"rotate","Tourner le repere de 15 degres"},
    {UNDO_MOVE,"undo","Annuler la derniere edition"},
    {REDO_MOVE,"redo","Retablir"},
    {TURN_BACK,"counter","Tourner de -15 degres"},
    {HIGHER,"up","Monter de 5 cm"},
    {LOWER,"down","Descendre de 5 cm"},
    {COPY_ITEM,"duplicate","Dupliquer dans le plan"},
    {REMOVE_ITEM,"remove","Retirer du plan"},
    {SCAN,"scan","Relever le meuble proche (3 m)"},
    {CAPTURE,"capture","Copier le releve dans le plan"},
    {ADD_HERE,"add","Ajouter ici dans le plan"},
    {REPLACE_ITEM,"replace","Remplacer le modele selectionne"},
    {LEFT_5,"left","Gauche de 5 cm"},
    {RIGHT_5,"right","Droite de 5 cm"},
    {IN_5,"in","Vers le fond de 5 cm"},
    {OUT_5,"out","Vers la porte de 5 cm"},
    {IMPORT_ROOM,"import","Importer ce bien depuis config.toml"},
    {REVERT_ROOM,"revert","Retrouver le plan avant import"},
    {EXCHANGE_YES,"apply","Confirmer le changement de plan"},
    {STORE,"store","Enregistrer la session locale"},
    {RECALL,"recall","Recharger la session locale"},
    {RECALL_YES,"restore","Confirmer le rechargement"}
};
#define COUNT(x) (sizeof(x)/sizeof((x)[0]))
static const char *const houses[]={"Studio","Maison","Villa"};

typedef struct {char s[180];unsigned n;} Line;
static void append(Line *l,const char *s){
    while(*s && l->n+1<sizeof(l->s))l->s[l->n++]=*s++;
    l->s[l->n]=0;
}
static void integer(Line *l,int value){
    char buf[12];unsigned n=0,v=(unsigned)value;
    if(value<0){append(l,"-");v=0u-v;}
    do{buf[n++]=(char)('0'+v%10);v/=10;}while(v);
    while(n && l->n+1<sizeof(l->s))l->s[l->n++]=buf[--n];
    l->s[l->n]=0;
}
static void xyz(Line *l,Point p){
    integer(l,cm(p.x));append(l,", ");integer(l,cm(p.y));append(l,", ");integer(l,cm(p.z));append(l," cm");
}
static void page_label(const char *page,const char *key,const char *s){
    if(sdk->menu_set_label(me,page,key,s)!=MODSDK_OK)
        sdk->log(me,MODSDK_LOG_WARN,"Leonida: menu indisponible");
}
static void label(const char *key,const char *s){page_label("",key,s);}
static void status(const char *s){
    page_label("live","status",s);
    page_label("atelier","status",s);
    page_label("catalog","status",s);
    label("status",s);
    sdk->log(me,MODSDK_LOG_INFO,s);
}
static void describe(void){
    Line a={{0},0},b={{0},0};
    int state=HouseState(home);
    append(&a,houses[home]);append(&a,state==2?" | Revente $":" | Achat $");
    integer(&a,Quote(home));append(&a," | Test $");integer(&a,Balance());
    label("house",a.s);
    append(&b,state==2?"Acquis (test)":state==1?"A vendre":"Entree non definie");
    int distance=DistanceCm(home);
    if(distance>=0){append(&b," | Porte a ");integer(&b,distance);append(&b," cm");}
    label("door",b.s);
}
static int choose(int first){
    for(int n=0;n<LIMIT;n++){
        int i=(first+n)%LIMIT;
        if(ReadItem(home,i,0)){selected[home]=i;return 1;}
    }
    return 0;
}
static const char names[][41]={
#include "names.inc"
};
static void describe_item(void){
    Line l={{0},0};
    if(!choose(selected[home])){page_label("atelier","item","Plan vide");return;}
    int s=selected[home];
    append(&l,"Objet ");integer(&l,s+1);append(&l," | ");
    append(&l,names[ReadItem(home,s,0)-1]);append(&l," | ");
    integer(&l,ReadItem(home,s,4));append(&l," deg");
    page_label("atelier","item",l.s);
}

enum ReadId { PED, EXISTS, DEAD, VEHICLE, POSITION, FORWARD, TIMER, MODEL_OK, IS_PROP, PRESENT, OBJECT_TYPE,ATTACHED,MISSION,POPULATION,ENTITY_MODEL, LOADED, DIMENSIONS, PIN_ADD,PIN_EXISTS,PIN_POSITION,PIN_REMOVE,PIN_STYLE,PIN_SPRITE,PIN_SCALE, HEADING,STATIC_PROP,SPEED,MOVE_PROP, READ_COUNT };
/* Check each SDK signature before dispatch on the simulation thread. */
static const struct {const char *name;unsigned args,results;} calls[READ_COUNT]={
    {"PLAYER_PED_ID",0,2},{"DOES_ENTITY_EXIST",2,1},{"IS_ENTITY_DEAD",2,1},
    {"IS_PED_IN_ANY_VEHICLE",5,1},{"GET_ENTITY_COORDS",3,2},
    {"GET_ENTITY_FORWARD_VECTOR",2,2},{"GET_GAME_TIMER",0,1},
    {"IS_MODEL_VALID",1,1},{"_IS_THIS_MODEL_AN_OBJECT",1,1},
    {"DOES_OBJECT_OF_TYPE_EXIST_AT_COORDS",5,1},{"IS_ENTITY_AN_OBJECT",2,1},
    {"IS_ENTITY_ATTACHED",2,1},{"IS_ENTITY_A_MISSION_ENTITY",2,1},
    {"GET_ENTITY_POPULATION_TYPE",2,1},{"GET_ENTITY_MODEL",2,1},
    {"HAS_MODEL_LOADED",1,1},{"GET_MODEL_DIMENSIONS",3,0},
    {"BLIP_ADD_FOR_COORDS",3,1},{"DOES_BLIP_EXIST",1,1},{"GET_BLIP_COORDS",1,2},
    {"REMOVE_BLIP",1,0},{"_BLIP_SET_STYLE",2,1},{"SET_BLIP_SPRITE",3,0},{"SET_BLIP_SCALE",2,1},
    {"GET_ENTITY_HEADING",2,1},{"IS_ENTITY_STATIC",2,1},{"GET_ENTITY_SPEED",2,1},
    {"_SET_ENTITY_COORDS_AND_HEADING_NO_OFFSET_DEFERRED",8,0}
};
static int call_game(enum ReadId id,const uint64_t *args,uint64_t *out){
    unsigned a=0,r=0;
    uint64_t hash=sdk->native_hash(calls[id].name);
    if(!hash||sdk->native_cells(hash,&a,&r)!=MODSDK_OK||
       a!=calls[id].args||r!=calls[id].results||
       sdk->native_call(me,hash,args,a,out,r)!=MODSDK_OK){
        sdk->log(me,MODSDK_LOG_WARN,calls[id].name);
        return 0;
    }
    return 1;
}
static double component(uint64_t bits){
    union {uint32_t bits;float number;} c={.bits=(uint32_t)bits};
    return c.number;
}
static int sample(int op){
    uint64_t actor[5]={0},v=0,pos[2]={0},f[2]={0},t=0;
    if(!call_game(PED,NULL,actor)||!(actor[0]|actor[1])||
       !call_game(EXISTS,actor,&v)||!(v&255)||
       !call_game(DEAD,actor,&v)||(v&255)||
       !call_game(VEHICLE,actor,&v)||(v&255))goto invalid;
    actor[2]=1;
    if(!call_game(POSITION,actor,pos))goto invalid;
    if(op==MARK && !call_game(FORWARD,actor,f))goto invalid;
    if((op==OFFER||op==CONFIRM)&&!call_game(TIMER,NULL,&t))goto invalid;
    current_actor=(Person){actor[0],actor[1]};
    return Visit(home,op,actor[0],actor[1],(unsigned)t,component(pos[0]),
                 component(pos[0]>>32),component(pos[1]),component(f[0]),component(f[0]>>32));
invalid:
    CancelVisit();return BAD_SAMPLE;
}
static const char *reason(int r){
    switch(r){
        case BAD_SAMPLE:return "Position indisponible. Reessayer a pied.";
        case ACTOR_CHANGED:return "Personnage different. Session de test verrouillee.";
        case OWNED:return "Entree verrouillee pendant la possession";
        case OVERLAP:return "Autre entree a moins de 8 m";
        case UNPLACED:return "Definir une entree avant l'offre";
        case FAR_AWAY:return "Se rapprocher a 3 m de la porte";
        case FUNDS:return "Budget de test insuffisant";
        case NO_OFFER:return "Demander un prix avant de confirmer";
        case EXPIRED:return "Offre expiree. Redemander un prix.";
        case OFFER_READY:return HouseState(home)==2?"Confirmer la revente test sous 12 s":"Confirmer l'achat test sous 12 s";
        default:return "Action refusee";
    }
}
static uint64_t pack_float(double x){
    union {float number;uint32_t bits;} c={.number=(float)x};
    return c.bits;
}
static int read_dimensions(int model){
    uint64_t key=ModelHash(model),ok=0;
    if(!key||!call_game(LOADED,&key,&ok)||!(ok&255))return 0;
    _Alignas(16) float low[4]={0};
    _Alignas(16) float high[4]={0};
    uint64_t args[]={key,(uint64_t)(uintptr_t)low,(uint64_t)(uintptr_t)high};
    if(!call_game(DIMENSIONS,args,NULL))return 0;
    Bounds b;
    for(int i=0;i<3;i++){
        if(!(low[i]>=-20 && high[i]<=20 && low[i]<high[i]))return 0;
        b.v[i]=cm(low[i]);b.v[i+3]=cm(high[i]);
    }
    if(!sane(b))return 0;
    measured[model]=b;return 1;
}
static void inspect_slot(int s){
    Pose pose;uint64_t ok=0,key=ModelHash(ReadItem(home,s,0));
    if(!project(home,s,&pose)){status("Objet absent");return;}
    if(!call_game(MODEL_OK,&key,&ok)||!(ok&255)||
       !call_game(IS_PROP,&key,&ok)||!(ok&255)){
        status("Modele non confirme par le jeu");return;
    }
    /* Look only for the selected type within one metre of its planned anchor.
     * This is not an ownership or collision test. No world handle is retained. */
    Point p=pose.point;
    uint64_t args[]={pack_float(p.x)|(pack_float(p.y)<<32),pack_float(p.z),
                     pack_float(1.0),key,0};
    Line l={{0},0};
    if(!call_game(PRESENT,args,&ok))append(&l,"Presence inconnue");
    else append(&l,(ok&255)?"Modele proche (1 m)":"Modele non detecte (1 m)");
    append(&l," | XYZ ");xyz(&l,p);
    if(read_dimensions(ReadItem(home,s,0))){
        int c=Clearance(home,s);
        if(c>0){append(&l," | Chevauche objet ");integer(&l,c);}
        else append(&l,c==-3?" | Hors plan":c==-2?" | Mesures partielles":" | Volume libre sur plan");
    }else append(&l," | Taille inconnue");
    status(l.s);
}
#include "furnishing.c"
#include "exchange.c"
#include "markers.c"
#include "live.c"
static void action(int op){
    int prior=pending_op;
    pending_op=0;
    if(op!=CAPTURE)previous.valid=0;
    if(live.active&&op<LIVE_PICK&&op!=CANCEL){
        status("Remettre ou liberer le meuble avant de continuer");return;
    }
    if(op==LIVE_END){release_live("Selection liberee");return;}
    if(op==NEXT_HOME||op==CANCEL){
        CancelVisit();
        if(op==NEXT_HOME)home=(home+1)%HOMES;
        status(op==CANCEL?"Offre annulee":"Bien selectionne");return;
    }
    int r=sample(op<=CONFIRM?op:CHECK_POSITION);
    if(r!=OK){status(reason(r));return;}
    if(op==SHOW_MAP||op==HIDE_MAP){map_action(op);return;}
    if(op==RECALL||op==RECALL_YES){
        if(!confirm_session(op,prior))return;
        int result=disk_action(1,current_actor);
        if(result>0){
            refresh_pins();home=0;for(int i=0;i<HOMES;i++){selected[i]=0;can_revert[i]=0;}
            status(result==2?"Copie valide recuperee":"Session de test restauree");
        }else status(result==0?"Aucune session locale":result==-2?"Sauvegarde invalide. Session conservee.":"Lecture impossible");
        return;
    }
    if(op==STORE){
        int result=disk_action(0,current_actor);
        status(result>0?"Session locale enregistree":result==-2?"Copies invalides. Rien remplace.":"Echec de sauvegarde");
        return;
    }
    if(op==MARK||op==CONFIRM)refresh_pins();
    if(op==MARK||op==CHECK_POSITION){
        Line l={{0},0};append(&l,op==MARK?"Porte XYZ ":"Joueur XYZ ");xyz(&l,last);
        status(l.s);return;
    }
    if(op==CONFIRM){status(HouseState(home)==2?"Achat de test enregistre":"Revente de test enregistree");return;}
    if(HouseState(home)!=2){status("Acheter ce bien en mode test");return;}
    if(DistanceCm(home)>1300){status("Revenir pres de la piece");return;}
    if(op>=LIVE_PICK){live_action(op);return;}
    if(op==IMPORT_ROOM||op==REVERT_ROOM||op==EXCHANGE_YES){exchange_room(op,prior);return;}
    if(op==SCAN||op==CAPTURE){capture(op==CAPTURE);return;}
    if(op==ADD_HERE||op==REPLACE_ITEM){use_catalog(op==REPLACE_ITEM);return;}
    if(op==UNDO_MOVE||op==REDO_MOVE){edit_history(op==REDO_MOVE);return;}
    if(!choose(selected[home]+(op==NEXT_OBJECT))){status("Aucun objet dans ce plan");return;}
    int s=selected[home];
    if(op==NEXT_OBJECT){status("Repere selectionne");return;}
    if(op==INSPECT){inspect_slot(s);return;}
    if(op==MOVE_TO_PLAYER){status(MoveHere(home,s)?"Position du plan ajustee":"Hors plan ou point occupe");return;}
    change_item(op,s);
}
static void browse(void *ctx,const char *page,const char *key,double value){
    (void)ctx;(void)page;(void)key;(void)value;
    atomic_store(&catalog_changed,1);
}
/* Menu events can occur on a frame thread. Pass only an action number;
 * resolve all handles afresh on the script thread. No idle polling of GTA. */
static void pick(void *user,const char *page,const char *key,double value){
    (void)page;(void)key;(void)value;
    int op=*(const int *)user;
    if(op==CANCEL)atomic_store(&request,CANCEL+1);
    else {int empty=0;atomic_compare_exchange_strong(&request,&empty,op+1);}
}
static void tick(void *unused){
    (void)unused;
    int cmd=atomic_exchange(&request,0);
    if(live.waiting){verify_move();return;}
    if(atomic_exchange(&catalog_changed,0)||cmd==ADD_HERE+1||cmd==REPLACE_ITEM+1){
        double group=sdk->menu_get_value(me,"catalog","group",0);
        double row=sdk->menu_get_value(me,"catalog","row",1);
        if(!(group>=0 && group<COUNT(shelves) && row>=1 && row<=100)){
            status("Index hors catalogue");return;
        }
        shelf=(int)group;index_on_page=(int)row-1;
        catalog_label();
    }
    if(!cmd)return;
    action(cmd-1);describe();describe_item();
}
static int equal(const char *a,const char *b){
    if(!a||!b)return 0;
    while(*a && *a==*b){a++;b++;}
    return *a==*b;
}
MODSDK_DEFINE_API_EXPORT()
MODSDK_EXPORT int modsdk_mod_load(const modsdk_api *api,modsdk_mod *self){
    if(!api||!self||api->size<sizeof(*api)||api->major!=1||api->minor<7||
       !api->log||!api->config_get||!api->game||!api->tick_add||!api->native_hash||
       !api->native_cells||!api->native_call||!api->menu_page||!api->menu_action||
       !api->menu_choice||!api->menu_number||!api->menu_get_value||!api->menu_submenu||
       !api->menu_set_label||sdk)return 1;
    const modsdk_game *game=api->game();
    if(!game||game->size<sizeof(*game)||!equal(game->build,"1794606036")||
       !equal(game->host,"vodka")){
        api->log(self,MODSDK_LOG_WARN,"Leonida: version du jeu ou hote non pris en charge");return 1;
    }
    const char *input=api->config_get(self,"plan",NULL);
    if(!parse_plan(input?input:fallback)){
        api->log(self,MODSDK_LOG_WARN,"Leonida: plan refuse, aucune modification");return 1;
    }
    remember_plan(input!=NULL);
    sdk=api;me=self;
    if(sdk->menu_page(self,"","Leonida | test sans argent GTA"))return 1;
    if(sdk->menu_page(self,"atelier","Plan et mobilier")||
       sdk->menu_page(self,"catalog","Catalogue du plan"))return 1;
    if(sdk->menu_page(self,"live","Sur place | Solo hors mission | 1 m max")||
       sdk->menu_action(self,"live","status","-",NULL,NULL)||
       sdk->menu_submenu(self,"","openLive","Meuble reel (experimental)","live"))return 1;
    const char *keys[]={"house","door","status"};
    for(unsigned i=0;i<COUNT(keys);i++)
        if(sdk->menu_action(self,"",keys[i],"-",NULL,NULL))return 1;
    if(sdk->menu_action(self,"atelier","item","-",NULL,NULL)||
       sdk->menu_action(self,"atelier","status","-",NULL,NULL)||
       sdk->menu_action(self,"catalog","preview","-",NULL,NULL)||
       sdk->menu_action(self,"catalog","status","-",NULL,NULL))return 1;
    static const char *choices[COUNT(shelves)];
    for(unsigned i=0;i<COUNT(shelves);i++)choices[i]=shelves[i].name;
    if(sdk->menu_choice(self,"catalog","group","Categorie et page",choices,COUNT(choices),0,browse,NULL)||
       sdk->menu_number(self,"catalog","row","Numero",1,100,1,1,0,browse,NULL))return 1;
    for(unsigned i=0;i<COUNT(actions);i++){
        int op=actions[i].op;
        const char *page=op>=LIVE_PICK?"live":(op==ADD_HERE||op==REPLACE_ITEM)?"catalog":op>=NEXT_OBJECT&&op<STORE?"atelier":"";
        if(op==NEXT_OBJECT&&
           (sdk->menu_submenu(self,"","open","Plan et mobilier","atelier")||
            sdk->menu_submenu(self,"atelier","objects","Catalogue","catalog")))return 1;
        if(sdk->menu_action(self,page,actions[i].key,actions[i].label,pick,(void *)&actions[i].op))return 1;
    }
    catalog_label();
    if(sdk->tick_add(self,tick,NULL))return 1;
    describe();describe_item();
    status("Carte > Bayside ou definir sa propre entree | Budget local");
    return 0;
}
