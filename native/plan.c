/* Transport from the offline editor to the optional SDK config. Never parse
 * arbitrary JSON inside the loader. Input is a bounded ASCII record stream. */
static int number(const char **p,int *out,char end){
    int sign=1,n=0,digits=0;
    if(**p=='-'){sign=-1;(*p)++;}
    while(**p>='0' && **p<='9'){
        if(++digits>4)return 0;
        n=n*10+(**p-'0'); (*p)++;
    }
    if(!digits||**p!=end)return 0;
    (*p)++; *out=sign*n; return 1;
}
static int record(const char **p){
    int h,s,x,y,z,yaw;
    Model hash=0;
    if(!number(p,&h,',')||!number(p,&s,','))return 0;
    for(int i=0;i<16;i++){
        char c=**p;
        if(c>='0' && c<='9') hash=(hash<<4)+(c-'0');
        else if(c>='A' && c<='F') hash=(hash<<4)+(c-'A'+10);
        else return 0;
        (*p)++;
    }
    if(**p!=',')return 0;
    (*p)++;
    if(!number(p,&x,',')||!number(p,&y,',')||!number(p,&z,',')||!number(p,&yaw,';'))return 0;
    return StageItem(h,s,FindModel(hash),x,y,z,yaw);
}
static int parse_plan(const char *p){
    if(!p||p[0]!='L'||p[1]!='1'||p[2]!=';')return 0;
    p+=3;
    int count=0;
    BeginLayout();
    while(*p)if(++count>HOMES*LIMIT||!record(&p))return EndLayout(0);
    return EndLayout(1);
}
#define PLAN_BYTES 12288
static char transfer[PLAN_BYTES];
API char *PlanBuffer(void){return transfer;}
API int AcceptPlan(unsigned bytes){
    if(bytes>=PLAN_BYTES)return 0;
    for(unsigned i=0;i<bytes;i++)if(!transfer[i])return 0;
    transfer[bytes]=0;
    return parse_plan(transfer);
}
