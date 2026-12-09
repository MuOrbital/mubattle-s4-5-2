WarDevias_Config = {
    Enable = false, -- true 启用活动，false 关闭活动
    Command = "/startwd", -- 手动开启活动的命令
	--自动开启活动的时间表，无须管理员手动操作
	--星期、日期、小时、分钟
    --星期 0 至 6 依次为周日、周一、周二、周三、周四、周五、周六
    --星期设为 -1 时按日期判断
    --日期设为 -1 时按小时和分钟判断
    Cron = {
        {dayofweek = -1, day = -1, hour = 08, minute = 54},
    },
	
	TeleportX = 50,
	TeleportY = 27,
	
    -- 活动奖励
    Table = 'CashShopData',
    Column = 'GoblinPoint',
    Where = 'AccountID',
    CoinName = 'WCoinP',

    GuildMasterReward = 15, -- 获胜战盟盟主的奖励金额
    AssistenteReward = 10, -- 获胜战盟副盟主的奖励金额
    MestreReward = 5, -- 获胜战盟战斗队长的奖励金额
    MembroReward = 5, -- 获胜战盟成员的奖励金额

    --活动通用配置
    MonsterSwitch = 224, -- 负责活动机关的怪物编号
	MonsterCordX = 13, --怪物出生点 X 坐标
	MonsterCordY = 45, --怪物出生点 Y 坐标

    MapEventNumber = 100, -- 活动地图编号
    MapEventRangeX_1 = 10, -- 活动区域最小 X 坐标
    MapEventRangeX_2 = 43, -- 活动区域最大 X 坐标
    MapEventRangeY_1 = 6, -- 活动区域最小 Y 坐标
    MapEventRangeY_2 = 45, -- 活动区域最大 Y 坐标
	
	MapCordXThrone = 10, -- 城堡王座 X 坐标
    MapCordYThrone = 26, -- 城堡王座 Y 坐标

    PlayerRangeSwitchX_1 = 12, -- 玩家控制机关时所处区域的最小 X 坐标
    PlayerRangeSwitchX_2 = 15, -- 玩家控制机关时所处区域的最大 X 坐标
    PlayerRangeSwitchY_1 = 43, -- 玩家控制机关时所处区域的最小 Y 坐标
    PlayerRangeSwitchY_2 = 45, -- 玩家控制机关时所处区域的最大 Y 坐标

	TeleportWinsCordX = 16, -- 活动结束后胜方传送点 X 坐标
    TeleportWinsCordY = 25, -- 活动结束后胜方传送点 Y 坐标

	AllowDamageFriend = false, -- 友军伤害：true 开启，false 关闭。控制活动区内同战盟及盟友间的伤害。
	NumberGuilds = 2, -- 报名战盟数下限（至少 2 个）
	NumberMaxGuilds = 5, -- 报名战盟数上限
	
	TimerStart = 1, -- 执行开启命令后，等待多少分钟开始活动（至少 1 分钟）
	TimerFinish = 2, -- 活动持续分钟数（至少 1 分钟）
	TimerNextRound = 3, -- 回合结束后，等待多少秒重新开放机关（至少 1 秒）
	TimerThrone = 30, -- 盟主占领王座所需的秒数（至少 1 秒）
	TimerAnnounce = 3, -- 公布排名及剩余时间的间隔分钟数（至少 1 分钟）
	
	PointsInterval = 5, -- 为占领城堡的战盟加分的间隔秒数（至少 1 秒）
    PointsValue = 1, -- 占领城堡的战盟每次获得的分数（至少 1 分）
}

return WarDevias_Config