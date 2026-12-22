/* Capture independent furniture as an editable record. No entity is changed. */
static const unsigned char category[]={
#include "groups.inc"
};
static const struct {const char *name; int first,count;} shelves[]={
#include "shelves.inc"
};
static int shelf,index_on_page;
static int wanted(void){
    if(index_on_page>=shelves[shelf].count)return 0;
    return shelves[shelf].first+index_on_page;
}
static void catalog_label(void){
    int id=wanted();
    page_label("catalog","preview",id?names[id-1]:"Rang vide. Revenir au premier modele.");
}
static int free_slot(void){
    for(int i=0;i<LIMIT;i++)if(!ReadItem(home,i,0))return i;
    return -1;
}
static int local_item(Point world,Basis front,int model,Item *out){
    if(!sample_ok(world)||HouseState(home)!=2||!ModelHash(model))return 0;
    double norm=front.fx*front.fx+front.fy*front.fy;
    if(!(norm>0.25&&norm<1.10))return 0;
    Point door=book.lots[home].door;
    Basis f=direction[home];
    double dx=world.x-door.x,dy=world.y-door.y;
    int x=470+cm(dx*f.fy-dy*f.fx),y=800-cm(dx*f.fx+dy*f.fy),z=cm(world.z-door.z);
    if(x<0||x>1000||y<0||y>800||z< -200||z>600)return 0;
    int angle=0;double best=-2;
    for(int i=0;i<360;i++){
        Basis test=turn(f,i);
        double dot=test.fx*front.fx+test.fy*front.fy;
        if(dot>best){best=dot;angle=i;}
    }
    *out=(Item){model,x,y,z,angle};return 1;
}
static void insert_item(Item a){
    int s=free_slot();
    if(s<0){status("Plan plein (64 exemplaires)");return;}
    if(!SetItem(home,s,a.model,a.x,a.y,a.z,a.yaw)){status("Emplacement hors plan ou deja occupe");return;}
    selected[home]=s;status("Objet ajoute au plan uniquement");
}
static void use_catalog(int replace){
    int id=wanted();
    Item a;
    if(!id){status("Choisir un rang existant");return;}
    if(replace){
        a=rooms[home].slots[selected[home]];
        if(!a.model){status("Selectionner un objet du plan");return;}
        if(a.model==id){status("Modele deja selectionne");return;}
    }else if(!local_item(last,direction[home],id,&a)){status("Position hors du plan");return;}
    uint64_t key=ModelHash(id),ok=0;
    if(!call_game(MODEL_OK,&key,&ok)||!(ok&255)||
       !call_game(IS_PROP,&key,&ok)||!(ok&255)){status("Modele non confirme");return;}
    read_dimensions(id);
    if(replace){
        status(SetItem(home,selected[home],id,a.x,a.y,a.z,a.yaw)?
            "Modele remplace dans le plan":"Remplacement refuse");
    }else insert_item(a);
}
typedef struct {int valid,lot;Item item;Point p;uint64_t handle[2];} Capture;
static Capture previous;
static int eligible(uint64_t *object,Item *out,Point *p){
    uint64_t result=0,pos[2]={0},front[2]={0};
    if(!(object[0]|object[1]) || (object[0]==owner.lo && object[1]==owner.hi))return 0;
    if(!call_game(EXISTS,object,&result)||!(result&255)||
       !call_game(OBJECT_TYPE,object,&result)||!(result&255)||
       !call_game(ATTACHED,object,&result)||(result&255)||
       !call_game(MISSION,object,&result)||(result&255)||
       !call_game(POPULATION,object,&result)||result==7||
       !call_game(ENTITY_MODEL,object,&result))return 0;
    int id=FindModel(result);
    if(!id)return 0;
    int g=category[id-1];
    if(g!=4&&g!=6&&g!=7&&g!=8&&g!=9)return 0;
    uint64_t args[]={object[0],object[1],1};
    if(!call_game(POSITION,args,pos)||!call_game(FORWARD,object,front))return 0;
    *p=(Point){component(pos[0]),component(pos[0]>>32),component(pos[1])};
    Basis f={component(front[0]),component(front[0]>>32)};
    return local_item(*p,f,id,out);
}
static void capture(int copy){
    Capture old=previous; previous.valid=0;
    if(copy && (!old.valid||old.lot!=home)){status("Relever un meuble avant de le copier");return;}
    if(!sdk->game_call){status("Lecture du mobilier indisponible");return;}
    /* See the typed world::entities_near API. Objects only, max 16, 3 m. */
    _Alignas(16) uint64_t objects[16][2]={{0}};
    uint64_t args[]={2,pack_float(last.x)|(pack_float(last.y)<<32),pack_float(last.z),
                     pack_float(3.0),(uint64_t)(uintptr_t)objects,COUNT(objects)},ret[2]={0};
    if(sdk->game_call(me,"NearbyEntities",args,COUNT(args),ret)!=MODSDK_OK||ret[0]>COUNT(objects)){
        status("Lecture du mobilier refusee par le SDK");return;
    }
    double best=9.000001;
    for(unsigned i=0;i<ret[0];i++){
        Item item;Point p;
        if(!eligible(objects[i],&item,&p))continue;
        double distance=d2(last,p);
        if(distance>=best)continue;
        best=distance;previous=(Capture){1,home,item,p,{objects[i][0],objects[i][1]}};
    }
    if(!previous.valid){status("Aucun meuble eligible dans le plan a 3 m");return;}
    read_dimensions(previous.item.model);
    if(!copy){
        Line l={{0},0};append(&l,"Releve : ");append(&l,names[previous.item.model-1]);
        append(&l," | ");integer(&l,previous.item.yaw);append(&l," deg");
        status(l.s);return;
    }
    Capture now=previous;previous.valid=0;
    if(old.item.model!=now.item.model||old.item.yaw!=now.item.yaw||d2(old.p,now.p)>0.01){
        status("Objet change. Refaire le releve.");return;
    }
    insert_item(now.item);
}
static void change_item(int op,int s){
    Item a=rooms[home].slots[s];
    switch(op){
    case REMOVE_ITEM:
        status(RemoveItem(home,s)?"Retire du plan. Annulation possible.":"Retrait refuse");return;
    case COPY_ITEM:
        for(int d=50;d<=1000;d+=50){
            for(int sign=-1;sign<=1;sign+=2){
                Item b=a;b.x+=sign*d;
                if(validItem(&rooms[home],-1,b)){insert_item(b);return;}
            }
        }
        status("Pas de place sur cet axe");return;
    case LEFT_5:a.x-=5;break;
    case RIGHT_5:a.x+=5;break;
    case IN_5:a.y-=5;break;
    case OUT_5:a.y+=5;break;
    case HIGHER:a.z+=5;break;
    case LOWER:a.z-=5;break;
    case TURN_BACK:a.yaw=(a.yaw+345)%360;break;
    case ROTATE_ITEM:a.yaw=(a.yaw+15)%360;break;
    default:return;
    }
    status(SetItem(home,s,a.model,a.x,a.y,a.z,a.yaw)?"Plan ajuste":"Limite atteinte ou ancre occupee");
}
static void edit_history(int redo){
    if((redo?cursor==length:!cursor)||history[(head+cursor-!redo)%HISTORY].home!=home){
        status("Aucune edition disponible sur ce bien");return;
    }
    int k=HistoryStep(redo);
    if(k>=0)selected[home]=k%LIMIT;
    status(k<0?"Operation refusee":redo?"Edition retablie":"Edition annulee");
}
