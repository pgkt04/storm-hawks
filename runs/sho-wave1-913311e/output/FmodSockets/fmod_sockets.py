"""Read-only FMOD socket evidence for 913311e's inspection cache. Writes JSON only."""
import argparse
import csv
import hashlib
import json
import re
from collections import defaultdict
from pathlib import Path
from struct import unpack_from

import capstone


BASE = 0x10000000
START = BASE + 0x1000
HASHES = {
    'image.bin': 'c159b46f7bee75594f6a8c2980c79c866103815f4e59a2475b117ebf8da04a15',
    'imports.tsv': '560b2fbec9411beaa55bd5301216e4c61728030da2f84f3af65d174b41380055',
    'sections.tsv': '171cd63928d0858a98b87875fc16cfe381256f99b2b4dfc8fa09c0a0cd91787a',
    'fmodex.dll': 'a63a5d0351bdd626b4c5d4951de39a8d91020b4bef75003d75b412c972c2da53',
    'fmod_event.dll': '8ce7f1ed5a0dfadbfabeff7827210a6200e597dc41672456a5c0246bba95c1c5',
}
# Conventional Windows WSOCK32 ordinals, not names read from a system DLL.
ORDINAL = {3: 'closesocket', 4: 'connect', 9: 'htons', 10: 'inet_addr', 12: 'ioctlsocket',
           16: 'recv', 18: 'select', 19: 'send', 23: 'socket', 103: 'WSAAsyncGetHostByName',
           108: 'WSACancelAsyncRequest', 111: 'WSAGetLastError', 115: 'WSAStartup', 116: 'WSACleanup'}
# Curated RVA entry seeds + exclusive analysis limits. Not inferred function extents.
WINDOWS = [
    (0x2f6c, 0x2fb6), (0x2fb6, 0x2fe1), (0x2fe1, 0x31a9), (0x31a9, 0x31bc),
    (0x31bc, 0x3210), (0x3210, 0x327a), (0x327a, 0x32f0), (0x167c8, 0x1680c),
    (0x1680c, 0x1699e), (0x17f33, 0x17f9d), (0x17f9d, 0x17fa2), (0x17fa2, 0x17fa7),
    (0x17fa7, 0x181b8), (0x181b8, 0x18cd4), (0x18cd4, 0x18cda), (0x18cda, 0x18d7c),
    (0x18d7c, 0x18dcb), (0x18dcb, 0x190ab), (0x190ab, 0x19274),
    (0x1a22a, 0x1a3c5), (0x1a3fa, 0x1a406), (0x1a4bd, 0x1a4cc), (0x1a56e, 0x1a5ab),
    (0x1d56a, 0x1d594), (0x1d594, 0x1d5b5), (0x1d953, 0x1d980), (0x1d980, 0x1d9ad),
    (0x1de3e, 0x1de62), (0x1de89, 0x1dead), (0x5625d, 0x5628e),
    (0x6d719, 0x6dc20), (0x70afd, 0x71410), (0x71410, 0x71418), (0x71418, 0x714f4),
    (0x72229, 0x7250b), (0x7250b, 0x72526), (0x73627, 0x73634), (0x73646, 0x73653),
]


def checked(path):
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != HASHES[path.name]:
        raise ValueError(f'Input differs from recorded evidence: {path.name}')
    return data


