CUSTOM_MOVE_CONFIG = {
    Enabled = true,
    GMLevelOverride = 32,                -- GM com esse nível ou superior ignora restrições
    ShowSuccessMsg = true,               -- mostra mensagem de sucesso ao teleportar
    SuccessMessageColor = 3,             -- 1=amarelo, 2=vermelho, 3=azul, etc
    LogTeleports = true,                 -- registra no log cada teleporte usado
}

CUSTOM_MOVES = {
    --comando 		mapa   x   	y 	minLevel  maxLevel 	AccountLevel  allowPKMove  requiredGMLevel
    { "/bar",           0,     124, 	131,  	1, 	  400, 		0, 	      0, 	   0 },
    { "/igreja",        2,     209, 	27,  	1, 	  400, 		0, 	      0, 	   0 },
    { "/chaosmachine",  3,     179, 	102,  	1, 	  400, 		0, 	      0,  	   0 },
    { "/arena1",   	6,     62, 	121,	50, 	  400, 		0, 	      0,  	   0 },
    { "/arena2",   	6,     65, 	48,	50, 	  400, 		0, 	      0,  	   0 },
    { "/ferreiro",      0,     117, 	141, 	10, 	  400, 		0, 	      0,  	   0 },
    { "/mago",      	0,     120, 	113, 	10, 	  400, 		0, 	      0,  	   0 },
    { "/pista",      	0,     132, 	85, 	10, 	  400, 		0, 	      0,  	   0 },
    { "/baucima",      	0,     147, 	143, 	10, 	  400, 		0, 	      0,  	   0 },
    { "/baubaixo",      0,     147, 	110, 	10, 	  400, 		0, 	      0,  	   0 },
    { "/cemiterio",     0,     140, 	215, 	10, 	  400, 		0, 	      0,  	   0 },
    { "/refinaria",     38,    141, 	186, 	400, 	  400, 		1, 	      0,  	   0 },
    { "/selupan",       57,    177, 	24, 	400, 	  400, 		1, 	      0,  	   0 },
}

CUSTOM_MOVE_MESSAGES = {}
CUSTOM_MOVE_MESSAGES["Por"] = {
    [1] = "你没有权限使用此命令。",
    [2] = "你的等级（%d）不能使用此传送（%s ~ %s）。",
    [3] = "此传送需要会员或账号等级 %d 以上。",
    [4] = "PK 等级 6 及以上的玩家不能使用此传送。",
    [5] = "自定义传送已关闭。",
    [6] = "已传送到 %s（%d，%d）",
    [8] = "命令无效或尚未配置。",
}

CUSTOM_MOVE_MESSAGES["Eng"] = {
    [1] = "你没有权限使用此命令。",
    [2] = "你的等级（%d）不能使用此传送（%s ~ %s）。",
    [3] = "此传送需要会员或账号等级 %d 以上。",
    [4] = "PK 等级 6 及以上的玩家不能使用此传送。",
    [5] = "自定义传送已关闭。",
    [6] = "已传送到 %s（%d，%d）",
    [8] = "命令无效或尚未配置。",
}

CUSTOM_MOVE_MESSAGES["Spn"] = {
    [1] = "你没有权限使用此命令。",
    [2] = "你的等级（%d）不能使用此传送（%s ~ %s）。",
    [3] = "此传送需要会员或账号等级 %d 以上。",
    [4] = "PK 等级 6 及以上的玩家不能使用此传送。",
    [5] = "自定义传送已关闭。",
    [6] = "已传送到 %s（%d，%d）",
    [8] = "命令无效或尚未配置。",
}