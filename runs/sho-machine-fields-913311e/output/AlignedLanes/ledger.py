"""Independent comparison of pinned literal inputs only. Run from project root."""
from collections import Counter
import csv
import gzip
import hashlib
import json
from pathlib import Path


BASE = Path('runs/sho-gap-methods-913311e')
W6 = Path('runs/sho-init-913311e/export/indexed/sho.text.jsonl.gz')
# Literal PE bytes, GPR file offset, displacement operand (if encoded), XMM number.
LOADS = {
    0x7fa999: ('0f2806', 24, None, 0),
    0x7fa99c: ('0f284e20', 24, 32, 1),
    0x7fa9a0: ('0f285640', 24, 64, 2),
    0x7fa9a4: ('0f285e60', 24, 96, 3),
    0x7faa30: ('0f2808', 0, None, 1),
}


def pinned(path, digest):
    with path.open('rb') as f:
        if hashlib.file_digest(f, 'sha256').hexdigest() != digest:
            raise ValueError(path)
    return path


def graph(base, displacement, dest):
    ptr = ['register', base, 4]
    ops = []
    if displacement is not None:
        tmp = ['unique', 26112, 4]
        ops.append(['INT_ADD', tmp, [ptr, ['const', displacement, 4]]])
        ptr = tmp
    ops.extend([['LOAD', ['unique', 42496, 16], [['space', 'ram', 0], ptr]],
                ['COPY', ['unique', 897024, 16], [['unique', 42496, 16]]]])
    for delta in (0, 4, 8, 12):
        ops.append(['COPY', ['register', 4608 + 64 * dest + delta, 4],
                    [['unique', 897024 + delta, 4]]])
    return ops


def main():
    if not __debug__:
        raise RuntimeError('assertions required')
    exe = pinned(Path('Storm Hawks Sky Race/dev/game/sho.exe'),
                 '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd')
    listing = pinned(W6, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    widths = pinned(W6.with_suffix('.gz.widths'),
                    'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f').read_bytes()
    registers = pinned(W6.with_suffix('.gz.registers.tsv'),
                       'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489')
    catalog = pinned(BASE / 'generated/sites.tsv',
                     '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b')
    packets = pinned(BASE / 'trial/packets.jsonl',
                     '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed')
    roster = pinned(BASE / 'proposed.tsv',
                    '70b600111846cff7e3b1849e49d911413c8178750607f093513853b24e471b38')
    with registers.open() as f:
        reg = {name: (int(off, 16), int(size)) for off, size, name in list(csv.reader(f, delimiter='\t'))[1:]}
    assert reg['EAX'] == (0, 4) and reg['ESI'] == (24, 4)
    for i in range(8):
        for lane, letter in enumerate('abcd'):
            assert reg[f'XMM{i}_D{letter}'] == (4608 + 64*i + 4*lane, 4)
    with roster.open() as f:
        entries = {int(r['entry'], 16) for r in csv.DictReader(f, delimiter='\t')}
    with packets.open('rb') as f:
        for line in f:
            if b'"MOVAPS"' in line:
                owner, row, _, _ = json.loads(line)
                assert owner not in entries and row[0] not in LOADS
    sites = {}
    with catalog.open() as f:
        for line in f:
            if '\tMOVAPS\t' in line:
                pc, size, count, owner, name, kind, target, reason = line.rstrip('\n').split('\t')
                key = int(pc, 16)
                assert key not in sites and name == 'MOVAPS' and not target
                sites[key] = int(size), int(count), owner, kind, reason
    assert len(sites) == 1340
    pos = 0
    copies = Counter()
    found = set()
    print('pc\tbytes\twidths_offset\twidth\tbase\tdisp8\txmm\tops\tgraph_sha256')
    with gzip.open(listing) as f, exe.open('rb') as pe:
        for line in f:
            start = pos
            pos += line.count(b'["space","ram",0]')
            if b'"MOVAPS"' not in line:
                continue
            pc, size, mnemonic, ops = json.loads(line)
            n, k, owner, kind, reason = sites.pop(pc)
            assert mnemonic == 'MOVAPS' and (size, len(ops)) == (n, k)
            # Pinned .text has RVA and file offset both 0x1000.
            pe.seek(pc - 0x400000)
            raw = pe.read(n)
            if pc not in LOADS:
                assert (kind, reason, n, k) == ('native', '', 3, 4) and start == pos
                assert raw[:2] in (b'\x0f\x28', b'\x0f\x29') and raw[2] >= 192
                copies[raw[:2].hex()] += 1
                continue
            encoded, base, disp, dest = LOADS[pc]
            assert (owner, kind, reason) == ('', 'stop', 'sse-packed-memory')
            assert raw.hex() == encoded and widths[start:pos] == b'\x04'
            expected = [pc, n, mnemonic, graph(base, disp, dest)]
            assert line.rstrip() == json.dumps(expected, separators=(',', ':')).encode()
            found.add(pc)
            print(hex(pc), encoded, start, '04', base, '-' if disp is None else disp, dest,
                  k, hashlib.sha256(line.rstrip()).hexdigest(), sep='\t')
    assert found == LOADS.keys() and not sites and pos == len(widths)
    print('# register forms:', dict(sorted(copies.items())), 'selectors:', pos)


if __name__ == '__main__':
    main()
