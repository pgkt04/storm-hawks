"""Read-only W25 literal caller qualification. No execution, emulation or game imports.

The search universe is precisely the W18 independent local-agreement set. The
W18 verdicts identify windows to rejoin, not service authority. A changed input
fails closed; an individual conflicting receipt is held rather than proposed.
"""
import argparse
import bisect
import collections
import csv
import gzip
import hashlib
import io
import json
import struct
import sys
from dataclasses import dataclass
from pathlib import Path

W18 = 'runs/sho-lifetime-913311e/'
W22 = 'runs/sho-script-owners-913311e/export/'
W23 = 'runs/sho-data-ops-913311e/'
EXE = 'Storm Hawks Sky Race/dev/game/sho.exe'
GUARD = W18 + 'output/NewGuard/per_site.tsv'
WITNESS = W18 + 'output/NewWitness/witness.tsv'
PRIOR = W18 + 'approved.tsv'
OLD, BASE = [w + 'generated/sites.tsv' for w in (W18, W23)]
OWNERS = W22 + 'functions.tsv'
IX = W22 + 'indexed/'
LIST = IX + 'sho.text.jsonl.gz'
PINS = {
    EXE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    GUARD: '66137a953719ce0a35768eabbf53a756b5f352c33ee07afb342f4ebcd5b03fe2',
    WITNESS: 'c6bee8e965997148c54956f0a576eae8b8a46bfbbd325df1338dccf74b150a1b',
    PRIOR: '94b761f5ec86df41a4bf26b8ca7be780141e554d0b74f607420091f54eceab25',
    W18 + 'INDEX.json': '87f60946008f9ad6e9f2fcc251bdaae28dd8958ad84f3611c629726fb3ca257e',
    OLD: '3f725c0ea07e78d91d9de0040440913798b6ce2b4fe3305061aa0457c0b09806',
    OWNERS: '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    IX + 'index.json': 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
    LIST: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    LIST + '.tsv': '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665',
    LIST + '.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    LIST + '.registers.tsv': 'f55ddf30dea0278e2e7f678ef31e6e69b61ff152bd1d186a15e299e3696ce489',
    W23 + 'INDEX.json': '6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8',
    BASE: '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d',
}
HEADER = 'pc owner resume target slot service push size cleanup'.split()
GH = 'pc owner resume target slot service verdict reason initializer_slot size_pc size cleanup first first_kind first_operands use use_kind use_operands pre post call_refs arg_defs'.split()
WH = 'pc owner resume target decision push size cleanup first first_form use use_form end_exclusive root phase constructor_first_count window_start bytes space_widths'.split()
LH = 'va size ops owner mnemonic kind target reason'.split()
NEW, SLOT = 0x694fd8, 0x8a4690
SERVICE = 'allocate_new'
VETO = {0x895424, 0x5df29f, 0x897a23, 0x7b2495, 0x62350f, 0x68b5d2}


class Conflict(ValueError):
    pass


def need(ok, reason):
    if not ok:
        raise Conflict(reason)


def digest(b):
    return hashlib.sha256(b).hexdigest()


def data(root, key):
    b = (root / key).read_bytes()
    need(digest(b) == PINS[key], 'pin mismatch: ' + key)
    return b


def table(b, header):
    r = csv.DictReader(io.StringIO(b.decode('ascii'), newline=''), delimiter='\t', quoting=csv.QUOTE_NONE)
    need(r.fieldnames == header, 'schema mismatch: ' + str(r.fieldnames))
    for row in r:
        need(None not in row and None not in row.values(), 'malformed TSV record')
        yield row


def number(s):
    n = int(s, 16)
    need(0 <= n <= 0xffffffff and hex(n) == s, 'noncanonical VA/value: ' + s)
    return n


def by_pc(records):
    out = {}
    for row in records:
        pc = number(row['pc'])
        need(pc not in out, 'duplicate PC: ' + hex(pc))
        out[pc] = row
    return out


def proposal(rows):
    return ('\t'.join(HEADER) + '\n' + ''.join('\t'.join(row) + '\n' for row in rows)).encode('ascii')


def subset(blob, accepted):
    rows = list(table(blob, HEADER))
    index = by_pc(rows)
    need(list(index) == sorted(index) and blob == proposal([tuple(r.values()) for r in rows]),
         'proposed file not ordered canonical LF TSV')
    for pc, r in index.items():
        need(tuple(r.values()) == accepted.get(pc), f'not an exact locally qualified tuple: {pc:#x}')
    return len(index)


