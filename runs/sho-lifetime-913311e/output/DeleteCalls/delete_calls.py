"""Read-only W18 storage-release witness. Never imports repository code or executes guest operations.

review(repo) returns (selected, receipt); selected maps exact PC to six-column tuple.
Rows authorize no action by themselves: live-base/family, call-context, definedness and all
existing control gates are mandatory at runtime. No destructor or null release is inferred.
"""
import argparse
import bisect
import csv
import gzip
import hashlib
import json
import re
import struct
from collections import Counter, defaultdict, deque
from dataclasses import dataclass
from pathlib import Path

W16 = 'runs/sho-machine-ops-913311e/'
W6 = 'runs/sho-init-913311e/export/indexed/'
LISTING = 'sho.text.jsonl.gz'
FILES = {
    'image': ('Storm Hawks Sky Race/dev/game/sho.exe', '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'),
    'owners': ('runs/sho-methods-913311e/approved/export/functions.tsv', 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b'),
    'inventory': (W16+'INDEX.json', '55d084c52340d9687bc8769161ab65a27972d835e10198adadbc895cae3906df'),
    'sites': (W16+'generated/sites.tsv', 'f0840ae302d126474ba7eb7bd94a0fe62f6f366d20f27198be79ff33eadf758a'),
    'index': (W6+'index.json', 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'),
    'listing': (W6+LISTING, 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'),
    'widths': (W6+LISTING+'.widths', 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'),
    'bands': (W6+LISTING+'.tsv', '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'),
    'registers': (W6+LISTING+'.registers.tsv', 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489'),
    'roots': (W16+'checks/startup.json', 'c4353d3b3d26cb825224e089fe09922aec5bbab0d784633b34c74dc7f1fac0dc'),
    'prior': ('runs/sho-libraries-913311e/output/HeapReview/evidence.json', '8c41f876ca55641ae609ad5bfd7c4ff32a58210874103e20dddfee46ce233b43'),
}
HEADER = 'pc\towner\tresume\ttarget\tslot\tservice\n'
NAMES = {'release_new': '??3@YAXPAX@Z', 'release_array': '??_V@YAXPAX@Z', 'allocate_new': '??2@YAPAXI@Z'}
PROVIDER = 'MSVCR80.dll'
ESP = ['register', 16, 4]
FOUR = ['const', 4, 4]
SPACE = ['space', 'ram', 0]
DATA = {'COPY', 'LOAD', 'STORE', 'INT_ADD', 'INT_SUB', 'INT_LESS', 'INT_SLESS', 'INT_SBORROW', 'INT_CARRY',
        'INT_SCARRY', 'INT_MULT', 'INT_AND', 'INT_EQUAL', 'POPCOUNT'}
SOURCE_OPS = DATA | {'INT_OR','INT_XOR','INT_SRIGHT','INT_RIGHT','INT_LEFT','INT_NOTEQUAL',
                     'BOOL_NEGATE','BOOL_OR','BOOL_AND','BRANCH','CBRANCH'}


def need(ok, why):
    if not ok:
        raise ValueError(why)


def tables(path):
    with path.open(encoding='ascii', newline='') as f:
        yield from csv.DictReader(f, delimiter='\t', quoting=csv.QUOTE_NONE)


def pinned(repo):
    paths = {k: repo / path for k, (path, _) in FILES.items()}
    for k, p in paths.items():
        with p.open('rb') as f:
            need(hashlib.file_digest(f, 'sha256').hexdigest() == FILES[k][1], 'unreviewed '+k)
    return paths


class PE:
    """Unbound normal import identities from the inert, pinned PE32, not function labels."""
    def __init__(self, image):
        self.image = image
        def fields(fmt, at):
            return struct.unpack_from('<'+fmt, image, at)
        pe, = fields('I', 0x3c)
        opt = pe+24
        width, count = fields('HH', pe+4)
        need(image[:2] == b'MZ' and image[pe:pe+4] == b'PE\0\0' and width == 0x14c and
             fields('H', opt)[0] == 0x10b and fields('I', opt+92)[0] == 16, 'not reviewed PE32')
        self.base, = fields('I', opt+28)
        section = opt + fields('H', pe+20)[0]
        self.regions = []
        for at in range(section, section+count*40, 40):
            vs, rva, rs, off = fields('IIII', at+8)
            self.regions.append((self.base+rva, min(vs, rs), off, fields('I', at+36)[0]))
        def directory(i):
            return fields('II', opt+96+8*i)
        need(directory(11) == directory(13) == (0, 0), 'bound/delay tables outside supported image')
        def read(rva, size):
            return self.raw(self.base+rva, size)
        def word(rva):
            return int.from_bytes(read(rva, 4), 'little')
        def name(rva):
            # All reviewed ASCII PE import/module names are in one backed section.
            at, _ = self.map(self.base+rva, 1)
            end = image.index(b'\0', at, at+4096)
            return read(rva, end-at+1)[:-1].decode('ascii')
        start, length = directory(1)
        iat, iat_size = directory(12)
        self.imports = {}
        for pos in range(start, start+length, 20):
            ilt, stamp, chain, dll, dest = struct.unpack('<IIIII', read(pos, 20))
            if not any((ilt, stamp, chain, dll, dest)):
                break
            need(ilt and dest and dll and not stamp, 'missing unbound ILT/IAT')
            module = name(dll)
            for off in range(0, iat_size, 4):
                item = word(ilt+off)
                need(iat <= dest+off <= iat+iat_size-4 and word(dest+off) == item, 'ILT/IAT disagreement')
                if not item:
                    break
                slot = self.base+dest+off
                need(slot not in self.imports, 'duplicate IAT slot')
                self.imports[slot] = (module, None if item & 0x80000000 else name(item+2))
            else:
                raise ValueError('unterminated ILT')
        else:
            raise ValueError('unterminated import descriptors')

    def map(self, va, sz):
        (off, flags), = [(off+va-base, flags) for base, size, off, flags in self.regions
                         if base <= va and va+sz <= base+size]
        return off, flags

    def raw(self, va, size):
        off, _ = self.map(va, size)
        return self.image[off:off+size]

    def providers(self, owners):
        out = {}
        for family, symbol in NAMES.items():
            slot, = [p for p, identity in self.imports.items() if identity == (PROVIDER, symbol)]
            need(self.map(slot, 4)[1] & 0xe0000000 == 0x40000000, 'IAT not read-only data')
            encoded = slot.to_bytes(4, 'little')
            need(self.image.count(encoded) == 1, 'ambiguous provider reference')
            raw = b'\xff\x25'+encoded
            target, = [p for p in owners.thunks if owners.exact(p, 6) and self.raw(p, 6) == raw]
            need(self.map(target, 6)[1] & 0xe0000000 == 0x60000000, 'thunk not read-execute code')
            out[target] = (slot, family)
        return out


class Layout:
    def __init__(self, records):
        self.entries = set()
        self.thunks = set()
        self.handlers = set()
        intervals = []
        self.bounds = {}
        for r in records:
            p = int(r['entry_va'], 16)
            bounds = [(int(a,16), int(b,16)+1) for a,b in
                      (s.split('-') for s in r['inclusive_ranges'].split(';'))]
            self.bounds[p] = bounds
            need(p not in self.entries and any(a <= p < b for a,b in bounds) and
                 sum(b-a for a,b in bounds) == int(r['body_byte_count']), 'broken owner map')
            self.entries.add(p)
            if r['thunk'] == '1':
                self.thunks.add(p)
            if not r['name'].startswith('FUN_'):
                self.handlers.add(p)  # conservative: do not grant on a named handler/other special entry
            intervals.extend((a,b,p) for a,b in bounds)
        self.spans = sorted(intervals)
        self.starts = [s[0] for s in self.spans]
        need(all(a[1] <= b[0] for a,b in zip(self.spans, self.spans[1:])), 'overlapping owners')

    def contains(self, p, start, end):
        i = bisect.bisect_right(self.starts, start)-1
        return i >= 0 and self.spans[i][2] == p and end <= self.spans[i][1]

    def exact(self, p, size):
        return self.bounds.get(p) == [(p, p+size)]


@dataclass(slots=True)
class Row:
    pc: int
    size: int
    n: int
    owner: int
    form: str
    kind: str
    target: int
    reason: str
    raw: bytes
    ops: list | None = None
    widths: tuple = ()

    @property
    def end(self):
        return self.pc+self.size


def index_sites(path, providers):
    incoming, graph, calls = defaultdict(set), defaultdict(list), []
    counts = Counter()
    with path.open(encoding='ascii') as f:
        next(f)
        for line in f:
            v,s,_,o,m,k,t,why = line.rstrip('\n').split('\t')
            if not t:
                continue
            target, pc = int(t,16), int(v,16)
            incoming[target].add(pc)
            if k == 'call':
                graph[int(o,16)].append((pc,target))
            if target in providers and providers[target][1].startswith('release_'):
                counts[providers[target][1]+'/'+m+'/'+k+'/'+why] += 1
                if (m,k,why,s) == ('CALL','stop','call-thunk','5') and o:
                    calls.append((pc,int(o,16),target))
    return calls, graph, incoming, counts


def routes(graph, start):
    found = {start: ()}
    q = deque([start])
    while q:
        owner = q.popleft()
        for pc,dest in graph.get(owner, ()):
            if dest not in found:
                found[dest] = found[owner] + ((pc,dest),)
                q.append(dest)
    return found


def load_ranges(path, pe, ranges):
    intervals = []
    for a,b in sorted(ranges):
        if intervals and a <= intervals[-1][1]:
            intervals[-1] = intervals[-1][0], max(b, intervals[-1][1])
        else:
            intervals.append((a,b))
    rows, i = {}, 0
    with path.open(encoding='ascii') as f:
        next(f)
        for line in f:
            pc = int(line[:line.index('\t')],16)
            while i < len(intervals) and pc >= intervals[i][1]:
                i += 1
            if i == len(intervals):
                break
            if pc >= intervals[i][0]:
                _,s,n,o,m,k,t,why = line.rstrip('\n').split('\t')
                rows[pc] = Row(pc,int(s),int(n),int(o or '0',16),m,k,int(t or '0',16),why,pe.raw(pc,int(s)))
    return rows


DIRECT_RAM = re.compile(rb'\["(?:CALL|BRANCH|CBRANCH)",null,\[\["ram",([0-9]+),4\]')


def attach_listing(paths, rows, incoming):
    index = json.loads(paths['index'].read_bytes())
    need(index['language'] == 'x86:LE:32:default' and index['ram_id'] == 417 and
         index['sha256'] == FILES['image'][1], 'wrong W6 listing')
    widths = paths['widths'].read_bytes()
    covered = {v for row in rows.values() for v in range(row.pc,row.end)}
    bands = {p & ~0xffff for p in rows}
    additional = set()
    with paths['listing'].open('rb') as f:
        for r in tables(paths['bands']):
            f.seek(int(r['file_offset']))
            data = f.read(int(r['compressed_bytes']))
            need(hashlib.sha256(data).hexdigest() == index['bands'][r['band_va']], 'wrong band')
            text = gzip.decompress(data)
            # In addition to W16 transfers, include literal transfer destinations in *every*
            # ordered W6 operation, not just the final operation of an instruction. This also
            # sees known REP early-exit edges. Unknown indirect edges remain blocked at runtime.
            for match in DIRECT_RAM.finditer(text):
                dest = int(match[1])
                if dest in covered:
                    start = text.rfind(b'\n',0,match.start())+1
                    source = int(text[start+1:text.index(b',',start)])
                    if source not in incoming[dest]:
                        additional.add((source,dest))
                        incoming[dest].add(source)
            if int(r['band_va'],16) not in bands:
                continue
            off = int(r['widths_offset'])
            for line in text.splitlines():
                p = int(line[1:line.index(b',')])
                n = line.count(b'["space",')
                row = rows.get(p)
                if row is not None:
                    v,s,m,ops = json.loads(line)
                    need((v,s,m,len(ops)) == (p,row.size,row.form,row.n) and n == sum(
                        op in ('LOAD','STORE') and args[0] == SPACE for op,_,args in ops), 'W6/W16 row join')
                    row.ops, row.widths = ops, tuple(widths[off:off+n])
                off += n
            need(off == int(r['widths_offset'])+int(r['widths_bytes']), 'band width cardinality')
    need(all(v.ops is not None for v in rows.values()), 'missing exact listing rows')
    return len(additional)


def reg(i):
    return ['register', i*4, 4]


def exact_call(r, target):
    return (r.form == 'CALL' and r.size == 5 and r.raw == b'\xe8'+(target-r.end).to_bytes(4,'little',signed=True)
            and r.target == target and r.widths == (8,) and r.ops == [
                ['INT_SUB',ESP,[ESP,FOUR]], ['STORE',None,[SPACE,ESP,['const',r.end,4]]],
                ['CALL',None,[['ram',target,4]]]])


def push_source(r):
    if r.form != 'PUSH' or r.kind != 'native' or r.size != 1 or not 0x50 <= r.raw[0] <= 0x57 or r.raw == b'\x54':
        return None
    src = reg(r.raw[0]-0x50)
    tmp = ['unique',267520,4]
    return src if r.widths == (8,) and r.ops == [['COPY',tmp,[src]],['INT_SUB',ESP,[ESP,FOUR]],
                                                 ['STORE',None,[SPACE,ESP,tmp]]] else None


def clean(r):
    # Exact cdecl ADD ESP,4, including its unconditional flag writes. No service cleanup.
    z = ['const',0,4]
    def flag(a): return ['register',a,1]
    def u(a, size=4): return ['unique',a,size]
    return r.form == 'ADD' and r.kind == 'native' and r.raw == b'\x83\xc4\x04' and not r.widths and r.ops == [
        ['INT_CARRY',flag(512),[ESP,FOUR]], ['INT_SCARRY',flag(523),[ESP,FOUR]], ['INT_ADD',ESP,[ESP,FOUR]],
        ['INT_SLESS',flag(519),[ESP,z]], ['INT_EQUAL',flag(518),[ESP,z]],
        ['INT_AND',u(301056),[ESP,['const',255,4]]], ['POPCOUNT',u(301312,1),[u(301056)]],
        ['INT_AND',u(301568,1),[u(301312,1),['const',1,1]]], ['INT_EQUAL',flag(514),[u(301568,1),['const',0,1]]]]


def register_sub(r):
    # Optional interval between PUSH and E8: SUB reg32,reg32. No memory, no ESP write.
    if not (r.kind == 'native' and r.form == 'SUB' and len(r.raw) == 2 and r.raw[0] == 0x2b and
            r.raw[1] >= 0xc0 and not r.widths):
        return False
    dst,src = reg((r.raw[1]>>3)&7), reg(r.raw[1]&7)
    return (dst != ESP and ['INT_SUB',dst,[dst,src]] in r.ops and all(
        op in DATA and op not in ('LOAD','STORE') and out is not None and
        (out[0] == 'unique' or out == dst or out[0] == 'register' and out[1] >= 0x200) for op,out,_ in r.ops))


def interior_clear(incoming, start, end):
    return not any(incoming.get(v) for v in range(start+1, end))


def volatile_tail(call, rows, layout):
    pc, defs, cleanup = call.end, {}, None
    tail = []
    for _ in range(12):
        r = rows.get(pc)
        if not r or r.owner != call.owner or not layout.contains(r.owner,r.pc,r.end) or r.kind != 'native':
            return None
        if clean(r):
            if cleanup is not None:
                return None
            cleanup = pc
        else:
            if not post_dword(r):
                return None
            if cleanup is None and (len(tail) >= 3 or r.form != 'MOV'):
                return None
        # Ordered read/definition inventory only: no values, branching, P-Code evaluation or emulation.
        for op,out,args in r.ops:
            for space, offset, size in args:
                if space == 'register' and any(offset < rs+4 and rs < offset+size and rs not in defs
                                               for rs in (0,4,8)):
                    return None
            if out and out[0] == 'register' and out[1] in (0,4,8) and out[2] == 4:
                defs.setdefault(out[1],pc)
        tail.append(pc)
        if cleanup is not None and len(defs) == 3:
            return (cleanup,defs,tail)
        pc = r.end
    return None


def load_source(r, src):
    if r.kind != 'native' or r.form != 'MOV' or r.ops[-1][1] != src:
        return False
    code = r.raw
    if not (code[0] == 0x8b and code[1] < 0xc0 and src == reg((code[1]>>3)&7) or
            code[0] == 0xa1 and src == reg(0)):
        return False
    op,_,args = r.ops[-1]
    if op != 'COPY' or len(args) != 1 or args[0][2] != 4:
        return False
    if args[0][0] == 'ram':
        return len(r.ops) == 1 and not r.widths
    return (r.widths == (4,) and args[0][0] == 'unique' and len(r.ops) >= 2 and
            r.ops[-2][:2] == ['LOAD',args[0]] and len(r.ops[-2][2]) == 2 and r.ops[-2][2][0] == SPACE and
            all(op in ('INT_ADD','INT_MULT','COPY') and out and out[0] == 'unique' for op,out,_ in r.ops[:-2]))


def post_dword(r):
    # A deliberately narrow native straight-line vocabulary. In particular no implicit calls,
    # SETcc, partial writes, memory writes, self-XOR, saved flags or arbitrary stack arithmetic.
    if not r.ops or not r.raw:
        return False
    code = r.raw[0]
    if r.form == 'SUB':
        return register_sub(r)
    out = r.ops[-1][1]
    if not out or out[0] != 'register' or out[2] != 4 or out == ESP:
        return False
    if r.form == 'MOV':
        if code in (0x8b,0xa1) and load_source(r,out):
            return True
        if code == 0x8b and len(r.raw) == 2 and r.raw[1] >= 0xc0:
            return not r.widths and r.ops == [['COPY',reg((r.raw[1]>>3)&7),[reg(r.raw[1]&7)]]]
        if 0xb8 <= code <= 0xbf and len(r.raw) == 5:
            return not r.widths and r.ops == [['COPY',reg(code-0xb8),[['const',int.from_bytes(r.raw[1:],'little'),4]]]]
    if r.form == 'LEA' and code == 0x8d and len(r.raw) >= 2 and r.raw[1] < 0xc0:
        return (not r.widths and out == reg((r.raw[1]>>3)&7) and r.ops[-1][0] == 'COPY' and
                len(r.ops[-1][2]) == 1 and all(op in ('INT_MULT','INT_ADD','COPY') and tmp and tmp[0] == 'unique'
                for op,tmp,_ in r.ops[:-1]) and all(n[0] in ('const','register','unique') and n[2] == 4
                for _,_,args in r.ops for n in args))
    return False


def no_return_prefix(entry, rows):
    """Only a W16 stopped row reached by uninterrupted straight-line fallthrough, if intervening
    direct guest CALLs return normally. No assumption about their register preservation or results."""
    pc = entry
    for _ in range(20):
        r = rows.get(pc)
        if not r or r.owner != entry:
            return None
        if r.kind == 'stop' and r.reason.startswith('import-value:'):
            return r.pc
        if r.kind not in ('native','call'):
            return None
        pc = r.end
    return None


def argument_origin(push, src, rows, prev, incoming, layout, array_stub):
    # Reverse reaching definitions. Do not assume nonvolatile registers survive an ordinary call.
    # A stopped call-thunk is *not* a general edge: only a direct exact new[] return is a source.
    deps, seen, origins, copies = set(), set(), set(), set()
    pending = [(push.pc,tuple(src))]
    while pending:
        at, key = pending.pop()
        if (at,key) in seen:
            continue
        seen.add((at,key))
        if (len(seen)>96 or abs(push.pc-at)>192 or at in layout.entries):
            return None
        preds = set(incoming.get(at, ()))
        fall = prev.get(at)
        if fall and fall.form not in ('RET','JMP'):
            preds.add(fall.pc)
        if not preds:
            return None
        for q in preds:
            r = rows.get(q)
            if (not r or r.owner != push.owner or not layout.contains(r.owner,r.pc,r.end) or
                    not interior_clear(incoming,r.pc,r.end)):
                return None
            src = list(key)
            if load_source(r,src):
                origins.add(('dword-load',r.pc))
                continue
            if (r.kind,r.reason) == ('stop','call-thunk') and src == reg(0) and r.end == at and exact_call(r,array_stub):
                origins.add(('array-new-result/conditional',r.pc))
                continue
            if r.kind == 'call' and r.end == at:
                blocker = no_return_prefix(r.target,rows)
                if blocker is None:
                    return None
                deps.add((q, r.target, blocker))
                continue
            if r.kind not in ('native','branch') or r.form not in {
                'MOV','LEA','ADD','SUB','AND','SAR','SHR','SHL','CMP','TEST','PUSH','JMP','JZ','JNZ',
                'JNC','JC','JA','JLE','JL','JG','JGE','XOR','NOP'}:
                return None
            if any(op not in SOURCE_OPS for op,_,_ in r.ops):
                return None
            writes = [out for _,out,_ in r.ops if out and out[0] == 'register' and
                      out[1] < src[1]+4 and src[1] < out[1]+out[2]]
            if writes:
                if (r.form == 'MOV' and len(r.ops) == 1 and len(r.raw) == 2 and r.raw[0] == 0x8b and
                        r.raw[1] >= 0xc0 and r.ops == [['COPY',src,[reg(r.raw[1]&7)]]] and
                        src == reg((r.raw[1]>>3)&7)):
                    copies.add(q)
                    pending.append((q,tuple(reg(r.raw[1]&7))))
                    continue
                return None
            pending.append((q,key))
    if len(origins) != 1:
        return None
    kind,pc = origins.pop()
    return {'kind':kind,'pc':hex(pc),'source_bytes':rows[pc].raw.hex(),
            'transfers':[[hex(q),rows[q].raw.hex()] for q in sorted(copies)],
            'dependency_gates':[[hex(x) for x in t] for t in sorted(deps)]}


def witness(call, rows, prev, incoming, layout, providers, array_stub):
    provider = providers.get(call.target)
    if (not provider or provider[1] not in ('release_new','release_array') or
            not call.owner or call.owner in layout.handlers or call.owner in layout.thunks or
            (call.kind,call.reason) != ('stop','call-thunk') or not exact_call(call,call.target)):
        return None
    pre = prev.get(call.pc)
    push = prev.get(pre.pc) if pre and register_sub(pre) else pre
    if not push:
        return None
    src = push_source(push)
    if (not src or not layout.contains(call.owner,push.pc,call.end+1) or push.owner != call.owner or
        pre.owner != call.owner or not interior_clear(incoming,push.pc,call.end)):
        return None
    vt = volatile_tail(call,rows,layout)
    if not vt or not interior_clear(incoming,push.pc,rows[vt[0]].end):
        return None
    origin = argument_origin(push,src,rows,prev,incoming,layout,array_stub)
    if not origin or (provider[1] == 'release_array' and origin['kind'] != 'array-new-result/conditional'):
        return None
    slot, service = provider
    cleanup,defs,tail = vt
    return ((call.pc,call.owner,call.end,call.target,slot,service),
            {'push':hex(push.pc),'register':('EAX','ECX','EDX','EBX','ESP','EBP','ESI','EDI')[src[1]//4],
             'origin':origin,'cleanup':hex(cleanup), 'first_full_definitions':{
                 name:hex(defs[i]) for i,name in ((0,'EAX'),(4,'ECX'),(8,'EDX'))},
             'bytes':[[hex(r.pc),r.raw.hex(),r.form] for r in
                      ([push] if pre is push else [push,pre])+[call]+[rows[p] for p in tail]]})


def review(repo):
    paths = pinned(Path(repo))
    pe, layout = PE(paths['image'].read_bytes()), Layout(tables(paths['owners']))
    providers = pe.providers(layout)
    prior = json.loads(paths['prior'].read_bytes())
    old = {int(r['pc'],16) for r in prior['sites']}
    array_stub = int(prior['import']['new[] stub'],16)
    scalar_new = int(prior['import']['thunk'],16)
    need(providers[scalar_new] == (int(prior['import']['slot'],16),'allocate_new') and
         not any(i == (PROVIDER,'??_U@YAPAXI@Z') for i in pe.imports.values()), 'changed new[] provider')
    roots = {r['name']:int(r['entry'],16) for r in json.loads(paths['roots'].read_bytes())['native_review']
             if r['name'] in ('config','app','main_loop')}
    cmd, = [int(r['owner'],16) for r in prior['sites'] if r['operation'] == 'new[]']
    roots = {'command_line':cmd,**roots}
    calls, graph, incoming, counts = index_sites(paths['sites'],providers)
    meta = json.loads(paths['inventory'].read_bytes())
    need(meta['program']['listing'] == FILES['listing'][1] and meta['program']['image'] == FILES['image'][1] and
         meta['export']+'/functions.tsv' == FILES['owners'][0], 'mismatched W16 sources')
    reach = {name:routes(graph,pc) for name,pc in roots.items()}
    focus = set().union(*(set(path_map) for path_map in reach.values()))
    candidates = [(p,o,t) for p,o,t in calls if p not in old and (o in focus or providers[t][1]=='release_array')]
    nearby = [(pc-208,pc+100) for pc,_,_ in candidates]
    prefix = {t for pc,o,_ in candidates for q,t in graph.get(o,()) if pc-192 <= q < pc}
    rows = load_ranges(paths['sites'],pe,nearby+[(t,t+80) for t in prefix]+[(p,p+6) for p in (*providers,array_stub)])
    additional = attach_listing(paths,rows,incoming)
    for p,(slot,_) in providers.items():
        r = rows[p]
        need((r.size,r.owner,r.form,r.kind,r.reason,r.widths) == (6,p,'JMP','stop','indirect-or-local-branch',()) and
             r.ops == [['BRANCHIND',None,[['ram',slot,4]]]], 'W6/W16 provider body mismatch')
    s = rows[array_stub]
    need(layout.exact(array_stub,5) and array_stub in layout.thunks and s.owner == array_stub and s.form == 'JMP' and
         s.kind=='stop' and s.target == scalar_new and s.raw == b'\xe9'+(scalar_new-s.end).to_bytes(4,'little',signed=True)
         and s.ops == [['BRANCH',None,[['ram',scalar_new,4]]]], 'new[] alias changed')
    prev = {r.end:r for r in rows.values()}
    approved, details = {}, {}
    for pc,_,_ in candidates:
        hit = witness(rows[pc],rows,prev,incoming,layout,providers,array_stub)
        if hit:
            grant, proof = hit
            lo = min(int(proof['origin']['pc'],16)+1,int(proof['push'],16))
            hi = rows[int(proof['cleanup'],16)].end
            # Additional conservative veto, even for unaligned or coincidental .text immediates.
            # A missing literal alone never proves an unknown indirect edge safe.
            if any(v.to_bytes(4,'little') in pe.image for v in range(lo,hi)):
                continue
            proof['no_literal_va_in_image'] = [hex(lo),hex(hi)]
            approved[pc],details[pc] = grant,proof
    selected = set()
    for name,paths_ in reach.items():
        eligible = [(len(paths_[o]),pc) for pc,(_,o,_,_,_,f) in approved.items() if o in paths_ and f=='release_new']
        if eligible:
            _,pc = min(eligible)
            selected.add(pc)
            paths_ = paths_[approved[pc][1]]
            details[pc].setdefault('owner_graph_routes',{})[name] = {
                'root':hex(roots[name]),'call_pc_and_entry':[[hex(x),hex(y)] for x,y in paths_]}
    selected.update(p for p,t in approved.items() if t[-1]=='release_array')
    route_segments(paths['sites'],{p:details[p] for p in selected})
    return ({p:approved[p] for p in sorted(selected)},
            {'pins':{k:v for k,(_,v) in FILES.items()},'provider_totals_not_grants':dict(counts),
             'selection':'nearest proved direct-owner-graph scalar per requested review root; array requires local new[] origin',
             'providers':{f:{'thunk':hex(t),'iat':hex(s),'module':PROVIDER,'symbol':NAMES[f]} for t,(s,f) in providers.items()},
             'owned_in_review_scope':len(candidates),'passing_local_proof':len(approved),
             'extra_nonfinal_W6_RAM_edges_into_scanned_windows':additional,
             'selected':{hex(p):details[p] for p in sorted(selected)}})


def route_segments(site_table, details):
    # Explanatory only. Test each proposed owner-to-call segment against W16's own CFG.
    # A direct guest call is **not** proof its callee returns; no stopped edge is followed.
    owners = set()
    chains = []
    for pc, info in details.items():
        for route in info.get('owner_graph_routes',{}).values():
            owner = int(route['root'],16)
            hops = []
            for call,entry in route['call_pc_and_entry']:
                hops.append((owner,int(call,16)))
                owner = int(entry,16)
            hops.append((owner,pc))
            owners.update(o for o,_ in hops)
            chains.append((route,hops))
    edges, stops = defaultdict(dict), defaultdict(dict)
    for r in tables(site_table):
        o = int(r['owner'] or '0',16)
        if o not in owners:
            continue
        p = int(r['va'],16)
        end = p+int(r['size'])
        k = r['kind']
        if k == 'branch' and r['target']:
            target = int(r['target'],16)
            # Includes W16's REP string self-loop/next and both arms of conditional JMPs.
            edges[o][p] = (target,) if r['mnemonic']=='JMP' else (target,end)
        elif k in ('native','call','service','data','bind','invoke'):
            edges[o][p] = (end,)
        else:
            edges[o][p] = ()
            if k == 'stop':
                stops[o][p] = r['reason']
    reachable = {}
    for o, adj in edges.items():
        seen, todo = set(), [o]
        while todo:
            p = todo.pop()
            if p not in seen and p in adj:
                seen.add(p)
                todo.extend(adj[p])
        reachable[o] = seen
    for route,hops in chains:
        route['stop_free_local_cfg_if_calls_return'] = [[hex(o),hex(p),p in reachable[o]] for o,p in hops]
        route['reachable_stop_frontiers_for_missing_segments'] = {
            hex(o): [[hex(v),stops[o][v]] for v in sorted(reachable[o] & stops[o].keys())]
            for o,p in hops if p not in reachable[o]}

def manifest(grants):
    return HEADER+''.join('\t'.join([*(hex(v) for v in row[:5]),row[-1]])+'\n' for _,row in sorted(grants.items()))


def subset(raw, approved):
    lines = raw.decode('ascii').splitlines()
    need(len(lines) > 1 and lines[0]+'\n' == HEADER, 'empty manifest or wrong header')
    result = {}
    for line in lines[1:]:
        f = line.split('\t')
        need(len(f)==6,'bad column count')
        p = int(f[0],16)
        need(p not in result and p in approved,'duplicate/unproved candidate')
        result[p] = approved[p]
    need(raw == manifest(result).encode('ascii'), 'noncanonical/altered manifest fields')
    return result


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo',type=Path)
    parser.add_argument('--emit',type=Path,help='write locally proved selected candidates')
    parser.add_argument('--receipt',type=Path,help='write static evidence JSON')
    parser.add_argument('--check',type=Path,help='require exact canonical selected rows (or subset)')
    a = parser.parse_args()
    grants, receipt = review(a.repo)
    if a.check:
        verified = subset(a.check.read_bytes(),grants)
        print(f'verified {len(verified)} submitted rows; {len(grants)} local candidates')
    if a.emit:
        a.emit.write_bytes(manifest(grants).encode('ascii'))
    if a.receipt:
        a.receipt.write_bytes((json.dumps(receipt,indent=2)+'\n').encode('ascii'))
    if not a.emit and not a.check:
        print(manifest(grants),end='')
