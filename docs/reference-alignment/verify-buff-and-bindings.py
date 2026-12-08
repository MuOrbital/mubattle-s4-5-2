"""Check ec3d20e3's incremental display changes. Run from the repository root."""
import csv
import re
import struct
import subprocess
import sys
from pathlib import Path

from verify import ROOT, checksum, xor


def ledger(name):
    with (ROOT / name).open(encoding='utf-8-sig', newline='') as stream:
        return list(csv.reader(stream))[1:]


def parent(path):
    return subprocess.check_output(['git', 'show', 'ec3d20e3:' + path.as_posix()])


def verify_buff(client):
    path = Path('Cliente/Data/Local/Eng/BuffEffect_eng.bmd')
    ref = (client / 'Data/Local/BuffEffect.bmd').read_bytes()
    ref_row = xor(ref[4 + 80 * 158:4 + 81 * 158])
    assert int.from_bytes(ref_row[:2], 'little') == 81
    phrase = ref_row[58:].split(b'\0')[0].decode('gbk')
    expected = bytearray(parent(path))
    positions = [p for p in range(4, len(expected)-4, 158) if xor(expected[p:p+2]) == b'Q\0']
    assert len(positions) == 1
    pos = positions[0] + 58
    value = b'\xff\xfe' + phrase.encode('utf-16le') + b'\0\0'
    assert len(value) == 78 and len(phrase.encode()) == 103
    expected[pos:pos+len(value)] = xor(value, 58)
    expected[-4:] = struct.pack('<I', checksum(expected[4:-4], 0xe2f1))
    assert path.read_bytes() == expected
    with (ROOT / 'buff-options-runtime.tsv').open(encoding='utf-8') as stream:
        observed = list(csv.reader(stream, delimiter='\t'))[1:]
    lines = [r[-1] for r in observed if r[:2] == ['增量', '81']]
    assert '/'.join(lines[1:]) == phrase
    for _, _, size, width, height, pixels, text in observed:
        assert int(size) == len(text.encode()) and 0 < int(pixels) <= int(width) * int(height)


def mix_rows(path):
    blob = path.read_bytes()
    pos = 56
    result = []
    for group, count in enumerate(struct.unpack('<14I', xor(blob[:pos]))):
        for _ in range(count):
            row = xor(blob[pos:pos+656])
            pos += 656
            index, kind, *keys = struct.unpack_from('<11i', row)
            ingredients, = struct.unpack_from('<i', row, 652)
            assert 1 <= ingredients <= 8
            result.append((group, index, kind, keys, row[332:332+40*ingredients]))
    assert pos == len(blob)
    return result


def verify_mix(client, entries):
    target = mix_rows(Path('Cliente/Data/Local/mix.bmd'))
    reference = mix_rows(client / 'Data/Local/Mix.bmd')
    recorded = ledger('mix-text-bindings.csv')
    assert len(recorded) == len(target) == 113 and len(reference) == 142
    for (group, index, kind, keys, materials), row in zip(target, recorded):
        matches = [r for r in reference if r[0] == group and r[2] == kind]
        same = [r for r in matches if r[4] == materials]
        assert list(map(int, row[:3])) == [group, index, kind]
        assert list(map(int, row[3].split())) == keys
        assert list(map(int, row[4].split())) == [r[1] for r in matches]
        assert list(map(int, row[5].split())) == [r[1] for r in same]
        if matches:
            assert all(r[3] == keys for r in (same or matches))
            assert all(entries['Cliente/Data/Local/Text.txt', str(k)][2] != '待核' for k in keys if k)
        else:
            assert kind in (180, 181)


def verify_prizes(server, client, entries):
    reference = (client / 'Data/Local/item.bmd').read_bytes()
    by_item = {}
    for i in range(int.from_bytes(reference[:4], 'little')):
        row = xor(reference[4+i*644:4+(i+1)*644])
        key, = struct.unpack_from('<I', row)
        model = row[268:528].split(b'\0')[0]
        name = row[528:558].split(b'\0')[0]
        by_item[key] = str(i+1), model, name
    target = Path('Cliente/Data/Local/Eng/item_eng.bmd').read_bytes()
    configs = ledger('dynamic-fields.csv')
    conflicts = {(r[2], r[3]): r for r in configs if r[8] == '配置分歧'}
    rewards = {(r[2], r[3]): r for r in configs if r[0].startswith('MuServer/Data/')}
    rows = ledger('wheel-26.csv')
    assert len(rows) == len(conflicts) == 26 and set(conflicts) == {tuple(r[:2]) for r in rows}
    source = (server / 'Data/lang/kor/item(Kor).txt').read_bytes().splitlines()
    for row in rows:
        preview, payout = conflicts[tuple(row[:2])], rewards[tuple(row[:2])]
        assert row[2:5] == [preview[1], preview[4], preview[6]]
        assert row[11:] == [payout[1], payout[4], payout[6], payout[7]]
        assert row[3] != row[12]
        section, number = map(int, row[3].split('/'))
        key = section * 512 + number
        actual = xor(target[key*84:(key+1)*84])
        assert actual[:30].split(b'\0')[0].decode() == row[5]
        record, model, name = by_item.get(key, ('', b'', b''))
        assert [record, model.decode('gbk'), name.decode('gbk')] == row[7:10]
        if row[6]:
            assert entries['Cliente/Data/Local/Eng/item_eng.bmd', f'{key}@0'][4:6] == [row[6], row[6]]
            assert row[6] == row[9]
        else:
            assert actual == bytes(84)
        line = source[int(row[14].split(' L')[1])-1]
        assert re.search(rb'"([^"]*)"', line)[1].decode('gbk') == row[13]


if __name__ == '__main__':
    server, client = map(Path, sys.argv[1:])
    entries = {(r[0], r[1]): r for r in ledger('entries.csv')}
    verify_buff(client)
    verify_mix(client, entries)
    verify_prizes(server, client, entries)
    print('Buff 81, 113 recipe bindings and 26 prize-slot pairs verified')