class PE:
    def __init__(self, b):
        self.b = b
        nt, = struct.unpack_from('<I', b, 60)
        need(b[:2] == b'MZ' and b[nt:nt+6] == b'PE\0\0L\x01', 'not PE i386')
        opt = nt + 24
        need(b[opt:opt+2] == b'\x0b\x01', 'not PE32')
        self.base, = struct.unpack_from('<I', b, opt+28)
        self.imports = struct.unpack_from('<II', b, opt+104)
        nsec, = struct.unpack_from('<H', b, nt+6)
        optlen, = struct.unpack_from('<H', b, nt+20)
        self.sections = []
        for i in range(nsec):
            p = opt + optlen + 40*i
            name, virtual_n, rva, raw_n, raw = struct.unpack_from('<8sIIII', b, p)
            perm, = struct.unpack_from('<I', b, p+36)
            self.sections.append((rva, rva+min(raw_n, virtual_n), raw, name.rstrip(b'\0'), perm))

    def mapped(self, rva, n, section=None, perm=None):
        spans = [s for s in self.sections if s[0] <= rva and rva+n <= s[1]]
        need(n > 0 and len(spans) == 1, f'no unique file-backed PE range {rva:#x}+{n}')
        begin, _, raw, name, flags = spans[0]
        need(section is None or (name == section and flags >> 29 == perm), 'section or permission mismatch')
        pos = raw + rva - begin
        need(0 <= pos <= len(self.b)-n, 'truncated PE range')
        return self.b[pos:pos+n]

    def text(self, pc, n):
        return self.mapped(pc-self.base, n, b'.text', 3)

    def word(self, rva):
        return int.from_bytes(self.mapped(rva, 4, b'.rdata', 2), 'little')

    def name(self, rva):
        s = bytearray()
        for i in range(256):
            c = self.mapped(rva+i, 1, b'.rdata', 2)
            if c == b'\x00':
                return s.decode('ascii')
            s += c
        raise Conflict('unterminated import name')

    def provider(self):
        need(self.text(NEW, 6) == b'\xff\x25' + SLOT.to_bytes(4, 'little'), 'not exact FF25 scalar provider')
        imp, n = self.imports
        need(n >= 20 and n % 20 == 0, 'descriptor directory extent')
        found = []
        slot_rva = SLOT-self.base
        slot_word = self.word(slot_rva)
        need(slot_word != 0, 'null IAT entry')
        for p in range(imp, imp+n, 20):
            lookup, stamp, chain, dll, first = struct.unpack('<5I', self.mapped(p, 20, b'.rdata', 2))
            if not (lookup or stamp or chain or dll or first):
                break
            delta = slot_rva - first
            if delta < 0 or delta % 4:
                continue
            # Stop at the actual IAT terminator. Reject overlapping descriptor
            # ownership, even if a second descriptor has a different DLL name.
            if not all(self.word(first+i) for i in range(0, delta, 4)):
                continue
            need(stamp == chain == 0 and lookup and all(self.word(lookup+i) for i in range(0,delta,4)), 'not unbound live import entry')
            hint = self.word(lookup+delta)
            need(0 < hint < (1 << 31) and slot_word == hint, 'named lookup/IAT word disagreement')
            found.append((p+self.base, lookup+delta+self.base, hint, self.name(dll), self.name(hint+2)))
        else:
            raise Conflict('unterminated import descriptor directory')
        need(len(found) == 1 and found[0][3:] == ('MSVCR80.dll','??2@YAPAXI@Z'), 'scalar name/descriptor disagreement')
        desc, thunk, hint, dll, name = found[0]
        return dict(target=hex(NEW), slot=hex(SLOT), name=dll + '!' + name,
                    descriptor=hex(desc), lookup_entry=hex(thunk), hint_name_rva=hex(hint))


class Ownership:
    def __init__(self, b):
        self.spans = []
        self.entries = {}
        for r in table(b, 'entry_va name thunk name_source body_byte_count inclusive_ranges'.split()):
            entry = int(r['entry_va'], 16)
            spans = [tuple(int(p, 16) for p in span.split('-')) for span in r['inclusive_ranges'].split(';')]
            need(entry not in self.entries and sum(hi-lo+1 for lo, hi in spans) == int(r['body_byte_count']), 'inconsistent owner body')
            self.entries[entry] = (r['name'], r['thunk'], spans)
            self.spans.extend((lo, hi, entry) for lo, hi in spans)
        self.spans.sort()
        need(all(a[1] < b[0] for a,b in zip(self.spans, self.spans[1:])), 'overlapping owner spans')
        self.starts = [s[0] for s in self.spans]

    def covers(self, start, end, owner):
        i = bisect.bisect_right(self.starts, start)-1
        while start < end:
            if i < 0 or i >= len(self.spans):
                return False
            lo, hi, who = self.spans[i]
            if not (lo <= start <= hi and who == owner):
                return False
            start = hi+1
            i += 1
        return True


def ledger(path, sha, wanted):
    # Hash exactly the stream we select from. Keep *every* site start in the
    # byte ranges, to detect new interior rows as well as missing boundaries.
    h = hashlib.sha256()
    rows = {}
    with path.open('rb') as f:
        header = f.readline()
        need(header.rstrip(b'\r\n').decode('ascii').split('\t') == LH, 'bad sites.tsv header')
        h.update(header)
        last = -1
        for line in f:
            h.update(line)
            key = line[:line.index(b'\t')]; pc = int(key,16)
            need(pc > last and pc <= 0xffffffff and key == hex(pc).encode(), 'unsorted, repeated or noncanonical site address')
            last = pc
            if pc not in wanted:
                continue
            fields = tuple(line.rstrip(b'\r\n').decode('ascii').split('\t'))
            need(len(fields) == 8, 'malformed ledger row')
            rows[pc] = fields
    need(h.hexdigest() == sha, 'ledger pin mismatch: ' + str(path))
    return rows


