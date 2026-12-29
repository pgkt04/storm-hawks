"""Reproduce sparse operand evidence only. No evaluation of any game instructions."""
import argparse
from bisect import bisect_right
from collections import Counter
import csv
from hashlib import sha256
import io
from pathlib import Path
import struct
import sys


HERE = Path(__file__).resolve().parent


def pinned(path, digest):
    data = path.read_bytes()
    if sha256(data).hexdigest() != digest:
        raise ValueError(f'wrong input: {path}')
    return data


def table(data):
    return csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')


class Layout:
    def __init__(self, source):
        self.rows = {int(r['entry_va'], 16): r for r in table(source)}
        self.thunks = {owner for owner, r in self.rows.items() if r['thunk'] == '1'}
        spans = sorted((int(lo, 16), int(hi, 16), owner) for owner, r in self.rows.items()
                       for span in r['inclusive_ranges'].split(';') for lo, hi in [span.split('-')])
        self.starts, self.ends, self.owners = zip(*spans)
        assert len(self.rows) == 34277 and all(x < y for x, y in zip(self.ends, self.starts[1:]))

    def owner(self, pc):
        i = bisect_right(self.starts, pc)-1
        return self.owners[i] if i >= 0 and pc <= self.ends[i] else 0


def roster(rows):
    return sparse.HEADER + b''.join(('\t'.join(map(hex, row))+'\n').encode('ascii') for row in rows)


def rejected(fn, *args):
    try:
        fn(*args)
    except ValueError:
        return
    raise AssertionError('negative control accepted')


