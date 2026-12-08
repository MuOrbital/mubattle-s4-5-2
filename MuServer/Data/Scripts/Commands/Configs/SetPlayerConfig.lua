--[[
    Command Config
]]
SET_PLAYER_COMMAND_SWITCH = 0
SET_PLAYER_COMMAND_GAME_MASTER_LEVEL = 2

SET_PLAYER_COMMAND_LEVELPOINT_SYNTAX = '/setpoints' --/setlevelpoint <player> <value>
SET_PLAYER_COMMAND_STRENGTH_SYNTAX = '/setfor' --/setstr <player> <value>
SET_PLAYER_COMMAND_AGILITY_SYNTAX = '/setagi' --/setagi <player> <value>
SET_PLAYER_COMMAND_VITALITY_SYNTAX = '/setvit' --/setvit <player> <value>
SET_PLAYER_COMMAND_ENERGY_SYNTAX = '/setene' --/setene <player> <value>
SET_PLAYER_COMMAND_COMMAND_SYNTAX = '/setcmd'  --/setcmd <player> <value>
SET_PLAYER_COMMAND_MASTERLEVEL_SYNTAX = '/setmasterlevel' --/setmasterlevel <player> <value>
SET_PLAYER_COMMAND_MASTERPOINT_SYNTAX = '/setmasterpoint' --/setmasterpoint <player> <value>
SET_PLAYER_COMMAND_EFFECT_SYNTAX = '/setbuff' --/seteffect <player> <effectid> <time>

--[[
    Command Messages
]]

SET_PLAYER_COMMAND_MESSAGES = {}

SET_PLAYER_COMMAND_MESSAGES['Por'] = {
[1] = '玩家 %s 不存在或不在线',
[2] = '请输入有效的数值！',
[3] = '玩家 %s 已更新！'
}

SET_PLAYER_COMMAND_MESSAGES['Eng'] = {
[1] = '玩家 %s 不存在或不在线',
[2] = '请输入有效的数值！',
[3] = '玩家 %s 已更新！'
}

SET_PLAYER_COMMAND_MESSAGES['Spn'] = {
[1] = '玩家 %s 不存在或不在线',
[2] = '请输入有效的数值！',
[3] = '玩家 %s 已更新！'
}