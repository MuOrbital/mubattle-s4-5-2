--[[
Command Config
]]--
--this command is only staff
--/premiar <nick> <number config> <coins amount>
REWARD_PLAYERS_SWITCH = 1
REWARD_PLAYERS_COMMAND = '/premiar'
REWARD_ANNOUNCE_GLOBAL = 1

REWARD_PLAYERS_CONFIGS = { }

REWARD_PLAYERS_CONFIGS[1] = {Table = 'CashShopData', Column = 'WCoinC', Where = 'AccountID', CoinName = 'WCoinC', MaxReward = 5,}
REWARD_PLAYERS_CONFIGS[2] = {Table = 'CashShopData', Column = 'WCoinP', Where = 'AccountID', CoinName = 'WCoinP', MaxReward = 5,}
REWARD_PLAYERS_CONFIGS[3] = {Table = 'CashShopData', Column = 'GoblinPoint', Where = 'AccountID', CoinName = 'GoblinPoint', MaxReward = 5,}
REWARD_PLAYERS_CONFIGS[4] = {Table = 'PcPointData', Column = 'PcPoint', Where = 'AccountID', CoinName = 'PcPoint', MaxReward = 5,}

--[[
Command Message
]]--
--Global users message
REWARD_PLAYERS_GLOBAL_MESSAGES = { }

REWARD_PLAYERS_GLOBAL_MESSAGES['Por'] = {
[1] = '[ %s ] 奖励了',
[2] = '[ %s ] 获得 [%d %s]',
}

REWARD_PLAYERS_GLOBAL_MESSAGES['Eng'] = {
[1] = '[ %s ] 奖励了',
[2] = '[ %s ] 获得 [%d %s]',
}

REWARD_PLAYERS_GLOBAL_MESSAGES['Spn'] = {
[1] = '[ %s ] 奖励了',
[2] = '[ %s ] 获得 [%d %s]',
}

--Staff message
REWARD_PLAYERS_MESSAGES = {}

REWARD_PLAYERS_MESSAGES['Por'] = {
[1] = '命令用法错误：<角色名> <奖励编号> <数量>',
[2] = '找不到该奖励编号！',
[3] = '识别奖励时出现问题',
[4] = '可添加的货币上限是 %d',
[5] = '玩家 %s 不在线或不存在',
[6] = '你的奖励 %d %s 已到账',
}

REWARD_PLAYERS_MESSAGES['Eng'] = {
[1] = '命令用法错误：<角色名> <奖励编号> <数量>',
[2] = '找不到该奖励编号！',
[3] = '识别奖励时出现问题',
[4] = '可添加的货币上限是 %d',
[5] = '玩家 %s 不在线或不存在',
[6] = '你的奖励 %d %s 已到账',
}

REWARD_PLAYERS_MESSAGES['Spn'] = {
[1] = '命令用法错误：<角色名> <奖励编号> <数量>',
[2] = '找不到该奖励编号！',
[3] = '识别奖励时出现问题',
[4] = '可添加的货币上限是 %d',
[5] = '玩家 %s 不在线或不存在',
[6] = '你的奖励 %d %s 已到账',
}