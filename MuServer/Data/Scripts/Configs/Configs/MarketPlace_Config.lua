MarketPlace_Enabled = true
MarketPlace_Packet  = 0x56

-- ============================================================
-- Limite máximo de itens que uma conta pode ter anunciados
-- simultaneamente no Marketplace.
-- A verificação é feita pelo login da conta (AccountID).
-- 0 = sem limite
-- ============================================================
MarketPlace_MaxListings = 10

MarketPlace_VIP = {
    MinAccountLevel = 1,
}

MarketPlace_Coins = {
    [1] = {Key = "WCoinC",     Table = "CashShopData", Column = "WCoinC",      Display = "积分",    Enable = 1},
    [2] = {Key = "WCoinP",     Table = "CashShopData", Column = "WCoinP",      Display = "W点",     Enable = 0},
    [3] = {Key = "GoblinPoint",Table = "CashShopData", Column = "GoblinPoint", Display = "GoblinP",    Enable = 0},
    [4] = {Key = "PcPoint",    Table = "PcPointData",  Column = "PcPoint",     Display = "PcPoints", Enable = 1},
}

MarketPlace_JewelBank_Table = "MEMB_INFO"
MarketPlace_JewelBank_Where = "memb___id"

MarketPlace_Jewels = {    
    [1]	 = {Column = "ChaosPoints",       CacheName = "ChaosPoints",		Display = "玛雅之石",	Enable = 1},
    [2]	 = {Column = "BlessPoints",       CacheName = "BlessPoints",		Display = "祝福宝石",	Enable = 1},
    [3]	 = {Column = "SoulPoints",        CacheName = "SoulPoints",		Display = "灵魂宝石",	Enable = 1},
    [4]	 = {Column = "LifePoints",        CacheName = "LifePoints",		Display = "生命宝石",	Enable = 1},
    [5]	 = {Column = "CreationPoints",    CacheName = "CreationPoints",		Display = "创造宝石",  Enable = 1},
    [6]	 = {Column = "GuardianPoints",    CacheName = "GuardianPoints",		Display = "守护宝石",  Enable = 1},
    [7]	 = {Column = "GemstonePoints",    CacheName = "GemstonePoints",		Display = "原石",		Enable = 1},
    [8]	 = {Column = "HarmonyPoints",     CacheName = "HarmonyPoints",		Display = "再生宝石",		Enable = 1},
    [9]	 = {Column = "LRefiningPoints",   CacheName = "LRefiningPoints",	Display = "低级进化宝石",  	Enable = 1},
    [10] = {Column = "HRefiningPoints",   CacheName = "HRefiningPoints",	Display = "高级进化宝石", 	Enable = 1},
    [11] = {Column = "JSkillPoints",      CacheName = "JSkillPoints",		Display = "技能宝石",	Enable = 1},
    [12] = {Column = "JLuckyPoints",      CacheName = "JLuckyPoints",		Display = "幸运宝石",	Enable = 1},
    [13] = {Column = "JWingPoints",       CacheName = "JWingPoints",		Display = "翅膀宝石",	     	Enable = 1},
    [14] = {Column = "JSetPoints",        CacheName = "JSetPoints",		Display = "套装宝石",	     	Enable = 1},
    [15] = {Column = "JWeaponPoints",     CacheName = "JWeaponPoints",		Display = "武器宝石",	Enable = 1},
    [16] = {Column = "JLvLRingPoints",    CacheName = "JLvLRingPoints",		Display = "戒指等级宝石",	Enable = 1},
    [17] = {Column = "JExRingPoints",     CacheName = "JExRingPoints",		Display = "卓越戒指宝石",	Enable = 1},
    [18] = {Column = "JLifeRingPoints",   CacheName = "JLifeRingPoints",	Display = "戒指生命宝石",	Enable = 1},
    [19] = {Column = "JRemovLifePoints",  CacheName = "JRemovLifePoints",	Display = "生命属性移除宝石",     Enable = 1},
}

