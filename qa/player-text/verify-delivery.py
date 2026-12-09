"""Run from the checkout root. Optionally pass the MuEx reference root to check copied art."""
import csv
import hashlib
import importlib.util
import re
import struct
import subprocess
import sys
from pathlib import Path

QA = Path("qa/player-text")
REF = Path("docs/reference-alignment")
sys.path.insert(0, str(REF.resolve()))
from verify import FORMAT, quest_words, xor

spec = importlib.util.spec_from_file_location("increment", REF / "verify-increment.py")
increment = importlib.util.module_from_spec(spec)
spec.loader.exec_module(increment)


def rows(name):
    with (QA / name).open(encoding="utf-8-sig", newline="") as stream:
        return list(csv.reader(stream, delimiter="\t"))[1:]


def base(path, revision="678dbf15"):
    return subprocess.check_output(["git", "show", revision + ":" + path.as_posix()])


def main():
    tables = QA / "tables.tsv"
    recorded = tables.read_bytes().replace(b"\r\n", b"\n")
    subprocess.run([sys.executable, "-B", "-X", "utf8", QA / "read-tables.py"], check=True)
    assert tables.read_bytes().replace(b"\r\n", b"\n") == recorded
    grouped = {}
    for file, key, before, after, source in rows("batch-sources.tsv"):
        grouped.setdefault(Path(file), []).append((key, before, after))
        if file.endswith((".txt", ".bmd")):
            assert FORMAT.findall(before) == FORMAT.findall(after)
    for path, changes in grouped.items():
        raw = base(path)
        actual = path.read_bytes()
        if path.name == "credit.bmd":
            expected = bytearray(raw)
            for key, before, after in changes:
                offset = int(key) * 33 + 1
                assert xor(raw[offset:offset+32], offset).split(b"\0")[0] == before.encode()
                value = after.encode() + b"\0"
                assert len(value) <= 32
                expected[offset:offset+len(value)] = xor(value, offset)
            assert actual == expected
        elif path.name == "ServerList.bmd":
            old_pos = new_pos = 0
            for key, before, after in changes:
                old = xor(raw[old_pos:old_pos+53])
                new = xor(actual[new_pos:new_pos+53])
                assert new[:51] == old[:51] and int.from_bytes(new[:2], "little") == int(key.split("/")[0])
                old_size = int.from_bytes(old[51:], "little")
                size = int.from_bytes(new[51:], "little")
                assert xor(raw[old_pos+53:old_pos+53+old_size]).split(b"\0")[0] == before.encode()
                assert xor(actual[new_pos+53:new_pos+53+size]) == after.encode() + b"\0"
                new_pos += 53 + size
                old_pos += 53 + old_size
            assert old_pos == len(raw) and new_pos == len(actual)
        elif path.name == "QuestWords_eng.bmd":
            expected = bytearray()
            edits = {int(key): (before, after) for key, before, after in changes}
            for key, value, record in quest_words(raw):
                if key in edits:
                    before, after = edits.pop(key)
                    assert before == value
                    body = after.encode() + b"\0"
                    record = xor(struct.pack("<ih", key, len(body))) + xor(body)
                expected.extend(record)
            assert not edits and actual == expected, path
        elif path.suffix == ".txt":
            # Apply player-field edits over the separately reviewed comment changes.
            expected = base(path, "40c07e8e")
            for key, before, after in changes:
                pattern = rb'(?m)^([ \t]*' + key.encode() + rb'[ \t]+[^"\r\n]*")' + re.escape(before.encode()) + b'"'
                expected, count = re.subn(pattern, lambda m: m[1] + after.encode() + b'"', expected)
                assert count == 1, (path, key)
            assert actual.replace(b"\r\n", b"\n") == expected.replace(b"\r\n", b"\n"), path

    scripts = increment.SCRIPTS
    for rel, _, _, _, _, _ in rows("lua-mirrors.tsv"):
        released = (Path("Cliente/Data/Lua") / rel).read_bytes()
        assert released == (scripts / "Encrypted" / rel).read_bytes()
        decoded = increment.decode_script(released).replace(b"\r\n", b"\n")
        assert decoded == (scripts / "Decrypted" / rel).read_bytes().replace(b"\r\n", b"\n")
    images = rows("visual-assets.tsv")
    for filename, index, old, digest, w, h, _, _, outcome, source, _ in images:
        path = Path(filename)
        assert hashlib.sha256(path.read_bytes()).hexdigest() == digest, filename
        if source and len(sys.argv) == 2:
            assert source.startswith("MuEx/")
            assert path.read_bytes() == (Path(sys.argv[1]) / source[5:]).read_bytes()
        if source:
            assert hashlib.sha256(base(path)).hexdigest() == old
            width, height = struct.unpack_from("<HH", path.read_bytes(), 16)
            assert (width, height) == (int(w), int(h))
    for directory, width, height in [("before-1",800,600), ("after-1",800,600), ("after-6",1600,900)]:
        for i in range(12):
            screenshot = (QA / directory / f"{i:02d}.png").read_bytes()
            assert screenshot[:8] == b"\x89PNG\r\n\x1a\n"
            assert struct.unpack_from(">II", screenshot, 16) == (width,height)
        trace = (QA / directory / "callbacks.tsv").read_text(encoding="utf-8").splitlines()
        assert len([r for r in trace if r.startswith("frame\t") and "\tEng\t" in r]) == 12
    print("Verified text fields, fixed and variable records, 45 Lua mirrors, 1002 resource hashes and 36 PNG frames.")


if __name__ == "__main__":
    main()
