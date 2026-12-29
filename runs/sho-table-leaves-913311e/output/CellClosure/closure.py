"""Negative W26 static cross-reference screen. No positive admission or execution."""
import argparse
from bisect import bisect_left
from collections import Counter, defaultdict
import gzip
import hashlib
import importlib.util
import json
from pathlib import Path
import re
import struct
import sys

HERE = Path(__file__).resolve().parent
RUN = Path('runs')
W13 = RUN/'sho-methods-913311e/output/TableEvidence'
W22 = RUN/'sho-script-owners-913311e'
W23 = RUN/'sho-data-ops-913311e'
COV = RUN/'sho-wave2-913311e/derived/coverage'
ARCHIVE = W22/'export/indexed/sho.text.jsonl.gz'
INDEX = '6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8'
SITES = '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d'
OWNERS = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
EXPOSURE = W22/'output/ExposureGate/exposure.py'
PINS = {
    W13/'confidence.tsv': '746cca59ca1138aa504461cac7ab91fd3632ad9e53395dbb188cce15cb2d2649',
    W13/'ranked.tsv': '34fafe040f5b191f271f2473b6f6984c5ddebd53d370d3f90c2b407527c55be0',
    W13/'cells.tsv': 'f61cb8bc59dd051d7dc8c97ff4d387a308ac73d1389d87d4782ccc95ac74d7ac',
    W13/'installers.tsv': '2437a5cfe364c69ff7dff003f457fc2eedbe866b4fdcd374391e077425ba6e9e',
    COV/'seeds.tsv': '8a9cf16af0b4cf90f8099cfc6e174ede3cd4c9c02d031c752fa35143c4149b17',
    COV/'intervals.tsv': '010bec3980d1cb3edcb82ef3956c5daa810c8db6409f4ef8110b2d789376bfd9',
    COV/'funclets.tsv': '9bc6a86729ef9dce977a1faf3b790a354549dd5a792420bce4bee6086b6bbfd6',
    COV/'eh_stubs.tsv': '1cda4a539f3d6bb9eb8eca1ec2de4f3a55c95ed4005848865ee0d94e2beb31c8',
    EXPOSURE.with_name('census.json'): 'b155240d0a7f1b98bf3e9f252c6f845f96d87de7d92879f5952ae9244bb9d8a0',
}
HEADER = 'entry\tend_exclusive\tcell\trun_start\trun_end\n'
REGISTER = 0x694c8c
REGS = ('eax','ecx','edx','ebx','esp','ebp','esi','edi')


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


# Pin the trusted W22 metadata readers before import. Never load the image as code.
require(hashlib.sha256(EXPOSURE.read_bytes()).hexdigest() ==
        '530a4431ffd1dd964cca79e55a01b22330bf3dc508c050487bb4eb6ed24e16ed', 'W22 reader')
spec = importlib.util.spec_from_file_location('w22_static', EXPOSURE)
e = importlib.util.module_from_spec(spec)
spec.loader.exec_module(e)
num = e.num


def table(path):
    return e.tab(e.pinned(path, PINS[path]))


def ledger(args):
    index = json.loads(e.pinned(W23/'INDEX.json', INDEX))
    base = e.Ledger(W23/'generated', OWNERS, index['integrity']['generated/generated.json'])
    require(base.pins['sites.tsv'] == SITES and
            e.functions(e.pinned(W22/'export/functions.tsv', OWNERS))[0] == base.func, 'W23 seals')
    if args.baseline:
        successor = e.Ledger(args.baseline, OWNERS)
        e.check_later(base, successor, args.baseline_sha)
        return base, successor
    return base, base


def stable_inputs(old, new, code, installers):
    # A later lowering outside the evidence set is not a new witness. The W22
    # check_later comparison has already required identical sites and targets.
    if old is new:
        return
    for pc, edge in old.program.edges.items():
        if edge[2]:
            require(new.program.edges.get(pc) == edge, f'{pc:#x}: lost typed edge')
    for before, after in zip(old.lines(), new.lines(), strict=True):
        if before != after:
            pc = int(before[:before.index(b'\t')], 16)
            require(pc not in code and pc not in installers, f'{pc:#x}: changed evidence site')


