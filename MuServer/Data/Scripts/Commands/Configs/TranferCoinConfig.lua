--[[
Configuração de Comandos
]]
TRANSFER_COIN_SWITCH = 0			-- Liga ou Desliga o Sistema
TRANSFER_COIN_COMMAND = "/transferir" 		-- Comando /transferir <value> <coin> <NickDestinatario> Ex: /transferir 10 Golds Admin
TRANSFER_COIN_COMMAND_VIP = 1 			-- Level do Vip que pode usar o comando
TRANSFER_COIN_COMMAND_CONFIRM = "/ok" 		-- Comando para confirmar a transação
TRANSFER_COIN_COMMAND_CANCEL = "/cancelar" 	-- Comando para cancelar a transação
--[[
Configuração de Moedas
]]
TRANSFER_COIN_COUNT = 4 			-- Quantidade de moedas habilitadas (moedas abaixo - Max 4)
TRANSFER_COIN_COUNT_MIN = 100 			-- Valor mínimo para envio de moedas

TRANSFER_COIN_NAME1 = "wc" 			-- Nome da Moeda 1
TRANSFER_COIN_NAME2 = "wp" 			-- Nome da Moeda 2
TRANSFER_COIN_NAME3 = "gp" 			-- Nome da Moeda 3
TRANSFER_COIN_NAME4 = "pcp" 			-- Nome da Moeda 4

TRANSFER_COIN_TABLE1 = "CashShopData" 		-- Tabela da Moeda 1
TRANSFER_COIN_TABLE2 = "CashShopData" 		-- Tabela da Moeda 2
TRANSFER_COIN_TABLE3 = "CashShopData" 		-- Tabela da Moeda 3
TRANSFER_COIN_TABLE4 = "PcPointData" 		-- Tabela da Moeda 4

TRANSFER_COIN_COLUMN_ACCOUNT1 = "AccountID" 	-- Coluna da Conta da Moeda 1
TRANSFER_COIN_COLUMN_ACCOUNT2 = "AccountID" 	-- Coluna da Conta da Moeda 2
TRANSFER_COIN_COLUMN_ACCOUNT3 = "AccountID" 	-- Coluna da Conta da Moeda 3
TRANSFER_COIN_COLUMN_ACCOUNT4 = "AccountID" 	-- Coluna da Conta da Moeda 4

TRANSFER_COIN_COLUMN_COIN1 = "WCoinC" 		-- Coluna de saldo da conta da Moeda 1
TRANSFER_COIN_COLUMN_COIN2 = "WCoinP" 		-- Coluna de saldo da conta da Moeda 2
TRANSFER_COIN_COLUMN_COIN3 = "GoblinPoint" 	-- Coluna de saldo da conta da Moeda 3
TRANSFER_COIN_COLUMN_COIN4 = "PcPoint" 		-- Coluna de saldo da conta da Moeda 4

--[[
Configuração de Taxa de Envio
]]
TRANSFER_COIN_DISCOUNT = 1 			-- Sistema de TAXA irá descontar moeda do remetente ao enviar
TRANSFER_COIN_DISCOUNT_COIN = "WCoinC" 		-- Nome da moeda que será exibido na mensagem
TRANSFER_COIN_DISCOUNT_VALUE = 10 		-- Valor da moeda que irá descontar
TRANSFER_COIN_DISCOUNT_TABLE = "CashShopData" 	-- Tabela da moeda de desconto
TRANSFER_COIN_DISCOUNT_COLUMN = "AccountID" 	-- Coluna da Conta da moeda de desconto
TRANSFER_COIN_DISCOUNT_COLUMN_COIN = "WCoinC" 	-- Coluna da Moeda de desconto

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