"""Reconstruct the 26 historic preview differences from both repository revisions."""
import csv
import re
import runpy
import subprocess
import sys
from pathlib import Path

ROOT = Path("docs/reference-alignment")
sys.path.insert(0, str(ROOT.resolve()))
decode = runpy.run_path(str(ROOT / "verify-increment.py"))["decode_script"]
CLIENT = "MuServer/Tools/MAIN_INFO/LuaScripts/Decrypted/Manager/LuckyWheel/Configs/LuckyWheel_Config.lua"
SERVER = "MuServer/Data/Scripts/Configs/Configs/LuckyWheel_Config.lua"
DELIVERY = "Cliente/Data/Lua/Manager/LuckyWheel/Configs/LuckyWheel_Config.lua"

def at(revision, path):
    return subprocess.check_output(["git", "show", revision + ":" + path])

def slots(raw):
    result = {}
    wheel = slot = 0
    for lineno, line in enumerate(raw.decode("utf-8-sig", errors="surrogateescape").splitlines(), 1):
        line = line.split("--", 1)[0]
        head = re.fullmatch(r"\s*\[(\d+)\]\s*=\s*\{\s*", line)
        if head:
            wheel, slot = int(head[1]), 0
        item = re.search(r"(?:Item|Index)\s*=\s*GET_ITEM\(\s*(\d+),\s*(\d+)\)\s*,\s*(?:Name|Nome)\s*=\s*\"([^\"]*)\"", line)
        if item:
            explicit = re.match(r"\s*\[(\d+)\]\s*=", line)
            slot += 1
            if explicit:
                slot = int(explicit[1])
            # Lua resolves duplicate explicit indices to their last assignment.
            assert wheel
            result[wheel, slot] = (f"{item[1]}/{item[2]}", item[3], lineno)
    return result

def snapshot(revision):
    plain = at(revision, CLIENT)
    deployed = at(revision, DELIVERY)
    assert deployed == at(revision, CLIENT.replace("/Decrypted/", "/Encrypted/"))
    assert decode(deployed).replace(b"\r\n", b"\n") == plain.replace(b"\r\n", b"\n")
    server = at(revision, SERVER)
    names = re.search(rb'LuckyWheel_WheelNames\s*=\s*\{(.*?)\}', server, re.S)[1]
    enabled = {int(n) for n in re.findall(rb'(?m)^\s*\[(\d+)\]\s*=', names)}
    return slots(plain), slots(server), enabled

def main():
    first_client, first_server, _ = snapshot("558c825d")
    client, server, enabled = snapshot("ebb3cdd2")
    with (ROOT / "wheel-26.csv").open(encoding="utf-8-sig", newline="") as f:
        review = list(csv.DictReader(f))
    rows = [["盘","槽","当前菜单","最早客户端编号","当时客户端名","客户端行","最早服务端编号","当时服务端名","服务端行","当前预览编号","当前预览名","当前实际编号","当前实际名","历史来源"]]
    for r in review:
        wheel, slot = key = int(r["盘"]), int(r["槽"])
        a, b, c, d = first_client[key], first_server[key], client[key], server[key]
        assert a[0] == c[0] == r["预览编号"] and b[0] == d[0] == r["实际奖品编号"]
        rows.append([wheel, slot, "启用" if wheel in enabled else "未列入", *a, *b, *c[:2], *d[:2], "558c825d 两份镜像解包与同版明文一致。"])
    with Path(__file__).with_name("wheel-history.tsv").open("w",encoding="utf-8-sig",newline="") as f:
        csv.writer(f,delimiter="\t",lineterminator="\n").writerows(rows)
    print(f"{len(review)} slots, {sum(r[2]=='启用' for r in rows)} in menu, {len(enabled)} wheels")

if __name__ == "__main__":
    main()
