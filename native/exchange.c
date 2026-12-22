/* A configured plan can be reapplied AFTER restoring a local session.
 * The current door, wallet, other rooms and measurements always stay local.
 * No disk write until the player explicitly requests another save. */
static Room configured[HOMES],prior_room[HOMES];
static int from_file,can_revert[HOMES];
static void copy_room(Room *dest,const Room *source){
    for(int s=0;s<LIMIT;s++)dest->slots[s]=source->slots[s];
}
static void remember_plan(int supplied){
    from_file=supplied;
    for(int h=0;h<HOMES;h++){
        can_revert[h]=0;
        copy_room(&configured[h],&rooms[h]);
    }
}
static int pending_op;
static unsigned pending_since;
static Person pending_actor;
static int confirm_session(int op,int prior){
    uint64_t now=0;
    if(!read_game(TIMER,NULL,&now)){status("Minuteur indisponible");return 0;}
    if(op==RECALL || op==IMPORT_ROOM || op==REVERT_ROOM){
        if(op==IMPORT_ROOM&&!from_file){status("Aucun plan dans config.toml");return 0;}
        if(op==REVERT_ROOM&&!can_revert[home]){status("Aucun import a annuler sur ce bien");return 0;}
        pending_op=op;pending_since=(unsigned)now;pending_actor=current_actor;
        if(op==RECALL)status("Remplacer la session ? Confirmer sous 12 s.");
        else{
            const Room *r=op==IMPORT_ROOM?&configured[home]:&prior_room[home];
            int count=0;
            for(int s=0;s<LIMIT;s++)count+=r->slots[s].model!=0;
            Line l={{0},0};append(&l,houses[home]);
            append(&l,op==IMPORT_ROOM?" | Importer ":" | Revenir a ");
            integer(&l,count);append(&l," objet(s) ? Confirmer sous 12 s.");
            status(l.s);
        }
        return 0;
    }
    if(!same(pending_actor,current_actor)||(unsigned)now-pending_since>12000u||
       (op==RECALL_YES?prior!=RECALL:(prior!=IMPORT_ROOM&&prior!=REVERT_ROOM))){
        status("Aucune confirmation valide");return 0;
    }
    return 1;
}
static void exchange_room(int op,int prior){
    if(!confirm_session(op,prior))return;
    if(prior==IMPORT_ROOM){
        copy_room(&prior_room[home],&rooms[home]);
        copy_room(&rooms[home],&configured[home]);can_revert[home]=1;
    }else{
        copy_room(&rooms[home],&prior_room[home]);can_revert[home]=0;
    }
    /* No stale single-item history may cross a whole-room replacement. */
    head=length=cursor=0;selected[home]=0;
    status(prior==IMPORT_ROOM?"Plan importe sur ce bien seul. Enregistrer pour conserver.":"Plan avant import retabli");
}
