--[[
    ╔════════════════════════════════════════════════════════════════════╗
    ║               MuFC Event Script - MuOrbital Season 4               ║
    ║════════════════════════════════════════════════════════════════════║
    ║ Criado por: Mineiro MuOnline                                       ║
    ║ Site: https://youtube.com/@mineiromuonline                         ║
    ║ 						                         ║
    ║ Emulador: Rox Gaming - MuOnline Developer                          ║
    ║ Site: https://roxgaming.net 		                         ║
    ║ 				 		                         ║
    ║ Servidor: MuOrbital Season 4                                       ║
    ║ Site: https://orbital-muonline.net                                 ║
    ║                                                                    ║
    ║ Descrição: Script para o evento MuFC, um torneio PvP com suporte   ║
    ║ a diferentes classes, configurações automáticas e premiações.      ║
    ╚════════════════════════════════════════════════════════════════════╝
--]]

MUFC_CONFIG = {
MUFC_SWITCH = 1,                    		-- Event Ativo: 0 = desabilitado, 1 = habilitado
COMMAND_OPEN = "/abrirpvp",       		-- Comando para abrir manualmente o evento /abrirmufc index (1, 2, 3...)
COMMAND_CANCEL = "/cancelarpvp",  		-- Comando para cancelar o evento
COMMAND_JOIN = "/irpvp",       			-- Comando para os players entrarem no evento
JOIN_TIME = 120,                  		-- Tempo em segundos que o comando ficará disponível
REMAIN_TIME_MESSAGE = 2,			-- Tempo em segundos que irá repetir comando e tempo no global
WAITING_ROOM = {MAP = 6, X = 50, Y = 216}, 	-- Area de espera (recomendado uma SafeZone)
BATTLE_AREA = { MAP = 6, X = 18, Y = 165}, 	-- Area de Combate 1x1 (recomendado uma área onde jogadores não podem ir sozinhos)   
MIN_USERS = 2,  				-- Quantidade de mínima de usuários para o evento acontecer
ROUNDS = 3,  					-- Quantidade de rounds por x1
MINIMUM_LEVEL = 400,				-- Level Mínimo para participar do Evento
BK_DISABLED_SHIELD = 1, 	   	        -- Bloqueio de Shield no BK (1 = Nao entra com Shield / se Equipar no Evento é desclassificado)
BLOCK_ITEM_VISUAL = 0, --Somente Rox e OgocX    -- Bloqueio de Itens Visuais (1 = Nao entra com Itens Visuais / se Equipar no Evento é desclassificado)
REMOVE_BUFFS = 1,              			-- Remove Buffs ao entrar no Evento

-- Área de configuração dos eventos
-- INDEX:
--	Indes do evento, sempre em ordem crescente sem pular, o comando será usado via index: ex: /abrirmufc 1 (abre o evento de index 1)
-- DAY_OF_MONTH = Dia do Mês, DAY_OF_WEEK = Dia da Semana (1 Seg, 2 Ter,...), HOUR = Hora, MINUTE = Minuto, ANNOUNCE_TIME = Anuncio em minutos (ex: MuFC SM X SM começa em 5 minutos)
-- Class:
--     -1 = "All Classes",
--	0 = "Dark Wizard (DW)",
--	1 = "Dark Knight (DK)",
--	2 = "Fairy Elf (FE)",
--	3 = "Magic Gladiator (MG)",
--	4 = "Dark Lord (DL)",
--	5 = "Summoner (SU)",
--	6 = "Rage Fighter (RF)"
AUTO_START = {
    {INDEX = 1, NAME = "竞技场 弓箭手 vs 弓箭手", 	DAY_OF_MONTH = -1, DAY_OF_WEEK = 1, HOUR = 20, MINUTE = 30, ANNOUNCE_TIME = 5, CLASS = 2},
    {INDEX = 2, NAME = "竞技场 魔剑士 vs 魔剑士", 	 	DAY_OF_MONTH = -1, DAY_OF_WEEK = 2, HOUR = 20, MINUTE = 30, ANNOUNCE_TIME = 5, CLASS = 3},
    {INDEX = 3, NAME = "竞技场 召唤师 vs 召唤师", 	DAY_OF_MONTH = -1, DAY_OF_WEEK = 3, HOUR = 20, MINUTE = 30, ANNOUNCE_TIME = 5, CLASS = 5},
    {INDEX = 4, NAME = "竞技场 圣导师 vs 圣导师", 	 	DAY_OF_MONTH = -1, DAY_OF_WEEK = 4, HOUR = 20, MINUTE = 30, ANNOUNCE_TIME = 5, CLASS = 4},
    {INDEX = 5, NAME = "竞技场 魔导师 vs 魔导师", 	 	DAY_OF_MONTH = -1, DAY_OF_WEEK = 5, HOUR = 20, MINUTE = 30, ANNOUNCE_TIME = 5, CLASS = 0},
    {INDEX = 6, NAME = "竞技场 剑圣 vs 剑圣", 	 	DAY_OF_MONTH = -1, DAY_OF_WEEK = 6, HOUR = 20, MINUTE = 30, ANNOUNCE_TIME = 5, CLASS = 1},
    {INDEX = 7, NAME = "竞技场 全职业", 	DAY_OF_MONTH = -1, DAY_OF_WEEK = 7, HOUR = 20, MINUTE = 30, ANNOUNCE_TIME = 5, CLASS = -1},
},

-- Área de configuração das premiações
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
-- Rei do PvP - All Classes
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
  
-- MENSAGENS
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