@dataclass(frozen=True)
class Insn:
    pc: int
    code: bytes
    name: str
    ops: list
    widths: bytes


def listing(root, wanted, pe):
    manifest = json.loads(data(root, IX+'index.json'))
    packed, widths = data(root, LIST), data(root, LIST+'.widths')
    need(manifest['sha256'] == PINS[EXE] and manifest['language'] == 'x86:LE:32:default' and manifest['ram_id']==417, 'index identity')
    for key in (LIST, LIST+'.tsv', LIST+'.widths', LIST+'.registers.tsv'):
        need(manifest['artifacts'][key.rsplit('/',1)[1]] == PINS[key], 'indexed artifact mismatch')
    selectors = {}
    for row in table(data(root, LIST+'.registers.tsv'), 'offset bytes name'.split()):
        keys = (number(row['offset']),int(row['bytes']))
        need(keys not in selectors,'ambiguous register selector')
        selectors[keys] = row['name']
    expected = {(4*i,4):name for i,name in enumerate(NAMES)}
    expected.update({(4*i,1):name for i,name in enumerate(('AL','CL','DL','BL'))})
    expected.update({(512,1):'CF',(514,1):'PF',(518,1):'ZF',(519,1):'SF',(523,1):'OF'})
    need(all(selectors.get(k)==v for k,v in expected.items()), 'indexed register selector/width disagreement')
    result = {}
    p = w = 0
    for m in table(data(root, LIST+'.tsv'), 'band_va file_offset compressed_bytes instructions decoded_bytes ops empty_ops widths_offset widths_bytes'.split()):
        need(p == int(m['file_offset']) and w == int(m['widths_offset']), 'overlapping or gapped index members')
        end = p + int(m['compressed_bytes'])
        part = packed[p:end]
        need(digest(part) == manifest['bands'][m['band_va']], 'band digest: ' + m['band_va'])
        wend = w + int(m['widths_bytes'])
        for line in gzip.decompress(part).splitlines():
            start = w
            w += line.count(b'["space",')
            pc = int(line[1:line.index(b',')])
            if pc not in wanted:
                continue
            va, n, name, ops = json.loads(line)
            need(pc == va and pc not in result and start <= w <= wend, 'ambiguous instruction/selector')
            result[pc] = Insn(pc, pe.text(pc, n), name, ops, widths[start:w])
        need(w == wend, 'band width count mismatch')
        p = end
    need((p, w) == (len(packed), len(widths)), 'unconsumed member/width data')
    return result


# These are literal data templates for the small set of receipt roles. No IR
# is interpreted and no values of guest registers, flags or memory are used.
def R(i, width=4): return ['register', i*4, width]
def F(i): return ['register', i, 1]
def T(i, width=4): return ['unique', i, width]
def C(value, width=4): return ['const', value, width]
def op(name, dst, *args): return [name, dst, list(args)]
SPACE = ['space', 'ram', 0]
SP = R(4)
DOWN = op('INT_SUB', SP, SP, C(4))
NAMES = 'EAX ECX EDX EBX ESP EBP ESI EDI'.split()


def tail(x):
    a,b,c = T(301056), T(301312,1), T(301568,1)
    return [op('INT_SLESS', F(519), x, C(0)), op('INT_EQUAL', F(518), x, C(0)),
            op('INT_AND', a, x, C(255)), op('POPCOUNT', b, a),
            op('INT_AND', c, b, C(1,1)), op('INT_EQUAL', F(514), c, C(0,1))]


CLEAN = [op('INT_CARRY', F(512), SP, C(4)), op('INT_SCARRY', F(523), SP, C(4)),
         op('INT_ADD', SP, SP, C(4))] + tail(SP)


def exact(r, mnemonic, graph, widths=b''):
    need((r.name,r.ops,r.widths) == (mnemonic,graph,widths), f'{r.pc:#x}: typed {mnemonic} graph/selector mismatch')


def push(r):
    b = r.code
    need((len(b), b[:1]) in ((2,b'\x6a'),(5,b'\x68')), f'{r.pc:#x}: not literal dword PUSH')
    size = int.from_bytes(b[1:], 'little', signed=len(b)==2)
    need(0 < size <= 16*1024*1024, f'{r.pc:#x}: nonpositive/oversize extent')
    t = T(543488 if len(b)==2 else 544512)
    exact(r, 'PUSH', [op('COPY', t, C(size)), DOWN, op('STORE', None, SPACE, SP, t)], b'\x08')
    return size


def direct(r):
    b = r.code; ret = r.pc+5
    need(len(b)==5 and b[0]==0xe8 and ret+int.from_bytes(b[1:],'little',signed=True)==NEW,
         f'{r.pc:#x}: not direct scalar E8')
    exact(r, 'CALL', [DOWN, op('STORE', None, SPACE, SP, C(ret)), op('CALL', None, ['ram',NEW,4])], b'\x08')
    return ret