class PE:
    """Minimal PE32 table reader for the two pinned on-disk images only."""
    def __init__(self, path):
        self.data = checked(path)
        nt = self.u32(60)
        opt = nt + 24
        table = opt + self.u16(nt + 20)
        self.sections = [unpack_from('<III', self.data, table + 40*i + 12)
                         for i in range(self.u16(nt + 6))]
        self.ed = self.raw(self.u32(opt + 96))
        self.id = self.raw(self.u32(opt + 104))

    def u16(self, off):
        return unpack_from('<H', self.data, off)[0]

    def u32(self, off):
        return unpack_from('<I', self.data, off)[0]

    def raw(self, rva):
        return next(start+rva-va for va, size, start in self.sections if va <= rva < va+size)

    def string(self, rva):
        off = self.raw(rva)
        return self.data[off:self.data.index(0, off)].decode('ascii')

    def exports(self):
        addresses, names, indices = [self.raw(self.u32(self.ed+i)) for i in (28, 32, 36)]
        for i in range(self.u32(self.ed+24)):
            yield self.string(self.u32(names+4*i)), BASE+self.u32(addresses+4*self.u16(indices+2*i))

    def imports(self):
        desc = self.id
        while self.u32(desc+12):
            dll = self.string(self.u32(desc+12)).lower()
            pos = self.raw(self.u32(desc) or self.u32(desc+16))
            while entry := self.u32(pos):
                yield dll, (f'#{entry & 65535}' if entry >> 31 else self.string(entry+2))
                pos += 4
            desc += 20


def incoming(image, size):
    # Raw candidate edges; these are not instructions until matched by the window walk.
    hits = defaultdict(list)
    for m in re.finditer(rb'[\xe8\xe9]', image, 0):
        if m.start()+5 > size:
            break
        target = m.start()+5+unpack_from('<i', image, m.end())[0]
        if 0 <= target < size:
            hits[START+target].append(START+m.start())
    return hits


def walk(md, view, lo, hi):
    """Follow fallthrough/local direct branches, stop on ret or indirect jump; no call descent."""
    seen = {}
    todo = [lo]
    while todo:
        pc = todo.pop()
        if not lo <= pc < hi or pc in seen:
            continue
        for va, n, mnemonic, op in md.disasm_lite(view[pc-START:hi-START], pc):
            if va in seen:
                break
            branch = mnemonic.startswith(('j', 'loop'))
            dest = int(op, 16) if (branch or mnemonic == 'call') and op.startswith('0x') else None
            seen[va] = (n, mnemonic, op, dest)
            if branch and dest is not None:
                todo.append(dest)
            if mnemonic.startswith('ret') or mnemonic == 'jmp':
                break
        else:
            if pc not in seen or va+n != hi:
                raise ValueError(f'Incomplete decode in window {lo:#x} at {pc:#x}')
    return seen


def occurrences(data, word, order='big'):
    key = word.to_bytes(4, order)
    pos = data.find(key)
    while pos >= 0:
        yield pos
        pos = data.find(key, pos+1)


