vkmv = {}

vkmv_COMMAND = "/vkmv" -- /vkmv <type> <name>
vkmv_SWITCH = 0

function vkmv.track(aIndex, targetIndex)
	local target = User.new(targetIndex)
	Teleport(aIndex, target:getMapNumber(), target:getX(), target:getY())
end

function vkmv.trace(aIndex, targetIndex)
	local player = User.new(aIndex)
	Teleport(targetIndex, player:getMapNumber(), player:getX(), player:getY())
end

function vkmv.Command(aIndex, Args)
	local player = User.new(aIndex)

	if vkmv_SWITCH == 0 then
		SendMessage(string.format("[系统] 此命令未开启。"), aIndex, 1)
		return
	end

	if CheckGameMasterLevel(player:getAccountID(), player:getName(), SETSTATS_COMMAND_GAME_MASTER_LEVEL) == 0
	then	
		SendMessage(string.format("你没有权限使用此命令。"), aIndex, 1)
		return
	end

	local type = command:getNumber(Args, 1)
	local player_target = command:getString(Args, 2, 0)

	if type ~= 1 and type ~= 2 then
		SendMessage(string.format("命令无效！/vkmv <类型> <名字>"), aIndex, 1)
		return
	end

	local targetIndex = GetIndex(player_target)

	if targetIndex == -1 then
		SendMessage(string.format("目标无效或不在线"), aIndex, 1)
		return
	end

	if type == 1 then
		vkmv.trace(aIndex, targetIndex)
		SendMessage(string.format("已成功把玩家 %s 拉过来。", player_target), aIndex, 1)
	elseif type == 2 then
		SendMessage(string.format("正在前往玩家 %s 身边。", player_target), aIndex, 1)
		vkmv.track(aIndex, targetIndex)
	end

end

Commands.Register(vkmv_COMMAND, vkmv.Command)

return vkmv
