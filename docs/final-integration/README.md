# 玩家汉化、安吉拉与十档客户区整合交付

2026-12-09，Windows 11。发布代码固定在双亲合并提交 `0a77ebee151d98458dd9d6461c94de57ac803130`。第一亲为 `cc75894f32724411d8603b94c5dbdfbdf1c5422c`，第二亲为 `a994ad6de84f9cf3975f41a8f6a9494c23fb6220`。工作树从干净的第一亲开始。Git 自动合并源码与资源，唯一冲突为两端各自构建的 Main.exe，用合并源码的全量输出解决。相对于第二亲，Source 仅有第一亲的六个安吉拉与客户区文件差异。客户端 Data 和整个 MuServer 与第二亲的 Git 树一致。

## 正式文件与部署包

| 交付物 | 字节 | SHA-256 |
| --- | ---: | --- |
| Cliente/Main.exe，Global Release/x86 | 10,582,016 | `296780cf21dd1c1bb44329e9810bc6a1b903f9c7eec5a0b9e945cd1ec3e586bb` |
| release-files.zip，197 项 | 4,866,563 | `b758298301ab4713ba6b27ffa53a497aaa7c456e52d41dcde79c9f95bbb79607` |
| release-files.tsv，568 个去重路径，UTF-8、LF | | `6e7cbc8ee7a5cf114a3270db1547a305f3892385a641e1bfd3c68d5b5c1b004d` |

归档目录为 `G:\Game_Project\mubattle-qa-final-0ced0e19522a`。分发文件为目录中的 `release-files.zip`。客户端运行文件、操作端工具镜像和服务端待合并文件均使用仓库相对路径。部署前先在暂存目录解压并按清单核对。其他归档文件用于复核。[发布文件与逐项 SHA-256](release-files.tsv) · [157 个归档文件的 SHA-256](archive-sha256.tsv)

| 清单中的 action | 数量 | 部署时的使用方式 |
| --- | ---: | --- |
| client | 101 | 正式 Main、纹理、文字表、版本商城目录及全套 45 个发布 Lua。逐文件对照目标客户端及现场备份，保留其他本地内容。 |
| operator-lua | 90 | 操作端 MAIN_INFO 工具的 45 份明文、45 份加密副本。客户端与工具加密副本逐字节相同。 |
| server-merge | 6 | 礼品、战队、怪物名、效果名、消息。以实际服务端文件为底，对照清单所指合并版与既有注释基线逐项合入代码或文案，保留现场其他表项和活动参数。 |
| site-retain | 371 | 仓库差异的追溯清单，ZIP 排除这些现场配置、注释、SQL 或辅助文件。 |

568 项含相对第一亲的全部 520 个 Cliente/MuServer 差异，以及为形成 45 组完整 Lua 额外列入的 48 个路径。清单的 Windows 长度与 SHA-256 对应当前工作树实际文件字节；两个历史列对应 Git blob 原字节，文本检出为 CRLF 时二者可不同。操作端的既有译注基线是 `ee061126`，各端实际生效内容以现场备份为准。历史发布回执已确认选服列表、MapServerInfo 和城战服 Event 配置存在现场差异。本包也排除 MHP/MainInfo 配置、客户端自动登录配置、启动器、测试程序及数据库脚本。部署时逐文件留存现场原件及哈希，回滚使用该次现场备份，仅撤销本次写入的文件和新增项。

## 正式构建与启动

VS v143 在专用空 out、obj 目录执行 `MSBuild Source/Main/Main.sln /t:Rebuild /m:1 "/p:Configuration=Global Release" /p:Platform=x86 /p:CL_MPCount=3`，同时指定 OutDir、IntDir。耗时 55.42 秒，414 个 OBJ，0 个错误，46 条 cryptlib.lib 缺失调试符号的 LNK4099。Source 树为 `92347c8d1c0b10cb2c94456ace1e20eb3f28e670`。验证器读取 PE 机器类型 0x14C 并比对输出、Git 和 ZIP 内的 Main。

在独立客户端副本、专用 Windows 桌面和针对该副本的临时出站阻断下，两次通过原 Launcher 启动正式 Main，核对父子进程、可见窗口、文件哈希和正常退出码 0。客户区均为 1600×900。Win32 PrintWindow 未取得可辨识的正式 OpenGL 画面，留存的图像取自下列隔离回放。临时防火墙规则已移除，前后台测试均未切换输入桌面。运行前后日常 MuOnline 注册表摘要一致，最终没有遗留 Launcher 或 Main 测试进程。

## 整合版实拍与回放边界

画面由同一独立测试 Main 生成，SHA-256 为 `51a7f786000a863b698fc8c1fccdf7845f24704df72e6d3f8205f5e2493c674e`。它直接链接本次正式构建的 409/414 个目标文件，其中翼部渲染对象 New_RenderBMD.obj 的 SHA-256 为 `c8c0a450a6c3f753da2a4cc335942afdb407d539155e01b3165261141d30fa0b`。另五个对象由整合源码编译，Winmain 隔离配置与实例名额，ZzzScene 驱动场景，New_ModelBMD 观察绘制，Input 与 NewUICommon 在私有窗口重放坐标和左键状态。归档的 object-map.tsv 逐对象记录两侧身份。

