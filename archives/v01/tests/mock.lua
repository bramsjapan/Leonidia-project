local saved,tick,hud,key,fail,offline
local x,screen,count=10,"",0
local vise={
 log=function() end,
 storage={get=function() return saved end,set=function(k,s)
    if fail then return false end
    saved=s return true end},
 input={just_pressed=function(k) return key==k end},
 native={available=function() return not offline end,handle_valid=function(p) return p==1 end,
 call=function(n,sig)
    if n=="PLAYER::PLAYER_PED_ID" then return 1 end
    assert(n=="ENTITY::GET_ENTITY_COORDS")
    return x,20,30 end},
 ui={on_hud=function(f) hud=f end,draw_rect=function() end,
 draw_text=function(a,b,s) screen=screen..s end},
 on_tick=function(f) tick=f end
}
local function loadmod()
-- INSERT
end
local function tap(k)
 key=k tick() screen="" hud()
end
local function two(n) tap("NUMPAD"..n) tap("NUMPAD"..n) end
local function check(v,msg)
 assert(v,msg.." "..screen) count=count+1 print("OK",msg)
end
loadmod()
tap("F9")
check(string.find(screen,"200000"),"initial")
two(5) check(not saved,"no door")
tap("NUMPAD7") check(not saved,"confirmation")
tap("NUMPAD7") check(saved.p1.x==10,"capture")
x=14 two(5) check(not saved.p1.owned,"distance")
x=10 tap("NUMPAD5") for i=1,301 do tap(nil) end
tap("NUMPAD5") check(not saved.p1.owned,"expiry")
x=17 tap("NUMPAD5") check(not saved.p1.owned,"walk away")
x=10 fail=true two(5) check(saved.cash==200000 and string.find(screen,"Echec"),"write error")
fail=false two(5) check(saved.cash==155000 and saved.p1.owned,"purchase")
x=80 two(7) check(saved.p1.x==10,"lock owned position")
loadmod() tap("F9") check(string.find(screen,"155000"),"reload")
tap("NUMPAD6") x=11 two(7) check(not saved.p2,"overlap")
x=50 two(7) two(5) check(saved.cash==30000 and saved.p2.owned,"second property")
tap("NUMPAD6") x=90 two(7) two(5) check(not saved.p3.owned,"insufficient funds")
tap("NUMPAD6") x=10 offline=true two(5) check(saved.p1.owned,"offline")
offline=false two(5) check(saved.cash==66000 and not saved.p1.owned,"resale")
tap("F9") two(5) check(saved.cash==66000,"hidden")
saved={version=2} tick=nil loadmod() check(not tick,"unknown schema")
print(count,"passed")
