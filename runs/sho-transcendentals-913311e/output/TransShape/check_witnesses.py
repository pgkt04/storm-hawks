"""Static, independent byte comparisons. Run from checkout; never imports translator or guest code."""
from collections import Counter
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct

W25 = Path('runs/sho-allocation-sites-913311e')
W22 = Path('runs/sho-script-owners-913311e/export')
SITES = W25 / 'generated/sites.tsv'
ROWS = W22 / 'indexed/sho.text.jsonl.gz'
WIDTHS = W22 / 'indexed/sho.text.jsonl.gz.widths'
GUEST = Path('Storm Hawks Sky Race/dev/game/sho.exe')
PINS = {W25/'INDEX.json': 'f685de12bcea06f61f4ac4a25112f11057b59accd98239a25b07878400e6758c',
        W22/'functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
        SITES: 'ce00c25a3f64b917cbce040a4770b99fe5ebd826b4d27338aeb01958a92442c5',
        ROWS: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
        WIDTHS: 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
        GUEST: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'}


def main():
    for path, pin in PINS.items():
        with path.open('rb') as src:
            assert hashlib.file_digest(src, 'sha256').hexdigest() == pin, path
    image = GUEST.read_bytes()
    pe = struct.unpack_from('<I', image, 60)[0]
    assert image[pe:pe+4] == b'PE\0\0'
    opt = pe + 24
    section = opt + struct.unpack_from('<H', image, pe+20)[0]
    assert struct.unpack_from('<I', image, opt+28)[0] == 0x400000
    assert struct.unpack_from('<8sIIII', image, section) == (b'.text\0\0\0',4859895,4096,4861952,4096)
    forms = {b'FPATAN': (b'\xd9\xf3',9), b'FSIN': (b'\xd9\xfe',2), b'FCOS': (b'\xd9\xff',2), b'FPTAN': (b'\xd9\xf2',11)}
    pattern = re.compile(b'FPATAN|FSIN|FCOS|FPTAN')
    ledger = {}
    owned = Counter()
    with SITES.open('rb') as src:
        for line in src:
            if not pattern.search(line):
                continue
            va, size, count, owner, name, kind, target, why = line.rstrip(b'\r\n').split(b'\t')
            if name not in forms:
                continue
            pc = int(va, 16)
            assert pc not in ledger and (size, int(count), kind, target, why) == (b'2',forms[name][1],b'stop',b'',b'instruction:'+name)
            ledger[pc] = name
            if owner:
                owned[name.decode()] += 1
    counts = Counter()
    st = [['register', i, 10] for i in range(4352, 4480, 16)]
    pop = [['COPY', a, [b]] for a,b in zip(st, st[1:])]
    push = [['COPY', b, [a]] for a,b in reversed(list(zip(st, st[1:])))]
    one = ['unique', 732928, 10]
    graphs = {b'FPATAN': [['CALLOTHER', st[1], [['const',111,4],st[1],st[0]]], *pop],
              b'FSIN': [['CALLOTHER', st[0], [['const',114,4],st[0]]]],
              b'FCOS': [['CALLOTHER', st[0], [['const',108,4],st[0]]]],
              b'FPTAN': [['CALLOTHER', st[0], [['const',112,4],st[0]]],
                         ['INT2FLOAT', one, [['const',1,4]]], *push, ['COPY',st[0],[one]]]}
    widths_cursor = 0
    with gzip.open(ROWS, 'rb') as src:
        for line in src:
            width_count = line.count(b'["space",')
            widths_cursor += width_count
            match = pattern.search(line)
            if not match:
                continue
            va, _, name, _ = line.split(b',', 3)
            name = name.strip(b'"')
            if name not in forms:
                continue
            pc = int(va[1:])
            assert ledger.pop(pc) == name
            assert 0x401000 <= pc <= 0x8a37f7 - 2
            assert image[pc-0x400000:pc-0x400000+2] == forms[name][0]
            graph = [['COPY',['register',4268,4],[['const',pc,4]]], *graphs[name]]
            expected = json.dumps([pc,2,name.decode(),graph], separators=(',',':')).encode()
            assert line.rstrip(b'\r\n') == expected and width_count == 0, hex(pc)
            counts[name.decode()] += 1
    assert not ledger and set(counts) == {name.decode() for name in forms}
    assert widths_cursor == WIDTHS.stat().st_size
    print(json.dumps({'matched': counts, 'owned': owned}, sort_keys=True))


if __name__ == '__main__':
    main()
