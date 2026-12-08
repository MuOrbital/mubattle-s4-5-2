# 第四赛季配置与脚本注释汉化

基线为 `678dbf15d43600224f6b3bf501af220a95bf7585`。本次核查 18,792 个跟踪路径的类型，按 35 个目录或文件组检查了 526 个文档、配置、脚本及相关候选文件。在 368 个原文件内翻译 9,049 行，在对照表中为另外 38 个文件提供 550 行中文说明。234 行为应保留的示例、指令、缩写、署名和历史证据，1 行备注的含义待核实。行数按文件和基线物理行号去重。

## 查阅与整合

| 文件 | 用途 |
| --- | --- |
| [目录级清单](directories.csv) | 各目录核查文件数、原位文件数、原位行、对照行、保留行、待核行、代表内容和优先级 |
| [修改行清单](lines.csv) | 列出每个生产文件改动的基线行号，包含同行尾注。可用这些行号整合玩家文案分支 |
| [中文对照](companion.csv) | 通过原文件和行号查阅旧编码、历史原件、客户端打包源以及礼品守护者的说明 |
| [保留与待核清单](retained.csv) | 每行保留的理由。唯一待核项在精灵安吉拉商店配置 |
| [复核脚本](verify.py) | 从 Git 提取基线和本分支的对象，比较生产文件与行号清单、有效内容和编译结果 |

P1 优先覆盖管理命令、服务器开关、计费和活动时间等容易配错的说明。P2 涵盖刷怪、掉落、任务、商店等数据表中的表头和行尾备注。P3 记录已核查、没有本轮可译正文的区域。项目根 README、既有技术报告和玩家可见帮助的归属也已核查。

| 部位 | 原位行 | 对照行 | 可核对的用例 |
| --- | ---: | ---: | --- |
| 普通服及攻城服 GameServer | 300 | 0 | 两套配置的命令大小写、合成、职业倍率 |
| 服务端 Lua | 549 | 30 | 货币转账、采矿、活动报名、交易和组队回调 |
| MAIN_INFO 客户端 Lua 源 | 0 | 181 | 界面配置、披风参数和礼品守护者的窗口注释 |
| 刷怪与怪物 AI | 5,825 | 0 | 文件内的怪物名称、位置、范围及朝向 |
| 物品与掉落包子目录 | 1,611 | 0 | 七类掉落包表头、物品掉落条件和交易标志 |
| 服务端 Data 根目录 | 84 | 132 | 命令配置、地图编号、掉落包说明、商店管理 |
| 客户端 Data | 0 | 97 | 旧韩文怪物表注释和文本表表头 |
| MAIN_INFO 主配置及更新界面 | 100 | 0 | cPanel 更新、颜色、提示条数和结束符 |

## 前后对照

| 基线位置 | 原注释 | 译文 |
| --- | --- | --- |
| `MuServer/GameServer/DATA/GameServerInfo - Common.dat:175` | `If > 0 enable the system` | 大于 0 时启用此系统 |
| `MuServer/Data/Scripts/Commands/Configs/TranferCoinConfig.lua:5` | `Comando /transferir <value> <coin> <NickDestinatario> Ex: /transferir 10 Golds Admin` | 命令 `/transferir <value> <coin> <NickDestinatario>`，例如 `/transferir 10 Golds Admin` |
| `MuServer/Tools/MAIN_INFO/UpdateColors.txt:48` | `Mantenha tips antes da primeira dica e finalize com end.` | 在第一条提示之前保留 `tips`，并以 `end` 收尾。 |
| `Cliente/Data/Local/Eng/NpcName_eng.txt:432` | 신규 이벤트맵 1 (레벨 220~270) | 新活动地图 1（220～270 级），见中文对照 |
| `MuServer/Data/Scripts/Configs/Systems/LuckyWheel.lua` | `Prêmio já no DB: entrega sem cobrar de novo` | 奖励已存入数据库时直接发放，避免重复扣款 |

## 编码、原件与玩家文案边界

- 基线中的 UTF-8 文件沿用 UTF-8。原本仅含 ASCII 的配置加注中文时使用无 BOM 的 UTF-8，所有生效的 ASCII 字节均保留。逐行核对 BOM、换行符和行序。英文名对照主要取自初始版本与当前物品、技能、怪物表的共同编号。少数有歧义的怪物别名保留英文括注。
- 550 行对照包含旧编码怪物表及文本表 97 行、掉落包管理器 132 行、旧编码服务端 Lua 30 行、客户端 Lua 181 行、配置字面值 1 行、历史验证脚本 3 行和四份项目 README 的 106 行正文。旧怪物表的韩文注释按 CP949 解码，同一文件中的中文怪物数据使用 UTF-8。反作弊配置的 `MemoryAddress8 = //Vazio` 属于 INI 的赋值，中文释义只放入对照。
- 客户端 Lua 编辑源、加密副本和发布包在仓库已有明文一致性检查。其 181 行译文均供对照，其中 75 行位于礼品守护者目录。玩家所见的对话、游戏帮助、按钮、语言表和运行字符串归玩家文案分支。本分支与玩家文案代理已直接交换文件边界。
- 根 README 和现有报告正文已为中文。四份 Visual C++ AppWizard README 的原件及文件名完整保留，项目专有构建说明已逐行提供中文对照，`Cliente/Data/Object1/Leia-Me.txt` 为外部地图素材作者的署名说明。第三方依赖、许可证、模型美术、已编译文件、运行日志、历史备份、参考表、验证截图和历史证据保留原件。C/C++、C# 中的一般实现注释及玩家可见的字符串属于本次计数之外的源码范围。
- `MuServer/Data/Shop/010 - Elf Lala.txt:24` 的旧备注仅有 `Ag`。物品组 14、编号 40 在当前物品表中为「大生命圣水」，历史英文表为 `Large Complex Potion`。两者能确认商品，却不足以还原作者写下缩写的本意，因此计入待核 1 行。表头中的职业、协议和数据库标识（例如 `DW`、`AL0`、`DFLevel`）保留原标记。

## 离线验证

在仓库根目录检出本分支，以安装了 Lupa 并含 LuaJIT 2.1 的 Python 执行。

```powershell
python docs/config-comment-zh/verify.py
python -B docs/reference-alignment/verify-lua-ui.py
git diff --check 678dbf15..HEAD
```

复核脚本验证了 294 个文本表、57 份服务端 Lua、15 份 INI 类配置和 2 份 SQL。Lua 注释以外的词法内容和剥离调试信息的确定性字节码均与基线一致。表内去除注释后的有效数据逐字节相同。另使用 Windows `GetPrivateProfileSectionA` 读取了 15 份配置，基线与译后返回的 2,446 条键值记录相同。既有离线界面验证通过了 13 个活动标签与 144 个转盘槽。服务端启动和日常客户端实机测试均在此次离线验证范围之外。
