ACCOUNT_LOCK_SWITCH = 1
ACCOUNT_LOCK_PACKET_OPEN = 120
ACCOUNT_LOCK_PACKET_REGISTER = 121
ACCOUNT_LOCK_PACKET_LOGIN = 122
ACCOUNT_LOCK_PACKET_SAVE = 123
ACCOUNT_LOCK_PACKET_LOAD = 124

AccountLock_Config = {
    Title = "账号锁",
    RegisterTitle = "设置数字密码",
    RegisterPasswordLabel = "密码：",
    RegisterRepeatLabel = "再次输入密码：",
    RegisterButton = "设置密码",
    LoginTitle = "请输入密码",
    LoginPasswordLabel = "密码：",
    LoginButton = "解锁",
    SettingsTitle = "锁定设置（测试版）",
    SaveButton = "保存",
    CloseText = "按 Esc 关闭，放弃本次修改",
    Options = {
        "锁定交易",
        "锁定 NPC 和仓库",
        "锁定传送",
        "锁定 PvP",
        "锁定个人商店",
        "锁定物品操作",
        "锁定丢弃",
        "锁定拾取",
        "锁定组队",
        "锁定命令"
    }
}