local C = { WHITE  = 0, BLUE   = 1, RED    = 2, YELLOW = 3, GREEN  = 4, PURPLE = 5, ORANGE = 6, }

function StartLoadNewOptions()
  for cat = 0, 5 do
    for id = 0, 512 do
      local Katana = GET_ITEM_MODEL(cat, id)
      NewOptionItem(Katana, 10, "攻击成功率 增加 +1%", "幸运一击伤害 增加 +1%", 1, 1, true, true)
      NewOptionItem(Katana, 11, "攻击成功率 增加 +2%", "幸运一击伤害 增加 +2%", 2, 2, true, true)
      NewOptionItem(Katana, 12, "攻击成功率 增加 +3%", "幸运一击伤害 增加 +3%", 4, 4, true, true)
      NewOptionItem(Katana, 13, "攻击成功率 增加 +4%", "幸运一击伤害 增加 +4%", 6, 6, true, true)
    end
  end
  
  for cat = 6, 11 do
    for id = 0, 512 do
      local Katana = GET_ITEM_MODEL(cat, id)
      NewOptionItem(Katana, 10, "最大生命值 增加 +100", "最大魔法值 增加 +100", 1, 1, true, true)
      NewOptionItem(Katana, 11, "最大生命值 增加 +150", "最大魔法值 增加 +150", 2, 2, true, true)
      NewOptionItem(Katana, 12, "最大生命值 增加 +450", "最大魔法值 增加 +450", 4, 4, true, true)
      NewOptionItem(Katana, 13, "最大生命值 增加 +700", "最大魔法值 增加 +700", 6, 6, true, true)
    end
   end
  
  for cat = 12, 12 do
    for id = 36, 40 do
      local Katana = GET_ITEM_MODEL(cat, id)
      NewOptionItem(Katana, 10, "最大生命值 增加 +100", "攻击成功率 增加 +1%", 1, 1, true, true)
      NewOptionItem(Katana, 11, "最大生命值 增加 +150", "攻击成功率 增加 +2%", 2, 2, true, true)
      NewOptionItem(Katana, 12, "最大生命值 增加 +450", "攻击成功率 增加 +3%", 4, 4, true, true)
      NewOptionItem(Katana, 13, "最大生命值 增加 +700", "攻击成功率 增加 +4%", 6, 6, true, true)
    end
  end
  
  for cat = 12, 12 do
    for id = 43, 43 do
      local Katana = GET_ITEM_MODEL(cat, id)
      NewOptionItem(Katana, 10, "最大生命值 增加 +100", "攻击成功率 增加 +1%", 1, 1, true, true)
      NewOptionItem(Katana, 11, "最大生命值 增加 +150", "攻击成功率 增加 +2%", 2, 2, true, true)
      NewOptionItem(Katana, 12, "最大生命值 增加 +450", "攻击成功率 增加 +3%", 4, 4, true, true)
      NewOptionItem(Katana, 13, "最大生命值 增加 +700", "攻击成功率 增加 +4%", 6, 6, true, true)
    end
  end
end
