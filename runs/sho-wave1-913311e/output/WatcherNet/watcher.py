"""Static WatcherNub evidence for the pinned client. Never imports package code."""
import argparse
import csv
import hashlib
import json
import re
import struct
from bisect import bisect_right
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs

CLIENT = 'Storm Hawks Sky Race/dev/game/sho.exe'
CENSUS = 'runs/sho-wave0-913311e/output/client-functions.tsv'
SHA256 = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
BASE = 0x400000
# Hand-seeded bounds, half open. Vtable and literal roots absent from W0's census.
SEEDS = [(0x41fbc0, 0x41fbe2), (0x7b3890, 0x7b3894), (0x7b4040, 0x7b4062),
         (0x88f100, 0x88f125), (0x891920, 0x891939), (0x898b90, 0x898ba9),
         (0x8a2ab0, 0x8a2ace)]
# Address-based labels are local inferences, not symbols provided by the client.
TARGETS = {
    0x7b3fd0: 'singleton', 0x7b3f10: 'construct outer', 0x7b3da0: 'construct nub',
    0x7b38d0: 'construct handler', 0x7b3870: 'install handler', 0x7b3890: 'handle',
    0x7b4040: 'outer virtual callback', 0x7b39d0: 'receiveRequest',
    0x7b3900: 'send wrapper', 0x48c840: 'receive wrapper', 0x7b3c20: 'control',
    0x7b3730: 'machined notification', 0x7b3e00: 'teardown nub',
    0x7b3f90: 'deleting destructor', 0x8a2ab0: 'exit callback',
    0x422e70: 'Device/App slot +8', 0x42f350: 'loading callback',
    0x43dfb0: 'socket wrapper', 0x43e020: 'bind wrapper',
    0x7cc550: 'temporary endpoint', 0x7cbf60: 'machined transaction',
    0x7cbc90: 'machined send', 0x7b4c00: 'separate Mercury path',
    0x6958ee: 'socket thunk', 0x6958f4: 'bind thunk',
    0x695918: 'recvfrom thunk', 0x82ad9e: 'sendto thunk',
}
ORDINALS = {2: 'bind', 3: 'closesocket', 6: 'getsockname', 8: 'htonl', 9: 'htons', 17: 'recvfrom',
            18: 'select', 19: 'send', 20: 'sendto', 21: 'setsockopt', 23: 'socket'}
# Selected machine decisions; not a trace or recovered source.
SITES = {
    'frame': '401696 4016a4 42ade9 42adf4 42ae09 42ae0e 42ae3d 42ae50 42ae53 42aefb 621be1 621be8 62336b 88f102 88f107 88f112 41fbdf 422efc 422f06',
    'loading': '42f94b 42f97c 42f9d4 42f9f5 42fafc 42fb0c 4c3c20 4c3511 4c351d 42f37c 42f383 42f38b 42f391 42f393 42f39d 42f66b',
    'lifetime': '7b3ff5 7b3ffb 7b3ffd 7b4003 7b4010 7b4015 7b401a 7b4022 7b3f3a 7b3f3f 7b3f44 7b3f55 7b3f5b 7b3f68 7b3db1 7b3db4 7b3db7 7b3dd5 7b3de8 7b3deb 7b38d6 7b38dc 7b3870 7b388a',
    'receive': '7b3890 7b4043 7b4048 7b404c 7b4058 7b39e1 7b39e5 7b39e7 7b39f8 7b39fc 7b3a21 7b3a53 7b3a57 7b3a5b 48c841 48c848 48c8c9 48c903 7b3aa2 7b3b0f 7b3b61 7b3bd9 7b3b91 7b3b9d',
    'control': '7b3c41 7b3c44 7b3c49 7b3c53 7b3c58 7b3c5f 7b3d04 7b3d10 7b3d1a 7b3d28 7b3d30 7b3d35 7b3d5e 7b3d62 7b3d69 7b3906 7b390b 7b3995 7b39b8',
    'teardown': '8a2ac4 8a2ac9 7b3fa6 880b76 7b3e2c 7b3e33 7b3e39 7b3e40 7b3e44 7b3e47 7b3e4c 7b3e53 7b3e58 7b3e75 7b3ea4',
    'temporary': '7b3781 7b380f 7b3814 7b3819 7b381b 7b381c 7b3822 7cc597 7cc5a1 7cc5aa 7cc5b6 7cc5bd 7cc5d0 7cc5dc 7cc618 43e02e 43e04b 43e071 43e0ad',
    'separate_logger': '43ee5f 43ee75 43ee9a 43eea3 43ef25 43ef3c 7c2496 7c24f8 7c2193 7c05e4 7c05ec 7c05f8 7cbfa5 7cbfbb 7cbfd3 7cc049 7cc052 7cc05d 7cbd68 7cc0de',
    'peer_discovery': '891920 891925 89192a 891934',
    'address_query': '7b3768 7b3773 7b3615 7b365e 82ad92',
    'script_binding': '898b90 898b95 898b9a 898ba4 6f7690 6f7697 6f769c',
}


