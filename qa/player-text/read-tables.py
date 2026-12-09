"""Read current player-visible fields from the reviewed layouts. Run from the repository root."""
import csv
import re
import struct
import sys
from collections import Counter, defaultdict, deque
from pathlib import Path

ROOT = Path("qa/player-text")
REF = Path("docs/reference-alignment")
sys.path.insert(0, str(REF.resolve()))
from verify import layouts, quest_words, xor


def read_rows(path, sep=","):
    with path.open(encoding="utf-8-sig", newline="") as stream:
        return list(csv.reader(stream, delimiter=sep))[1:]


def text(raw):
    return raw.split(b"\0", 1)[0].decode("utf-8")


def fields(path, wanted):
    blob = path.read_bytes()
    name = path.name.lower()
    if name == "questwords_eng.bmd":
        for key, value, _ in quest_words(blob):
            yield str(key), value
    elif name in layouts:
        stride, head, crc, widths = layouts[name]
        end = len(blob) - (4 if crc else 0)
        assert (end - head) % stride == 0
        for index, pos in enumerate(range(head, end, stride)):
            record = xor(blob[pos:pos + stride])
            key = index
            if name == "movereq_eng.bmd":
                key = (int.from_bytes(record[:4], "little"), int.from_bytes(record[80:84], "little"))
            if name == "buffeffect_eng.bmd":
                key = int.from_bytes(record[:2], "little")
            for offset, width in widths.items():
                identity = f"{key}@{offset}"
                if identity in wanted:
                    raw = record[offset:offset + width]
                    if name == "buffeffect_eng.bmd" and (key, offset) == (81, 58):
                        assert raw.startswith(b"\xff\xfe")
                        value = raw[2:].decode("utf-16le", errors="surrogatepass").split("\0")[0]
                    else:
                        value = text(raw)
                    yield identity, value
    elif name == "slide_eng.bmd":
        raw = xor(blob)
        for pos in range(8, len(raw) - 8, 8200):
            level, count = struct.unpack_from("<ii", raw, pos)
            for i in range(count):
                at = pos + 8 + i * 256
                yield f"L{level}/{i}", text(raw[at:at + 256])
    elif name == "credit.bmd":
        raw = xor(blob)
        for i in range(len(raw) // 33):
            if raw[i*33] not in (1, 2, 3):
                break
            value = text(raw[i*33+1:i*33+33])
            if value:
                yield str(i), value
    elif name == "serverlist.bmd":
        pos = 0
        while pos < len(blob):
            head = xor(blob[pos:pos+53])
            key = int.from_bytes(head[:2], "little")
            size = int.from_bytes(head[51:53], "little")
            yield f"{key}/name", text(head[2:34])
            yield f"{key}/description", text(xor(blob[pos+53:pos+53+size]))
            pos += 53 + size
        assert pos == len(blob)
    else:
        by_section = next(iter(wanted)).startswith("(")
        section = None
        for line_number, raw_line in enumerate(blob.splitlines(), 1):
            line = raw_line.decode("utf-8-sig", errors="surrogateescape")
            if line.strip().isdigit():
                section = int(line.strip())
            if line.lstrip().startswith("//"):
                continue
            if name == "notice.txt":
                match = re.match(r'^\s*"([^"]*)"', line)
                if match:
                    yield f"L{line_number}", match[1]
            else:
                match = re.match(r'^\s*(\d+)[^"]*?"([^"]*)"', line)
                if match:
                    key = int(match[1])
                    yield str((section, key) if by_section else key), match[2]


def main():
    historical = defaultdict(list)
    for row in read_rows(REF / "entries.csv"):
        historical[row[0]].append(row)
    edits = {(r[0], r[1]): r for r in read_rows(ROOT / "batch-sources.tsv", "\t")}
    classified = {tuple(r[:2]): r[2] for r in read_rows(ROOT / "table-decisions.tsv", "\t")}
    result = []
    for file, records in historical.items():
        wanted = {r[1] for r in records}
        values = defaultdict(deque)
        for key, value in fields(Path(file), wanted):
            values[key].append(value)
        for _, key, status, old, ref, last, location, reason, *_ in records:
            if not values[key]:
                raise ValueError((file, key, "missing"))
            current = values[key].popleft()
            source = edits.get((file, key), ["", "", "", "", ""])[4] or location or reason
            result.append([file, key, status, ref, location, current, classified.get((file, key), "中文或无外文词"), source])
        for key, items in values.items():
            for value in items:
                result.append([file, key, "新增或旧清单未录", "", "", value, classified.get((file, key), "中文或无外文词"), "本版数据行"])
    with (ROOT / "tables.tsv").open("w", encoding="utf-8-sig", newline="") as stream:
        out = csv.writer(stream, delimiter="\t", lineterminator="\n")
        out.writerow(["文件", "键", "历史对齐", "历史参考原文", "原始定位", "实际回读", "本次内容复核", "来源或处置"])
        out.writerows(result)
    print(len(result), Counter(r[6] for r in result))


if __name__ == "__main__":
    main()
