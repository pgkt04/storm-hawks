"""Inventory raw-pcode flow sites. Reads static records, never executable inputs."""
import argparse
from array import array
from bisect import bisect_right
from collections import Counter, defaultdict
from contextlib import contextmanager
import csv
import gzip
import hashlib
import json
from pathlib import Path
import tempfile

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
DIRECT = {'BRANCH', 'CBRANCH', 'CALL'}
COMPUTED = {'BRANCHIND', 'CALLIND', 'RETURN'}
FLOW = DIRECT | COMPUTED
OBSERVED = FLOW | {'CALLOTHER', 'UNIMPLEMENTED'}
MAX_VA = 1 << 32
LENGTH_HEX = b'0123456789abcdef'


def hexva(n):
    return f'{n:08x}' if n is not None else '-'


def tsv(f):
    return csv.writer(f, delimiter='\t', lineterminator='\n')


def filehash(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f, 'sha256').hexdigest()


class Owners:
    def __init__(self, path):
        ranges = []
        with path.open(encoding='utf-8-sig', newline='') as f:
            for row in csv.DictReader(f, delimiter='\t'):
                entry = int(row['entry_va'], 16)
                for part in row['inclusive_ranges'].split(';'):
                    lo, hi = (int(n, 16) for n in part.split('-'))
                    if not 0 <= lo <= hi < MAX_VA:
                        raise ValueError(f'invalid W0 fragment: {part}')
                    ranges.append((lo, hi, entry))
        ranges.sort()
        if any(ranges[i][1] >= ranges[i+1][0] for i in range(len(ranges)-1)):
            raise ValueError('overlapping W0 fragments: cannot claim unique ownership')
        self.starts = [r[0] for r in ranges]
        self.ranges = ranges

    def owner(self, va):
        i = bisect_right(self.starts, va) - 1
        return self.ranges[i][2] if i >= 0 and va <= self.ranges[i][1] else None


def context(root):
    by_va = defaultdict(set)
    hashes = {}
    sources = sorted(root.glob('mcp-*.json'))
    manifests = sorted(root.glob('*/manifest.json'))
    if not sources or not manifests:
        raise ValueError('missing W1 MCP results or collection manifests')
    for p in sources + manifests:
        data = p.read_bytes()
        j = json.loads(data)
        label = p.relative_to(root).as_posix()
        hashes[label] = hashlib.sha256(data).hexdigest()
        if p.name == 'manifest.json':
            if j['sha256'] != IMAGE:
                raise ValueError(f'wrong image SHA: {label}')
            for r in j['functions']:
                if not r['error'] and r.get('file') and r.get('sha256'):
                    by_va[int(r['va'], 16)].add('pseudo:' + p.parent.name)
        else:
            if j['input'] != IMAGE:
                raise ValueError(f'wrong image SHA: {label}')
            for r in j['results']:
                if not r['error'] and (r.get('body_size') or 0) > 0:
                    # 'address' is the actual discovered function; not the seed request.
                    by_va[int(r['address'], 16)].add(p.stem)
    return {a: ','.join(sorted(v)) for a, v in by_va.items()}, hashes


class Listing:
    def __init__(self):
        self.starts = array('I')
        self.sizes = bytearray()

    def add(self, va, size):
        if type(va) is not int or type(size) is not int or not (0 < size <= 15 and 0 <= va <= MAX_VA - size):
            raise ValueError('invalid x86 instruction range')
        if self.starts and self.starts[-1] + self.sizes[-1] > va:
            raise ValueError('overlapping or unsorted instruction rows')
        self.starts.append(va)
        self.sizes.append(size)

    def backing(self, va):
        i = bisect_right(self.starts, va) - 1
        if i >= 0 and self.starts[i] == va:
            return 'listed-start'
        if i >= 0 and self.starts[i] + self.sizes[i] > va:
            return 'listed-interior'
        return 'not-listed'


def hint(mn):
    # Signal only; a mnemonic never supplies an address or opaque semantics.
    return mn.startswith(('J', 'LOOP', 'CALL', 'RET', 'IRET')) or mn in {'INT', 'INT1', 'INT3', 'INTO', 'HLT', 'SYSCALL', 'SYSRET', 'SYSENTER', 'SYSEXIT'}


@contextmanager
def collector(owners, gaps, spool, listing, counters):
    counts = counters['totals']
    counts['w0_unowned_instruction_starts'] = 0
    gap = None

    def emit_gap():
        start, end, sizes = gap
        gaps.writerow((hexva(start), hexva(end), len(sizes), sizes.decode('ascii')))

    def accept(row):
        nonlocal gap
        va, size, mn, ops = row
        listing.add(va, size)
        if not isinstance(mn, str) or not isinstance(ops, list):
            raise ValueError(f'bad instruction record at {va:x}')
        counts['instructions'] += 1
        counts['instruction_bytes'] += size
        counts['pcode_ops'] += len(ops)
        end = va + size
        owner = owners.owner(va)
        if gap and (owner is not None or va != gap[1]):
            emit_gap()
            gap = None
        if owner is None:
            counts['w0_unowned_instruction_starts'] += 1
            sizes = gap[2] if gap else bytearray()
            sizes.append(LENGTH_HEX[size])
            gap = (gap[0] if gap else va, end, sizes)
        found = called = False
        for idx, (op, _, inputs) in enumerate(ops):
            if op in OBSERVED:
                if op in FLOW and not inputs:
                    raise ValueError(f'missing flow operand at {va:x}:{idx}')
                spool.write(json.dumps((va, size, mn, owner, idx, len(ops), op, inputs[0] if inputs else None), separators=(',', ':')) + '\n')
                found |= op in FLOW
                called |= op in ('CALL', 'CALLIND')
        if not found and hint(mn.upper()):
            spool.write(json.dumps((va, size, mn, owner, None, len(ops), 'MNEMONIC_ONLY', None)) + '\n')
        counts['instructions_with_flow_ops'] += found
        counts['instructions_with_call_ops'] += called

    yield accept
    if gap:
        emit_gap()