def store(r, pre, alias=0):
    b = r.code
    need(len(b)>=3 and b[0] in (0x89,0x88,0xc6,0xc7), f'{r.pc:#x}: not fixed store')
    mod, src, base = b[1]>>6, b[1]>>3&7, b[1]&7
    need(mod in (1,2) and base >= 3 and (base != 4 or b[2]==0x24), f'{r.pc:#x}: indexed/unknown store base')
    start = 3 if base==4 else 2
    end = start + (1 if mod==1 else 4)
    width = 1 if b[0] in (0x88,0xc6) else 4
    imm = b[0] in (0xc6,0xc7)
    need(len(b)==end+(width if imm else 0) and (not imm or src==0), f'{r.pc:#x}: truncated or extended store')
    disp = int.from_bytes(b[start:end],'little',signed=True)
    if pre:
        need(base==4 and 4<=disp<=0x7fffffff-width, f'{r.pc:#x}: not provably disjoint from argument')
    else:
        need(b[0]==0x89 and src==alias and base not in (0,1,2,alias), f'{r.pc:#x}: not full pointer slot retention')
    need(imm or width==4 or src<4, f'{r.pc:#x}: high byte source unsupported')
    value = C(int.from_bytes(b[end:],'little'),width) if imm else R(src,width)
    address = T(((30208,32512) if base==4 else (26112,26624))[mod-1]); displacement = C(disp & 0xffffffff)
    inputs = (displacement,SP) if base==4 else (R(base),displacement)
    t = T(41216 if width==1 else 41728,width)
    exact(r, 'MOV', [op('INT_ADD', address, *inputs), op('COPY', t, value), op('STORE',None,SPACE,address,t)], b'\x04')
    return f'[{NAMES[base]}{disp:+#x}]:{width}B <- ' + (hex(value[1]) if imm else NAMES[src])


def consumption(r, alias):
    b = r.code
    if b[:1] == b'\x89':
        return 'pointer-word-store', store(r,False,alias)
    if b == bytes((0x85,0xc0+9*alias)):
        t = T(673280)
        exact(r, 'TEST', [op('COPY', F(512), C(0,1)), op('COPY', F(523), C(0,1)),
                          op('INT_AND', t, R(alias), R(alias))] + tail(t))
        return 'full-self-test', f'TEST {NAMES[alias]},{NAMES[alias]}'
    if len(b)==2 and b[0]==0x3b and b[1]-8*alias in (0xc3,0xc5,0xc6,0xc7):
        src = b[1]&7
        need(src != alias, f'{r.pc:#x}: vacuous same-register compare')
        v,x = T(404736),T(405248)
        exact(r, 'CMP', [op('COPY',v,R(src)), op('INT_LESS', F(512),R(alias),v),
                         op('INT_SBORROW', F(523),R(alias),v), op('INT_SUB',x,R(alias),v)] + tail(x))
        return 'full-compare', f'CMP {NAMES[alias]},{NAMES[src]}'
    raise Conflict(f'{r.pc:#x}: not a complete use of result/unchanged copy')


def postcondition(rows):
    need(len(rows) in (2,3), 'post-call window not cleanup+use or copy+cleanup+use')
    alias = 0
    clean, use = rows[-2:]
    first = use
    if len(rows)==3:
        first = rows[0]; b = first.code
        need(len(b)==2 and b[0]==0x8b and b[1]&0xc7==0xc0, f'{first.pc:#x}: not full EAX copy')
        alias = b[1]>>3&7
        need(alias not in (0,4), f'{first.pc:#x}: identity/ESP pointer copy')
        exact(first, 'MOV', [op('COPY',R(alias),R(0))])
    need(clean.code==b'\x83\xc4\x04', f'{clean.pc:#x}: not single-argument cdecl cleanup')
    exact(clean, 'ADD', CLEAN)
    use_kind, operands = consumption(use, alias)
    first_kind = 'copy' if alias else ('store' if use_kind=='pointer-word-store' else use_kind)
    first_operands = NAMES[alias]+' <- EAX' if alias else operands
    return clean, first, first_kind, first_operands, use, use_kind, operands


def equal_fields(r, expected, where):
    for k, v in expected.items():
        need(r[k] == v, f'{where}.{k}: {r[k]!r} != {v!r}')


