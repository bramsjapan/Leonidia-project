/* One session, three test lots. Host serializes access on a single simulation
 * thread. No game mutations, files or OS calls. All money is synthetic. */
#include "../v03/leonida.c"

enum Command { CHECK_POSITION=0, MARK=1, OFFER=2, CONFIRM=3, CANCEL=4 };
enum VisitResult { BAD_SAMPLE=10, ACTOR_CHANGED, OFFER_READY, NO_OFFER, EXPIRED, CANCELLED };
typedef struct { double fx, fy; } Basis;
typedef struct { Model lo,hi; } Person;
typedef struct { int active,home,buy; unsigned when; } Offer;
static Portfolio book={.cash=200000};
static Basis direction[HOMES];
static Person owner;
static Offer offer;
static Point last;
static int sampled;

static int same(Person a,Person b){return a.lo==b.lo && a.hi==b.hi;}
static int home_ok(int h){return h>=0 && h<HOMES;}
static int sample_ok(Point p){return valid(0,p) && (p.x!=0 || p.y!=0 || p.z!=0);}
static int cm(double m){return (int)(m*100+(m<0 ? -0.5 : 0.5));}
static double meters(Point a,Point b){return __builtin_sqrt(d2(a,b));}

API void CancelVisit(void){offer.active=0; sampled=0;}
API int Balance(void){return book.cash;}
API int HouseState(int h){
    if(!home_ok(h))return -1;
    return !book.lots[h].placed ? 0 : (book.lots[h].owned ? 2 : 1);
}
API int Quote(int h){
    if(!home_ok(h))return -1;
    return book.lots[h].owned ? price[h]*4/5 : price[h];
}
API int DistanceCm(int h){
    if(!sampled || HouseState(h)<1)return -1;
    return cm(meters(last,book.lots[h].door));
}
API int Visit(int h,int op,Model lo,Model hi,unsigned now,
              double x,double y,double z,double fx,double fy){
    Person actor={lo,hi};
    Point p={x,y,z};
    Offer prior=offer;
    CancelVisit();  /* a confirmation is always consumed, including failures */
    if(op==CANCEL)return CANCELLED;
    if(!home_ok(h)||op<CHECK_POSITION||op>CONFIRM||!(lo||hi)||!sample_ok(p))return BAD_SAMPLE;
    if((owner.lo||owner.hi) && !same(owner,actor))return ACTOR_CHANGED;
    last=p; sampled=1;
    if(op==CHECK_POSITION)return OK;
    if(op==MARK){
        double n=fx*fx+fy*fy;
        if(!(n>0.25 && n<1.1))return BAD_SAMPLE;
        int r=place(&book,h,p);
        if(r==OK){
            double length=__builtin_sqrt(n);
            direction[h]=(Basis){fx/length,fy/length};
            owner=actor;
        }
        return r;
    }
    int buy=!book.lots[h].owned;
    if(op==CONFIRM){
        if(!prior.active||prior.home!=h||prior.buy!=buy)return NO_OFFER;
        if(now-prior.when>12000u)return EXPIRED;
        return trade(&book,h,p,buy);
    }
    if(!book.lots[h].placed)return UNPLACED;
    if(d2(p,book.lots[h].door)>9)return FAR_AWAY;
    if(buy && book.cash<price[h])return FUNDS;
    offer=(Offer){1,h,buy,now};
    return OFFER_READY;
}

/* Midpoint of the opening in v03/template.html is (470,800).
 * Plan +Y points out, the player faces in. yaw is clockwise in degrees.
 * Return position AND a unit facing direction, avoiding Euler conventions. */
typedef struct {Point point; Basis facing;} Pose;
static Basis turn(Basis b,int degrees){
    /* Exact quadrant swaps, then Taylor on [-pi/4,pi/4]. No CRT dependency. */
    while(degrees>=45){b=(Basis){b.fy,-b.fx};degrees-=90;}
    double x=degrees*0.017453292519943295, q=x*x;
    double c=1+q*(-0.5+q*(1.0/24+q*(-1.0/720+q/40320)));
    double s=x*(1+q*(-1.0/6+q*(1.0/120+q*(-1.0/5040+q/362880))));
    return (Basis){b.fx*c+b.fy*s,b.fy*c-b.fx*s};
}
static int project(int h,int slot,Pose *pose){
    if(!address(h,slot)||HouseState(h)!=2)return 0;
    Item a=rooms[h].slots[slot];
    if(!a.model)return 0;
    Point door=book.lots[h].door;
    Basis f=direction[h];
    double right=(a.x-470)/100.0, forward=(800-a.y)/100.0;
    pose->point=(Point){door.x+right*f.fy+forward*f.fx,
                        door.y-right*f.fx+forward*f.fy,door.z+a.z/100.0};
    pose->facing=turn(f,a.yaw);
    return 1;
}
API int WorldField(int h,int slot,int field){
    Pose p;
    if(!project(h,slot,&p))return -2147483647;
    switch(field){
        case 0:return cm(p.point.x);
        case 1:return cm(p.point.y);
        case 2:return cm(p.point.z);
        case 3:return (int)(p.facing.fx*1000000);
        case 4:return (int)(p.facing.fy*1000000);
        default:return -2147483647;
    }
}
API int MoveHere(int h,int slot){
    if(!sampled||!address(h,slot)||HouseState(h)!=2)return 0;
    Item a=rooms[h].slots[slot];
    Basis f=direction[h];
    Point door=book.lots[h].door;
    double dx=last.x-door.x,dy=last.y-door.y;
    return SetItem(h,slot,a.model,470+cm(dx*f.fy-dy*f.fx),
                   800-cm(dx*f.fx+dy*f.fy),cm(last.z-door.z),a.yaw);
}
