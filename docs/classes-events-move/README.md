# 传送、职业与活动名称核验

2026-12-09，在独立工作树 `wansandgg-jpg/localize-classes-events-move` 基于 `efae6415` 完成。151 个运行文件与源码的逐项清单包含前后 Git blob、实际 Windows 检出 SHA-256、现场补译交集及应用粒度。[文件清单](files.tsv)

## 传送

按本服编号及传送门对照 MuOnline 的 `Data/lang/kor/movereq(kor).txt` 和 MuEx 的 `Data/Local/movereq.bmd`。37 行服务端名称全部改为中文，最大 16 个 UTF-8 字节，名称和别名各有 32 字节含结束符。MuOnline 的 26/118 是注释行，本服有启用记录，采用「狼魂要塞」。客户端 35 行有效记录的主名原已中文。其余两行是卡伦特1、卡伦特2，本服 Gate.txt 缺少 335、344，菜单也没有这两行。卡伦特可解析中文与旧名，现有地图配置无法完成落点。[37 项逐行核对](moves.tsv)

服务端 `CommandManager.txt` 第 0 号命令是 `/move`。CommandMove 经 GetInfoByName 同时接受 UTF-8 中文名与大小写不敏感的旧别名。旧格式配置依旧可读。客户端原先用西文代码页识别中文「/移动」，现从宽字符输入识别，并将地图名转换为 UTF-8 与 BMD 的主名和副名匹配。菜单及已匹配的「/移动」仍发送 0x8E/02 的原编号，未在菜单中的合法旧名交给服务端 /move。修正了 33 号安宁池误用 Elbeland3 的历史副名，Elbeland3 依服务端记录归 43 号幻术园3。原有 43 号副名「Elbeland 3」仍可在客户端匹配。CustomMove 与 vkMove 的自定义命令和 GM 传送使用自己的坐标/命令表。

客户端与服务端有数条既有条件差异。例如 26 号在客户端显示最低 380 级、25,000 金币，服务端为 10 级、0 金币。28、29、30 等级或费用也有差异。逐项表同时列出两端数据。本次按原配置保留收费、等级、重置、门、打开条件与列表顺序。[移动列表首屏](move-first.png) · [列表末屏](move-last.png)

## 职业

在掉落包找到 115 个带竖线表头的文件。继续按空格、制表符、大小写、单个缩写、职业英文全名、脚本字符串及 C++ 渲染入口检查，在 Item、Skill、Quest、QuestWorld、CustomArena 又找到 9 份文件。共 124 份文件、147 行表头。验证器逐行核对六列的顺序及数据行。CustomArena 的第 0 号活动另有中文名称修改。[文件清单](files.tsv)

按照 ChangeClassConfig 的六个基础职业依次使用魔法师、剑士、弓箭手、魔剑士、圣导师、召唤师。ChangeClass.lua 对应的数据库职业常量、六条 Lua 快捷命令和 /classe 的 dw、dk、elf、mg、dl、su 参数保留。消息 22 补回可直接输入的 elf。更正剑士转职通知、角色奖励和药水注释、竞技场报名的职业资格。客户端 GetCharacterClassText 读取 Text.txt 的 20、21、22、23、24、1687，用于角色属性、排名、角色气泡和幻影寺院结果。本次仅更正基础职业 1687。二、三转继续取各自的文字 ID。[角色面板实拍](character.png)

BotBuffer 的 36 个增益机器人都有对象名，载入时把 UTF-8 转成角色协议的 CP936，保留可容纳的旧 CP936 输入。三种名称「增益魔导师」「增益神骑士」「增益弓箭手」各 10 个协议字节，后有结束符。按原名称 SM、BM、ELF 及本服职业显示表确定职业用语，原件中这些机器人配置的外观职业号重复使用 16、17、18，原对象编号、外观和技能均保留。隔离进程逐个读回并用 CP936 解码比对。

## 活动入口与例外

