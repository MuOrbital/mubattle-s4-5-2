"""Check the fixed merge, the Windows release ZIP and the retained QA evidence."""
import csv
from collections import Counter
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import sys
from zipfile import ZipFile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
MERGE = "0a77ebee151d98458dd9d6461c94de57ac803130"
PARENTS = ["cc75894f32724411d8603b94c5dbdfbdf1c5422c", "a994ad6de84f9cf3975f41a8f6a9494c23fb6220"]
MAIN = "296780cf21dd1c1bb44329e9810bc6a1b903f9c7eec5a0b9e945cd1ec3e586bb"
PACKAGE = "b758298301ab4713ba6b27ffa53a497aaa7c456e52d41dcde79c9f95bbb79607"


def git(*args):
    return subprocess.check_output(["git", "-C", ROOT, *args])


def digest(data):
    return hashlib.sha256(data).hexdigest()


def records(name):
    with (HERE / name).open(encoding="utf-8", newline="") as stream:
        return list(csv.DictReader(stream, delimiter="\t"))


def main(archive):
    assert git("rev-list", "-1", "--parents", MERGE).decode().split() == [MERGE, *PARENTS]
    assert git("diff", "--name-only", PARENTS[1], MERGE, "--", "Cliente/Data", "MuServer") == b""
    exe = (ROOT / "Cliente/Main.exe").read_bytes()
    assert digest(exe) == MAIN and exe == git("show", MERGE + ":Cliente/Main.exe")
    pe = struct.unpack_from("<I", exe, 0x3C)[0]
    assert exe[pe:pe + 4] == b"PE\0\0" and struct.unpack_from("<H", exe, pe + 4)[0] == 0x14C
    assert all(x not in exe for x in (b"MuFinal0ced", b"capture/replay.tsv", b"GiftFixtureFrame"))
    manifest = records("release-files.tsv")
    assert len(manifest) == len({r["repo_path"] for r in manifest}) == 568
    assert Counter(r["action"] for r in manifest) == {"client": 101, "operator-lua": 90, "server-merge": 6, "site-retain": 371}
    changed = set(git("diff", "--name-only", "-z", PARENTS[0], MERGE, "--", "Cliente", "MuServer").decode().split("\0")[:-1])
    assert len(changed) == 520 and changed <= {r["repo_path"] for r in manifest}
    payload = {r["repo_path"]: r for r in manifest if r["action"] != "site-retain"}
    package = archive / "release-files.zip"
    assert digest(package.read_bytes()) == PACKAGE
    with ZipFile(package) as bundle:
        assert sorted(bundle.namelist()) == sorted(payload)
        for path, row in payload.items():
            raw = bundle.read(path)
            assert len(raw) == int(row["windows_bytes"]) and digest(raw) == row["windows_sha256"], path
            blob = git("rev-parse", MERGE + ":" + path).decode().strip()
            assert blob == row["release_git_blob"], path
            committed = git("cat-file", "blob", blob)
            assert raw == committed or raw.replace(b"\r\n", b"\n") == committed.replace(b"\r\n", b"\n"), path
    for row in records("archive-sha256.tsv"):
        path = archive / row["archive_path"]
        assert digest(path.read_bytes()) == row["sha256"], path
    smoke = json.loads((archive / "release-smoke.json").read_text())
    assert smoke["sha256"] == MAIN and (smoke["clientWidth"], smoke["clientHeight"]) == (1600, 900)
    sizes = [(800,600), (1024,768), (1280,960), (1366,768), (1440,900), (1600,900),
             (1680,1050), (1910,970), (1920,1080), (2560,1421)]
    actions = {"login-cancel", "credit-close", "create", "create-cancel", "menu", "delete", "delete-cancel", "enter"}
    for mode, size in enumerate(sizes, 1):
        rows = [r for r in records("clicks.tsv") if int(r["mode"]) == mode]
        assert len(rows) == 8 and {r["label"] for r in rows} == actions
        for r in rows:
            assert r["result"] == "True" and (int(r["width"]), int(r["height"])) == size
            assert (r["width"],r["height"],r["x"],r["y"]) == (r["vw"],r["vh"],r["inputX"],r["inputY"])
    print("Verified both parents, x86 Main, 197 release files, 80 button callbacks and the archived evidence.")


if __name__ == "__main__":
    main(Path(sys.argv[1]))
