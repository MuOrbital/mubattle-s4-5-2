WarTeam_Config = {
    -- ================== ESTE EVENTO AINDA NÃO ESTÁ EM FUNCIONAMENTO ==================

    -- ================== ATIVAÇÃO DO EVENTO ==================
    Enabled = false,                    -- true = evento ativo | false = desativado

    -- ================== COMANDOS GM ==================
    GMCommand = "/warteam",            -- Comando que o GM usa para iniciar o evento manualmente
    GMLevel = 2,                       -- Nível mínimo de GM necessário para usar o comando

    -- ================== PACOTES (NÃO ALTERAR SE NÃO SOUBER) ==================
    PacketRegisterUI     = 100,        -- Pacote enviado quando abre a interface de registro
    PacketUpdateLists    = 101,        -- Pacote que atualiza a lista de jogadores registrados
    PacketStartEvent     = 102,        -- Pacote enviado quando o evento começa
    PacketScoreUpdate    = 103,        -- Pacote que atualiza o placar (pontos Blue x Red)
    PacketEventEnd       = 104,        -- Pacote enviado quando o evento termina
    PacketCaptureBar     = 105,        -- Pacote da barra de captura de base
    PacketCaptureState   = 106,        -- Pacote que informa quem é o dono atual de cada base

    -- ================== TEMPO DO EVENTO ==================
    Duration = 5,                      -- Duração total do evento em MINUTOS (ex: 3 = 3 minutos)

    -- ================== REGISTRO DE JOGADORES ==================
    MinPlayers = 2,                    -- Quantidade mínima de jogadores para o evento iniciar
    MaxPlayers = 50,                   -- Quantidade máxima de jogadores permitidos no evento

    -- ================== MAPA E COORDENADAS DOS TIMES ==================
    -- Time Blue
    MapA = 6,      Xa = 38,   Ya = 114,     -- Onde o Time Blue nasce no início do evento
    BaseMapA = 6,  BaseXa = 35, BaseYa = 114, -- Localização da Base do Time Blue
    BaseNpcA = 710,                         -- Classe do NPC da Base Blue
    BaseDirA = 1,                           -- Direção que o NPC da Base Blue fica olhando

    -- Time Red
    MapB = 6,      Xb = 82,   Yb = 114,     -- Onde o Time Red nasce no início do evento
    BaseMapB = 6,  BaseXb = 84, BaseYb = 114, -- Localização da Base do Time Red
    BaseNpcB = 711,                         -- Classe do NPC da Base Red
    BaseDirB = 1,                           -- Direção que o NPC da Base Red fica olhando

    -- ================== NPC DE REGISTRO ==================
    RegisterNpcClass = 255,                -- Classe do NPC onde os jogadores se registram
    RegisterMap = 0,                       -- Mapa do NPC de registro (0 = Lorencia)
    RegisterX = 137,                       -- Coordenada X do NPC de registro
    RegisterY = 122,                       -- Coordenada Y do NPC de registro
    RegisterDir = 3,                       -- Direção que o NPC de registro fica olhando

    -- ================== TEMPO DE REGISTRO ==================
    RegisterDuration = 1,                  -- Tempo de registro em MINUTOS (ex: 1 = 1 minuto)
    RegisterHour = 20,                     -- Hora automática que o evento inicia (formato 24h)
    RegisterMinute = 0,                    -- Minuto automático que o evento inicia

    -- ================== SISTEMA DE PONTOS ==================
    PointsPerKill = 1,                     -- Quantos pontos o time ganha por kill (matar inimigo)

    -- ================== CAPTURA DE BASE ==================
    CaptureTime = 10,                      -- Tempo necessário para capturar uma base (em SEGUNDOS)
    CaptureRange = 5,                      -- Raio da área de captura (agora é circular - quanto maior, maior o círculo)

    -- ================== MANUTENÇÃO DE BASE (HOLD) ==================
    HoldPoints = 2,                        -- Quantos pontos o time ganha por intervalo ao manter a base inimiga
    HoldPointsInterval = 10,               -- Intervalo em SEGUNDOS para dar os pontos de manutenção
    ShowHoldPointsMessage = false,         -- true = mostra mensagem toda vez que der pontos de hold | false = silencioso

    -- ================== TELEPORTES ==================
    DefeatedTeleportMap = 6,               -- Mapa para onde o time derrotado é teleportado
    DefeatedTeleportX = 63,                -- Coordenada X do teleport derrotado
    DefeatedTeleportY = 114,               -- Coordenada Y do teleport derrotado

    ExitMap = 0,                           -- Mapa para onde todos são teleportados ao final do evento
    ExitX = 130,                           -- Coordenada X de saída
    ExitY = 130,                           -- Coordenada Y de saída
}

-- =====================================================
-- ================== MENSAGENS DO EVENTO ================
-- =====================================================

WarTeam_Messages = {}

