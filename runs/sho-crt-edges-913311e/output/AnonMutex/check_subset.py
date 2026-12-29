"""Independent static cross-check, not an execution or service/site recognizer.
Reads pinned PE sections/import metadata, W12 ledger rows, and owner ranges.
The only inputs from client text are bytes compared for literal equality.
"""
import argparse
import csv
import hashlib
import json
import struct
from pathlib import Path


PINS = {
    'image': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'W12': '62738a69afb48174ea38128af439b2f31772a0d85388d504dbdc72a9817f0ff0',
    'W6_owners': 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    'W13_owners': '6ad64025814a80a6416749c2a557eb5bca113faadf3cdc3f86beab4ae132e759',
}
IAT = {'CreateMutexA': 0x8a40fc, 'CloseHandle': 0x8a40f8,
       'WaitForSingleObject': 0x8a40f4, 'ReleaseMutex': 0x8a40f0}
# Independent cross-check of argument windows named by MutexProof, not a grant list.
WAIT = {0x41b308: 0x41b2c0, 0x4180fb: 0x418090, 0x41dbe9: 0x41dbe0, 0x41e44b: 0x41e3e0}
RELEASE = {0x41b565: 0x41b2c0, 0x418131: 0x418090, 0x41dc2c: 0x41dbe0,
           0x41dc41: 0x41dbe0, 0x41e481: 0x41e3e0, 0x4055c9: 0x4055c0}


def need(ok, reason):
    if not ok:
        raise ValueError(reason)


def word(n):
    return struct.pack('<I', n)


class PE:
    def __init__(self, raw):
        self.raw = raw
        read = lambda fmt, pos: struct.unpack_from(fmt, raw, pos)[0]
        nt = read('<I', 60)
        need(raw[nt:nt+4] == b'PE\0\0' and read('<H', nt+24) == 0x10b, 'PE32')
        self.base = read('<I', nt+52)
        self.imports_rva, self.imports_size = struct.unpack_from('<II', raw, nt+24+104)
        table = nt+24+read('<H', nt+20)
        self.sections = [struct.unpack_from('<4I', raw, table+40*i+8) for i in range(read('<H', nt+6))]

    def at(self, va, size):
        rva = va-self.base
        hits = [off+rva-start for virt, start, disk, off in self.sections
                if start <= rva and rva+size <= start+min(virt, disk)]
        need(len(hits) == 1, f'no unique section at {va:x}')
        return self.raw[hits[0]:hits[0]+size]

    def u32(self, va):
        return int.from_bytes(self.at(va, 4), 'little')

    def confirm_import(self, name):
        slot = IAT[name]-self.base
        for n in range(0, self.imports_size-19, 20):
            look, _, _, lib, first = struct.unpack('<5I', self.at(self.base+self.imports_rva+n, 20))
            if not lib:
                break
            if self.at(self.base+lib, 13).lower() != b'kernel32.dll\0' or slot < first or (slot-first) % 4:
                continue
            delta = slot-first
            want = name.encode('ascii')+b'\0'
            # Require a live entry, not a direct index beyond a terminated array.
            for off in range(0, delta+4, 4):
                hint_name = self.u32(self.base+look+off)
                if not hint_name:
                    break
                if off == delta and not hint_name >> 31 and self.at(self.base+hint_name+2, len(want)) == want:
                    return
        raise ValueError('IAT name mismatch: '+name)


