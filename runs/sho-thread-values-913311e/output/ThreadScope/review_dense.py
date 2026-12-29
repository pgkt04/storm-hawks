"""External W34 dense table cross-check for ThreadLink; PE and map are bytes only."""
from pathlib import Path
from hashlib import sha256
import json
import re
import struct
import sys


def ensure(x, label):
    if not x:
        raise ValueError(label)


def inspect(root):
    def read(name, pin):
        data = (root/'runs/sho-switch-data-913311e'/name).read_bytes()
        ensure(sha256(data).hexdigest() == pin, name)
        return data
    idx = json.loads(read('INDEX.json', '66d81cd0a00f2823e88df9552811933fd468d2cafb93f09ceb14846007a11ab0'))
    path = 'build/skyrace-offline.map'
    labels = read(path, idx['integrity'][path])
    starts = {int(s,16) for s in re.findall(rb'^([a-f0-9]{8}) 00000000 +0 +whole::fn_00626a30\(whole::Client&, unsigned int\)$', labels, re.M)}
    ensure(starts == {0x14d1480}, 'owner symbol')
    entry, = starts
    image = read('build/skyrace-offline.exe', idx['link']['sha256'])
    pe = struct.unpack_from('<I', image, 60)[0]
    count, size = struct.unpack_from('<H12xH', image, pe+6)
    sections = {}
    for i in range(count):
        name, length, va, amount, off = struct.unpack_from('<8sIIII', image, pe+24+size+40*i)
        sections[name.rstrip(b'\0')] = va, min(length, amount), off
    def take(section, addr, n):
        va, length, off = sections[section]
        ensure(va <= addr and addr+n <= va+length, 'section bounds')
        return image[off+addr-va:off+addr-va+n]
    head = take(b'.text', entry, 72)
    guard, = re.finditer(rb'\x2d\xe8\0\0\0\x0f\x87(....)\x48\x8b\x4c\x24\x30\x48\x8d\x05(....)', head, re.S)
    default, table = [entry+guard.end(i)+int.from_bytes(guard[i],'little',signed=True) for i in (1,2)]
    length = 0x626b19-0x626a30
    cells = struct.unpack('<233i', take(b'.rdata',table,4*length))
    keys = {0x626a30+i: table+x for i,x in enumerate(cells)}
    ledger = read('generated/sites.tsv', 'cbca3958a93c3f7e96fba2196b7460948bf6c2a884543ce404bb86ebc13538fc')
    listed = {int(m[1],16) for m in re.finditer(rb'^(0x[0-9a-f]+)\t\d+\t\d+\t0x626a30\t', ledger, re.M)}
    ensure(len(listed) == 81 and {k for k,v in keys.items() if v != default} == listed, 'listed and unaligned cells')
    ensure(len(set(keys.values())) == len(listed)+1, 'aliased active keys')
    digest = sha256(struct.pack('<233i', *(v-entry for v in keys.values()))).hexdigest()
    ensure(digest == '9cc741983ce5d2cd2178e1048f6f0fff8efc85a751bb7084bf190bf010cd705e', 'reviewed W34 selector')
    return {'keys':length, 'distinct':len(listed), 'default_count':length-len(listed), 'offsets_sha':digest,
            'entry':hex(entry), 'table':hex(table), 'guard':hex(default),
            'cut':{hex(p):hex(keys[p]) for p in (0x626a37,0x626a39,0x626a3f,0x626a40)}}


if __name__ == '__main__':
    print(json.dumps(inspect(Path(sys.argv[1])),sort_keys=True))
