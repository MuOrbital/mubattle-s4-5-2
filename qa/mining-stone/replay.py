"""Replay the shipped mining Lua callbacks with a deterministic clock and counted drop requests."""
import sys
from pathlib import Path

from lupa.luajit21 import LuaRuntime

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "docs/config-comment-zh"))
from lua_mirrors import ScriptCodec

lua = LuaRuntime(encoding=None)
lua.execute(b"""
now, drops, removed, failed, deny, sequence = 100, 0, 0, false, false, 0
os.time=function() return now end
os.clock=function() return now end
function noop() end
GameServerFunctions=setmetatable({}, {__index=function() return noop end})
InterfaceController=GameServerFunctions
Commands={Register=noop}
Schedule=GameServerFunctions
Timer={TimeOut=function() return 1 end,Cancel=noop,Interval=function(_,callback) checkPositions=callback end}
events, names, online = {}, {}, {}
function AddMonster()
    if deny then return -1 end
    sequence=sequence+1;online[sequence]=true;names[sequence]=""
    return sequence
end
SetPositionMonster=noop
function SetMonster(i,class)
    if not failed then names[i]="ore" end
end
function gObjDel(i) assert(online[i]); online[i]=nil; removed=removed+1 end
User={new=function(i) return {
    getName=function() return names[i] or "Miner" end, getAccountID=function() return "Fixture" end,
    getMapNumber=function() return 0 end, getX=function() return (i==9000 and playerX) or 132 end,
    getY=function() return 125 end, setType=noop, setDir=noop
} end}
function LogAdd(line) table.insert(events,line) end
function SendMessage(s) lastMessage=s end
function CheckGameMasterLevel() return 1 end
SendMessageGlobal=noop
ClearPacket=noop;CreatePacket=noop
function SendPacket(name) table.insert(events,name) end
function GET_ITEM(group,index) return group*512+index end
function ItemSerialCreateComplete() drops=drops+1 end
function UserGetName() return "Miner" end
function UserGetIndex() return 9000 end
function GetWideX() return 0 end
SetBlend=noop;glColor4f=noop;DrawBar=noop;EndDrawBar=noop
SetFontType=noop;SetTextColor=noop;SetTextBg=noop
function RenderText3(x,y,s) caption=s end
""")
server = ROOT / "MuServer/Data/Scripts/Events"
lua.execute((server / "Configs/MiningStone_Config.lua").read_bytes())
lua.execute((server / "Systems/MiningStone.lua").read_bytes())
client = ROOT / "Cliente/Data/Lua/Manager/Interfaces/MiningStone.lua"
lua.execute(ScriptCodec().decode(client.read_bytes()))
lua.execute(b"""
MiningStone_Config.Maps={[0]="Map"}
MiningStone_Config.StonesPerMap=1
deny=true;MiningStone.Command(9000)
assert(sequence==0 and not next(MiningStone.NPC))
deny=false;failed=true;MiningStone.Start()
assert(removed==1 and not next(online) and not next(MiningStone.NPC))
failed=false;MiningStone.Start()
local n=assert(next(MiningStone.NPC))
assert(MiningStone.NpcTalk(n,9000)==1)
assert(MiningClient.Protocol(52,events[#events]))
now=125;MiningClient.Draw()
""")
assert lua.globals().caption.decode() == "正在采矿… 50%"
lua.execute(b"""
MiningStone.OnPlayerMove(9000,0,132,125,132,125)
playerX=136;checkPositions();assert(MiningStone.Player[9000])
playerX=138;checkPositions()
assert(MiningClient.Protocol(52,events[#events]) and not MiningClient.Active)
now=165;assert(not MiningStone.Protocol(9000,52,"MININGFINISH-Miner-9000"))
assert(drops==0 and next(online) and not next(MiningStone.Player))
local n=next(MiningStone.NPC)
playerX=132
assert(MiningStone.NpcTalk(n,9000)==1)
now=215;playerX=138
assert(not MiningStone.Protocol(9000,52,"MININGFINISH-Miner-9000"))
assert(drops==0 and not next(MiningStone.Player))
playerX=132
assert(MiningStone.NpcTalk(n,9000)==1)
assert(MiningClient.Protocol(52,events[#events]))
now=264;assert(not MiningStone.Protocol(9000,52,"MININGFINISH-Miner-9000"))
now=265;MiningClient.Draw()
local finish=events[#events];assert(finish=="MININGFINISH-Miner-9000")
assert(MiningStone.Protocol(9000,52,finish) and drops==5)
assert(not MiningStone.Protocol(9000,52,finish) and drops==5)
assert(not next(online) and not next(MiningStone.Player) and not next(MiningStone.NPC))
""")
print("LuaJIT replay passed: allocation/class failure, restart, 50%, range cancel, 0/5/5 drop requests.")
