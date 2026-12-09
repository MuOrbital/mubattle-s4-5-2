"""Verify the archived evidence with: python review.py <archive> [<git checkout>]"""
import csv
import hashlib
import json
from pathlib import Path
import subprocess
import sys

root = Path(sys.argv[1])
with (root / "sha256.csv").open(encoding="utf-8-sig") as stream:
    files = list(csv.DictReader(stream))
for item in files:
    with (root / item["file"]).open("rb") as stream:
        actual = hashlib.file_digest(stream, "sha256").hexdigest()
    assert actual == item["sha256"], item["file"]

sizes = [(800,600),(1024,768),(1280,960),(1366,768),(1440,900),(1600,900),
         (1680,1050),(1910,970),(1920,1080),(2560,1421)]
with (root / "clicks.csv").open(encoding="utf-8-sig") as stream:
    clicks = list(csv.DictReader(stream))
for index, (width,height) in enumerate(sizes, 1):
    mode = [r for r in clicks if r["case"] == f"after-{index}-bordered"]
    assert len(mode) == 8 and all(r["result"] == "True" for r in mode)
    assert all((int(r["width"]), int(r["height"]), int(r["vw"]), int(r["vh"])) ==
               (width, height, width, height) for r in mode)
for case in {r["case"] for r in clicks}:
    source = json.loads((root / "runs" / case / "clicks.json").read_text())
    rows = [r for r in clicks if r["case"] == case]
    assert len(rows) == len(source)
    for row, original in zip(rows, source):
        assert row["label"] == original["label"] and int(row["x"]) == original["x"]
        assert int(row["y"]) == original["y"] and row["result"] == str(original["result"])
assert sum(r["result"] == "True" for r in clicks) == 107
assert sum(r["result"] == "False" and r["case"] == "before-10-bordered" for r in clicks) == 4
assert {int(r["height"]) for r in clicks if r["case"] == "after-10-resize"} == {903,1013,1421}
assert {int(r["y"]) for r in clicks if r["case"] == "after-10-borderless" and
        r["label"] in {"create","menu","enter","delete"}} == {1333}
reg = (root / "noria" / "before-6" / "reg.tsv").read_bytes()
for case, width, height in [("before-6",1600,900), ("after-6",1600,900), ("after-10",2560,1421)]:
    folder = root / "noria" / case
    assert (folder / "reg.tsv").read_bytes() == reg
    states = [r.split("\t") for r in reg.decode().splitlines()]
    wings = [r for r in states if r[1:4] == ["983","1","64"]]
    assert len(states) == 152 and len(wings) == 14 and all(r[5] == r[6] for r in wings)
    assert len((folder / "size.tsv").read_text().splitlines()) == 12
    for line in (folder / "size.tsv").read_text().splitlines():
        assert list(map(int, line.split()[1:])) == [width,height,0,0,width,height]
    assert len(list(folder.glob("*.png"))) == 12

with (root / "object-map.csv").open(encoding="utf-8-sig") as stream:
    objects = list(csv.DictReader(stream))
assert len(objects) == 414
assert {r["object"].lower() for r in objects if r["sameFile"] == "False"} == {
    "zzzscene.obj", "winmain.obj", "new_modelbmd.obj"}
wing_object = next(r for r in objects if r["object"].lower() == "new_renderbmd.obj")
assert wing_object["formal"] == wing_object["fixture"] == hashlib.sha256(
    (root / "formal" / "New_RenderBMD.obj").read_bytes()).hexdigest()
for case in ["before-6", "after-6", "after-10"]:
    variant = case.split("-")[0]
    binary = root / "fixture" / variant / "Main.exe"
    assert hashlib.sha256(binary.read_bytes()).hexdigest() == (
        root / "noria" / case / "exe.sha256").read_text().strip()
release = root / "formal" / "Main.exe"
expected = "11162b560d3d44c3cdd40d1052fbd263d74abb14ecb2cf86fcb07459d13fa2ac"
assert hashlib.sha256(release.read_bytes()).hexdigest() == expected
assert json.loads((root / "release-smoke.json").read_text())["sha256"] == expected
if len(sys.argv) > 2:
    checkout = sys.argv[2]
    def git(*args):
        return subprocess.check_output(["git", "-C", checkout, *args])
    assert git("show", "1163ebae:Cliente/Main.exe") == release.read_bytes()
    assert git("diff", "--name-only", "c7477c9b","f28f5a9a","--","Source").decode().splitlines() == ["Source/Main/source/New_RenderBMD.cpp"]
    assert git("diff", "c1f33660", "f28f5a9a", "--", "Source/Main/source/New_RenderBMD.cpp") == b""
print(f"Verified {len(files)} hashes, 111 click observations, 36 Noria captures and the release executable.")
