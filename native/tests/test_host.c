/* Fake host using the exact SDK table. Read-only calls are checked by name.
 * A nonzero high cell on the test actor catches accidental 32/64-bit truncation. */
#include <assert.h>
#include <string.h>
#include <math.h>
#include "../plugin.c"

static modsdk_game g={.size=sizeof(g),.build="1794606036",.host="vodka"};
static const modsdk_game *game_info(void){return &g;}
static const char *plan;
static const char *config(modsdk_mod *m,const char *k,const char *fallback_value){
    assert(m&&strcmp(k,"plan")==0);return plan?plan:fallback_value;
}
static char message[200];
static void logger(modsdk_mod *m,modsdk_log_level level,const char *s){
    assert(m&&level<=MODSDK_LOG_ERROR&&strlen(s)<sizeof(message));strcpy(message,s);
}
static modsdk_tick_fn on_tick;
static int add_tick(modsdk_mod *m,modsdk_tick_fn fn,void *arg){
    assert(m&&fn&&!arg);on_tick=fn;return 0;
}
static int page_fn(modsdk_mod *m,const char *page,const char *name){
    assert(m&&!*page&&*name);return 0;
}
static int label_fn(modsdk_mod *m,const char *page,const char *k,const char *l){
    assert(m&&!*page&&*k&&*l);return 0;
}
typedef struct {const char *name;modsdk_menu_fn fn;void* ctx;} Button;
static Button buttons[16];static unsigned count;
static int button(modsdk_mod *m,const char *page,const char *k,const char *l,modsdk_menu_fn fn,void *arg){
    assert(m&&!*page&&*k&&*l);
    if(fn){assert(count<COUNT(buttons));buttons[count++]=(Button){k,fn,arg};}
    return 0;
}
static unsigned native_count;
static void tap(const char *k){
    for(unsigned i=0;i<count;i++)if(strcmp(k,buttons[i].name)==0){
        unsigned calls=native_count;
        buttons[i].fn(buttons[i].ctx,"",k,0);
        assert(native_count==calls);
        return;
    }
    assert(!"missing menu entry");
}
static void run(const char *k){tap(k);on_tick(NULL);}
static const char *allowed[]={"PLAYER_PED_ID","DOES_ENTITY_EXIST","IS_ENTITY_DEAD",
 "IS_PED_IN_ANY_VEHICLE","GET_ENTITY_COORDS","GET_ENTITY_FORWARD_VECTOR",
 "GET_GAME_TIMER","IS_MODEL_VALID","_IS_THIS_MODEL_AN_OBJECT","DOES_OBJECT_OF_TYPE_EXIST_AT_COORDS"};
