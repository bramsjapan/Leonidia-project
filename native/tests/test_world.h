static void test_live(void){
    run("selectLive");assert(live.active);
    run("liveRight");assert(live.waiting&&moved==1);
    on_tick(NULL);assert(!live.waiting&&live.seen.x==-34.25);
    run("liveTurn");on_tick(NULL);assert(!live.waiting&&object_angle>6);
    run("liveReturn");on_tick(NULL);
    assert(!live.active&&object_x==-34.5f&&object_angle==0&&moved==3);
    fixed_prop=1;run("selectLive");assert(!live.active);fixed_prop=0;
    run("selectLive");is_mission=1;run("liveLeft");is_mission=0;
    assert(moved==3);run("liveEnd");
    run("selectLive");time_ms+=60001;run("liveIn");assert(moved==3&&!live.active);
    run("selectLive");ignored=1;run("liveLeft");
    for(int i=0;i<30;i++)on_tick(NULL);
    assert(!live.active&&moved==4);ignored=0;
    run("selectLive");run("liveRight");on_tick(NULL);run("liveKeep");
    assert(!live.active&&ReadItem(0,4,1)==595&&ReadItem(0,4,2)==675);
    run("undo");object_x=-34.5f;
    puts("PASS physical edit mock: move, rotate, restore, static, mission, timeout");
}
