"""W26 static tiling veto. No transfer, activation or guest interpretation."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
from dataclasses import dataclass, field
import gzip
import hashlib
import json
from pathlib import Path
import runpy
import struct

ROOT = Path('C:/Users/z/fun/Storm-Hawks-Skyrace')
D = Path(__file__).resolve().parent
W22 = ROOT/'runs/sho-script-owners-913311e'
W23 = ROOT/'runs/sho-data-ops-913311e'
W13 = ROOT/'runs/sho-methods-913311e/output/TableEvidence'
IR = W22/'export/indexed/sho.text.jsonl.gz'
CONTROL = W22/'output/BodyRanges/ranges.py'
PE = ROOT/'Storm Hawks Sky Race/dev/game/sho.exe'
INTERVALS = ROOT/'runs/sho-wave2-913311e/derived/coverage/intervals.tsv'
POLICY = ROOT/'tools/offline/checkpoints.tsv'
SITES = W23/'generated/sites.tsv'
LAYOUT = 'bf7b95ae70479679006599c6627a3d6967d21f5155d0c7b3df0bd7ccc0d11251'
PINS = {
    W23/'INDEX.json': '6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8',
    SITES: '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d',
    W22/'export/functions.tsv': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    IR: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    Path(str(IR)+'.widths'): 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    CONTROL: 'c4e97ef611edb2e36568ec53d9ee2c44f6e5ef461263dba38768c8e588618acb',
    W13/'confidence.tsv': '746cca59ca1138aa504461cac7ab91fd3632ad9e53395dbb188cce15cb2d2649',
    W13/'ranked.tsv': '34fafe040f5b191f271f2473b6f6984c5ddebd53d370d3f90c2b407527c55be0',
    INTERVALS: '010bec3980d1cb3edcb82ef3956c5daa810c8db6409f4ef8110b2d789376bfd9',
    PE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    POLICY: '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc',
}
B, LO, HI = 0x400000, 0x401000, 0x8a37f7
# Closed tag vocabulary, not a semantics model. Control shapes separately checked.
DATA = frozenset('''COPY INT_ADD INT_AND INT_EQUAL LOAD INT_SLESS POPCOUNT STORE
 INT_SUB INT_XOR INT_SCARRY INT_CARRY INT_SBORROW INT_LESS INT_OR FLOAT2FLOAT
 INT_MULT BOOL_NEGATE INT_NOTEQUAL FLOAT_NAN INT_ZEXT FLOAT_MULT INT_LEFT BOOL_OR
 INT_SRIGHT FLOAT_ADD FLOAT_LESS FLOAT_EQUAL INT_SEXT INT2FLOAT FLOAT_SUB SUBPIECE
 INT_RIGHT INT_2COMP FLOAT_DIV BOOL_XOR BOOL_AND FLOAT_ABS TRUNC FLOAT_SQRT FLOAT_NEG'''.split())


def require(test, why):
    if not test:
        raise ValueError(why)


def rows(path):
    with path.open(encoding='ascii', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t', strict=True)


def pinned(path, pin):
    with path.open('rb') as f:
        require(hashlib.file_digest(f, 'sha256').hexdigest() == pin, f'pin: {path}')


@dataclass(frozen=True, slots=True)
class Tile:
    start: int
    stop: int
    tag: str
    target: int = 0


@dataclass
class Atlas:
    raw: bytes
    anchors: dict = field(default_factory=dict)
    roots: set = field(default_factory=set)
    ordinary: set = field(default_factory=set)
    blocked: set = field(default_factory=set)
    residual: list = field(default_factory=list)
    prior: dict = field(default_factory=dict)
    next_site: dict = field(default_factory=dict)
    vacant: dict = field(default_factory=dict)
    refs: dict = field(default_factory=lambda: defaultdict(set))


def load(baseline, sha):
    for path, pin in PINS.items():
        pinned(path, pin)
    if baseline:
        pinned(baseline/'sites.tsv', sha)
    rules = runpy.run_path(str(CONTROL))
    relative, classify = rules['relative'], rules['classify']
    g = Atlas(PE.read_bytes())
    handlers, frames = rules['handlers'](g.raw)
    for row in rows(POLICY):
        if row['image'] == 'sho':
            g.blocked.add(int(row['primary_va'], 16))
            g.blocked.update(int(x, 16) for x in row['additional_evidence_vas'].split() if x != '-')
    policy = g.blocked.copy()
    g.blocked.update(handlers | frames)
    for row in rows(W13/'confidence.tsv'):
        if row['tier'] == '2-repeated-store':
            a = int(row['entry'], 16)
            require(a not in g.anchors, 'ambiguous tier root')
            g.anchors[a] = tuple(int(row[k], 16) for k in ('cell', 'run_start', 'run_end'))
    g.roots.update(int(r['entry'], 16) for r in rows(W13/'ranked.tsv'))
    require(len(g.anchors) == 260 and g.roots.issuperset(g.anchors), 'tier mismatch')
    g.residual = [(int(r['lo'],16), int(r['hi_exclusive'],16)) for r in rows(INTERVALS) if r['label'] == 'residual']
    spans = []
    for r in rows(W22/'export/functions.tsv'):
        entry = int(r['entry_va'], 16)
        if r['thunk'] == '0':
            g.ordinary.add(entry)
        for part in r['inclusive_ranges'].split(';'):
            lo, hi = (int(x, 16) for x in part.split('-'))
            spans.append((lo, hi+1, entry))
    spans.sort()
    occupied = bytearray(HI-LO)
    last = LO
    for lo, hi, owner in spans:
        require(last <= lo < hi <= HI, 'range overlap')
        occupied[lo-LO:hi-LO] = b'\x01'*(hi-lo)
        last = hi
    for x in tuple(g.blocked):
        i = bisect_right(spans, (x,HI+1))-1
        if i >= 0 and x < spans[i][1]:
            g.blocked.add(spans[i][2])
    spans.append((HI, HI, 0))
    def reference(x, src, tag):
        if LO <= x < HI and not occupied[x-LO]:
            g.refs[x].add((tag, src))
    for phase in range(4):
        slab = memoryview(g.raw)[phase:phase+4*((len(g.raw)-phase)//4)]
        for i,(x,) in enumerate(struct.iter_unpack('<I',slab)):
            if LO <= x < HI:
                reference(x, B+phase+4*i, 'word')
    layout = hashlib.sha256(b'va\tsize\towner\n')
    prior = None
    pos = count = size = 0
    header = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
    with SITES.open('rb') as old, gzip.open(IR,'rb') as ir, ((baseline/'sites.tsv').open('rb') if baseline else SITES.open('rb')) as ledger:
        require(next(old) == next(ledger) == header, 'ledger header')
        for row, rec, seal in zip(ledger, ir, old, strict=True):
            va, width, num, who, name, kind, dst, reason = row.decode('ascii').rstrip('\n').split('\t')
            layout.update(f'{va}\t{width}\t{who}\n'.encode('ascii'))
            a,n,m,ops = json.loads(rec)
            end = a+n
            require((hex(a),str(n),str(len(ops)),m) == (va,width,num,name), 'listing join')
            require(LO <= a < end <= HI and (prior is None or prior.stop <= a), 'listing order')
            while spans[pos][1] <= a:
                pos += 1
            lo,hi,owner = spans[pos]
            require((lo <= a < end <= hi and who == hex(owner)) if who else end <= lo, 'W22 owner disagreement')
            if not who or m in ('RET','JMP') or a in policy:
                require(row == seal, 'changed vacant, boundary or policy row')
            target = int(dst,16) if dst else 0
            if a in policy and target:
                g.blocked.add(target)
            code = g.raw[a-B:end-B]
            enc = relative(a,code)
            if target:
                reference(target,a,'ledger')
            if enc[0]:
                reference(enc[1],a,'encoded')
            for op,out,args in ops:
                if out and out[0] in ('const','ram'):
                    reference(out[1],a,'operand')
                for j,arg in enumerate(args):
                    if arg[0] in ('const','ram'):
                        reference(arg[1],a,'direct' if j == 0 and op in ('CBRANCH','BRANCH') else 'operand')
            tag = 'occupied'
            if not who or m in ('RET','JMP'):
                tag = classify(a,code,m,ops,kind,target,reason,enc)
                if tag in ('linear','conditional','jump','ret'):
                    data = ops if tag == 'linear' else ops[:-1]
                    if any(op[0] not in DATA for op in data) or code[0] in (0x64,0x65):
                        tag = 'unknown-or-segment'
            tile = Tile(a,end,tag,target)
            if not who:
                g.vacant[a] = tile
                if a in g.anchors:
                    g.prior[a] = prior
            if prior and prior.start in g.vacant:
                g.next_site[prior.stop] = a
            prior = tile
            count += 1
            size += n
    require(layout.hexdigest() == LAYOUT and (count,size) == (1422697,4409493), 'layout mismatch')
    return g


class Hold(Exception):
    pass


def check(ok, reason, a):
    if not ok:
        raise Hold(f'{reason}:{a:#x}')


def inspect(g, root):
    check(root % 16 == 0, 'alignment', root)
    check(root in g.vacant, 'not-vacant-start',root)
    prev = g.prior.get(root)
    check(prev and prev.tag in ('ret','jump','tail'), 'preceding-transfer',root)
    if prev.tag != 'ret':
        check(prev.target in g.ordinary and prev.target not in g.blocked, 'prior-jump',prev.start)
    def fence(lo,hi):
        check(0 <= hi-lo <= 15 and g.raw[lo-B:hi-B] == b'\xcc'*(hi-lo), 'padding',lo)
    fence(prev.stop,root)
    # Consume pending forward destinations in *lexical* tile order. A jump
    # cannot skip unreachable bytes, nor can a later edge enter a tile mid-byte.
    needed = {root}
    edges = {}
    branches = set()
    cursor = root
    while needed:
        check(cursor in needed,'hole-or-interior',cursor)
        needed.remove(cursor)
        check(cursor == root or cursor not in g.roots,'extra-root',cursor)
        t = g.vacant.get(cursor)
        check(t is not None,'missing-or-owned',cursor)
        if t.tag == 'ret':
            out = ()
        elif t.tag == 'linear':
            out = (t.stop,)
        elif t.tag in ('jump','conditional'):
            check(t.target >= t.stop,'backedge-or-interior',cursor)
            out = (t.target,) if t.tag == 'jump' else (t.stop,t.target)
            branches.add((cursor,t.target))
        else:
            raise Hold(f'{t.tag}:{cursor:#x}')
        edges[cursor] = out
        needed.update(out)
        cursor = t.stop
    proven = set()
    returns = 0
    for a in reversed(edges):
        if not edges[a]:
            check(g.vacant[a].tag == 'ret','non-ret-sink',a)
            returns += 1
        check(proven.issuperset(edges[a]),'external-or-cycle',a)
        proven.add(a)
    i = bisect_right(g.residual,(root,HI+1))-1
    check(i >= 0 and cursor <= g.residual[i][1],'nonresidual',root)
    after = g.next_site.get(cursor)
    check(after is not None,'missing-successor',cursor)
    fence(cursor,after)
    if after == cursor:
        check((after in g.anchors or after in g.ordinary) and after not in g.blocked,'unseparated',after)
    witness = ('word',g.anchors[root][0])
    check(witness in g.refs[root],'missing-word',root)
    for a in range(prev.stop,after):
        check(a not in g.blocked,'guard',a)
        for kind,src in sorted(g.refs.get(a,())):
            if a == root and (kind,src) == witness:
                continue
            if kind in ('encoded','ledger','direct') and (src,a) in branches:
                continue
            raise Hold(f'{kind}:{a:#x}:{src:#x}')
    return cursor,prev.start,prev.stop,after,len(edges),returns,len(branches)


def encode(header, rows):
    return ('\t'.join(header.split())+'\n'+''.join('\t'.join(row)+'\n' for row in rows)).encode('ascii')


def proposal(data, pin, evidence, anchors):
    require(hashlib.sha256(data).hexdigest() == pin,'proposal SHA')
    lines = data.decode('ascii').splitlines()
    entries = [int(line.partition('\t')[0],16) for line in lines[1:]]
    require(entries == sorted(set(entries)) and evidence.keys() >= set(entries),'proposal order, duplicate or held')
    exact = encode('entry end_exclusive cell run_start run_end',
                   (map(hex,(a,evidence[a][0],*anchors[a])) for a in entries))
    require(exact == data,'noncanonical or wrong proposal fields')
    return len(entries)


def controls():
    a = B+16
    g = Atlas(b'\xcc'*48,{a:(0x900000,0x900000,0x900010)}, {a}, residual=[(B,B+48)])
    g.prior[a] = Tile(a-2,a-1,'ret')
    g.next_site[a+4] = a+16
    g.vacant = {a:Tile(a,a+2,'conditional',a+3), a+2:Tile(a+2,a+3,'ret'), a+3:Tile(a+3,a+4,'ret')}
    g.refs[a].add(('word',0x900000))
    result = inspect(g,a)
    require(result == (a+4,a-2,a-1,a+16,3,2,1),'diamond geometry')
    def refusal(reason):
        try:
            inspect(g,a)
        except Hold as e:
            require(str(e).partition(':')[0] == reason,str(e))
        else:
            raise ValueError('missed '+reason)
    first = g.vacant[a]
    for tag,target,reason in [('jump',a+3,'hole-or-interior'), ('conditional',a,'backedge-or-interior'),
                             ('conditional',a+1,'backedge-or-interior'),('conditional',a+4,'hole-or-interior'),
                             ('call',a+3,'call'), ('indirect-control',0,'indirect-control'),
                             ('unknown-or-segment',0,'unknown-or-segment'), ('tail',a+16,'tail')]:
        g.vacant[a] = Tile(a,a+2,tag,target)
        refusal(reason)
    g.vacant[a] = first
    t = g.vacant.pop(a+3)
    refusal('missing-or-owned')
    g.vacant[a+3] = t
    g.blocked.add(a+2)
    refusal('guard')
    g.blocked.clear()
    g.next_site[a+4] = a+4
    refusal('unseparated')
    g.ordinary.add(a+4)
    require(inspect(g,a)[3] == a+4, 'ordinary adjacent successor')
    g.blocked.add(a+4)
    refusal('unseparated')
    g.blocked.clear()
    g.next_site[a+4] = a+16
    g.roots.add(a+3)
    refusal('extra-root')
    g.roots.remove(a+3)
    for x in (a-1,a+4):
        raw = g.raw
        g.raw = raw[:x-B]+b'\0'+raw[x-B+1:]
        refusal('padding')
        g.raw = raw
    for x,kind in [(a-1,'word'),(a,'word'),(a+1,'operand'),(a+3,'direct'),(a+6,'ledger')]:
        g.refs[x].add((kind,a-10))
        refusal(kind)
        g.refs[x].remove((kind,a-10))
    g.refs[a].clear()
    refusal('missing-word')
    sample = b'entry\tend_exclusive\tcell\trun_start\trun_end\n0x400010\t0x400014\t0x900000\t0x900000\t0x900010\n'
    def validate(data,pin=None):
        return proposal(data,pin or hashlib.sha256(data).hexdigest(),{a:result},g.anchors)
    require(validate(sample) == 1 and validate(sample.splitlines(True)[0]) == 0,'proposal')
    for bad,pin in [(sample,'bad'),(sample[:-1],None),(sample.replace(b'14',b'13'),None),
                    (sample+sample.splitlines(True)[1],None),(sample.replace(b'900000',b'900004'),None),
                    (sample.replace(b'\n',b'\r\n'),None),(sample.replace(b'400010',b'400020'),None)]:
        try:
            validate(bad,pin)
        except ValueError:
            continue
        raise ValueError('proposal mutation passed')
    print('PASS invented graph, guards, fences, aliases and proposal controls')


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--baseline',type=Path)
    p.add_argument('--baseline-sha')
    p.add_argument('--proposed',type=Path)
    p.add_argument('--proposal-sha256')
    p.add_argument('--compare',type=Path)
    p.add_argument('--controls',action='store_true')
    p.add_argument('--emit',action='store_true')
    args = p.parse_args()
    if args.controls:
        require(not any(v for k,v in vars(args).items() if k != 'controls'),'controls only')
        return controls()
    require((args.baseline is None) == (args.baseline_sha is None),'baseline pair')
    require((args.proposed is None) == (args.proposal_sha256 is None),'proposal pair')
    require(not args.emit or not (args.baseline or args.proposed),'emit sealed census only')
    g = load(args.baseline,args.baseline_sha)
    accepted, held = {}, {}
    last = 0
    for a in sorted(g.anchors):
        try:
            result = inspect(g,a)
        except Hold as e:
            held[a] = str(e)
            continue
        require(last <= a,'overlap')
        last = result[0]
        accepted[a] = result
    output = {
        'extents.tsv': encode('entry end_exclusive',((hex(a),hex(r[0])) for a,r in accepted.items())),
        'holds.tsv': encode('entry reason',((hex(a),reason) for a,reason in held.items())),
        'tiles.tsv': encode('entry end_exclusive prior prior_end next sites returns branches',
                            ((*map(hex,(a,*r[:4])),*map(str,r[4:])) for a,r in accepted.items()))}
    summary = dict(accepted=len(accepted), held=len(held), bytes=sum(r[0]-a for a,r in accepted.items()),
                   sites=sum(r[4] for r in accepted.values()), returns=sum(r[5] for r in accepted.values()),
                   branches=sum(r[6] for r in accepted.values()), reasons=Counter(x.split(':')[0] for x in held.values()),
                   sha256={name:hashlib.sha256(data).hexdigest() for name,data in output.items()}, authorization='none')
    if args.proposed:
        summary['proposed'] = proposal(args.proposed.read_bytes(),args.proposal_sha256,accepted,g.anchors)
    if args.emit:
        for name,data in output.items():
            (D/name).write_bytes(data)
    print(json.dumps(summary,sort_keys=True))
    if args.compare:
        peer = args.compare.read_bytes()
        ours = output['extents.tsv']
        if peer != ours:
            left, right = set(ours.splitlines()), set(peer.splitlines())
            print('only here:',sorted(left-right),'only peer:',sorted(right-left))
            raise ValueError('peer extent disagreement')
        print('Exact peer extent match')


if __name__ == '__main__':
    main()
