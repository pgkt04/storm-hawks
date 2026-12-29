"""W34 independent veto. Data-only graph over existing W32 instruction starts, never a grant."""
import argparse
from array import array
from bisect import bisect_right
from collections import Counter, defaultdict, deque
import csv
from dataclasses import dataclass
from hashlib import sha256
import io
import json
from pathlib import Path
import re
from struct import unpack_from
import sys

W32 = 'runs/sho-matrix-data-913311e'
W31 = 'runs/sho-mutex-issuance-913311e'
W22 = 'runs/sho-script-owners-913311e'
W2 = 'runs/sho-wave2-913311e/output/CoverageMap/data'
BASELINE = W32 + '/generated'
CAT = '4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1'
SITES = '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e'
INDEX = '1651672dd6aa5d735de275d0900966b0a98c78905a781c296c2f6882888bc4fd'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'tools/offline/checkpoints.tsv': '9b0cd8fb2deb2e2ca2c9b75de64826c1306bded8fe12b07887fd9a8df99711dc',
    W2 + '/seeds.tsv': '8a9cf16af0b4cf90f8099cfc6e174ede3cd4c9c02d031c752fa35143c4149b17',
    W2 + '/eh_stubs.tsv': '1cda4a539f3d6bb9eb8eca1ec2de4f3a55c95ed4005848865ee0d94e2beb31c8',
    W2 + '/funclets.tsv': '9bc6a86729ef9dce977a1faf3b790a354549dd5a792420bce4bee6086b6bbfd6',
    W22 + '/output/PropertyRoots/anchors.tsv': 'a5a858031c9d6aec792c4ca7301155bbee0a32cd989a092a4d4079dfb2cf54ab',
    W22 + '/output/ProtocolRoots/anchors.tsv': 'c5addbc1a9d203be31945a515024ea05300133de510dc6fce2f8a1f49de8afc9',
    W22 + '/output/PropertyRoots/maps.tsv': '26286144ec3aa1038c64b3775829acc88af311ab2093fd04fe46cc89945263ba',
    W22 + '/output/PropertyRoots/refusals.tsv': 'd02880f1ed1b0b41c299580bf1f44baf320b71e28261e205e2228259a9e00610',
    W22 + '/output/ProtocolRoots/refusals.tsv': '261617ac3702bc095b0d977c657a3ef3b66bd259e7e99ecb327af599fa1d186b',
    W22 + '/output/ProtocolRoots/tables.tsv': '03eddd97aa6a1caffde4b66e600a6bd8f61b185320d708db81d0ce31420d8943',
    W32 + '/checks/constructors.tsv': '6464581b25f65b0f1bc26eb34f8963e7b7b2e4160ac04b43574930c2386d0f16',
}
HEAD = b'pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets\n'
VS = b'pc\towner\treasons\n'
TYPES = set('native stop branch ret service bind invoke call initializer data'.split())
CONTRACT = {'service', 'bind', 'invoke', 'initializer', 'data'}
ADDRESS = re.compile(rb'(?<![\w])0[xX]([0-9a-fA-F]+)')
EDGE = re.compile(rb'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+)(?:,FrameAction::(open|close),\d+,(0x[0-9a-f]+),(0x[0-9a-f]+))?\},')


def check(ok, msg):
    if not ok:
        raise ValueError(msg)


def sha(data):
    return sha256(data).hexdigest()


def pin(path, digest):
    raw = path.read_bytes()
    check(sha(raw) == digest, f'digest mismatch: {path}')
    return raw


