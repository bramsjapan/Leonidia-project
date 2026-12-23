#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <cstdio>
#include <limits>
#include "records.h"
using namespace toolz;
const Point start{10,20,7};
struct Sim {
    Point at=start;
    bool enabled=true,alive=true,same=true,ready=true,frozen=false,collision=true,found=true;
    int probes=0,moves=0;
    float floor=5;
    bool exists(){return alive;}
    bool sameActor(){return alive&&same;}
    bool available(){return enabled&&sameActor()&&ready;}
    bool loaded(){return ready;}
    void freeze(bool b){frozen=b;}
    void collide(bool b){collision=b;}
    void request(Point p){assert(valid(p));}
    void move(Point p){assert(frozen&&valid(p));at=p;++moves;}
    Point position(){return at;}
    bool ground(Point,float& z){++probes;z=floor;return found;}
};
void travel(){
    Sim g;Travel t;
    for(auto& loc:places)assert(valid(loc.point));
    assert(!valid({})&&!valid({NAN,0,1})&&!valid({1,1,1e9f}));
    g.enabled=false;t.begin(g,start,false,true,1);assert(!t.active()&&!g.frozen);
    g.enabled=true;t.begin(g,{},false,true,1);assert(!t.active());
    t.begin(g,places[4].point,false,false,1);
    assert(g.frozen&&g.at.z>=150);
    t.tick(g,2);g.ready=false;t.tick(g,702);g.ready=true;t.tick(g,704);
    assert(!g.probes);t.tick(g,1354);assert(g.at.z==6&&g.frozen);
    t.tick(g,1360);t.tick(g,2010);
    assert(!g.frozen&&!t.active()&&distance(t.previous,start)==0);
    auto dest=g.at;
    t.begin(g,t.previous,false,true,2020);
    for(Time n:{2030,2680,2690,3340})t.tick(g,n);
    assert(distance(g.at,start)==0&&distance(t.previous,dest)==0&&g.probes==1);
    for(int fail=0;fail<3;fail++){
        t.begin(g,dest,false,false,4000);
        g.ready=fail!=0;g.found=false;g.floor=fail==2?NAN:0;
        t.tick(g,4001);t.tick(g,4701);
        if(fail!=2)t.tick(g,28000);
        assert(t.mode==Mode::rollback&&distance(g.at,start)==0);
        g.ready=true;t.tick(g,28001);t.tick(g,28651);
        assert(!g.frozen&&!t.active()&&distance(t.previous,dest)==0);
    }
    t.begin(g,dest,false,true,30000);t.back(g,30001);
    g.ready=false;t.tick(g,48001);assert(!g.frozen&&!t.active()&&g.collision);
}
void flight(){
    Sim g;Travel t;
    Point a=step(start,0,1,1,1,10,.05f);
    assert(std::abs(distance(a,start)-.5f)<.001f&&a.z>start.z);
    assert(step(start,90,1,0,0,10,1).x>9.39f&&step(start,90,1,0,0,10,1).x<9.41f);
    assert(!distance(start,step(start,NAN,0,0,1,10,1)));
    t.begin(g,{},true,false,1);assert(g.frozen&&!g.collision);
    t.target=a;t.tick(g,10);g.floor=-20;t.land(g,11);
    assert(t.mode==Mode::flight);t.back(g,12);t.tick(g,13);t.tick(g,663);
    assert(g.collision&&!g.frozen&&!t.active()&&!distance(g.at,start));
    t.begin(g,{},true,false,700);g.floor=6;t.land(g,800);t.tick(g,801);t.tick(g,1451);
    assert(!g.frozen&&g.collision&&!t.active());
    t.begin(g,{},true,false,1500);g.same=false;int before=g.moves;t.tick(g,1501);
    assert(g.moves==before&&g.collision&&!g.frozen&&!t.active());
    g.same=true;t.begin(g,{},true,false,1600);t.emergency(g);
    assert(!g.frozen&&g.collision&&!t.active());
}
void snapshots(){
    Favorites f;f.points[7]=start;f.checksum=f.hash();assert(f.ok());
    f.points[7].x+=2;assert(!f.ok());
    uint8_t data[143+18+30]={};
    std::memcpy(data,"LND5\2",5);data[5]=12;
    data[13+41]=2;data[13+42+18+17]=1;
    size_t i=13+42+18+30;
    data[i]=2;double xyz[]={10,20,7,1,0};std::memcpy(data+i+1,xyz,sizeof xyz);
    auto finish=[&](){auto sum=crc(data,sizeof data-4);std::memcpy(data+sizeof data-4,&sum,4);};
    finish();Homes result{};
    assert(doors(data,sizeof data,result)==12&&distance(result[1],start)==0&&!valid(result[0]));
    for(size_t n=0;n<sizeof data;n++)assert(!doors(data,n,result));
    data[5]^=1;assert(!doors(data,sizeof data,result));
    data[4]=1;finish();assert(!doors(data,sizeof data,result));
    data[4]=2;data[54]=65;finish();assert(!doors(data,sizeof data,result));
    assert(distance(result[1],start)==0);
}
int main(){
    travel();flight();snapshots();
    std::puts("PASS: teleport and rollback, flight and cleanup, A2 and favorites");
}
