"""Read-only audit. Run at the repository root with Python 3."""
import csv
import re
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent
BASE = 'f894af5bae6d58ed52d297582dd18d0fd015d19f'
FORMAT = re.compile(r'%(?:%|[-+ 0#]*(?:\d+|\*)?(?:\.(?:\d+|\*))?(?:I64|I32|hh|ll|[hljztL])?[diuoxXfFeEgGaAcCsSpn])')
KEY = (252, 207, 171)


def xor(data, offset=0):
    return bytes(value ^ KEY[(offset + i) % 3] for i, value in enumerate(data))


def checksum(data, key):
    result = key << 9
    for index in range(len(data) // 4):
        word, = struct.unpack_from('<I', data, 4 * index)
        result = (result + word) & 0xFFFFFFFF if (index + key) % 2 else result ^ word
        if index % 4 == 0:
            result ^= ((result + key) & 0xFFFFFFFF) >> (index % 8 + 1)
    return result


def quest_words(blob):
    start = 0
    while start < len(blob):
        key, length = struct.unpack('<ih', xor(blob[start:start+6]))
        assert 0 < length <= 1024 and start + 6 + length <= len(blob)
        body = xor(blob[start+6:start+6+length])
        assert b'\0' in body
        yield key, body.split(b'\0')[0].decode(), blob[start:start+6+length]
        start += 6 + length


# Target record width, header size, checksum key and localized field widths.
layouts = {
    'item_eng.bmd': (84, 0, 0xe2f1, {0: 30}),
    'skill_eng.bmd': (80, 0, 0x5a18, {0: 32}),
    'itemsetoption_eng.bmd': (109, 0, 0xa2f1, {0: 64}),
    'jewelofharmonyoption_eng.bmd': (180, 0, 0, {4: 60}),
    'socketitem_eng.bmd': (104, 0, 0, {8: 64}),
    'movereq_eng.bmd': (84, 4, 0, {4: 32}),
    'quest_eng.bmd': (712, 0, 0, {6: 32}),
    'dialog_eng.bmd': (1024, 0, 0, {0: 300, **{384+i*64: 64 for i in range(10)}}),
    'buffeffect_eng.bmd': (158, 4, 0xe2f1, {5: 50, 58: 100}),
}


def verify(path, rows):
    original = subprocess.check_output(['git', 'cat-file', '--filters', '--path='+path, BASE+':'+path])
    actual = Path(path).read_bytes()
    expected = bytearray(original)
    filename = Path(path).name.lower()
    edits = {r[1]: r for r in rows if r[2] == '修改'}
    for row in rows:
        if row[2] != '待核':
            assert row[4] == row[5], (path, row[1])
            old_args, new_args = FORMAT.findall(row[3]), FORMAT.findall(row[5])
            if path == 'Cliente/Data/Local/Text.txt' and row[1] == '1620':
                # The final argument in the sole caller is an optional empty string.
                source = Path('Source/Main/source/ZzzInventory.cpp').read_bytes()
                assert source.count(b'GlobalText[1620]') == 1
                assert b'GlobalText[1620], Text2, Text, "")' in source
                assert old_args == ['%s'] * 3 and new_args == ['%s'] * 2
            else:
                assert old_args == new_args, (path, row[1])
        assert len(row[5].encode()) == int(row[8]), (path, row[1])
    if not edits:
        assert actual == original, path
        return
    if filename == 'questwords_eng.bmd':
        before = list(quest_words(original))
        after = list(quest_words(actual))
        assert len(before) == len(after)
        for (key, old, raw), (key2, new, raw2) in zip(before, after):
            assert key == key2
            row = edits.pop(str(key), None)
            if row:
                assert old == row[3] and new == row[4]
            else:
                assert raw == raw2
    elif filename in layouts:
        stride, start, crc, widths = layouts[filename]
        end = len(expected) - (4 if crc else 0)
        for i, pos in enumerate(range(start, end, stride)):
            record = xor(original[pos:pos+stride])
            key = i
            if filename == 'movereq_eng.bmd':
                key = (struct.unpack_from('<I', record)[0], struct.unpack_from('<I', record, 80)[0])
            elif filename == 'buffeffect_eng.bmd':
                key = struct.unpack_from('<H', record)[0]
            for offset, width in widths.items():
                row = edits.pop(f'{key}@{offset}', None)
                if row:
                    value = row[4].encode() + b'\0'
                    if filename == 'buffeffect_eng.bmd' and row[1] == '81@58':
                        value = b'\xff\xfe' + row[4].encode('utf-16le') + b'\0\0'
                    assert len(value) <= width and record[offset:offset+width].split(b'\0')[0] == row[3].encode()
                    expected[pos+offset:pos+offset+len(value)] = xor(value, offset)
        if crc:
            assert int.from_bytes(original[-4:], 'little') == checksum(original[start:-4], crc)
            expected[-4:] = struct.pack('<I', checksum(expected[start:-4], crc))
        assert actual == expected, path
    elif filename == 'credit.bmd':
        for key, row in list(edits.items()):
            at = int(key)*33 + 1
            value = row[4].encode()+b'\0'
            expected[at:at+len(value)] = xor(value, at)
            del edits[key]
        assert actual == expected, path
    else:
        result = []
        section = None
        for line in original.splitlines(keepends=True):
            raw = line.split(b'//', 1)[0].strip()
            if re.fullmatch(rb'\d+', raw):
                section = int(raw)
            match = re.match(rb'^\s*(\d+)[^"\r\n]*?"([^"]*)"', line)
            if match:
                key = int(match[1])
                for candidate in (str(key), str((section, key))):
                    if candidate in edits:
                        row = edits.pop(candidate)
                        assert match[2] == row[3].encode()
                        line = line[:match.start(2)] + row[5].encode() + line[match.end(2):]
                        break
            result.append(line)
        assert actual == b''.join(result), path
    assert not edits, (path, list(edits)[:4])


def verify_reference(groups, server, client):
    from functools import lru_cache

    @lru_cache(None)
    def read(path):
        return path.read_bytes()

    @lru_cache(None)
    def lines(path):
        return read(path).splitlines()

    @lru_cache(None)
    def global_text(path):
        blob = read(path)
        result = {}
        offset = 6
        for index in range(int.from_bytes(blob[2:6], 'little')):
            key, size = struct.unpack_from('<II', blob, offset)
            offset += 8
            result[key] = xor(blob[offset:offset+size]).decode('gbk', errors='replace')
            offset += size
        assert offset == len(blob)
        return result

    @lru_cache(None)
    def words(path):
        result = []
        data = read(path)
        pos = 0
        while pos < len(data):
            key, size = struct.unpack('<ih', xor(data[pos:pos+6]))
            value = xor(data[pos+6:pos+6+size]).split(b'\0')[0]
            result.append((key, value.decode('gbk', errors='replace')))
            pos += 6 + size
        assert pos == len(data)
        return result

    ref_layouts = {
        'item.bmd': (4, 644, 30), 'skill.bmd': (0, 88, 32),
        'ItemSetOption.bmd': (0, 110, 64), 'JewelOfHarmonyOption.bmd': (0, 180, 60),
        'socketitem.bmd': (0, 104, 64), 'movereq.bmd': (4, 84, 32),
        'quest.bmd': (0, 744, 32), 'dialog.bmd': (0, 1024, 300),
        'BuffEffect.bmd': (4, 158, 100),
    }
    ref_layouts = {name.lower(): layout for name, layout in ref_layouts.items()}
    count = 0
    for rows in groups.values():
        for row in rows:
            if row[2] == '待核':
                continue
            location, expected = row[6], row[4]
            if location.startswith('MuOnline/Data/'):
                name, lineno, msg_id = re.fullmatch(r'MuOnline/Data/(.+) L(\d+)(?: ID (\d+))?', location).groups()
                raw = lines(server/'Data'/name)[int(lineno)-1]
                if msg_id:
                    group, index, combined, field = raw.split(b'\t', 3)
                    assert int(group)*256 + int(index) == int(combined) == int(msg_id)
                    value = field.decode('gbk').removeprefix('"').removesuffix('"')
                elif name.endswith('EventManagement.dat'):
                    choices = re.split(r'\s+\d+\s+', raw.decode('gbk'))
                    assert expected in choices
                    value = expected
                else:
                    value = re.search(rb'"([^"]*)"', raw)[1].decode('gbk')
            else:
                assert location.startswith('MuEx/Data/Local/'), location
                loc = location.removeprefix('MuEx/Data/Local/').strip()
                folder = client/'Data/Local'
                if loc.startswith('NpcName'):
                    values = set()
                    for name, record in re.findall(r'(NpcName(?:\(chs\))?\.bmd) #(\d+)', loc):
                        start = (int(record)-1)*264
                        decoded = xor(read(folder/name)[start:start+264])
                        assert int.from_bytes(decoded[:4], 'little') == int(row[1])
                        values.add(decoded[8:].split(b'\0')[0].decode('gbk'))
                    assert values == {expected}
                    value = expected
                elif ' ID ' in loc:
                    name, key = loc.split(' ID ')
                    value = global_text(folder/name)[int(key)]
                elif loc.startswith('QuestWords.bmd #'):
                    key, value = words(folder/'QuestWords.bmd')[int(loc.split('#')[1])-1]
                    assert key == int(row[1])
                elif ' #' in loc:
                    name, record, field = re.fullmatch(r'(.+) #(\d+) \+(\d+)', loc).groups()
                    head, stride, width = ref_layouts[name.lower()]
                    start = head + (int(record)-1)*stride
                    field = int(field)
                    data = xor(read(folder/name)[start:start+stride])
                    value = data[field:field+width].split(b'\0')[0].decode('gbk')
                else:
                    name, offset = loc.split(' +')
                    offset = int(offset)
                    data = read(folder/name)
                    key = 32 if name.lower() == 'credit.bmd' else 256
                    value = xor(data[offset:offset+key], offset).split(b'\0')[0].decode('gbk')
            assert value == expected, (row[0], row[1], location)
            assert len(value.encode('gbk')) == int(row[9]), (row[0], row[1], location)
            count += 1
    return count


if __name__ == '__main__':
    groups = defaultdict(list)
    with (ROOT/'entries.csv').open(encoding='utf-8-sig', newline='') as f:
        reader = csv.reader(f)
        next(reader)
        for row in reader:
            groups[row[0]].append(row)
    for path, rows in groups.items():
        verify(path, rows)
    print('PASS', len(groups), 'tables', Counter(r[2] for rows in groups.values() for r in rows))
    if len(sys.argv) not in (1, 3):
        sys.exit('Usage: verify.py [MuOnline-root MuEx-root]')
    if len(sys.argv) == 3:
        print('Reference strings verified:', verify_reference(groups, Path(sys.argv[1]), Path(sys.argv[2])))
