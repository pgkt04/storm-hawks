"""Static controls: signed manifests and the independent invented-only band fixture."""
from itertools import combinations
import io
import json
from pathlib import Path
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check as v


def main():
    denied = []

    def refusal(name, run, marker):
        try:
            run()
        except ValueError as err:
            v.require(marker in str(err), f'{name}: unexpected denial: {err}')
            denied.append(name)
        else:
            raise AssertionError('accepted ' + name)

    root = Path('runs') / v.W37
    index = json.loads(v.pinned(root / 'INDEX.json', '1309cc1515235ba174efa8a04098c1d3d73418b48c172e5661a59743cfaf034f'))
    sites = v.pinned(root / 'generated/sites.tsv', v.CATALOGS[v.W37][0])
    ceiling = v.pinned(Path(sys.argv[2]), '444c7c8455ee507748b2592ec8fc1ba69fe620ad578bef77750c370bef86b5ba')
    rows = ceiling.splitlines(keepends=True)[1:]
    subsets = 0
    for count in range(len(rows)+1):
        for subset in combinations(rows, count):
            expected = {int(r.split(b'\t')[0], 16): int(r.split(b'\t')[1], 16) for r in subset}
            v.require(v.authority(v.HEADER + b''.join(subset)) == expected, 'subset drift')
            subsets += 1
    for i, label in enumerate(('pc', 'owner', 'resume', 'slot', 'reg')):
        fields = rows[0].strip().split(b'\t')
        fields[i] = hex(int(fields[i], 16) + 4).encode()
        refusal('changed_'+label, lambda: v.authority(v.HEADER + b'\t'.join(fields) + b'\n'), 'non')
    refusal('order', lambda: v.authority(v.HEADER + rows[1] + rows[0]), 'unordered')
    refusal('duplicate', lambda: v.authority(ceiling + rows[-1]), 'duplicate')
    refusal('crlf', lambda: v.authority(ceiling.replace(b'\n', b'\r\n')), 'framing')
    withheld = 0
    for row in io.BytesIO(sites):
        if b'?npos@' not in row:
            continue
        pc, size, _, owner, _, _, _, why = row.rstrip().split(b'\t')
        if int(pc, 16) in v.PROFILE:
            continue
        # Repin the actual withheld PC with plausible selectors: the PC itself must be refused.
        slots = {v.NARROW: b'0x8a434c', v.WIDE: b'0x8a4258'}
        next_pc = hex(int(pc, 16)+int(size)).encode()
        line = b'\t'.join((pc, owner or b'0x0', next_pc, slots[why], b'0x0' if size == b'5' else b'0x4')) + b'\n'
        refusal('held_'+pc.decode(), lambda: v.authority(v.HEADER + line), 'non-first-effect')
        withheld += 1
    v.require(withheld == 80 and subsets == 16, 'scope census')

    # Only these in-memory invented PE bytes are varied. No launch, host loader or IR.
    fixture = Path(sys.argv[1])
    digest = 'fa60b2f0b2983ec8768cbf24ece2f0ba1348d01c03b6129f7d80f5e741e90c17'
    raw = bytearray(v.pinned(fixture / 'band.exe', digest))
    link = v.pinned(fixture / 'band.map', 'a583a33639fbc1666e4e5d42136238fe0d99e627fcded96060ba48d1a93bf077')
    expected = index['link']['imports']
    expected['KERNEL32.dll'].remove('GetCurrentProcessId')
    expected['KERNEL32.dll'].remove('GetTickCount64')
    expected['api-ms-win-crt-math-l1-1-0.dll'].remove('ceilf')
    image = v.Image(raw, expected)
    symbols = {b'load_npos_cell': 0x13f0, b'npos_guest::find': 0x1580, b'npos_guest::rules': 0x320d0}
    for sym, address in symbols.items():
        v.require(f'{address:08x} 00000000     0                 whole::'.encode() + sym in link, 'wrong synthetic symbol')
    records = ((0x100, 0x8a434c, 0), (0x105, 0x8a4258, 4), (0x10b, 0x8a434c, 8))
    off = image.sections[b'.text'][2]

    def positive():
        # The two adjacent invented calls share the target deliberately.
        v.continuation(raw, 0x1352-off, image.ends[0x1310]-off, 0x1310, 0x100, off, 0x13f0)
        return v.active_rules(image, symbols, records)

    active = positive()

    def change(label, rva, after, marker):
        a = image.at(rva, len(after), b'.rdata' if rva >= 0x320d0 else b'.text')
        old = raw[a:a+len(after)]
        v.require(old != after, 'ineffective ' + label)
        raw[a:a+len(after)] = after
        try:
            refusal(label, positive, marker)
        finally:
            raw[a:a+len(after)] = old

    for i, key in enumerate(('pc', 'slot', 'reg')):
        change('record_'+key, 0x320d0 + 4*i, struct.pack('<I', records[1][i]), 'active npos data rows')
    for i in (8, 20, 32):
        change(f'redirected_reference_{i}', 0x1580+i+3, struct.pack('<i', 0x320dc-0x1580-i-7), 'inactive rule base')
    change('inactive_end', 0x1580+42, b'\x18', 'lookup end')
    change('stride', 0x1580+0x66, b'\x04', 'stride')
    change('null', 0x1580+0x73, b'\x01', 'predicate')
    change('bad_spill', 0x1580+19, b'\x10', 'spill')
    change('lookup_call', 0x13f0+30, bytes(4), 'PC not forwarded')
    change('missing_reload', 0x1357, b'\xba\x05\x01\x00\x00', 'Client reload')
    change('wrong_reload', 0x1357+4, b'\x20', 'Client reload')
    change('source_reload', 0x1352-6, b'\x20', 'Client reload')
    change('next_pc', 0x1357+6, b'\x0b', 'original LOAD')
    change('redirected_next', 0x1357+11, bytes(4), 'original LOAD')
    v.require(v.sha(raw) == digest and positive() == active, 'fixture drift')
    print(json.dumps({'subsets': subsets, 'withheld_refused': withheld, 'denials': denied,
                      'fixture_sha': digest, 'probe': active, 'executed_guest_or_host_image': False}, indent=2))


if __name__ == '__main__':
    main()
