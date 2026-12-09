"""从仓库根目录运行；使用带 lupa.luajit21 的 Python。仅解析与编译，无游戏启动。"""
import codecs
import csv
import re
import subprocess
from collections import Counter
from configparser import ConfigParser
from pathlib import Path

from lupa.luajit21 import LuaRuntime


FIRST_REVIEW = "ee06112633c0d2f88eb45e549980db8dad8ed4b0"
BASE = "678dbf15d43600224f6b3bf501af220a95bf7585"
HERE = Path(__file__).resolve().parent
LUA_TOKEN = re.compile(
    rb'''(?P<string>"(?:\\[\s\S]|[^"\\])*"|'(?:\\[\s\S]|[^'\\])*')'''
    rb'''|(?P<comment>--\[(?P<comment_eq>=*)\[[\s\S]*?\](?P=comment_eq)\]|--[^\r\n]*)'''
    rb'''|(?P<long>\[(?P<string_eq>=*)\[[\s\S]*?\](?P=string_eq)\])'''
)
TABLE_TOKEN = re.compile(rb'"[^"]*"|//|^[ \t]*[;#]')


def lua_code(blob):
    def discard_comment(match):
        if match.group("comment") is None:
            return match[0]
        return b" " + b"\n" * match[0].count(b"\n")
    return LUA_TOKEN.sub(discard_comment, blob)


def config_line(line, kind):
    if kind == "ini":
        return b";" if line.lstrip().startswith(b";") else line
    if kind == "sql":
        return b"--" if line.lstrip().startswith(b"--") else line
    for marker in TABLE_TOKEN.finditer(line):
        if not marker[0].startswith(b'"'):
            return line[:marker.start()] + marker[0]
    return line


def ini_values(blob):
    config = ConfigParser(interpolation=None, strict=False, allow_no_value=True)
    config.optionxform = str
    config.read_string(blob.decode("utf-8-sig"))
    return {section: dict(config.items(section)) for section in config.sections()}


def expand_ranges(spec):
    result = []
    for part in spec.split(","):
        a, _, b = part.partition("-")
        result.extend(range(int(a), int(b or a) + 1))
    return result


def git_blobs(revisions):
    data = subprocess.check_output(
        ["git", "cat-file", "--batch"], input=("\n".join(revisions) + "\n").encode()
    )
    offset = 0
    for revision in revisions:
        end = data.index(b"\n", offset)
        header = data[offset:end].split()
        if len(header) != 3 or header[1] != b"blob":
            raise ValueError(revision)
        start = end + 1
        offset = start + int(header[2]) + 1
        yield data[start:offset - 1]


def main():
    with (HERE / "lines.csv").open(encoding="utf-8-sig", newline="") as stream:
        ledger = list(csv.DictReader(stream))
    names = [r["文件"] for r in ledger]
    changed = subprocess.check_output(
        ["git", "diff", "--name-only", "-z", BASE, FIRST_REVIEW]
    ).decode().split("\0")
    actual = {p for p in changed if p and not p.startswith("docs/config-comment-zh/")}
    if actual != set(names):
        raise ValueError(f"清单与提交差异不符：{actual.symmetric_difference(names)}")
    revisions = [ref + ":" + name for name in names for ref in (BASE, FIRST_REVIEW)]
    blobs = git_blobs(revisions)
    lua = LuaRuntime(encoding=None)
    compile_lua = lua.eval(b'function(s) local f,e=loadstring(s,"@audit"); '
                           b'assert(f,e); return string.dump(f,"ds") end')
    totals = Counter()
    for row in ledger:
        path = row["文件"]
        old, new = next(blobs), next(blobs)
        before, after = old.split(b"\n"), new.split(b"\n")
        if len(before) != len(after):
            raise ValueError(f"{path} 总行数发生变化")
        line_numbers = [n for n, (a, b) in enumerate(zip(before, after), 1) if a != b]
        if line_numbers != expand_ranges(row["基线行号"]):
            raise ValueError(f"{path} 行号与清单不符")
        if old.startswith(codecs.BOM_UTF8) != new.startswith(codecs.BOM_UTF8):
            raise ValueError(f"{path} BOM 变化")
        if [v.endswith(b"\r") for v in before] != [v.endswith(b"\r") for v in after]:
            raise ValueError(f"{path} 换行发生变化")
        new.decode("utf-8")
        if path.endswith(".lua"):
            a, b = old.removeprefix(codecs.BOM_UTF8), new.removeprefix(codecs.BOM_UTF8)
            if lua_code(a) != lua_code(b) or compile_lua(a) != compile_lua(b):
                raise ValueError(f"{path} 的 Lua 代码或字节码变化")
            totals["lua"] += 1
        else:
            is_ini = path.endswith(".ini") or "/GameServerInfo - " in path
            kind = "ini" if is_ini else "sql" if path.endswith(".sql") else "table"
            for n in line_numbers:
                if config_line(before[n-1], kind) != config_line(after[n-1], kind):
                    raise ValueError(f"{path} 第 {n} 行的有效数据发生变化")
            if is_ini and ini_values(old) != ini_values(new):
                raise ValueError(f"{path} 的 INI 解析值发生变化")
            totals[kind] += 1
    print(f"{len(ledger)} files, {sum(int(r['行数']) for r in ledger)} lines; {dict(totals)}")


if __name__ == "__main__":
    main()
    from verify_inline import verify
    verify(lua_code, config_line, ini_values)
