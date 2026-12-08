DailyReward_Enabled  = true
DailyReward_Packet   = 0x56
DailyReward_WindowID = 191

DailyReward_Text = {
    ["Por"] = {
        [1]  = "Recompensa Diaria",
        [2]  = "Colete sua recompensa todos os dias!",
        [3]  = "Coletar",
        [4]  = "Fechar",
        [5]  = "BONUS DO MES",
        [6]  = "Dia",
        [7]  = "Coletado",
        [8]  = "Perdido",
        [9]  = "PRONTO!",
        [10] = "Voce ja coletou a recompensa de hoje!",
        [11] = "Recompensa coletada com sucesso!",
        [12] = "BONUS do mes coletado!",
        [13] = "Inventario cheio! Libere espaco e tente novamente.",
        MonthNames = {
            [1]="Janeiro",[2]="Fevereiro",[3]="Marco",[4]="Abril",
            [5]="Maio",[6]="Junho",[7]="Julho",[8]="Agosto",
            [9]="Setembro",[10]="Outubro",[11]="Novembro",[12]="Dezembro",
        },
    },
    ["Eng"] = {
        [1]  = "每日奖励",
        [2]  = "记得每天领取奖励！",
        [3]  = "领取",
        [4]  = "关闭",
        [5]  = "本月奖励",
        [6]  = "日",
        [7]  = "已领取",
        [8]  = "已错过",
        [9]  = "可领取！",
        [10] = "今天的奖励已领取！",
        [11] = "奖励领取成功！",
        [12] = "本月奖励已领取！",
        [13] = "背包已满，请腾出空间后重试。",
        MonthNames = {
            [1]="1月",[2]="2月",[3]="3月",[4]="4月",
            [5]="5月",[6]="6月",[7]="7月",[8]="8月",
            [9]="9月",[10]="10月",[11]="11月",[12]="12月",
        },
    },
}

DailyReward_Window = {
    W         = 640,
    H         = 510,
    CalCols   = 7,
    CalCellW  = 52,
    CalCellH  = 52,
    CalOffX   = 8,
    CalOffY   = 32,
    PanelX    = 375,
    PanelW    = 140,
    PanelOffY = 35,
    BonusCellX = 375,
    BonusCellY = 152,
    BonusCellW = 140,
    BonusCellH = 160,
}

DailyReward_Colors = {
    Title        = {200, 200, 100, 255},
    SubTitle     = {160, 160, 160, 255},
    DayNormal    = {180, 180, 180, 255},
    DayToday     = {255, 220,  60, 255},
    DayCollected = { 80, 180,  80, 255},
    BtnCollect   = {220, 255, 180, 255},
    BtnClose     = {255, 210, 200, 255},
    BtnDisabled  = {100, 100, 100, 255},
    BonusText    = {255, 215,   0, 255},
    ReadyFlash   = {100, 255, 150, 255},
}