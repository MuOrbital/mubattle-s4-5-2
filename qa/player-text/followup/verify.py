"""Validate the follow-up from the repository root using standard Python and git."""
import csv
import hashlib
import re
import struct
import subprocess
import sys
from pathlib import Path

QA = Path(__file__).parent

def rows(name):
    with (QA / name).open(encoding="utf-8-sig", newline="") as stream:
        return list(csv.reader(stream, delimiter="\t"))[1:]

def original(path):
    return subprocess.check_output(["git", "show", "ebb3cdd2:" + path])

def main():
    expected_release = "fc637f4661ffef892ad5ef4a0498b511bb4a6a7cf5acfcfe1a739c2a15e85033"
    if "--integrated" in sys.argv[1:]:
        expected_release = "296780cf21dd1c1bb44329e9810bc6a1b903f9c7eec5a0b9e945cd1ec3e586bb"
    exe = Path("Cliente/Main.exe").read_bytes()
    assert hashlib.sha256(exe).hexdigest() == expected_release
    assert not any(marker in exe for marker in (b"GiftGuardianFixtureLimit8306", b"GiftFixtureFrame", b"fixture.lua"))
    frames = rows("frames.tsv")
    assert len(frames) == len({r[0] for r in frames}) == 39
    for filename, width, height, digest in frames:
        image = (QA / filename).read_bytes()
        assert image.startswith(b"\x89PNG\r\n\x1a\n")
        assert struct.unpack_from(">II", image, 16) == (int(width), int(height))
        assert hashlib.sha256(image).hexdigest() == digest

    labels = rows("shop-labels.tsv")
    assert len(labels) == 49
    for filename, lineno, before, after, _ in labels:
        old_line = original(filename).splitlines()[int(lineno)-1]
        new_line = Path(filename).read_bytes().splitlines()[int(lineno)-1]
        literal = 'u8"' + ''.join(f'\\u{ord(c):04x}' if ord(c)>127 else c for c in after) + '"'
        assert old_line.replace(b'"' + before.encode("cp949") + b'"', literal.encode()) == new_line
        assert re.findall(r"%[dc]", before) == re.findall(r"%[dc]", after)
        assert after.encode() in exe

    visual = rows("visual-95.tsv")
    assert len({r[0] for r in visual}) == 95
    assert sum(r[2]=="已改实际显示" for r in visual) == 14
    assert len(rows("table-18.tsv")) == 18 and len(rows("dynamic-sites.tsv")) == 57
    before = rows("wheel-history.tsv")
    subprocess.run([sys.executable, "-B", "-X", "utf8", QA / "wheel-history.py"], check=True)
    assert rows("wheel-history.tsv") == before
    print("39 frames, 49 shop strings, 95 resources, 18 table decisions, 57 dynamic sites and the release executable verified.")

if __name__ == "__main__":
    main()
