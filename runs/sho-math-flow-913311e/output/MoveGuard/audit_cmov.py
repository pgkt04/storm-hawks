"""Read-only W17/W18 structural join and CMOV signature negative controls.

Run: python -I -B audit_cmov.py REPO > census.tsv. Summary goes to stderr.
No source from the evidence inputs is imported or run. No guest operand is evaluated.
"""
from bisect import bisect_right
from collections import Counter, deque
import csv
import gzip
from hashlib import file_digest
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from cmov_shape import _statement

TEXT = (0x401000, 0x8a37f7)
EXPECTED = {'CMOVA': 10, 'CMOVC': 4, 'CMOVG': 26, 'CMOVGE': 1,
            'CMOVL': 22, 'CMOVLE': 1, 'CMOVNZ': 6, 'CMOVZ': 9}
FLAGS = {'CMOVA': (512, 518), 'CMOVC': (512,), 'CMOVG': (518, 519, 523),
         'CMOVGE': (519, 523), 'CMOVL': (519, 523), 'CMOVLE': (518, 519, 523),
         'CMOVNZ': (518,), 'CMOVZ': (518,)}


def scalar_controls(node):
    """Yield single-field mutants; builds only lists on the changed path."""
    if type(node) is list:
        for i, child in enumerate(node):
            for kind, other in scalar_controls(child):
                yield kind, node[:i] + [other] + node[i + 1:]
    elif type(node) is int:
        yield 'numeric-field', node ^ 1
        yield 'numeric-type', float(node)
        if node in (0, 1):
            yield 'boolean-alias', bool(node)
    elif type(node) is str:
        yield 'name', node + '_'
    else:
        assert node is None
        yield 'branch-output', ['register', 0, 4]


def controls(row, raw, widths):
    pc, size, form, ops = row
    for cat, bad in scalar_controls(ops):
        yield cat, [pc, size, form, bad], raw, widths
    for i, op in enumerate(ops):
        for cat, bad in [('dropped-op', ops[:i] + ops[i+1:]),
                         ('extra-op', ops[:i] + [op] + ops[i:])]:
            yield cat, [pc, size, form, bad], raw, widths
        if i:
            yield 'reordered-op', [pc, size, form, ops[:i-1] + [op, ops[i-1]] + ops[i+1:]], raw, widths
    for i in range(len(raw)):
        for bit in range(8):
            yield 'encoding-bit', row, raw[:i] + bytes((raw[i] ^ (1 << bit),)) + raw[i+1:], widths
    for b in (b'', b'\x04', b'\x08', b'\x04\x04', bytearray(widths), None):
        if type(b) is not bytes or b != widths:
            yield 'selector', row, raw, b
    for val in (raw[:-1], b'\x66' + raw, b'\x67' + raw, b'\xf0' + raw, raw + b'\x90'):
        yield 'extent-or-prefix', [pc, len(val), form, ops], val, widths
    for k, val in ((0, pc+1), (0, TEXT[0]-1), (0, TEXT[1]-size+1), (0, float(pc)),
                   (1, size-1), (1, float(size)), (2, 'CMOVP')):
        yield 'record', row[:k] + [val] + row[k+1:], raw, widths
    # A previously unseen register pair stays refused even with coherent graph.
    if size == 3:
        bad = list(ops); bad[-4] = ['COPY', ops[-4][1], [['register', 0, 4]]]
        bad[-1] = ['COPY', ['register', 0, 4], ops[-1][2]]
        yield 'unwitnessed-register', [pc, size, form, bad], raw[:2] + b'\xc0', widths
    elif size == 5:
        # Move the unconditional load below the architectural skip.
        yield 'conditional-load', [pc, size, form, ops[:1]+ops[2:-1]+ops[1:2]+ops[-1:]], raw, widths
    elif size == 7:
        bad = [['COPY', ops[0][1], [['const', ops[0][2][0][1], 4]]], *ops[1:]]
        yield 'absolute-not-memory', [pc, size, form, bad], raw, widths


def pinned(path, sha):
    with path.open('rb') as f:
        assert file_digest(f, 'sha256').hexdigest() == sha, path
    return path


