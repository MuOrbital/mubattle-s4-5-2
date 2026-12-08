"""离线回读两份客户端 Lua 镜像；整合两个分支的明文后可用 --write 同步指定文件。"""
import argparse
import csv
import re
import subprocess
from pathlib import Path


PARENT = "ee06112633c0d2f88eb45e549980db8dad8ed4b0"
SOURCES = Path("MuServer/Tools/MAIN_INFO/LuaScripts/Decrypted")
MIRROR = SOURCES.parent / "Encrypted"
CLIENT = Path("Cliente/Data/Lua")
HERE = Path(__file__).resolve().parent


def read_blob(ref, path):
    return subprocess.check_output(["git", "cat-file", "blob", f"{ref}:{path.as_posix()}"])


class ScriptCodec:
    def __init__(self):
        header = Path("Source/Main/source/LuaDecrypt.h").read_bytes()
        def constant(name):
            match = re.search(name + rb"\[\d+\]\s*=\s*\{([^}]+)", header)
            return bytes(int(s, 16) for s in re.findall(rb"0x[0-9a-fA-F]+", match[1]))
        self.prefix = constant(b"gFileProtectLuaHeader")
        self.mask = constant(b"gFileProtectLuaXorTable")
        config = (SOURCES.parent.parent / "MainInfo.ini").read_bytes()
        code = re.search(rb'(?mi)^PrivateCode\s*=\s*([^;\r\n]+)', config)[1].strip().strip(b'"')
        self.offset = bytes(self.mask[c % len(self.mask)] for c in code)

    def encode(self, source):
        payload = bytes(((c ^ self.mask[i % len(self.mask)]) + self.offset[i % len(self.offset)]) & 255
                        for i, c in enumerate(source))
        return self.prefix + payload

    def decode(self, blob):
        if not blob.startswith(self.prefix):
            raise ValueError("脚本包头不匹配")
        return bytes(((c - self.offset[i % len(self.offset)]) & 255) ^ self.mask[i % len(self.mask)]
                     for i, c in enumerate(blob[len(self.prefix):]))

    def packed_source(self, relative, text):
        # 基线的编辑源在 Git 中为 LF。包中换行按该文件现有发布格式保留。
        historical = self.decode(read_blob(PARENT, CLIENT / relative))
        old_text = read_blob(PARENT, SOURCES / relative)
        if historical.replace(b"\r\n", b"\n") != old_text.replace(b"\r\n", b"\n"):
            raise ValueError(f"基线明文与发布包不符：{relative}")
        source = text.replace(b"\r\n", b"\n")
        if b"\r\n" in historical:
            if historical.count(b"\r\n") != historical.count(b"\n"):
                raise ValueError(f"基线包使用混合换行：{relative}")
            source = source.replace(b"\n", b"\r\n")
        return source


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write", action="store_true", help="用当前工作树的合并明文重建两个镜像")
    parser.add_argument("paths", nargs="*", help="相对于 Decrypted 的 Lua 路径")
    args = parser.parse_args()
    if args.write and not args.paths:
        parser.error("--write 需要指定相对 Lua 路径")
    if args.paths:
        relatives = [Path(name) for name in args.paths]
    else:
        with (HERE / "inline-files.csv").open(encoding="utf-8", newline="") as file:
            relatives = [Path(row["原文件"]).relative_to(SOURCES) for row in csv.DictReader(file)
                         if "/Decrypted/" in row["原文件"]]
    codec = ScriptCodec()
    for relative in relatives:
        if relative.is_absolute() or ".." in relative.parts or relative.suffix != ".lua":
            raise ValueError(f"需要 Decrypted 下的相对 Lua 文件名：{relative}")
        source = codec.packed_source(relative, (SOURCES / relative).read_bytes())
        packed = codec.encode(source)
        if codec.decode(packed) != source:
            raise ValueError(f"重建后回读失败：{relative}")
        for root in (MIRROR, CLIENT):
            path = root / relative
            if args.write:
                path.write_bytes(packed)
            if path.read_bytes() != packed:
                raise ValueError(f"镜像与当前明文不符：{path}")
    print(f"{len(relatives)} 份源，{2 * len(relatives)} 份镜像验证通过")


if __name__ == "__main__":
    main()
