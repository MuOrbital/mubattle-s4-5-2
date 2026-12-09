-- 玩家和怪物击杀通报系统
DeathMessage = {}
local NO_DEATH_MESSAGE_MAPS = {}
--在下列地图中关闭击杀消息
-- 其他地图均会显示
-- 玩家 X 击杀玩家 Y 的消息

--赤色要塞地图
NO_DEATH_MESSAGE_MAPS[18] = false
NO_DEATH_MESSAGE_MAPS[19] = false
NO_DEATH_MESSAGE_MAPS[20] = false
NO_DEATH_MESSAGE_MAPS[21] = false
NO_DEATH_MESSAGE_MAPS[22] = false
NO_DEATH_MESSAGE_MAPS[23] = false
NO_DEATH_MESSAGE_MAPS[53] = false

function DeathMessage.OnPlayerDie(aIndex, killerIndex)
    if killerIndex <= 0 then
        return
    end

    local dead = User.new(aIndex)
    local killer = User.new(killerIndex)

    if not dead or not killer then
        return
    end

    local mapNumber = dead:getMapNumber()

    if NO_DEATH_MESSAGE_MAPS[mapNumber] == false then
        return
    end

    SendMessageGlobal(string.format("(%s)把 (%s)杀死了.", killer:getName(), dead:getName()), 4)
end

function DeathMessage.Init()
    GameServerFunctions.PlayerDie(DeathMessage.OnPlayerDie)
end

DeathMessage.Init()
return DeathMessage