def tab(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8-sig'), newline=''), delimiter='\t')


def hx(x):
    return int(x, 16) if x else 0


class Image:
    def __init__(self, raw):
        self.raw = raw
        nt = unpack_from('<I', raw, 60)[0]; opt = nt + 24
        check(raw[nt:nt+4] == b'PE\0\0' and unpack_from('<H', raw, opt)[0] == 0x10b, 'PE32 required')
        self.base = unpack_from('<I', raw, opt+28)[0]
        self.entry = self.base + unpack_from('<I', raw, opt+16)[0]
        self.header_bytes = unpack_from('<I', raw, opt+60)[0]
        self.config = self.base + unpack_from('<I', raw, opt+96+80)[0]
        start = opt + unpack_from('<H', raw, nt+20)[0]
        self.sections = {}
        for i in range(unpack_from('<H', raw, nt+6)[0]):
            name, vs, rva, size, pos = unpack_from('<8sIIII', raw, start+40*i)
            rights = unpack_from('<I', raw, start+40*i+36)[0]
            check(pos + size <= len(raw), 'short section')
            self.sections[name.rstrip(b'\0')] = (self.base+rva, min(vs, size), pos, rights)
        self.lo, length, self.pos, flags = self.sections[b'.text']; self.hi = self.lo+length
        check(flags & 0x20000000 and not flags & 0x80000000, '.text rights')

    def words(self, a, n):
        for v, s, o, _ in self.sections.values():
            if v <= a and a+n*4 <= v+s:
                return unpack_from(f'<{n}I', self.raw, o+a-v)
        raise ValueError(f'non-file-backed array: {a:#x}')

    def code(self, a, n):
        check(self.lo <= a <= self.hi-n, 'outside listed text')
        return self.raw[self.pos+a-self.lo:self.pos+a-self.lo+n]

    def pointers(self):
        # Overlapping little-endian dwords including unaligned observations. Data never adds a transfer.
        pat = re.compile(rb'(?=(..['+bytes((self.lo >> 16,))+b'-'+bytes(((self.hi-1) >> 16,))+rb']\x00))', re.S)
        for name, (v, s, o, _) in ((b'.headers',(self.base,self.header_bytes,0,0)),*self.sections.items()):
            for m in pat.finditer(self.raw, o, o+s):
                target = int.from_bytes(m[1], 'little')
                if self.lo <= target < self.hi:
                    yield name.decode(), v+m.start()-o, target


@dataclass(frozen=True)
class Shape:
    pc: int
    owner: int
    cmp: int
    ja: int
    default: int
    reg: int
    table: int
    cases: tuple

    def row(self):
        return ('\t'.join(map(hex, (self.pc, self.owner, self.cmp, self.ja, self.default, self.reg, self.table)))+'\t'+','.join(map(hex, self.cases))+'\n').encode('ascii')


class Graph:
    """No unknown edge. A call may enter its admitted target and conservatively resume locally."""
    def __init__(self, lo, hi):
        self.lo, self.hi = lo, hi
        self.owner = array('I', [0])*(hi-lo)
        self.size = bytearray(hi-lo); self.fall = bytearray(hi-lo)
        self.edge = {}; self.existing = defaultdict(list); self.direct_calls = defaultdict(list)
        self.calls = set(); self.jumps = defaultdict(list)
        self.roots = defaultdict(set); self.role_owner = defaultdict(set)
        self.roles = defaultdict(set); self.starts = set(); self.thunks = set()
        self.extra = {}; self.reason = {}; self.shapes = {}; self.issues = defaultdict(set)

    def own(self, a):
        return self.owner[a-self.lo] if self.lo <= a < self.hi else 0

    def site(self, a):
        return bool(self.lo <= a < self.hi and self.size[a-self.lo])

    def role(self, a, label, whole=True):
        if not self.lo <= a < self.hi: return
        self.roles[a].add(label)
        if self.site(a): self.roots[a].add(label)
        owner = self.own(a)
        if whole and owner:
            self.role_owner[owner].add(label)
            self.roots[owner].add('owner:'+label)

    def successors(self, a, extra):
        t = self.edge.get(a)
        if t is not None: yield t
        n = self.fall[a-self.lo]
        if n: yield a+n
        yield from extra.get(a, ())

    def reach(self, roots, extra):
        parent = array('I', [0])*(self.hi-self.lo); q = deque()
        for a in sorted(roots):
            if self.site(a): parent[a-self.lo] = 1; q.append(a)
        while q:
            a = q.popleft()
            for t in self.successors(a, extra):
                if not parent[t-self.lo]:
                    parent[t-self.lo] = a; q.append(t)
        return parent

    def returns(self, extra, reverse, prev):
        # Least fixed point over static exits. CALL can return to its own caller only if both
        # its admitted callee AND its exact resume may return. A tail JMP inherits its target.
        # Predicates, frame contents and service success are unknown. This is not execution.
        can = bytearray(self.hi-self.lo); q = deque()
        for a,k in self.reason.items():
            if k == 'ret' and self.own(a): can[a-self.lo] = 1; q.append(a)
        switches = defaultdict(list)
        for a,targets in extra.items():
            for t in targets: switches[t].append(a)
        def add(a):
            if can[a-self.lo]: return
            if a in self.calls:
                n = self.fall[a-self.lo]
                if not n or not can[a+n-self.lo] or not can[self.edge[a]-self.lo]: return
            can[a-self.lo] = 1; q.append(a)
        while q:
            t=q.popleft(); n=prev[t-self.lo]
            if n: add(t-n)
            for a in reverse.get(t,()): add(a)
            for a in switches.get(t,()): add(a)
        return can

    def reverse_edges(self):
        back=defaultdict(list); prev=bytearray(self.hi-self.lo)
        for a,t in self.edge.items(): back[t].append(a)
        for i,n in enumerate(self.fall):
            if n: prev[i+n]=n
        return back,prev

    def outward(self, shape, extra, returning):
        # A case / default that cannot return has NO outward resume. Otherwise follow only
        # the *particular* inbound call's recorded resume. Distinct activations may not
        # borrow each others' resume. Tail transfers retain the current outer caller.
        if not any(returning[a-self.lo] for a in (*shape.cases,shape.default)):
            return {},None
        todo=[shape.owner]; owners=set(todo); resumes={}
        while todo:
            o=todo.pop()
            for a,caller,resume in self.direct_calls.get(o,()):
                resumes[a]=resume
                if returning[resume-self.lo] and caller not in owners:
                    owners.add(caller); todo.append(caller)
            for _,caller in self.jumps.get(o,()):
                if caller and caller!=o and caller not in owners:
                    owners.add(caller); todo.append(caller)
        parent={r:None for r in resumes.values()}; q=deque(sorted(parent))
        while q:
            a=q.popleft(); labels=self.roles.get(a) or self.role_owner.get(self.own(a)) or self.roots.get(a)
            if labels:
                path=[]; x=a
                while x is not None: path.append(hex(x)); x=parent[x]
                return resumes,{'path':list(reversed(path)),'roles':sorted(labels)}
            for t in self.successors(a,extra):
                if t not in parent: parent[t]=a; q.append(t)
        return resumes,None

    def case_audit(self, shape, extra, watch):
        # Search to first hit per reason, not an imagined guest run. An unmodified stop has no successors.
        q = deque(sorted(set((*shape.cases,shape.default)))); parent = {a: None for a in q}; hits = {}; sinks = set(); returns = set()
        while q:
            a = q.popleft(); owner = self.own(a)
            labels = self.roles.get(a) or self.role_owner.get(owner) or self.roots.get(a)
            if labels:
                hits.setdefault('case-to-role', (a, sorted(labels))); continue
            if a in watch:
                hits.setdefault('case-to-guard', (a, sorted(map(hex,watch[a])))); continue
            if owner == shape.owner and a <= shape.pc:
                hits.setdefault('case-to-preguard', (a, [])); continue
            kind = self.reason.get(a)
            if kind:
                sinks.add(a)
                if kind == 'ret': returns.add(a)
            for t in self.successors(a, extra):
                if owner == shape.owner == self.own(t) and t <= a:
                    hits.setdefault('case-path-local-backedge', (a, ['edge-to:'+hex(t)]))
                if t not in parent:
                    parent[t] = a; q.append(t)
        evidence = {}
        for key, (end, labels) in hits.items():
            path = []; at = end
            while at is not None:
                path.append(at); at = parent[at]
            evidence[key] = {'labels': labels, 'path': list(map(hex,reversed(path)))}
        return evidence, {'visited': len(parent), 'returns': sorted(map(hex,returns)), 'terminal_count': len(sinks),
                          'terminal_examples': [[hex(a),self.reason[a]] for a in sorted(sinks)[:16]]}


def site_graph(raw, pe, functions, services, edge_data, gaps):
    g = Graph(pe.lo, pe.hi)
    for f in tab(functions):
        a = hx(f['entry_va']); g.starts.add(a)
        if f['thunk'] == '1': g.thunks.add(a)
    svc = {hx(r['va']): r['service'] for r in tab(services)}
    seen = set(); edge_rows = {}; frames = set(); scope_sites = []
    count, body = edge_data.split(b'static constinit const std::array<CallEdge,',1)[1].split(b'> edges{{\n',1)
    for line in body.split(b'}};\n',1)[0].splitlines():
        m = EDGE.fullmatch(line); check(m is not None, 'unrecognized existing edge')
        a,t,n = map(hx,m.groups()[:3]); edge_rows[a] = (t,n)
        if m[4]:
            frames.update((a,t,n,hx(m[5]),hx(m[6])))
            if m[4] == b'open': scope_sites.append(a)
    check(len(edge_rows) == int(count), 'edge count')
    blank = (0,0,0,b'',b'',0); prev2 = prev = blank
    close = 0; pending = []; checks = []; uncertain = set(); boundary = set(); registration = set(); exits = set(); latest_push = None
    glist = [(hx(r['start']),hx(r['end_exclusive'])) for r in tab(gaps)]; gstarts = [a for a,_ in glist]
    kinds = Counter(); stream = io.BytesIO(raw)
    check(next(stream) == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n', 'sites header')
    for line in stream:
        av,sz,ops,ow,m,k,tv,why = line[:-1].split(b'\t'); a = hx(av); n = int(sz); o = hx(ow); t = hx(tv); i=a-g.lo
        check(close <= a < a+n <= pe.hi, 'site order'); close = a+n
        g.size[i]=n
        if o: g.owner[i:i+n] = array('I',[o])*n
        kind = k.decode(); kinds[kind] += 1
        if t: g.existing[t].append(a)
        if not o:
            if t: uncertain.add(t)
            if m==b'CALL': uncertain.add(a+n)
        if o and prev[0]+prev[1]==a and prev[2]!=o and prev[3] not in (b'JMP',b'RET'):
            boundary.add(a)  # Numeric next label only, not an admitted cross-owner fallthrough.
        if prev[0]+prev[1]!=a or prev[2]!=o: latest_push=None
        if t==0x694c8c:
            check(k==b'call' and latest_push is not None,'missing registration evidence')
            push_pc,target=latest_push; registration.update((push_pc,a)); exits.add(target)
        if m==b'PUSH':
            latest_push=(a,pe.words(a+1,1)[0]) if n==5 and pe.code(a,1)==b'\x68' else None
        elif m not in (b'MOV',b'MOVSS'): latest_push=None
        if k == b'service': seen.add(a); checks.append((a,'W32-service:'+svc[a]))
        elif kind in CONTRACT: checks.append((a,'W32-'+kind))
        if m in (b'PUSHFD',b'POPFD'): checks.append((a,'flags-window'))
        if why.startswith(b'offline:'):
            checks.append((a,'denied-checkpoint')); checks.append((t,'denied-static-target'))
        if k in (b'call',b'initializer'):
            check(edge_rows.pop(a,None) == (t,a+n), 'different direct edge/resume')
            g.direct_calls[t].append((a,o,a+n))
            if k==b'call': g.calls.add(a)
        if k==b'branch' and m==b'JMP' and t!=o: g.jumps[t].append((a,o))
        if o and (k == b'branch' or k in (b'call',b'initializer')): g.edge[a] = t
        if o and (kind in CONTRACT or k in (b'native',b'call') or k == b'branch' and m != b'JMP'): g.fall[i] = n
        if k in (b'ret',b'stop'): g.reason[a] = kind if k == b'ret' else why.decode()
        if m == b'PUSH' and n == 5 and pe.code(a,1) == b'\x68': pending.append((a,int.from_bytes(pe.code(a+1,4),'little')))
        if m == b'JMP' and n == 7 and prev[0]+prev[1] == a and prev[3] == b'JA' and prev2[3] == b'CMP' and prev2[0]+prev2[1] == prev[0] and prev2[1]==3:
            cb,jb,ib = pe.code(prev2[0],3),pe.code(prev[0],prev[1]),pe.code(a,7)
            if cb[:1]==b'\x83' and 0xf8<=cb[1]<=0xff and 0<cb[2]<128 and ib[:2]==b'\xff\x24' and ib[2]==0x85+8*(cb[1]-0xf8) and cb[1]!=0xfc and ((len(jb)==2 and jb[0]==0x77) or (len(jb)==6 and jb[:2]==b'\x0f\x87')):
                d = a+int.from_bytes(jb[1:] if len(jb)==2 else jb[2:],'little',signed=True); table=int.from_bytes(ib[3:],'little'); length=(cb[2]+1)*4
                gi = bisect_right(gstarts,table)-1
                valid = table%4==0 and gi>=0 and table+length<=glist[gi][1]
                cases = pe.words(table,length//4) if valid else ()
                s=Shape(a,o,prev2[0],prev[0],d,(cb[1]-0xf8)*4,table,cases); g.shapes[a]=s
                if not valid: g.issues[a].add('not-one-aligned-gap')
                if not o or o in g.thunks or prev[2]!=o or prev2[2]!=o: g.issues[a].add('guard-owner')
                if k!=b'stop' or why!=b'indirect-or-local-branch' or t or prev[4]!=b'branch' or prev[5]!=d or prev2[4]!=b'native' or prev2[5]: g.issues[a].add('guard-ledger')
        prev2, prev = prev, (a,n,o,m,k,t)
    check(seen == set(svc) and not edge_rows and set(kinds)==TYPES, 'unmatched service/edge/site kind')
    # Remove fallthrough into a gap or another owner. No inference from adjacent bytes.
    for i,n in enumerate(g.fall):
        if n and (i+n >= len(g.size) or not g.size[i+n] or g.owner[i+n] != g.owner[i]): g.fall[i]=0
    check(all(g.site(t) and g.own(t) for t in g.edge.values()),'non-owned admitted destination')
    check(len(registration)==2168 and len(exits)==1080,'incomplete W32 registration roles')
    for a in registration: g.role(a,'W32-registration-setup')
    for a in exits: g.role(a,'W32-registered-exit')
    for a in uncertain:
        if g.site(a): g.roots[a].add('orphan-target-or-call-resume')
    for a in boundary: g.roots[a].add('exterior-next-label')
    blocks=edge_data.split(b'static constinit const Block blocks[] = {\n',1)[1].split(b'};\n',1)[0].splitlines()
    check(len(blocks)==45790,'dispatch partition count')
    for line in blocks:
        a,_,o,sym=line[1:-2].split(b','); a=hx(a); o=hx(o)
        check(g.site(a) and g.own(a)==o and sym.startswith(b'&'),'dispatch partition owner')
        if o and a!=o: g.roots[a].add('owned-partition')
    for a,label in checks: g.role(a,label)
    for a in frames: g.role(a,'typed-frame')
    for a in g.thunks: g.role(a,'thunk')
    scopes=set()
    for a in scope_sites:
        check(g.site(a-5) and g.size[a-5-g.lo]==5 and pe.code(a-5,1)==b'\x68','scope installer push')
        scopes.add(pe.words(a-4,1)[0])
    for a,operand in pending:
        b=a+5
        if g.site(b) and g.size[b-g.lo]==6 and pe.code(b,6)==b'\x64\xa1\0\0\0\0' and g.lo<=operand<g.hi:
            g.role(a,'FS-installer'); g.role(operand,'FS-handler')
            if g.site(a-7) and g.size[a-7-g.lo]==2 and pe.code(a-7,2)==b'\x6a\xfe' and g.site(a-5) and g.size[a-5-g.lo]==5 and pe.code(a-5,1)==b'\x68': scopes.add(pe.words(a-4,1)[0])
    scope_targets=set()
    for s in scopes:
        start = s+16; j=0
        while True:
            level,filt,body=pe.words(start+12*j,3)
            if not ((level==0xfffffffe or level<j) and g.lo<=body<g.hi and (not filt or g.lo<=filt<g.hi)): break
            scope_targets.add(body)
            if filt: scope_targets.add(filt)
            j+=1
        check(j>0,'empty EH scope')
    check(len(scopes)==9 and len(scope_targets)==16,'EH scope census')
    for a in scope_targets: g.role(a,'EH-scope')
    for s in g.shapes.values():
        if any(not g.site(t) or not g.own(t) or g.own(t)!=s.owner for t in (*s.cases,s.default)): g.issues[s.pc].add('not-same-owner-start')
        if s.owner and s.owner!=s.pc and not g.issues[s.pc]: g.extra[s.pc]=tuple(dict.fromkeys(s.cases))
    return g, dict(sorted(kinds.items()))


def metadata(g, pe, root, idx, compiler_pins):
    def rows(path): return tab(pin(root/path,PINS.get(path) or compiler_pins[path]))
    def each(rr, cols, label):
        for r in rr:
            for col in cols: g.role(hx(r[col]),label+':'+col)
    each(rows(W32+'/checks/constructors.tsv'), ['root'], 'constructor')
    for r in rows(W2+'/seeds.tsv'):
        g.role(hx(r['va']),'W2:'+r['sources']); g.role(hx(r['redirect']),'W2-redirect')
    each(rows(W2+'/funclets.tsv'), ['va'], 'EH-funclet')
    for r in rows(W2+'/eh_stubs.tsv'):
        g.role(hx(r['stub']),'EH-stub')
        for a in re.findall(r'0x[0-9a-f]+',r['parent_entries']): g.role(hx(a),'EH-parent')
    check(pe.words(pe.config,1)[0]>=72,'short PE load config')
    va,n=pe.words(pe.config+64,2)
    for rva in pe.words(va,n): g.role(pe.base+rva,'SafeSEH')
    for r in rows('tools/offline/checkpoints.tsv'):
        if r['image']=='sho':
            label='policy:'+r['id']; pc=hx(r['primary_va']); g.role(pc,label)
            for a in r['additional_evidence_vas'].split():
                if a!='-': g.role(hx(a),label+':evidence')
    for kind in ('PropertyRoots','ProtocolRoots'):
        for name in ('anchors','refusals'):
            each(rows(W22+'/output/'+kind+'/'+name+'.tsv'),['entry','witness','owner'],kind+':'+name)
    bindings=json.loads(pin(root/W32/'checks/service-bindings.json',idx['integrity']['checks/service-bindings.json']))
    for loc,why in bindings['not_services'].items():
        pc=hx(loc)
        if g.site(pc): check(g.reason.get(pc)==why, 'unmatched sealed negative service control at '+loc)
        g.role(pc,'W32-bound-service-negative:'+why,False)
    preflight=json.loads(pin(root/W22/'checks/preflight.json',compiler_pins[W22+'/checks/preflight.json']))
    for rec in preflight['summary']['clear_destination_closures'].values():
        for a in rec['owners']: g.role(hx(a),'script-prior-callee')
    startup=json.loads(pin(root/W32/'checks/startup.json',idx['integrity']['checks/startup.json']))
    for rec in startup['native_review']:
        if rec['review_only']: g.role(hx(rec['entry']),'startup-review')
    for r in rows(W22+'/output/PropertyRoots/maps.tsv'):
        for k,v in r.items():
            if k.endswith('_va'): g.role(hx(v),'property-map:'+k)
    for r in rows(W22+'/output/ProtocolRoots/tables.tsv'):
        for a in re.findall(r'0x[0-9a-f]+',r['known_slot_cell_target']): g.role(hx(a),'protocol-slot')
    # W32 sealed compiler pins for historical grants. Do not execute any historical verifier.
    old = {'sho-methods-913311e/approved/proposed.tsv','sho-shutdown-913311e/proposed.tsv','sho-script-owners-913311e/proposed.tsv','sho-window-contracts-913311e/output/CharFlow/grants.tsv'}
    for k in ('allocation-sites','release-sites','aligned-storage','numeric-abi','matrix-data','mutex-issuance'): old.add('sho-'+k+'-913311e/approved.tsv')
    for rel in sorted(old):
        for r in rows('runs/'+rel):
            for col,v in r.items():
                if v and v.startswith('0x') and col not in ('end_exclusive','run_end'): g.role(hx(v),'prior:'+rel.split('/')[0]+':'+col)
    # Quarantine concrete code addresses mentioned by the immutable producer and runtime contracts.
    # Only text-range numeric literals, never source execution; an accidental match is a safe veto.
    scanned=0
    for rel,digest in idx['source_snapshot'].items():
        if not rel.startswith(('tools/lift/whole/','tools/lift/integer/')) or not rel.endswith(('.hpp','.cpp','.py')): continue
        if Path(rel).name.startswith(('check_', 'audit_')): continue
        for m in ADDRESS.finditer(pin(root/W32/'source'/rel,digest)):
            a=hx(m[1]); g.role(a,'frozen-contract:'+Path(rel).name)
        scanned+=1
    g.role(pe.entry,'PE-entry'); g.role(0x4012b0,'W20-window-procedure'); g.role(0x694c8c,'W17-registration')
    for a in (0x694ec8,0x6958aa): g.role(a,'sealed-C-initializer')
    return scanned


def pointer_screen(g, pe):
    guards=defaultdict(set); watches=defaultdict(set); table_cells={}; table_operands={}; direct=defaultdict(list); evidence=defaultdict(list)
    for s in g.shapes.values():
        for a in range(s.cmp,s.pc+7): guards[a].add(s.pc); watches[a].add(s.pc)
        for i,t in enumerate(s.cases):
            table_cells.setdefault((s.table+4*i,t),set()).add(s.pc)
            for a in range(s.table+4*i,s.table+4*i+4): watches[a].add(s.pc)
        table_operands.setdefault((s.pc+3,s.table),set()).add(s.pc)
        for t in (*s.cases,s.default):
            if g.site(t):
                for a in range(t,t+g.size[t-g.lo]): watches[a].add(s.pc)
    for t,pcs in watches.items():
        for j in pcs:
            s=g.shapes[j]
            if s.cmp<t<s.pc+7 or s.table<=t<s.table+4*len(s.cases):
                for a in g.existing.get(t,()):
                    g.issues[j].add('direct-guard-or-table-arrival'); direct[j].append([hex(a),hex(t)])
            elif t != s.owner:
                for a in g.existing.get(t,()):
                    if g.own(a)!=s.owner:
                        g.issues[j].add('foreign-direct-interior-arrival'); direct[j].append([hex(a),hex(t)])
    extra_flags=Counter(); aliases=defaultdict(list)
    owners={s.owner for s in g.shapes.values() if s.owner}
    for sec,at,t in pe.pointers():
        exempt=table_cells.get((at,t),set()) | table_operands.get((at,t),set())
        for j in watches.get(t,())-exempt if t in watches else ():
            g.issues[j].add('extra-address-word'); evidence[j].append([sec,hex(at),hex(t)])
        # All initialized sections, every listed target, not merely candidate-owner entries.
        # Only an accounted case slot of a structurally valid same-owner table is exempt.
        if not (exempt & g.extra.keys()) and g.site(t):
            label='address-taken-entry' if t in g.starts else 'address-taken-site'
            g.roots[t].add(label); aliases[t].append((sec,at)); extra_flags[label]+=1
            if g.own(t) in owners: extra_flags['candidate_site_words']+=1
    for s in g.shapes.values():
        for t in s.cases:
            for j in guards.get(t,()):
                g.issues[s.pc].add('projected-guard-arrival'); g.issues[j].add('projected-guard-arrival')
    return guards,direct,evidence,aliases,dict(extra_flags)


def trace(g,parents,a):
    if parents[a-g.lo]==0: return None
    p=[a]
    while parents[p[-1]-g.lo]!=1: p.append(parents[p[-1]-g.lo])
    return list(reversed(p))


def census(g,pe):
    guards,direct,words,aliases,stats=pointer_screen(g,pe)
    modes=[('baseline',{}),('all_cases',g.extra)]; reports={j:{} for j in g.shapes}; roots_by_mode={}
    reverse,prev=g.reverse_edges(); returning={}
    for mode,extra in modes:
        parents=g.reach(g.roots,extra); roots_by_mode[mode]=len(parents)-parents.count(0)
        returning[mode]=g.returns(extra,reverse,prev)
        for pc,s in g.shapes.items():
            r=reports[pc]; r[mode]={}; m=r[mode]
            m['owner_may_return']=bool(s.owner and returning[mode][s.owner-g.lo]); m['switch_may_return']=bool(returning[mode][pc-g.lo])
            path=trace(g,parents,pc)
            if path:
                g.issues[pc].add('root-reaches-switch:'+mode); m['arrival']={'path':list(map(hex,path)), 'origins':sorted(g.roots[path[0]]), 'entry_words':[[n,hex(a)] for n,a in aliases.get(path[0],())]}
            if pc in g.extra:
                hits,endpoints=g.case_audit(s,extra,guards); m['case_cut']=endpoints; m['case_hits']=hits
                g.issues[pc].update(k+':'+mode for k in hits)
                resumes,hazard=g.outward(s,extra,returning[mode])
                m['matched_resumes']={hex(a):hex(r) for a,r in sorted(resumes.items())}
                if hazard:
                    m['outward_hazard']=hazard; g.issues[pc].add('matched-resume-to-role:'+mode)
    for pc,s in g.shapes.items():
        if s.owner in g.role_owner: g.issues[pc].add('protected-owner')
        # An address-taken entry stays held even if its own entry currently cannot reach the switch.
        if 'address-taken-entry' in g.roots.get(s.owner,()): g.issues[pc].add('address-taken-owner')
        r=reports[pc]
        if r['all_cases']['owner_may_return'] and not r['baseline']['owner_may_return']:
            g.issues[pc].add('newly-returning-owner')
        callers = g.direct_calls.get(s.owner,()); tails=[(a,o) for a,o in g.jumps.get(s.owner,()) if o!=s.owner]
        protected_callers = {hex(a): sorted(g.role_owner[o]) for a,o,*_ in (*callers,*tails) if o in g.role_owner}
        if protected_callers: g.issues[pc].add('protected-direct-caller')
        r.update(row=s.row().decode().strip(), owner_roles=sorted(g.role_owner.get(s.owner,())), extra_words=words[pc], other_arrivals=direct[pc], direct_callers=[[hex(v) for v in x] for x in callers], direct_tail_jumps=[[hex(v) for v in x] for x in tails], protected_direct_callers=protected_callers, owner_words=[[n,hex(a)] for n,a in aliases.get(s.owner,())], reasons=sorted(g.issues[pc]))
    gains=[hex(a) for a in sorted(g.starts) if not returning['baseline'][a-g.lo] and returning['all_cases'][a-g.lo]]
    return reports,dict(reachable=roots_by_mode, newly_returnable_in_all_case_projection=gains, address_words=stats, protected_owners=len(g.role_owner), roots=len(g.roots), shapes=len(g.shapes), projected=len(g.extra))


def approved(raw, report, shapes):
    check(raw.startswith(HEAD) and len(raw)>len(HEAD) and raw.endswith(b'\n') and b'\r' not in raw,'empty approval or invalid header/LF')
    allow={}; last=0
    for line in raw[len(HEAD):].splitlines(keepends=True):
        a=hx(line.split(b'\t',1)[0]); check(a>last and a in shapes and line==shapes[a].row(),'unknown/unsorted/altered selection')
        check(not report[a]['reasons'], f'{a:#x}: vetoed: {report[a]["reasons"]}'); allow[a]=shapes[a]; last=a
    return allow


def compare_post(base,post,raw,allow,files):
    post_files=json.loads((post/'generated.json').read_bytes())['files']
    check(pin(post/'switches.tsv',post_files['switches.tsv'])==raw,'post sidecar differs')
    for f in ('program.cpp','services.tsv','gaps.tsv','unlisted.bin'):
        check(post_files[f]==files[f],'post changed protected file pin: '+f)
        pin(post/f,files[f])
    compare_rows(pin(base/'sites.tsv',SITES),pin(post/'sites.tsv',post_files['sites.tsv']),allow)
    compare_functions(pin(base/'functions.tsv',files['functions.tsv']),pin(post/'functions.tsv',post_files['functions.tsv']),allow)


def compare_rows(before, after, allow):
    src=io.BytesIO(before); dest=io.BytesIO(after); changed=set()
    check(next(src)==next(dest),'post sites header')
    for old in src:
        new=next(dest,b''); a=hx(old.split(b'\t',1)[0])
        if a in allow:
            fs=old[:-1].split(b'\t'); check(fs[-3:]==[b'stop',b'',b'indirect-or-local-branch'],'baseline stop')
            old=b'\t'.join(fs[:-3]+[b'switch',b'',b''])+b'\n'; changed.add(a)
        check(new==old,'post role/ledger drift at '+hex(a))
    check(not dest.read(1) and changed==set(allow),'extra or missing sites')


def compare_functions(before,after,allow):
    counts=Counter(s.owner for s in allow.values()); src=io.BytesIO(before); dest=io.BytesIO(after)
    check(next(src)==next(dest),'post function header')
    for old in src:
        a=hx(old.split(b'\t',1)[0]); n=counts.pop(a,0)
        if n:
            prefix,number=old.rsplit(b'\t',1); old=prefix+b'\t'+str(int(number)-n).encode()+b'\n'
        check(next(dest,b'')==old,'post owner drift')
    check(not counts and not dest.read(1),'extra or absent owners')


def predecessor(root,cat,now,service_rows):
    # The predecessor and the eight selected service identities have independent, fixed seals.
    old=root/W31/'generated'; files=json.loads(pin(old/'generated.json','029c81860c0fd788566b340f67b2407ef1aa8b8536059db3a0f64402e61c1fb6'))['files']
    for name in ('program.cpp','gaps.tsv','unlisted.bin'):
        check(files[name]==cat['files'][name], 'W31 immutable layout changed')
    grants={hx(r['pc']):r for r in tab(pin(root/W32/'approved.tsv',cat['inputs']['compiler'][W32+'/approved.tsv']))}
    check(len(grants)==8,'matrix grant count'); count=0
    old_data=io.BytesIO(pin(old/'sites.tsv','d053e327ba28f74669b5f51dfae9dae737e50b19aed8de820e90d3eb7e3180e1'))
    new_data=io.BytesIO(now)
    check(next(old_data)==next(new_data),'W31/W32 schema')
    for line in old_data:
        new=new_data.readline()
        if new!=line:
            f=line[:-1].split(b'\t'); pc=hx(f[0]); rec=grants.get(pc)
            check(rec and f[3].decode()==rec['owner'] and f[4:6]==[b'CALL',b'stop'] and f[6].decode()==rec['target'] and f[7]==b'call-thunk' and hx(rec['resume'])==pc+int(f[1]),'unexpected W31 stop')
            f[5]=b'service'; f[7]=b''; check(b'\t'.join(f)+b'\n'==new,'unexpected W32 change'); count+=1
    check(count==len(grants) and not new_data.read(1),'W31/W32 site delta')
    def bound(raw): return {hx(r['va']):(r['service'],r['import']) for r in tab(raw)}
    old_s=bound(pin(old/'services.tsv',files['services.tsv']))
    new_s=bound(service_rows)
    check(len(old_s)==1953 and len(new_s)==1961 and set(new_s)-set(old_s)==set(grants) and
          all(new_s.get(pc)==binding for pc,binding in old_s.items()) and
          all(new_s[pc][0]==g['service'] for pc,g in grants.items()), 'W31/W32 service or previous binding delta')


def replay(g, selected):
    # Monotone all-cases screen plus an explicit recomputation for the actual subset.
    overlay={a:tuple(dict.fromkeys(s.cases)) for a,s in selected.items()}
    observed=g.starts | g.roots.keys()
    baseline=g.reach(observed,{}); check(baseline==g.reach(observed,overlay),'new reach from an owner entry or protected/address-taken root')
    reverse,prev=g.reverse_edges(); r0=g.returns({},reverse,prev); r1=g.returns(overlay,reverse,prev)
    check(all(r0[a-g.lo]==r1[a-g.lo] for a in observed), 'new may-return from an entry or protected root')
    return {'switches':len(selected),'observation_sites':len(observed),'root_reach_equal':True,'entry_and_root_may_return_equal':True}


def origin_probe(g,selected):
    # Negative-only contrast: treating a private return PC as an independent entry is NOT
    # a W32 edge. Keep those hypothetical results apart from the actual all-entry proof.
    origins=g.starts | g.roots.keys(); extra={a:g.extra[a] for a in selected}; result={}
    denied={r for incoming in g.direct_calls.values() for _,_,r in incoming}
    for name,roots in [('all-owners-and-roles',origins),('all-owners-roles-and-listed-call-resumes',origins|denied)]:
        result[name]={}
        for mode,overlay in [('before',{}),('selected',extra),('all-case',g.extra)]:
            parent=g.reach(roots,overlay); result[name][mode]={'starts':len(roots),'reached':len(parent)-parent.count(0),
                'dispatch_path':{hex(a):list(map(hex,trace(g,parent,a) or [])) for a in selected}}
    return result

def main():
    p=argparse.ArgumentParser(description=__doc__, allow_abbrev=False)
    p.add_argument('--root',type=Path,required=True); p.add_argument('--baseline',type=Path,required=True)
    p.add_argument('--baseline-sha',required=True); p.add_argument('--baseline-catalog-sha',required=True)
    p.add_argument('--veto',type=Path); p.add_argument('--receipt',type=Path); p.add_argument('--origin-observations',type=Path)
    p.add_argument('--approved',type=Path); p.add_argument('--approved-sha'); p.add_argument('--post',type=Path)
    a=p.parse_args(); check((a.baseline_sha,a.baseline_catalog_sha)==(SITES,CAT),'not reviewed W32 baseline')
    root=a.root.resolve(); b=a.baseline.resolve(); cat=json.loads(pin(b/'generated.json',CAT)); files=cat['files']; check(files['sites.tsv']==SITES,'baseline sites pin')
    idx=json.loads(pin(root/W32/'INDEX.json',INDEX)); pe=Image(pin(root/IMAGE,PINS[IMAGE]))
    raw_sites=pin(b/'sites.tsv',SITES); services=pin(b/'services.tsv',files['services.tsv'])
    predecessor(root,cat,raw_sites,services)
    g,kinds=site_graph(raw_sites,pe,pin(b/'functions.tsv',files['functions.tsv']),services,pin(b/'program.cpp',files['program.cpp']),pin(b/'gaps.tsv',files['gaps.tsv']))
    del raw_sites
    contract_files=metadata(g,pe,root,idx,cat['inputs']['compiler']); reports,summary=census(g,pe)
    veto=VS+b''.join((f'{a:#x}\t{g.shapes[a].owner:#x}\t'+','.join(r['reasons'])+'\n').encode('ascii') for a,r in reports.items() if r['reasons'])
    passing={a:g.shapes[a] for a,r in reports.items() if not r['reasons']}
    summary.update(authorization='none; negative screen only',W32_index=INDEX,W31_sealed_matrix_deltas=8,sites=SITES,catalog=CAT,kinds=kinds,contract_sources=contract_files,veto_sha256=sha(veto),held=len(reports)-len(passing),not_vetoed=list(map(hex,passing)),not_vetoed_projection=replay(g,passing))
    check((a.approved is None)==(a.approved_sha is None) and (not a.post or a.approved),'need independent approved pins')
    if a.approved:
        raw=pin(a.approved,a.approved_sha); allow=approved(raw,reports,g.shapes); summary['approved_count']=len(allow)
        summary['approved_projection']=summary['not_vetoed_projection'] if allow==passing else replay(g,allow)
        if a.post: compare_post(b,a.post,raw,allow,files); summary['post']='exact role/ledger comparison'
    if a.origin_observations:
        obs=origin_probe(g,allow if a.approved else passing)
        a.origin_observations.write_bytes((json.dumps(obs,sort_keys=True,indent=2)+'\n').encode('ascii'))
    if a.veto: a.veto.write_bytes(veto)
    if a.receipt: a.receipt.write_bytes((json.dumps({'summary':summary,'records':{hex(k):v for k,v in reports.items()}},indent=2,sort_keys=True)+'\n').encode('ascii'))
    print(json.dumps(summary,sort_keys=True))


if __name__=='__main__':
    try: main()
    except (ValueError,OSError,KeyError,StopIteration) as e: sys.exit('refused: '+str(e))
