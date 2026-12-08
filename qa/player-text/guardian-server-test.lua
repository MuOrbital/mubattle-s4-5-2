-- Run with Lua 5.3 or LuaJIT 2.1 at the repository root. All state is local to this fixture.
local prefix="MuServer/Data/Scripts/Configs/"
local function noop() end
function GET_ITEM(group,id) return group*512+id end
GameServerFunctions={NpcTalk=noop,GameServerProtocol=noop,MonsterReload=noop}
Timer={TimeOut=noop}
dofile(prefix.."Configs/Guardiao de Brindes.lua")
dofile(prefix.."Systems/Guardiao de Brindes.lua")
local player={getName=function() return "QA" end,getAccountID=function() return "QA" end,
    getIndex=function() return 1 end,getLanguage=function() return "Eng" end,setInterfaceUse=noop,getClass=function() return 255 end}
User={new=function() return player end}
local code="QA00000000000001"
local pending,rows,hasCode,space,inventory={}, {}, true, true, 0
local prize={ListID=42, Nome="波刃剑",Section=0,Id=0,Level=0,Durabilidade=30,Skill=0,Luck=0,Opt=0,Excelente=0,Dias=0}
local frame, result, incoming
local function put(_,v) table.insert(frame,v) end
function CreatePacket(name,head) assert(head==0x34) frame={name} end
SetBytePacket,SetWordPacket,SetDwordPacket,SetCharPacketLength=put,put,put,put
function SendPacket(_,idx) assert(idx==1) result=frame end
function ClearPacket() end
local function take() return table.remove(incoming,1) end
GetBytePacket,GetDwordPacket,GetCharPacketLength=take,take,take
function InventoryCheckSpaceByItem() return space and 1 or 0 end
function ItemSerialCreateComplete() inventory=inventory+1 end
local cursor,current
db={
    exec=function(_,sql)
        rows={};cursor=0
        if sql:find("^SELECT Codigo") and hasCode then
            rows={{Codigo=code,NomePremio="测试礼包",DataFim=1796803200,Validade=1}}
        elseif sql:find("^SELECT") and sql:find("FROM NPCPremio WHERE",1,true) then
            if not sql:find("AND ListID",1,true) or sql:match("ListID = (%d+)")=="42" then
                for _,row in ipairs(pending) do table.insert(rows,row) end
            end
        elseif sql:find("^DELETE FROM NPCPremio_Codigos") then hasCode=false
        elseif sql:find("^DELETE FROM NPCPremio WHERE") then pending={} end
        return 1
    end,
    fetch=function() cursor=cursor+1 current=rows[cursor] return current and 0 or 100 end,
    getStr=function(_,k) return assert(current[k]) end,
    getInt=function(_,k) return assert(current[k]) end,
    clear=function() rows={} end
}
local function request(op, args, reply, kind)
    incoming=args
    assert(GuardiaoBrindes.Protocol(1,0x34,op.."-QA-1"))
    assert(#incoming==0 and result[1]==reply.."-QA-1")
    if kind then assert(result[#result]==kind) end
    print(op,reply,kind or "-",inventory)
end
GuardiaoBrindes.Npc={255}
assert(GuardiaoBrindes.NpcTalk(255,1)==1 and result[1]=="1-QA-1")
request(3,{},4)
assert(result[6]=="测试礼包")
pending={prize}
request(5,{#code,code},6,0)
assert(result[2]==1 and result[5]=="波刃剑")
space=false
request(7,{#code,code,42},10)
assert(#pending==1 and inventory==0)
space=true
request(7,{#code,code,43},6,2)
assert(#pending==1 and inventory==0)
request(7,{#code,code,42},6,1)
assert(result[2]==0 and #pending==0 and inventory==1)
request(7,{#code,code,42},6,2)
assert(result[2]==0 and inventory==1)
request(5,{#code,code},8)
request(3,{},9)
incoming={}
assert(GuardiaoBrindes.Protocol(1,0x34,"2-QA-1"))
print("NPC open, account and item lists, validation, last claim, repeated claim and close passed")