| 入口或数据 | 检查与结果 |
|---|---|
| H 键时间表及 13 个排期 ID | TimerEvents.Protocol → ProcessTimerEvent → RenderText。1–4 为血色城堡、恶魔广场、赤色要塞、幻影寺院。5–13 为骷髅王入侵、红龙入侵、黄金军团入侵、白巫师入侵、新年活动、兔子入侵、夏日活动、圣诞活动、矿石采集。Por、Spn 原有的外语标题与名称已同步到本服中文。服务器发包数量 13，客户端按实际收到数量翻页。 |
| 活动入场和排名 | 客户端 EventEntryLevel、CustomRanking、主程序活动结果页和两端 CustomEventLevel 通过编号处理资格和排名。BLOOD_CASTLE 等 Lua 表键、协议名、分级区间继续用于逻辑。 |
| 入侵面板、仪表盘、公告 | InvasionManager.dat 的 0–7 号名称均已有中文。主、城战服仪表盘的 14 个槽位按现有编号读配置名。客户端未配置名称的回退改为「自定义入侵」。保留配置中「白色魔法师」等场景用语及中文界面历史称呼。Message 192、194、2010、2012 纠正骷髅王和黄金部队的明显误译。原始日志中的 CastleSiege、MapServerMng、SQL 表名等仍为运维检索标识。 |
| 原生固定活动和商人 | BloodCastle、ChaosCastle、DevilSquare、IllusionTemple 四个副本，CastleDeep、攻城、狼魂、坎特鲁、冰霜、帝国守护军、DoubleGoer、奖励、流浪商人摩斯均核对过 Event 文件入口和主/城战服 Event 配置节。更正消息 3、7、16、18–20、179、180、182、208、209。活动表、开关、技能、AI 单元与地形资源名称依原引用。 |
| 每日竞技场与自定义竞技场 | MuFC 的七个排期按约束 CLASS=0–5 或 -1 展示，六个固定职业场次从 vs 改为「对决」。报名失败、排程通知、胜负公告及缺少场次记录时的回退均取中文。CustomArena 规则名进入开赛、结束公告以及服务端仪表盘。 |
| 脚本活动 | 对照 Events 下十组配置/系统脚本。通用报名、捉迷藏、极速活动、抓人、生存、俄罗斯轮盘、采矿、战队的玩家消息已有中文。冰风谷攻城的六处葡萄牙语运行消息已改为本服中文。WarTeam 的 Red/Blue、数据库名、注册回调、葡文斜线指令和 MiningStone 的取证日志格式均保留。 |
| 活动物品说明 | 翻译 14/511 疯狂 NPC 宝箱及活动来源、掉落说明。Ruined Green 是原文装备系列名，未找到同服可配对的中文条目，保留名称。客户端两份有改动的 Lua 均已重建工具加密及客户端镜像，并回读。 |
| 其他资源 | EventItemBag 与 MonsterSetBase 的英文文件名是服务端路径。MonsterAIElement/Unit 的 Imperial Guardian 等名称是 AI 调试标签。NpcName_eng 中被注释的旧 NPC 344 名 Summoner 与玩家职业无关。 |

[活动时间表第一页](events-first.png) · [第二页矿石采集](events-last.png)

## 构建与回归

在新建的独立 out、obj 中用 VS v143 构建 Main 的 Global Release/x86、GameServer 的 Release_EX505/Win32 和 Release_EX505CS/Win32。三份提交的 EXE 已比对正式构建输出。构建日志有既有的库符号及运行库链接警告。

隔离服务端直接链接正式对象，以单独的 WinMain 提供测试角色和配置文件。实际执行 CMemScript、CMove、CCommandManager、CGTeleportMoveRecv、CGate 与 gObjMoveGate。私有副本加载本服地形，未启动联网服务或数据库。旧格式读取通过，37 个配置编号及 74 次新旧名称查询通过。三次传送使用同一测试角色，初始 12,000 金币。[实际坐标、费用与机器人回读](server-observed.tsv)

| 输入 | 目标 | 扣费后余额 |
|---|---|---:|
| /move 勇者大陆 | 地图 0 | 10,000 |
| /move dEvIaS | 地图 2 冰风谷 | 8,000 |
| 菜单请求编号 3 | 地图 3 仙踪林 | 6,000 |

客户端用单独的 Win32 桌面、实例名额、注册表路径、Launcher 及客户端副本进行回放。测试 Main 重编 Winmain、ZzzScene 两个对象，链接其余 412 个正式对象。角色与时间表应答由夹具提供，窗口按正常游戏渲染代码绘制。五张 1600×900 OpenGL 原帧和夹具保存在 `G:\Game_Project\mubattle-qa-localization-task_0dbc0d5b7f9d`，仓库留存原像素裁图和 SHA-256。三个服务端到达记录与客户端实拍来自各自的隔离进程。尚未在联机客户端用物理输入重跑，也未改动事项 33 的采矿现场。[实拍摘要](evidence.tsv)

在项目根目录复查。

```powershell
$env:PYTHONPATH='D:/dev_tools/lua-test-python'
python -B -X utf8 docs/classes-events-move/verify.py --muonline G:/Game_Project/MuOnline --muex G:/Game_Project/MuEx
python -B -X utf8 docs/config-comment-zh/lua_mirrors.py Manager/Interfaces/TimerEvents.lua ItemManager/Descriptions.lua
git diff --check efae6415 HEAD
```

## 现场合入与回滚

`git merge-base --is-ancestor 422ce6a2 efae6415` 通过。从现场补译归档 92 个仓库路径、99 个目标中找到本次相交 8 路。Text.txt 与两组三方 Lua 属于原事项 29 发布，ChangeClass.lua 是原计划保留后单补。逐行对照现场 550 行定位表，相交四份明文中 1、3、8、5 条旧补译均仍可读取，共 17 条。对照的是既有现场交接归档，本次没有重新采集生产主机哈希。

发布时按文件清单从实际运行副本提取前镜像和 SHA-256。将 Move.txt 与两份服务端程序配套切换，按编号保留现场费用、等级、门与开关。职列表头、机器人、公告及脚本以现场文件为底只合入对应字段。客户端更新 Main、BMD、Text 条目和两组 Lua 镜像。现场独有的列表、MapServerInfo、城战日历、数据库、采矿开关或坐标无需随本提交投放。回滚服务端程序时先恢复与旧读取器匹配的单名称 Move.txt；各目标恢复该次发布前的实际副本。仓库回滚边界为本提交相对 `efae6415` 的差异，发布窗口和联机验收交协调器安排。
