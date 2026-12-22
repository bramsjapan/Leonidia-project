/* Synthetic game reads shared by the C tests and the Windows DLL host. */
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
    assert(m&&page&&*name);return 0;
}
static int label_fn(modsdk_mod *m,const char *page,const char *k,const char *l){
    assert(m&&page&&*k&&*l);return 0;
}
typedef struct {const char *name;modsdk_menu_fn fn;void* ctx;} Button;
static Button buttons[48];static unsigned count;
static int button(modsdk_mod *m,const char *page,const char *k,const char *l,modsdk_menu_fn fn,void *arg){
    assert(m&&page&&*k&&*l);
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
 "GET_GAME_TIMER","IS_MODEL_VALID","_IS_THIS_MODEL_AN_OBJECT","DOES_OBJECT_OF_TYPE_EXIST_AT_COORDS",
 "IS_ENTITY_AN_OBJECT","IS_ENTITY_ATTACHED","IS_ENTITY_A_MISSION_ENTITY","GET_ENTITY_POPULATION_TYPE","GET_ENTITY_MODEL","HAS_MODEL_LOADED","GET_MODEL_DIMENSIONS"};
static uint64_t resolve(const char *name){
    for(unsigned i=0;i<COUNT(allowed);i++)if(!strcmp(allowed[i],name))return i+1;
    assert(!"unexpected native");return 0;
}
static int bad_size,broken,in_car,dead,unknown,nearby;
static int cells(uint64_t f,uint32_t *args,uint32_t *ret){
    const unsigned ac[]={0,2,2,5,3,2,0,1,1,5,2,2,2,2,2,1,3},rc[]={2,1,1,1,2,2,1,1,1,1,1,1,1,1,1,1,0};
    assert(f>=1&&f<=17);*args=ac[f-1];*ret=rc[f-1]+(bad_size&&f==5);
    return 0;
}
static uint64_t bits(float n){union {float f;uint32_t u;} x={.f=n};return x.u;}
static float x=-35.5f,y=71.25f,z=2.5f,fx=0,fy=1;
static unsigned time_ms=1000;
static uint64_t person=0x1000000000000001ULL;
static int page_link(modsdk_mod *m,const char *page,const char *k,const char *l,const char *target){
    assert(m&&page&&k&&l&&target);return 0;
}
static double group,row=1;
static double menu_get(modsdk_mod *m,const char *p,const char *k,double val){
    (void)val;assert(m&&!strcmp(p,"catalog"));return !strcmp(k,"group")?group:row;
}
static int choice(modsdk_mod *m,const char *p,const char *k,const char *l,const char *const *labels,
                  uint32_t n,uint32_t index,modsdk_menu_fn fn,void *user){
    assert(m&&p&&k&&l&&labels&&n==55&&!index&&fn&&!user);return 0;
}
static int number_fn(modsdk_mod *m,const char *p,const char *k,const char *l,double lo,double hi,
                  double step,double value,int decimals,modsdk_menu_fn fn,void *user){
    assert(m&&p&&k&&l&&lo==1&&hi==100&&step==1&&value==1&&!decimals&&fn&&!user);return 0;
}
static float object_x=-34.5f;
static int is_mission,is_attached,bad_count;
static const uint64_t sofa=0x2C89E0D0DC2BE180ULL;
static int nearby_call(modsdk_mod *m,const char *name,const uint64_t *a,uint32_t n,uint64_t *r){
    assert(m&&!strcmp(name,"NearbyEntities")&&n==6&&a[0]==2&&a[3]==bits(3.0f)&&a[5]==16);
    uint64_t *list=(uint64_t *)(uintptr_t)a[4];
    list[0]=91;list[1]=9876;r[0]=bad_count?17:1;return 0;
}
static int object_call(uint64_t f,const uint64_t *a,uint64_t *r){
    assert(a[1]==9876);
    switch(f){
        case 2:case 11:r[0]=1;break;
        case 5:r[0]=bits(object_x)|(bits(72.5f)<<32);r[1]=bits(2.5f);break;
        case 6:r[0]=bits(1.0f);r[1]=0;break;
        case 12:r[0]=is_attached;break;
        case 13:r[0]=is_mission;break;
        case 14:r[0]=3;break;
        case 15:r[0]=sofa;break;
        default:assert(0);
    }
    return 0;
}

static int call(modsdk_mod *m,uint64_t f,const uint64_t *a,uint32_t n,uint64_t *r,uint32_t nr){
    assert(m);native_count++;
    unsigned aa,rr;cells(f,&aa,&rr);assert(n==aa && nr==rr);
    if(a&&a[0]==91)return object_call(f,a,r);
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
        case 16:r[0]=1;break;
        case 17:{
            assert(!(a[1]%16)&&!(a[2]%16)&&!r&&a[0]==sofa);
            float *lo=(float *)(uintptr_t)a[1],*hi=(float *)(uintptr_t)a[2];
            lo[0]=-1;lo[1]=-.45f;lo[2]=0;hi[0]=1;hi[1]=.45f;hi[2]=.70f;
            break;
        }
        case 10:
            assert(a[0]==(bits(-35.2f)|(bits(73.85f)<<32)));
            assert(a[1]==bits(2.5f)&&a[2]==bits(1.0f));
            assert(a[3]==0x2C89E0D0DC2BE180ULL&&a[4]==0);
            r[0]=nearby;break;
        default:assert(0);
    }
    return MODSDK_OK;
}
static modsdk_api fake_api(void){
    modsdk_api api={.size=sizeof(api),.major=1,.minor=7,.game=game_info,.config_get=config,
        .log=logger,.tick_add=add_tick,.menu_page=page_fn,.menu_action=button,.menu_set_label=label_fn,
        .menu_choice=choice,.menu_number=number_fn,.menu_get_value=menu_get,.menu_submenu=page_link,.game_call=nearby_call,
        .native_hash=resolve,.native_cells=cells,.native_call=call};
    return api;
}
