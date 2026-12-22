/* Paint to an offscreen surface. Display and test harness share this code. */
enum { WIDTH=510, HEIGHT=724 };
#define INK RGB(15,24,34)
#define LIGHT RGB(240,245,242)
#define TEAL RGB(111,231,195)
#define MUTED RGB(163,181,194)
#define GOLD RGB(255,201,122)
static void rect(HDC dc,int x,int y,int w,int h,COLORREF c){
    RECT r={x,y,x+w,y+h};
    SetDCBrushColor(dc,c);FillRect(dc,&r,GetStockObject(DC_BRUSH));
}
static void label(HDC dc,int x,int y,int w,const wchar_t *s,COLORREF c,int right){
    RECT area={x,y,x+w,y+26};
    SetTextColor(dc,c);
    DrawTextW(dc,s,-1,&area,DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX|DT_END_ELLIPSIS|(right?DT_RIGHT:0));
}
static void utf(wchar_t *buf,const char *s){
    if(!MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s,-1,buf,96))buf[0]=0;
}
static void floor_plan(HDC dc){
    rect(dc,298,23,190,152,RGB(31,49,61));
    for(int x=1;x<10;x++)rect(dc,298+x*19,23,1,152,RGB(45,64,76));
    for(int y=1;y<8;y++)rect(dc,298,23+y*19,190,1,RGB(45,64,76));
    for(int i=0;i<=LIMIT;i++){
        int slot=i==LIMIT?selected():i;
        Item a=rooms[menu.lot].slots[slot];
        if(!a.model)continue;
        int x=303+a.x*18/100,y=27+a.y*18/100;
        rect(dc,x-3,y-3,7,7,i==LIMIT?GOLD:TEAL);
        if(i==LIMIT){
            Basis b=turn((Basis){0,1},a.yaw);
            for(int j=4;j<=9;j++)rect(dc,x+(int)(b.fx*j),y-(int)(b.fy*j),2,2,GOLD);
        }
    }
}
#include "visit_panel.c"
static void paint(HDC dc,HFONT title,HFONT body){
    wchar_t s[96];
    Item a=active_item();
    int count=0;
    for(int i=0;i<LIMIT;i++)count+=rooms[menu.lot].slots[i].model!=0;
    rect(dc,0,0,WIDTH,HEIGHT,INK);rect(dc,0,0,5,HEIGHT,TEAL);
    SetBkMode(dc,TRANSPARENT);
    HGDIOBJ old=SelectObject(dc,body);
    label(dc,24,16,255,L"LEONIDA   /   IMMOBILIER",TEAL,0);
    SelectObject(dc,title);
    TextOutW(dc,23,47,lots[menu.lot],(int)wcslen(lots[menu.lot]));
    SelectObject(dc,body);
    if(menu.tour){paint_visit(dc,count);SelectObject(dc,old);return;}
    swprintf(s,96,L"%d $   ·   %d / %d objets",Quote(menu.lot),count,LIMIT);
    label(dc,24,92,266,s,LIGHT,0);
    label(dc,24,122,266,L"Plan local   ·   10 × 8 m",MUTED,0);
    label(dc,24,150,266,menu.dirty?L"Modifications à enregistrer":L"Autonome   /   A2",menu.dirty?GOLD:MUTED,0);
    floor_plan(dc);
    for(int i=0;i<ROWS;i++){
        int y=192+29*i+(i>=CATEGORY?9:0)+(i>=UNDO?9:0),focus=menu.row==i;
        if(i==CATEGORY||i==UNDO)rect(dc,24,y-6,462,1,RGB(54,73,86));
        if(focus)rect(dc,15,y-1,482,28,TEAL);
        label(dc,25,y,i<ADD?132:300,titles[i],focus?INK:LIGHT,0);
        s[0]=0;
        if(i==LOT)swprintf(s,96,L"%ls   %d / %d",lots[menu.lot],menu.lot+1,HOMES);
        else if(i==OBJECT&&a.model)utf(s,models_text[a.model-1]);
        else if(i>=OBJECT&&i<=ANGLE&&!a.model)wcscpy(s,L"—");
        else if(i>=XPOS&&i<=ZPOS)swprintf(s,96,L"%d cm",i==XPOS?a.x:i==YPOS?a.y:a.z);
        else if(i==ANGLE)swprintf(s,96,L"%d°",a.yaw);
        else if(i==CATEGORY)utf(s,pages[menu.page].name);
        else if(i==MODEL)utf(s,models_text[reference()-1]);
        else if(i==ADD)swprintf(s,96,L"%d / %d",reference(),ModelCount());
        else if(focus)wcscpy(s,L"Entrée");
        label(dc,160,y,324,s,focus?INK:MUTED,1);
    }
    rect(dc,15,653,482,1,RGB(54,73,86));
    label(dc,24,660,460,menu.notice?menu.notice:L"↑ ↓   Naviguer      ← →   Modifier      Entrée   Valider",menu.notice?GOLD:LIGHT,0);
    label(dc,24,688,460,L"Fin   Biens   ·   Accueil   Fermer   ·   Page ↑ ↓   ±10",MUTED,0);
    SelectObject(dc,old);
}
static HFONT font(int size,int weight){
    return CreateFontW(-size,0,0,0,weight,0,0,0,DEFAULT_CHARSET,0,0,ANTIALIASED_QUALITY,0,L"Segoe UI");
}