def manifest(raw, roots):
    text = raw.decode('ascii')
    require(text.startswith(HEADER) and text.endswith('\n') and '\r' not in text, 'manifest header/LF')
    spans = {}; last = 0
    for line in text[len(HEADER):].splitlines(keepends=True):
        require(line.endswith('\n'), 'non-LF manifest row')
        line = line[:-1]
        a, z, cell, b, end = map(e.canon, line.split('\t'))
        require(last <= a < z <= e.HIGH and roots.get(a) == (cell, b, end), 'overlap or non-tier-2 tuple')
        spans[a] = z; last = z
    return spans


def sources():
    def key(r):
        return tuple(num(r[k]) for k in ('cell', 'run_start', 'run_end'))
    ranked = {num(r['entry']): r for r in table(W13/'ranked.tsv')}
    roots = {}
    for r in table(W13/'confidence.tsv'):
        if r['tier'] != '2-repeated-store':
            continue
        a = num(r['entry']); row = ranked[a]
        require(a not in roots and key(r) == key(row) and row['listing'] == 'listed' and
                row['status'] == 'anchored' and r['known'] == row['known'] and
                r['source'] == row['installer'] and r['owner'] == row['installer_owner'], 'W13 source')
        roots[a] = key(r)
    require(len(roots) == 260 and len({b for _, b, _ in roots.values()}) == 117, 'tier cohort')
    return roots, ranked


def site_scan(base, ranked, roots, wanted, proposed):
    """Vacant envelopes, not extents. Include unowned target rows and predecessor fallthrough."""
    sites = {}; prior = {}; ends = {}; refs = []; special = defaultdict(set)
    last = active = 0; prev = None
    for line in base.lines():
        v, n, _, owner, m, k, t, _ = line.split(b'\t')
        pc = int(v, 16); end = pc+int(n)
        if pc != last or owner or pc in ranked:
            active = 0
        if pc in roots:
            require(not owner, 'occupied tier start')
            active = pc
            if pc == last and prev[1] not in (b'RET', b'JMP'):
                prior[pc] = prev[0]
        target = num(t)
        if active or pc in wanted:
            sites[pc] = (end, num(owner), m, k, target)
        if active:
            ends[active] = end
        if target:
            refs.append((pc, target))
        if k in (b'initializer', b'service', b'invoke', b'bind', b'data') or target == REGISTER:
            label = 'registration' if target == REGISTER else k.decode()
            special[label].update((pc, end, target))
        prev = (pc, m); last = end
    require(ends.keys() == roots.keys(), 'missing listed starts')
    if proposed is not None:
        for a, z in proposed.items():
            require(z <= ends[a], f'{a:#x}: hole, old owner or second root')
            pc = a
            while pc < z:
                end, owner, m, kind, t = sites[pc]
                require(not owner and end <= z and kind in (b'native', b'branch', b'ret') and
                        m != b'CALL' and (kind != b'branch' or (pc < t < z and t in sites)) and
                        (not t or kind == b'branch'), f'{pc:#x}: nonleaf, partial or external transfer')
                pc = end
            require(m == b'RET' and kind == b'ret', f'{a:#x}: no closing RET')
    return sites, prior, proposed if proposed is not None else ends, refs, special


def destination(row):
    if row['source_kind'] not in ('head', 'field'):
        return None
    reg, offset = row['destination'].split('+')
    return reg, num(offset)


def ambiguous(dest, other):
    return dest is None or other is None or dest[0] == other[0] or abs(dest[1]-other[1]) < 4


def matching_store(raw, b, dest):
    reg, disp = dest
    mod, ext, rm = raw[1] >> 6, (raw[1] >> 3) & 7, raw[1] & 7
    return (raw[0] == 0xc7 and not ext and mod < 3 and rm not in (4, 5) and
            reg == REGS[rm] and
            len(raw) == 6+(0,1,4)[mod] and disp >= 0 and not disp % 4 and
            int.from_bytes(raw[2:-4], 'little', signed=True) == disp and
            int.from_bytes(raw[-4:], 'little') == b)


