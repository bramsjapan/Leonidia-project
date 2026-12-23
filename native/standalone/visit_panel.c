static void paint_visit(HDC dc,int count){
    int h=menu.lot,state=HouseState(h);
    wchar_t s[128];
    swprintf(s,128,L"Budget local   %d $",Balance());
    label(dc,24,90,265,s,LIGHT,0);
    label(dc,24,120,265,state==2?L"Acquis":state?L"En vente":L"Entrée à définir",GOLD,0);
    label(dc,24,150,265,menu.dirty?L"À enregistrer":L"Autonome   /   A2",MUTED,0);
    floor_plan(dc);
    for(int r=0;r<CHOICES;r++){
        int y=192+36*r,focus=menu.choice==r;
        if(focus)rect(dc,15,y-2,482,32,TEAL);
        label(dc,25,y,335,tour_text(r),focus?INK:LIGHT,0);
        s[0]=0;
        if(r==PROPERTY)swprintf(s,128,L"‹   %d / %d   ›",h+1,HOMES);
        else if(r==DEAL)swprintf(s,128,L"%d $",Quote(h));
        else if(r==WORKSHOP)swprintf(s,128,L"%d / %d",count,LIMIT);
        else if(focus)wcscpy(s,L"Entrée");
        label(dc,360,y,125,s,focus?INK:MUTED,1);
    }
    rect(dc,15,490,482,152,RGB(31,49,61));
    label(dc,26,501,455,signal_label(),signal_state==TRACKING?TEAL:GOLD,0);
    if(signal_state==TRACKING){
        Point p=observed.p;
        swprintf(s,128,L"X %.2f     Y %.2f     Z %.2f",p.x,p.y,p.z);
        label(dc,26,533,455,s,LIGHT,0);
        if(state||!h){
            /* Community landmark, never used for transaction validation. */
            Point door=state?book.lots[h].door:(Point){-466.6,1231.9,3.8};
            double d=meters(p,door);
            swprintf(s,128,L"%ls   %.2f m",state?L"Entrée":L"Bayside · indicatif",d);
            label(dc,26,565,455,s,state&&d<=3?TEAL:LIGHT,0);
            Basis f=observed.forward;
            double x=door.x-p.x,y=door.y-p.y;
            swprintf(s,128,L"Avant %+.1f m    Droite %+.1f m    Haut %+.1f m",
                     x*f.fx+y*f.fy,x*f.fy-y*f.fx,door.z-p.z);
            label(dc,26,598,455,s,MUTED,0);
        }else label(dc,26,565,455,L"Au seuil, regarde vers la pièce et définis l’entrée.",LIGHT,0);
    }else{
        label(dc,26,541,455,L"Attends le mode libre en solo, à pied.",LIGHT,0);
        label(dc,26,577,455,L"Le catalogue reste accessible avec Fin.",MUTED,0);
    }
    label(dc,24,658,464,menu.notice?menu.notice:L"↑ ↓   Naviguer      ← →   Choisir      Entrée   Valider",menu.notice?GOLD:LIGHT,0);
    label(dc,24,688,464,L"Accueil   Fermer     ·     Fin   Plan     ·     Solo uniquement",MUTED,0);
}
