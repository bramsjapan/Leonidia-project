/* Leonida 0.3 offline layout core. No CRT, disk access, hooks or game calls. */
#ifdef _WIN32
#define API __declspec(dllexport)
#else
#define API
#endif
typedef struct { double x,y,z; } Point;
typedef struct { Point door; int placed, owned; } Lot;
typedef struct { int cash; Lot lots[3]; } Portfolio;
enum { OK, INVALID, OWNED, OVERLAP, UNPLACED, FAR_AWAY, FUNDS, NOT_OWNED };
static const int price[3]={45000,125000,185000};
static int coord(double x){return x > -100000 && x < 100000;}
static int valid(int i, Point p){
 return i>=0 && i<3 && coord(p.x) && coord(p.y) && coord(p.z);
}
static double d2(Point a, Point b){
 double x=a.x-b.x,y=a.y-b.y,z=a.z-b.z;
 return x*x+y*y+z*z;
}
static int place(Portfolio *s,int i,Point p){
 if(!valid(i,p)) return INVALID;
 if(s->lots[i].owned) return OWNED;
 for(int j=0;j<3;j++)
  if(i!=j && s->lots[j].placed && d2(s->lots[j].door,p)<64) return OVERLAP;
 s->lots[i].door=p;
 s->lots[i].placed=1;
 return OK;
}
static int trade(Portfolio *s,int i,Point p,int buy){
 if(!valid(i,p)) return INVALID;
 Lot *l=&s->lots[i];
 if(!l->placed) return UNPLACED;
 if(d2(l->door,p)>9) return FAR_AWAY;
 if(buy){
  if(l->owned) return OWNED;
  if(s->cash<price[i]) return FUNDS;
  s->cash-=price[i];
 } else {
  if(!l->owned) return NOT_OWNED;
  s->cash+=price[i]*4/5;
 }
 l->owned=!!buy;
 return OK;
}
#define CHECK(expr) do{if(!(expr))return __LINE__;}while(0)
API int LeonidaSelfTest(void){
 Portfolio s={200000,{{{0,0,0},0,0}}};
 Point a={12,3,7}, b={20,3,7}, c={31,1,7}, edge={12,3,10};
 CHECK(trade(&s,0,a,1)==UNPLACED);
 CHECK(place(&s,-1,a)==INVALID);
 CHECK(place(&s,3,a)==INVALID);
 CHECK(place(&s,0,(Point){100000,0,0})==INVALID);
 CHECK(place(&s,0,a)==OK);
 CHECK(place(&s,1,edge)==OVERLAP);
 CHECK(place(&s,1,b)==OK);
 CHECK(trade(&s,0,b,1)==FAR_AWAY);
 CHECK(trade(&s,0,edge,1)==OK && s.cash==155000);
 CHECK(trade(&s,0,a,1)==OWNED);
 CHECK(place(&s,0,c)==OWNED);
 CHECK(trade(&s,1,b,1)==OK && s.cash==30000);
 CHECK(place(&s,2,c)==OK);
 CHECK(trade(&s,2,c,1)==FUNDS && !s.lots[2].owned);
 CHECK(trade(&s,0,a,0)==OK && s.cash==66000);
 CHECK(trade(&s,0,a,0)==NOT_OWNED && s.cash==66000);
 CHECK(trade(&s,1,b,0)==OK && s.cash==166000);
 return 0;
}
static volatile int result=-1;
API int LeonidaStatus(void){return result;}
API int DllMainCRTStartup(void *module,unsigned reason,void *reserved){
 (void)module; (void)reserved;
 if(reason==1){result=LeonidaSelfTest();return result==0;}
 return 1;
}
#include "layout.c"
