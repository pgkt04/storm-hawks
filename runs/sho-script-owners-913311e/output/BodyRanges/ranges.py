"""W22 static body geometry. No guest execution, policy, or table approval."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
from dataclasses import dataclass, field, replace
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct
import sys

B = 0x400000
LO, HI = 0x401000, 0x8A37F7
W1 = 'runs/sho-wave1-913311e/output/EngineTypes/'
W6 = 'runs/sho-init-913311e/export/indexed/'
W17 = 'runs/sho-shutdown-913311e/export/'
W20 = 'runs/sho-window-contracts-913311e/'
FILES = {
    'pe': ('Storm Hawks Sky Race/dev/game/sho.exe', '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'),
    'members': (W1+'members.tsv', 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397'),
    'protocols': (W1+'protocols.tsv', 'd8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c'),
    'intervals': ('runs/sho-wave2-913311e/derived/coverage/intervals.tsv', '010bec3980d1cb3edcb82ef3956c5daa810c8db6409f4ef8110b2d789376bfd9'),
    'index6': (W6+'index.json', 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'),
    'ir': (W6+'sho.text.jsonl.gz', 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'),
    'bands': (W6+'sho.text.jsonl.gz.tsv', '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'),
    'widths': (W6+'sho.text.jsonl.gz.widths', 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'),
    'owners': (W17+'functions.tsv', '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc'),
    'index20': (W20+'INDEX.json', '287953566e07e0acb30d3f7885dfba909a0d9a49a8e5db771d99e2962338304e'),
    'sites': (W20+'generated/sites.tsv', '6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7'),
    'policy': (W20+'source/tools/offline/checkpoints.tsv', '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc'),
}


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def rows(path):
    with path.open(encoding='utf8', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t')


def inputs(repo):
    paths = {}
    for name, (relative, pin) in FILES.items():
        path = repo / relative
        with path.open('rb') as f:
            require(hashlib.file_digest(f, 'sha256').hexdigest() == pin, f'pin mismatch: {relative}')
        paths[name] = path
    index = json.loads(paths['index20'].read_bytes())
    require(index['source_snapshot']['tools/offline/checkpoints.tsv'] == FILES['policy'][1], 'checkpoint index')
    index = json.loads(paths['index6'].read_bytes())
    require(index['sha256'] == FILES['pe'][1], 'image binding')
    for kind in ('ir', 'bands', 'widths'):
        require(index['artifacts'][paths[kind].name] == FILES[kind][1], 'indexed IR artifact')
    offset = width = 0
    for band in rows(paths['bands']):
        require((offset, width) == (int(band['file_offset']), int(band['widths_offset'])), 'sidecar discontinuity')
        offset += int(band['compressed_bytes'])
        width += int(band['widths_bytes'])
    require((offset, width) == (paths['ir'].stat().st_size, paths['widths'].stat().st_size), 'sidecar length')
    return paths


def handlers(raw):
    """Collect veto addresses from exception metadata, including both SEH4 scope forms."""
    def words(va, count):
        return struct.unpack_from(f'<{count}I', raw, va-B)

    pe, = words(B+60, 1)
    opt = B+pe+24
    require(words(opt+28, 1) == (B,) and words(opt+224+8, 2) == (HI-LO, LO-B), 'PE text layout')
    cfg, = words(opt+96+10*8, 1)
    tab, n = words(B+cfg+64, 2)
    safe = {B+x for x in words(tab, n)}
    installs = {B+m.start():words(B+m.start()+1, 1)[0] for m in re.finditer(rb'\x68....\x64\xa1\0\0\0\0', raw, re.S)}
    require(safe == set(installs.values()) and len(safe) == len(installs) == n == 6870, 'handler installer discrepancy')
    frames = set(installs)
    unwind, catch = set(), set()
    infos = 0
    for m in re.finditer(rb'[\x20-\x22]\x05\x93\x19', raw):
        infos += 1
        _, states, mapping, tries, blocks = words(B+m.start(), 5)
        for k in range(states):
            action = words(mapping+k*8, 2)[1]
            if action:
                unwind.add(action)
        for k in range(tries):
            count, table = words(blocks+k*20+12, 2)
            for j in range(count):
                catch.add(words(table+j*16+12, 1)[0])
    require((infos, len(unwind), len(catch)) == (6869, 14773, 1457), 'FuncInfo coverage')
    # A scope pointer is pushed immediately before either a common SEH4 prologue
    # call, or an inline PUSH of that prologue's registered handler.
    scopes = set()
    for m in re.finditer(rb'\x68....\x64\xff\x35\0\0\0\0', raw, re.S):
        helper = B+m.start()
        eh, = words(helper+1, 1)
        if eh not in safe:
            continue
        for i in re.finditer(rb'(?=\x68....[\xe8\x68]....)', raw, re.S):
            p = B+i.start()
            d, = words(p+6, 1)
            if (raw[i.start()+5] == 0xe8 and (p+10+d) & 0xffffffff == helper) or (raw[i.start()+5] == 0x68 and d == eh):
                scopes.add(words(p+1, 1)[0])
                frames.add(p)
    seh = set()
    for scope in scopes:
        pos = scope+16
        while True:
            parent, filt, addr = words(pos, 3)
            if parent != 0xfffffffe or not LO <= addr < HI:
                break
            seh.add(addr)
            if filt:
                seh.add(filt)
            pos += 12
    all_eh = safe | unwind | catch | seh
    require((len(scopes), len(seh), len(all_eh)) == (9, 16, 23116) and all(LO <= a < HI for a in all_eh), 'SEH4 coverage')
    return all_eh, frames


@dataclass(frozen=True, slots=True)
class Site:
    va: int
    end: int
    kind: str
    target: int = 0
    owner: int = 0


@dataclass
class Evidence:
    raw: bytes
    anchors: dict = field(default_factory=lambda: defaultdict(set))
    # Every unowned site, plus its adjacent boundaries (the latter may be owned).
    sites: dict = field(default_factory=dict)
    before: dict = field(default_factory=dict)
    following: dict = field(default_factory=dict)
    ordinary: set = field(default_factory=set)
    handler: set = field(default_factory=set)
    frames: set = field(default_factory=set)
    parents: set = field(default_factory=set)
    residual: list = field(default_factory=list)
    checkpoint: set = field(default_factory=set)
    refs: dict = field(default_factory=lambda: defaultdict(set))


# These are metadata schemas only. No operand is evaluated or followed as code.
CONTROL = {'CALL', 'CALLIND', 'BRANCH', 'CBRANCH', 'BRANCHIND', 'RETURN', 'CALLOTHER'}
JCC = ('JO', 'JNO', 'JC', 'JNC', 'JZ', 'JNZ', 'JBE', 'JA', 'JS', 'JNS', 'JP', 'JNP', 'JL', 'JGE', 'JLE', 'JG')
SP, IP = ['register', 16, 4], ['register', 644, 4]
SPACE = ['space', 'ram', 0]


def relative(a, code):
    n, op = len(code), code[0]
    if n == 5 and op in (0xe8, 0xe9):
        name, displacement = ('CALL' if op == 0xe8 else 'JMP'), code[1:]
    elif n == 2 and (op == 0xeb or 0x70 <= op <= 0x7f):
        name, displacement = ('JMP' if op == 0xeb else JCC[op-0x70]), code[1:]
    elif n == 6 and op == 0x0f and 0x80 <= code[1] <= 0x8f:
        name, displacement = JCC[code[1]-0x80], code[2:]
    else:
        return '', 0
    return name, a+n+int.from_bytes(displacement, 'little', signed=True)


def classify(a, code, mnemonic, ops, kind, target, reason, encoded):
    controls = [op for op in ops if op[0] in CONTROL]
    if any(op[0] in ('CALLIND', 'BRANCHIND') for op in controls):
        return 'indirect-control'
    if mnemonic == 'RET':
        if (kind, target, reason) != ('ret', 0, '') or not (code == b'\xc3' or (len(code) == 3 and code[0] == 0xc2)):
            return 'bad-ret'
        expected = [['LOAD', IP, [SPACE, SP]], ['INT_ADD', SP, [SP, ['const', 4, 4]]]]
        if len(code) == 3:
            expected.append(['INT_ADD', SP, [SP, ['const', int.from_bytes(code[1:], 'little'), 4]]])
        expected.append(['RETURN', None, [IP]])
        return 'ret' if ops == expected else 'bad-ret'
    if encoded[0]:
        if encoded != (mnemonic, target) or not target:
            return 'direct-target-mismatch'
        dest = ['ram', target, 4]
        if mnemonic == 'CALL':
            expected = [['INT_SUB', SP, [SP, ['const', 4, 4]]],
                        ['STORE', None, [SPACE, SP, ['const', a+len(code), 4]]],
                        ['CALL', None, [dest]]]
            if ops != expected:
                return 'bad-call'
            return 'call' if (kind, reason) == ('stop', 'call-unowned-resume') else 'other-call-stop'
        if mnemonic == 'JMP':
            if ops != [['BRANCH', None, [dest]]]:
                return 'bad-jump'
            if (kind, reason) == ('stop', 'out-of-body-branch'):
                return 'tail'
            return 'jump' if (kind, reason) == ('branch', '') else 'other-jump-stop'
        if (kind, reason) != ('branch', '') or len(controls) != 1 or controls[0] is not ops[-1]:
            return 'bad-conditional'
        op, out, args = controls[0]
        return 'conditional' if op == 'CBRANCH' and out is None and len(args) == 2 and args[0] == dest else 'bad-conditional'
    if controls or target or mnemonic.startswith(('J', 'CALL', 'RET', 'LOOP')):
        return 'unclassified-control'
    return 'linear' if (kind, reason) == ('native', '') and ops else 'unsupported-site'


def load(paths):
    raw = paths['pe'].read_bytes()
    handlers_set, frames = handlers(raw)
    e = Evidence(raw, handler=handlers_set, frames=frames)
    # Older coverage never confers ownership. Only a wholly residual interval
    # can qualify, excluding EH bodies, jump/index data, thunks and padding.
    limit = LO
    for r in rows(paths['intervals']):
        low, high = int(r['lo'], 16), int(r['hi_exclusive'], 16)
        require(limit == low < high <= HI, 'interval coverage')
        if r['label'] == 'residual':
            e.residual.append((low, high))
        limit = high
    require(limit == HI, 'short interval coverage')
    witnesses = {}
    for r in rows(paths['members']):
        for role in ('getter', 'setter'):
            if r[role+'_va']:
                a, w, owner = (int(r[key], 16) for key in (role+'_va', role+'_literal_va', 'writer_va'))
                e.anchors[a].add((role, w, owner))
                witnesses[w] = a, owner
    for r in rows(paths['protocols']):
        e.anchors[int(r['target_va'], 16)].add(('protocol', int(r['cell_va'], 16), int(r['type_va'], 16)))
    primary = set()
    for r in rows(paths['policy']):
        if r['image'] == 'sho':
            primary.add(int(r['primary_va'], 16))
            e.checkpoint.update(int(a, 16) for a in r['additional_evidence_vas'].split() if a != '-')
    e.checkpoint.update(primary)
    spans = []
    entries = set()
    for r in rows(paths['owners']):
        entry = int(r['entry_va'], 16)
        entries.add(entry)
        if r['thunk'] == '0':
            e.ordinary.add(entry)
        for span in r['inclusive_ranges'].split(';'):
            low, high = span.split('-')
            spans.append((int(low, 16), int(high, 16)+1, entry))
    spans.sort()
    require((len(entries), len(spans), len(e.ordinary)) == (34206, 35855, 34048), 'owner count')
    occupied = bytearray(HI-LO)
    last = LO
    for low, high, _ in spans:
        require(last <= low < high <= HI, 'ownership overlap')
        occupied[low-LO:high-LO] = b'\x01' * (high-low)
        last = high
    for va in frames:
        i = bisect_right(spans, (va, HI+1, HI))-1
        if i >= 0 and va < spans[i][1]:
            e.parents.add(spans[i][2])
    spans.append((HI, HI, 0))
    # Keep independent raw, typed and generated direct sources. Filter only
    # known owned or non-text destinations from the reference index.
    def add(dst, category, src):
        if LO <= dst < HI and not occupied[dst-LO]:
            e.refs[dst].add((category, src))

    view = memoryview(raw)
    for phase in range(4):
        slab = view[phase:len(raw)-(len(raw)-phase)%4]
        for idx, (dst,) in enumerate(struct.iter_unpack('<I', slab)):
            if LO <= dst < HI and not occupied[dst-LO]:
                add(dst, 'word', B+phase+4*idx)
    previous = None
    ptr = nrows = total = owned = 0
    heads = set()
    with paths['sites'].open(encoding='ascii') as sites, gzip.open(paths['ir'], 'rt', encoding='ascii') as ir:
        next(sites)
        for line, record in zip(sites, ir, strict=True):
            address, size, count, owner, name, kind, dest, reason = line.rstrip('\n').split('\t')
            a, n, mnemonic, ops = json.loads(record)
            end = a+n
            require((a,n,mnemonic,len(ops)) == (int(address,16),int(size),name,int(count)), 'W6/W20 mismatch')
            require(LO <= a < end <= HI and (previous is None or previous.end <= a), 'overlapping listing')
            while spans[ptr][1] <= a:
                ptr += 1
            low, high, known = spans[ptr]
            own = int(owner, 16) if owner else 0
            if own:
                require(low <= a < end <= high and own == known, 'owner mismatch')
                owned += n
                if a == own:
                    heads.add(own)
            else:
                require(end <= low, 'unowned W17 overlap')
            t = int(dest, 16) if dest else 0
            nrows += 1
            total += n
            if a in primary:
                e.checkpoint.update(x for x in (own, t) if x)
            if t:
                add(t, 'ledger', a)
            code = raw[a-B:end-B]
            encoded = relative(a, code)
            if encoded[0]:
                add(encoded[1], 'encoded', a)
            category = classify(a, code, name, ops, kind, t, reason, encoded) if not own or name in ('RET', 'JMP') else 'owned'
            site = Site(a, end, category, t, own)
            if not own:
                e.sites[a] = site
                if a in e.anchors:
                    e.before[a] = previous
            if previous is not None and not previous.owner:
                e.following[previous.end] = a
            previous = site
            if a in witnesses:
                d, o = witnesses[a]
                require(own == o and name == 'MOV' and n == 5 and 0xb8 <= code[0] <= 0xbf and
                        int.from_bytes(code[1:], 'little') == d and
                        ops == [['COPY', ['register', (code[0]-0xb8)*4, 4], [['const', d, 4]]]], 'witness shape')
            for op, out, args in ops:
                if out and out[0] in ('ram', 'const'):
                    add(out[1], 'operand', a)
                for index, arg in enumerate(args):
                    space, value, _ = arg
                    if space not in ('ram', 'const') or not LO <= value < HI or occupied[value-LO]:
                        continue
                    if index == 0 and op in ('BRANCH', 'CBRANCH', 'CALL') and space == 'ram':
                        add(value, 'typed', a)
                    elif op == 'STORE' and index == 2 and value == end and category == 'call':
                        add(value, 'resume', a)
                    else:
                        add(value, 'operand', a)
    require((nrows, total, owned, len(e.sites)) == (1422697, 4409493, 4078918, 95298) and entries == heads, 'listing coverage')
    e.anchors = {a:aliases for a,aliases in e.anchors.items() if a in e.sites}
    require((len(e.anchors),sum(len(v) for v in e.anchors.values())) == (688, 966), 'candidate coverage')
    require(sum(any(role == 'protocol' for role,_,_ in v) for v in e.anchors.values()) == 21, 'protocol coverage')
    return e


class Hold(Exception):
    def __init__(self, reason, where, source=0):
        self.reason, self.where, self.source = reason, where, source


def fence(raw, first, last):
    if not 0 <= last-first <= 15 or raw[first-B:last-B] != b'\xcc' * (last-first):
        raise Hold('unproved-padding', first, last)


def inspect(e, root):
    prev = e.before.get(root)
    if root % 16:
        raise Hold('unaligned-entry', root)
    if not prev or prev.kind not in ('ret', 'jump', 'tail'):
        raise Hold('prior-not-closed', prev.va if prev else root)
    if prev.kind != 'ret' and (prev.target not in e.ordinary or prev.target in e.handler or prev.target in e.checkpoint):
        raise Hold('prior-jump-unproved', prev.va, prev.target)
    fence(e.raw, prev.end, root)

    # Traverse metadata edges only, never evaluate predicates. Require a finite
    # forward DAG: both conditional successors must be included and every sink
    # must be a RET. No edge may acquire another root, not even as a shared tail.
    seen, pending = set(), [root]
    size, end = 0, root
    counts = Counter()
    while pending:
        a = pending.pop()
        if a in seen:
            continue
        if a != root and a in e.anchors:
            raise Hold('second-root', a)
        site = e.sites.get(a)
        if site is None or site.owner:
            raise Hold('not-vacant-start', a)
        seen.add(a)
        size += site.end-a
        end = max(end, site.end)
        counts[site.kind] += 1
        if site.kind == 'ret':
            continue
        if site.kind in ('jump', 'conditional'):
            if site.target <= a:
                raise Hold('nonforward-branch', a, site.target)
            pending.append(site.target)
            if site.kind == 'jump':
                continue
        elif site.kind == 'call':
            if site.target not in e.ordinary:
                raise Hold('not-ordinary-entry', a, site.target)
            if site.target in e.checkpoint or site.target in e.handler:
                raise Hold('guarded-callee', a, site.target)
            if site.target in e.parents:
                raise Hold('eh-parent-callee', a, site.target)
        elif site.kind != 'linear':
            raise Hold(site.kind, a, site.target)
        pending.append(site.end)
    if not counts['ret'] or end-root != size:
        raise Hold('noncontiguous-reachability', root, end)
    i = bisect_right(e.residual, (root, HI+1))-1
    if i < 0 or end > e.residual[i][1]:
        raise Hold('nonresidual-interval', root, end)
    after = e.following.get(end)
    if after is None:
        raise Hold('no-next-site', end)
    if after == end and after not in e.anchors and after not in e.ordinary:
        raise Hold('unseparated-successor', end)
    fence(e.raw, end, after)
    expected = set()
    for role, witness, _ in e.anchors[root]:
        if role == 'protocol':
            expected.add(('word', witness))
        else:
            expected.update((('word', witness+1), ('operand', witness)))
    for va in range(prev.end, after):
        if va in e.handler or va in e.frames:
            raise Hold('handler-alias', va)
        if va in e.checkpoint:
            raise Hold('checkpoint-alias', va)
        for cat, source in sorted(e.refs.get(va, ())):
            if va == root and (cat, source) in expected:
                expected.remove((cat, source))
                continue
            if root < va < end and source in seen and va in seen:
                origin = e.sites[source]
                if cat in ('typed', 'ledger', 'encoded') and origin.kind in ('jump','conditional') and origin.target == va:
                    continue
                if cat == 'resume' and origin.kind == 'call' and origin.end == va:
                    continue
            scope = 'entry' if va == root else 'interior' if root < va < end else 'padding'
            raise Hold(scope+'-'+cat, va, source)
    if expected:
        raise Hold('missing-entry-witness', root, min(expected)[1])
    return end, (prev.va, prev.end, after, len(seen), counts['ret'], counts['jump']+counts['conditional'], counts['call'])


def analyze(e):
    accepted, refusals = {}, {}
    lines = ['entry\tend_exclusive\tprior\tprior_end\tnext\tsites\treturns\tbranches\tcalls']
    high = 0
    for root in sorted(e.anchors):
        try:
            end, proof = inspect(e, root)
        except Hold as h:
            refusals[root] = (h.reason, h.where, h.source)
        else:
            require(root >= high, 'accepted overlap')
            high = accepted[root] = end
            lines.append('\t'.join([hex(root), hex(end), *map(hex,proof[:3]), *map(str,proof[3:])]))
    return accepted, refusals, lines


def tsv(lines):
    return ('\n'.join(lines)+'\n').encode('ascii')


def proposal(data, pin, accepted, anchors):
    if pin is not None:
        require(hashlib.sha256(data).hexdigest() == pin, 'proposal hash')
    header = 'entry\tend_exclusive\trole\twitness\towner'
    lines = data.decode('ascii').splitlines()
    require(lines and lines[0] == header and tsv(lines) == data, 'proposal encoding/header')
    last = 0
    for row in lines[1:]:
        a, b, role, w, o = row.split('\t')
        entry, end, witness, owner = map(lambda s: int(s, 16), (a,b,w,o))
        require(row == '\t'.join((hex(entry),hex(end),role,hex(witness),hex(owner))), 'noncanonical proposal row')
        require(entry > last and accepted.get(entry) == end, 'not an admitted extent: '+a)
        require((role,witness,owner) in anchors[entry], 'not a W1 witness: '+a)
        last = entry
    return len(lines)-1


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repo', type=Path, default=Path.cwd())
    parser.add_argument('--emit', action='store_true', help='write evidence next to this script')
    parser.add_argument('--proposed', type=Path)
    parser.add_argument('--proposal-sha256')
    parser.add_argument('--controls', action='store_true')
    args = parser.parse_args()
    if args.controls:
        require(not (args.emit or args.proposed or args.proposal_sha256), 'controls are standalone')
        controls()
        return
    require(not args.proposal_sha256 or args.proposed, 'missing --proposed')
    e = load(inputs(args.repo))
    accepted, refused, proof = analyze(e)
    extents = tsv(['entry\tend_exclusive']+[f'{a:#x}\t{b:#x}' for a,b in accepted.items()])
    excluded = tsv(['entry\treason\tlocation\trelated']+[
        f'{a:#x}\t{why}\t{loc:#x}\t'+(hex(src) if src else '') for a,(why,loc,src) in refused.items()])
    summary = {
        'authorization': 'none', 'pins': {name: pin for name,(_,pin) in FILES.items()},
        'roots': len(e.anchors), 'accepted': len(accepted), 'bytes': sum(b-a for a,b in accepted.items()),
        'protocol': sum(any(role == 'protocol' for role,_,_ in e.anchors[a]) for a in accepted),
        'handlers': len(e.handler), 'frame_sites': len(e.frames), 'eh_parents': len(e.parents),
        'checkpoint_vetoes': len(e.checkpoint),
        'holds': dict(Counter(h[0] for h in refused.values())),
        'extents_sha256': hashlib.sha256(extents).hexdigest(), 'excluded_sha256': hashlib.sha256(excluded).hexdigest(),
    }
    if args.proposed:
        summary['checked_rows'] = proposal(args.proposed.read_bytes(), args.proposal_sha256, accepted, e.anchors)
    report = json.dumps(summary, sort_keys=True, indent=2)+'\n'
    if args.emit:
        out = Path(__file__).parent
        for name, blob in [('extents.tsv', extents), ('excluded.tsv', excluded), ('evidence.tsv', tsv(proof)), ('summary.json', report.encode())]:
            (out/name).write_bytes(blob)
    print(report, end='')


def controls():
    """Original, inert metadata fixtures. No real files or guest operations."""
    r, w, owner, callee = B+32, B+97, B+96, B+128
    def fixture():
        e = Evidence(bytes([0xcc])*160, ordinary={callee}, residual=[(r,r+10)])
        e.before[r] = Site(r-4, r-3, 'ret')
        e.following[r+10] = r+16
        e.anchors[r].add(('getter', w, owner))
        e.refs[r] = {('word', w+1), ('operand', w)}
        e.refs[r+7].update({('typed', r), ('ledger', r), ('encoded', r), ('resume', r+2)})
        for cell in [Site(r,r+2,'conditional',r+7), Site(r+2,r+7,'call',callee),
                     Site(r+7,r+9,'linear'), Site(r+9,r+10,'ret')]:
            e.sites[cell.va] = cell
        return e

    base = fixture()
    require(inspect(base,r) == (r+10,(r-4,r-3,r+16,4,1,1,1)), 'fixture closed tile')
    protocol = fixture()
    protocol.anchors[r] = {('protocol', w, owner)}
    protocol.refs[r] = {('word', w)}
    require(inspect(protocol,r)[0] == r+10, 'protocol fixture')
    bad = []
    def mutation(reason):
        e = fixture()
        bad.append((reason,e))
        return e

    mutation('prior-not-closed').before[r] = Site(r-4,r-3,'linear')
    mutation('prior-jump-unproved').before[r] = Site(r-4,r-3,'tail',r+9)
    mutation('unproved-padding').raw = bytes(160)
    mutation('unproved-padding').following[r+10] = r+27
    mutation('unseparated-successor').following[r+10] = r+10
    mutation('no-next-site').following.clear()
    mutation('indirect-control').sites[r+2] = Site(r+2,r+7,'indirect-control')
    mutation('tail').sites[r+9] = Site(r+9,r+10,'tail',callee)
    mutation('other-call-stop').sites[r+2] = Site(r+2,r+7,'other-call-stop',callee)
    mutation('not-ordinary-entry').ordinary.clear()
    mutation('guarded-callee').checkpoint.add(callee)
    mutation('eh-parent-callee').parents.add(callee)
    mutation('handler-alias').handler.add(r+4)
    mutation('handler-alias').frames.add(r+5)
    mutation('checkpoint-alias').checkpoint.add(r+9)
    mutation('second-root').anchors[r+7].add(('getter',w,owner))
    mutation('not-vacant-start').sites.pop(r+7)
    mutation('not-vacant-start').sites[r+9] = replace(base.sites[r+9], owner=callee)
    mutation('not-vacant-start').sites[r] = replace(base.sites[r], target=r+8)
    mutation('nonforward-branch').sites[r] = replace(base.sites[r], target=r)
    mutation('noncontiguous-reachability').sites[r] = replace(base.sites[r], kind='jump')
    mutation('nonresidual-interval').residual = [(r,r+9)]
    mutation('missing-entry-witness').refs[r].remove(('word', w+1))
    mutation('entry-word').refs[r].add(('word',w+6))
    mutation('interior-operand').refs[r+4].add(('operand',callee))
    mutation('interior-word').refs[r+1].add(('word',w+11))
    mutation('padding-word').refs[r-1].add(('word',w+11))
    mutation('interior-resume').refs[r+9].add(('resume',r+2))
    for category in ('ledger','typed','encoded'):
        mutation('interior-'+category).refs[r+9].add((category,callee))
    for reason,e in bad:
        try:
            inspect(e,r)
        except Hold as h:
            require(h.reason == reason, f'fixture expected {reason}, got {h.reason}')
        else:
            raise ValueError('fixture accepted: '+reason)

    header = 'entry\tend_exclusive\trole\twitness\towner'
    row = f'{r:#x}\t{r+10:#x}\tgetter\t{w:#x}\t{owner:#x}'
    data = tsv([header,row])
    accepted = {r:r+10}
    require(proposal(data,hashlib.sha256(data).hexdigest(),accepted,base.anchors) == 1, 'positive manifest')
    altered = [tsv([header,row,row]), data.replace(b'getter',b'setter'), data.replace(b'0x40002a',b'0x400029'),
               data.replace(b'0x400061',b'0x400062'), data.replace(b'\n',b'\r\n'), data[:-1]]
    for blob in [*altered, data]:
        try:
            proposal(blob,'0'*64 if blob == data else None,accepted,base.anchors)
        except ValueError:
            continue
        raise ValueError('accepted hostile manifest')
    print(json.dumps({'synthetic_positive':3, 'body_refusals':len(bad), 'manifest_refusals':len(altered)+1}))


if __name__ == '__main__':
    try:
        main()
    except (ValueError, OSError, KeyError, struct.error) as exc:
        sys.exit('REFUSED: '+str(exc))