def receipt(pc, g, w, owners, old, base, current, ir, prior):
    need(pc not in prior and pc not in VETO, 'prior/vetoed site')
    equal_fields(g, dict(verdict='proved', reason='closed literal-size storage witness only',
                         initializer_slot='', call_refs='', arg_defs=''), 'guard')
    equal_fields(w, dict(decision='outside-proposal-scope', root='', phase='', constructor_first_count='0'), 'witness')
    push_pc, end, owner = [number(w[k]) for k in ('push','end_exclusive','owner')]
    need(push_pc < pc < end and end-push_pc <= 64, 'malformed witness extent')
    need(owner in owners.entries and owners.entries[owner][1]=='0' and owners.covers(push_pc,end,owner), 'nonunique, gapped, or thunk owner')
    need(not any(p in owners.entries for p in range(push_pc+1,end)), 'owner entry interior')
    rows = []; p = push_pc
    while p < end:
        need(p in ir, f'{p:#x}: listing omitted')
        r = ir[p]; rows.append(r); p += len(r.code)
    need(p == end, 'split terminal instruction')
    ordered = {r.pc for r in rows}
    need(pc in ordered, 'call inside instruction')
    for p in range(push_pc,end):
        if p not in ordered:
            need(p not in old and p not in base and p not in current and p not in ir, f'{p:#x}: extra instruction start')
    for r in rows:
        suffix = ('stop',hex(NEW),'call-thunk') if r.pc==pc else ('native','','')
        row = (hex(r.pc),str(len(r.code)),str(len(r.ops)),hex(owner),r.name,*suffix)
        need(old.get(r.pc) == base.get(r.pc) == current.get(r.pc) == row, f'{r.pc:#x}: old/base/current site, owner, or ledger role conflict')
    call_i = next(i for i,r in enumerate(rows) if r.pc==pc)
    need(call_i in (1,2), 'not immediate PUSH/optional one store')
    arg = rows[0]; size = push(arg)
    if call_i==2:
        store(rows[1],True)
    call = rows[call_i]; resume = direct(call)
    post = rows[call_i+1:]
    clean, first, first_kind, first_args, use, use_kind, use_args = postcondition(post)
    common = dict(pc=hex(pc), owner=hex(owner), resume=hex(resume), target=hex(NEW),
                  size=hex(size), cleanup=hex(clean.pc), first=hex(first.pc), use=hex(use.pc))
    tokens = lambda seq: ' '.join(f'{r.pc:#x}:{r.code.hex()}' for r in seq)
    equal_fields(g, dict(common, slot=hex(SLOT), service=SERVICE, size_pc=hex(arg.pc),
                 first_kind=first_kind, first_operands=first_args, use_kind=use_kind, use_operands=use_args,
                 pre=tokens(rows[:call_i]), post=tokens(post)), 'guard')
    equal_fields(w, dict(common, push=hex(arg.pc), first_form=first.name, use_form=use.name,
                 window_start=hex(arg.pc), bytes=' '.join(r.code.hex() for r in rows),
                 space_widths=' '.join(r.widths.hex() or '-' for r in rows), end_exclusive=hex(use.pc+len(use.code))), 'witness')
    return (hex(pc),hex(owner),hex(resume),hex(NEW),hex(SLOT),SERVICE,hex(arg.pc),hex(size),hex(clean.pc)), (first_kind,use_kind,call_i==2)


def check(root, override, override_sha):
    for w, key in ((W18,OLD),(W23,BASE)):
        ix = json.loads(data(root,w+'INDEX.json'))
        need(ix['input_sha256']==PINS[EXE] and ix['integrity']['generated/sites.tsv']==PINS[key], 'sealed baseline join')
    guard = by_pc(table(data(root,GUARD),GH)); witness = by_pc(table(data(root,WITNESS),WH))
    need(len(guard)==1373 and len(witness)==1374 and set(witness)-set(guard)=={0x694b89}, 'historical inventory identity')
    pcs = sorted(pc for pc,w in witness.items() if w['decision']=='outside-proposal-scope')
    need(len(pcs)==986, 'historical scope drift')
    prior = by_pc(table(data(root,PRIOR),HEADER))
    pe = PE(data(root,EXE)); provider = pe.provider()
    owners = Ownership(data(root,OWNERS)); need(owners.entries.get(NEW)==('operator_new','1',[(NEW,NEW+5)]), 'provider owner mismatch')
    wanted = set(range(NEW,NEW+6))
    for pc in pcs:
        w = witness[pc]; lo,hi = number(w['push']),number(w['end_exclusive'])
        need(lo<pc<hi and hi-lo<=64, 'bad pinned witness bounds')
        wanted.update(range(lo,hi))
    old, base = [ledger(root/k,PINS[k],wanted) for k in (OLD,BASE)]
    current = base if override is None else ledger(override/'sites.tsv',override_sha,wanted)
    ir = listing(root,wanted,pe)
    exact(ir[NEW], 'JMP', [op('BRANCHIND',None,['ram',SLOT,4])]); need(ir[NEW].code==pe.text(NEW,6), 'provider bytes')
    stop = (hex(NEW),'6','1',hex(NEW),'JMP','stop','','indirect-or-local-branch')
    need(old.get(NEW)==base.get(NEW)==current.get(NEW)==stop and all(p not in ir and p not in old and p not in base and p not in current for p in range(NEW+1, NEW+6)), 'provider ledger role changed')
    accepted = {}; held = {}; first = collections.Counter(); uses = collections.Counter(); gaps = 0
    for pc in pcs:
        try:
            row, (first_kind,use_kind,disjoint) = receipt(pc,guard[pc],witness[pc],owners,old,base,current,ir,prior)
        except Conflict as e:
            held[hex(pc)] = str(e)
        else:
            accepted[pc] = row; first[first_kind] += 1; uses[use_kind] += 1; gaps += disjoint
    report = dict(scope='Literal/extent/continuation qualification only. No exposure or ingress conclusion, grant or activation.', eligible=len(pcs),
                  qualified=len(accepted), held=held, prior_approved_excluded=len(prior), first_kind=first,
                  use_kind=uses, intervening_fixed_disjoint_store=gaps, provider=provider, pins=PINS,
                  baseline_sha=override_sha or PINS[BASE], proposed_sha256=digest(proposal(accepted.values())),
                  outside_joint_scope={hex(pc):guard.get(pc,{}).get('reason','not inventoried') for pc in sorted(VETO)})
    return accepted, report


