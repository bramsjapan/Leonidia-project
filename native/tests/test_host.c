/* Fake host using the exact SDK table. Read-only calls are checked by name.
 * A nonzero high cell on the test actor catches accidental 32/64-bit truncation. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "../plugin.c"

#include "fake_sdk.h"
#include "fake_extra.h"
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
    assert(Measure(ReadItem(0,0,0),3)==100 && Clearance(0,0)==-2);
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
#include "test_world.h"
int main(void){
    test_plan();
    modsdk_api api=fake_api();
    modsdk_mod *self=(modsdk_mod *)&g;
    assert(LeonidaSelfTest()==0 && modsdk_mod_api()==0x10007);
    api.minor=6;assert(modsdk_mod_load(&api,self));api.minor=7;
    g.host="other";assert(modsdk_mod_load(&api,self));g.host="vodka";
    g.build="unknown";assert(modsdk_mod_load(&api,self));g.build="1794606036";
    plan="broken";assert(modsdk_mod_load(&api,self));plan=fallback;
    assert(!modsdk_mod_load(&api,self)&&on_tick&&count==COUNT(actions));
    for(int i=0;i<600;i++)on_tick(NULL);
    assert(native_count==0);
    bad_size=1;run("mark");bad_size=0;
    broken=1;run("mark");broken=0;
    in_car=1;run("mark");in_car=0;
    dead=1;run("mark");dead=0;
    fx=NAN;run("mark");fx=0;
    assert(HouseState(0)==0);
    run("map");run("map");assert(added==1&&as_float(xy)==-466.6f&&as_float(alt)==3.8f);
    assert(scale==bits(1.35f)&&style==0x1857A152);
    run("mark");assert(removed==1&&added==2&&as_float(xy)==x);assert(HouseState(0)==1&&DistanceCm(0)==0);
    run("quote");time_ms+=12001;run("confirm");assert(Balance()==200000&&!offer.active);
    run("quote");person++;run("confirm");person--;run("confirm");assert(Balance()==200000);
    run("quote");tap("confirm");tap("cancel");on_tick(NULL);assert(!offer.active&&Balance()==200000);
    run("quote");x+=3.01f;run("confirm");assert(Balance()==200000);
    x=-32.5f;time_ms=0xffffff00U;run("quote");time_ms=44;run("confirm");run("confirm");
    assert(HouseState(0)==2 && Balance()==155000 && DistanceCm(0)==300);
    assert(style==0xFA79D23F&&added==2&&scale==bits(1));
    run("hide");run("hide");assert(removed==2&&!marker);
    puts("PASS map mock: Bayside, door, ownership, no duplicate, removal");
    x=-35.5f;test_live();test_projection();test_furnishing();test_storage();test_exchange();
    run("home");run("mark");assert(!HouseState(1));
    x+=10;fx=1;fy=0;run("mark");run("quote");run("confirm");assert(Balance()==30000);
    assert(SetItem(1,0,1,570,600,0,90));
    assert(WorldField(1,0,0)==-2350 && WorldField(1,0,1)==7025);
    run("home");x+=15;run("mark");run("quote");run("confirm");assert(HouseState(2)==1&&Balance()==30000);
    run("home");x=-35.5f;run("quote");run("confirm");assert(HouseState(0)==1&&Balance()==66000);
    assert(HouseState(1)==2 && ReadItem(0,0,4)==15);
    test_geometry();
    puts("PASS simulated Mod SDK 1.7: menu, guarded reads, purchase, sale, projection, rollback, 360 angles");
}
