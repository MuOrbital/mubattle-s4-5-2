CUSTOM_RANKING_SWITCH = 0
CUSTOM_RANKING_PACKET = 0x56
CUSTOM_RANKING_PACKET_NAME = "CUSTOM_RANKING_PACKET"
CUSTOM_RANKING_MAX_RESULT = 12
CUSTOM_RANKING_MAX_RANKING = 5

CUSTOM_RANKINGS = {
    [1] = { Nome = "每日重置", Table = "Character", Score = "ResetDay", Name = "Name" },
    [2] = { Nome = "每周重置", Table = "Character", Score = "ResetWeek", Name = "Name" },
    [3] = { Nome = "每月重置", Table = "Character", Score = "ResetMonth", Name = "Name" },
    [4] = { Nome = "总重置", Table = "Character", Score = "ResetCount", Name = "Name" },   
    [5] = { Nome = "大师重置排行", Table = "Character", Score = "MasterResetCount", Name = "Name" },
}

CUSTOM_CLASS_NAMES = {
    [0]  = "魔法师",    [1]  = "魔导师",    [2]  = "大法师",
    [16] = "剑士",    [17] = "骑士",    [18] = "剑圣",
    [32] = "弓箭手",   [33] = "圣射手",    [34] = "游侠",
    [48] = "魔剑士",    [50] = "决斗大师",
    [64] = "圣导师",    [66] = "帝王",
    [80] = "召唤师",   [81] = "血色召唤师",    [82] = "次元召唤师",
}

CUSTOM_RANKING_TEXTS = {}
CUSTOM_RANKING_TEXTS["Por"] = {
    [1] = "排行", 
    [2] = "名次", 
    [3] = "角色",
    [4] = "等级", 
    [5] = "职业", 
    [6] = "在线", 
    [7] = "分数", 
    [8] = "系统未开启",
}
CUSTOM_RANKING_TEXTS["Eng"] = {
    [1] = "排行", 
    [2] = "名次", 
    [3] = "角色",
    [4] = "等级", 
    [5] = "职业", 
    [6] = "在线", 
    [7] = "分数", 
    [8] = "系统未开启",
}
CUSTOM_RANKING_TEXTS["Spn"] = {
    [1] = "排行", 
    [2] = "名次", 
    [3] = "角色",
    [4] = "等级", 
    [5] = "职业", 
    [6] = "在线", 
    [7] = "分数", 
    [8] = "系统未开启",
}

return true