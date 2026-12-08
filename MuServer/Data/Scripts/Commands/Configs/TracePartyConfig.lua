-- =================================================
-- 队伍追踪系统配置
-- =================================================

PT_TRACE_SWITCH = 1
PT_TRACE_COMMAND_TRACE = "/puxarpt"
PT_TRACE_COMMAND_TRACK = "/irpt"

PT_TRACE_TRACE_VIP = 1
PT_TRACE_TRACK_VIP = 1

-- ================== 禁用命令的地图 ==================
-- 将地图设为 false 可禁止在该地图使用 /puxarpt 和 /irpt
NO_TRACE_MAPS = {}
NO_TRACE_MAPS[24] = false --卡利玛 1
NO_TRACE_MAPS[25] = false --卡利玛 2
NO_TRACE_MAPS[26] = false --卡利玛 3
NO_TRACE_MAPS[27] = false --卡利玛 4
NO_TRACE_MAPS[28] = false --卡利玛 5
NO_TRACE_MAPS[29] = false --卡利玛 6
NO_TRACE_MAPS[36] = false --卡利玛 7
NO_TRACE_MAPS[9]  =  false --恶魔广场 1
NO_TRACE_MAPS[32] =  false --恶魔广场 2
NO_TRACE_MAPS[10] = false --天空之城
NO_TRACE_MAPS[30] = false --攻城战
NO_TRACE_MAPS[31] = false --试炼之地
NO_TRACE_MAPS[40] = false --沉默地图
NO_TRACE_MAPS[41] = false --兵营
NO_TRACE_MAPS[42] = false --避难所
NO_TRACE_MAPS[58] = false --冰霜之城首领（塞尔潘）
NO_TRACE_MAPS[62] = false --圣诞村
NO_TRACE_MAPS[64] = false --决斗竞技场（Vulcanus）
NO_TRACE_MAPS[65] = false --生魂广场 1
NO_TRACE_MAPS[66] = false --生魂广场 2
NO_TRACE_MAPS[67] = false --生魂广场 3
NO_TRACE_MAPS[68] = false --生魂广场 4
NO_TRACE_MAPS[69] = false --帝国要塞 1
NO_TRACE_MAPS[70] = false --帝国要塞 2
NO_TRACE_MAPS[71] = false --帝国要塞 3
NO_TRACE_MAPS[72] = false --帝国要塞 4
NO_TRACE_MAPS[18] = false --赤色要塞 1
NO_TRACE_MAPS[19] = false --赤色要塞 2
NO_TRACE_MAPS[20] = false --赤色要塞 3
NO_TRACE_MAPS[21] = false --赤色要塞 4
NO_TRACE_MAPS[22] = false --赤色要塞 5
NO_TRACE_MAPS[23] = false --赤色要塞 6
NO_TRACE_MAPS[53] = false --赤色要塞 7
NO_TRACE_MAPS[11] = false --血色城堡 1
NO_TRACE_MAPS[12] = false --血色城堡 2
NO_TRACE_MAPS[13] = false --血色城堡 3
NO_TRACE_MAPS[14] = false --血色城堡 4
NO_TRACE_MAPS[15] = false --血色城堡 5
NO_TRACE_MAPS[16] = false --血色城堡 6
NO_TRACE_MAPS[17] = false --血色城堡 7
NO_TRACE_MAPS[52] = false --血色城堡 7
NO_TRACE_MAPS[39] = false --坎特鲁 3 (Maya e Torre de Refinaria)

-- =================================================

PT_TRACE_MESSAGES = {}
PT_TRACE_MESSAGES["Por"] = {
    [1] = "你不是队伍队长。",
    [2] = "你的会员等级不足，不能使用此命令。",
    [3] = "正在召集队伍成员。",
    [4] = "正在把你传送到队长身边。",
    [5] = "你不在任何队伍中。",
    [6] = "你是队伍队长。",
    [7] = "你不能前往该地图。",
    [8] = "不能把队员召集到该地图。"
}

PT_TRACE_MESSAGES["Eng"] = {
    [1] = "你不是队伍队长。",
    [2] = "你的会员等级不足，不能使用此命令。",
    [3] = "正在召集队伍成员。",
    [4] = "正在把你传送到队长身边。",
    [5] = "你不在任何队伍中。",
    [6] = "你是队伍队长。",
    [7] = "你不能前往该地图。",
    [8] = "不能把队员召集到该地图。"
}

PT_TRACE_MESSAGES["Spn"] = {
    [1] = "你不是队伍队长。",
    [2] = "你的会员等级不足，不能使用此命令。",
    [3] = "正在召集队伍成员。",
    [4] = "正在把你传送到队长身边。",
    [5] = "你不在任何队伍中。",
    [6] = "你是队伍队长。",
    [7] = "你不能前往该地图。",
    [8] = "不能把队员召集到该地图。"
}