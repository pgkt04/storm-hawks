"""W26 static exposure and exact owner-only generated-table comparison. No execution authority."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import gzip
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys
from types import ModuleType

R = Path('runs')
W22 = R / 'sho-script-owners-913311e'
W23 = R / 'sho-data-ops-913311e'
W13 = R / 'sho-methods-913311e/output/TableEvidence'
INDEX = '6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8'
OWNER = '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'
SITES = '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d'
LAYOUT = 'bf7b95ae70479679006599c6627a3d6967d21f5155d0c7b3df0bd7ccc0d11251'
CONFIDENCE = '746cca59ca1138aa504461cac7ab91fd3632ad9e53395dbb188cce15cb2d2649'
W22_CONTROL = '530a4431ffd1dd964cca79e55a01b22330bf3dc508c050487bb4eb6ed24e16ed'
W22_GEOMETRY = 'c4e97ef611edb2e36568ec53d9ee2c44f6e5ef461263dba38768c8e588618acb'
W22_CENSUS = 'b155240d0a7f1b98bf3e9f252c6f845f96d87de7d92879f5952ae9244bb9d8a0'
HEADER = b'entry\tend_exclusive\tcell\trun_start\trun_end\n'
DELTA = b'va\tsize\towner\n'
SHA = re.compile(r'[0-9a-f]{64}')
CANON = re.compile(rb'0x[1-9a-f][0-9a-f]{0,7}')
BRANCH = set('JMP JA JAE JB JBE JC JCXZ JECXZ JE JG JGE JL JLE JNA JNAE JNB JNBE JNC JNE JNG JNGE JNL JNLE JNO JNP JNS JNZ JO JP JPE JPO JS JZ'.split())


def need(ok, why):
    if not ok:
        raise ValueError(why)


def sha(raw):
    return hashlib.sha256(raw).hexdigest()


def pinned(file, expected):
    data = file.read_bytes()
    need(sha(data) == expected, 'pin mismatch: '+str(file))
    return data


def authored(name, path, expected):
    # Only these two pinned authored comparators, never a candidate source file.
    trusted_python = pinned(path, expected)
    module = ModuleType(name); module.__file__ = str(path)
    sys.modules[name] = module
    # Do not reread a changing path or import a preexisting .pyc in its place.
    exec(compile(trusted_python, str(path), 'exec', dont_inherit=True), module.__dict__)
    return module


w = authored('_w22_exposure', W22/'output/ExposureGate/exposure.py', W22_CONTROL)
geom = authored('_w22_geometry', W22/'output/BodyRanges/ranges.py', W22_GEOMETRY)


def unique_object(items):
    d = {}
    for k, v in items:
        need(k not in d, 'duplicate JSON field: '+k)
        d[k] = v
    return d


def json_data(raw):
    return json.loads(raw, object_pairs_hook=unique_object)


def anchors():
    raw = pinned(W13 / 'confidence.tsv', CONFIDENCE)
    out = {}
    for row in w.tab(raw):
        if row['tier'] != '2-repeated-store':
            continue
        a, c, l, h = (w.canon(row[k]) for k in ('entry','cell','run_start','run_end'))
        need(a not in out and l <= c <= h-4 and all(x % 4 == 0 for x in (c,l,h)), 'duplicate or malformed W13 tuple')
        out[a] = c, l, h
    need(len(out) == 260 and len({l for _, l, _ in out.values()}) == 117, 'W13 cohort changed')
    return out


def manifest(raw, anchor):
    need(raw.startswith(HEADER) and raw.endswith(b'\n') and b'\r' not in raw, 'proposal header or LF')
    spans = {}; prev = w.LOW; all_roots = sorted(anchor)
    for line in raw[len(HEADER):].splitlines():
        cols = line.split(b'\t')
        need(len(cols) == 5 and all(CANON.fullmatch(x) for x in cols), 'proposal columns or address spelling')
        a, z, cell, lo, hi = (int(x, 16) for x in cols)
        need(anchor.get(a) == (cell, lo, hi), f'{a:#x}: not exact W13 tier-2 tuple')
        need(prev <= a < z <= w.HIGH, 'proposal duplicate, order, overlap or invalid bounds')
        j = bisect_right(all_roots, a)
        need(j == len(all_roots) or z <= all_roots[j], f'{a:#x}: contains another tier-2 root')
        spans[a] = z; prev = z
    return spans


def block_symbol(a, owner):
    return f'{"fn" if a == owner else "part" if owner else "orphan"}_{a:08x}\n'.encode('ascii')


class Books(w.Ledger):
    def __init__(self, path, owner_sha, manifest_sha=None):
        self.path = path
        raw = (path/'generated.json').read_bytes()
        if manifest_sha:
            need(sha(raw) == manifest_sha, 'W23 generated manifest pin')
        manifest = json_data(raw); refs = manifest['inputs']; self.pins = manifest['files']
        for k,v in dict(client=w.IMAGE_SHA,functions=owner_sha,policy=w.POLICY,listing=w.LISTING).items():
            need(refs[k] == v, 'generated input: '+k)
        self.sites = self.load('sites.tsv')
        self.function_bytes = self.load('functions.tsv')
        self.func,self.counts = w.functions(self.function_bytes,True)
        prog = self.load('program.cpp'); self.program = w.Program(prog)
        self.services = {}
        for row in w.tab(self.load('services.tsv')):
            pc = w.canon(row['va'])
            need(pc not in self.services and row['service'] and '!' in row['import'], 'duplicate or malformed service row')
            self.services[pc] = row['service'],row['import']
        for name in w.FIXED:
            with (path/name).open('rb') as f:
                need(hashlib.file_digest(f,'sha256').hexdigest() == self.pins[name], 'fixed artifact: '+name)
        self.stats = json_data(self.load('program.json'))
        symbols = self.load('link_symbols.txt')
        prefix = b''.join(block_symbol(a,o) for a,_,o in self.program.blocks)
        need(symbols.startswith(prefix), 'link symbols do not match the block table')
        self.operations = symbols[len(prefix):]
        need(all(x.startswith(b'op_') for x in self.operations.splitlines()), 'non-operation surplus link symbol')
        self.trailer = prog.partition(b'};\nstatic constinit const std::array<CallEdge,')[2]
        need(self.trailer and self.stats['entry'] == '0x694faa' and self.stats['functions'] == len(self.func)
             and self.stats['blocks'] == len(self.program.blocks), 'program entry/function/block totals')
        need(self.stats['local_effects'] == len(self.services) and self.stats['verified_frame_edges'] ==
             sum(bool(f) for _,_,f in self.program.edges.values()), 'program service/frame totals')

    def load(self, name):
        return pinned(self.path/name, self.pins[name])


def root_protections(pe, base):
    by = defaultdict(set)
    def add(n, label):
        if w.LOW <= n < w.HIGH:
            by[n].add(label)
    for n in pe.handlers(base.program.edges):
        add(n, 'handler-metadata')
    for n in pe.installers:
        add(n, 'installer-metadata')
    for n in base.services:
        add(n, 'service')
    prior = json_data(pinned(W22/'output/ExposureGate/census.json', W22_CENSUS))
    need(prior['mode'] == 'census-not-extents' and len(prior['records']) == 688, 'W22 prior-role census')
    for a in prior['records']:
        add(int(a,16), 'prior-script-role-root')
    add(int(base.stats['entry'],16),'program-entry')
    add(0x694c8c, 'registration-entry')  # W22 established exclusion only
    for lo, hi in ((0x8a4a48,0x8a68d0),(0x8a68d4,0x8a68e0)):
        for cb in pe.words(lo, (hi-lo)//4):
            add(cb, 'initializer-slot-value')
    need(sum('initializer-slot-value' in roles for roles in by.values()) == 1303, 'initializer census')
    policy = pinned_policy()
    for r in w.tab(policy):
        if r['image'] == 'sho':
            add(int(r['primary_va'],16), 'checkpoint')
            for x in r['additional_evidence_vas'].split():
                if x != '-':
                    add(int(x,16), 'checkpoint-evidence')
    for pc, (t, resume, frame) in base.program.edges.items():
        for n, role in ((pc,'call-site'),(t,'call-target'),(resume,'call-resume')):
            add(n, role)
        if frame:
            for v in frame.split(',')[-2:]:
                add(int(v,16), 'frame-metadata')
    return by


def pinned_policy():
    raw = Path('tools/offline/checkpoints.tsv').read_bytes().replace(b'\r\n', b'\n')
    need(sha(raw) == w.POLICY, 'policy pin')
    return raw


def word_hazards(pe, spans, cells, home):
    # Every raw-byte offset, including headers, section padding, overlay and unaligned words.
    extra = defaultdict(list)
    if not spans:
        return extra
    lo, length, pos = pe.sections['.rdata']
    expected = {}
    for a in spans:
        c = cells[a][0]
        need(lo <= c <= lo+length-4, f'{a:#x}: cell outside initialized rdata')
        expected[pos+c-lo] = a
    halves = {h.to_bytes(2,'little') for a,z in spans.items() for h in range(a>>16, ((z-1)>>16)+1)}
    pattern = re.compile(b'(?=(..(?:'+b'|'.join(map(re.escape, sorted(halves)))+b')))', re.S)
    for m in pattern.finditer(pe.raw):
        value = int.from_bytes(m[1],'little'); a = home(value)
        if not a:
            continue
        at = m.start()
        if expected.get(at) == value:
            del expected[at]
        else:
            extra[a].append((at, value))
    need(not expected, 'missing selected cell word')
    return extra


def compare_later(old, later, digest, spans):
    # W24/W25 may separately qualify effects, not different instruction/target/owner maps.
    need(later.pins['sites.tsv'] == digest, 'explicit baseline sites pin mismatch')
    need(later.func == old.func and later.program.blocks == old.program.blocks, 'successor owner/block map')
    need(later.pins.keys() == old.pins.keys(), 'successor generated file roster differs')
    need(later.program.suffix == old.program.suffix, 'successor program entry/suffix')
    need({pc:edge for pc,edge in old.program.edges.items() if edge[2]} ==
         {pc:edge for pc,edge in later.program.edges.items() if edge[2]}, 'successor typed-frame table drift')
    for pc,binding in old.services.items():
        need(later.services.get(pc) == binding, 'successor changed old service binding')
    for name in w.FIXED:
        need(old.pins[name] == later.pins[name], 'successor fixed artifact: '+name)
    other = later.lines(); home = w.lookup(spans)
    for row in old.lines():
        new = other.readline()
        if row != new:
            a, b = row.split(b'\t'), new.split(b'\t')
            need(len(b) == 8 and a[:5] == b[:5] and a[6] == b[6], 'successor changed a listing/target/owner field')
            need(not home(int(a[0],16)), 'successor effect drift inside screened interval: '+a[0].decode())
    need(not other.readline(), 'successor extra site')


class Tiles:
    """One canonical generated block partition, independently derived from site metadata."""
    def __init__(self, blocks):
        self.blocks = iter(blocks); self.block = None; self.length = 0; self.end = 0; self.a = -1

    def add(self, pc, end, owner):
        b = self.block
        cut = (not b or self.end != pc or b[2] != owner or pc == owner or self.length == 512 or self.a>>16 != pc>>16)
        if cut:
            need(not b or b[1] == self.end, f'{pc:#x}: block end is not canonical')
            b = self.block = next(self.blocks, None); self.a = pc; self.length = 0
            need(b is not None and (b[0],b[2]) == (pc,owner), f'{pc:#x}: missing block or wrong start/owner')
        need(pc < end <= b[1], f'{pc:#x}: block hole or spurious block split')
        self.length += 1; self.end = end

    def finish(self):
        need((self.block is None or self.end == self.block[1]) and next(self.blocks,None) is None, 'surplus or unterminated block')


def form_problem(m, kind, target, why):
    if why or kind not in ('native', 'branch', 'ret'):
        return 'stopped-or-special-site'
    if kind == 'ret':
        return None if m == 'RET' and not target else 'ambiguous-return'
    if kind == 'branch':
        return None if m in BRANCH and target else 'computed-or-unknown-branch'
    if target or m.startswith(('J', 'CALL', 'RET', 'LOOP', 'INT', 'IRET', 'SYS')) or m in ('HLT','RDTSC','RDTSCP'):
        return 'unexpected-control-or-timing'
    return None


def closed_leaf(a, z, rows):
    # All listed instructions in this one interval must belong to the entry's finite,
    # direct graph. No dead suffix, interior byte targets, cycles or external exits.
    errors = set(); pc = a; graph = {}
    while pc < z:
        if pc not in rows:
            errors.add('gap-or-nonstart'); break
        width, _, m, k, target, why = rows[pc]; nxt = pc + width
        if nxt > z:
            errors.add('partial-instruction'); break
        problem = form_problem(m,k,target,why)
        if problem:
            errors.add(problem)
        if nxt == z and (m,k) != ('RET','ret'):
            errors.add('non-RET-end')
        if k == 'branch' and target < pc:
            errors.add('backward-transfer')
        graph[pc] = () if k == 'ret' else (target,) if k == 'branch' and m == 'JMP' else (target,nxt) if k == 'branch' else (nxt,)
        pc = nxt
    if errors:
        return errors
    if any(t not in graph for dests in graph.values() for t in dests):
        return {'outgoing-or-nonstart'}
    seen = set(); todo = [a]
    while todo:
        n = todo.pop()
        if n not in seen:
            seen.add(n); todo.extend(graph[n])
    if len(seen) != len(graph):
        errors.add('unreachable-listing')
    indegree = dict.fromkeys(graph, 0)
    for dests in graph.values():
        for t in dests:
            indegree[t] += 1
    todo = [n for n in graph if not indegree[n]]; remaining = len(graph)
    while todo:
        n = todo.pop(); remaining -= 1
        for t in graph[n]:
            indegree[t] -= 1
            if not indegree[t]:
                todo.append(t)
    if remaining:
        errors.add('cyclic-graph')
    return errors


# The pinned W22 archive is compact JSONL. Restrict decoding to records with a
# screened site or literal text-valued const/ram node; never compute node values.
LITERAL = re.compile(rb'\["(?:const|ram)",([0-9]{7}),[0-9]+\]')


def typed_records(records, spans, rows, program, pe, roots_only):
    home = w.lookup(spans); held = defaultdict(set); seen = set(); count = 0
    text, length, pos = pe.sections['.text']
    for record in records:
        count += 1; pc = int(record[1:record.index(b',')]); local = pc in rows
        if not local and not any(home(int(m[1])) for m in LITERAL.finditer(record)):
            continue
        a, size, form, nodes = json.loads(record)
        if local:
            width, n, mnemonic, k, dest, why = rows[pc]; seen.add(pc)
            need((a,size,form,len(nodes)) == (pc,width,mnemonic,n), 'typed/site listing mismatch')
            need(text <= pc < pc+size <= text+length, 'not in pinned text')
            code = pe.raw[pos+pc-text:pos+pc-text+size]
            tag = geom.classify(pc,code,form,nodes,k,dest,why,geom.relative(pc,code))
            if tag not in ('linear','ret','jump','conditional'):
                held[home(pc)].add('unproved-literal-shape')
        for op,out,inputs in nodes:
            for i,node in enumerate((out,*inputs), -1):
                if not node or node[0] not in ('const','ram') or not (r := home(node[1])):
                    continue
                if i == 0 and op in ('BRANCH','CBRANCH','CALL') and node[0] == 'ram':
                    if (r <= pc < spans[r] and local and rows[pc][3:5] == ('branch',node[1])
                            or roots_only and pc >= r and not program.owner(pc)):
                        continue
                    held[r].add('typed-external-transfer')
                else:
                    held[r].add('typed-address-operand')
    need(seen == rows.keys(), 'missing screened row in typed listing')
    return held,count


def survey(base, spans, cells, pe, protected, *, roots_only):
    home = w.lookup(spans); rows = {}; starts = set(); findings = defaultdict(set)
    for src, labels in protected.items():
        if a := home(src):
            findings[a].update(labels)
    extra_words = word_hazards(pe, spans, cells, home)
    for a in extra_words:
        findings[a].add('other-address-word')
    tiles = Tiles(base.program.blocks); last_end = 0; last_form = b''; n = 0
    layout = hashlib.sha256(DELTA); arrivals = defaultdict(list); services = set(); calls = set(); counts = Counter()
    text, text_len, pos = pe.sections['.text']
    for line in base.lines():
        v, width, ops, o, form, kind, t, reason = line[:-1].split(b'\t')
        pc, size, owner = int(v,16), int(width), w.num(o)
        end = pc+size; target = w.num(t); n += 1
        need(last_end <= pc and 1 <= size <= 15 and line.endswith(b'\n'), 'invalid listing bounds/order')
        tiles.add(pc,end,owner); layout.update(v+b'\t'+width+b'\t'+o+b'\n')
        if t:
            a = home(target)
            if a and not (a <= pc < spans[a]) and (not roots_only or owner or pc < a):
                arrivals[a].append((pc,target)); findings[a].add('external-target')
        if form.startswith((b'J',b'CALL')):
            need(text <= pc < end <= text+text_len, 'transfer site outside text')
            _, dest = geom.relative(pc,pe.raw[pos+pc-text:pos+end-text])
            if dest and (r := home(dest)) and not (r <= pc < spans[r]) and (not roots_only or owner or pc < r):
                findings[r].add('encoded-external-transfer')
        if kind == b'service':
            services.add(pc)
        if kind in (b'call', b'initializer'):
            calls.add(pc)
            need(pc in base.program.edges and base.program.edges[pc][:2] == (target,end), 'site/call/target/resume disagreement')
        if a := home(pc):
            m, k, why = (s.decode('ascii') for s in (form,kind,reason))
            if pc == a:
                starts.add(a)
                if (last_end == pc or not roots_only) and last_form not in (b'RET',b'JMP'):
                    findings[a].add('possible-fallthrough-arrival')
                if not roots_only and (pc-last_end > 15 or pe.raw[pos+last_end-text:pos+pc-text] != b'\xcc'*(pc-last_end)):
                    findings[a].add('unproved-left-padding')
            if owner:
                findings[a].add('already-owned')
            rows[pc] = size, int(ops), m, k, target, why
            if roots_only and (problem := form_problem(m,k,target,why)):
                findings[a].add(problem)
        counts[kind] += 1; last_end = end; last_form = form
    tiles.finish(); need(layout.hexdigest() == LAYOUT, 'global listing/owner-layout pin')
    need(services == base.services.keys() and calls == base.program.edges.keys(), 'service or call-array membership')
    need(base.stats['instructions'] == n and {k.decode(): v for k,v in counts.items()} == base.stats['kinds'], 'program/site kind totals')
    with gzip.GzipFile(fileobj=io.BytesIO(pinned(W22/'export/indexed/sho.text.jsonl.gz',w.LISTING))) as stream:
        typed,n_typed = typed_records(stream,spans,rows,base.program,pe,roots_only)
    need(n_typed == n,'typed/listed row count mismatch')
    for a,labels in typed.items():
        findings[a].update(labels)
    for a,z in spans.items():
        if a not in starts:
            findings[a].add('not-instruction-start')
        if not roots_only:
            findings[a].update(closed_leaf(a,z,rows))
    findings = {a: sorted(f) for a,f in sorted(findings.items()) if f}
    summary = dict(listed_sites=n, owners=len(base.func), blocks=len(base.program.blocks),
                   calls=len(calls), frames=base.stats['verified_frame_edges'], services=len(services),
                   protected_labels=dict(sorted(Counter(r for labels in protected.values() for r in labels).items())),
                   screened=len(spans), held=len(findings), by_reason=dict(sorted(Counter(r for rs in findings.values() for r in rs).items())),
                   extra_entry_or_interior_words=sum(map(len,extra_words.values())),
                   exterior_target_rows=sum(map(len,arrivals.values())))
    return rows, findings, summary


def verify_receipt(given, facts, pins, n, *, layout_pin=LAYOUT):
    expected = dict(status='PASS_OWNER_METADATA_ONLY', authorization='none', sha256=pins,
                    baseline_layout_sha256=layout_pin, listed_sites=n, **facts)
    # Strict JSON type equality as well (false is not the count zero).
    if json.dumps(expected,sort_keys=True) != json.dumps(given,sort_keys=True):
        fields = {k for k in given.keys() | expected.keys() if json.dumps(given.get(k),sort_keys=True) != json.dumps(expected.get(k),sort_keys=True)}
        raise ValueError('receipt mismatch: '+','.join(sorted(fields)))


def export_map(raw, old):
    need(raw.endswith(b'\n') and b'\r' not in raw, 'export must retain LF rows')
    exported,_ = w.functions(raw)
    need(list(old) == [a for a in exported if a in old], 'old exported row order changed')
    for a in exported.keys()-old.keys():
        key,name,_,source,size,_ = exported[a]
        need(key == f'{a:08x}' and name.isprintable() and source.isprintable() and size == str(int(size)),
             f'{a:#x}: invalid added owner spelling or metadata')
    return exported


def function_rows(base, new, fresh_counts):
    previous = io.BytesIO(base.function_bytes); current = io.BytesIO(new.function_bytes)
    need(previous.readline() == current.readline(), 'generated function header changed')
    for line in current:
        a = int(line.split(b'\t',1)[0],16)
        expected = (('\t'.join((*new.func[a], *map(str,fresh_counts[a])))+'\n').encode()
                    if a in fresh_counts else previous.readline())
        need(line == expected, 'changed generated function row: '+hex(a))
    need(not previous.readline(), 'missing old generated function row')


def compare_candidate(base, new, changes, facts, fresh_counts):
    w.compare_tables(base,new,{})
    need(base.trailer == new.trailer, 'call/frame/entry table bytes changed')
    need(base.pins.keys() == new.pins.keys(), 'generated file roster differs')
    for name in (*w.FIXED, 'sources.cmake', 'services.tsv', *(k for k in base.pins if k.startswith('operations/'))):
        need(base.pins[name] == new.pins[name], 'invariant artifact differs: '+name)
        if name not in w.FIXED and name != 'services.tsv':
            base.load(name); new.load(name)
    need(new.operations == base.operations, 'operation link symbols changed')
    need(new.counts == (base.counts | fresh_counts), 'per-function instruction/op/stop totals')
    function_rows(base,new,fresh_counts)
    stats = dict(base.stats, functions=len(new.func), orphan_instructions=base.stats['orphan_instructions']-len(changes), blocks=len(new.program.blocks))
    need(json.dumps(new.stats,sort_keys=True) == json.dumps(stats,sort_keys=True), 'program statistics changed outside owner-only delta')
    it = new.lines(); tiles = Tiles(new.program.blocks); seen = 0
    owner_delta = hashlib.sha256(DELTA)
    for oldline in base.lines():
        f = oldline.split(b'\t',4); pc = int(f[0],16); size = int(f[1]); o = f[3]
        if pc in changes:
            need(not o, 'prior owner on accepted row'); o = hex(changes[pc][0]).encode(); f[3] = o
            oldline = b'\t'.join(f); owner_delta.update(f[0]+b'\t'+f[1]+b'\t'+o+b'\n'); seen += 1
        if it.readline() != oldline:
            raise ValueError(f'{pc:#x}: candidate site differs outside exact owner-only delta')
        tiles.add(pc,pc+size,w.num(o))
    tiles.finish()
    need(not it.readline() and seen == facts['added_sites'] and owner_delta.hexdigest() == facts['expected_owner_delta_sha256'],
         'surplus candidate row, missing accepted row, or owner digest differs')


def run(args):
    post = [args.candidate,args.owners,args.owner_receipt]
    need(bool(args.baseline) == bool(args.baseline_sha), '--baseline and --baseline-sha must be paired')
    need(bool(args.proposed) == bool(args.proposal_sha256), 'proposal and SHA must be paired')
    need(not any(post) or all(post) and args.proposed, 'postflight needs candidate, owners, owner-receipt and pinned proposal')
    for value in (args.baseline_sha,args.proposal_sha256):
        need(value is None or SHA.fullmatch(value), 'lowercase SHA-256 required')
    cohort = anchors(); roots_only = not args.proposed
    spans = ({a:a+1 for a in cohort} if roots_only else manifest(pinned(args.proposed,args.proposal_sha256),cohort))
    index = json_data(pinned(W23/'INDEX.json', INDEX))
    base = Books(W23/'generated',OWNER,index['integrity']['generated/generated.json'])
    need(base.pins['sites.tsv'] == SITES and base.func == w.functions(pinned(W22/'export/functions.tsv', OWNER))[0], 'W22/W23 map join')
    if args.baseline:
        later = Books(args.baseline, OWNER)
        compare_later(base,later,args.baseline_sha,spans); base = later
    pe = w.PE(pinned(w.IMAGE,w.IMAGE_SHA)); protected = root_protections(pe,base)
    rows, findings, summary = survey(base,spans,cohort,pe,protected,roots_only=roots_only)
    out = dict(mode='root-only-census' if roots_only else 'postflight' if args.candidate else 'preflight', approval=False, authorization='none',
               sites_sha256=base.pins['sites.tsv'], proposal_sha256=args.proposal_sha256, summary=summary,
               findings={hex(a):f for a,f in findings.items()})
    # A skipped entry must not be used to launder an unsafe proposal. Preflight all
    # submitted rows in all modes; never silently narrow to the successful Ghidra subset.
    if args.candidate and not findings:
        owners_raw = args.owners.read_bytes(); owners_sha = sha(owners_raw); exported = export_map(owners_raw,base.func)
        facts, changes, calls, fresh_counts = w.accepted_plan(base,exported,spans,rows)
        need(not calls, 'unexpected request for call authority')
        pins = dict(old=OWNER,new=owners_sha,proposed=args.proposal_sha256,sites=base.pins['sites.tsv'],
                    confidence=CONFIDENCE,baseline_functions=base.pins['functions.tsv'])
        given = json_data(args.owner_receipt.read_bytes()); verify_receipt(given,facts,pins,summary['listed_sites'])
        new = Books(args.candidate,owners_sha)
        need(new.func == exported and list(new.func) == list(exported), 'generated owners differ from six-column export')
        compare_candidate(base,new,changes,facts,fresh_counts)
        out.update(mode='postflight', accepted=facts['added_entries'],skipped=facts['skipped_entries'],
                   added_sites=facts['added_sites'], added_body_bytes=facts['added_body_bytes'],
                   expected_owner_delta_sha256=facts['expected_owner_delta_sha256'],candidate_sites_sha256=new.pins['sites.tsv'])
    if args.holds:
        with args.holds.open('w', encoding='ascii', newline='\n') as f:
            f.write('entry\treason\n')
            for a,labels in findings.items():
                f.write(hex(a)+'\t'+';'.join(labels)+'\n')
    out['status'] = 'inventory-not-extents' if roots_only else 'holds' if findings else 'no-listed-hazard'
    print(json.dumps(out,sort_keys=True,indent=1)); return int(bool(findings) and not roots_only)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('proposed','baseline','candidate','owners','owner-receipt','holds'):
        parser.add_argument('--'+name,type=Path)
    parser.add_argument('--proposal-sha256'); parser.add_argument('--baseline-sha')
    try:
        return run(parser.parse_args())
    except (ValueError, OSError, IndexError, KeyError, TypeError, AttributeError, struct.error) as e:
        print(json.dumps(dict(status='refused',approval=False,authorization='none',error=str(e)))); return 2


if __name__ == '__main__':
    sys.exit(main())
