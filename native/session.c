/* Portable local test-session file, not a GTA save. All numbers explicitly
 * little endian. Actor handles and pending transactions never cross launches. */
enum { BROWSER=1, FIELD=2, VALIDATE=0, APPLY_ALL=1, PLAN_ONLY=2 };
typedef union { double d; Model u; } NumberBits;
_Static_assert(sizeof(Model)==8 && sizeof(double)==8 && sizeof(int)==4,"unsupported ABI");
typedef struct {unsigned i,end;int ok;} Stream;
static void emit(Stream *s,Model n,unsigned bytes){
    if(bytes>s->end-s->i){s->ok=0;return;}
    for(unsigned i=0;i<bytes;i++){transfer[s->i++]=(char)(n&255);n>>=8;}
}
static Model take(Stream *s,unsigned bytes){
    if(bytes>s->end-s->i){s->ok=0;return 0;}
    Model n=0;
    for(unsigned i=0;i<bytes;i++)n|=(Model)(unsigned char)transfer[s->i++]<<(8*i);
    return n;
}
static void emit_num(Stream *s,double d){emit(s,(NumberBits){.d=d}.u,8);}
static double take_num(Stream *s){return (NumberBits){.u=take(s,8)}.d;}
/* CRC for accidental damage only. */
static unsigned checksum(unsigned n){
    unsigned crc=~0u;
    for(unsigned i=0;i<n;i++){
        crc^=(unsigned char)transfer[i];
        for(unsigned j=0;j<8;j++)crc=(crc>>1)^((0u-(crc&1u))&0xedb88320u);
    }
    return ~crc;
}
API unsigned SaveSnapshot(unsigned kind,unsigned seq){
    if(loading || (kind!=BROWSER&&kind!=FIELD) || !seq)return 0;
    Stream s={0,PLAN_BYTES,1};
    emit(&s,0x35444e4c,4);emit(&s,kind,1);emit(&s,seq,4);emit(&s,(unsigned)book.cash,4);
    for(int h=0;h<HOMES;h++){
        Point p=book.lots[h].door;Basis b=direction[h];
        emit(&s,HouseState(h),1);
        emit_num(&s,p.x);emit_num(&s,p.y);emit_num(&s,p.z);
        emit_num(&s,b.fx);emit_num(&s,b.fy);
        unsigned count=0;
        for(int i=0;i<LIMIT;i++)count+=rooms[h].slots[i].model!=0;
        emit(&s,count,1);
        for(int i=0;i<LIMIT;i++){
            Item a=rooms[h].slots[i];
            if(!a.model)continue;
            emit(&s,i,1);emit(&s,ModelHash(a.model),8);
            emit(&s,(unsigned)a.x,2);emit(&s,(unsigned)a.y,2);
            emit(&s,(unsigned)(a.z+200),2);emit(&s,(unsigned)a.yaw,2);
            Bounds b=measured[a.model];
            int known=sane(b);
            emit(&s,known,1);
            if(known)for(int j=0;j<6;j++)emit(&s,(unsigned)(b.v[j]+2000),2);
        }
    }
    emit(&s,checksum(s.i),4);
    return s.ok?s.i:0;
}
static unsigned decode(unsigned n,unsigned kind,unsigned mode,Person who){
    if(loading||n<143||n>PLAN_BYTES||mode>PLAN_ONLY||(kind!=BROWSER&&kind!=FIELD))return 0;
    Stream tail={n-4,n,1},s={0,n-4,1};
    if(take(&tail,4)!=checksum(n-4)||take(&s,4)!=0x35444e4c||take(&s,1)!=kind)return 0;
    unsigned seq=(unsigned)take(&s,4);
    unsigned cash=(unsigned)take(&s,4);
    if(!seq||cash>200000)return 0;
    Portfolio next={.cash=(int)cash};
    Basis axes[HOMES];
    for(int id=1;id<(int)MODEL_SLOTS;id++)candidate[id]=(Bounds){{0}};
    BeginLayout();
    unsigned worth=cash;
    for(int h=0;h<HOMES;h++){
        unsigned state=(unsigned)take(&s,1);
        Point p;Basis b;
        p.x=take_num(&s);p.y=take_num(&s);p.z=take_num(&s);
        b.fx=take_num(&s);b.fy=take_num(&s);
        double norm=b.fx*b.fx+b.fy*b.fy;
        if(!s.ok||state>2)goto fail;
        if(state){
            if(!sample_ok(p)||!(norm>0.99999&&norm<1.00001)||place(&next,h,p)!=OK)goto fail;
            if(state==2){next.lots[h].owned=1;worth+=price[h];}
        }else if(p.x!=0||p.y!=0||p.z!=0||b.fx!=0||b.fy!=0)goto fail;
        axes[h]=b;
        unsigned count=(unsigned)take(&s,1);
        if(count>LIMIT)goto fail;
        for(unsigned j=0;j<count;j++){
            int i=(int)take(&s,1);
            int model=FindModel(take(&s,8));
            int x=(int)take(&s,2);
            int y=(int)take(&s,2);
            int z=(int)take(&s,2)-200;
            int yaw=(int)take(&s,2);
            int known=(int)take(&s,1);
            if(!s.ok||known>1||!StageItem(h,i,model,x,y,z,yaw))goto fail;
            if(known){
                Bounds b;
                for(int k=0;k<6;k++)b.v[k]=(int)take(&s,2)-2000;
                if(!s.ok||!sane(b))goto fail;
                if(sane(candidate[model]))for(int k=0;k<6;k++)
                    if(candidate[model].v[k]!=b.v[k])goto fail;
                candidate[model]=b;
            }
        }
    }
    if(!s.ok||s.i!=s.end||worth>200000)goto fail;
    if(mode==VALIDATE){EndLayout(0);return seq;}
    if(!EndLayout(1))return 0;
    for(int id=1;id<(int)MODEL_SLOTS;id++)measured[id]=candidate[id];
    if(mode==APPLY_ALL){
        book=next;
        for(int h=0;h<HOMES;h++)direction[h]=axes[h];
        owner=who;
    }
    CancelVisit();return seq;
fail:
    EndLayout(0);return 0;
}
/* Web UI: external game snapshots can only supply furniture, never real
 * coordinates, actor identity or an external wallet to the simulation. */
API unsigned LoadDemo(unsigned n){
    unsigned seq=decode(n,BROWSER,APPLY_ALL,(Person){1,0});
    if(seq)return BROWSER;
    return decode(n,FIELD,PLAN_ONLY,(Person){0,0})?FIELD:0;
}
