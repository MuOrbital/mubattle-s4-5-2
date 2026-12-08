GameServerFunctions = {}

-- 玩家丢弃物品时调用
-- 回调返回 1 可阻止丢弃
local PlayerDropItem_Handles = {}
function PlayerDropItem(aIndex, x, y, slot)
    for i = 1, #PlayerDropItem_Handles do
        if PlayerDropItem_Handles[i].callback(aIndex, x, y, slot) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerDropItem(callback)
    table.insert(PlayerDropItem_Handles, { callback = callback })
end

-- 玩家登录或装备物品时调用
local CharacterSet_Handles = {}
function CharacterSet(aIndex)
    for i = 1, #CharacterSet_Handles do
        CharacterSet_Handles[i].callback(aIndex)
    end
end
function GameServerFunctions.CharacterSet(callback)
    table.insert(CharacterSet_Handles, { callback = callback })
end

-- 调整角色伤害
local PlayerCheckDamage_Handles = {}
function PlayerCheckDamage(aIndex, TargetIndex, Damage, ShieldDamage, DamageType)
    local newDamage = Damage - ShieldDamage
    for i = 1, #PlayerCheckDamage_Handles do
        newDamage = PlayerCheckDamage_Handles[i].callback(aIndex, TargetIndex, newDamage, DamageType)
    end
    newDamage = newDamage + ShieldDamage
    return newDamage
end
function GameServerFunctions.PlayerCheckDamage(callback)
    table.insert(PlayerCheckDamage_Handles, { callback = callback })
end

-- 怪物死亡时调用
local MonsterDie_Handles = {}
function MonsterDie(Player, Monster)
    for i = 1, #MonsterDie_Handles do
        MonsterDie_Handles[i].callback(Player, Monster)
    end
end
function GameServerFunctions.MonsterDie(callback)
    table.insert(MonsterDie_Handles, { callback = callback })
end

-- 怪物向玩家掉落物品时调用
-- 返回 1 可阻止怪物掉落物品
local MonsterDieGiveItem_Handles = {}
function MonsterDieGiveItem(Player, Monster)
    for i = 1, #MonsterDieGiveItem_Handles do
        if MonsterDieGiveItem_Handles[i].callback(Player, Monster) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.MonsterDieGiveItem(callback)
    table.insert(MonsterDieGiveItem_Handles, { callback = callback })
end

-- 玩家击杀其他玩家时调用
local PlayerDie_Handles = {}
function PlayerDie(aIndex, TargetIndex)
    for i = 1, #PlayerDie_Handles do
        PlayerDie_Handles[i].callback(aIndex, TargetIndex)
    end
end
function GameServerFunctions.PlayerDie(callback)
    table.insert(PlayerDie_Handles, { callback = callback })
end

