/* One opt-in map pin per local lot. A landmark is never a calibrated door. */
static const Point bayside={-466.6,1231.9,3.8};
typedef struct {uint64_t id;Point p;int owned;} Pin;
static Pin pins[HOMES];
static int pin_here(int h){
    Pin *pin=&pins[h];
    if(!pin->id)return 0;
    uint64_t ok=0,v[2]={0};
    if(!call_game(PIN_EXISTS,&pin->id,&ok))return -1;
    if(!(ok&255)){pin->id=0;return 0;}
    if(!call_game(PIN_POSITION,&pin->id,v))return -1;
    Point p={component(v[0]),component(v[0]>>32),component(v[1])};
    /* Leave a recycled id alone. The minimap can project the altitude. */
    if(!sample_ok(p))return -1;
    p.z=pin->p.z;
    if(d2(p,pin->p)>0.25){pin->id=0;return -1;}
    return 1;
}
static int hide_pin(int h){
    int seen=pin_here(h);
    if(seen<=0)return !seen;
    uint64_t id=pins[h].id,ptr=(uintptr_t)&id;
    if(!call_game(PIN_REMOVE,&ptr,NULL)||id)return 0;
    pins[h]=(Pin){0};return 1;
}
static int show_pin(int h){
    int state=HouseState(h),owned=state==2;
    if(!state&&h)return 0;
    Point p=state?book.lots[h].door:bayside;
    Pin *pin=&pins[h];
    int seen=pin_here(h);
    if(seen<0)return 0;
    if(seen&&d2(pin->p,p)>0.0001&&!hide_pin(h))return 0;
    uint64_t style=owned?0xFA79D23F:0x1857A152;
    if(!pin->id){
        uint64_t a[]={style,pack_float(p.x)|(pack_float(p.y)<<32),pack_float(p.z)},id=0;
        if(!call_game(PIN_ADD,a,&id)||!id)return 0;
        *pin=(Pin){id,p,owned};
    }else if(pin->owned!=owned){
        uint64_t a[]={pin->id,style},ok=0;
        if(!call_game(PIN_STYLE,a,&ok)||!(ok&255))return 0;
        pin->owned=owned;
    }
    uint64_t sprite[]={pin->id,0x9386A142,0},scale[]={pin->id,pack_float(owned?1.0:1.35)},ok=0;
    return call_game(PIN_SPRITE,sprite,NULL)&&call_game(PIN_SCALE,scale,&ok)&&(ok&255);
}
static void refresh_pins(void){
    for(int h=0;h<HOMES;h++)if(pins[h].id){
        if(!((h&&!HouseState(h))?hide_pin(h):show_pin(h)))
            sdk->log(me,MODSDK_LOG_WARN,"Leonida: actualisation du repere impossible");
    }
}
static void map_action(int op){
    if(op==HIDE_MAP){status(hide_pin(home)?"Repere retire":"Retrait impossible");return;}
    if(home&&!HouseState(home)){status("Definir d'abord l'entree de ce bien");return;}
    int ok=show_pin(home);
    Line l={{0},0};
    append(&l,ok?"Repere demande | ":"Carte indisponible | ");
    if(!HouseState(home))append(&l,"Bayside Apartment | Entree a definir | ");
    else append(&l,HouseState(home)==2?"Acquis | ":"A vendre | ");
    integer(&l,cm(meters(last,HouseState(home)?book.lots[home].door:bayside))/100);
    append(&l," m");status(l.s);
}
