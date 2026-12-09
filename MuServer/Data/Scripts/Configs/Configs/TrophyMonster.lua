--[[
===========================================================================================================
请使用尚未分配给怪物或 NPC 的编号。
	同一怪物或 NPC 编号重复使用两次及以上会导致功能异常。
	可按需添加任意数量的条目，每个条目须使用独立编号。
===========================================================================================================
在客户端添加一个与该怪物外观相同的自定义 NPC。
	自定义怪物须在服务端登记两次，一次作为怪物，另一次作为 NPC。
	原有怪物请在客户端找到其外观 BMD，再用它添加自定义 NPC。
===========================================================================================================
在数据库中执行以下 SQL，创建所需的表及字段。

CREATE TABLE TrophyMonster (Name VARCHAR(50) NOT NULL, MonsterID INT NOT NULL, Time DATETIME NOT NULL)

===========================================================================================================
TROPHY_MONSTER_SWITCH = 启用或关闭系统

TROPHY_MONSTER_ID:
	MonsterID = 怪物编号
	NpcID = 在地图中召唤的 NPC 编号
	MapNumber = NPC 所在地图编号
	MapX = NPC 出现的 X 坐标
	MapY = NPC 出现的 Y 坐标
	MapDir = NPC 朝向
]]--

TROPHY_MONSTER_SWITCH = 0

TROPHY_MONSTER_ID = {
    {MonsterID = 707, NpcID = 708, MapNumber = 0, MapX = 130, MapY = 127, MapDir = 3};  --宫廷小丑
}

TrophyMonster = {}

function TrophyMonster.Init()
    if TROPHY_MONSTER_SWITCH == 1 then
        GameServerFunctions.MonsterDie(TrophyMonster.MonsterDie)
        GameServerFunctions.NpcTalk(TrophyMonster.NpcTalk)
        GameServerFunctions.MonsterReload(TrophyMonster.MonsterReload)
    end
    return
end

function TrophyMonster.MonsterReload()
    for _, v in ipairs(TROPHY_MONSTER_ID) do
        local monsterId = v.MonsterID
        local npcId = v.NpcID
        local map = v.MapNumber
        local x = v.MapX
        local y = v.MapY
        local dir = v.MapDir

        local query = string.format("SELECT TOP 1 Name, CONVERT(varchar, Time, 103) + ' ' + CONVERT(varchar, Time, 108) AS Time FROM TrophyMonster WHERE MonsterID = %d ORDER BY Time DESC", monsterId)
        local ret = db:exec(query)
        if ret ~= 0 then
            if db:fetch() ~= 100 then
                local playerName = db:getStr("Name")
                local killTime = db:getStr("Time")
                if playerName and killTime then
                    local index = AddMonster(map)
                    if index ~= -1 then
                        local npc = User.new(index)
                        if npc then
                            SetMapMonster(index, map, x, y)
                            npc:setDir(dir)
                            SetMonster(index, npcId)
                            npc:setType(3)
                            local displayName = string.format("%s - 被 [%s] 于 [%s] 击败", playerName, playerName, killTime)
                            npc:setName(displayName)
                        end
                    end
                end
            end
            db:clear()
        end
    end
end

function TrophyMonster.MonsterDie(Player, Monster)
    if TROPHY_MONSTER_SWITCH == 0 then
        return
    end

    local monster = User.new(Monster)
    local player = User.new(Player)
    if not monster or not player then
        return
    end

    local monsterId = monster:getClass()
    local playerName = player:getName()
    if not playerName or not monsterId then
        return
    end

    for _, v in ipairs(TROPHY_MONSTER_ID) do
        if monsterId == v.MonsterID then
            local sanitizedPlayerName = playerName:gsub("'", "''")
            local query = string.format("INSERT INTO TrophyMonster (Name, MonsterID, Time) VALUES ('%s', %d, GETDATE())", sanitizedPlayerName, monsterId)
            local ret = db:exec(query)
            if ret ~= 0 then
                db:clear()
                
                local latestQuery = string.format("SELECT TOP 1 Name, CONVERT(varchar, Time, 103) + ' ' + CONVERT(varchar, Time, 108) AS Time FROM TrophyMonster WHERE MonsterID = %d ORDER BY Time DESC", monsterId)
                ret = db:exec(latestQuery)
                if ret ~= 0 then
                    if db:fetch() ~= 100 then
                        local latestPlayerName = db:getStr("Name")
                        local killTime = db:getStr("Time")
                        if latestPlayerName and killTime then
                            local npcId = v.NpcID
                            local map = v.MapNumber
                            local x = v.MapX
                            local y = v.MapY
                            local dir = v.MapDir

                            local index = AddMonster(map)
                            if index ~= -1 then
                                local npc = User.new(index)
                                if npc then
                                    SetMapMonster(index, map, x, y)
                                    npc:setDir(dir)
                                    SetMonster(index, npcId)
                                    npc:setType(3)
                                    local displayName = string.format("%s - 被 [%s] 于 [%s] 击败", latestPlayerName, latestPlayerName, killTime)
                                    npc:setName(displayName)
                                end
                            end
                        end
                    end
                    db:clear()
                end
            end
            return
        end
    end
end

function TrophyMonster.NpcTalk(Npc, Player)
    if TROPHY_MONSTER_SWITCH == 0 then
        return 0
    end

    local npc = User.new(Npc)
    local player = User.new(Player)
    if not npc or not player then
        return 0
    end

    local monsterId = npc:getClass()
    local playerIndex = player:getIndex()

    for _, v in ipairs(TROPHY_MONSTER_ID) do
        if monsterId == v.NpcID then
            local query = string.format("SELECT TOP 1 Name, CONVERT(varchar, Time, 103) + ' ' + CONVERT(varchar, Time, 108) AS Time FROM TrophyMonster WHERE MonsterID = %d ORDER BY Time DESC", v.MonsterID)
            local ret = db:exec(query)
            if ret ~= 0 then
                if db:fetch() ~= 100 then
                    local playerName = db:getStr("Name")
                    local killTime = db:getStr("Time")
                    if playerName and killTime then
                        local message = string.format("被 [%s] 于 [%s] 击败", playerName, killTime)
                        ChatTargetSend(Npc, message, playerIndex)
                    end
                else
                    ChatTargetSend(Npc, "没有击败记录。", playerIndex)
                end
                db:clear()
            end
            return 1
        end
    end
    return 0
end

TrophyMonster.Init()

return TrophyMonster