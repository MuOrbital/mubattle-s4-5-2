"""在项目根目录运行。可选参数是 MuOnline 与 MuEx 的目录。"""
import argparse
import csv
import hashlib
import re
import shlex
import struct
import subprocess
import sys
from pathlib import Path

BASE = "efae6415"
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
CLASSES = ("魔法师", "剑士", "弓箭手", "魔剑士", "圣导师", "召唤师")
FIELDS = dict(zip(("DW", "DK", "FE", "MG", "DL", "SU"), CLASSES))


def git(*args):
    return subprocess.check_output(["git", *map(str, args)], cwd=ROOT)


def before(path):
    return git("show", f"{BASE}:{path}")


def read_tsv(name):
    with (HERE / name).open(encoding="utf-8", newline="") as file:
        return list(csv.DictReader(file, delimiter="\t"))


def move_text(data):
    return [shlex.split(line) for line in data.decode("utf8").splitlines()
            if re.match(r"^\s*\d", line)]


def move_bmd(data, encoding):
    count, = struct.unpack_from("<I", data)
    end = 4 + 84 * count
    if encoding == "gbk":
        padding = data[end:]
        assert len(padding) % 84 == 0
        assert all(c == (252, 207, 171)[i % 3] for i, c in enumerate(padding))
    else:
        assert end == len(data)
    records = {}
    for pos in range(4, end, 84):
        row = bytes(c ^ (252, 207, 171)[i % 3] for i, c in enumerate(data[pos:pos + 84]))
        index, name, alias, level, maximum, fee, gate = struct.unpack("<i32s32s4i", row)
        assert index not in records
        records[index] = (name.split(b"\0")[0].decode(encoding), alias.split(b"\0")[0],
                          level, maximum, fee, gate)
    return records


def verify_moves(muonline, muex):
    path = "MuServer/Data/Move/Move.txt"
    old, new = move_text(before(path)), move_text((ROOT / path).read_bytes())
    path = "Cliente/Data/Local/Eng/movereq_eng.bmd"
    previous = move_bmd(before(path), "utf8")
    client = move_bmd((ROOT / path).read_bytes(), "utf8")
    assert len(old) == len(new) == 37 and len(client) == 35
    gates = {int(row[0]) for row in move_text((ROOT / "MuServer/Data/Move/Gate.txt").read_bytes())}
    ref_server = {}
    if muonline:
        for line in (muonline / "Data/lang/kor/movereq(kor).txt").read_text("gbk").splitlines():
            if re.match(r"^(?://)?\s*\d", line):
                i, name, _, _, _, _, gate = shlex.split(line.removeprefix("//"))[:7]
                ref_server[int(i), int(gate)] = name
    ref_client = move_bmd((muex / "Data/Local/movereq.bmd").read_bytes(), "gbk") if muex else {}
    names, aliases = set(), set()
    missing = []
    for old_row, row in zip(old, new, strict=True):
        index, name, alias, *numbers = row
        assert [index, alias, *numbers] == old_row
        i, gate = int(index), int(numbers[-1])
        assert set(name) - set("0123456789") and len(name.encode()) < 32 and len(alias.encode()) < 32
        assert name not in names and alias.lower() not in aliases
        names.add(name)
        aliases.add(alias.lower())
        if muonline:
            assert ref_server[i, gate] == name
        if muex and i != 26:
            assert (ref_client[i][0], ref_client[i][-1]) == (name, gate)
        if i in client:
            assert client[i][0] == name and client[i][-1] == gate and gate in gates
            assert client[i][2:] == previous[i][2:]
            assert client[i][1] == (b"SwampofCalmness" if i == 33 else previous[i][1])
        else:
            missing.append((i, gate))
            assert gate not in gates
    assert missing == [(46, 335), (47, 344)]
    assert client[43][1] == b"Elbeland 3"
    return len(new), len(client)


