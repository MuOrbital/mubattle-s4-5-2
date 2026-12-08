--[[ Sistema CharFull ]]--

CharFull = {}

function CharFull.Command(aIndex, Arguments)
	if CHARFULL_COMMAND_SWITCH == 0
	then
		return
	end
	
	local player = User.new(aIndex)
	
	if DataBase.GetValue(CHARFULL_TABLE, CHARFULL_COLUMN, CHARFULL_WHERE, player:getAccountID()) >= CHARFULL_MAX_USE 
	then
		SendMessage(string.format("[系统] 你已达到此命令的使用上限。"), aIndex, 1)
		return
	end
	
	player:setLevel(400)
	player:setStrength(65000)
	player:setDexterity(65000)
	player:setVitality(65000)
	player:setEnergy(65000)
	
	if player:getClass() == 4 or player:getClass() == 66 then
		player:setLeaderShip(65000)
	end
	
	LevelUpSend(aIndex)
	DataBase.SetAddValue(CHARFULL_TABLE, CHARFULL_COLUMN, 1, CHARFULL_WHERE, player:getAccountID())
	SendMessage(string.format("[系统] 已成功领取满级角色。"), aIndex, 1)
	
	CloseChar(aIndex, 1)
	SendMessage(string.format("正在断开角色连接"), aIndex, 1)
	return

end
Commands.Register(CHARFULL_COMMAND, CharFull.Command)

return CharFull