def store_graph(record, literal):
    # Compare exact node identity and fields only. Do not evaluate expressions.
    pc, size, mnemonic, ops = record
    operand, b, (reg, disp) = literal
    if mnemonic != 'MOV' or pc+size-4 != operand or len(ops) != 2+bool(disp):
        return False
    dst = ['register', 4*REGS.index(reg), 4]
    if disp:
        op, out, args = ops[0]
        if (op != 'INT_ADD' or out[0] != 'unique' or out[2] != 4 or
                sorted(args) != sorted([dst,['const',disp,4]])):
            return False
        dst = out
    copy, store = ops[-2:]; tmp = copy[1]
    return (tmp[0] == 'unique' and tmp[2] == 4 and tmp != dst and
            copy == ['COPY',tmp,[['const',b,4]]] and
            store == ['STORE',None,[['space','ram',0],dst,tmp]])


def tables(base, pe, roots, sites, installs, flag):
    members = defaultdict(list); by_owner = defaultdict(list); by_base = defaultdict(list)
    for a, (_, b, _) in roots.items():
        members[b].append(a)
    for r in installs:
        by_owner[num(r['owner'])].append((num(r['base']), destination(r)))
        by_base[num(r['base'])].append(r)
    cells = {num(r['cell']): r for r in table(W13/'cells.tsv')}
    watch = {}; literals = {}; exclusive = []; counts = Counter()
    for b, entries in members.items():
        z = roots[entries[0]][2]
        def hold(kind, detail):
            for a in entries:
                flag(a, kind, detail)
        require(0x8a68e0 <= b < z and not (b | z) & 3, 'unaligned run')
        for a in entries:
            c, _, end = roots[a]
            require(b <= c < z == end and not c%4 and pe.words(c, 1) == (a,), 'wrong root cell')
        for va in range(b, z):
            require(va not in watch, 'overlapping tables')
            watch[va] = b
        words = pe.words(b, (z-b)//4); known = []
        for cell, v in zip(range(b,z,4), words):
            r = cells[cell]
            require((num(r['run_start']), num(r['run_end']), num(r['entry'])) == (b,z,v), 'W13 words')
            if r['status'] == 'known':
                require(v in base.func and base.func[v][2] == '0' and base.program.owner(v) == v, 'lost peer')
                known.append(v)
        voters, targets = len(set(known)), len(set(words))
        if len(known)*2 <= len(words):
            hold('no-cell-majority', f'{len(known)}/{len(words)}')
        if voters*2 <= targets:
            hold('no-distinct-majority', f'{voters}/{targets}')
        for edge in (b-4, z):
            if e.LOW <= pe.words(edge, 1)[0] < e.HIGH:
                hold('adjacent-text-word', hex(edge))
        groups = defaultdict(set); alone = defaultdict(set)
        for r in by_base[b]:
            pc = num(r['source']); o = num(r['owner']); d = destination(r)
            if not o or not d:
                hold('weak-installer', hex(pc)); continue
            end, owner, m, k, _ = sites[pc]
            if (o != owner or base.func[o][2] != '0' or m != b'MOV' or k != b'native' or
                    not matching_store(pe.raw[pc-e.BASE:end-e.BASE], b, d)):
                hold('unmatched-installer', hex(pc)); continue
            others = [(v, dest) for v, dest in by_owner[o] if v != b]
            conflict = next((v for v, dest in others if ambiguous(d, dest)), None)
            if conflict:
                hold('shared-installer', f'{pc:#x};owner={o:#x};other={conflict:#x}'); continue
            groups[d[1]].add(o)
            if not others:
                alone[d[1]].add(o)
            literals[pc] = (end-4, b, d)
        if len(groups) != 1 or max(map(len, groups.values()), default=0) < 2:
            hold('no-unique-owner-pair', hex(b))
        if any(len(owners) >= 2 for owners in alone.values()):
            exclusive.extend(entries)
    counts['exclusive_pair_roots'] = len(exclusive)
    return watch, members, literals, sorted(exclusive), counts


def all_words(raw):
    view = memoryview(raw)
    for mod in range(4):
        stop = mod + ((len(view)-mod)//4)*4
        for i, (target,) in enumerate(struct.iter_unpack('<I', view[mod:stop])):
            yield mod+4*i, target


def raw_aliases(raw, roots, code, watch, members, literals, flag):
    # File offsets coincide with RVAs only for the primary witness sections of this pinned image.
    expected = {(c-e.BASE,a) for a,(c,_,_) in roots.items() if a in code}
    valid = {(v-e.BASE,b) for v,b,_ in literals.values()}
    n = Counter()
    for off, target in all_words(raw):
        a = code.get(target)
        if a:
            if (off,target) in expected:
                expected.remove((off,target)); continue
            reason = 'entry-word' if a == target else 'interior-word'
            n[reason] += 1
            flag(a, reason, f'file+{off:#x}->{target:#x}')
        elif target in watch:
            b = watch[target]
            if (off,target) in valid:
                valid.remove((off,target)); continue
            reason = 'table-base-word' if target == b else 'table-interior-word'
            n[reason] += 1
            for a in members[b]:
                flag(a, reason, f'file+{off:#x}->{target:#x}')
    require(not expected and not valid, 'missing primary cell or installer literal')
    return n


def reference(pc, target, code, sites, flag, tag):
    a = code.get(target)
    if not a:
        return
    if code.get(pc) != a:
        flag(a, 'outside-'+tag, f'{pc:#x}->{target:#x}')
    elif target not in sites or sites[pc][3:] != (b'branch', target) or tag == 'literal':
        flag(a, 'local-'+tag, f'{pc:#x}->{target:#x}')


NODE = re.compile(rb'\["(const|ram)",([1-9][0-9]{6,7}),([0-9]+)\]')


def graph_refs(lines, code, sites, watch, members, literals, flag):
    # Match literal nodes only, not unique/register offsets. No expression evaluation.
    pending = set(literals); count = 0
    starts = sorted(set(code.values()) | members.keys())
    for line in lines:
        count += 1
        for match in NODE.finditer(line):
            target = int(match[2]); source = match[1]
            is_branch = source == b'ram' and line.endswith((b'["CBRANCH",null,[', b'["BRANCH",null,['), 0, match.start())
            # A fixed RAM access can straddle a boundary even if it starts
            # before it. Branch/call operand width is not an access length.
            if source == b'ram' and not is_branch and not line.endswith(b'["CALL",null,[',0,match.start()):
                i = bisect_left(starts,target+1)
                while i < len(starts) and starts[i] < target+int(match[3]):
                    start = starts[i]
                    for a in members.get(start, (start,)):
                        flag(a, 'straddling-ram', f'{int(line[1:line.index(b",")]):#x}->{target:#x}+{int(match[3])}')
                    i += 1
            if target not in code and target not in watch:
                continue
            pc = int(line[1:line.index(b',')])
            if target in code:
                reference(pc, target, code, sites, flag, 'branch' if is_branch else 'literal')
            else:
                b = watch[target]
                if (pc in pending and source == b'const' and match[3] == b'4' and
                        target == b == literals[pc][1] and store_graph(json.loads(line), literals[pc])):
                    pending.remove(pc); continue
                for a in members[b]:
                    flag(a, 'table-operand', f'{pc:#x}->{target:#x}')
    require(not pending, 'installer graph literal missing')
    return count


def roles(base, pe, special, code, flag):
    handlers = pe.handlers(base.program.edges)
    special['handler'].update(handlers); special['handler-installer'].update(pe.installers)
    special['registration'].add(REGISTER)
    for start, end in ((0x8a4a48,0x8a68d0),(0x8a68d4,0x8a68e0)):
        special['crt'].update(v for v in pe.words(start, (end-start)//4) if v)
    require(len(special['crt']) == 1303, 'initializer coverage')
    for pc, (t, resume, frame) in base.program.edges.items():
        special['edge'].update((pc,t,resume))
        if frame:
            special['typed-frame'].update((pc,t,resume,*map(num,re.findall(r'0x[0-9a-f]+',frame))))
    special['service'].update(base.services)
    for r in e.tab(e.pinned(Path('tools/offline/checkpoints.tsv'), e.POLICY)):
        if r['image'] == 'sho':
            special['checkpoint'].add(num(r['primary_va']))
            special['checkpoint'].update(num(v) for v in r['additional_evidence_vas'].split() if v != '-')
    for name, fields in [('seeds', ('va','redirect')), ('funclets', ('va',)), ('eh_stubs', ('stub',))]:
        for r in table(COV/(name+'.tsv')):
            special[name].update(num(r[k]) for k in fields if r[k])
    for role, addresses in special.items():
        addresses.discard(0)
        for pc in sorted(code.keys() & addresses):
            flag(code[pc], 'role-'+role, hex(pc))
    keys = sorted(code)
    def overlap(start, end, role):
        i = bisect_left(keys,start)
        while i < len(keys) and keys[i] < end:
            flag(code[keys[i]], role, hex(keys[i])); i += 1
    for r in table(COV/'intervals.tsv'):
        if r['label'] != 'residual':
            overlap(num(r['lo']),num(r['hi_exclusive']),'coverage-'+r['label'])
    census = EXPOSURE.with_name('census.json')
    old = json.loads(e.pinned(census, PINS[census]))['records']
    for v,r in old.items():
        overlap(num(v),num(r['end']),'prior-script-role')
    return {k:len(v) for k,v in special.items()} | {'prior-script-envelopes':len(old)}


def scan(args):
    roots, ranked = sources()
    proposed = manifest(e.pinned(args.proposed,args.proposal_sha256),roots) if args.proposed else None
    sealed, base = ledger(args); pe = e.PE(e.pinned(e.IMAGE,e.IMAGE_SHA))
    require(all(pe.sections[s][0]-e.BASE == pe.sections[s][2] for s in ('.text','.rdata')), 'witness sections')
    installs = list(table(W13/'installers.tsv'))
    selected_bases = {b for _,b,_ in roots.values()}
    wanted = {num(r['source']) for r in installs if num(r['base']) in selected_bases}
    sites, prior, spans, refs, special = site_scan(base, ranked, roots, wanted, proposed)
    findings = defaultdict(dict)
    def flag(a, reason, detail):
        if a in spans:
            findings[a].setdefault(reason,detail)
    for a,p in prior.items():
        flag(a,'fallthrough',hex(p))
    watch, members, literals, exclusive, counts = tables(base, pe, roots, sites, installs, flag)
    code = {v:a for a,z in spans.items() for v in range(a,z)}
    stable_inputs(sealed, base, code, wanted)
    for pc,t in refs:
        reference(pc,t,code,sites,flag,'site-target')
    counts.update(raw_aliases(pe.raw,roots,code,watch,members,literals,flag))
    role_counts = roles(base,pe,special,code,flag)
    with ARCHIVE.open('rb') as src:
        require(hashlib.file_digest(src,'sha256').hexdigest() == e.LISTING, 'W22 listing')
        src.seek(0)
        with gzip.GzipFile(fileobj=src) as stream:
            require(graph_refs(stream,code,sites,watch,members,literals,flag) == 1422697, 'W22 listing count')
    if args.emit:
        holds = ['entry\treason\n']; evidence = ['entry\treason\tfirst_witness\n']
        for a, reasons in sorted(findings.items()):
            holds.append(f'{a:#x}\t{";".join(sorted(reasons))}\n')
            evidence.extend(f'{a:#x}\t{k}\t{v}\n' for k,v in sorted(reasons.items()))
        (HERE/'holds.tsv').write_bytes(''.join(holds).encode('ascii'))
        (HERE/'evidence.tsv').write_bytes(''.join(evidence).encode('ascii'))
    summary = dict(authorization='none', mode='inventory' if proposed is None else 'proposal',
                   sites_sha256=base.pins['sites.tsv'], proposal_sha256=args.proposal_sha256,
                   examined=len(spans), held=len(findings), roles=role_counts, counts=counts,
                   holds_by_reason=Counter(k for reasons in findings.values() for k in reasons),
                   exclusive_pair_subset=[hex(a) for a in exclusive if a in spans])
    if proposed is not None:
        summary['hazards'] = {hex(a):v for a,v in sorted(findings.items())}
    print(json.dumps(summary,sort_keys=True,indent=1))
    return int(proposed is not None and bool(findings))


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--proposed',type=Path); p.add_argument('--proposal-sha256')
    p.add_argument('--baseline',type=Path); p.add_argument('--baseline-sha')
    p.add_argument('--emit',action='store_true',help='write the W23 negative inventory TSVs')
    args = p.parse_args()
    require(bool(args.baseline) == bool(args.baseline_sha) and bool(args.proposed) == bool(args.proposal_sha256), 'pair each path with its approved pin')
    require(not args.emit or not (args.baseline or args.proposed), 'inventory write only on sealed W23')
    return scan(args)


if __name__ == '__main__':
    try:
        sys.exit(main())
    except (ValueError,OSError,IndexError,KeyError,TypeError,struct.error) as exc:
        print(json.dumps({'authorization':'none','refused':str(exc)}))
        sys.exit(2)
