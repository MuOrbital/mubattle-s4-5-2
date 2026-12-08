"""Verify the follow-up ledger, runtime evidence and localized Lua against the frozen first pass."""
import csv
import hashlib
import io
import re
import struct
import subprocess
import sys
from collections import Counter
from pathlib import Path

from verify import ROOT, layouts, quest_words, xor

FROZEN = '3894c7a951c08b484ddfdacb5d1ec114a729d2bc'


def original(path):
    path = Path(path).as_posix()
    return subprocess.check_output(['git', 'cat-file', '--filters', '--path=' + path, FROZEN + ':' + path])


def table(raw):
    return list(csv.reader(io.StringIO(raw.decode('utf-8-sig'), newline='')))[1:]


def check_target_values(rows):
    """Read back every paired field, including unchanged strings and duplicate keys."""
    groups = {}
    for row in rows:
        if row[2] != '待核':
            groups.setdefault(row[0], []).append(row)
    for name, fields in groups.items():
        path = Path(name)
        blob = path.read_bytes()
        actual = []
        filename = path.name.lower()
        if filename == 'questwords_eng.bmd':
            actual = [(str(key), text) for key, text, _ in quest_words(blob)]
        elif filename in layouts:
            stride, head, crc, widths = layouts[filename]
            for i, pos in enumerate(range(head, len(blob) - (4 if crc else 0), stride)):
                record = xor(blob[pos:pos+stride])
                key = i
                if filename == 'buffeffect_eng.bmd':
                    key, = struct.unpack_from('<H', record)
                if filename == 'movereq_eng.bmd':
                    key = (int.from_bytes(record[:4], 'little'), int.from_bytes(record[80:84], 'little'))
                for offset, width in widths.items():
                    raw = record[offset:offset+width].split(b'\0')[0]
                    if filename == 'buffeffect_eng.bmd' and (key, offset) == (81, 58):
                        field = record[offset:offset+width]
                        assert field.startswith(b'\xff\xfe')
                        end = next(i for i in range(2, width, 2) if field[i:i+2] == b'\0\0')
                        raw = field[2:end].decode('utf-16le').encode()
                    actual.append((f'{key}@{offset}', raw))
        elif filename in ('slide_eng.bmd', 'credit.bmd'):
            decoded = xor(blob)
            if filename == 'credit.bmd':
                actual = [(str(i), decoded[i*33+1:i*33+33].split(b'\0')[0]) for i in range(len(decoded)//33)]
            else:
                for pos in range(8, len(decoded)-8, 8200):
                    level, count = struct.unpack_from('<ii', decoded, pos)
                    for i in range(count):
                        at = pos + 8 + i * 256
                        actual.append((f'L{level}/{i}', decoded[at:at+256].split(b'\0')[0]))
        else:
            by_section = fields[0][1].startswith('(')
            section = None
            for line in blob.splitlines():
                raw = line.split(b'//', 1)[0].strip()
                if raw.isdigit():
                    section = int(raw)
                match = re.match(rb'^\s*(\d+)[^"]*?"([^"]*)"', line)
                if match:
                    key = int(match[1])
                    actual.append((str((section, key) if by_section else key), match[2]))
        paired = {(row[1], row[5].encode()) for row in fields}
        observed = Counter((key, value.encode() if isinstance(value, str) else value) for key, value in actual)
        required = Counter((row[1], row[5].encode()) for row in fields)
        assert all(observed[k] == required[k] for k in paired), (name, required - observed)


def check_source_literals(client):
    raw = (client / 'Data/Local/Text.bmd').read_bytes()
    strings = {}
    pos = 6
    while pos < len(raw):
        key, size = struct.unpack_from('<II', raw, pos)
        pos += 8
        strings[key] = xor(raw[pos:pos+size])
        pos += size
    files = {}
    for path, line, before, after, key, _, utf8, gbk in table((ROOT / 'source-literals.csv').read_bytes()):
        assert after.encode('gbk') == strings[int(key)]
        assert len(after.encode()) == int(utf8) and len(after.encode('gbk')) == int(gbk)
        lines = files.setdefault(path, original(path).splitlines(keepends=True))
        i = int(line) - 1
        match = re.search(rb'u8"([^"]+)"', lines[i])
        def literal(text):
            if b'\\u' in match[1]:
                text = ''.join(ch if ord(ch) < 128 else '\\u%04X' % ord(ch) for ch in text)
            return text.encode()
        assert match[1] == literal(before)
        lines[i] = lines[i][:match.start(1)] + literal(after) + lines[i][match.end(1):]
    for path, lines in files.items():
        assert Path(path).read_bytes() == b''.join(lines)
    exe = Path('Cliente/Main.exe').read_bytes()
    assert exe.count(strings[8155].decode('gbk').encode()) == 1
    assert '助手计时'.encode() in exe
    for key in (3288, 3289):
        assert strings[key].decode('gbk').encode() not in exe


def verify_bank(server, client, entries):
    changes = table((ROOT / 'jewel-bank-fields.csv').read_bytes())
    targets = {}
    for path, line_no, field, old, new, location, utf8, gbk in changes:
        lines = targets.setdefault(path, original(path).splitlines(keepends=True))
        index = int(line_no) - 1
        assert old.encode() in lines[index] and lines[index].count(old.encode()) == 1
        lines[index] = lines[index].replace(old.encode(), new.encode(), 1)
        assert len(new.encode()) == int(utf8) and len(new.encode('gbk')) == int(gbk)
        if field.startswith('item '):
            item = int(field.split()[1])
            side = ('MuServer/Data/Item/Item.txt', str(divmod(item, 512))) if path.startswith('MuServer/Data/') else (
                'Cliente/Data/Local/Eng/item_eng.bmd', f'{item}@0')
            assert entries[side][4:7] == [new, new, location]
        else:
            assert field == 'Eng/2'
            line = (server / 'Data/lang/Message.txt').read_bytes().splitlines()[int(location.split(' L')[1].split()[0])-1]
            assert line.split(b'\t') == [b'4', b'236', b'1260', new.encode('gbk')]
    for path, lines in targets.items():
        assert Path(path).read_bytes() == b''.join(lines), path

    scripts = Path('MuServer/Tools/MAIN_INFO/LuaScripts')
    relative = Path('Manager/Interfaces/JewelBank.lua')
    plain = (scripts / 'Decrypted' / relative).read_bytes()
    mirror = (scripts / 'Encrypted' / relative).read_bytes()
    assert mirror == (Path('Cliente/Data/Lua') / relative).read_bytes()
    definitions = Path('Source/Main/source/LuaDecrypt.h').read_bytes()
    def constant(name):
        literal = re.search(name + rb'\[\d+\]\s*=\s*\{([^}]+)', definitions)[1]
        return bytes(int(n, 16) for n in re.findall(rb'0x[0-9a-fA-F]+', literal))
    prefix = constant(b'gFileProtectLuaHeader')
    mask = constant(b'gFileProtectLuaXorTable')
    config = (scripts.parent / 'MainInfo.ini').read_bytes()
    private = re.search(rb'(?mi)^PrivateCode\s*=\s*([^;\r\n]+)', config)[1].strip().strip(b'"')
    assert mirror.startswith(prefix)
    decoded = bytes(((byte - mask[private[i % len(private)] % len(mask)]) & 255) ^ mask[i % len(mask)]
                    for i, byte in enumerate(mirror[len(prefix):]))
    assert decoded.replace(b'\r\n', b'\n') == plain.replace(b'\r\n', b'\n')
    assert len(changes) == 21


def main():
    server, client = map(Path, sys.argv[1:])
    old = table(original('docs/reference-alignment/entries.csv'))
    current = table((ROOT / 'entries.csv').read_bytes())
    check_target_values(current)
    check_source_literals(client)
    assert hashlib.sha256((ROOT / 'atlans-3894c7a9.png').read_bytes()).hexdigest() == '8390197ae5073447c10b7ff9113efbe8ccb4e2c6a90fc62ad06f97a85e06256b'
    assert [(r[0],r[1]) for r in old] == [(r[0],r[1]) for r in current]
    queued = [(r[0], r[1]) for r in old if r[2] == '待核']
    dispositions = table((ROOT / 'followup-717.csv').read_bytes())
    assert len(queued) == len(set(queued)) == 717
    assert queued == [(r[0], r[1]) for r in dispositions]
    entries = {(r[0], r[1]):r for r in current}
    for path, key, _, result, evidence, reason in dispositions:
        assert evidence and reason
        assert (entries[path,key][2] != '待核') == (result == '已逐字配对')
    io_rows = table((ROOT / 'muex-npc-io.csv').read_bytes())
    assert len({(r[1],r[2],r[4]) for r in io_rows}) == 1
    assert io_rows[0][3] == '12' and io_rows[0][7].lower().endswith(r'\npcname(chs).bmd')
    reads = [(int(r[5]),int(r[6])) for r in io_rows[1:] if r[3] == '15']
    start = 468 * 264
    assert any(offset <= start and start + 264 <= offset + length for offset,length in reads)
    raw = (client / 'Data/Local/NpcName(chs).bmd').read_bytes()
    assert hashlib.sha256(raw).hexdigest() == 'bf5d95ed28a94fccc89a5be1a5490819da179b70df4d2a28632f7d07d46ca1be'
    assert reads[0][0] == 0 and reads[-1][0] >= len(raw)
    assert all(offset + length >= next_offset for (offset, length), (next_offset, _) in zip(reads, reads[1:]))
    record = xor(raw[start:start+264])
    assert struct.unpack_from('<ii',record) == (499,1)
    assert record[8:].split(b'\0')[0].decode('gbk') == entries['Cliente/Data/Local/Eng/NpcName_eng.txt','499'][5]
    verify_bank(server, client, entries)
    print('717 follow-up dispositions', Counter(r[3] for r in dispositions))
    print(len(entries), 'unique target keys', Counter(r[2] for r in entries.values()), '21 supplementary Lua fields verified')


if __name__ == '__main__':
    main()
