# 战斗飘字、商城目录与动态文字验收

本批以 `c6fb8539` 为基线。独立 Launcher 在专用 Windows 桌面启动测试客户端。测试程序使用单独配置和 OpenGL 帧缓冲。原图保存完整视口，合成对照图只裁取有关区域。[800×600 前后对照](comparison.png) · [逐帧尺寸、非背景范围和 SHA-256](frames.tsv) · [回放入口](CombatFixture.inc)

## 战斗飘字

测试向 `TranslateProtocol(PACKET_ATTACK)` 提供五个构造的受击包。客户端依次执行 `ReceiveAttackDamage`、`CreatePoint` 和 `RenderPoints`。第二张图推进八次 `MovePoints`。图中从左到右与下表一致。[受击帧](after-1/impact.png) · [移动帧](after-1/moving.png) · [分派结果与缩放](after-1/replay.tsv)

| 地图 | 生命伤害 | 护盾伤害 | 屏幕显示 |
| --- | ---: | ---: | --- |
| 勇者大陆 | 0 | 0 | 未命中 |
| 勇者大陆 | 123 | 0 | 123 |
| 赤色要塞 | 0 | 12 | 红色命中 |
| 赤色要塞 | 0 | 0 | 未命中 |
| 赤色要塞 | 3250 | 0 | 金色放大命中 |

MuEx 的 `hit.OZT` 和本版原图逐字节一致。MuEx 的 `FontTest.OZT` 尺寸与本版不同。本批只改本版图块，验收逐行对比纹理头、尾和图块以外的像素。800×600 的数字 123 在前后受击帧中像素一致。五个输入覆盖这两种地图的所列情况，线上角色走位、其他伤害类型及完整淡出过程尚未回放。

## 商城目录与确认窗

两个 GameServer 的 `GameServerInfo - Common.dat` 提供版本三元组 512、2011、6。客户端 `CInGameShopSystem::ScriptDownload` 通过 `CListManager::LoadScriptList(false)` 优先读取本地完整版本目录，缺文件时才下载。来源为 `image.webzen.com/Global/Payment/ProductTransfer/512.2011.006/`。本服交易定义来自 `MuServer/Data/CashShop/CashShopPackage.txt` 和 `CashShopProduct.txt`。MuOnline 的 `Data/CashShop/CashShopList.txt` 使用物品代码、属性和模型布局字段。交付的三个 IBS 文件保留此客户端要求的记录顺序、重复键、金额、物品编号、日期和其他非显示列。[中文目录](../../../Cliente/Data/InGameShopScript/512.2011.006) · [服务端与目录逐键差异](catalog-differences.tsv)

| Webzen 文件 | 记录 | 取得的原文件 SHA-256 |
| --- | ---: | --- |
| IBSCategory.txt | 20 | `7ee36e0184938772203aec8d5b0eb2628c5c9629e2a674d18389b01667ac26f2` |
| IBSPackage.txt | 130 | `26e9a8b192b1389b9960e8ee2f72fd9bc7bcd54b03bec1e5230b82030a5edc00` |
| IBSProduct.txt | 649 | `194ce904a2502a34eca6d9dc37787f21a089fbb54a52404f9caf24d7b0f01147` |

基线画面使用 Webzen 原始目录，交付画面使用本地中文目录。包 145 在实际购买确认窗显示“大师升级礼包”“1,570 点券（C）”和“7 天”。子商品 95、价格编号 153 的确认窗显示“大师等级神圣印章*”、价格 700 和“7 天”。测试止于确认窗绘制。线上可售状态、扣款、入库及发货均未验证。[整包](after-1/package.png) · [子商品](after-1/product.png)

- 共有键中，5 个包、4 个商品键的本服配置与发行目录有差异。135–138 的本服物品依次为 7337、7259、6754、6753。显示名改为“积分商品7337”“召唤师角色卡”“圣导师角色卡片”“魔剑士角色卡片”。7337 缺本服正式名称，保留可追溯的编号。旧卷轴图标与期限继续来自发行目录，差异帧从实际目录属性读取四个名称及 136 号说明。[差异字段画面](after-1/catalog-conflicts.png)
- 包 143 的本服首件为 95，发行目录首件为 94，已按本服更正礼包说明。包 187 在类别 13 和 27 重复，客户端与服务端均先匹配第一条。
- 16 个包及 144 个商品键仅见于本服，缺少对应发行目录行。另有 3 个商品键仅见于发行目录，含两个 `testddd` 和一个 `Test_GB`。这些条目的可售状态及专名均待确认。

