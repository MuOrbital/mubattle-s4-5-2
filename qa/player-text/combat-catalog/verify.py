"""Run from the repository root. The checks use Git, Python and Pillow."""
import csv
import hashlib
import sys
import struct
import subprocess
from pathlib import Path

from PIL import Image, ImageChops

QA = Path(__file__).parent
CLIENT = Path("Cliente")
MODES = [(800, 600), (1024, 768), (1280, 960), (1366, 768), (1440, 900),
         (1600, 900), (1680, 1050), (1910, 970), (1920, 1080), (2560, 1440)]


def rows(path):
    with path.open(encoding="utf-8-sig", newline="") as stream:
        return list(csv.reader(stream, delimiter="\t"))[1:]


def initial(path):
    return subprocess.check_output(["git", "show", "c6fb8539:" + path.as_posix()])


def digest(data):
    return hashlib.sha256(data).hexdigest()


def check_catalog():
    # Digests of all original non-display fields, including row order and duplicate keys.
    for name, count, columns, expected in (
        ("Category", 20, {1}, "eb95967ce3a798b7b0b80bf82c80b429d2845f6dc8cc92f7a58bb1e755767496"),
        ("Package", 130, {3, 6, 14, 15}, "8f0e558ac186613f7028c8fcdf7796344d71f332cbdc1bb941b400b1309d15cd"),
        ("Product", 649, {1, 2, 4}, "3b0ab2c4b55a091f49e5ecd8fdfcb76ed99c864ab0bd232b1db06b8c4ae07bbd"),
    ):
        path = CLIENT / "Data/InGameShopScript/512.2011.006" / f"IBS{name}.txt"
        lines = path.read_bytes().splitlines()
        assert len(lines) == count and max(map(len, lines)) < 1023
        fields = [line.split(b"@") for line in lines]
        capacities = {"Category": {1: 128}, "Package": {3: 512, 6: 2048, 14: 256, 15: 64},
                      "Product": {1: 128, 2: 128, 4: 64}}[name]
        for record in fields:
            for column in columns:
                assert len(record[column]) < capacities[column]
                record[column].decode("utf-8")
        numeric = b"\n".join(b"@".join(v for i, v in enumerate(row) if i not in columns)
                             for row in fields)
        assert digest(numeric) == expected, name
        conflict_names = ["积分商品7337", "召唤师角色卡", "圣导师角色卡片", "魔剑士角色卡片"]
        for index, title in enumerate(conflict_names):
            if name == "Package":
                match = [r for r in fields if int(r[2]) == 135 + index]
                assert match and all(r[3].decode() == title for r in match)
            if name == "Product":
                match = [r for r in fields if int(r[0]) == 83 + index and int(r[6]) == 141 + index]
                assert match and all(r[1].decode() == title for r in match)


def check_atlas():
    for name, footprint in (("FontTest.OZT", (0, 68, 128, 128)), ("hit.OZT", (0, 0, 27, 15))):
        path = CLIENT / "Data/Interface" / name
        before, after = initial(path), path.read_bytes()
        w, h = struct.unpack_from("<HH", before, 16)
        assert len(before) == len(after) and before[:22] == after[:22]
        assert before[22 + w*h*4:] == after[22 + w*h*4:]
        x0, y0, x1, y1 = footprint
        assert before != after
        for y in range(h):
            offset = 22 + (h - y - 1) * w * 4
            a, b = before[offset:offset+w*4], after[offset:offset+w*4]
            if y0 <= y < y1:
                assert a[:x0*4] == b[:x0*4] and a[x1*4:] == b[x1*4:]
            else:
                assert a == b


def check_frames():
    manifest = rows(QA / "frames.tsv")
    panels = {"impact", "moving", "package", "product", "login", "help", "quests",
              "options", "party", "catalog-conflicts"}
    folders = ["before-1"] + [f"after-{i}" for i in range(1, 11)]
    assert len(manifest) == len(panels) * len(folders)
    assert {r[0] for r in manifest} == {f"{d}/{p}.png" for d in folders for p in panels}
    for file, width, height, box, expected in manifest:
        path = QA / file
        with Image.open(path) as im:
            assert im.size == (int(width), int(height)) == MODES[int(path.parent.name.split("-")[1])-1]
            bg = Image.new("RGB", im.size, im.getpixel((im.width-1, im.height-1)))
            assert tuple(map(int, box.split())) == ImageChops.difference(im, bg).getbbox()
        assert digest(path.read_bytes()) == expected
    for folder in folders:
        trace = (QA / folder / "replay.tsv").read_text(encoding="utf-8").splitlines()
        assert [s.split("\t")[1:5] for s in trace[:5]] == [
            ["0","0","0","-1"], ["0","123","0","123"], ["18","0","12","-2"],
            ["18","0","0","-1"], ["18","3250","0","-2"]]
        assert trace[5].split("\t")[1:] == (
            ["Level up (Master)", "1,570 W Coin(C)", "Master Seal of Wealth*", "7 天"]
            if folder == "before-1" else ["大师升级礼包", "1,570 点券（C）", "大师等级神圣印章*", "7 天"])
    a = Image.open(QA / "before-1/impact.png").crop((212, 272, 284, 346))
    b = Image.open(QA / "after-1/impact.png").crop((212, 272, 284, 346))
    assert not ImageChops.difference(a, b).getbbox()


def check_inventory():
    original = {tuple(r[:3]) for r in rows(QA.parent / "source-sites.tsv") if r[4] == "需追溯参数或多行调用"}
    prior = {tuple(r[:3]) for r in rows(QA.parent / "followup/dynamic-sites.tsv")}
    current = rows(QA / "dynamic-1413.tsv")
    assert len(current) == 1413 and {(r[0],r[1],r[3]) for r in current} == original - prior
    decisions = rows(QA / "fields-7.tsv")
    assert len(decisions) == 7
    assert {int(r[0]) for r in decisions if r[-1] == "保留"} == {544, 883, 1274}
    assert {int(r[0]) for r in decisions if r[-1] == "已改"} == {19048, 19824, 20806, 20816}
    expected_release = "fc637f4661ffef892ad5ef4a0498b511bb4a6a7cf5acfcfe1a739c2a15e85033"
    if "--integrated" in sys.argv[1:]:
        expected_release = "296780cf21dd1c1bb44329e9810bc6a1b903f9c7eec5a0b9e945cd1ec3e586bb"
    release = (CLIENT / "Main.exe").read_bytes()
    assert digest(release) == expected_release
    assert all(marker not in release for marker in (b"CombatFixture05a662", b"capture/replay.tsv"))
    assert "音乐音量".encode() in release and "生命：%d0%%".encode() in release
    assert "找不到文件：".encode("utf-16-le") in release
    for path in (Path("MuServer/Data/Scripts/Configs/Configs/LuckyWheel_Config.lua"),
                 CLIENT / "Data/Lua/Manager/LuckyWheel/Configs/LuckyWheel_Config.lua"):
        assert path.read_bytes().replace(b"\r\n", b"\n") == initial(path).replace(b"\r\n", b"\n")


if __name__ == "__main__":
    check_catalog()
    check_atlas()
    check_frames()
    check_inventory()
    print("799 catalog records, 2 textures, 110 frames, 1413 unique sites and wheel data verified.")
