"""Verify the increment against its reviewed parent and the supplied reference directories."""
import csv
import hashlib
import io
import re
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

from verify import ROOT, xor


PARENT = '56b557e081dd8baa63cf7ae1349b435902e34d76'
SCRIPTS = Path('MuServer/Tools/MAIN_INFO/LuaScripts')


def original(path):
    name = Path(path).as_posix()
    return subprocess.check_output(['git', 'cat-file', '--filters', '--path=' + name, PARENT + ':' + name])


def records(name):
    with (ROOT / name).open(encoding='utf-8-sig', newline='') as stream:
        return list(csv.reader(stream))[1:]


def decode_script(blob):
    header = Path('Source/Main/source/LuaDecrypt.h').read_bytes()
    def constant(name):
        values = re.search(name + rb'\[\d+\]\s*=\s*\{([^}]+)', header)[1]
        return bytes(int(value, 16) for value in re.findall(rb'0x[\da-fA-F]+', values))
    prefix = constant(b'gFileProtectLuaHeader')
    mask = constant(b'gFileProtectLuaXorTable')
    config = (SCRIPTS.parent / 'MainInfo.ini').read_bytes()
    code = re.search(rb'(?mi)^PrivateCode\s*=\s*([^;\r\n]+)', config)[1].strip().strip(b'"')
    assert blob.startswith(prefix)
    return bytes(((byte - mask[code[i % len(code)] % len(mask)]) & 255) ^ mask[i % len(mask)]
                 for i, byte in enumerate(blob[len(prefix):]))


def text_table(client):
    blob = (client / 'Data/Local/Text.bmd').read_bytes()
    result = {}
    pos = 6
    while pos < len(blob):
        key, size = struct.unpack_from('<II', blob, pos)
        pos += 8
        result[key] = xor(blob[pos:pos+size])
        pos += size
    assert pos == len(blob)
    return result


def verify_dynamic(client, entries):
    text = text_table(client)
    scripts = defaultdict(list)
    fields = records('dynamic-fields.csv')
    changes = Counter()
    prize_items = defaultdict(dict)
    for path, line, group, slot, key, before, after, source, result, utf8, gbk, active in fields:
        scripts[path].append((int(line), before.encode(), after.encode()))
        assert len(after.encode()) == int(utf8)
        if 'LuckyWheel_Config.lua' in path and group.isdigit():
            side = 'client' if 'MAIN_INFO' in path else 'server'
            prize_items[side][group, slot] = key, result
        if result not in ('相同', '修改'):
            assert before == after and not gbk
            continue
        assert (before != after) == (result == '修改')
        assert len(after.encode('gbk')) == int(gbk)
        if 'Text.bmd ID ' in source:
            assert text[int(source.split(' ID ')[1])] == after.encode('gbk')
        else:
            category, number = map(int, key.split('/'))
            if 'MAIN_INFO' in path:
                identity = 'Cliente/Data/Local/Eng/item_eng.bmd', f'{512 * category + number}@0'
            else:
                identity = 'MuServer/Data/Item/Item.txt', str((category, number))
            entry = entries[identity]
            assert [entry[4], entry[5], entry[6]] == [after, after, source]
        if before != after:
            changes[path] += 1

    assert len(prize_items['client']) == len(prize_items['server']) == 216
    for position, (item, status) in prize_items['client'].items():
        assert (prize_items['server'][position][0] != item) == (status == '配置分歧')
    for path, rows in scripts.items():
        def apply(blob):
            lines = blob.splitlines(keepends=True)
            for number, old, new in rows:
                if old != new:
                    assert lines[number - 1].count(old) == 1, (path, number)
                    lines[number - 1] = lines[number - 1].replace(old, new, 1)
                else:
                    assert old in lines[number - 1], (path, number)
            return b''.join(lines)
        expected = apply(original(path))
        assert Path(path).read_bytes() == expected
        if 'MAIN_INFO' in path:
            relative = Path(path).relative_to(SCRIPTS / 'Decrypted')
            resource = Path('Cliente/Data/Lua') / relative
            packed = resource.read_bytes()
            assert packed == (SCRIPTS / 'Encrypted' / relative).read_bytes()
            assert decode_script(packed) == apply(decode_script(original(resource)))
            assert decode_script(packed).replace(b'\r\n', b'\n') == expected.replace(b'\r\n', b'\n')
    print('Lua fields', len(fields), 'changed', sum(changes.values()))