## 动态出口与剩余清单

1,413 行与上一批扣除已核实 57 项后的冻结位置逐项对应。每行列出源文件、冻结行、交付行、调用名、文字类别、显示参数及写入依据。141 处涉及玩家输入或名称，77 处为数字或时间，290 处来自含中文的表项，291 处是声明或绘制转发。另有 28 处通用文本缓冲、34 处窗口调用参数、22 处公告调用模板等，最终文字依赖具体传入值。[1,413 处逐项清单](dynamic-1413.tsv)

| 项目 | 本次核查与尚待验证的边界 |
| --- | --- |
| 固定外文 | 43 处资源加载错误窗改用宽字符中文并保留文件路径。登录账号复用文本 450。旧版音乐音量沿用新版同一设置的译名。队伍悬停生命百分比、幸运道具菜单源文、编辑器笔刷及签到月份后备文字已处理。幸运道具菜单受编译开关控制，笔刷仅在调试编辑器显示，错误窗与无月份名称的签到分支未逐个造错截图。 |
| 七个字段 | 四条 QuestWords 的怪物、物品或 NPC 已用 MuOnline 第 19、20 组任务脚本、MuEx 对白和本版表交叉核实。19 组阶段 127–134 要求 20 只裂角狼和一把远古之杖，等级、追加参数均为 0。20 组阶段 12 和 26 对应怪物 271/272 与 486/487。Text 544 缺同区服标识，883 缺同活动正式名称，1274 缺完整原文。[七项依据](fields-7.tsv) |
| 转盘 | 8、9、12 号盘分别有 12、12、2 格预览与实际奖品分歧。保留两端数据，重算 12 个盘的 144 个菜单槽。线上抽奖和领取未执行。[26 格逐槽记录](../followup/wheel-history.tsv) |
| 图字 | 前批另外 79 项含 64 个未映射地名、12 个入口未确认的候选、2 个仅注册的旧取消键和 1 个由服务端关闭的面板。[前批逐项入口](../followup/visual-95.tsv) |

## 十档画面与发布副本

每组有 10 张原尺寸帧。基线留存 1 组，交付版覆盖设置中的 10 档，共 110 张。档位依次为 800×600、1024×768、1280×960、1366×768、1440×900、1600×900、1680×1050、1910×970、1920×1080 和 2560×1440。战斗两帧、商城两次确认、商城差异字段、登录标签、快捷键帮助第一页、任务四段、旧版选项和队伍悬停生命值均已逐档输出。旧版选项面板按像素定位，十档均占 213×348 像素，高分辨率下占屏比例更小。[基线](before-1) · [第 1 档](after-1) · [第 10 档](after-10)

任务回放用 `QuestProgress` 的三个阶段取到真实 `QuestWords` 记录，再按 `DivideStringByPixel` 和实际字库绘制。独立测试版用了构造战斗包、悬停目标和独立的字段展示面板。商城确认、登录控件、选项、帮助和队伍悬停走各自原有绘制函数。回放覆盖上述文字和排版，未完成线上任务或整场多人战斗。[任务图](after-1/quests.png) · [旧版选项](after-1/options.png) · [队伍悬停](after-1/party.png)

正式 Win32 Global Release 的 `Source/Main/Global Release/Main.exe` 和交付的 `Cliente/Main.exe` SHA-256 均为 `fc637f4661ffef892ad5ef4a0498b511bb4a6a7cf5acfcfe1a739c2a15e85033`。截图使用独立测试构建。链接器提示 cryptlib 缺少调试符号。仓内另一份 `MuServer/Tools/MAIN_INFO/Main.exe` 是基线已有的工具目录副本，SHA-256 为 `75b1da3edef767232d5f70e1add20cbbc73aade7f8703d10d5496a8220748679`。签到 Lua 的客户端发布文件及打包目录的加密副本字节一致，45 对发布镜像通过解包核对。

在仓库根目录运行下列验收。脚本分别核对资源和双镜像，复算旧批次证据与转盘，检查本批纹理、商城字段、截图与发布程序。

```powershell
python -B -X utf8 qa/player-text/verify-delivery.py G:/Game_Project/MuEx
python -B -X utf8 qa/player-text/followup/verify.py
python -B -X utf8 qa/player-text/combat-catalog/verify.py
git diff --check
```
