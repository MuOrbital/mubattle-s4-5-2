"""Exercise local Lua render callbacks using LuaJIT from Lupa, with read-only host substitutes."""
import importlib.util
from pathlib import Path

from lupa.luajit21 import LuaRuntime

spec = importlib.util.spec_from_file_location('increment', Path(__file__).with_name('verify-increment.py'))
audit = importlib.util.module_from_spec(spec)
spec.loader.exec_module(audit)
resource = Path('Cliente/Data/Lua/Manager')
timer = LuaRuntime(encoding=None)
timer.execute(b"""
Keys={H=72}
InterfaceController=setmetatable({}, {__index=function() return function() end end})
function GetLanguage() return 'Eng' end
function GetWordPacket() return 13 end
function GetDwordPacket() return 3661 end
function UserGetName() return 'Fixture' end
function ClearPacket() end
function SetFontType() end
function SetTextBg() end
function SetTextColor() end
names={}
function RenderText3(x,y,s,w,align) if x==40 then table.insert(names,s) end end
""")
timer.execute(audit.decode_script((resource / 'Interfaces/TimerEvents.lua').read_bytes()))
timer.execute(b"""
TimerEvents.Protocol(5,'TIMER_EVENTS_PACKET_OPEN_Fixture')
TimerEvents.RenderText(0,0)
TimerEvents.ProcessNextPage(1)
TimerEvents.RenderText(0,0)
""")
fields = audit.records('dynamic-fields.csv')
expected = [r[6] for r in fields if 'TimerEvents.lua' in r[0] and r[2].isdigit()]
assert len(expected) == 13
for i, name in enumerate(expected, 1):
    assert timer.globals().names[i].decode() == name
print('TimerEvents.Protocol / RenderText, 13 labels, slots 1-4:', ', '.join(expected[:4]))

wheel = LuaRuntime(encoding=None)
wheel.execute(b"""
function GET_ITEM(g,n) return g*512+n end
function noop() end
InterfaceController=setmetatable({}, {__index=function() return noop end})
function GetWideX() return 0 end
function MousePosX() return -100 end
function MousePosY() return -100 end
SetBlend=noop
SetFontType=noop
SetTextBg=noop
SetTextColor=noop
glColor4f=noop
DrawBar=noop
CreateItem=noop
DisableAlphaBlend=noop
function RenderText(x,y,s,w,align) if w==220 then selectedLabel=s end end
""")
for relative in ('Configs/LuckyWheel_Config.lua', 'Interface/LuckyWheel.lua'):
    wheel.execute(audit.decode_script((resource / 'LuckyWheel' / relative).read_bytes()))
wheel.execute(b'LuckyWheel.Open(); LuckyWheel_ActiveWheelCount=12; LuckyWheel_Target=1')
count = 0
for row in fields:
    if 'MAIN_INFO' not in row[0] or 'LuckyWheel_Config.lua' not in row[0] or not row[2].isdigit() or row[-1] != '是':
        continue
    group, slot = map(int, row[2:4])
    wheel.globals().LuckyWheel_ActiveWheel = group
    wheel.globals().LuckyWheel_Selected = slot
    wheel.globals().selectedLabel = None
    wheel.execute(b'LuckyWheel.Draw()')
    assert wheel.globals().selectedLabel.decode() == row[6], (group, slot)
    if (group,slot) in ((1,1), (7,8), (8,1), (12,1)):
        print(f'LuckyWheel.Draw {group}/{slot}', row[6])
    count += 1
assert count == 144
print('LuckyWheel.Draw, 144 visible slots, selected label verified')

