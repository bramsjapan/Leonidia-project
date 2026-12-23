#pragma once
#include <cmath>
#include <algorithm>
#include <cstdint>
namespace toolz {
using Time = uint64_t;
struct Point { float x=0,y=0,z=0; };
struct Place {const char* title;Point point;};
// Approximate exterior markers. Resolve terrain in game before releasing the player.
constexpr Place places[]={
    {"Residence Soleil",{-2370.24f,-5610.80f,4.25f}},
    {"Keys / Jason",{-2350,-5536.6f,7.1f}},
    {"Bayside Apartment",{-466.6f,1231.9f,3.8f}},
    {"Vice City / centre",{-510,-458.5f,4.54f}},
    {"Aeroport VCIA",{-3764.1f,-421.5f,9.27f}},
    {"Ocean Beach",{1801.1f,310.7f,4.6f}},
    {"Washington Beach",{936.6f,2906.2f,6.6f}},
    {"Albany Hotel",{2008.8f,1785.3f,8.3f}},
    {"Beach Club",{1669.1f,-1650.7f,3.9f}},
    {"Caledonia Boulevard",{-670.7f,1385.5f,3.7f}},
    {"Bonita Court",{1510.8f,2053.2f,5.9f}},
    {"Ambrosia / Circuit",{-2966,4635.8f,25.4f}},
    {"Ambrosia / Fourriere",{-2888.3f,4299.7f,24.3f}},
    {"Port Gellhorn / Motel",{-5362.8f,3483.1f,67.3f}},
    {"Port Gellhorn / Gare",{-6626.4f,3654.5f,5.4f}},
    {"Port Gellhorn / 24-7",{-6361.9f,3532.1f,7.7f}}
};
constexpr int count=int(sizeof(places)/sizeof(Place));
inline bool valid(Point p){
    return p.x>=-15872&&p.x<=8704&&p.y>=-11264&&p.y<=13312&&p.z>=-500&&p.z<=5000&&(p.x||p.y||p.z);
}
inline float distance(Point a,Point b){
    float x=a.x-b.x,y=a.y-b.y,z=a.z-b.z;return std::sqrt(x*x+y*y+z*z);
}
inline Point step(Point p,float heading,float forward,float right,float up,float speed,float dt){
    if(!std::isfinite(heading)||!std::isfinite(dt))return p;
    float a=heading*0.01745329252f;
    float scale=std::clamp(dt,0.f,.06f)*speed/std::max(1.f,std::sqrt(forward*forward+right*right+up*up));
    Point to{p.x+scale*(right*std::cos(a)-forward*std::sin(a)),
             p.y+scale*(right*std::sin(a)+forward*std::cos(a)),p.z+scale*up};
    return valid(to)?to:p;
}
enum class Mode{idle,flight,stream,settle,rollback};
struct Travel {
    Mode mode=Mode::idle;
    Point from,target,previous;
    Time deadline=0,stable=0,probe=0;
    bool exact=false,leavingFlight=false;
    const char* message="";
    bool active()const{return mode!=Mode::idle;}
    template<class Game> void begin(Game& g,Point dest,bool fly,bool known,Time now){
        if(active()||!g.available()){message="A pied, au sol, en mode libre";return;}
        Point origin=g.position();
        if(!valid(origin)||(!fly&&!valid(dest))){message="Position invalide";return;}
        from=origin;stable=0;probe=0;exact=known;leavingFlight=false;
        g.freeze(true);
        if(fly){
            mode=Mode::flight;g.collide(false);target=origin;message="Vol libre";return;
        }
        mode=Mode::stream;target=dest;deadline=now+24000;
        target.z=known?dest.z:std::max(150.f,dest.z+60.f);
        g.move(target);message="Chargement du terrain...";
    }
    template<class Game> void release(Game& g){
        if(leavingFlight||mode==Mode::flight)g.collide(true);
        g.freeze(false);mode=Mode::idle;
    }
    template<class Game> void emergency(Game& g){
        if(!active())return;
        if(g.exists()){
            if(g.sameActor()){g.request(from);g.move(from);}
            release(g);
        }
        mode=Mode::idle;message="Deplacement interrompu";
    }
    template<class Game> void back(Game& g,Time now){
        if(!active()||mode==Mode::rollback)return;
        if(!g.sameActor()){emergency(g);return;}
        leavingFlight=leavingFlight||mode==Mode::flight;
        mode=Mode::rollback;target=from;stable=0;deadline=now+18000;
        g.request(from);g.move(from);message="Retour au depart...";
    }
    template<class Game> void land(Game& g,Time now){
        if(mode!=Mode::flight)return;
        float z;
        if(!g.loaded()||!g.ground(target,z)||!(z>=-500&&z<4999)||std::abs(z-target.z)>3.f){
            message="Sol trop loin : descends ou Retour arriere";return;
        }
        target.z=z+1.f;g.move(target);stable=0;deadline=now+8000;
        mode=Mode::settle;leavingFlight=true;message="Atterrissage...";
    }
    template<class Game> void tick(Game& g,Time now){
        if(!active())return;
        if(!g.sameActor()){emergency(g);return;}
        if(mode==Mode::flight){
            g.freeze(true);g.collide(false);g.request(target);g.move(target);return;
        }
        if(now>=deadline){
            if(mode==Mode::rollback)emergency(g);else back(g,now);
            return;
        }
        g.request(target);
        Point actual=g.position();
        if(!valid(actual)||distance(actual,target)>3.f||!g.loaded()){stable=0;return;}
        if(!stable){stable=now;return;}
        if(now-stable<650)return;
        if(mode==Mode::stream){
            if(!exact){
                if(now<probe)return;
                probe=now+350;
                float z=0;
                bool ok=g.ground(target,z);
                if(!std::isfinite(z)){back(g,now);return;}
                if(!ok||!(z>=-500&&z<4999))return;
                target.z=z+1.f;
            }
            mode=Mode::settle;stable=0;deadline=now+9000;
            g.move(target);message="Verification du sol...";return;
        }
        bool cancel=mode==Mode::rollback;
        if(!cancel)previous=from;
        release(g);message=cancel?"Retour au depart":"Arrivee";
    }
};
}
