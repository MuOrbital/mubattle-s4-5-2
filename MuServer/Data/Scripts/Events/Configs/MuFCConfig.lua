--[[
    ╔════════════════════════════════════════════════════════════════════╗
    MuOrbital 第四赛季 MuFC 活动脚本
    ║════════════════════════════════════════════════════════════════════║
    ║ Criado por: Mineiro MuOnline                                       ║
    ║ Site: https://youtube.com/@mineiromuonline                         ║
    ║ 						                         ║
    模拟器：Rox Gaming - MuOnline Developer
    ║ Site: https://roxgaming.net 		                         ║
    ║ 				 		                         ║
    服务器：MuOrbital 第四赛季
    ║ Site: https://orbital-muonline.net                                 ║
    ║                                                                    ║
    MuFC 是玩家对战锦标赛，支持多种职业、
    自动开启活动和分配奖励。
    ╚════════════════════════════════════════════════════════════════════╝
--]]

MUFC_CONFIG = {
MUFC_SWITCH = 1,                    		-- 活动开关：0 禁用，1 启用
COMMAND_OPEN = "/abrirpvp",       		-- 手动开启活动的命令 /abrirmufc index（1、2、3……）
COMMAND_CANCEL = "/cancelarpvp",  		-- 取消活动的命令
COMMAND_JOIN = "/irpvp",       			-- 玩家报名参加活动的命令
JOIN_TIME = 120,                  		-- 报名命令开放时长（秒）
REMAIN_TIME_MESSAGE = 2,			-- 全服重复播报命令和剩余时间的间隔（秒）
WAITING_ROOM = {MAP = 6, X = 50, Y = 216}, 	-- 等候区（建议选择安全区）
BATTLE_AREA = { MAP = 6, X = 18, Y = 165}, 	-- 一对一战斗区（建议选择玩家无法自行前往的地点）
MIN_USERS = 2,  				-- 举办活动所需的最少玩家数
ROUNDS = 3,  					-- 每场一对一对决的回合数
MINIMUM_LEVEL = 400,				-- 参加活动所需的最低等级
BK_DISABLED_SHIELD = 1, 	   	        -- 限制 BK 携带盾牌：1 表示携盾者不可入场，入场后装备盾牌会被取消资格
BLOCK_ITEM_VISUAL = 0, --仅适用于 Rox 与 OgocX。外观装备限制：1 表示穿戴外观装备者不可入场，入场后穿戴会被取消资格
REMOVE_BUFFS = 1,              			-- 入场时清除增益效果

-- 活动配置
-- 活动编号
--	活动从小到大连续编号，通过编号执行命令。例如 /abrirmufc 1 开启 1 号活动。
-- DAY_OF_MONTH 为每月几号，DAY_OF_WEEK 为星期（1 周一、2 周二……），HOUR 为时，MINUTE 为分，ANNOUNCE_TIME 为提前公告的分钟数（例如提前 5 分钟公告 MuFC SM 对 SM）。
-- 职业
--     -1 = 所有职业
--	0 = 魔法师（DW）
--	1 = 剑士（DK）
--	2 = 弓箭手（FE）
--	3 = 魔剑士（MG）
--	4 = 圣导师（DL）
--	5 = 召唤术师（SU）
--	6 = 格斗家（RF）
AUTO_START = {
    {INDEX = 1, NAME = "竞技场 弓箭手 vs 弓箭手", 	DAY_OF_MONTH = -1, DAY_OF_WEEK = 1, HOUR = 20, MINUTE = 30, ANNOUNCE_TIME = 5, CLASS = 2},
    {INDEX = 2, NAME = "竞技场 魔剑士 vs 魔剑士", 	 	DAY_OF_MONTH = -1, DAY_OF_WEEK = 2, HOUR = 20, MINUTE = 30, ANNOUNCE_TIME = 5, CLASS = 3},
    {INDEX = 3, NAME = "竞技场 召唤师 vs 召唤师", 	DAY_OF_MONTH = -1, DAY_OF_WEEK = 3, HOUR = 20, MINUTE = 30, ANNOUNCE_TIME = 5, CLASS = 5},
    {INDEX = 4, NAME = "竞技场 圣导师 vs 圣导师", 	 	DAY_OF_MONTH = -1, DAY_OF_WEEK = 4, HOUR = 20, MINUTE = 30, ANNOUNCE_TIME = 5, CLASS = 4},
    {INDEX = 5, NAME = "竞技场 魔导师 vs 魔导师", 	 	DAY_OF_MONTH = -1, DAY_OF_WEEK = 5, HOUR = 20, MINUTE = 30, ANNOUNCE_TIME = 5, CLASS = 0},
    {INDEX = 6, NAME = "竞技场 剑圣 vs 剑圣", 	 	DAY_OF_MONTH = -1, DAY_OF_WEEK = 6, HOUR = 20, MINUTE = 30, ANNOUNCE_TIME = 5, CLASS = 1},
    {INDEX = 7, NAME = "竞技场 全职业", 	DAY_OF_MONTH = -1, DAY_OF_WEEK = 7, HOUR = 20, MINUTE = 30, ANNOUNCE_TIME = 5, CLASS = -1},
},

-- 奖励配置
REWARDS_BY_INDEX = {
-- MuFC - ELF
    [1] = {
        {Section = 4, ID = 100, Quantity = 1, ItemName = "风灵之弓·二代"},
        {Section = 7, ID = 111, Quantity = 1, ItemName = "风灵头盔·二代"},
        {Section = 8, ID = 111, Quantity = 1, ItemName = "风灵铠甲·二代"},
        {Section = 9, ID = 111, Quantity = 1, ItemName = "风灵护腿·二代"},
        {Section = 10, ID = 111, Quantity = 1, ItemName = "风灵护手·二代"},
        {Section = 11, ID = 111, Quantity = 1, ItemName = "风灵靴子·二代"},
    },
-- MuFC - MG
    [2] = {
        {Section = 0, ID = 110, Quantity = 1, ItemName = "爆裂之剑·二代"},
        {Section = 8, ID = 112, Quantity = 1, ItemName = "火山铠甲·二代"},
        {Section = 9, ID = 112, Quantity = 1, ItemName = "火山护腿·二代"},
        {Section = 10, ID = 112, Quantity = 1, ItemName = "火山护手·二代"},
        {Section = 11, ID = 112, Quantity = 1, ItemName = "火山靴子·二代"},
    },
-- MuFC - SUM
    [3] = {
        {Section = 5, ID = 110, Quantity = 1, ItemName = "暴风杖·二代"},
        {Section = 6, ID = 110, Quantity = 1, ItemName = "毒蛇之盾·二代"},
        {Section = 7, ID = 114, Quantity = 1, ItemName = "暴风头盔·二代"},
        {Section = 8, ID = 114, Quantity = 1, ItemName = "暴风铠甲·二代"},
        {Section = 9, ID = 114, Quantity = 1, ItemName = "暴风护腿·二代"},
        {Section = 10, ID = 114, Quantity = 1, ItemName = "暴风护手·二代"},
        {Section = 11, ID = 114, Quantity = 1, ItemName = "暴风靴子·二代"},
    },
-- MuFC - DL
    [4] = {
        {Section = 2, ID = 109, Quantity = 1, ItemName = "太阳权杖·二代"},
        {Section = 6, ID = 110, Quantity = 1, ItemName = "毒蛇之盾·二代"},
        {Section = 7, ID = 113, Quantity = 1, ItemName = "阳光面具·二代"},
        {Section = 8, ID = 113, Quantity = 1, ItemName = "阳光铠甲·二代"},
        {Section = 9, ID = 113, Quantity = 1, ItemName = "阳光护腿·二代"},
        {Section = 10, ID = 113, Quantity = 1, ItemName = "阳光护手·二代"},
        {Section = 11, ID = 113, Quantity = 1, ItemName = "阳光靴子·二代"},
    },
-- MuFC - SM
    [5] = {
        {Section = 5, ID = 109, Quantity = 1, ItemName = "巨蝰法杖·二代"},
        {Section = 6, ID = 109, Quantity = 1, ItemName = "巨魂之盾·二代"},
        {Section = 7, ID = 110, Quantity = 1, ItemName = "毒雾头盔·二代"},
        {Section = 8, ID = 110, Quantity = 1, ItemName = "毒雾铠甲·二代"},
        {Section = 9, ID = 110, Quantity = 1, ItemName = "毒雾护腿·二代"},
        {Section = 10, ID = 110, Quantity = 1, ItemName = "毒雾护手·二代"},
        {Section = 11, ID = 110, Quantity = 1, ItemName = "毒雾靴子·二代"},
    },
-- MuFC - BM
    [6] = {
        {Section = 0, ID = 109, Quantity = 1, ItemName = "骨刃·二代"},
        {Section = 7, ID = 109, Quantity = 1, ItemName = "龙骑士头盔·二代"},
        {Section = 8, ID = 109, Quantity = 1, ItemName = "龙骑士铠甲·二代"},
        {Section = 9, ID = 109, Quantity = 1, ItemName = "龙骑士护腿·二代"},
        {Section = 10, ID = 109, Quantity = 1, ItemName = "龙骑士护手·二代"},
        {Section = 11, ID = 109, Quantity = 1, ItemName = "龙骑士靴子·二代"},
    },
-- PvP 之王：全部职业
    [7] = {
        {Section = 4, ID = 111, Quantity = 1, ItemName = "风灵之弓·二代"},
        {Section = 7, ID = 111, Quantity = 1, ItemName = "风灵头盔·二代"},
        {Section = 8, ID = 111, Quantity = 1, ItemName = "风灵铠甲·二代"},
        {Section = 9, ID = 111, Quantity = 1, ItemName = "风灵护腿·二代"},
        {Section = 10, ID = 111, Quantity = 1, ItemName = "风灵护手·二代"},
        {Section = 11, ID = 111, Quantity = 1, ItemName = "风灵靴子·二代"},

        {Section = 0, ID = 110, Quantity = 1, ItemName = "爆裂之剑·二代"},
        {Section = 8, ID = 112, Quantity = 1, ItemName = "火山铠甲·二代"},
        {Section = 9, ID = 112, Quantity = 1, ItemName = "火山护腿·二代"},
        {Section = 10, ID = 112, Quantity = 1, ItemName = "火山护手·二代"},
        {Section = 11, ID = 112, Quantity = 1, ItemName = "火山靴子·二代"},

        {Section = 5, ID = 110, Quantity = 1, ItemName = "暴风杖·二代"},
        {Section = 6, ID = 110, Quantity = 1, ItemName = "毒蛇之盾·二代"},
        {Section = 7, ID = 114, Quantity = 1, ItemName = "暴风头盔·二代"},
        {Section = 8, ID = 114, Quantity = 1, ItemName = "暴风铠甲·二代"},
        {Section = 9, ID = 114, Quantity = 1, ItemName = "暴风护腿·二代"},
        {Section = 10, ID = 114, Quantity = 1, ItemName = "暴风护手·二代"},
        {Section = 11, ID = 114, Quantity = 1, ItemName = "暴风靴子·二代"},
	
        {Section = 2, ID = 109, Quantity = 1, ItemName = "太阳权杖·二代"},
        {Section = 7, ID = 113, Quantity = 1, ItemName = "阳光面具·二代"},
        {Section = 8, ID = 113, Quantity = 1, ItemName = "阳光铠甲·二代"},
        {Section = 9, ID = 113, Quantity = 1, ItemName = "阳光护腿·二代"},
        {Section = 10, ID = 113, Quantity = 1, ItemName = "阳光护手·二代"},
        {Section = 11, ID = 113, Quantity = 1, ItemName = "阳光靴子·二代"},

        {Section = 5, ID = 109, Quantity = 1, ItemName = "巨蝰法杖·二代"},
        {Section = 6, ID = 109, Quantity = 1, ItemName = "巨魂之盾·二代"},
        {Section = 7, ID = 110, Quantity = 1, ItemName = "毒雾头盔·二代"},
        {Section = 8, ID = 110, Quantity = 1, ItemName = "毒雾铠甲·二代"},
        {Section = 9, ID = 110, Quantity = 1, ItemName = "毒雾护腿·二代"},
        {Section = 10, ID = 110, Quantity = 1, ItemName = "毒雾护手·二代"},
        {Section = 11, ID = 110, Quantity = 1, ItemName = "毒雾靴子·二代"},

        {Section = 0, ID = 109, Quantity = 1, ItemName = "骨刃·二代"},
        {Section = 7, ID = 109, Quantity = 1, ItemName = "龙骑士头盔·二代"},
        {Section = 8, ID = 109, Quantity = 1, ItemName = "龙骑士铠甲·二代"},
        {Section = 9, ID = 109, Quantity = 1, ItemName = "龙骑士护腿·二代"},
        {Section = 10, ID = 109, Quantity = 1, ItemName = "龙骑士护手·二代"},
        {Section = 11, ID = 109, Quantity = 1, ItemName = "龙骑士靴子·二代"},
    }
},
  
-- 消息
MESSAGES = {
    COUNTDOWN_ANNOUNCE = "活动 [ %s ] 将在 %d 分钟后开始！",
    OPEN_ANNOUNCE1 = "[ %s ] - 已开放",
    OPEN_ANNOUNCE = "%s 即可参加。剩余时间：%d 秒",
    JOIN_PLAYER = "[ %s ] - 玩家 %s 已加入",
    START_ANNOUNCE = "[ %s ] - 已经开始！",
    MATCH_ANNOUNCE = "[ %s ] - 对决：[ %s ] 对 [ %s ]",
    BUFF_MESSAGE = "[ %s ] - 请给角色加上状态！",
    PREPARE_MESSAGE = "[ %s ] - 准备倒数！",
    COUNTDOWN = "[ %s ] - 倒数：%d……",
    FIGHT_MESSAGE = "[ %s ] - 开始攻击！冲啊！",
    SCORE_MESSAGE = "[ %s ] - 比分：%s（%d）对（%d）%s",
    MATCH_WINNER = "[ %s ] - %s 赢得了本场！",
    FINAL_WINNER = "[ %s ] - %s 赢得了 [ %s ]！击败了 %d 名对手",
    NOT_ENOUGH_PLAYERS = "[ %s ] - 活动取消：玩家人数不足",
    COMMAND_CLOSED = "[ %s ] - 入场命令已关闭",
    CLASS_RESTRICTED = "[ %s ] - 此活动仅限 %s",
    EVENT_NOT_FOUND = "找不到该活动",
    EVENT_STARTED = "活动 %d（%s）已成功开启！",
    REWARD_MESSAGE = "[ %s ] - [ %s ] 获得了 [ %s ]！",
    EVENT_CANCELED = "[ %s ] 活动已被管理员取消！",
    NO_EVENT_TO_CANCEL = "当前没有可以取消的活动",
    LEVEL_TOO_LOW = "[ %s ] - 参加需要等级 %d！",
  }
}