def verify_products(server, client):
    target = Path('MuServer/Data/CashShop/CashShopProduct.txt').read_bytes()
    assert target == original('MuServer/Data/CashShop/CashShopProduct.txt')
    listings = {}
    for name in ('Category', 'Package', 'Product'):
        file = f'321080119/InGameShop{name}.txt'
        blob = (server / 'CashShopServer' / file).read_bytes()
        assert blob == (client / 'Data/InGameShopScript' / file).read_bytes()
        listings[name] = blob.splitlines()
    assert [len(lines) for lines in listings.values()] == [12, 16, 89]
    products = []
    for number, line in enumerate(target.splitlines(), 1):
        if re.match(rb'^\s*\d+\s+', line):
            values = list(map(int, line.split(b'//')[0].split()))
            products.append((number, values[3], values[4], values[18]))
    counts = Counter()
    manifest = records('shop-products.csv')
    assert len(products) == 352 and len(manifest) == len(listings['Product'])
    for line, row in enumerate(manifest, 1):
        number, sku, name, item, level, duration, mode, matching, qualified, result = row
        fields = listings['Product'][line-1].decode('gbk').split('@')
        assert [number, sku, name, duration] == [str(line), fields[7], fields[8], fields[10]]
        data = bytes.fromhex(fields[9])
        index = data[0] | ((data[7] & 128) * 2) | ((data[9] & 240) * 32)
        group, entry = divmod(index, 512)
        assert item == f'{group}/{entry}' and int(level) == (data[1] >> 3) & 15
        assert int(sku) == int.from_bytes(data[3:7], 'big')
        expiry = int(duration)
        assert mode == ('无期限' if expiry == 0 else '绝对截止' if expiry > 1_000_000_000 else '分钟')
        matches = []
        full = []
        for number, target_item, target_level, seconds in products:
            if (target_item, target_level) == (index, int(level)):
                matches.append(str(number))
                if mode != '绝对截止' and seconds == expiry * 60:
                    full.append(str(number))
        assert matching.split() == matches and qualified.split() == full
        counts[result] += 1
    print('Reference products', sum(counts.values()), dict(counts))


def main():
    server, client = map(Path, sys.argv[1:])
    entries = {(r[0], r[1]): r for r in records('entries.csv')}
    old = list(csv.reader(io.StringIO(original(ROOT.relative_to(Path.cwd()) / 'entries.csv')
                                       .decode('utf-8-sig'), newline='')))[1:]
    queue = {(r[0], r[1]) for r in old if r[2] == '待核'}
    rows = records('review-521.csv')
    assert len(queue) == len(rows) == 521 and queue == {(r[0], r[1]) for r in rows}
    for path, key, before, investigation, status, source, why, gap in rows:
        assert (entries[path, key][2] != '待核') == (status == '已逐字配对')
        assert why and gap and source
        if before == '尚未完成跨号调查':
            assert investigation == '本轮追踪' and status != before
    assert sum(r[2] == '尚未完成跨号调查' for r in rows) == 173
    assert sum(r[4] == '已逐字配对' for r in rows if r[3] != 'ec3d20e3 后续追踪') == 27
    assert [(r[0], r[1]) for r in rows if r[3] == 'ec3d20e3 后续追踪'] == [
        ('Cliente/Data/Local/Eng/BuffEffect_eng.bmd', '81@58')]
    model = 'Data/Item/skeletonpet.bmd'
    assert (client / model).read_bytes() == (Path('Cliente') / model).read_bytes()
    assert hashlib.sha256((client / model).read_bytes()).hexdigest() == '05f7456f0023fc39325fe3e802d8d62b5617b3e0aaeaf0f41fc32468a0af9ddd'
    limits = {'MuServer/Data/Effect.txt': 32, 'MuServer/Data/Message.txt': 128,
              'Cliente/Data/Local/Eng/item_eng.bmd': 30}
    for row in rows:
        if row[4] == '已逐字配对' and row[0] in limits:
            assert int(entries[row[0], row[1]][8]) < limits[row[0]]
    for filename, digest_column in [('bmd-inventory.csv', 2), ('source-and-data.csv', 3)]:
        for record in records(filename):
            data = Path(record[0]).read_bytes()
            assert len(data) == int(record[1]) and hashlib.sha256(data).hexdigest() == record[digest_column], record[0]
    verify_dynamic(client, entries)
    verify_products(server, client)
    print('521 determinations, 173 cross-ID investigations, 27 keys confirmed at ec3d20e3, 1 since')


if __name__ == '__main__':
    main()

