/* One independent editing session per instance. Coordinates in cm, yaw in degrees.
   Use only on the editor thread. No game calls or allocation. */
#ifndef API
#define API __attribute__((visibility("default")))
#endif
typedef unsigned long long Model;
static const Model models[]={
#include "models.inc"
};
enum { HOMES=3, LIMIT=64, HISTORY=48 };
typedef struct {int model,x,y,z,yaw;} Item;
typedef struct {Item slots[LIMIT];} Room;
typedef struct {int home,slot;Item before,after;} Change;
static Room rooms[HOMES], staged[HOMES];
static Change history[HISTORY];
static int head,length,cursor,loading,failed;
API int ModelCount(void){return sizeof(models)/sizeof(*models);}
API Model ModelHash(int id){return id>0 && id<=ModelCount()?models[id-1]:0;}
API int FindModel(Model hash){
 for(int i=0;i<ModelCount();i++) if(models[i]==hash)return i+1;
 return 0;
}
static int address(int h,int s){return h>=0 && h<HOMES && s>=0 && s<LIMIT;}
API int ReadItem(int h,int s,int field){
 if(!address(h,s))return 0;
 Item a=rooms[h].slots[s];
 switch(field){case 0:return a.model;case 1:return a.x;case 2:return a.y;case 3:return a.z;case 4:return a.yaw;}
 return 0;
}
static int validItem(Room *r,int slot,Item a){
 if(!ModelHash(a.model)||a.x<0||a.x>1000||a.y<0||a.y>800||
    a.z< -200||a.z>600||a.yaw<0||a.yaw>=360)return 0;
 for(int i=0;i<LIMIT;i++){
   Item b=r->slots[i];
   if(i!=slot && b.model && a.x==b.x && a.y==b.y && a.z==b.z)return 0;
 }
 return 1;
}
static void apply(int h,int s,Item a){
 if(cursor==HISTORY){head=(head+1)%HISTORY;cursor--;}
 Change *c=&history[(head+cursor)%HISTORY];
 c->home=h; c->slot=s; c->before=rooms[h].slots[s]; c->after=a;
 rooms[h].slots[s]=a;
 length=++cursor;
}
API int SetItem(int h,int s,int id,int x,int y,int z,int yaw){
 if(loading||!address(h,s))return 0;
 Item a={id,x,y,z,yaw};
 if(!validItem(&rooms[h],s,a))return 0;
 apply(h,s,a);return 1;
}
API int RemoveItem(int h,int s){
 if(loading||!address(h,s)||!rooms[h].slots[s].model)return 0;
 apply(h,s,(Item){0});return 1;
}
API int HistoryStep(int redo){
 if(loading || (redo?cursor==length:cursor==0))return -1;
 if(!redo)cursor--;
 Change *c=&history[(head+cursor)%HISTORY];
 rooms[c->home].slots[c->slot]=redo?c->after:c->before;
 if(redo)cursor++;
 return c->home*LIMIT+c->slot;
}
API void BeginLayout(void){
 loading=1; failed=0;
 for(int h=0;h<HOMES;h++)for(int i=0;i<LIMIT;i++)staged[h].slots[i]=(Item){0};
}
API int StageItem(int h,int s,int id,int x,int y,int z,int yaw){
 Item a={id,x,y,z,yaw};
 if(!loading||!address(h,s)||staged[h].slots[s].model||!validItem(&staged[h],s,a)){
  failed=1;return 0;
 }
 staged[h].slots[s]=a;return 1;
}
API int EndLayout(int commit){
 int allow=loading && commit && !failed;
 loading=0;
 if(allow){
  for(int h=0;h<HOMES;h++)for(int i=0;i<LIMIT;i++)rooms[h].slots[i]=staged[h].slots[i];
  head=length=cursor=0;
 }
 return allow;
}