def verify_headers(manifest):
    headers = re.compile(r"^/+.*\bDW[ |\t]+DK[ |\t]+FE\b.*$", re.MULTILINE)
    files = lines = 0
    for row in manifest:
        if not int(row["职业表头数"]):
            continue
        path = row["路径"]
        old = before(path).decode("utf8").splitlines()
        new = (ROOT / path).read_text("utf8").splitlines()
        assert len(old) == len(new)
        n = 0
        for a, b in zip(old, new):
            if headers.match(a):
                assert re.sub(r"\b(DW|DK|FE|MG|DL|SU)\b", lambda m: FIELDS[m[0]], a) == b
                n += 1
            elif path.endswith("/CustomArena.txt"):
                assert a.replace('"Custom Arena"', '"自定义竞技场"').rstrip() == b.rstrip()
            else:
                assert a == b
        assert n == int(row["职业表头数"])
        files += 1
        lines += n
    assert (files, lines) == (124, 147)
    return files, lines


def verify_runtime_data():
    text = (ROOT / "Cliente/Data/Local/Text.txt").read_text("utf8")
    for index, name in zip((20, 21, 22, 23, 24, 1687), CLASSES):
        assert re.search(rf'^{index}\s+"{name}"$', text, re.MULTILINE)
    sys.path.insert(0, str(ROOT / "docs/config-comment-zh"))
    from lua_mirrors import ScriptCodec
    codec = ScriptCodec()
    plain = ROOT / "MuServer/Tools/MAIN_INFO/LuaScripts/Decrypted"
    for filename in ["Manager/Interfaces/TimerEvents.lua", "ItemManager/Descriptions.lua"]:
        path = Path(filename)
        packed = (ROOT / "Cliente/Data/Lua" / path).read_bytes()
        assert packed == (plain.parent / "Encrypted" / path).read_bytes()
        assert codec.decode(packed).splitlines() == (plain / path).read_bytes().splitlines()
    from lupa.luajit21 import LuaRuntime
    lua = LuaRuntime(encoding=None)
    for row in read_tsv("files.tsv"):
        path = row["路径"]
        if path.endswith(".lua") and (path.startswith("MuServer/Data/") or "/Decrypted/" in path):
            lua.eval(b"function(s) assert(loadstring(s)) end")((ROOT / path).read_bytes())
    script_root = ROOT / "MuServer/Data/Scripts"
    lua.execute((script_root / "Events/Configs/MuFCConfig.lua").read_bytes())
    game = (script_root / "Events/Systems/MuFC.lua").read_bytes()
    lua.execute(game[:game.index(b"function MuFC.GetEventData")] + b"\nclassName = MuFC.GetClassName")
    for i, cls in enumerate(CLASSES):
        assert lua.globals().className(i).decode() == cls
    timer = (plain / "Manager/Interfaces/TimerEvents.lua").read_bytes()
    lua.execute(b"Keys={H=72}\n" + timer[:timer.index(b"TimerEvents = {}")])
    for i in range(1, 14):
        event = lua.globals().TIMER_EVENTS_INFO[i]
        assert event[b"eventNameEng"] == event[b"eventNameSpn"] == event[b"eventNamePor"]
        assert re.search(r"[\u4e00-\u9fff]", event[b"eventNameEng"].decode())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--muonline", type=Path)
    parser.add_argument("--muex", type=Path)
    args = parser.parse_args()
    manifest = read_tsv("files.tsv")
    for row in manifest:
        path = row["路径"]
        assert git("rev-parse", f"{BASE}:{path}").decode().strip() == row["基线blob"]
        assert git("hash-object", "--path", path, path).decode().strip() == row["交付blob"], path
    moves, menu = verify_moves(args.muonline, args.muex)
    files, lines = verify_headers(manifest)
    verify_runtime_data()
    for row in read_tsv("evidence.tsv"):
        assert hashlib.sha256((HERE / row["文件"]).read_bytes()).hexdigest() == row["SHA256"]
    print(f"{len(manifest)} 个代码与运行文件；{moves} 条传送；{menu} 条菜单；{files} 份职业表头、{lines} 行；Lua 和实拍摘要通过")


if __name__ == "__main__":
    main()