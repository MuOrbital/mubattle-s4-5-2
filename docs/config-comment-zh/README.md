# 第四赛季配置与脚本汉化

已部署基线为 `678dbf15`。首轮交付 `ee061126` 核查了 18,792 个跟踪路径的类型，其中 526 个候选文件分布在 35 个目录组。首轮原位翻译 9,049 行。本轮逐文件核查原来仅有对照的 550 行，549 行现可直接在原文件中阅读，1 行由原脚本首行指向同目录中文说明。独立文档分支累计原位 **9,598 行，涉及 405 个文件**。

[目录、数量、示例和优先级](directories.csv) · [首轮原位行号](lines.csv) · [本轮 38 文件处置及编码](inline-files.csv) · [本轮逐行译文及中文位置](companion.csv) · [234 行保留项和 1 行待核](retained.csv)

## 550 行在原文件中的位置

| 原文件 | 原位 | 就近 | 阅读位置和验证 |
| --- | ---: | ---: | --- |
| 四份 Visual C++ 项目 README | 106 | 0 | 原 ReadMe.txt，保留文件名、工具属性、示例及 32×32 / 16×16 图标尺寸 |
| 服务端 EventItemBagManager.txt | 132 | 0 | 源表表头、每条记录的尾注，剥除注释后所有字节相同 |
| 客户端 NpcName_eng.txt、Text.txt | 97 | 0 | 96 条怪物历史备注和 1 条列头，保留生效的原始编号和文本字节 |
| 服务端 Lua | 29 | 1 | 逐文件检查词法内容及 LuaJIT 字节码；唯一就近条目为 Schedule.lua 标题 |
| 客户端 Lua 编辑源 | 181 | 0 | 23 个明文源，含礼品守护者目录 75 行；离线生成两套镜像，按原文件的打包换行逐字节回读 |
| MHPServer.ini | 1 | 0 | 第 23 行独立分号注释说明配置值中的 Vazio，原赋值在下一行 |
| 两个历史验证脚本 | 3 | 0 | 原行上的 Python 说明，基线与改后 AST 相同 |

### 编码与剩余项

- `NpcName_eng.txt` 的生效名称原为 UTF-8，韩文注释原为 CP949。逐条读韩文，只替换注释。采矿配置中的西文注释原为 Windows-1252，玩家文本已经是 UTF-8；保留玩家文本字节，并将旧字框的字符按 UTF-8 重写。
- 掉落包管理器、CharFullConfigs.lua、ChangeClass.lua 和 Sobre.lua 的 Windows-1252 非 ASCII 字节全部位于被翻译的注释中。原文件内中文使用无 BOM 的 UTF-8。四份原本只含 ASCII 的 README 同样以无 BOM 的 UTF-8 写入中文。各文件保留原有行尾格式。
- **原文件以外仍有 1 行已译说明。** `Schedule.lua:1` 的标题为“调度系统，作者 OgocX”。第 16 行包含 Windows-1252 编码的葡语运行时异常消息。原脚本沿用该代码页，首行给出同目录文件名。[调度系统中文说明](../../MuServer/Data/Scripts/LuaSystem/Schedule.zh-CN.md)
- **待译 1 行。** `MuServer/Data/Shop/010 - Elf Lala.txt:24` 保留 `Ag`。全分支 Git 历史追至初始提交 `d182362b`，原行就只有这两个字母。当前仓库另两家商店有相同的 14/40 商品，均无备注。核查 MuOnline 普通服及攻城服的同源商店表，也没有该编号与该缩写的对应注释。当前物品表为“大生命圣水”，初始表为 `Large Complex Potion`；两者确认了商品身份，均未解释缩写。[商店原行](../../MuServer/Data/Shop/010%20-%20Elf%20Lala.txt#L24)

### 客户端与玩家文案整合

玩家文案提交 `821fc399` 与注释分支同时修改礼品守护者的界面脚本及它的两份镜像。以玩家提交的最终源为底，按注释文字重新应用 72 行，保留其有效代码、文本和新流程。“首页与兑换码”区域标题随玩家分支删除的代码块移除。用 LuaJIT 2.1 和 Lua 5.3 各自编译，合并源分别与玩家源的剥离调试信息字节码相等。普通文档分支在固定基线上仍含完整的 73 条界面注释。

23 份客户端编辑源对应 46 个镜像。`CustomMaps.lua` 的原包为 LF，其余 22 份原包为 CRLF。镜像重建使用仓库已有打包参数。合并后在仓库根目录可只为修改过的脚本重建镜像。

```powershell
python -B docs/config-comment-zh/lua_mirrors.py --write 'Manager/Guardiao/Interface/Guardiao de Brindes.lua'
python -B docs/config-comment-zh/lua_mirrors.py
```

## 离线复核

下列命令在独立文档分支运行。Python 环境须安装带 LuaJIT 2.1 与 Lua 5.3 的 Lupa。

```powershell
python -B docs/config-comment-zh/verify.py
python -B docs/config-comment-zh/lua_mirrors.py
python -B docs/reference-alignment/verify-lua-ui.py
git diff --check ee061126..HEAD
```

首轮复核覆盖 294 个文本表、57 份 Lua、15 份 INI 类配置、2 份 SQL。本轮重新核验 550 条来源，28 份 Lua 与基线逐份对比有效代码和 LuaJIT 字节码；23 份客户端脚本的发布镜像额外通过 Lua 5.3 等效编译。Windows `GetPrivateProfileSectionA` 对本轮 MHP 全部配置节返回相同的键值字节。原有活动界面用例回放 13 个标签和 144 个转盘槽。验证均在独立工作树离线执行。
