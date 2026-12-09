OpenFolder("Definitions")

--[[
    关闭卓越和套装装备的发光效果。
    关闭卓越和套装装备的发光效果。
]]--
DISABLE_EXCELLENT_ITEMS = {
    { ItemIndex = GET_ITEM_MODEL(0, 511) },
}

function StartLoadDisableExcellent()

    for i = 1, #DISABLE_EXCELLENT_ITEMS do
        SetDisableExcellent(DISABLE_EXCELLENT_ITEMS[i].ItemIndex)
    end

end

StartLoadDisableExcellent()