def check(root, write):
    w42 = root/'runs/sho-gap-methods-913311e'
    export = w42/'export'
    image = pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe', sparse.IMAGE)
    layout = Layout(pinned(export/'functions.tsv', sparse.SOURCES['functions.tsv']))
    policy = pinned(root/'tools/offline/checkpoints.tsv', '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc')
    denied = {int(r['primary_va'], 16) for r in table(policy)
              if r['image'] == 'sho' and r['if_presented'] in ('unsupported', 'gated')}
    pe, = struct.unpack_from('<I', image, 0x3c)
    optional = pe + 24
    assert struct.unpack_from('<H', image, optional)[0] == 0x10b
    base, = struct.unpack_from('<I', image, optional+28)
    iat, length = struct.unpack_from('<II', image, optional+96+12*8)
    assert base == sparse.BASE and length and not length % 4
    imports = set(range(base+iat, base+iat+length, 4))
    args = (export, image, layout, imports, denied)
    proofs = sparse.discover(*args)
    assert len(proofs) == 8
    proposal = roster(sorted(proofs.values()))
    digest = sha256(proposal).hexdigest()
    sites = sparse.collect(*args, proposal, digest)
    assert len(sites) == 24 and Counter(x[0] for x in sites.values()) == {'index': 8, 'vector': 8, 'slot': 8}
    census = list(table(pinned(w42/'output/TlsShape/operands.tsv', sparse.CENSUS)))
    prior = {int(r[col], 16) for r in census if r['w5_owner'] != '-' and r['adjacent_slot_load'] != '-'
             for col in ('vector_load', 'adjacent_index_load', 'adjacent_slot_load')}
    assert len(census) == 55 and len(prior) == 120 and prior.isdisjoint(sites)
    owned = {int(r['vector_load'], 16): int(r['w5_owner'], 16) for r in census
             if r['w5_owner'] != '-' and r['adjacent_index_load'] == r['adjacent_slot_load'] == '-'}
    assert len(owned) == 9 and set(owned)-proofs.keys() == {0x45d857}
    assert all(not layout.owner(int(r['vector_load'], 16)) for r in census if r['w5_owner'] == '-')
    # Reconcile every window against all W42 control targets, including other owners,
    # new gap packets, stopped direct transfers, and the two active switch tables.
    candidate_bytes = {a for v in owned for a in range(v-32, v+32)}
    wanted = {hex(a).encode('ascii') for a in candidate_bytes}
    sites_data = pinned(w42/'generated/sites.tsv', '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b')
    ledger, incoming = {}, {}
    for line in io.BytesIO(sites_data):
        addr, n, _, own, form, kind, target, reason = line.rstrip(b'\r\n').split(b'\t')
        if addr in wanted:
            ledger[int(addr, 16)] = int(n), int(own or b'0', 16), form.decode(), kind.decode(), reason.decode()
        if target in wanted:
            incoming.setdefault(int(target, 16), []).append(kind)
    switches = pinned(w42/'generated/switches.tsv', 'f1f6d020467566f24c6891fee0a1233b23cdc22ac243a2029c091ce1a9ba6390')
    for item in table(switches):
        for t in item['targets'].split(',')+[item['default']]:
            incoming.setdefault(int(t, 16), []).append(b'switch')
    evidence = ['pc\towner\tstatus\tfirst\tlast\tpc:bytes:selector:form:baseline:typed_sha256']
    for wanted_band, rows, _ in sparse._bands(export, image, layout, owned):
        for v, owner in wanted_band.items():
            # For the sole held observation, include both intervening stores and both companion MOVs.
            if v in proofs:
                _, _, idx, slot, *regs = proofs[v]
                assert all(sites[a] == (role, tuple(regs)) for a, role in [(idx,'index'),(v,'vector'),(slot,'slot')])
                first = min(v, idx)
            else:
                first, slot = v, 0x45d869
                assert all(any(op[0] == 'STORE' and op[2][0] == sparse.thread_view.RAM for op in rows[pc][0][3])
                           for pc in (0x45d85d, 0x45d860))
            if any(row[2] == 'PUSH' for a, (row, _, _) in rows.items() if first <= a <= slot):
                first = owner
                assert all(kind in (b'call', b'stop') for kind in incoming.get(owner, []))
            end = slot + rows[slot][0][1]
            assert not any(a in incoming for a in range(first+1, end))
            observed = []
            pc = first
            while pc < end:
                row, raw, widths = rows[pc]
                size, orig, form, kind, reason = ledger[pc]
                assert owner == orig and size == row[1] and form == row[2]
                assert (kind, reason) == (('stop', 'unknown-thread-field') if pc == v else ('native', ''))
                graph = sha256(sparse.json.dumps(row, separators=(',', ':')).encode('ascii')).hexdigest()
                observed.append(f'{pc:#x}:{raw.hex()}:{widths.hex() or "-"}:{form}:{kind}:{graph}')
                pc += size
            assert pc == end
            status = 'structural' if v in proofs else 'held-EDI-stores'
            evidence.append(f'{v:#x}\t{owner:#x}\t{status}\t{first:#x}\t{slot:#x}\t'+','.join(observed))
    assert len(evidence) == 10
    # Canonical-but-unauthorized tuple substitutions, stale pin, denied or imported observations.
    first = min(proofs)
    one = proofs[first]
    def collect(record, bound=args):
        raw = roster([record])
        return sparse.collect(*bound, raw, sha256(raw).hexdigest())
    assert sparse.collect(*args, sparse.HEADER, sha256(sparse.HEADER).hexdigest()) == {}
    assert set(collect(one)) == {first, one[2], one[3]}
    rejected(sparse.collect, *args, roster([one]), digest)
    for field in range(7):
        mutated = list(one)
        mutated[field] ^= 4
        rejected(collect, mutated)
    rejected(collect, (0x45d857,0x45d700,0x45d863,0x45d869,0,8,4))
    rejected(collect, (0x401735,0x401730,0x401730,0x40173c,4,0,8))
    rejected(collect, (0x6563c5,0x6563c0,0x6563c0,0x6563cc,4,0,8))
    rejected(collect, one, (export, image, layout, imports | {sparse.tls.INDEX_VA-3}, denied))
    rejected(collect, one, (export, image, layout, imports, denied | {one[3]-1}))
    for name, data in [('proposed.tsv', proposal), ('evidence.tsv', ('\n'.join(evidence)+'\n').encode('ascii'))]:
        path = HERE/name
        if write:
            path.write_bytes(data)
        else:
            assert path.read_bytes() == data
        print(name, sha256(data).hexdigest())
    print('55 vectors: 40 unchanged, 6 orphans, 1 intervening-store hold, 8 structural only; controls passed')


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', type=Path, default=Path('.'))
    p.add_argument('--write', action='store_true')
    options = p.parse_args()
    sys.path[:0] = [str(HERE/'tools/lift/whole'), str(options.root/'tools/lift/whole')]
    import sparse_tls as sparse
    check(options.root, options.write)