def collect(repo):
    flat = repo/'runs/inspection/fmodex'
    game = repo/'Storm Hawks Sky Race/dev/game'
    image = checked(flat/'image.bin')
    view = memoryview(image)
    def table(name):
        return csv.DictReader(checked(flat/name).decode('ascii').splitlines(), delimiter='\t')
    size = next(int(row['virtual_size']) for row in table('sections.tsv') if row['section'] == '.text')
    core = PE(game/'fmodex.dll')
    event = PE(game/'fmod_event.dll')
    names = {s for dll, s in event.imports() if dll == 'fmodex.dll'}
    exports = {s: {'va': hex(va), 'event_import': s in names} for s, va in core.exports()
               if re.match(r'\?(init|close|createStream|createSound|setNetworkProxy|setNetworkTimeout)@System@FMOD@@', s)
               or s == 'FMOD_System_Init'}
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    refs = incoming(image, size)
    decoded, owner, windows = {}, {}, {}
    for rva, limit in WINDOWS:
        lo, hi = BASE+rva, BASE+limit
        part = walk(md, view, lo, hi)
        decoded.update(part)
        owner.update(dict.fromkeys(part, lo))
        windows[hex(lo)] = {
            'end_exclusive': hex(hi), 'instruction_count': len(part),
            'calls': {hex(va): hex(dest) if dest is not None else op
                      for va, (_, mn, op, dest) in sorted(part.items()) if mn == 'call'},
            'exit_jumps': {hex(va): hex(dest) if dest is not None else op
                          for va, (_, mn, op, dest) in sorted(part.items())
                          if mn.startswith('j') and (dest is None or not lo <= dest < hi)},
        }
    slots, unmatched, transfers = [], [], []
    raw_counts = {f'{order}_{kind}': 0 for order in ('little','big') for kind in ('VA','RVA','flat')}
    for row in table('imports.tsv'):
        if row['module'].lower() != 'wsock32.dll':
            continue
        slot = BASE+int(row['iat_rva'], 0)
        num = int(row['symbol'][1:])
        record = {'iat_va': hex(slot), 'ordinal': num, 'conventional_name': ORDINAL.get(num), 'thunks': []}
        slots.append(record)
        for kind, number in [('VA',slot),('RVA',slot-BASE),('flat',slot-START)]:
            for order in ('little','big'):
                encoding = f'{order}_{kind}'
                for off in occurrences(image, number, order):
                    raw_counts[encoding] += 1
                    va = START+off-2
                    # The cached operand is NOT a runtime little-endian absolute address.
                    if (encoding != 'big_flat' or not 2 <= off <= size-4 or image[off-2:off] != b'\xff\x25'
                            or next(md.disasm_lite(view[off-2:off+4], va), ())[:3] != (va,6,'jmp')):
                        unmatched.append({'slot':hex(slot), 'offset':hex(off), 'encoding':encoding})
                        continue
                    sites = []
                    for site in refs[va]:
                        if site not in decoded or decoded[site][3] != va:
                            unmatched.append({'target':hex(va), 'rel32_candidate':hex(site)})
                            continue
                        sites.append(hex(site))
                        transfers.append({'site':hex(site), 'entry':hex(owner[site]), 'op':decoded[site][1],
                                          'thunk':hex(va), 'ordinal':num, 'iat_va':hex(slot)})
                    record['thunks'].append({'va':hex(va), 'operand_flat_offset':hex(off),
                                             'decoded_incoming':sites, 'supported_by_callers':bool(sites)})
    # Absolute references below are *raw* until qualified by instruction boundaries or table layout.
    anchors = {}
    for rva in [0x18cda,0x86048,0x93460,0x934e8,0x934dc,0x934d0,0x934c8,0x934c0,0x937d4,0x93810,
                0x938a4,0xa3e9c,0xa3ea0,0xcc430,0xcc44c,0xcc450]:
        anchors[hex(BASE+rva)] = [hex(START+p) for p in occurrences(image, rva-0x1000)]
    vt = {hex(BASE+rva): hex(START+unpack_from('>I',image,rva-0x1000)[0])
          for rva in range(0x86048,0x86064,4)}
    return {'sha256':HASHES, 'flat_start_va':hex(START), 'text_size':size,
            'packed_wsock32':[s for dll,s in core.imports() if dll == 'wsock32.dll'],
            'system_exports':exports, 'slot_word_counts':raw_counts, 'slots':slots,
            'decoded_transfers':sorted(transfers,key=lambda r:r['site']), 'unclassified_candidates':unmatched,
            'raw_big_flat_pointer_operand_vas':anchors, 'network_vtable':vt,
            'raw_entry_rel32_candidates':{va:[hex(site) for site in refs[int(va,16)]] for va in windows},
            'bounded_decode_windows':windows}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    evidence = collect(args.repo)
    args.output.mkdir(parents=True, exist_ok=True)
    (args.output/'sockets.json').write_bytes((json.dumps(evidence, indent=2)+'\n').encode('ascii'))
    print(evidence['packed_wsock32'], evidence['slot_word_counts'], len(evidence['decoded_transfers']),
          'unclassified:',len(evidence['unclassified_candidates']))
    print([(s.split('@')[0],v['va'],v['event_import']) for s,v in evidence['system_exports'].items()])
    for root in ['0x10070afd','0x1006d719','0x100181b8']:
        win = evidence['bounded_decode_windows'][root]
        print(root, win['instruction_count'], 'calls', len(win['calls']), 'indirect',
              sum(not x.startswith('0x') for x in win['calls'].values()), 'exit jumps',len(win['exit_jumps']))
