--[[
声明全局变量
--]]

command = Command.new()

--[[
初始化系统
]]--
OpenFolder('LuaSystem')
OpenFolder('Utils')
--配置
OpenFolder('Configs\\Configs')
OpenFolder('Configs\\Systems')
OpenFolder('Configs')
--活动
OpenFolder('Events\\Configs')
OpenFolder('Events\\Systems')
OpenFolder('Events')
--命令
OpenFolder('Commands\\Configs')
OpenFolder('Commands\\Systems')
OpenFolder('Commands')

function GameServer()	
	DataBase.Connect(3, "MuOnline", "sa", "SENHA")
end