def main(repo):
    w17 = repo / 'runs/sho-shutdown-913311e/export'
    p = pinned(w17 / 'indexed/sho.text.jsonl.gz', 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a')
    w = pinned(Path(str(p)+'.widths'), 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f').read_bytes()
    img = pinned(repo / 'Storm Hawks Sky Race/dev/game/sho.exe', '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd').read_bytes()
    owners = pinned(w17 / 'functions.tsv', '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc')
    ranges = []
    with owners.open(encoding='utf-8') as f:
        for r in csv.DictReader(f, delimiter='\t'):
            for span in r['inclusive_ranges'].split(';'):
                lo, hi = (int(x, 16) for x in span.split('-'))
                ranges.append((lo, hi, int(r['entry_va'],16)))
    ranges.sort(); starts = [lo for lo, _, _ in ranges]
    def owner(pc, size):
        i = bisect_right(starts, pc) - 1
        return ranges[i][2] if i >= 0 and pc+size-1 <= ranges[i][1] else 0

    cursor = 0; counts = Counter(); mutations = Counter(); reads = Counter(); producer = Counter()
    # Reverse join from the byte interval at every listed boundary. Skip only
    # literal legacy prefixes inside that interval; no decoding or guest flow.
    prefixes = frozenset(bytes.fromhex('26 2e 36 3e 64 65 66 67 f0 f2 f3'))
    named = 0; by_bytes = 0; boundaries = 0
    history = deque(maxlen=4); receipts = {}; seen = set(); wanted = set()
    with gzip.open(p, 'rb') as f:
        for line in f:
            end = cursor + line.count(b'["space",')
            comma = line.index(b','); second = line.index(b',', comma+1)
            at = int(line[1:comma])-0x400000; stop = at + int(line[comma+1:second]); first = at
            while first < stop and img[first] in prefixes:
                first += 1
            encoded = first+1 < stop and img[first] == 0x0f and 0x40 <= img[first+1] <= 0x4f
            labeled = line.startswith(b'"CMOV', second+1)
            assert encoded == labeled, hex(at + 0x400000)
            boundaries += 1; named += labeled; by_bytes += encoded
            if labeled:
                row = json.loads(line); pc, size, form, ops = row
                widths = w[cursor:end]; raw = img[pc-0x400000:pc-0x400000+size]
                assert _statement(row, raw, widths, TEXT) is not None, hex(pc)
                counts[form] += 1; reads[size] += 1; seen.add(raw)
                for kind, r, data, selectors in controls(row, raw, widths):
                    assert _statement(r, data, selectors, TEXT) is None, (hex(pc),kind)
                    mutations[kind] += 1
                # Lexically adjacent native CMP/TEST writer, not a reachability/dominance claim.
                between = []; target = pc; own = owner(pc, size)
                for before in reversed(history):
                    va, n, name, graph = json.loads(before)
                    assert va + n == target and owner(va, n) == own
                    target = va; wanted.add(va)
                    if name in ('CMP','TEST'):
                        flags = {dst[1]: (op, inputs) for op,dst,inputs in graph
                                 if dst and dst[0]=='register' and dst[2]==1}
                        for offset in FLAGS[form]:
                            op, inputs = flags[offset]
                            if name=='TEST' and offset in (512,523):
                                assert (op,inputs)==('COPY',[['const',0,1]])
                            else:
                                assert op == {512:'INT_LESS',523:'INT_SBORROW',519:'INT_SLESS',518:'INT_EQUAL'}[offset]
                        producer[name] += 1
                        break
                    assert name in ('MOV','PUSH','LEA','FSTP')
                    assert not any(dst == ['register',off,1] for _,dst,_ in graph for off in FLAGS[form])
                    between.append(name)
                else:
                    raise AssertionError(('no adjacent producer', hex(pc)))
                assert pc not in receipts
                receipts[pc] = (own,size,len(ops),form,raw.hex(), widths.hex() or '-',cursor,name,va,','.join(reversed(between)) or '-')
                wanted.add(pc)
            history.append(line); cursor = end
    assert cursor == len(w) and counts == EXPECTED and reads == {3:75,5:2,7:2}
    assert named == by_bytes == sum(counts.values()) and boundaries == 1422697
    sites = pinned(repo/'runs/sho-lifetime-913311e/generated/sites.tsv','3f725c0ea07e78d91d9de0040440913798b6ce2b4fe3305061aa0457c0b09806')
    cat = {}
    with sites.open('rb') as f:
        header = next(f).strip().split(b'\t'); assert header[0] == b'va'
        # Keep only exact lines for producer/CMOV joins, plus any other CMOV stop.
        keys = {hex(pc).encode('ascii') for pc in wanted}
        for line in f:
            key = line.partition(b'\t')[0]
            if key in keys or b'\tCMOV' in line:
                parts = line.rstrip(b'\r\n').decode('ascii').split('\t'); pc=int(parts[0],16)
                cat[pc] = parts
                if pc not in receipts:
                    assert pc in wanted and parts[5]=='native', parts
    assert set(cat) == wanted
    print('pc\towner\tmnemonic\tbytes\tsize\tops\twidths\twidths_offset\tw18_reason\tlexical_writer\twriter_pc\tintervening')
    for pc,(own,size,n,form,data,widths,off,writer,va,between) in receipts.items():
        _, a, b, own18, form18, kind, target, why = cat[pc]
        assert (size,n,own,form,'stop','',f'instruction:{form}') == (int(a),int(b),int(own18 or '0',16),form18,kind,target,why)
        print(f'{pc:#x}\t{own:#x}\t{form}\t{data}\t{size}\t{n}\t{widths}\t{off}\t{why}\t{writer}\t{va:#x}\t{between}')
    print(json.dumps(dict(sites=sum(counts.values()), boundaries=boundaries, byte_candidates=by_bytes,
                          owners=len({x[0] for x in receipts.values() if x[0]}),
                          orphan_sites=sum(not x[0] for x in receipts.values()),
                          encodings=len(seen), forms=counts, sizes=reads, writers=producer,
                          mutations=mutations, total_rejected=sum(mutations.values())),
                     sort_keys=True),file=sys.stderr)


if __name__ == '__main__':
    main(Path(sys.argv[1]))