def controls():
    """Invented addresses, data and graphs only; mutate one fact at a time."""
    import copy
    from dataclasses import replace
    start = 0x702240
    size, caller = 0x24, start-0x10
    # PUSH imm8; MOV byte [esp+0x09],3; E8; MOV ECX,EAX; ADD ESP,4; TEST ECX,ECX.
    arg = Insn(start,b'\x6a\x24','PUSH',[op('COPY',T(543488),C(36)), DOWN,
               op('STORE', None, SPACE, SP, T(543488))],b'\x08')
    adr,t = T(30208),T(41216,1)
    fixed = Insn(start+2, bytes.fromhex('c644240903'), 'MOV',
                 [op('INT_ADD',adr,C(9),SP),op('COPY',t,C(3,1)),op('STORE',None,SPACE,adr,t)], b'\x04')
    pc = start+7; ret = pc+5
    call = Insn(pc,b'\xe8'+(NEW-ret).to_bytes(4,'little',signed=True),'CALL',
                [DOWN,op('STORE',None,SPACE,SP,C(ret)),op('CALL',None,['ram',NEW,4])],b'\x08')
    alias = Insn(ret,bytes.fromhex('8bc8'),'MOV',[op('COPY',R(1),R(0))], b'')
    clean = Insn(ret+2,bytes.fromhex('83c404'),'ADD',copy.deepcopy(CLEAN),b'')
    x = T(673280)
    test = Insn(ret+5,bytes.fromhex('85c9'),'TEST',[op('COPY',F(512),C(0,1)),op('COPY',F(523),C(0,1)),op('INT_AND',x,R(1),R(1))]+tail(x),b'')
    rows = [arg,fixed,call,alias,clean,test]; end = test.pc+2
    ir = {r.pc:r for r in rows}
    led = {r.pc:(hex(r.pc),str(len(r.code)),str(len(r.ops)),hex(caller),r.name,
                 *(('stop',hex(NEW),'call-thunk') if r==call else ('native','',''))) for r in rows}
    owner_bytes = (f'entry_va\tname\tthunk\tname_source\tbody_byte_count\tinclusive_ranges\n'
                   f'{caller:08x}\tinvented\t0\tDEFAULT\t{end-caller}\t{caller:08x}-{end-1:08x}\n').encode()
    owners = Ownership(owner_bytes)
    shared = dict(pc=hex(pc),owner=hex(caller),resume=hex(ret),target=hex(NEW),size=hex(size),cleanup=hex(clean.pc),first=hex(ret),use=hex(test.pc))
    g = dict(shared,slot=hex(SLOT),service=SERVICE,verdict='proved',reason='closed literal-size storage witness only',
             initializer_slot='',size_pc=hex(start),first_kind='copy',first_operands='ECX <- EAX',use_kind='full-self-test',
             use_operands='TEST ECX,ECX',pre=f'{start:#x}:6a24 {start+2:#x}:c644240903',
             post=f'{ret:#x}:8bc8 {ret+2:#x}:83c404 {ret+5:#x}:85c9',call_refs='',arg_defs='')
    w = dict(shared,decision='outside-proposal-scope',push=hex(start),root='',phase='',constructor_first_count='0',
             first_form='MOV',use_form='TEST',window_start=hex(start),end_exclusive=hex(end),
             bytes=f'6a24 c644240903 {call.code.hex()} 8bc8 83c404 85c9',space_widths='08 04 08 - - -')
    def local(g_=g,w_=w,owners_=owners,old=led,base=led,current=led,ir_=ir,prior=()):
        return receipt(pc,g_,w_,owners_,old,base,current,ir_,prior)
    tup, roles = local()
    need(tup == (hex(pc),hex(caller),hex(ret),hex(NEW),hex(SLOT),SERVICE,hex(start),'0x24',hex(ret+2)) and
         roles == ('copy','full-self-test',True), 'positive synthetic receipt failed')
    valid = proposal([tup]); accepted = {pc:tup}; need(subset(valid,accepted)==1, 'positive synthetic subset')
    # Additional invented complete field retention and CMP forms.
    mem = Insn(start,bytes.fromhex('8945f8'),'MOV',
               [op('INT_ADD',T(26112),R(5),C(0xfffffff8)),op('COPY',T(41728),R(0)),
                op('STORE',None,SPACE,T(26112),T(41728))],b'\x04')
    need(consumption(mem,0)==('pointer-word-store','[EBP-0x8]:4B <- EAX'), 'negative displacement receipt')
    val,sub = T(404736),T(405248)
    cmp_ = Insn(start,bytes.fromhex('3bd5'),'CMP', [op('COPY',val,R(5)),op('INT_LESS',F(512),R(2),val),
                op('INT_SBORROW',F(523),R(2),val),op('INT_SUB',sub,R(2),val)] + tail(sub), b'')
    need(consumption(cmp_,2)==('full-compare','CMP EDX,EBP'), 'complete compare graph')
    four = replace(arg,code=bytes.fromhex('6873020000'),ops=[op('COPY',T(544512),C(0x273)),DOWN,op('STORE',None,SPACE,SP,T(544512))])
    need(push(four)==0x273,'32-bit literal receipt')
    refused = []
    def deny(name, fn):
        try:
            fn()
        except Conflict:
            refused.append(name)
        else:
            raise AssertionError('adversarial control accepted: '+name)
    def alter(r,**kw):
        return ir | {r.pc:replace(r,**kw)}
    for key,value in [('verdict','held'),('service','allocate_array'),('slot',hex(SLOT+4)),('resume',hex(ret+1)),
                      ('owner',hex(caller+4)),('target',hex(NEW+6)),('size_pc',hex(start+2)),('size','0x23'),
                      ('cleanup',hex(ret)),('first_operands','ECX <- EDX'),('use_operands','TEST EAX,EAX'),
                      ('use_kind','pointer-word-store'),('post',g['post'].replace('85c9','85c0'))]:
        deny('guard-'+key,lambda:local(g_=dict(g,**{key:value})))
    for key,value in [('decision','agreed'),('resume',hex(ret+2)),('push',hex(start+1)),('target',hex(NEW-4)),
                      ('first_form','CMP'),('use_form','MOV'),('first',hex(clean.pc)),('end_exclusive',hex(end-1)),
                      ('bytes',w['bytes']+' 90'),('space_widths','04 04 08 - - -')]:
        deny('witness-'+key,lambda:local(w_=dict(w,**{key:value})))
    deny('already-approved',lambda:local(prior={pc}))
    for label, kwargs in [('owner',{'current':led|{pc:led[pc][:3]+(hex(caller+1),)+led[pc][4:]}}),
                          ('old-role',{'old':led|{pc:led[pc][:5]+('service',hex(NEW),'allocate_new')}}),
                          ('missing-base',{'base':{p:v for p,v in led.items() if p!=arg.pc}}),
                          ('extra-current',{'current':led|{arg.pc+1:led[arg.pc]}}),
                          ('extra-listing',{'ir_':ir|{call.pc+1:call}}),
                          ('owner-thunk',{'owners_':Ownership(owner_bytes.replace(b'\t0\tDEFAULT',b'\t1\tDEFAULT'))}),
                          ('owner-gap',{'owners_':Ownership(owner_bytes.replace(f'\t{end-caller}\t'.encode(),f'\t{end-caller-1}\t'.encode()).replace(f'-{end-1:08x}'.encode(),f'-{end-2:08x}'.encode()))})]:
        deny(label,lambda:local(**kwargs))
    for label,r,kw in [('push-selector',arg,dict(widths=b'\x04')),('call-selector',call,dict(widths=b'\x04')),
                       ('store-selector',fixed,dict(widths=b'\x08')),('direct-target',call,dict(code=b'\xe8\x00\x00\x00\x00')),
                       ('call-name',call,dict(name='JMP')),('wrong-return',call,dict(ops=[DOWN,op('STORE',None,SPACE,SP,C(ret+1)),call.ops[-1]])),
                       ('wrong-space',arg,dict(ops=[*arg.ops[:-1],op('STORE',None,['space','register',0],SP,T(543488))])),
                       ('partial-size',arg,dict(ops=[*arg.ops[:-1],op('STORE',None,SPACE,SP,T(543488,1))])),
                       ('register-size',arg,dict(code=b'\x51')),('negative-size',arg,dict(code=b'\x6a\xff')),
                       ('nonpositive-size',arg,dict(code=b'\x6a\0')),('overlap-argument',fixed,dict(code=bytes.fromhex('c644240303'))),
                       ('unrelated-base',fixed,dict(code=bytes.fromhex('c6460903'))),('indexed-base',fixed,dict(code=bytes.fromhex('c644640903'))),
                       ('wrong-copy-source',alias,dict(code=bytes.fromhex('8bca'))),('partial-copy',alias,dict(ops=[op('COPY',R(1,1),R(0,1))])),
                       ('wrong-cleanup',clean,dict(code=bytes.fromhex('83c408'))),('cleanup-read',clean,dict(ops=CLEAN[:-1])),
                       ('wrong-alias',test,dict(code=bytes.fromhex('85c0'))),('partial-test',test,dict(code=bytes.fromhex('84c9'))),
                       ('wrong-flag',test,dict(ops=test.ops[:-1])),('stale-edx',test,dict(code=bytes.fromhex('3bca')))]:
        deny(label,lambda:local(ir_=alter(r,**kw)))
    # Exercise role detectors directly (not merely the ledger equality gate).
    deny('typed-extra-side-effect',lambda:postcondition([alias,replace(clean,ops=CLEAN+[op('COPY',R(2),R(0))]),test]))
    deny('alias-copy-is-not-use',lambda:postcondition([clean,alias]))
    deny('partial-output-store',lambda:consumption(replace(mem,code=bytes.fromhex('8845f8')),0))
    deny('unchecked-deref-of-result',lambda:consumption(replace(mem,code=bytes.fromhex('8940f8')),0))
    deny('compare-old-volatile',lambda:consumption(replace(cmp_,code=bytes.fromhex('3bd1')),2))
    deny('vacuous-self-compare',lambda:consumption(replace(cmp_,code=bytes.fromhex('3bed')),5))
    deny('oversize-literal',lambda:push(replace(four,code=bytes.fromhex('6801000001'))))
    deny('trailing-column',lambda:subset(valid+b'0x1\tbad\n',accepted))
    deny('duplicate-proposal',lambda:subset(proposal([tup,tup]),accepted))
    deny('CRLF-proposal',lambda:subset(valid.replace(b'\n',b'\r\n'),accepted))
    deny('swapped-size',lambda:subset(proposal([tup[:7]+('0x14',)+tup[8:]]),accepted))
    deny('unknown-pc',lambda:subset(proposal([('0x1110',)+tup[1:]]),accepted))
    # Invented inert PE data: non-identity RVA mappings, unrelated synthetic
    # descriptor and lookup positions. Not derived from or written over a PE.
    imagebase = 0x100000
    text_rva, data_rva = (v-imagebase & ~0xfff for v in (NEW,SLOT))
    image = bytearray(0x2400); nt = 0x80; opt = nt+24; secs = opt+0xe0
    image[:2] = b'MZ'; struct.pack_into('<I',image,60,nt)
    image[nt:nt+4] = b'PE\0\0'; struct.pack_into('<HH',image,nt+4,0x14c,2)
    struct.pack_into('<H',image,nt+20,0xe0); struct.pack_into('<H',image,opt,0x10b)
    struct.pack_into('<I',image,opt+28,imagebase); struct.pack_into('<II',image,opt+104,data_rva,60)
    for i,(label,rva,raw,flags) in enumerate(((b'.text',text_rva,0x400,0x60000020),(b'.rdata',data_rva,0x1400,0x40000040))):
        sec = secs+40*i; struct.pack_into('<8sIIII',image,sec,label,0x1000,rva,0x1000,raw)
        struct.pack_into('<I',image,sec+36,flags)
    text = 0x400 + NEW-imagebase-text_rva; slot = 0x1400 + SLOT-imagebase-data_rva
    image[text:text+6] = b'\xff\x25'+SLOT.to_bytes(4,'little')
    desc = (data_rva+0x110,0,0,data_rva+0x200,SLOT-imagebase-4)
    struct.pack_into('<5I',image,0x1400,*desc)
    struct.pack_into('<II',image,0x1510,data_rva+0x320,data_rva+0x300)
    struct.pack_into('<II',image,slot-4,data_rva+0x320,data_rva+0x300)
    image[0x1600:0x160b] = b'MSVCR80.dll'; image[0x1702:0x170e] = b'??2@YAPAXI@Z'
    expected = PE(image).provider()
    need(expected['lookup_entry']==hex(imagebase+data_rva+0x114) and expected['descriptor']==hex(imagebase+data_rva), 'invented descriptor identity')
    for label,at,raw in [('provider-opcode',text,b'\xff\x15'),('wrong-iat-selector',text+2,(SLOT+4).to_bytes(4,'little')),
                        ('lookup-hole',0x1510,b'\0'*4),('unbound-lookup-mismatch',0x1514,(data_rva+0x320).to_bytes(4,'little')),
                        ('bound-import',0x1404,b'\x01\0\0\0'),('forwarder-chain',0x1408,b'\x01\0\0\0'),
                        ('ordinal-import',0x1514,bytes.fromhex('01000080')),
                        ('wrong-dll',0x1600,b'VS'),('wrong-symbol',0x1704,b'3'),('mutable-slot-section',secs+76,bytes.fromhex('400000c0')),
                        ('aliased-descriptor',0x1414,struct.pack('<5I',*desc))]:
        modified = bytearray(image); modified[at:at+len(raw)] = raw
        deny(label,lambda:PE(modified).provider())
    return dict(positive=6, refused=len(refused), rejected_controls=refused)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--repo',type=Path,default=Path('.'))
    p.add_argument('--baseline',type=Path,metavar='GENERATED_DIR',help='add a separately pinned successor ledger to the W18/W23 join')
    p.add_argument('--baseline-sha',help='explicit SHA-256 for successor sites.tsv')
    p.add_argument('--self-test',action='store_true',help='only invented static records; no repository reads')
    p.add_argument('--check-subset',type=Path,help='require every provided row to be exactly locally qualified')
    p.add_argument('--format',choices=('json','tsv'),default='json')
    args = p.parse_args()
    if args.self_test:
        print(json.dumps(controls(),sort_keys=True)); return
    need((args.baseline is None)==(args.baseline_sha is None), 'provide --baseline and --baseline-sha together')
    accepted, report = check(args.repo,args.baseline,args.baseline_sha)
    if args.check_subset is not None:
        report['checked_subset'] = subset(args.check_subset.read_bytes(),accepted)
    if args.format=='tsv':
        sys.stdout.buffer.write(proposal(accepted.values()))
    else:
        print(json.dumps(report,sort_keys=True,indent=2))


if __name__=='__main__':
    try:
        main()
    except (ValueError, OSError, KeyError, struct.error) as e:
        sys.exit('refused: '+str(e))
