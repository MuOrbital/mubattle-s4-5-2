-----------------------------------------
	-- 脚本：无限药水
	-- 作者：Pedro Borges
	-- Skype:		live:ppborges93
	-- WhatsApp:	+55 51 99507-8287
-----------------------------------------

-- true 启用系统，false 关闭系统
PotionInfinita_Ativado = true

PotionInfinita_Index = GET_ITEM(14,40)	-- 在背包中检查并补充的药水

-- 启用无限药水功能所需的物品
-- 物品在 item.txt 中的组号
-- 物品在 item.txt 中的编号
-- 物品使用的装备栏位（戒指须添加两次，每个戒指栏各一次）
PotionInfinita_Itens = {
{Grupo = 12, Id = 36, Slot = 7}, --神骑士（BM）三代翅膀
{Grupo = 12, Id = 37, Slot = 7}, --魔导师（SM）三代翅膀
{Grupo = 12, Id = 38, Slot = 7}, --弓箭手（ELF）三代翅膀
{Grupo = 12, Id = 39, Slot = 7}, --魔剑士（MG）三代翅膀
{Grupo = 12, Id = 40, Slot = 7}, --圣导师（DL）三代披风
{Grupo = 12, Id = 43, Slot = 7}, --召唤师（SUM）三代翅膀
}