def classify(op, node, idx, nops, end):
    # (target class, VA if statically named, local p-code index if named)
    if op in COMPUTED:
        return 'computed-unknown', None, None
    if op not in DIRECT:
        return 'opaque', None, None
    space, offset, width = node
    if space == 'ram' and type(offset) is int and 0 <= offset < MAX_VA:
        return 'direct-ram', offset, None
    if op in ('BRANCH', 'CBRANCH') and space == 'const' and type(width) is int and 1 <= width <= 8 and type(offset) is int:
        modulus = 1 << (8 * width)
        if 0 <= offset < modulus:
            dest = idx + (offset if offset < modulus//2 else offset - modulus)
            if dest == nops:
                return 'local-end', end, dest
            if 0 <= dest < nops:
                return 'local-op', None, dest
            return 'local-out-of-range', None, dest
    return 'unknown-address-form', None, None


@contextmanager
def inventory(w0, w1, out, *, wire_digest=None):
    """Use `with inventory(Path(...), Path(...), Path(...)) as accept: accept(row)`.

    On normal exit finalize target backing and publish TSVs, then the summary.
    No results from this invocation are published on input/analysis errors.
    """
    owners = Owners(w0)
    w1labels, hashes = context(w1)
    listing = Listing()
    counters = {k: Counter() for k in ('totals', 'op_sites', 'target_classes', 'ram_operand_backing', 'ram_w0_relation', 'call_target_classes')}
    out.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=out) as stage:
        stage = Path(stage)
        with (stage/'unowned.tsv').open('w', newline='', encoding='utf-8') as uf, tempfile.TemporaryFile(mode='w+t', dir=stage, encoding='utf-8', newline='\n') as spool:
            gaps = tsv(uf)
            gaps.writerow(('first_start_va', 'last_instruction_end_exclusive', 'instruction_count', 'lengths_hex'))
            with collector(owners, gaps, spool, listing, counters) as accept:
                yield accept
            spool.seek(0)
            with (stage/'flow_sites.tsv').open('w', newline='', encoding='utf-8') as f:
                sites = tsv(f)
                sites.writerow(('site_va','op_index','insn','op','source_w0','source_w1_exact','source_w0_owner_w1','operand','target_class','target_va','local_index','target_backing','target_w0','target_w1_exact','target_w0_owner_w1','target_w0_relation','false_successor','false_backing'))
                for line in spool:
                    va, size, mn, src, idx, nops, op, node = json.loads(line)
                    kind, target, local = classify(op, node, idx, nops, va+size)
                    backing = listing.backing(target) if target is not None else '-'
                    dst = owners.owner(target) if target is not None else None
                    alternate = alt_back = '-'
                    if op == 'CBRANCH':
                        if idx+1 < nops:
                            alternate, alt_back = f'op:{idx+1}', 'local-op'
                        else:
                            alternate, alt_back = 'va:'+hexva(va+size), listing.backing(va+size)
                    counters['op_sites'][op] += 1
                    counters['target_classes'][kind] += 1
                    relation = '-'
                    if kind == 'direct-ram':
                        if dst is None:
                            relation = 'unowned'
                        else:
                            relation = ('same' if dst == src else 'other' if src is not None else 'from-unowned') + ('-entry' if dst == target else '-body')
                        counters['ram_operand_backing'][backing] += 1
                        counters['ram_w0_relation'][relation] += 1
                    if op in ('CALL','CALLIND'):
                        counters['call_target_classes'][kind+'/'+backing] += 1
                    sites.writerow((hexva(va), idx if idx is not None else '-', mn, op, hexva(src), w1labels.get(va,'-'), w1labels.get(src,'-'), json.dumps(node,separators=(',',':')) if node else '-',kind,hexva(target), local if local is not None else '-',backing, hexva(dst),w1labels.get(target,'-'),w1labels.get(dst,'-'),relation,alternate,alt_back))
        summary = dict(counters, jsonl_sha256=wire_digest.hexdigest() if wire_digest is not None else None, w0_sha256=filehash(w0), w1_sha256=hashes, w1_image_sha256=IMAGE, w1_exact_address_count=len(w1labels), listing_scope='Only listed instruction starts back a native destination; no reachability, indirect resolution or executable coverage inferred.')
        (stage/'flow_summary.json').write_text(json.dumps(summary, indent=2, sort_keys=True)+'\n', encoding='utf-8')
        for name in ('flow_sites.tsv','unowned.tsv','flow_summary.json'):
            (stage/name).replace(out/name)


def analyze(rows_file, w0, w1, out):
    digest = hashlib.sha256()
    with inventory(w0, w1, out, wire_digest=digest) as accept, gzip.open(rows_file, 'rb') as stream:
        for line in stream:
            digest.update(line)
            accept(json.loads(line))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ('rows_gz','w0_functions_tsv','w1_shared','outdir'):
        parser.add_argument(arg, type=Path)
    a = parser.parse_args()
    analyze(a.rows_gz, a.w0_functions_tsv, a.w1_shared, a.outdir)
    print(a.outdir/'flow_summary.json')
