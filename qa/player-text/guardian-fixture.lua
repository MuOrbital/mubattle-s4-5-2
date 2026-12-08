-- Run from the isolated client after its UI and Lua controller have loaded.
-- The renderer, fonts, textures, click handlers and packet consumers are the game's own.
local panel, config = GuardiaoBrindes, GuardiaoBrindes_Config
local isChinese = config.Texts.Eng.Confirm ~= nil
local code = "QA00000000000001"
local item = "波刃剑"
local mx, my, inventory, pageFrame = 0, 0, false, -1
local buffer, packets = {}, {}
local trace = assert(io.open("capture/callbacks.tsv","wb"))
local function log(...)
    local values={...}
    for i,v in ipairs(values) do values[i]=tostring(v) end
    trace:write(table.concat(values,"\t"),"\n")
    trace:flush()
end
function MousePosX() return mx end
function MousePosY() return my end
function UserGetName() return "QA" end
function UserGetIndex() return 1 end
function CheckWindowOpen(w) return w==UIInventory and inventory and 1 or 0 end
function OpenWindow(w) if w==UIInventory then inventory=true end end
function CloseWindow(w) if w==UIInventory then inventory=false end end
function CreatePacket(name, head) assert(head==0x34) packets[name]={} end
local function put(name,value) table.insert(packets[name],value) end
SetBytePacket,SetDwordPacket,SetCharPacketLength=put,put,put
local expected={}
function SendPacket(name)
    assert(name==table.remove(expected,1),name)
    log("click",pageFrame,name,unpack(packets[name]))
end
function ClearPacket(name) packets[name]=nil end
local function take() return assert(table.remove(buffer,1)) end
GetBytePacket,GetWordPacket,GetDwordPacket,GetCharPacketLength=take,take,take,take
local function reply(op, data)
    buffer=data or {}
    assert(panel.Protocol(0x34,op.."-QA-1"))
    assert(#buffer==0)
    log("reply",pageFrame,op,config.Page,config.AlertWindow.Type)
end
local function click(x,y,op)
    mx,my=x+2*GetWideX(),y
    if op then expected={op.."-QA-1"} end
    assert(panel.ClickEvent())
    assert(#expected==0)
    mx,my=0,0
end
local render=RenderText3
function RenderText3(x,y,text,width,align)
    if text:find("%S") then log("text",pageFrame,x,y,width,align,text) end
    return render(x,y,text,width,align)
end
local function open()
    panel.Define()
    reply(1)
end
local function items(result,count)
    local data={count}
    if count>0 then
        for _,v in ipairs({42,#item,item,0,0,30,0,0,0,0,330,95,45,55}) do data[#data+1]=v end
    end
    data[#data+1]=result
    reply(6,data)
end
function GiftFixtureFrame(frame)
    pageFrame=frame
    assert(GetLanguage()=="Eng")
    log("frame",frame,GetLanguage(),GetWideX(),GetWindowWidth(),GetWindowHeight())
    if frame==0 then
        -- Initialize the game's 3D-to-2D render state as occurs in a world frame.
        CreateItem(-100,-100,10,10,0,0,0,0,1)
        EndDrawBar()
        open()
    elseif frame==1 then
        click(355,340)
        if isChinese then assert(config.AlertWindow.Show and config.AlertWindow.Type==2) end
    elseif frame==2 then
        if isChinese then click(302,130) end
        click(355,380,3)
        reply(4,{1,16,code,#"测试礼包","测试礼包",1,1796803200})
    elseif frame==3 then
        click(350,215)
        assert(config.ShortListaConfig.Codigo.Selected.Codigo==code)
    elseif frame==4 then
        click(355,153,5)
        items(0,1)
    elseif frame==5 then
        click(350,250)
        assert(config.ShortListaConfig.Item.Selected.ItemID==42)
        click(355,184,7)
        reply(10)
    elseif frame==6 then
        click(302,130)
        items(2,1)
    elseif frame==7 then
        click(302,130)
        items(1,0)
    elseif frame==8 then
        if isChinese then click(302,130) assert(config.Page==0) end
        open()
        panel.Interface()
        click(355,380,3)
        reply(9)
    elseif frame==9 then
        click(302,130)
        click(325,298)
        for i=1,#code do panel.KeyListener(code:byte(i)) end
        assert(config.Codigo==code)
        expected={"5-QA-1"}
        panel.KeyListener(Keys.Return)
        assert(#expected==0)
        reply(8)
    elseif frame==10 then
        open()
        items(0,1)
        reply(8)
    elseif frame==11 then
        open()
        panel.Interface()
        click(325,298)
        panel.KeyListener(Keys.Return)
        if isChinese then assert(config.AlertWindow.Show) end
    end
    panel.Interface()
    panel.AfterInterface()
    if frame==11 and isChinese then
        click(435,14,2)
        assert(not panel.CheckOpen())
    end
end

