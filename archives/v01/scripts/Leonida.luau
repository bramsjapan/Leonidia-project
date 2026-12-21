-- Leonida 0.1 | VISE Luau | story mode
local lots = {{"Studio",45000},{"Maison",125000},{"Villa",185000}}
local key = "portfolio"
local function point(p)
    local function valid(n) return type(n)=="number" and math.abs(n)<100000 end
    return type(p)=="table" and valid(p.x) and valid(p.y) and valid(p.z)
end
local function distance(a,b)
    return math.sqrt((a.x-b.x)^2+(a.y-b.y)^2+(a.z-b.z)^2)
end
local function valid(s)
    if type(s)~="table" or s.version~=1 or type(s.cash)~="number" or
       not (s.cash>=0 and s.cash<=200000 and s.cash%1==0) then return false end
    local assets=s.cash
    for i,lot in ipairs(lots) do
        local p=s["p"..i]
        if p~=nil then
            if not point(p) or type(p.owned)~="boolean" then return false end
            if p.owned then assets=assets+lot[2] end
        end
    end
    return assets<=200000
end
local ok,state=pcall(vise.storage.get,key)
if ok and state==nil then state={version=1,cash=200000} end
if not ok or not valid(state) then
    vise.log("Leonida: sauvegarde illisible, arret sans ecriture")
    return
end
local visible,index,pending,pos=false,1,nil,nil
local note="Choisissez un bien puis placez-vous devant sa porte."
local fmt=string.format
local function report(msg)
    note=msg
    vise.log("Leonida: "..msg)
end
local function locate()
    if not vise.native.available() then return nil end
    local ped=vise.native.call("PLAYER::PLAYER_PED_ID","->h")
    if not vise.native.handle_valid(ped) then return nil end
    local x,y,z=vise.native.call("ENTITY::GET_ENTITY_COORDS","h,b->v3",ped,true)
    local p={x=x,y=y,z=z}
    if point(p) then return p end
end
local function commit(p,delta,msg)
    local nextState={version=1,cash=state.cash+delta}
    for i=1,#lots do nextState["p"..i]=state["p"..i] end
    nextState["p"..index]=p
    if not valid(nextState) then report("Operation refusee") return end
    local success,result=pcall(vise.storage.set,key,nextState)
    if not success or result==false then report("Echec de sauvegarde") return end
    state=nextState
    report(msg)
end
local function act(action)
    local previous=pending
    pending=nil
    if not pos then report("Position indisponible") return end
    local p=state["p"..index]
    local price=lots[index][2]
    local label,target
    if action=="mark" then
        if p and p.owned then report("Revendez avant de deplacer le bien") return end
        for i=1,#lots do
            local other=state["p"..i]
            if i~=index and other and distance(other,pos)<8 then
                report("Autre entree a moins de 8 m") return
            end
        end
        label,target="Fixer cette entree",pos
    else
        if not p or distance(p,pos)>3 then report("Approchez a 3 m de la porte") return end
        if not p.owned and state.cash<price then report("Budget insuffisant") return end
        label=p.owned and "Revendre pour $"..price*0.8 or "Acheter pour $"..price
        target=p
    end
    if not previous or previous.action~=action or distance(previous.target,pos)>3 then
        pending={action=action,target=target,ttl=300}
        report(label.." ? Repetez la touche.")
        return
    end
    if action=="mark" then
        commit({x=pos.x,y=pos.y,z=pos.z,owned=false},0,"Entree enregistree")
    else
        commit({x=p.x,y=p.y,z=p.z,owned=not p.owned},p.owned and price*0.8 or -price,
            p.owned and "Bien revendu" or "Achat enregistre")
    end
end
local tick=0
vise.on_tick(function()
    local press=vise.input.just_pressed
    if press("F9") then
        visible=not visible
        pending=nil
        note="Numpad 4/6 pour changer de bien"
        tick=0
    end
    if not visible then return end
    local mark,trade=press("NUMPAD7"),press("NUMPAD5")
    if tick%12==0 or mark or trade then
        local success,p=pcall(locate)
        pos=success and p or nil
        if not pos then pending=nil note="Position indisponible" end
    end
    tick=tick+1
    if pending then
        pending.ttl=pending.ttl-1
        if pending.ttl<=0 then pending=nil note="Confirmation expiree" end
    end
    local left,right=press("NUMPAD4"),press("NUMPAD6")
    if left or right then
        index=(index-1+(left and -1 or 1))%#lots+1
        pending=nil
        note="Bien selectionne"
    elseif mark then act("mark")
    elseif trade then act("trade") end
end)
vise.ui.on_hud(function()
    if not visible then return end
    local ui=vise.ui
    local lot,p=lots[index],state["p"..index]
    local owned=p and p.owned
    ui.draw_rect(34,90,480,246,.035,.065,.095,.96,10)
    ui.draw_rect(34,90,5,246,.32,.88,.72,1,2)
    local function line(y,s,accent)
        ui.draw_text(54,y,s,accent and .38 or .95,.94,accent and .75 or .98,1)
    end
    line(106,"LEONIDA    /    IMMOBILIER                         F9   fermer",true)
    line(138,fmt("%02d / 03    %s    -    %s",index,lot[1],owned and "Proprietaire" or "A vendre"))
    line(162,fmt("Budget test  $%d     |     %s  $%d",state.cash,owned and "Revente" or "Prix",owned and lot[2]*.8 or lot[2]))
    local info="Entree a definir"
    if p then
        info=fmt("XYZ %.1f  %.1f  %.1f",p.x,p.y,p.z)
        if pos then info=info..fmt("    |    %.1f m",distance(pos,p)) end
    end
    line(191,info)
    line(226,"Pave num.   4 / 6  Parcourir      7  Placer la porte")
    line(249,owned and "5  Revendre (80 %)" or "5  Acheter")
    line(293,note,true)
end)
vise.log("Leonida 0.1 pret | F9")