def check(repo):
    w12 = repo/'runs/sho-effects-913311e'
    raw = (repo/'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    need(hashlib.sha256(raw).hexdigest() == PINS['image'], 'wrong image')
    pe = PE(raw)
    for name in IAT:
        pe.confirm_import(name)

    proof = json.loads((w12/'checks/constructor-proof.json').read_bytes())
    need(proof['ledger_sha256'] == PINS['W12'] and not proof['authorized'], 'control binding')
    early = {x['index']: x for x in proof['first_seven'] if x['reason'] == 'import:KERNEL32.dll!CreateMutexA'}
    need(set(early) == {4, 5, 6}, 'slot set')
    with (w12/'checks/constructors.tsv').open(encoding='ascii', newline='') as f:
        roots = [x for x in csv.DictReader(f, delimiter='\t') if x['first_effect'] == 'import:KERNEL32.dll!CreateMutexA']
    target_vas = set()
    for r in roots:
        a = int(r['root'], 16)
        target_vas.update(range(a, a+32))
    for x in early.values():
        a = int(x['argument'], 16)
        target_vas.update(range(a, a+12))
    for a in WAIT.keys() | RELEASE.keys():
        target_vas.update(range(a-24, a+7))
    wanted = {hex(a).encode() for a in target_vas}
    rows = {}
    h = hashlib.sha256()
    with (w12/'generated/sites.tsv').open('rb') as f:
        for line in f:
            h.update(line)
            if line.partition(b'\t')[0] not in wanted:
                continue
            v, size, _, own, op, kind, _, reason = line.decode('ascii').rstrip('\r\n').split('\t')
            rows[int(v, 16)] = (int(size), int(own, 16) if own else None, op, kind, reason)
    need(h.hexdigest() == PINS['W12'], 'wrong W12')

    def row(a, owner, op, data, kind='native', reason=''):
        need(rows.get(a) == (len(data), owner, op, kind, reason) and pe.at(a, len(data)) == data,
             f'literal/row mismatch at {a:x}')

    def call(a, owner, name):
        row(a, owner, 'CALL', b'\xff\x15'+word(IAT[name]), 'stop', 'import:KERNEL32.dll!'+name)

    checked = []
    for r in roots:
        i, a, c = int(r['slot_index']), int(r['root'], 16), int(r['first_site'], 16)
        need(c == a+6 and a == int(r['first_owner'], 16), 'not a direct frame')
        for p in (a, a+2, a+4):
            row(p, a, 'PUSH', b'\x6a\x00')
        call(c, a, 'CreateMutexA')
        s = c+6
        if pe.at(s, 1) == b'\x68':
            row(s, a, 'PUSH', pe.at(s, 5))
            s += 5
        cell = pe.u32(s+1)
        row(s, a, 'MOV', b'\xa3'+word(cell))
        out = {'slot': i, 'root': hex(a), 'call': hex(c), 'save': hex(s), 'cell': hex(cell)}
        if i in early:
            x = early[i]
            e = int(x['argument'], 16)
            row(int(x['push'], 16), a, 'PUSH', b'\x68'+word(e))
            row(e, e, 'MOV', b'\xa1'+word(cell))
            row(e+5, e, 'PUSH', b'\x50')
            call(e+6, e, 'CloseHandle')
            out['exit_argument'], out['close_stop'] = hex(e), hex(e+6)
        checked.append(out)
    need(len(checked) == len({x['cell'] for x in checked}) == 19, 'distinct constructor result cells')

    for a, owner in WAIT.items():
        call(a, owner, 'WaitForSingleObject')
    for a, owner in RELEASE.items():
        call(a, owner, 'ReleaseMutex')
    # Direct handle consumer uses slot 5's saved global. Preserve both intervening
    # stack store offsets: neither is offset zero or four (the two argument words).
    direct = next(int(x['cell'], 16) for x in checked if x['slot'] == 5)
    c, owner = 0x41b308, WAIT[0x41b308]
    row(c-22, owner, 'MOV', b'\xa1'+word(direct))
    row(c-17, owner, 'PUSH', b'\x6a\xff')
    row(c-15, owner, 'MOV', b'\x8b\xf1')
    row(c-13, owner, 'PUSH', b'\x50')
    row(c-12, owner, 'MOV', bytes.fromhex('89 74 24 24'))
    row(c-8, owner, 'MOV', bytes.fromhex('c7 44 24 38')+word(direct))
    c = 0x41b565
    row(c-6, owner, 'MOV', b'\xa1'+word(direct))
    row(c-1, owner, 'PUSH', b'\x50')  # fallthrough path, not an all-paths proof
    for c, owner in WAIT.items():
        if c == 0x41b308:
            continue
        if c == 0x41dbe9:
            row(c-6, owner, 'MOV', bytes.fromhex('8b 46 10'))
            row(c-3, owner, 'PUSH', b'\x6a\xff')
            row(c-1, owner, 'PUSH', b'\x50')
        else:
            row(c-13, owner, 'MOV', bytes.fromhex('8b 45 10'))
            row(c-10, owner, 'LEA', bytes.fromhex('8d 7d 10'))
            row(c-7, owner, 'PUSH', b'\x6a\xff')
            row(c-5, owner, 'PUSH', b'\x50')
            row(c-4, owner, 'MOV', bytes.fromhex('89 7c 24 34'))

    # These are local provenance SHAPES only. A field access is not proof that
    # the current object or guard is a particular allocation, nor that its flag
    # store is outside the current stack. Those remain dynamic preconditions.
    for c in (0x418131, 0x41e481):
        owner = RELEASE[c]
        row(c-10, owner, 'MOV', bytes.fromhex('8b 0f'))
        row(c-8, owner, 'MOV', bytes.fromhex('8b 6d 18'))
        row(c-5, owner, 'PUSH', b'\x51')
        row(c-4, owner, 'MOV', bytes.fromhex('c6 47 04 00'))
    c = 0x41dc2c
    owner = RELEASE[c]
    row(c-11, owner, 'MOV', bytes.fromhex('8b 56 10'))
    row(c-8, owner, 'MOV', bytes.fromhex('8b 7e 18'))
    row(c-5, owner, 'PUSH', b'\x52')
    row(c-4, owner, 'MOV', bytes.fromhex('c6 46 14 00'))
    c = 0x41dc41
    row(c-8, owner, 'MOV', bytes.fromhex('8b 46 10'))
    row(c-5, owner, 'PUSH', b'\x50')
    row(c-4, owner, 'MOV', bytes.fromhex('c6 46 14 00'))
    c = 0x4055c9
    owner = RELEASE[c]
    row(c-9, owner, 'MOV', bytes.fromhex('8b 01'))
    row(c-7, owner, 'MOV', bytes.fromhex('c6 40 04 00'))
    row(c-3, owner, 'MOV', bytes.fromhex('8b 00'))
    row(c-1, owner, 'PUSH', b'\x50')
    row(c+6, owner, 'RET', b'\xc3', 'ret')  # no EAX kill in this release wrapper

    owners = set(WAIT.values()) | set(RELEASE.values()) | {int(x['root'], 16) for x in checked}
    owners |= {int(x['argument'], 16) for x in early.values()}
    tables = []
    for path, pin in [('runs/sho-init-913311e/export/functions.tsv', 'W6_owners'),
                      ('runs/sho-methods-913311e/export/functions.tsv', 'W13_owners')]:
        data = (repo/path).read_bytes()
        need(hashlib.sha256(data).hexdigest() == PINS[pin], pin)
        subset = {}
        for fields in csv.DictReader(data.decode('utf8').splitlines(), delimiter='\t'):
            a = int(fields['entry_va'], 16)
            if a in owners:
                subset[a] = fields['inclusive_ranges']
        need(subset.keys() == owners, 'missing owner range')
        tables.append(subset)
    need(tables[0] == tables[1], 'relevant owner ranges changed')
    return {'scope': 'literal/metadata joins only; zero sites authorized', 'pins': PINS,
            'create_prefixes_and_saves': checked, 'wait_call_forms': [hex(x) for x in sorted(WAIT)],
            'release_call_forms': [hex(x) for x in sorted(RELEASE)], 'equal_owner_ranges': len(owners),
            'note': 'Pool identity, all-paths provenance, reachability and result liveness are separate.'}


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('repo', type=Path)
    print(json.dumps(check(p.parse_args().repo), indent=2))
