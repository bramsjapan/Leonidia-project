/* One short-lived, explicitly selected furniture object. Never serialize a handle.
 * Deferred moves are checked on later script ticks, never submitted twice. */
typedef struct {
    int active,lot,model,waiting,returning;
    unsigned stamp;
    uint64_t object[2];
    Point start,seen,target;
    double initial,heading,next;
} Live;
static Live live;
static double radians(double a){
    if(a<0)a+=6.28318530718;
    if(a>=6.28318530718)a-=6.28318530718;
    return a;
}
static int close_angle(double a,double b){
    double delta=positive(a-b);
    return delta<0.035||positive(delta-6.28318530718)<0.035;
}
static int live_read(Point *p,double *angle,int check_speed){
    uint64_t v=0;
    Item a;
    if(!live.active||live.lot!=home||HouseState(home)!=2||
       !eligible(live.object,&a,p)||a.model!=live.model||
       d2(*p,last)>9.0||!call_game(HEADING,live.object,&v))return 0;
    *angle=component(v);
    if(!(*angle>=-3.142&&*angle<=6.284))return 0;
    *angle=radians(*angle);
    if(check_speed){
        if(!call_game(STATIC_PROP,live.object,&v)||(v&255)||
           !call_game(SPEED,live.object,&v)||!(component(v)>=0&&component(v)<0.05))return 0;
    }
    return 1;
}
static void release_live(const char *msg){
    live=(Live){0};status(msg);
}
static void verify_move(void){
    if(!live.waiting)return;
    Point p;double heading;
    if(sample(CHECK_POSITION)!=OK||!live_read(&p,&heading,0)){
        release_live("Suivi perdu. Verifier le meuble.");return;
    }
    if(d2(p,live.target)<0.0009&&close_angle(heading,live.next)){
        live.waiting=0;live.seen=p;live.heading=heading;
        if(live.returning)release_live("Position initiale verifiee");
        else status("Deplacement verifie | Retour disponible");
    }else if(!--live.waiting)release_live("Mouvement non confirme. Verifier sur place.");
}
static void live_action(int op){
    uint64_t t=0;
    if(!call_game(TIMER,NULL,&t)){status("Minuteur indisponible");return;}
    Point p;double angle;
    if(op==LIVE_PICK){
        if(live.active){status("Terminer la selection en cours");return;}
        capture(0);
        if(!previous.valid)return;
        live=(Live){.active=1,.lot=home,.model=previous.item.model,.stamp=(unsigned)t,
                    .object={previous.handle[0],previous.handle[1]}};
        previous.valid=0;
        if(!live_read(&p,&angle,1)||d2(p,previous.p)>0.0001){
            release_live("Meuble fixe, mobile ou indisponible");return;
        }
        live.start=live.seen=p;live.initial=live.heading=angle;
        Line l={{0},0};append(&l,"Selection 60 s | ");append(&l,names[live.model-1]);status(l.s);
        return;
    }
    if(!live.active||live.lot!=home){status("Selectionner un meuble de ce bien");return;}
    if((unsigned)t-live.stamp>60000u){release_live("Selection expiree. Refaire le releve.");return;}
    if(!live_read(&p,&angle,1)||d2(p,live.seen)>0.0025||!close_angle(angle,live.heading)){
        status("Meuble change ou inaccessible. Mouvement refuse.");return;
    }
    if(op==LIVE_KEEP){
        Item current;
        if(!eligible(live.object,&current,&p)||current.model!=live.model||
           free_slot()<0||!validItem(&rooms[home],-1,current)){
            status("Plan plein ou point occupe. Selection conservee.");return;
        }
        insert_item(current);
        release_live("Copie ajoutee au plan | Enregistrer la session");return;
    }
    live.returning=op==LIVE_RETURN;
    Point q=live.returning?live.start:p;
    double next=live.returning?live.initial:angle;
    if(op==LIVE_TURN)next=radians(angle-0.2617993878);
    double side=op==LIVE_LEFT?-0.25:op==LIVE_RIGHT?0.25:0;
    double front=op==LIVE_IN?0.25:op==LIVE_OUT?-0.25:0;
    Basis f=direction[home];
    q.x+=side*f.fy+front*f.fx;q.y+=front*f.fy-side*f.fx;
    Item check;
    if(d2(q,live.start)>1.00001||d2(q,last)>9||!local_item(q,f,live.model,&check)){
        status("Hors piece ou limite de 1 m atteinte");return;
    }
    uint64_t args[]={live.object[0],live.object[1],pack_float(q.x)|(pack_float(q.y)<<32),
                     pack_float(q.z),pack_float(next),0,0,pack_float(-1)};
    if(!call_game(MOVE_PROP,args,NULL)){status("Mouvement refuse par le SDK");return;}
    live.target=q;live.next=next;live.waiting=30;live.stamp=(unsigned)t;
    status("Mouvement en attente de verification");
}
