/* Integer centimetres. A model's origin is not necessarily at its centre.
 * The horizontal test is a separating-axis test of two oriented boxes.
 * Only measured data is used; missing sizes are not assumed to be zero. */
typedef struct {int v[6];} Bounds;
enum {MODEL_SLOTS=sizeof(models)/sizeof(*models)+1};
static Bounds measured[MODEL_SLOTS],candidate[MODEL_SLOTS];
static int sane(Bounds b){
    for(int i=0;i<3;i++)
        if(b.v[i]<-2000||b.v[i+3]>2000||b.v[i]>=b.v[i+3])return 0;
    return 1;
}
API int Measure(int id,int k){
    if(!ModelHash(id)||k<0||k>=6||!sane(measured[id]))return -9999;
    return measured[id].v[k];
}
typedef struct {Basis centre,axis[2];double half[2];int bottom,top;} Box;
static double positive(double x){return x<0?-x:x;}
static double dot2(Basis u,Basis v){return u.fx*v.fx+u.fy*v.fy;}
static int box(Item a,Box *b){
    if(!ModelHash(a.model))return 0;
    Bounds d=measured[a.model];if(!sane(d))return 0;
    Basis f=turn((Basis){0,1},a.yaw);
    b->axis[0]=(Basis){f.fy,-f.fx};b->axis[1]=f;
    b->centre=(Basis){a.x,800-a.y};
    for(int i=0;i<2;i++){
        double offset=(d.v[i+3]+d.v[i])*0.5;
        b->centre.fx+=b->axis[i].fx*offset;
        b->centre.fy+=b->axis[i].fy*offset;
        b->half[i]=(d.v[i+3]-d.v[i])*0.5;
    }
    b->bottom=a.z+d.v[2];b->top=a.z+d.v[5];return 1;
}
static double radius_on(const Box *b,Basis axis){
    return b->half[0]*positive(dot2(b->axis[0],axis))+b->half[1]*positive(dot2(b->axis[1],axis));
}
static int intersects(const Box *a,const Box *b){
    if(a->top<=b->bottom||b->top<=a->bottom)return 0;
    Basis gap={a->centre.fx-b->centre.fx,a->centre.fy-b->centre.fy};
    for(int i=0;i<4;i++){
        Basis axis=i<2?a->axis[i]:b->axis[i-2];
        if(positive(dot2(gap,axis))+0.001>=radius_on(a,axis)+radius_on(b,axis))return 0;
    }
    return 1;
}
API int Clearance(int h,int s){
    Box a,b;
    if(!address(h,s)||!box(rooms[h].slots[s],&a))return -4;
    double w=radius_on(&a,(Basis){1,0}),d=radius_on(&a,(Basis){0,1});
    if(a.centre.fx-w< -0.001||a.centre.fx+w>1000.001||
       a.centre.fy-d< -0.001||a.centre.fy+d>800.001)return -3;
    int incomplete=0;
    for(int i=0;i<LIMIT;i++)if(i!=s&&rooms[h].slots[i].model){
        if(!box(rooms[h].slots[i],&b))incomplete=1;
        else if(intersects(&a,&b))return i+1;
    }
    return incomplete?-2:0;
}