WarTeam_Messages["Por"] = {
    [1]  = "[团队战] 报名开始了！去亚特兰蒂斯找 NPC。",
    [2]  = "[团队战] 报名结束，正在分队",
    [3]  = "[团队战] %s 击杀了一名敌人！+%d 分，队伍 %s。",
    [4]  = "[团队战] 活动开始了！祝你好运！",
    [5]  = "[团队战] 队伍 %s 以 %d 分赢得活动！",
    [6]  = "报名成功！",
    [7]  = "团队战结束！获胜者：队伍 %s。",
    [8]  = "你已经报名，不能退出活动。",
    [9]  = "没有达到最少人数（%d/%d）。活动取消。",
    [10] = "你已经有一个角色报名了这次活动。",
    [11] = "这个账号已经有角色报名。",
    [12] = "活动已达到人数上限。",
    [13] = "你没有参加这次活动。",
    [14] = "[团队战] 已经有团队战在进行！",
    [15] = "你不能攻击队友！",
    [16] = "你的基地已被占领。请先夺回自己的基地，再攻击敌方基地。",
    [17] = "你的基地是安全的。你应该去攻击敌方基地。",
    [18] = "这座基地已经属于你的队伍。",
    [19] = "[团队战] %s 分已加给队伍 %s，因为占据了敌方基地。",
    [20] = "[团队战] 队伍 %s 正在占领基地 %s……",
    [21] = "占领基地已取消！",
    [22] = "[团队战] 队伍 %s 成功占领了基地 %s！",
    [23] = "你的基地被队伍 %s 占领了！",
    [24] = "你已经在占领一座基地！",
    [25] = "你离基地太远，占领中断。",
    [26] = "你死亡了，占领已取消。",
    [27] = "夺回完成！基地 %s 回到了队伍 %s。",
    [28] = "活动结束，占领已中断。",
    [29] = "[团队战] 基地 %s 正在夺回……",
    [30] = "[团队战] 蓝队 %d 人 / 红队 %d 人",
    [31] = "团队战期间不能使用 /pk 命令！",
}

WarTeam_Messages["Eng"] = {
    [1]  = "[团队战] 报名开始了！去亚特兰蒂斯找 NPC。",
    [2]  = "[团队战] 报名结束，正在分队",
    [3]  = "[团队战] %s 击杀了一名敌人！+%d 分，队伍 %s。",
    [4]  = "[团队战] 活动开始了！祝你好运！",
    [5]  = "[团队战] 队伍 %s 以 %d 分赢得活动！",
    [6]  = "报名成功！",
    [7]  = "团队战结束！获胜者：队伍 %s。",
    [8]  = "你已经报名，不能退出活动。",
    [9]  = "没有达到最少人数（%d/%d）。活动取消。",
    [10] = "你已经有一个角色报名了这次活动。",
    [11] = "这个账号已经有角色报名。",
    [12] = "活动已达到人数上限。",
    [13] = "你没有参加这次活动。",
    [14] = "[团队战] 已经有团队战在进行！",
    [15] = "你不能攻击队友！",
    [16] = "你的基地已被占领。请先夺回自己的基地，再攻击敌方基地。",
    [17] = "你的基地是安全的。你应该去攻击敌方基地。",
    [18] = "这座基地已经属于你的队伍。",
    [19] = "[团队战] %s 分已加给队伍 %s，因为占据了敌方基地。",
    [20] = "[团队战] 队伍 %s 正在占领基地 %s……",
    [21] = "占领基地已取消！",
    [22] = "[团队战] 队伍 %s 成功占领了基地 %s！",
    [23] = "你的基地被队伍 %s 占领了！",
    [24] = "你已经在占领一座基地！",
    [25] = "你离基地太远，占领中断。",
    [26] = "你死亡了，占领已取消。",
    [27] = "夺回完成！基地 %s 回到了队伍 %s。",
    [28] = "活动结束，占领已中断。",
    [29] = "[团队战] 基地 %s 正在夺回……",
    [30] = "[团队战] 蓝队 %d 人 / 红队 %d 人",
    [31] = "团队战期间不能使用 /pk 命令！",
}

WarTeam_Messages["Spn"] = {
    [1]  = "[团队战] 报名开始了！去亚特兰蒂斯找 NPC。",
    [2]  = "[团队战] 报名结束，正在分队",
    [3]  = "[团队战] %s 击杀了一名敌人！+%d 分，队伍 %s。",
    [4]  = "[团队战] 活动开始了！祝你好运！",
    [5]  = "[团队战] 队伍 %s 以 %d 分赢得活动！",
    [6]  = "报名成功！",
    [7]  = "团队战结束！获胜者：队伍 %s。",
    [8]  = "你已经报名，不能退出活动。",
    [9]  = "没有达到最少人数（%d/%d）。活动取消。",
    [10] = "你已经有一个角色报名了这次活动。",
    [11] = "这个账号已经有角色报名。",
    [12] = "活动已达到人数上限。",
    [13] = "你没有参加这次活动。",
    [14] = "[团队战] 已经有团队战在进行！",
    [15] = "你不能攻击队友！",
    [16] = "你的基地已被占领。请先夺回自己的基地，再攻击敌方基地。",
    [17] = "你的基地是安全的。你应该去攻击敌方基地。",
    [18] = "这座基地已经属于你的队伍。",
    [19] = "[团队战] %s 分已加给队伍 %s，因为占据了敌方基地。",
    [20] = "[团队战] 队伍 %s 正在占领基地 %s……",
    [21] = "占领基地已取消！",
    [22] = "[团队战] 队伍 %s 成功占领了基地 %s！",
    [23] = "你的基地被队伍 %s 占领了！",
    [24] = "你已经在占领一座基地！",
    [25] = "你离基地太远，占领中断。",
    [26] = "你死亡了，占领已取消。",
    [27] = "夺回完成！基地 %s 回到了队伍 %s。",
    [28] = "活动结束，占领已中断。",
    [29] = "[团队战] 基地 %s 正在夺回……",
    [30] = "[团队战] 蓝队 %d 人 / 红队 %d 人",
    [31] = "团队战期间不能使用 /pk 命令！",
}