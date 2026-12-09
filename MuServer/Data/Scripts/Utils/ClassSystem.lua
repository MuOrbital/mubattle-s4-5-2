--[[
重置对象

请保留此 Lua 文件的配置
--]]

function ResetCollect()
	collectgarbage ()
end

Timer.Interval(15, ResetCollect)