def measure(repo):
    data = (repo / CLIENT).read_bytes()
    if hashlib.sha256(data).hexdigest() != SHA256:
        raise ValueError('Expected the Wave 0 sho.exe SHA-256')
    pe = struct.unpack_from('<I', data, 60)[0]
    # Pinned PE32: .text, .rdata, and initialized .data have raw offset == RVA.
    sections = [struct.unpack_from('<8sIIII', data, pe + 248 + n * 40) for n in range(3)]
    if any(rva != raw for _, _, rva, _, raw in sections):
        raise ValueError('Unexpected section mapping')
    _, size, start, _, _ = sections[0]
    end = sections[-1][4] + sections[-1][3]

    def u32(va):
        return struct.unpack_from('<I', data, va - BASE)[0]

    def pointers(target):
        pattern = re.compile(re.escape(struct.pack('<I', target)))
        return [hex(BASE + m.start()) for m in pattern.finditer(data, start, end)]

    ranges = [(a, b, a, 'manual') for a, b in SEEDS]
    with (repo / CENSUS).open(encoding='utf8', newline='') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            for pair in row['inclusive_ranges'].split(';'):
                lo, hi = (int(s, 16) for s in pair.split('-'))
                ranges.append((lo, hi + 1, int(row['entry_va'], 16), 'W0'))
    ranges.sort()
    starts = [r[0] for r in ranges]
    decoder = Cs(CS_ARCH_X86, CS_MODE_32)
    decoded = {}

    def locate(ip):
        lo, hi, fn, basis = ranges[bisect_right(starts, ip) - 1]
        if not lo <= ip < hi:
            raise ValueError(f'No decode range for {ip:x}')
        if lo not in decoded:
            decoded[lo] = {a: (op, args) for a, _, op, args in decoder.disasm_lite(data[lo-BASE:hi-BASE], lo)}
        op, args = decoded[lo][ip]
        return {'owner': hex(fn), 'basis': basis, 'insn': (op + ' ' + args).rstrip()}

    incoming = {hex(t): {'label': label, 'absolute_candidates': pointers(t), 'direct': {}}
                for t, label in TARGETS.items()}
    for m in re.compile(b'[\xe8\xe9]').finditer(data, start, start + size - 4):
        ip = BASE + m.start()
        target = (ip + 5 + u32(ip + 1)) & 0xffffffff
        if target in TARGETS:
            hit = locate(ip)
            if hit['insn'] not in (f'call {target:#x}', f'jmp {target:#x}'):
                raise ValueError(f'Unresolved branch candidate at {ip:x}')
            incoming[hex(target)]['direct'][hex(ip)] = hit

    imports = {}
    desc = BASE + 0x606d58
    oft, name, ft = [u32(desc + k) for k in (0, 12, 16)]
    if data[name:name + 6].upper() != b'WS2_32':
        raise ValueError('Wrong descriptor')
    for i in range(24):
        ordinal = u32(BASE + oft + i * 4) ^ 0x80000000
        if ordinal in ORDINALS:
            slot = BASE + ft + i * 4
            imports[hex(slot)] = {'ordinal': ordinal, 'label': ORDINALS[ordinal],
                                  'absolute_candidates': pointers(slot)}
    literals = {hex(t): hits for t in range(0xa6ebf8, 0xa6ec99) if (hits := pointers(t))}
    tables = [0x8a4af8, 0x8a552c, 0x8a6268, 0xa163bc, 0xa16304, 0xa0d160,
              0x8a869c, 0x8a86a4, 0x8c6500,
              0x8b4c20, 0x989754, 0x989758, 0x989548, 0x98954c, 0x989550, 0x989554]
    return {'client': CLIENT, 'sha256': SHA256, 'census': CENSUS, 'va_base': hex(BASE),
            'rel32_scope_half_open': [hex(BASE + start), hex(BASE + start + size)],
            'absolute_scope_half_open': [hex(BASE + start), hex(BASE + end)],
            'manual_half_open': [[hex(a), hex(b)] for a, b in SEEDS],
            'incoming': incoming, 'selected_ws2_slots': imports,
            'singleton_literal_hits': literals, 'table_dwords': {hex(t): hex(u32(t)) for t in tables},
            'binding_labels': {hex(t): data[t-BASE:data.index(b'\0', t-BASE)].decode('ascii')
                               for t in (0x8ccdd4, 0x8ab228, 0x8d1a8c, 0x8b1ce8)},
            'sites': {k: {hex(a): locate(a) for a in map(lambda x: int(x, 16), v.split())}
                      for k, v in SITES.items()}}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    parser.add_argument('output_dir', type=Path)
    args = parser.parse_args()
    report = measure(args.repo)
    args.output_dir.mkdir(parents=True, exist_ok=True)
    (args.output_dir / 'watcher.json').write_bytes((json.dumps(report, indent=2) + '\n').encode('ascii'))
    print('Selected sites:', sum(map(len, report['sites'].values())),
          'direct branches:', sum(len(v['direct']) for v in report['incoming'].values()),
          'singleton literals:', len(report['singleton_literal_hits']))
