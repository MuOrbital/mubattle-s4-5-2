"""Run with Lupa LuaJIT. Calls only registration, display and local test callbacks."""
import importlib.util
import sys
from pathlib import Path
from lupa.luajit21 import LuaRuntime

refs = Path("docs/reference-alignment")
sys.path.insert(0, str(refs.resolve()))
spec = importlib.util.spec_from_file_location("audit", refs / "verify-increment.py")
audit = importlib.util.module_from_spec(spec)
spec.loader.exec_module(audit)
lua = LuaRuntime(encoding=None)
lua.execute(b"""
function noop() end
InterfaceController = setmetatable({}, {__index=function() return noop end})
function GetWideX() return 0 end
SetBlend=noop; glColor4f=noop; DrawBar=noop; EndDrawBar=noop
SetFontType=noop; SetTextColor=noop; SetTextBg=noop
function RenderText3(x,y,s,w,a) caption = s end
os.clock=function() return now end
""")
released = Path("Cliente/Data/Lua/Manager")
for rel in ["Interfaces/MiningStone.lua", "WarTeam/Configs/WarTeamConfig.lua", "WarTeam/Interface/WarTeam.lua"]:
    lua.execute(audit.decode_script((released / rel).read_bytes()))
lua.execute(b"now=0; MiningClient.Protocol(52,'MININGSTART'); now=25; MiningClient.Draw()")
assert lua.globals().caption.decode() == "正在采矿… 50%"
lua.execute(b"MiningClient.Protocol(52,'MININGCANCEL'); WarTeam.Active=true; WarTeam.CapturingBlue=true; WarTeam.CapturingBaseBlue=1; WarTeam.TargetBaseBlue=2; WarTeam.DrawCaptureBar()")
assert lua.globals().caption.decode() == "蓝队正在占领红队据点"
lua.execute(b"WarTeam.TargetBaseBlue=1; WarTeam.DrawCaptureBar()")
assert lua.globals().caption.decode() == "蓝队正在夺回据点"
server = Path("MuServer/Data/Scripts/Events")
for rel in ["Configs/WarTeamConfig.lua", "Systems/WarTeam.lua"]:
    lua.execute((server / rel).read_bytes())
lua.execute(b"""
notices={}
function SendMessageGlobal(s) table.insert(notices,s) end
CreatePacket=noop; SetDwordPacket=noop; ClearPacket=noop
function SetCharPacket(packet,team) winnerSent=team end
WarTeam.ClearDatabase=noop
WarTeam.Active=true; WarTeam.PointsRed=12; WarTeam.EndEvent()
""")
assert lua.globals().winnerSent == b"Red"
assert "红队" in lua.globals().notices[1].decode() and "12" in lua.globals().notices[1].decode()
print("Mining progress, capture, recapture and winner callbacks passed; winner packet preserved.")

