--[[
命令配置
]]
TRANSFER_COIN_SWITCH = 0			-- 开启或关闭系统
TRANSFER_COIN_COMMAND = "/transferir" 		-- 命令 /transferir <value> <coin> <NickDestinatario>，例如 /transferir 10 Golds Admin
TRANSFER_COIN_COMMAND_VIP = 1 			-- 使用命令所需的 VIP 等级
TRANSFER_COIN_COMMAND_CONFIRM = "/ok" 		-- 确认交易的命令
TRANSFER_COIN_COMMAND_CANCEL = "/cancelar" 	-- 取消交易的命令
--[[
货币配置
]]
TRANSFER_COIN_COUNT = 4 			-- 已启用的货币种类数（见下方，最多 4 种）
TRANSFER_COIN_COUNT_MIN = 100 			-- 最低转账金额

TRANSFER_COIN_NAME1 = "wc" 			-- 货币 1 的名称
TRANSFER_COIN_NAME2 = "wp" 			-- 货币 2 的名称
TRANSFER_COIN_NAME3 = "gp" 			-- 货币 3 的名称
TRANSFER_COIN_NAME4 = "pcp" 			-- 货币 4 的名称

TRANSFER_COIN_TABLE1 = "CashShopData" 		-- 货币 1 的数据库表
TRANSFER_COIN_TABLE2 = "CashShopData" 		-- 货币 2 的数据库表
TRANSFER_COIN_TABLE3 = "CashShopData" 		-- 货币 3 的数据库表
TRANSFER_COIN_TABLE4 = "PcPointData" 		-- 货币 4 的数据库表

TRANSFER_COIN_COLUMN_ACCOUNT1 = "AccountID" 	-- 货币 1 的账户列
TRANSFER_COIN_COLUMN_ACCOUNT2 = "AccountID" 	-- 货币 2 的账户列
TRANSFER_COIN_COLUMN_ACCOUNT3 = "AccountID" 	-- 货币 3 的账户列
TRANSFER_COIN_COLUMN_ACCOUNT4 = "AccountID" 	-- 货币 4 的账户列

TRANSFER_COIN_COLUMN_COIN1 = "WCoinC" 		-- 货币 1 的余额列
TRANSFER_COIN_COLUMN_COIN2 = "WCoinP" 		-- 货币 2 的余额列
TRANSFER_COIN_COLUMN_COIN3 = "GoblinPoint" 	-- 货币 3 的余额列
TRANSFER_COIN_COLUMN_COIN4 = "PcPoint" 		-- 货币 4 的余额列

--[[
转账手续费配置
]]
TRANSFER_COIN_DISCOUNT = 1 			-- 转账时向付款人收取手续费
TRANSFER_COIN_DISCOUNT_COIN = "WCoinC" 		-- 在提示消息中显示的手续费币种名称
TRANSFER_COIN_DISCOUNT_VALUE = 10 		-- 扣除的手续费金额
TRANSFER_COIN_DISCOUNT_TABLE = "CashShopData" 	-- 手续费币种的数据表
TRANSFER_COIN_DISCOUNT_COLUMN = "AccountID" 	-- 手续费数据表的账户列
TRANSFER_COIN_DISCOUNT_COLUMN_COIN = "WCoinC" 	-- 手续费数据表的余额列

TRANSFER_COIN_MESSAGES = {  }
TRANSFER_COIN_MESSAGES["Por"] = {
    [1] = "[系统] 正在把 %d - %s 发送给 %s。",
    [2] = "[系统] 正在把 %d - %s 发送给 %s，手续费：%d - %s。",
    [3] = "[系统] 输入 %s 确认，或输入 %s 取消。",
    [4] = "[系统] 错误：角色 %s 不在线。",
    [5] = "[系统] 找不到收款人资料。",
    [6] = "[系统] 角色 %s 已收到你发送的 %d %s。",
    [7] = "[系统] 已从你的账户扣除 %s - %d……",
    [8] = "[系统] 已扣除转账手续费 %s - %d……",
    [9] = "[系统] 你收到了 %d %s，来自 %s。",
    [10] = "[系统] 正在重新登录角色……",
    [11] = "[系统] 最低转账数量为 %d。",
    [12] = "[系统] 货币无效或未启用。",
    [13] = "[系统] 余额不足，无法转账。",
    [14] = "[系统] 余额不足，无法支付手续费。",
    [15] = "[系统] 转账已取消。",
    [16] = "[系统] 因断线，转账已取消。",
    [17] = "[系统] 你还有一笔未完成的转账。请先确认或取消，再发起新的转账。",
    [18] = "[系统] 只有会员可以使用此命令。"
}

TRANSFER_COIN_MESSAGES["Eng"] = {
    [1] = "[系统] 正在把 %d - %s 发送给 %s。",
    [2] = "[系统] 正在把 %d - %s 发送给 %s，手续费：%d - %s。",
    [3] = "[系统] 输入 %s 确认，或输入 %s 取消。",
    [4] = "[系统] 错误：角色 %s 不在线。",
    [5] = "[系统] 找不到收款人资料。",
    [6] = "[系统] 角色 %s 已收到你发送的 %d %s。",
    [7] = "[系统] 已从你的账户扣除 %s - %d……",
    [8] = "[系统] 已扣除转账手续费 %s - %d……",
    [9] = "[系统] 你收到了 %d %s，来自 %s。",
    [10] = "[系统] 正在重新登录角色……",
    [11] = "[系统] 最低转账数量为 %d。",
    [12] = "[系统] 货币无效或未启用。",
    [13] = "[系统] 余额不足，无法转账。",
    [14] = "[系统] 余额不足，无法支付手续费。",
    [15] = "[系统] 转账已取消。",
    [16] = "[系统] 因断线，转账已取消。",
    [17] = "[系统] 你还有一笔未完成的转账。请先确认或取消，再发起新的转账。",
    [18] = "[系统] 只有会员可以使用此命令。"
}

TRANSFER_COIN_MESSAGES["Spn"] = {
    [1] = "[系统] 正在把 %d - %s 发送给 %s。",
    [2] = "[系统] 正在把 %d - %s 发送给 %s，手续费：%d - %s。",
    [3] = "[系统] 输入 %s 确认，或输入 %s 取消。",
    [4] = "[系统] 错误：角色 %s 不在线。",
    [5] = "[系统] 找不到收款人资料。",
    [6] = "[系统] 角色 %s 已收到你发送的 %d %s。",
    [7] = "[系统] 已从你的账户扣除 %s - %d……",
    [8] = "[系统] 已扣除转账手续费 %s - %d……",
    [9] = "[系统] 你收到了 %d %s，来自 %s。",
    [10] = "[系统] 正在重新登录角色……",
    [11] = "[系统] 最低转账数量为 %d。",
    [12] = "[系统] 货币无效或未启用。",
    [13] = "[系统] 余额不足，无法转账。",
    [14] = "[系统] 余额不足，无法支付手续费。",
    [15] = "[系统] 转账已取消。",
    [16] = "[系统] 因断线，转账已取消。",
    [17] = "[系统] 你还有一笔未完成的转账。请先确认或取消，再发起新的转账。",
    [18] = "[系统] 只有会员可以使用此命令。"
}