-- 玩家攻击其他玩家时调用
local PlayerAttack_Handles = {}
function PlayerAttack(aIndex, TargetIndex)
    for i = 1, #PlayerAttack_Handles do
        if PlayerAttack_Handles[i].callback(aIndex, TargetIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerAttack(callback)
    table.insert(PlayerAttack_Handles, { callback = callback })
end

-- 玩家尝试在 C 属性面板加点时调用
local LevelUpPointAdd_Handles = {}
function LevelUpPointAdd(aIndex, Type)
    for i = 1, #LevelUpPointAdd_Handles do
        if LevelUpPointAdd_Handles[i].callback(aIndex, Type) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.LevelUpPointAdd(callback)
    table.insert(LevelUpPointAdd_Handles, { callback = callback })
end

-- 玩家向其他玩家发送交易请求时调用
-- 返回 1 可阻止发送交易请求
local PlayerSendTrade_Handles = {}
function PlayerSendTrade(aIndex, TargetIndex)
    for i = 1, #PlayerSendTrade_Handles do
        if PlayerSendTrade_Handles[i].callback(aIndex, TargetIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerSendTrade(callback)
    table.insert(PlayerSendTrade_Handles, { callback = callback })
end

-- 玩家装备变身戒指时调用
-- 返回 1 可保留玩家原外观
local PlayerRingEquiped_Handles = {}
function PlayerRingEquiped(aIndex)
    for i = 1, #PlayerRingEquiped_Handles do
        if PlayerRingEquiped_Handles[i].callback(aIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerRingEquiped(callback)
    table.insert(PlayerRingEquiped_Handles, { callback = callback })
end

-- 交易双方都点击确定时调用
-- 返回 1 可取消交易
local PlayerTradeOk_Handles = {}
function PlayerTradeOk(aIndex, TargetIndex)
    for i = 1, #PlayerTradeOk_Handles do
        if PlayerTradeOk_Handles[i].callback(aIndex, TargetIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerTradeOk(callback)
    table.insert(PlayerTradeOk_Handles, { callback = callback })
end

-- 玩家下线时调用
local PlayerLogout_Handles = {}
function PlayerLogout(aIndex, Name, Account)
    for i = 1, #PlayerLogout_Handles do
        PlayerLogout_Handles[i].callback(aIndex, Name, Account)
    end
end
function GameServerFunctions.PlayerLogout(callback)
    table.insert(PlayerLogout_Handles, { callback = callback })
end

-- 战盟交战期间一方得分时调用
local GuildWarProc_Handles = {}
function GuildWarProc(GuildName1, GuildPoints1, GuildName2, GuildPoints2)
    for i = 1, #GuildWarProc_Handles do
        GuildWarProc_Handles[i].callback(GuildName1, GuildPoints1, GuildName2, GuildPoints2)
    end
end
function GameServerFunctions.GuildWarProc(callback)
    table.insert(GuildWarProc_Handles, { callback = callback })
end

-- 玩家进入房间时调用
local EnterCharacter_Handles = {}
function EnterCharacter(aIndex)
    for i = 1, #EnterCharacter_Handles do
        EnterCharacter_Handles[i].callback(aIndex)
    end
end
function GameServerFunctions.EnterCharacter(callback)
    table.insert(EnterCharacter_Handles, { callback = callback })
end

-- 玩家删除角色时调用
local DeleteCharacter_Handles = {}
function DeleteCharacter(aIndex, name)
    for i = 1, #DeleteCharacter_Handles do
        DeleteCharacter_Handles[i].callback(aIndex, name)
    end
end
function GameServerFunctions.DeleteCharacter(callback)
    table.insert(DeleteCharacter_Handles, { callback = callback })
end

-- 通过 Teleport() 传送玩家时调用
local CharacterMove_Handles = {}
function CharacterMove(aIndex, map, x, y)
    for i = 1, #CharacterMove_Handles do
        if CharacterMove_Handles[i].callback(aIndex, map, x, y) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.CharacterMove(callback)
    table.insert(CharacterMove_Handles, { callback = callback })
end

-- 玩家行走时调用
local PlayerMove_Handles = {}
function PlayerMove(aIndex, map, x, y, sx, sy)
    for i = 1, #PlayerMove_Handles do
        PlayerMove_Handles[i].callback(aIndex, map, x, y, sx, sy)
    end
end
function GameServerFunctions.PlayerMove(callback)
    table.insert(PlayerMove_Handles, { callback = callback })
end

-- 玩家点击 NPC 时调用
-- 返回 1 可阻止打开 NPC 界面
local NpcTalk_Handles = {}
function NpcTalk(Npc, Player)
    for i = 1, #NpcTalk_Handles do
        if NpcTalk_Handles[i].callback(Npc, Player) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.NpcTalk(callback)
    table.insert(NpcTalk_Handles, { callback = callback })
end

-- 玩家向 NPC 出售物品时调用
local PlayerSellItem_Handles = {}
function PlayerSellItem(aIndex, Position)
    for i = 1, #PlayerSellItem_Handles do
        if PlayerSellItem_Handles[i].callback(aIndex, Position) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerSellItem(callback)
    table.insert(PlayerSellItem_Handles, { callback = callback })
end

-- ====================== 玩家从 NPC 购买物品 ======================
local PlayerBuyItem_Handles = {}

function PlayerBuyItem(aIndex, ShopIndex, Slot)
    for i = 1, #PlayerBuyItem_Handles do
        local result = PlayerBuyItem_Handles[i].callback(aIndex, ShopIndex, Slot)
        if result == 1 then
            return 1
        end
    end
    return 0
end

function GameServerFunctions.PlayerBuyItem(callback)
    table.insert(PlayerBuyItem_Handles, { callback = callback })
end

-- 玩家修理物品时调用
-- 返回 1 可阻止修理
local PlayerRepairItem_Handles = {}
function PlayerRepairItem(aIndex, Position)
    for i = 1, #PlayerRepairItem_Handles do
        if PlayerRepairItem_Handles[i].callback(aIndex, Position) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerRepairItem(callback)
    table.insert(PlayerRepairItem_Handles, { callback = callback })
end

-- 玩家尝试移动时调用
-- 返回 1 可阻止移动
local PlayerCanMove_Handles = {}
function PlayerCanMove(aIndex)
    for i = 1, #PlayerCanMove_Handles do
        if PlayerCanMove_Handles[i].callback(aIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerCanMove(callback)
    table.insert(PlayerCanMove_Handles, { callback = callback })
end

local PlayerMoveItem_Handles = {}

function PlayerMoveItem(aIndex, SourceSlot, TargetSlot, Type)
    for i = 1, #PlayerMoveItem_Handles do
        local result = PlayerMoveItem_Handles[i].callback(aIndex, SourceSlot, TargetSlot, Type)
        if result == 1 then
            return 1
        end
    end
    return 0
end

function GameServerFunctions.PlayerMoveItem(callback)
    table.insert(PlayerMoveItem_Handles, { callback = callback })
end

-- 玩家打开仓库时调用
local PlayerVaultOpen_Handles = {}
function PlayerVaultOpen(aIndex)
    for i = 1, #PlayerVaultOpen_Handles do
        PlayerVaultOpen_Handles[i].callback(aIndex)
    end
    return 0
end
function GameServerFunctions.PlayerVaultOpen(callback)
    table.insert(PlayerVaultOpen_Handles, { callback = callback })
end

-- 玩家向另一战盟宣战时调用
-- 返回 1 可阻止宣战
local DeclareWar_Handles = {}
function DeclareWar(aIndex)
    for i = 1, #DeclareWar_Handles do
        if DeclareWar_Handles[i].callback(aIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.DeclareWar(callback)
    table.insert(DeclareWar_Handles, { callback = callback })
end

-- 玩家使用宝石时调用
-- 返回 1 可阻止使用宝石
local PlayerUseItem_Handles = {}
function PlayerUseItem(aIndex, SourceSlot, TargetSlot)
    for i = 1, #PlayerUseItem_Handles do
        if PlayerUseItem_Handles[i].callback(aIndex, SourceSlot, TargetSlot) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerUseItem(callback)
    table.insert(PlayerUseItem_Handles, { callback = callback })
end

-- 玩家关闭仓库时调用
local PlayerVaultClose_Handles = {}
function PlayerVaultClose(aIndex)
    for i = 1, #PlayerVaultClose_Handles do
        PlayerVaultClose_Handles[i].callback(aIndex)
    end
    return 0
end
function GameServerFunctions.PlayerVaultClose(callback)
    table.insert(PlayerVaultClose_Handles, { callback = callback })
end

-- 玩家发送 TradeX 请求时调用
-- 返回 1 可阻止发送请求
local PlayerSendTradeX_Handles = {}
function PlayerSendTradeX(aIndex, TargetIndex)
    for i = 1, #PlayerSendTradeX_Handles do
        if PlayerSendTradeX_Handles[i].callback(aIndex, TargetIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerSendTradeX(callback)
    table.insert(PlayerSendTradeX_Handles, { callback = callback })
end

-- 使用 TradeX 的双方都点击接受时调用
-- 返回 1 可取消交易
local PlayerTradeXOk_Handles = {}
function PlayerTradeXOk(aIndex, TargetIndex)
    for i = 1, #PlayerTradeXOk_Handles do
        if PlayerTradeXOk_Handles[i].callback(aIndex, TargetIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerTradeXOk(callback)
    table.insert(PlayerTradeXOk_Handles, { callback = callback })
end

-- 玩家尝试在元素装备栏放入物品时调用
-- 返回 1 可阻止装备
local ElementSlot_Handles = {}
function CanEquipElementSlot(aIndex)
    for i = 1, #ElementSlot_Handles do
        if ElementSlot_Handles[i].callback(aIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.CanEquipElementSlot(callback)
    table.insert(ElementSlot_Handles, { callback = callback })
end

-- 玩家打开个人商店时调用
-- 返回 1 可阻止打开
local PlayerOpenShop_Handles = {}
function PlayerOpenShop(aIndex)
    for i = 1, #PlayerOpenShop_Handles do
        if PlayerOpenShop_Handles[i].callback(aIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerOpenShop(callback)
    table.insert(PlayerOpenShop_Handles, { callback = callback })
end

-- 玩家关闭个人商店时调用
-- 返回 1 可阻止关闭
local PlayerCloseShop_Handles = {}
function PlayerCloseShop(aIndex)
    for i = 1, #PlayerCloseShop_Handles do
        if PlayerCloseShop_Handles[i].callback(aIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerCloseShop(callback)
    table.insert(PlayerCloseShop_Handles, { callback = callback })
end

-- 玩家尝试装备物品时调用
-- 返回 1 可阻止装备
local PlayerCanEquipItem_Handles = {}
function PlayerCanEquipItem(aIndex, SourceSlot, TargetSlot)
    for i = 1, #PlayerCanEquipItem_Handles do
        if PlayerCanEquipItem_Handles[i].callback(aIndex, SourceSlot, TargetSlot) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerCanEquipItem(callback)
    table.insert(PlayerCanEquipItem_Handles, { callback = callback })
end

-- 来自客户端的数据包
local GameServerProtocol_Handles = {}
function GameServerProtocol(aIndex, Packet, PacketName)
	for i = 1, #GameServerProtocol_Handles do
		if GameServerProtocol_Handles[i].callback(aIndex, Packet, PacketName)
		then
			return
		end
	end

	ClearPacket(PacketName)
end

function GameServerFunctions.GameServerProtocol(callback)
	table.insert(GameServerProtocol_Handles, { callback = callback })
end

-- 在玩家登录时接收其硬件 ID
local MacAddressPlayer_Handles = {}
function MacAddressPlayer(aIndex, HWID)
    for i = 1, #MacAddressPlayer_Handles do
        MacAddressPlayer_Handles[i].callback(aIndex, HWID)
    end
end
function GameServerFunctions.MacAddressPlayer(callback)
    table.insert(MacAddressPlayer_Handles, { callback = callback })
end

-- 检测玩家是否使用芬里尔技能
-- 返回 1 可保护目标装备，避免损坏或损耗耐久度
local PlayerAttackFenrirSkill_Handles = {}
function PlayerAttackFenrirSkill(aIndex, TargetIndex)
    for i = 1, #PlayerAttackFenrirSkill_Handles do
        if PlayerAttackFenrirSkill_Handles[i].callback(aIndex, TargetIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerAttackFenrirSkill(callback)
    table.insert(PlayerAttackFenrirSkill_Handles, { callback = callback })
end

-- 玩家通过 Type 5 重生时调用
local RespawnUser_Handles = {}
function RespawnUser(aIndex)
    for i = 1, #RespawnUser_Handles do
        RespawnUser_Handles[i].callback(aIndex)
    end
end
function GameServerFunctions.RespawnUser(callback)
    table.insert(RespawnUser_Handles, { callback = callback })
end

-- 重新加载怪物时调用
local MonsterReload_Handles = {}
function MonsterReload()
    for i = 1, #MonsterReload_Handles do
        MonsterReload_Handles[i].callback()
    end
end
function GameServerFunctions.MonsterReload(callback)
    table.insert(MonsterReload_Handles, { callback = callback })
end

-- Genesis 玛雅合成
local ChaosMachineGenesis_Handles = {}
function ChaosMachineGenesisMix(aIndex)
    for i = 1, #ChaosMachineGenesis_Handles do
        ChaosMachineGenesis_Handles[i].callback(aIndex)
    end
end
function GameServerFunctions.ChaosMachineGenesisMix(callback)
    table.insert(ChaosMachineGenesis_Handles, { callback = callback })
end

-- 仅重新加载 Lua 时调用
local ReloadLuaMonster_Handles = {}
function ReloadLuaMonster()
    for i = 1, #ReloadLuaMonster_Handles do
        ReloadLuaMonster_Handles[i].callback()
    end
end
function GameServerFunctions.ReloadLuaMonster(callback)
    table.insert(ReloadLuaMonster_Handles, { callback = callback })
end

-- 玩家发出组队邀请时调用
local PlayerSendParty_Handles = {}
function PlayerSendParty(aIndex, TargetIndex)
    for i = 1, #PlayerSendParty_Handles do
        if PlayerSendParty_Handles[i].callback(aIndex, TargetIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerSendParty(callback)
    table.insert(PlayerSendParty_Handles, { callback = callback })
end

-- 血色城堡、恶魔广场、赤色要塞给玩家发奖时调用
local RewardNativeEvents_Handles = {}
function ReceiveEventReward(aIndex, EventType)
    for i = 1, #RewardNativeEvents_Handles do
        if RewardNativeEvents_Handles[i].callback(aIndex, EventType) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.ReceiveEventReward(callback)
    table.insert(RewardNativeEvents_Handles, { callback = callback })
end

-- 异步 SQL 查询
local QueryAsyncProcess_Handles = {}
function QueryAsyncProcess(queryName, identification, aIndex)
    for i = 1, #QueryAsyncProcess_Handles do
        if QueryAsyncProcess_Handles[i].callback(queryName, identification, aIndex) == 1 then
            return 1
        end
    end
    QueryAsyncDelete(identification)
end
function GameServerFunctions.QueryAsyncProcess(callback)
    table.insert(QueryAsyncProcess_Handles, { callback = callback })
end

-- 补充脚本缺少的回调

-- 玩家从地上拾取物品时调用
local PlayerPickItem_Handles = {}
function PlayerPickItem(aIndex, index)
    for i = 1, #PlayerPickItem_Handles do
        if PlayerPickItem_Handles[i].callback(aIndex, index) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerPickItem(callback)
    table.insert(PlayerPickItem_Handles, { callback = callback })
end

-- 玩家在聊天频道发言时调用
local ChatProc_Handles = {}
function ChatProc(aIndex, text)
    for i = 1, #ChatProc_Handles do
        if ChatProc_Handles[i].callback(aIndex, text) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.ChatProc(callback)
    table.insert(ChatProc_Handles, { callback = callback })
end

-- 阻止发送组队邀请（适用于单独处理此回调的服务端）
local BlockSendParty_Handles = {}
function BlockSendParty(aIndex, TargetIndex)
    for i = 1, #BlockSendParty_Handles do
        if BlockSendParty_Handles[i].callback(aIndex, TargetIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.BlockSendParty(callback)
    table.insert(BlockSendParty_Handles, { callback = callback })
end

-- 阻止接收组队邀请
local BlockRecParty_Handles = {}
function BlockRecParty(aIndex, TargetIndex)
    for i = 1, #BlockRecParty_Handles do
        if BlockRecParty_Handles[i].callback(aIndex, TargetIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.BlockRecParty(callback)
    table.insert(BlockRecParty_Handles, { callback = callback })
end

-- 检查个人商店的金额
local CheckPersonalShopValue_Handles = {}
function CheckPersonalShopValue(aIndex, ItemIndex, Coin1, Coin2, Coin3, Coin4)
    for i = 1, #CheckPersonalShopValue_Handles do
        local result = CheckPersonalShopValue_Handles[i].callback(aIndex, ItemIndex, Coin1, Coin2, Coin3, Coin4)
        if result == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.CheckPersonalShopValue(callback)
    table.insert(CheckPersonalShopValue_Handles, { callback = callback })
end

-- 扣减个人商店金额
local PersonalShopDecreaseValue_Handles = {}
function PersonalShopDecreaseValue(aIndex, Coin1, Coin2, Coin3, Coin4)
    for i = 1, #PersonalShopDecreaseValue_Handles do
        PersonalShopDecreaseValue_Handles[i].callback(aIndex, Coin1, Coin2, Coin3, Coin4)
    end
end
function GameServerFunctions.PersonalShopDecreaseValue(callback)
    table.insert(PersonalShopDecreaseValue_Handles, { callback = callback })
end

-- 增加个人商店金额
local PersonalShopAddValue_Handles = {}
function PersonalShopAddValue(aIndex, Coin1, Coin2, Coin3, Coin4)
    for i = 1, #PersonalShopAddValue_Handles do
        PersonalShopAddValue_Handles[i].callback(aIndex, Coin1, Coin2, Coin3, Coin4)
    end
end
function GameServerFunctions.PersonalShopAddValue(callback)
    table.insert(PersonalShopAddValue_Handles, { callback = callback })
end

-- 检查自定义玛雅合成栏
local CheckCustomChaosBox_Handles = {}
function CheckCustomChaosBox(aIndex)
    for i = 1, #CheckCustomChaosBox_Handles do
        CheckCustomChaosBox_Handles[i].callback(aIndex)
    end
end
function GameServerFunctions.CheckCustomChaosBox(callback)
    table.insert(CheckCustomChaosBox_Handles, { callback = callback })
end

-- 在 TradeX 中接收货币
local TradeXReceiveCoins_Handles = {}
function TradeXReceiveCoins(aIndex, type, value)
    for i = 1, #TradeXReceiveCoins_Handles do
        TradeXReceiveCoins_Handles[i].callback(aIndex, type, value)
    end
end
function GameServerFunctions.TradeXReceiveCoins(callback)
    table.insert(TradeXReceiveCoins_Handles, { callback = callback })
end

-- 打开个人商店
local PlayerOpenPersonalShop_Handles = {}
function PlayerOpenPersonalShop(aIndex)
    for i = 1, #PlayerOpenPersonalShop_Handles do
        if PlayerOpenPersonalShop_Handles[i].callback(aIndex) == 1 then
            return 1
        end
    end
    return 0
end
function GameServerFunctions.PlayerOpenPersonalShop(callback)
    table.insert(PlayerOpenPersonalShop_Handles, { callback = callback })
end

-- 处理玩家自动转生
local AutoResetPlayerProc_Handles = {}
function AutoResetPlayerProc(aIndex)
    for i = 1, #AutoResetPlayerProc_Handles do
        AutoResetPlayerProc_Handles[i].callback(aIndex)
    end
end
function GameServerFunctions.AutoResetPlayerProc(callback)
    table.insert(AutoResetPlayerProc_Handles, { callback = callback })
end

return GameServerFunctions