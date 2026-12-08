--[[
    +--------------------------------------------------------------------+
    � Mining Stones Script - MuBattle Season 4 				 �
    �--------------------------------------------------------------------�
    � Criado por: Mineiro MuOnline 					 �
    � Site: https://youtube.com/@mineiromuonline 			 �
    � Contato WhatsApp: 31 9 8255 6150 (Mineiro) 			 �
    � 									 �
    � Emulador: Surce Pr�pria MuBattle - Lua OgocX 			 �
    � Site: https://playmubattle.com/site/ 				 �
    � 									 �
    � Descri��o: Script para evento MiningStone, Pedras aparecem no mapa �
    � os players mineiram por tempo X e recebem recomensas 	 	 �
    +--------------------------------------------------------------------+
--]]

MiningStone_Config = {
    Enabled = true, 				-- true = Ativa / False = Desativa o sistema
    Packet = 0x34, 				-- Packet de informa��es (do cliente deve ser igual)
    Command = "/mining", 			-- Comando GM para iniciar manualmente
    GMLevel = 2, 				-- Level de permiss�o de GM para usar o comando 2 = Ctlcode 32
    Duration = 20, 				-- Tempo de dura��o do Evento em Minutos
    MiningTime = 50, 				-- Tempo necess�rio para completar a minera��o (segundos) - (No cliente deve ser igual)
    MiningRange = 4, 				-- Dist�ncia m�xima permitida a se afastar da stones
    StonesPerMap = 20, 				-- Quantidade de stones por mapa
    MonsterClass = 708, 			-- ID da classe do monstro (stone)
    MapType = 1, 				-- 0 = spawn em TODOS os mapas acima | 1 = spawn em APENAS 1 mapa aleat�rio da lista
    ShowMapInStartMessage = 0,      		-- 0 = n�o exibe nome do mapa na mensagem de in�cio | 1 = exibe Nome (apenas se MapType = 1)
    ShowLocationInMiningMessage = 3,		-- 0 = sem localiza��o | 1 = s� mapa | 2 = mapa + X (Y=***) | 3 = mapa + X + Y completo
    ShowRemainingStonesMessage = 1,		-- 0 = n�o exibe quantas stones faltam | 1 = exibe junto da mensagem de sucesso
    DropsPerStone = 5, 				-- quantidade de itens dropados por pedra minerada com sucesso
    Maps = {
        [0] = "勇者大陆",
        [2] = "冰风谷",
        [3] = "仙踪林",
    },
-- hor�rios autom�ticos de in�cio do evento (DAY_OF_WEEK = Dia da Semana (1 Seg, 2 Ter,...) -1 = todos os dias)
-- ANNOUNCE_TIME = tempo para come�ar notificar no Global (minutos)
    AUTO_START = {
        {DAY_OF_WEEK = -1, HOUR = 00, MINUTE = 00, ANNOUNCE_TIME = 3},
        {DAY_OF_WEEK = -1, HOUR = 06, MINUTE = 00, ANNOUNCE_TIME = 3},
        {DAY_OF_WEEK = -1, HOUR = 12, MINUTE = 00, ANNOUNCE_TIME = 3},
        {DAY_OF_WEEK = -1, HOUR = 18, MINUTE = 00, ANNOUNCE_TIME = 3},
        --{DAY_OF_WEEK = 1, HOUR = 19, MINUTE = 00, ANNOUNCE_TIME = 3},
        -- etc...
    },
  
-- lista de itens dropados ao Mineirar com Sucesso (sorteio por Rate)
    Drops = {
        {Section=14, Index=53, Level=0, Rate=80},
	{Section=14, Index=96, Level=0, Rate=20},
    }
}

MININGSTONE_MESSAGES = {}
MININGSTONE_MESSAGES["Por"] = {
    [1] = "[挖矿] 活动已在 %s 开始！",
    [2] = "[挖矿] 活动结束了！",
    [3] = "[挖矿] %s 正在挖一块矿石！（%s - X:%d Y:%d）",
    [4] = "[挖矿] 玩家 %s 成功挖到了矿石！",
    [5] = "你正在尝试挖矿……",
    [6] = "你成功挖到了矿石！",
    [7] = "这块矿石已经被挖过了。",
    [8] = "挖矿已取消！你死亡了。",
    [9] = "挖矿已中断！",
    [10] = "挖矿已取消！你离矿石太远了。",
    [11] = "[挖矿] 挖矿活动将在 %d 分钟后开始！",
    [12] = "[挖矿] 挖矿活动将在 1 分钟后开始！",
    [13] = "[挖矿] 挖矿活动开始了！",
    [14] = "[挖矿] 当前已有挖矿活动在进行！",
    [15] = "[挖矿] 还剩 %d / %d 块矿石！"
}
MININGSTONE_MESSAGES["Eng"] = {
    [1] = "[挖矿] 活动已在 %s 开始！",
    [2] = "[挖矿] 活动结束了！",
    [3] = "[挖矿] %s 正在挖一块矿石！（%s - X:%d Y:%d）",
    [4] = "[挖矿] 玩家 %s 成功挖到了矿石！",
    [5] = "你正在尝试挖矿……",
    [6] = "你成功挖到了矿石！",
    [7] = "这块矿石已经被挖过了。",
    [8] = "挖矿已取消！你死亡了。",
    [9] = "挖矿已中断！",
    [10] = "挖矿已取消！你离矿石太远了。",
    [11] = "[挖矿] 挖矿活动将在 %d 分钟后开始！",
    [12] = "[挖矿] 挖矿活动将在 1 分钟后开始！",
    [13] = "[挖矿] 挖矿活动开始了！",
    [14] = "[挖矿] 当前已有挖矿活动在进行！",
    [15] = "[挖矿] 还剩 %d / %d 块矿石！"
}
MININGSTONE_MESSAGES["Spn"] = {
    [1] = "[挖矿] 活动已在 %s 开始！",
    [2] = "[挖矿] 活动结束了！",
    [3] = "[挖矿] %s 正在挖一块矿石！（%s - X:%d Y:%d）",
    [4] = "[挖矿] 玩家 %s 成功挖到了矿石！",
    [5] = "你正在尝试挖矿……",
    [6] = "你成功挖到了矿石！",
    [7] = "这块矿石已经被挖过了。",
    [8] = "挖矿已取消！你死亡了。",
    [9] = "挖矿已中断！",
    [10] = "挖矿已取消！你离矿石太远了。",
    [11] = "[挖矿] 挖矿活动将在 %d 分钟后开始！",
    [12] = "[挖矿] 挖矿活动将在 1 分钟后开始！",
    [13] = "[挖矿] 挖矿活动开始了！",
    [14] = "[挖矿] 当前已有挖矿活动在进行！",
    [15] = "[挖矿] 还剩 %d / %d 块矿石！"
}