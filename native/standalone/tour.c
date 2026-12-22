enum Choice { PROPERTY, SURVEY, DOOR, DEAL, PLACE_HERE, WORKSHOP, RECORD, RESTORE, CHOICES };
static const wchar_t *tour_text(int r){
    switch(r){
    case PROPERTY:return L"Bien";
    case SURVEY:return L"Relever ma position";
    case DOOR:return L"Définir l’entrée ici";
    case DEAL:return HouseState(menu.lot)==2?L"Revendre":L"Acheter";
    case PLACE_HERE:return L"Placer le repère du plan ici";
    case WORKSHOP:return L"Ouvrir le plan et le catalogue";
    case RECORD:return L"Enregistrer les biens et plans";
    default:return L"Recharger la sauvegarde";
    }
}
static const wchar_t *visit_error(int status){
    switch(status){
    case ACTOR_CHANGED:return L"Personnage changé. Recharge la sauvegarde.";
    case OWNED:return L"Entrée fixe tant que ce bien est acquis";
    case OVERLAP:return L"Autre entrée à moins de 8 m";
    case UNPLACED:return L"Définis d’abord une entrée";
    case FAR_AWAY:return L"Reviens à 3 m ou moins de la porte";
    case FUNDS:return L"Budget local insuffisant";
    case EXPIRED:case NO_OFFER:return L"Offre annulée ou expirée";
    default:return L"Position ou orientation invalide";
    }
}
static void restore_book(int startup){
    int state=disk_action(1,(Person){0});
    if(state>0){
        reset_menu();menu.visible=!startup;
        menu.notice=state==2?L"Copie précédente récupérée":L"Biens et plans restaurés";
    }else if(!startup||state<0){
        menu.notice=state==0?L"Aucune sauvegarde":L"Lecture impossible, session conservée";
    }
}
static void tour_command(int key,int prior,ULONGLONG now){
    int r=menu.choice,h=menu.lot;
    int confirm=prior==r&&now<menu.until;
    if(key!=VK_RETURN||r!=DEAL||!confirm)CancelVisit();
    if(key==VK_UP||key==VK_DOWN){
        menu.choice=(r+CHOICES+(key==VK_UP?-1:1))%CHOICES;return;
    }
    if(r==PROPERTY&&(key==VK_LEFT||key==VK_RIGHT)){
        menu.lot=(h+HOMES+(key==VK_LEFT?-1:1))%HOMES;return;
    }
    if(key!=VK_RETURN||r==PROPERTY)return;
    if(r==WORKSHOP){menu.tour=0;return;}
    if((r==DOOR||r==RESTORE||r==RECORD)&&!confirm){
        menu.armed=r;menu.until=now+5000;
        menu.notice=L"Confirme avec Entrée sous 5 s";return;
    }
    if(r==RESTORE){restore_book(0);return;}
    if(r==RECORD){
        if(disk_action(0,owner)>0){menu.dirty=0;menu.notice=L"Partie locale enregistrée";}
        else menu.notice=L"Échec de sauvegarde";
        return;
    }
    refresh_player(now);
    if(signal_state!=TRACKING){CancelVisit();menu.notice=signal_label();return;}
    Observation a=observed;
    Portfolio before=book;
    int op=r==DOOR?MARK:r==DEAL?(confirm?CONFIRM:OFFER):CHECK_POSITION;
    int result=Visit(h,op,a.actor.lo,a.actor.hi,(unsigned)now,
                     a.p.x,a.p.y,a.p.z,a.forward.fx,a.forward.fy);
    if(result==OFFER_READY){
        owner=a.actor;menu.armed=DEAL;menu.until=now+12000;
        menu.notice=L"Entrée pour confirmer et tout enregistrer (12 s)";return;
    }
    if(result!=OK){menu.notice=visit_error(result);return;}
    if(r==DEAL){
        /* Commit the local trade and the current plans together. */
        if(disk_action(0,owner)<=0){
            book=before;menu.notice=L"Écriture impossible, transaction annulée";return;
        }
        menu.dirty=0;
        menu.notice=HouseState(h)==2?L"Achat enregistré · budget local":L"Revente enregistrée · budget local";
    }else if(r==DOOR){
        menu.dirty=1;menu.notice=L"Entrée définie · achat possible à 3 m";
    }else if(r==PLACE_HERE){
        if(HouseState(h)!=2)menu.notice=L"Achète ce bien avant le placement";
        else if(MoveHere(h,selected()))changed();
        else menu.notice=L"Plan vide, hors limites ou point occupé";
    }else menu.notice=L"Relevé effectué · suivi actif";
}
