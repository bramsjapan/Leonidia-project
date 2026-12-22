/* Fixtures for session rotation and the public Mod SDK world adapter. */
static char files[2][PLAN_BYTES];
static int sizes[2],no_space;
static int read_slot(int slot){
    assert(slot>=0&&slot<2);
    if(sizes[slot]>0)memcpy(transfer,files[slot],(unsigned)sizes[slot]);
    return sizes[slot];
}
static int write_slot(int slot,unsigned n){
    assert(slot>=0&&slot<2&&n<=PLAN_BYTES);
    if(no_space)return 0;
    memcpy(files[slot],transfer,n);sizes[slot]=(int)n;return 1;
}
static void test_furnishing(void){
    int total=0;
    for(unsigned i=0;i<COUNT(shelves);i++)total+=shelves[i].count;
    assert(total==ModelCount());
    group=4;row=100;run("add");assert(!ReadItem(0,4,0));
    int id=FindModel(sofa);
    for(unsigned i=0;i<COUNT(shelves);i++){
        int offset=id-shelves[i].first;
        if(offset>=0&&offset<shelves[i].count){group=i;row=offset+1;break;}
    }
    run("add");assert(ReadItem(0,4,0)==id);
    run("up");assert(ReadItem(0,4,3)==5);run("down");assert(ReadItem(0,4,3)==0);
    run("duplicate");assert(ReadItem(0,5,0)==id);run("remove");assert(!ReadItem(0,5,0));
    run("undo");assert(ReadItem(0,5,0)==id);run("redo");assert(!ReadItem(0,5,0));
    bad_count=1;run("scan");bad_count=0;assert(!previous.valid);
    is_mission=1;run("scan");is_mission=0;assert(!previous.valid);
    is_attached=1;run("scan");is_attached=0;assert(!previous.valid);
    run("scan");object_x+=0.5f;run("capture");assert(!ReadItem(0,5,0));
    run("scan");run("capture");assert(ReadItem(0,5,0)==id);
    assert(ReadItem(0,5,1)==620&&ReadItem(0,5,2)==675&&ReadItem(0,5,4)==90);
    run("scan");run("capture");assert(!ReadItem(0,6,0));
    run("counter");assert(ReadItem(0,5,4)==75);
    puts("PASS catalog, height, copy, delete, undo/redo, guarded nearby survey and recapture");
}
static void test_storage(void){
    assert(strcmp(slot_name(0),slot_name(1))&&strcmp(slot_name(2),slot_name(1)));
    run("store");assert(sizes[0]>0 && sizes[1]==0);
    run("rotate");run("store");assert(sizes[1]>0);
    run("remove");run("restore");assert(!ReadItem(0,5,0));
    run("recall");time_ms+=12001;run("restore");assert(!ReadItem(0,5,0));
    run("recall");run("restore");assert(ReadItem(0,5,4)==90);
    files[1][10]^=1;run("recall");run("restore");assert(ReadItem(0,5,4)==75&&Balance()==155000);
    no_space=1;run("store");assert(strstr(message,"Echec"));no_space=0;
    run("recall");run("restore");assert(ReadItem(0,5,4)==75);
    files[0][9]^=1;run("store");assert(strstr(message,"invalides"));
    run("recall");run("restore");assert(strstr(message,"invalide")&&ReadItem(0,5,4)==75);
    assert(LoadDemo(PLAN_BYTES+1)==0);
    unsigned n=SaveSnapshot(FIELD,7);
    FILE *fixture=fopen("out/test-field.lnd","wb");
    assert(fixture && fwrite(transfer,1,n,fixture)==n && !fclose(fixture));
    for(unsigned len=0;len<n;len++)assert(!decode(len,FIELD,VALIDATE,(Person){0,0}));
    assert(decode(n,FIELD,VALIDATE,(Person){0,0})==7);
    assert(!decode(n,BROWSER,VALIDATE,(Person){0,0}));
    for(unsigned i=0;i<n;i++){
        transfer[i]^=1;assert(!decode(n,FIELD,VALIDATE,(Person){0,0}));transfer[i]^=1;
    }
    assert(ReadItem(0,5,4)==75);
    puts("PASS backup recovery, corruption, short files, expiry, full disk, context isolation");
}
static void test_geometry(void){
    BeginLayout();assert(EndLayout(1));
    int m=FindModel(sofa);
    measured[m]=(Bounds){{-100,-45,0,100,45,70}};
    assert(SetItem(0,0,m,400,400,0,0));
    assert(SetItem(0,1,m,600,400,0,0)&&Clearance(0,0)==0);
    assert(SetItem(0,1,m,599,400,0,0)&&Clearance(0,0)==2);
    assert(SetItem(0,1,m,599,400,0,90)&&Clearance(0,0)==0);
    assert(SetItem(0,1,m,540,400,0,90)&&Clearance(0,0)==2);
    assert(SetItem(0,1,m,400,400,70,0)&&Clearance(0,0)==0);
    assert(SetItem(0,1,m,400,400,69,0)&&Clearance(0,1)==1);
    assert(SetItem(0,1,m,45,400,0,90)&&Clearance(0,1)==0);
    assert(SetItem(0,1,m,44,400,0,90)&&Clearance(0,1)==-3);
    measured[m]=(Bounds){{0,0,0,200,90,70}};
    assert(SetItem(0,1,m,0,400,0,0)&&Clearance(0,1)==0);
    assert(SetItem(0,1,m,0,400,0,180)&&Clearance(0,1)==-3);
    assert(SetItem(0,1,m,801,400,0,0)&&Clearance(0,1)==-3);
    measured[m]=(Bounds){{0}};
    assert(Clearance(0,1)==-4);
    measured[m]=(Bounds){{-100,-45,0,100,45,70}};
    BeginLayout();
    for(int h=0;h<HOMES;h++)for(int s=0;s<LIMIT;s++)
        assert(StageItem(h,s,m,100+100*(s%8),100+80*(s/8),h,s));
    assert(EndLayout(1));
    unsigned len=SaveSnapshot(BROWSER,1);
    assert(len==143+30*HOMES*LIMIT&&len<PLAN_BYTES);
    BeginLayout();assert(EndLayout(1));
    assert(LoadDemo(len)==BROWSER&&Measure(m,3)==100);
    for(int h=0;h<HOMES;h++)for(int s=0;s<LIMIT;s++)
        assert(ReadItem(h,s,0)==m&&ReadItem(h,s,3)==h&&ReadItem(h,s,4)==s);
    puts("PASS measured footprints, stack, contact, pivot, rotation, plan edges and 192-slot round trip");
}
static void test_exchange(void){
    int id=FindModel(sofa);
    int prior=ReadItem(0,5,0);
    for(int i=0;i<5;i++)run("next");
    assert(selected[0]==5);
    run("left");assert(ReadItem(0,5,1)==615);
    run("in");assert(ReadItem(0,5,2)==670);
    run("right");run("out");
    assert(ReadItem(0,5,1)==620&&ReadItem(0,5,2)==675);
    run("next");run("next");assert(selected[0]==1);
    Item a=rooms[0].slots[1];assert(a.model&&a.model!=id);
    run("replace");assert(ReadItem(0,1,0)==id&&ReadItem(0,1,1)==a.x&&ReadItem(0,1,2)==a.y);
    assert(ReadItem(0,1,3)==a.z&&ReadItem(0,1,4)==a.yaw);
    run("undo");assert(ReadItem(0,1,0)==a.model);
    assert(SetItem(1,1,id,354,224,31,9));
    run("import");time_ms+=12001;run("apply");assert(ReadItem(0,5,0)==prior);
    run("import");run("home");run("home");run("home");run("apply");assert(ReadItem(0,5,0)==prior);
    run("import");run("restore");run("apply");assert(ReadItem(0,5,0)==prior);
    run("import");run("apply");assert(!ReadItem(0,5,0)&&ReadItem(0,0,4)==0);
    assert(ReadItem(1,1,4)==9&&Balance()==155000&&HouseState(0)==2&&DistanceCm(0)==0);
    run("undo");assert(!ReadItem(0,5,0));
    run("revert");run("apply");assert(ReadItem(0,5,0)==prior&&ReadItem(0,0,4)==15);
    assert(!can_revert[0]&&ReadItem(1,1,4)==9&&Measure(id,3)==100);
    from_file=0;run("import");run("apply");assert(ReadItem(0,5,0)==prior);
    puts("PASS room-only import after reload, undo import, typed confirmation, model swap and nudge");
}
