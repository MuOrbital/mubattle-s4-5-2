"""对照首次交付的 550 行清单验证此次原位翻译与发布镜像。"""
import ast
import csv
import io
from collections import defaultdict
from pathlib import Path

from lupa.luajit21 import LuaRuntime
from lupa.lua53 import LuaRuntime as Lua53

from lua_mirrors import CLIENT, MIRROR, PARENT, SOURCES, ScriptCodec, read_blob


def csv_rows(blob):
    return list(csv.DictReader(io.StringIO(blob.decode("utf-8-sig"))))


def verify(get_code, config_line, ini_values, tip="HEAD"):
    catalog = Path("docs/config-comment-zh/companion.csv")
    rows = csv_rows(read_blob(tip, catalog))
    old_rows = csv_rows(read_blob(PARENT, catalog))
    keys = [(r["原文件"], int(r["基线行号"])) for r in rows]
    assert keys == [(r["原文件"], int(r["基线行号"])) for r in old_rows]
    assert len(set(keys)) == 550
    sources = defaultdict(list)
    for row in rows:
        sources[Path(row["原文件"])].append(row)
    assert len(sources) == 38
    codec = ScriptCodec()
    compile_jit = LuaRuntime(encoding=None).eval(
        b'function(s) return string.dump(assert(loadstring(s,"@audit")),"ds") end'
    )
    compile_53 = Lua53(encoding=None).eval(
        b'function(s) return string.dump(assert(load(s,"@audit")),true) end'
    )
    counts = defaultdict(int)
    sidecar = Path("MuServer/Data/Scripts/LuaSystem/Schedule.zh-CN.md")
    for path, group in sources.items():
        old, new = (read_blob(ref, path) for ref in (PARENT, tip))
        name = path.name
        before, after = old.split(b"\n"), new.split(b"\n")
        positions = {int(r["基线行号"]) for r in group}
        extra = set()
        if name == "MHPServer.ini":
            # 中文在配置值前单占一行，余下记录及行尾逐字节一致。
            assert after[22].startswith(b";") and after[:22] + after[23:] == before
            assert ini_values(old) == ini_values(new)
        else:
            assert len(before) == len(after)
            assert [x.endswith(b"\r") for x in before] == [x.endswith(b"\r") for x in after]
            diffs = {i for i, (a, b) in enumerate(zip(before, after), 1) if a != b}
            if name == "MiningStone_Config.lua":
                extra = diffs - positions
                for i in extra:
                    assert before[i-1].decode("cp1252") == after[i-1].decode("utf8")
            assert diffs == positions | extra, path
        if name == "Schedule.lua":
            assert b"Schedule.zh-CN.md" in after[0]
            assert b"OgocX" in read_blob(tip, sidecar)
            assert before[1:] == after[1:]
            counts["同目录"] += 1
        else:
            new.decode("utf8")
            for row in group:
                n = int(row["基线行号"]) - 1
                expected = row["中文说明"].encode()
                assert expected in after[n], (path, n+1)
            counts["原位"] += len(group)
        if path.suffix == ".lua":
            assert get_code(old) == get_code(new), path
            assert compile_jit(old) == compile_jit(new), path
            counts["LuaJIT"] += 1
            if path.is_relative_to(SOURCES):
                relative = path.relative_to(SOURCES)
                prepared = codec.packed_source(relative, new)
                blob = read_blob(tip, MIRROR / relative)
                assert blob == read_blob(tip, CLIENT / relative)
                assert prepared == codec.decode(blob)
                assert compile_53(old) == compile_53(codec.decode(blob)), path
                counts["Lua 5.3 / 双镜像"] += 1
        elif path.suffix == ".py":
            assert ast.dump(ast.parse(old)) == ast.dump(ast.parse(new))
        elif path.suffix == ".txt" and name != "ReadMe.txt":
            assert [config_line(line, "table") for line in before] == [
                config_line(line, "table") for line in after
            ], path
    assert counts["原位"] == 549 and counts["同目录"] == 1
    print(dict(counts))