| 场景 | 本次观测 |
| --- | --- |
| 安吉拉 | 仙踪林地图 3，角色 (174,123)，NPC 242 在 (173,125)。1600×900、2560×1421 各有 12 张新原帧、152 条渲染记录。每档翼部 14 次高亮恢复进入时的绑定，12 次 385、2 次 0。第 50 帧可见翼纹及选中轮廓。裁图从左至右为历史故障、已审修复、本次整合。[三版翼纹](frames/wing-comparison.png) · [本次原帧](frames/angela.png) |
| 十档按钮 | 800×600 到 2K 的十档有框窗口，每档 8 个回调。选角四键及四个窗口关闭/取消动作合计 80/80。2K 有框客户区、布局和 GL 视口均为 2560×1421，选角四键中心 Y=1315，X=49、104、2456、2511。按钮位置取自实渲染帧匹配，坐标经 Win32 转换与游戏映射，左键由测试程序重放。历史硬件输入路径的 SendInput 档案另行复验。[2K 原帧](frames/buttons-2k.png) · [80 条逐键记录](clicks.tsv) |
| 礼品守护者 | 800×600 和 1600×900 各运行 12 帧及 145 行客户端回调；同档文本日志与已审记录逐行相同。服务端夹具回放打开、校验、重复领取、领取最后一项与关闭。[领取反馈原帧](frames/gift.png) |
| 采矿、战队 | 实际发布 Lua 回放采矿 50%、蓝队占领红队据点、蓝队夺回据点。服务端测试另验证红队胜出、12 分和协议队名 Red。战队活动开关沿用本服配置。[采矿](frames/mining.png) · [占领](frames/capture.png) · [夺回](frames/recapture.png) |
| 战斗飘字 | 两档各回放 5 组受击输入，覆盖普通未命中、123 点伤害、赤色要塞护盾命中、未命中及 3250 点伤害放大。留存受击与推进 8 次后的移动帧。[受击原帧](frames/damage.png) |
| 商城目录 | 512.2011.006 三表共 20 类、130 包、649 商品，非显示列、行序及重复键检查通过。两档确认窗显示大师升级礼包、1,570 点券（C）、大师等级神圣印章及 7 天。[整包](frames/package.png) · [子商品](frames/product.png) |
| Lua 镜像 | 全部 45 个客户端发布包与工具加密副本逐字节相同。解包后 42 份与 Windows 明文原始字节相同，另外三份仅有 LF/CRLF 差异，分别为 CustomMaps.lua、CharacterHelper.lua、NewOptions.lua。统一换行后 45/45 一致。 |

正式文件验证到启动、显示窗口和正常关闭。实拍的角色、受击包、活动状态、礼品应答、商城确认均由离线夹具构造。正式服登录、物理鼠标十档、真实领取与并发、数据库写入、商城扣款及发货均待部署验收。两档本次商品与礼品实拍和父提交保存的十档商城截图可分别复查。现场部署和服务重载尚未执行。

## 重跑

在项目根目录执行。MuEx 用于核对项目已引用的中文美术。Lupa 使用既有本地安装。

```powershell
$archive='G:\Game_Project\mubattle-qa-final-0ced0e19522a'
$env:PYTHONPATH='D:/dev_tools/lua-test-python'
python -B -X utf8 docs/final-integration/verify.py $archive
python -B -X utf8 qa/player-text/verify-delivery.py G:/Game_Project/MuEx
python -B -X utf8 qa/player-text/followup/verify.py --integrated
python -B -X utf8 qa/player-text/combat-catalog/verify.py --integrated
python -B -X utf8 qa/player-text/batch-ui-test.py
python -B -X utf8 docs/reference-alignment/verify-lua-ui.py
python -B -X utf8 -c "from pathlib import Path; from lupa.luajit21 import LuaRuntime; LuaRuntime(encoding=None).execute(Path('qa/player-text/guardian-server-test.lua').read_bytes())"
python -B -X utf8 docs/config-comment-zh/lua_mirrors.py
python -B -X utf8 docs/angela-client-area/review.py 'G:\Game_Project\mubattle-qa-integrated-1163ebae-917ee3' .
```

两个玩家文本脚本的原默认值固定校验 a994ad6d 的旧 Main 哈希，在新 Main 上原样执行会触发旧哈希断言。新增显式 `--integrated` 只切换预期哈希，原默认验收保留。重跑通过 1,002 份资源哈希、36 张初批截图、39 张后续截图、49 个商城字符串、110 张战斗商城历史帧、1,413 个动态出口与 144 个转盘槽。安吉拉历史档案另通过 203 个哈希、111 条点击观测与 36 张原帧核查。

历史译注脚本的首段通过 368 文件、9,049 行；第二段限定纯注释行变更，在整合树的 NpcName_eng.txt 因已审 NPC 玩家名称变化触发断言。将同一原位核验指向独立译注提交 422ce6a2，549 条原位、1 条同目录、28 份 LuaJIT 和 23 对 Lua 5.3 镜像全部通过。整合树上另行通过 23 份当前编辑源与 46 份镜像。整段双亲差异的 `git diff --check` 报 3,455 条历史格式诊断；已逐条核对，和第二亲相对共同基线的诊断完全相同。