static uint64_t resolve(const char *name){
    for(unsigned i=0;i<COUNT(allowed);i++)if(!strcmp(allowed[i],name))return i+1;
    assert(!"unexpected native");return 0;
}
static int bad_size,broken,in_car,dead,unknown,nearby;
static int cells(uint64_t f,uint32_t *args,uint32_t *ret){
    const unsigned ac[]={0,2,2,5,3,2,0,1,1,5},rc[]={2,1,1,1,2,2,1,1,1,1};
    assert(f>=1&&f<=10);*args=ac[f-1];*ret=rc[f-1]+(bad_size&&f==5);
    return 0;
}
static uint64_t bits(float n){union {float f;uint32_t u;} x={.f=n};return x.u;}
static float x=-35.5f,y=71.25f,z=2.5f,fx=0,fy=1;
static unsigned time_ms=1000;
static uint64_t person=0x1000000000000001ULL;
static int call(modsdk_mod *m,uint64_t f,const uint64_t *a,uint32_t n,uint64_t *r,uint32_t nr){
    assert(m);native_count++;
    unsigned aa,rr;cells(f,&aa,&rr);assert(n==aa && nr==rr);
    if(f>=2 && f<=6)assert(a[0]==44 && a[1]==person);
    switch(f){
        case 1:r[0]=44;r[1]=person;break;
        case 2:r[0]=1;break;
        case 3:r[0]=dead;break;
        case 4:r[0]=in_car;break;
        case 5:assert(!bad_size&&a[2]==1);if(broken)return MODSDK_E_FAULT;
               r[0]=bits(x)|(bits(y)<<32);r[1]=bits(z);break;
        case 6:r[0]=bits(fx)|(bits(fy)<<32);r[1]=0;break;
        case 7:r[0]=time_ms;break;
        case 8:case 9:assert(a[0]==0x2C89E0D0DC2BE180ULL);r[0]=!unknown;break;
        case 10:
            assert(a[0]==(bits(-35.2f)|(bits(73.85f)<<32)));
            assert(a[1]==bits(2.5f)&&a[2]==bits(1.0f));
            assert(a[3]==0x2C89E0D0DC2BE180ULL&&a[4]==0);
            r[0]=nearby;break;
        default:assert(0);
    }
    return MODSDK_OK;
}
static void test_projection(void){
    assert(WorldField(0,0,0)==-3520 && WorldField(0,0,1)==7385 && WorldField(0,0,2)==250);
    assert(WorldField(0,0,3)==0 && WorldField(0,0,4)==1000000);
    for(int angle=0;angle<360;angle++){
        Basis b=turn((Basis){0,1},angle);
        double rad=angle*3.141592653589793/180.0;
        assert(fabs(b.fx-sin(rad))<1e-7 && fabs(b.fy-cos(rad))<1e-7);
    }
    run("inspect");assert(strstr(message,"-3520, 7385, 250"));
    assert(strstr(message,"non detecte"));nearby=1;run("inspect");assert(strstr(message,"proche"));
    unknown=1;run("inspect");assert(strstr(message,"non confirme"));unknown=0;
    run("rotate");assert(ReadItem(0,0,4)==15);
    x=-34.5f;y=75.25f;z=3.0f;run("move");
    assert(ReadItem(0,0,1)==570&&ReadItem(0,0,2)==400&&ReadItem(0,0,3)==50);
    run("undo");assert(ReadItem(0,0,1)==500);
    run("next");assert(selected[0]==1);
    x=-35.5f;y=71.25f;z=2.5f;
}
static void test_plan(void){
    const char *one="L1;2,63,2C89E0D0DC2BE180,1000,800,-200,359;";
    assert(parse_plan(one));
    const char *bad[]={"","L1","L2;","L1;0,0,","L1;0,0,0000000000000000,1,1,1,1;",
        "L1;0,0,2C89E0D0DC2BE180,0,0,0,0;0,0,2C89E0D0DC2BE180,1,1,0,1;",
        "L1;0,1,2C89E0D0DC2BE180,0,0,0,360;","L1;0,1,2C89E0D0DC2BE180,0,0,0,0;!",
        "L1;0,1,2C89E0D0DC2BE180,0,0,-201,0;","L1;55555555555555555555555"};
    for(unsigned i=0;i<COUNT(bad);i++){
        assert(!parse_plan(bad[i]));assert(ReadItem(2,63,4)==359 && !ReadItem(0,0,0));
    }
    assert(!AcceptPlan(PLAN_BYTES));
    assert(!AcceptPlan(1));
    strcpy(PlanBuffer(),fallback);assert(AcceptPlan((unsigned)strlen(fallback)));
}
int main(void){
    test_plan();
    modsdk_api api={.size=sizeof(api),.major=1,.minor=7,.game=game_info,.config_get=config,
        .log=logger,.tick_add=add_tick,.menu_page=page_fn,.menu_action=button,.menu_set_label=label_fn,
        .native_hash=resolve,.native_cells=cells,.native_call=call};
    modsdk_mod *self=(modsdk_mod *)&g;
    assert(LeonidaSelfTest()==0 && modsdk_mod_api()==0x10007);
    api.minor=6;assert(modsdk_mod_load(&api,self));api.minor=7;
    g.host="other";assert(modsdk_mod_load(&api,self));g.host="vodka";
    g.build="unknown";assert(modsdk_mod_load(&api,self));g.build="1794606036";
    plan="broken";assert(modsdk_mod_load(&api,self));plan=NULL;
    assert(!modsdk_mod_load(&api,self)&&on_tick&&count==11);
    for(int i=0;i<600;i++)on_tick(NULL);
    assert(native_count==0);
    bad_size=1;run("mark");bad_size=0;
    broken=1;run("mark");broken=0;
    in_car=1;run("mark");in_car=0;
    dead=1;run("mark");dead=0;
    fx=NAN;run("mark");fx=0;
    assert(HouseState(0)==0);
    run("mark");assert(HouseState(0)==1&&DistanceCm(0)==0);
    run("quote");time_ms+=12001;run("confirm");assert(Balance()==200000&&!offer.active);
    run("quote");person++;run("confirm");person--;run("confirm");assert(Balance()==200000);
    run("quote");tap("confirm");tap("cancel");on_tick(NULL);assert(!offer.active&&Balance()==200000);
    run("quote");x+=3.01f;run("confirm");assert(Balance()==200000);
    x=-32.5f;time_ms=0xffffff00U;run("quote");time_ms=44;run("confirm");run("confirm");
    assert(HouseState(0)==2 && Balance()==155000 && DistanceCm(0)==300);
    x=-35.5f;test_projection();
    run("home");run("mark");assert(!HouseState(1));
    x+=10;fx=1;fy=0;run("mark");run("quote");run("confirm");assert(Balance()==30000);
    assert(SetItem(1,0,1,570,600,0,90));
    assert(WorldField(1,0,0)==-2350 && WorldField(1,0,1)==7025);
    run("home");x+=15;run("mark");run("quote");run("confirm");assert(HouseState(2)==1&&Balance()==30000);
    run("home");x=-35.5f;run("quote");run("confirm");assert(HouseState(0)==1&&Balance()==66000);
    assert(HouseState(1)==2 && ReadItem(0,0,4)==15);
    puts("PASS simulated Mod SDK 1.7: menu, guarded reads, purchase, sale, projection, rollback, 360 angles");
}
