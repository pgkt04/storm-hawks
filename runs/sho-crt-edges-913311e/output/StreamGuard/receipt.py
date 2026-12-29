"""Pinned static receipt for StreamWords. Reads tables, listing rows and PE headers as data only."""
import csv
import gzip
import hashlib
import json
from pathlib import Path
import struct
import sys

PINS = {
    'Storm Hawks Sky Race/dev/game/sho.exe': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'runs/sho-effects-913311e/generated/sites.tsv': '62738a69afb48174ea38128af439b2f31772a0d85388d504dbdc72a9817f0ff0',
    'runs/sho-methods-913311e/export/functions.tsv': '6ad64025814a80a6416749c2a557eb5bca113faadf3cdc3f86beab4ae132e759',
    'tools/lift/whole/bootstrap_files.hpp': '04a075dfd2d34d7a35ec984e25540ccbad75e8b0d7627a41b57e4503135fa104',
    'tools/lift/guest_memory.hpp': 'f7e41e22292de32f3f0911e001d35d9d61e4f4c4d215597cc3cfbd9156fe9f50',
}
SITES = {
    0x419c0e: 'import:MSVCR80.dll!fopen', 0x41a0bf: 'not-near-direct-call', 0x41a0e4: 'not-near-direct-call',
    0x41a0e7: 'import:MSVCR80.dll!ftell', 0x41a0f8: 'not-near-direct-call', 0x41a23e: 'import:MSVCR80.dll!fread',
    0x41a115: 'import:MSVCR80.dll!fclose', 0x41a193: 'import:MSVCR80.dll!fclose',
    0x41a27a: 'import:MSVCR80.dll!fclose', 0x404371: 'not-near-direct-call', 0x4043ab: 'not-near-direct-call',
    0x419ec4: 'import:KERNEL32.dll!GetFileAttributesExA', 0x41a0d9: None,
}
STREAMS, MUTEXES = (0x90000000, 0x91000000), (0xd4000000, 0xd5000000)


def need(ok, why):
    if not ok:
        raise ValueError(why)


def pinned(root, name):
    data = (root / name).read_bytes()
    need(hashlib.sha256(data).hexdigest() == PINS[name], 'unreviewed ' + name)
    return data


def main(root):
    exe, table, _, _, _ = [pinned(root, name) for name in PINS]
    pe = struct.unpack_from('<I', exe, 0x3c)[0]
    flags = struct.unpack_from('<H', exe, pe + 22)[0]
    base, size = struct.unpack_from('<I', exe, pe + 52)[0], struct.unpack_from('<I', exe, pe + 80)[0]
    need(not flags & 0x20, 'large-address-aware image')
    ranges = {'image': (base, base + size), 'stack': (0x100000, 0x200000), 'command': (0x300000, 0x301000),
              'heap': (0x20000000, 0x21000000), 'loader/thread': (0x7ffd8000, 0x7ffdf000), 'mutex words': MUTEXES}
    for name, (lo, hi) in ranges.items():
        need(hi <= STREAMS[0] or lo >= STREAMS[1], 'collides with ' + name)

    rows = {int(r['va'], 16): r for r in csv.DictReader(table.decode().splitlines(), delimiter='\t')}
    states = {}
    for va, reason in SITES.items():
        r = rows[va]
        need(r['kind'] == 'stop' and (reason is None or r['reason'] == reason), f'{va:x} is not the reviewed stop')
        states[f'{va:x}'] = r['reason']

    listing = {}
    with gzip.open(root / 'runs/sho-init-913311e/export/indexed/sho.text.jsonl.gz', 'rt') as lines:
        for line in lines:
            if line.startswith('['):
                r = json.loads(line)
                if 0x419bb0 <= r[0] < 0x41a2c0:
                    listing[r[0]] = r
                elif r[0] >= 0x41a2c0:
                    break
    # Straight-line rows only: stop at control flow or when EAX has been replaced.
    # Reports the first mention of EAX after each fclose, not a whole-program proof.
    after = {}
    for va in (0x41a115, 0x41a193, 0x41a27a):
        pc, seen = va + listing[va][1], 'undetermined'
        while pc in listing:
            _, length, name, ops = listing[pc]
            if any(op[0] in ('CALL', 'CALLIND', 'BRANCH', 'CBRANCH', 'RETURN', 'BRANCHIND') for op in ops):
                break
            reads = any(ref[0] == 'register' and ref[1] < 4 for op in ops for ref in op[2])
            writes = any(op[1] == ['register', 0, 4] for op in ops)
            if reads or writes:
                seen = f'{"read" if reads else "replaced"} at {pc:x} {name}'
                break
            pc += length
        after[f'{va:x}'] = seen
    print(json.dumps({'large_address_aware': False, 'stream_band': [hex(x) for x in STREAMS],
                      'disjoint_from': {k: [hex(x) for x in v] for k, v in ranges.items()},
                      'w12_stops': states, 'fclose_eax': after, 'grants': []}, indent=1))


main(Path(sys.argv[1]))