MarketPlace_Categories = {
    [0]  = {Name = "剑",   Index = 0,  ButtonID = 0},
    [1]  = {Name = "斧",     Index = 1,  ButtonID = 1},
    [2]  = {Name = "权杖", Index = 2,  ButtonID = 2},
    [3]  = {Name = "矛",    Index = 3,  ButtonID = 3},
    [4]  = {Name = "弓",     Index = 4,  ButtonID = 4},
    [5]  = {Name = "法杖",   Index = 5,  ButtonID = 5},
    [6]  = {Name = "盾",  Index = 6,  ButtonID = 6},
    [7]  = {Name = "头盔",    Index = 7,  ButtonID = 7},
    [8]  = {Name = "铠甲",   Index = 8,  ButtonID = 8},
    [9]  = {Name = "护腿",    Index = 9,  ButtonID = 9},
    [10] = {Name = "护手",   Index = 10, ButtonID = 10},
    [11] = {Name = "靴子",    Index = 11, ButtonID = 11},
    [12] = {Name = "翅膀",    Index = 12, ButtonID = 12},
    [13] = {Name = "宠物",     Index = 13, ButtonID = 13},
}

MarketPlace_Status = {
    ACTIVE    = 0,
    SOLD      = 1,
    CANCELLED = 2,
}

MarketPlace_Messages = {
    ["Por"] = {
        [1]  = "物品已上架，价格为 %d %s！",
        [2]  = "交易市场暂未开放！",
        [3]  = "此物品无法上架！",
        [4]  = "请输入物品价格：",
        [5]  = "请输入有效的价格！",
        [6]  = "余额不足，无法购买此物品！",
        [7]  = "购买成功！",
        [8]  = "商品已撤下！",
        [9]  = "无法购买自己上架的商品！",
        [10] = "未找到这件商品！",
        [11] = "背包空间不足！",
        [12] = "你已有一件待处理的物品！",
        [13] = "[%s] 在交易市场购买了 [%s]，卖家 [%s]，成交价 [%d %s]。",
        [14] = "你的商品已售出，到账 %d %s！",
        [15] = "你已撤下 %s。",
        [16] = "最低价格为 1！",
        [17] = "分类：",
        [18] = "已上架 %d/%d 件商品，请先撤下一件。",
    },
    ["Eng"] = {
        [1]  = "物品已上架，价格为 %d %s！",
        [2]  = "交易市场暂未开放！",
        [3]  = "此物品无法上架！",
        [4]  = "请输入物品价格：",
        [5]  = "请输入有效的价格！",
        [6]  = "余额不足，无法购买此物品！",
        [7]  = "购买成功！",
        [8]  = "商品已撤下！",
        [9]  = "无法购买自己上架的商品！",
        [10] = "未找到这件商品！",
        [11] = "背包空间不足！",
        [12] = "你已有一件待处理的物品！",
        [13] = "[%s] 在交易市场购买了 [%s]，卖家 [%s]，成交价 [%d %s]。",
        [14] = "你的商品已售出，到账 %d %s！",
        [15] = "你已撤下 %s。",
        [16] = "最低价格为 1！",
        [17] = "分类：",
        [18] = "已上架 %d/%d 件商品，请先撤下一件。",
    },
    ["Spn"] = {
        [1]  = "物品已上架，价格为 %d %s！",
        [2]  = "交易市场暂未开放！",
        [3]  = "此物品无法上架！",
        [4]  = "请输入物品价格：",
        [5]  = "请输入有效的价格！",
        [6]  = "余额不足，无法购买此物品！",
        [7]  = "购买成功！",
        [8]  = "商品已撤下！",
        [9]  = "无法购买自己上架的商品！",
        [10] = "未找到这件商品！",
        [11] = "背包空间不足！",
        [12] = "你已有一件待处理的物品！",
        [13] = "[%s] 在交易市场购买了 [%s]，卖家 [%s]，成交价 [%d %s]。",
        [14] = "你的商品已售出，到账 %d %s！",
        [15] = "你已撤下 %s。",
        [16] = "最低价格为 1！",
        [17] = "分类：",
        [18] = "已上架 %d/%d 件商品，请先撤下一件。",
    },
}
