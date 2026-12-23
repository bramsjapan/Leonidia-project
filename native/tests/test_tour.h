/* Synthetic input only. Windows copies from this test process's own arrays. */
static void test_header(void){
    unsigned char buf[4096]={0};
    IMAGE_DOS_HEADER dos={.e_magic=IMAGE_DOS_SIGNATURE,.e_lfanew=128};
    IMAGE_NT_HEADERS64 nt={.Signature=IMAGE_NT_SIGNATURE};
    nt.FileHeader.Machine=IMAGE_FILE_MACHINE_AMD64;
    nt.FileHeader.TimeDateStamp=1794606036;
    nt.OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR64_MAGIC;
    nt.OptionalHeader.SizeOfImage=184995840;
    memcpy(buf,&dos,sizeof dos);memcpy(buf+128,&nt,sizeof nt);
    assert(supported(buf));
    nt.FileHeader.TimeDateStamp++;
    memcpy(buf+128,&nt,sizeof nt);assert(!supported(buf));
    dos.e_lfanew=4095;memcpy(buf,&dos,sizeof dos);assert(!supported(buf));
}
static void enter_at(int row,ULONGLONG ms){
    menu.choice=row;command(VK_RETURN,ms);
}
static void test_tour(void){
    test_header();
    reset_menu();command(VK_HOME,0);refresh_player(0);
    assert(menu.tour&&signal_state==NO_IMAGE);
    enter_at(DOOR,1);enter_at(DOOR,2);assert(!HouseState(0));
    _Alignas(16) unsigned char ped[128]={0},other[128]={0};
    uintptr_t player=(uintptr_t)ped;
    fixture_slot=(uintptr_t)&player;
    Transform t={.axes={{1,0,0,0},{0,1,0,0},{0,0,1,0}},
                 .x=1.5f,.y=2,.z=4,.sx=-15,.sy=38};
    memcpy(ped+64,&t,64);refresh_player(10);assert(signal_state==UNSTABLE);
    ped[48]=3;
    Transform bad=t;bad.axes[0]=bad.axes[1];
    memcpy(ped+64,&bad,64);refresh_player(11);assert(signal_state==UNSTABLE);
    memcpy(ped+64,&t,64);refresh_player(12);
    assert(signal_state==TRACKING&&observed.p.x==-478.5&&observed.p.y==1218&&observed.p.z==4);
    enter_at(DOOR,20);assert(!HouseState(0));enter_at(DOOR,25);
    assert(HouseState(0)==1&&DistanceCm(0)==0);
    enter_at(DEAL,30);assert(offer.active);
    t.x=4.51f;memcpy(ped+64,&t,64);enter_at(DEAL,40);
    assert(!offer.active&&Balance()==200000);
    t.x=4.5f;memcpy(ped+64,&t,64);
    enter_at(DEAL,50);assert(offer.active);
    memcpy(other,ped,128);player=(uintptr_t)other;enter_at(DEAL,60);
    assert(!offer.active&&Balance()==200000);player=(uintptr_t)ped;
    enter_at(DEAL,70);close_menu();assert(!offer.active);command(VK_HOME,75);
    enter_at(DEAL,80);enter_at(DEAL,12081);assert(Balance()==200000);
    command(VK_DOWN,12082);assert(!offer.active);
    FILE *f=fopen("Leonida-Plan.tmp","wb");assert(f&&!fclose(f));
    enter_at(DEAL,13000);enter_at(DEAL,13050);
    assert(Balance()==200000&&HouseState(0)==1&&!offer.active);
    assert(DeleteFileW(L"Leonida-Plan.tmp"));
    enter_at(DEAL,14000);enter_at(DEAL,14001);
    assert(Balance()==155000&&HouseState(0)==2);
    enter_at(DEAL,14002);assert(Balance()==155000);
    command(VK_DOWN,14003);
    t.x=2;t.y=3;memcpy(ped+64,&t,64);enter_at(PLACE_HERE,14004);
    assert(ReadItem(0,0,1)==520&&ReadItem(0,0,2)==700);
    enter_at(RECORD,14005);enter_at(RECORD,14006);
    assert(!menu.dirty);
    book=(Portfolio){.cash=200000};restore_book(1);
    assert(!menu.visible&&HouseState(0)==2&&Balance()==155000&&ReadItem(0,0,1)==520);
    command(VK_HOME,15000);enter_at(DEAL,15001);enter_at(DEAL,15002);
    assert(Balance()==191000&&HouseState(0)==1);
    player=0;refresh_player(16000);assert(signal_state==NO_PLAYER);
    fixture_slot=0;
    puts("PASS A2 player data, range, character, expiry, rollback, purchase, placement, reload and resale");
}
