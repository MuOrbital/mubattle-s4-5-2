-- Only loaded in this independent QA instance.
local tag = "[MineQA42] "
local write = function(s) LogAdd(tag .. s, 0) end
local allocate, place, initialize, remove = AddMonster, SetPositionMonster, SetMonster, gObjDel
local reward = ItemSerialCreateComplete
local owner, indices, allocations, deletions, rewards
local function summary(label)
    local n, online = 0, 0
    for k in pairs(MiningStone.NPC) do n = n + 1 end
    for k in pairs(indices) do if User.new(k):getConnected() ~= 0 then online = online + 1 end end
    write(string.format("%s tracked=%d allocated=%d online=%d deleted=%d rewardCalls=%d",label,n,allocations,online,deletions,rewards))
end
local probe = false
function AddMonster(map)
    local i=allocate(map)
    if probe and i >= 0 then indices[i]=true; allocations=allocations+1 end
    return i
end
function SetPositionMonster(i,map)
    if probe then SetMapMonster(i,map,132,125); return end
    return place(i,map)
end
function SetMonster(i,cl)
    local result=initialize(i,cl)
    if probe then
        local m=User.new(i)
        write(string.format("init index=%d class=%d returned=%s name=[%s] HP=%d",i,cl,tostring(result),m:getName(),m:getLife()))
    end
    return result
end
function gObjDel(i)
    if indices and indices[i] then deletions=deletions+1 end
    return remove(i)
end
function ItemSerialCreateComplete(i,...)
    if i==owner then rewards=rewards+1; write("award "..rewards.." "..tostring(select(4,...))) end
    return reward(i,...)
end
local function spawn(class)
    MiningStone_Config.MonsterClass=class
    indices={};allocations=0;deletions=0;rewards=0
    probe=true; MiningStone.Start(); probe=false
    summary("spawn")
end
MiningStone_Config.Maps={[0]="勇者大陆"}; MiningStone_Config.StonesPerMap=1
local class=MiningStone_Config.MonsterClass
Timer.TimeOut(5,function()
    spawn(class)
    MiningStone.End()
    summary("end")
    spawn(997)
    summary("invalid")
    MiningStone.End()
    MiningStone_Config.MonsterClass=class
end)
local function prepare(i)
    local p=User.new(i)
    if p:getName()~="MineProbe" or owner==i then return end
    owner=i
    Timer.TimeOut(3,function()
        spawn(class)
        write("ordinary player entered")
    end)
end
GameServerFunctions.CharacterSet(prepare)
GameServerFunctions.PlayerLogout(function(i) if i==owner then summary("logout"); owner=nil; MiningStone.End() end end)
