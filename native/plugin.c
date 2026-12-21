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
static atomic_int request;
enum Action { NEXT_HOME=5,NEXT_OBJECT,INSPECT,MOVE_TO_PLAYER,ROTATE_ITEM,UNDO_MOVE };
static const struct {int op; const char *key,*label;} actions[]={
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
    {UNDO_MOVE,"undo","Annuler la derniere edition"}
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
static void hex(Line *l,Model hash){
    for(int n=60;n>=0;n-=4){
        char b[2]={"0123456789ABCDEF"[(hash>>n)&15],0};append(l,b);
    }
}
static void label(const char *key,const char *s){
    if(sdk->menu_set_label(me,"",key,s)!=MODSDK_OK)
        sdk->log(me,MODSDK_LOG_WARN,"Leonida: menu indisponible");
}
static void status(const char *s){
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
static void describe_item(void){
    Line l={{0},0};
    if(!choose(selected[home])){label("item","Plan vide");return;}
    int s=selected[home];
    append(&l,"Objet ");integer(&l,s+1);append(&l," | ");
    hex(&l,ModelHash(ReadItem(home,s,0)));append(&l," | ");
    integer(&l,ReadItem(home,s,4));append(&l," deg");
    label("item",l.s);
}

enum ReadId { PED, EXISTS, DEAD, VEHICLE, POSITION, FORWARD, TIMER, MODEL_OK, IS_PROP, PRESENT, READ_COUNT };
/* No write natives. Check arity against the host before every read. */
static const struct {const char *name;unsigned args,results;} reads[READ_COUNT]={
    {"PLAYER_PED_ID",0,2},{"DOES_ENTITY_EXIST",2,1},{"IS_ENTITY_DEAD",2,1},
    {"IS_PED_IN_ANY_VEHICLE",5,1},{"GET_ENTITY_COORDS",3,2},
    {"GET_ENTITY_FORWARD_VECTOR",2,2},{"GET_GAME_TIMER",0,1},
    {"IS_MODEL_VALID",1,1},{"_IS_THIS_MODEL_AN_OBJECT",1,1},
    {"DOES_OBJECT_OF_TYPE_EXIST_AT_COORDS",5,1}
};
static int read_game(enum ReadId id,const uint64_t *args,uint64_t *out){
    unsigned a=0,r=0;
    uint64_t hash=sdk->native_hash(reads[id].name);
    if(!hash||sdk->native_cells(hash,&a,&r)!=MODSDK_OK||
       a!=reads[id].args||r!=reads[id].results||
       sdk->native_call(me,hash,args,a,out,r)!=MODSDK_OK){
        sdk->log(me,MODSDK_LOG_WARN,reads[id].name);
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
    if(!read_game(PED,NULL,actor)||!(actor[0]|actor[1])||
       !read_game(EXISTS,actor,&v)||!(v&255)||
       !read_game(DEAD,actor,&v)||(v&255)||
       !read_game(VEHICLE,actor,&v)||(v&255))goto invalid;
    actor[2]=1;
    if(!read_game(POSITION,actor,pos))goto invalid;
    if(op==MARK && !read_game(FORWARD,actor,f))goto invalid;
    if((op==OFFER||op==CONFIRM)&&!read_game(TIMER,NULL,&t))goto invalid;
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
static void inspect_slot(int s){
    Pose pose;uint64_t ok=0,key=ModelHash(ReadItem(home,s,0));
    if(!project(home,s,&pose)){status("Objet absent");return;}
    if(!read_game(MODEL_OK,&key,&ok)||!(ok&255)||
       !read_game(IS_PROP,&key,&ok)||!(ok&255)){
        status("Modele non confirme par le jeu");return;
    }
    /* Look only for the selected type within one metre of its planned anchor.
     * This is not an ownership or collision test. No world handle is retained. */
    Point p=pose.point;
    uint64_t args[]={pack_float(p.x)|(pack_float(p.y)<<32),pack_float(p.z),
                     pack_float(1.0),key,0};
    Line l={{0},0};
    if(!read_game(PRESENT,args,&ok))append(&l,"Presence inconnue");
    else append(&l,(ok&255)?"Modele proche (1 m)":"Modele non detecte (1 m)");
    append(&l," | XYZ ");xyz(&l,p);
    status(l.s);
}
static void action(int op){
    if(op==NEXT_HOME||op==CANCEL){
        CancelVisit();
        if(op==NEXT_HOME)home=(home+1)%HOMES;
        status(op==CANCEL?"Offre annulee":"Bien selectionne");return;
    }
    int r=sample(op<=CONFIRM?op:CHECK_POSITION);
    if(r!=OK){status(reason(r));return;}
    if(op==MARK||op==CHECK_POSITION){
        Line l={{0},0};append(&l,op==MARK?"Porte XYZ ":"Joueur XYZ ");xyz(&l,last);
        status(l.s);return;
    }
    if(op==CONFIRM){status(HouseState(home)==2?"Achat de test enregistre":"Revente de test enregistree");return;}
    if(HouseState(home)!=2){status("Acheter ce bien en mode test");return;}
    if(DistanceCm(home)>1300){status("Revenir pres de la piece");return;}
    if(!choose(selected[home]+(op==NEXT_OBJECT))){status("Aucun objet dans ce plan");return;}
    int s=selected[home];
    if(op==NEXT_OBJECT){status("Repere selectionne");return;}
    if(op==INSPECT){inspect_slot(s);return;}
    if(op==MOVE_TO_PLAYER){status(MoveHere(home,s)?"Position du plan ajustee":"Hors plan ou point occupe");return;}
    if(op==ROTATE_ITEM){
        Item a=rooms[home].slots[s];
        status(SetItem(home,s,a.model,a.x,a.y,a.z,(a.yaw+15)%360)?"Angle ajuste":"Rotation refusee");
        return;
    }
    if(op==UNDO_MOVE){
        if(!cursor || history[(head+cursor-1)%HISTORY].home!=home){
            status("Aucune edition recente sur ce bien");return;
        }
        int k=HistoryStep(0);
        if(k>=0)selected[home]=k%LIMIT;
        status(k>=0?"Edition annulee":"Aucune modification");
    }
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
       !api->menu_set_label||sdk)return 1;
    const modsdk_game *game=api->game();
    if(!game||game->size<sizeof(*game)||!equal(game->build,"1794606036")||
       !equal(game->host,"vodka")){
        api->log(self,MODSDK_LOG_WARN,"Leonida: version du jeu ou hote non pris en charge");return 1;
    }
    if(!parse_plan(api->config_get(self,"plan",fallback))){
        api->log(self,MODSDK_LOG_WARN,"Leonida: plan refuse, aucune modification");return 1;
    }
    sdk=api;me=self;
    if(sdk->menu_page(self,"","Leonida | test sans argent GTA"))return 1;
    const char *keys[]={"house","door","item","status"};
    for(unsigned i=0;i<COUNT(keys);i++)
        if(sdk->menu_action(self,"",keys[i],"-",NULL,NULL))return 1;
    for(unsigned i=0;i<COUNT(actions);i++)
        if(sdk->menu_action(self,"",actions[i].key,actions[i].label,pick,(void *)&actions[i].op))return 1;
    if(sdk->tick_add(self,tick,NULL))return 1;
    describe();describe_item();
    status("Mode test | A pied, face a la piece. Aucun objet cree.");
    return 0;
}
