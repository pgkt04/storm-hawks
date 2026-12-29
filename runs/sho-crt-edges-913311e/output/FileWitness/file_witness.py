"""Read-only, closed structural witness. No guest values, decoding, transfer, or execution.

The combinators below construct expected *data records*, independent of the listing.
Exact typed JSON comparison and independently reviewed PE bytes must both match.
A recognized caller window identifies a denial/conditional projection, never a grant.
"""
import argparse
import csv
import gzip
import hashlib
import json
import struct
from pathlib import Path


class Refused(ValueError):
    pass


def need(ok, msg):
    if not ok:
        raise Refused(msg)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, sha):
    data = path.read_bytes()
    need(digest(data) == sha, 'unreviewed input: ' + path.name)
    return data


def tab(data):
    return csv.DictReader(data.decode('ascii').splitlines(), delimiter='\t')


def enc(data):
    # `True == 1` in Python; typed wire equality must reject that substitution.
    return json.dumps(data, separators=(',', ':'), allow_nan=False)


class PE:
    """Section-bounded reads from the pinned PE32 file; never maps or loads the image."""
    def __init__(self, data):
        self.data = data
        pe = struct.unpack_from('<I', data, 60)[0]
        need(data[:2] == b'MZ' and data[pe:pe+4] == b'PE\0\0', 'PE signature')
        opt = pe + 24
        need(struct.unpack_from('<H', data, opt)[0] == 0x10b, 'PE32')
        self.base = struct.unpack_from('<I', data, opt + 28)[0]
        self.imports = struct.unpack_from('<II', data, opt + 104)
        table = opt + struct.unpack_from('<H', data, pe + 20)[0]
        self.sections = []
        for i in range(struct.unpack_from('<H', data, pe + 6)[0]):
            s = table + i*40
            _, rva, size, off = struct.unpack_from('<IIII', data, s + 8)
            self.sections.append((self.base+rva, size, off, data[s:s+8].rstrip(b'\0')))

    def view(self, va, n, section=None):
        matches = [(off+va-base, name) for base, size, off, name in self.sections
                   if base <= va and va+n <= base+size]
        need(n >= 0 and len(matches) == 1 and (section is None or matches[0][1] == section), 'PE extent')
        off = matches[0][0]
        need(off+n <= len(self.data), 'raw extent')
        return self.data[off:off+n]

    def u32(self, va):
        return int.from_bytes(self.view(va, 4), 'little')

    def has_import(self, slot, dll, symbol):
        rva, size = self.imports
        for off in range(0, size - 19, 20):
            lookup, _, _, name, iat = struct.unpack('<5I', self.view(self.base+rva+off, 20))
            if not name:
                break
            if self.view(self.base+name, len(dll)+1) != dll + b'\0':
                continue
            delta = slot - self.base - iat
            if not lookup or delta < 0 or delta%4:
                continue
            # A matching name beyond the table terminator is not this DLL's entry.
            for n in range(0, delta+1, 4):
                thunk = self.u32(self.base + lookup + n)
                if thunk == 0:
                    break
                if n == delta and not (thunk & 0x80000000):
                    if self.view(self.base+thunk+2, len(symbol)+1) == symbol+b'\0':
                        return True
        return False


# Typed shape vocabulary, not an interpreter. No function accepts register values.
def r(off, w=4): return ['register', off, w]
def u(off, w=4): return ['unique', off, w]
def c(val, w=4): return ['const', val, w]
def addr(va): return ['ram', va, 4]
def op(name, dest, *ins): return [name, dest, list(ins)]
def cp(dest, src): return op('COPY', dest, src)
RAM = ['space', 'ram', 0]
A, C, D, B, SP, BP, SI, DI = (r(i) for i in range(0, 32, 4))
CF, PF, ZF, SF, OF = (r(i, 1) for i in (512,514,518,519,523))
AL, FS, IP = r(0,1), r(272), r(644)


def flags(node):
    w = node[2]
    masked, count, low = u(301056,w), u(301312,1), u(301568,1)
    return [op('INT_SLESS', SF, node, c(0,w)), op('INT_EQUAL', ZF, node, c(0,w)),
            op('INT_AND', masked, node, c(255,w)), op('POPCOUNT', count, masked),
            op('INT_AND', low, count, c(1,1)), op('INT_EQUAL', PF, low, c(0,1))]


def logic(name, dest, lhs, rhs):
    return [cp(CF,c(0,1)), cp(OF,c(0,1)), op(name, dest,lhs,rhs)] + flags(dest)


def arith(name, dst, lhs, rhs):
    return [op('INT_CARRY' if name=='INT_ADD' else 'INT_LESS', CF,lhs,rhs),
            op('INT_SCARRY' if name=='INT_ADD' else 'INT_SBORROW', OF,lhs,rhs),
            op(name,dst,lhs,rhs)] + flags(dst)


def cmp(lhs, rhs):
    tmp = u(400128)
    return [cp(tmp,lhs)] + arith('INT_SUB',u(400640),tmp,rhs)


def sbb(reg):
    carry, diff, borrow, overflow = u(297984),u(299008),u(299264,1),u(299776,1)
    return [op('INT_ZEXT',carry,CF), op('INT_LESS',CF,reg,reg), op('INT_SBORROW',OF,reg,reg),
            op('INT_SUB',diff,reg,reg), op('INT_LESS',borrow,diff,carry), op('BOOL_OR',CF,CF,borrow),
            op('INT_SBORROW',overflow,diff,carry), op('BOOL_XOR',OF,OF,overflow),
            op('INT_SUB',reg,diff,carry)] + flags(reg)


def push(src, tmp=267520):
    return [cp(u(tmp),src), op('INT_SUB',SP,SP,c(4)), op('STORE',None,RAM,SP,u(tmp))]


def call(src, resume, direct=False):
    head = [] if direct else [cp(u(388864),src)]
    return head + [op('INT_SUB',SP,SP,c(4)), op('STORE',None,RAM,SP,c(resume)),
                   op('CALL' if direct else 'CALLIND',None,src if direct else u(388864))]


def pop(dest):
    t = u(541440)
    return [cp(t,c(0)), op('LOAD',t,RAM,SP), op('INT_ADD',SP,SP,c(4)),cp(dest,t)]


def ret(clean):
    return [op('LOAD',IP,RAM,SP),op('INT_ADD',SP,SP,c(4))] + (
            [op('INT_ADD',SP,SP,c(clean))] if clean else []) + [op('RETURN',None,IP)]


def address(base, disp, wide=False):
    if disp is None:
        return [], base
    if base == SP:
        tmp, lhs, rhs = u(32512 if wide else 30208), c(disp), SP
    else:
        tmp, lhs, rhs = u(26112), base, c(disp)
    return [op('INT_ADD',tmp,lhs,rhs)], tmp


def lea(dest, disp, wide=False):
    pre, ptr = address(SP,disp,wide)
    return pre + [cp(dest,ptr)]


def load(dest, base, disp=None, wide=False):
    pre, ptr = address(base,disp,wide)
    return pre + [op('LOAD',u(94720),RAM,ptr),cp(dest,u(94720))]


def store(base, disp, src, wide=False):
    pre, ptr = address(base,disp,wide)
    t = u(41216,1) if src[2] == 1 else u(41728)
    return pre + [cp(t,src),op('STORE',None,RAM,ptr,t)]


def fs_store(src, address_temp, value_temp):
    return [op('INT_ADD',u(address_temp),FS,c(0)), cp(u(value_temp),src),
            op('STORE',None,RAM,u(address_temp),u(value_temp))]


def jz(target): return [op('CBRANCH',None,addr(target),ZF)]


# A collar is (raw bytes, mnemonic, complete ordered micro-op list). Every byte,
# node space/offset/width, null destination, and tuple arity must agree.
PARENT = [
 ('68386c8a00','PUSH',push(c(0x8a6c38),544512)), ('8d4c2474','LEA',lea(C,0x74)),
 ('51','PUSH',push(C)), ('8d942494000000','LEA',lea(D,0x94,True)), ('52','PUSH',push(D)),
 ('ff15d4438a00','CALL',call(addr(0x8a43d4),0x404355)),
 ('83c40c','ADD',arith('INT_ADD',SP,SP,c(12))), ('8b4f0c','MOV',load(C,DI,12)),
 ('8b01','MOV',load(A,C)), ('8b4004','MOV',load(A,A,4)), ('55','PUSH',push(BP)),
 ('8d942490000000','LEA',lea(D,0x90,True)), ('52','PUSH',push(D)),
 ('c68424d800000005','MOV',store(SP,0xd8,c(5,1),True)), ('ffd0','CALL',call(A,0x404373)),
 ('85c0','TEST',logic('INT_AND',u(673280),A,A)), ('0f8474020000','JZ',jz(0x4045ef))]
PROBE = [
 ('57','PUSH',push(DI)), ('83c304','ADD',arith('INT_ADD',B,B,c(4))),
 ('8d542430','LEA',lea(D,0x30)), ('53','PUSH',push(B)), ('52','PUSH',push(D)),
 ('ff1550438a00','CALL',call(addr(0x8a4350),0x419ea9)), ('83c40c','ADD',arith('INT_ADD',SP,SP,c(12))),
 ('8d4c2448','LEA',lea(C,0x48)), ('51','PUSH',push(C)), ('6a00','PUSH',push(c(0),543488)),
 ('8bc8','MOV',[cp(C,A)]), ('c744247c02000000','MOV',store(SP,0x7c,c(2))),
 ('ff1554438a00','CALL',call(addr(0x8a4354),0x419ec3)), ('50','PUSH',push(A)),
 ('ff15d8408a00','CALL',call(addr(0x8a40d8),0x419eca)), ('8d4c242c','LEA',lea(C,0x2c)),
 ('8bf8','MOV',[cp(DI,A)]), ('c7442474ffffffff','MOV',store(SP,0x74,c(0xffffffff))),
 ('ff1538438a00','CALL',call(addr(0x8a4338),0x419ede)), ('8bce','MOV',[cp(C,SI)]),
 ('e83bfeffff','CALL',call(addr(0x419d20),0x419ee5,True)),
 ('85ff','TEST',logic('INT_AND',u(673280),DI,DI)), ('7471','JZ',jz(0x419f5a)),
 ('8b442448','MOV',load(A,SP,0x48)), ('83f8ff','CMP',cmp(A,c(0xffffffff))), ('7468','JZ',jz(0x419f5a)),
 ('8b8c2480000000','MOV',load(C,SP,0x80,True)), ('85c9','TEST',logic('INT_AND',u(673280),C,C)),
 ('743f','JZ',jz(0x419f3c)), ('8b7c2468','MOV',load(DI,SP,0x68)), ('8b742464','MOV',load(SI,SP,0x64)),
 ('33d2','XOR',logic('INT_XOR',D,D,D)), ('0bd7','OR',logic('INT_OR',D,D,DI)),
 ('8911','MOV',store(C,None,D)), ('8b54244c','MOV',load(D,SP,0x4c)), ('895108','MOV',store(C,8,D)),
 ('8b542450','MOV',load(D,SP,0x50)), ('89510c','MOV',store(C,12,D)),
 ('8b54245c','MOV',load(D,SP,0x5c)), ('895110','MOV',store(C,16,D)),
 ('8b542460','MOV',load(D,SP,0x60)), ('895114','MOV',store(C,20,D)),
 ('8b542454','MOV',load(D,SP,0x54)), ('33db','XOR',logic('INT_XOR',B,B,B)), ('895118','MOV',store(C,24,D)),
 ('8b542458','MOV',load(D,SP,0x58)), ('0bf3','OR',logic('INT_OR',SI,SI,B)),
 ('897104','MOV',store(C,4,SI)), ('89511c','MOV',store(C,28,D)),
 ('2410','AND',logic('INT_AND',AL,AL,c(0x10,1))),
 ('f6d8','NEG',[op('INT_NOTEQUAL',CF,AL,c(0,1)),op('INT_SBORROW',OF,c(0,1),AL),op('INT_2COMP',AL,AL)] + flags(AL)),
 ('1bc0','SBB',sbb(A)), ('83c002','ADD',arith('INT_ADD',A,A,c(2)))]
RESTORE = [('8b4c246c','MOV',load(C,SP,0x6c)), ('64890d00000000','MOV',fs_store(C,40192,41728)),
           ('59','POP',pop(C)),('5f','POP',pop(DI)),('5e','POP',pop(SI)),('5b','POP',pop(B)),
           ('83c468','ADD',arith('INT_ADD',SP,SP,c(0x68))), ('c20800','RET',ret(8))]
PROLOGUE = [('6aff','PUSH',push(c(0xffffffff),543488)), ('681bec8200','PUSH',push(c(0x82ec1b),544512)),
 ('64a100000000','MOV',[op('INT_ADD',u(73728),FS,c(0)),op('LOAD',u(73984),RAM,u(73728)),cp(A,u(73984))]),
 ('50','PUSH',push(A)), ('83ec5c','SUB',arith('INT_SUB',SP,SP,c(0x5c))),
 ('53','PUSH',push(B)),('56','PUSH',push(SI)),('57','PUSH',push(DI)), ('a18841a100','MOV',[cp(A,addr(0xa14188))]),
 ('33c4','XOR',logic('INT_XOR',A,A,SP)),('50','PUSH',push(A)),('8d44246c','LEA',lea(A,0x6c)),
 ('64a300000000','MOV',fs_store(A,73728,73984)),('8bd9','MOV',[cp(B,C)])]
HELPER = [('0f31','RDTSC',[op('CALLOTHER',u(577024,8),c(76)),op('SUBPIECE',D,u(577024,8),c(4)),
                            op('SUBPIECE',A,u(577024,8),c(0))]),
          ('894108','MOV',store(C,8,A)),('89510c','MOV',store(C,12,D)),('c3','RET',ret(0))]
COLLARS = (
 (0x4041d4,[('33ed','XOR',logic('INT_XOR',BP,BP,BP))]), (0x40433d,PARENT),
 (0x4046ab,[('5d','POP',pop(BP))]), (0x419d20,HELPER), (0x419df0,PROLOGUE),
 (0x419e27,[('8b7c247c','MOV',load(DI,SP,0x7c))]), (0x419e89,[('8bf0','MOV',[cp(SI,A)])]),
 (0x419e53,[('837f1400','CMP',[op('INT_ADD',u(26112),DI,c(20)),op('LOAD',u(94720),RAM,u(26112))] + cmp(u(94720),c(0))),
            ('0f84fd000000','JZ',jz(0x419f5a))]),
 (0x419e99,PROBE + RESTORE + [('33c0','XOR',logic('INT_XOR',A,A,A))] + RESTORE))


def match(row, actual_bytes, spec, va):
    raw, mnemonic, ops = spec
    wanted_bytes = bytes.fromhex(raw)
    need(actual_bytes == wanted_bytes and enc(row) == enc([va,len(wanted_bytes),mnemonic,ops]),
         f'raw/typed collar mismatch at {va:08x}')


def collar(rows, read_text, start, specs):
    cursor = start
    keys = set()
    for spec in specs:
        width = len(bytes.fromhex(spec[0]))
        row = rows.get(cursor)
        need(row is not None, 'missing collar row')
        match(row, read_text(cursor,width), spec, cursor)
        keys.add(cursor)
        cursor += width
    need(keys == {va for va in rows if start <= va < cursor}, 'overlapping extra collar row')
    return len(keys)


RANGES = {0x404190:[(0x404190,0x4044e8),(0x4044f0,0x4046c3)],
          0x419d20:[(0x419d20,0x419d28)], 0x419df0:[(0x419df0,0x419f70)]}
SHA_IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
SHA_LIST = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
SHA_SITES = '62738a69afb48174ea38128af439b2f31772a0d85388d504dbdc72a9817f0ff0'
SHA_BANDS = {0x400000:'5b7046cf36a41f84095afd38a86959c0c4e936df6fa32313a62bdccc897f9d24',
             0x410000:'1e0eee08f8577be75d7d0975bf27d877aa94fe366d8cd2e92a7d1105944c4251'}
OWNER_PINS = [('sho-init-913311e','d60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'),
              ('sho-methods-913311e','6ad64025814a80a6416749c2a557eb5bca113faadf3cdc3f86beab4ae132e759')]
CSTR = b'?c_str@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEPBDXZ'
DTOR = b'??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ'
CONCAT = b'??$?HDU?$char_traits@D@std@@V?$allocator@D@1@@std@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@ABV10@'
IMPORTS = {0x8a40d8:(b'KERNEL32.dll',b'GetFileAttributesExA'),0x8a4354:(b'MSVCP80.dll',CSTR),
           0x8a4338:(b'MSVCP80.dll',DTOR),0x8a4350:(b'MSVCP80.dll',CONCAT+b'0@Z'),
           0x8a43d4:(b'MSVCP80.dll',CONCAT+b'PBD@Z')}


def owners(repo):
    for run,sha in OWNER_PINS:
        found = set()
        for rec in tab(pinned(repo/'runs'/run/'export/functions.tsv',sha)):
            va = int(rec['entry_va'],16)
            if va in RANGES:
                need(va not in found and rec['thunk'] == '0', 'owner/thunk')
                spans = [tuple(int(x,16) for x in s.split('-')) for s in rec['inclusive_ranges'].split(';')]
                need(spans == RANGES[va], 'owner extent')
                found.add(va)
        need(found == set(RANGES), 'missing owner')


def owner(va):
    for entry,spans in RANGES.items():
        if any(lo <= va <= hi for lo,hi in spans): return entry
    return None


def listing(repo):
    src = repo/'runs/sho-init-913311e/export/indexed/sho.text.jsonl.gz'
    out = {}
    with src.open('rb') as stream:
        need(hashlib.file_digest(stream,'sha256').hexdigest() == SHA_LIST, 'unreviewed listing')
        for idx in tab(src.with_suffix('.gz.tsv').read_bytes()):
            band = int(idx['band_va'],16)
            if band not in SHA_BANDS: continue
            stream.seek(int(idx['file_offset']))
            block = stream.read(int(idx['compressed_bytes']))
            need(digest(block) == SHA_BANDS[band], 'unreviewed band')
            for line in gzip.decompress(block).splitlines():
                va = int(line[1:line.index(b',')])
                if owner(va) is not None:
                    need(va not in out, 'duplicate record')
                    out[va] = json.loads(line)
    for spans in RANGES.values():
        for lo,hi in spans:
            cursor = lo
            for va in sorted(a for a in out if lo<=a<=hi):
                need(va==cursor and type(out[va][1]) is int and out[va][1] > 0, 'noncontiguous owner records')
                cursor += out[va][1]
            need(cursor==hi+1, 'incomplete owner records')
    return out


def sites(repo, rows):
    path = repo/'runs/sho-effects-913311e/generated/sites.tsv'
    found = {}
    with path.open('rb') as stream:
        need(hashlib.file_digest(stream,'sha256').hexdigest() == SHA_SITES, 'unreviewed site ledger')
        stream.seek(0)
        need(stream.readline().rstrip() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason', 'site header')
        for line in stream:
            va = int(line[:line.index(b'\t')],16)
            if va not in rows: continue
            _,width,count,entry,m,kind,target,reason = line.decode('ascii').rstrip('\r\n').split('\t')
            rec = rows[va]
            need(va not in found and (int(width),int(count),int(entry,16),m) ==
                 (rec[1],len(rec[3]),owner(va),rec[2]), 'site owner/shape')
            found[va] = (kind,target,reason)
    need(found.keys() == rows.keys(),'missing site')
    return found


def writes_to(rows, first, last, off, width):
    """Static overlapping register output descriptors, not a register-state calculation."""
    return sorted(va for va, row in rows.items() if first <= va <= last
                  for _, out, _ in row[3]
                  if out and out[0] == 'register' and out[1] < off + width and out[1] + out[2] > off)


def require_stops(ledger, stops):
    for va,reason in stops.items():
        need(ledger.get(va) == ('stop','',reason), f'unknown or active boundary {va:08x}')


def control(rows, ledger):
    # Ordinary entry -> definition; only EBP-overlapping owner definition besides the
    # terminal restore. Calls require the usual callee-save ABI, not assumed permission.
    for va,row in rows.items():
        if owner(va) != 0x404190: continue
        kind, target, _ = ledger[va]
        if va < 0x4041d4:
            need(kind == 'native', 'entry bypasses saved-register definition')
        if va >= 0x4046ab:
            need(kind in ('native','call','ret'), 'restore may reach probe')
        if kind in ('branch','jump') and target:
            # No alternate entry into the adjacent argument-building collar.
            need(not 0x40433d < int(target,16) <= 0x404371, 'outer incoming edge into collar')
    for first,last,reg,defs in ((0x404190,0x4046c3,BP,[0x4041d4,0x4046ab]),
                                (0x419e16,0x419e99,B,[0x419e16]),
                                (0x419e27,0x419e99,DI,[0x419e27]),
                                (0x419e89,0x419ee0,SI,[0x419e89]),
                                (0x419ece,0x419ee7,DI,[0x419ece])):
        need(writes_to(rows,first,last,reg[1],reg[2]) == defs, 'unexpected preserved-register write')
    # No entry anywhere else in the complete probe owner after the API except its
    # three audited jumps (and the pre-call empty-name exit). Sites do not grant a call.
    branches = {va: target for va,(kind,target,_) in ledger.items() if owner(va)==0x419df0 and kind in ('branch','jump')}
    need(branches == {0x419e57:'0x419f5a',0x419ee7:'0x419f5a',0x419ef0:'0x419f5a',0x419efb:'0x419f3c'}, 'probe exits')
    stops = {0x404371:'not-near-direct-call',0x419d20:'instruction:RDTSC'}
    for va,slot in [(0x40434f,0x8a43d4),(0x419ea3,0x8a4350),(0x419ebd,0x8a4354),(0x419ec4,0x8a40d8),(0x419ed8,0x8a4338)]:
        dll,symbol=IMPORTS[slot]
        stops[va] = (b'import:'+dll+b'!'+symbol).decode('ascii')
    require_stops(ledger,stops)


# Canonical 9-dword layout at B+48. This map is independent of instruction PCs.
# The gapless layout is data, not a synthesized WIN32_FILE_ATTRIBUTE_DATA value.
FILE_SCHEMA = {0x48:(0x00,'attributes'),0x4c:(0x04,'creation low'),0x50:(0x08,'creation high'),
               0x54:(0x0c,'access low'),0x58:(0x10,'access high'),0x5c:(0x14,'write low'),
               0x60:(0x18,'write high'),0x64:(0x1c,'size high'),0x68:(0x20,'size low')}


def stack_read_receipt(rows, first, optional_begin, limit, base, end, schema):
    """Validation/projection of typed MOV/load descriptors, not a guest memory read.

    For the guard-delimited region after the saved BOOL test, the only explicit
    LOADs must be literal DWORD stack-relative MOVs. Every record field must have
    exactly one such consumer. The optional argument cell outside the output is
    deliberately excluded; the complete collar separately binds its location.
    """
    result = {}
    slots = set()
    for va in sorted(k for k in rows if first <= k < limit):
        record = rows[va]
        if not any(e[0] == 'LOAD' for e in record[3]): continue
        effects = record[3]
        need(record[2] == 'MOV' and len(effects) == 3, 'unaccounted read form')
        ad,_,mv = effects
        need(len(ad) == 3 and type(ad[2]) is list and len(ad[2]) == 2 and type(ad[2][0]) is list
             and len(ad[2][0]) == 3 and type(ad[2][0][1]) is int, 'nonliteral read offset')
        need(len(mv) == 3 and type(mv[1]) is list and len(mv[1]) == 3 and mv[1][0] == 'register'
             and type(mv[1][1]) is int and mv[1][2] == 4, 'non-dword load consumer')
        disp = ad[2][0][1]
        need(enc(effects) == enc(load(mv[1],SP,disp,wide=ad[1] == u(32512))), 'unaccounted read shape')
        if disp + 4 <= base or end <= disp: continue
        need(disp in schema and disp not in slots and base <= disp and disp+4 <= end, 'overlapping/extra record read')
        field, label = schema[disp]
        need((va < optional_begin) == (field == 0), 'extra unconditional field read or missing attribute guard')
        slots.add(disp)
        result[f'{va:x}'] = f'+{field:02x} {label}'
    need(slots == schema.keys(), 'incomplete accounting of metadata read branch')
    return result


def analyze(repo):
    owners(repo)
    pe = PE(pinned(repo/'Storm Hawks Sky Race/dev/game/sho.exe',SHA_IMAGE))
    rows = listing(repo)
    ledger = sites(repo,rows)
    for slot,(dll,symbol) in IMPORTS.items():
        need(pe.has_import(slot,dll,symbol),'IAT binding '+hex(slot))
    need(pe.view(0x8a7e78,4,b'.rdata') == b'\xf0\x9d\x41\0', 'slot +4 contents')
    need(pe.view(0x8a6c38,10,b'.rdata') == b'paths.xml\0', 'leaf literal')
    matched = sum(collar(rows, lambda va,n: pe.view(va,n,b'.text'), start, sequence)
                  for start,sequence in COLLARS)
    control(rows,ledger)
    # All reads inside this straight-line continuation range, including the alternate branch.
    uses = stack_read_receipt(rows,0x419ee9,0x419efd,0x419f3c,0x48,0x6c,FILE_SCHEMA)
    return {'decision':'DENY: no service, no virtual call, no host path', 'owner_ledger_rows':len(ledger),
            'exact_raw_and_typed_rows':matched, 'bound_named_imports':len(IMPORTS),
            'caller':'404371 register call remains stopped; PUSH EBP after 4041d4 XOR EBP,EBP, not PUSH immediate',
            'probe':'419ec4 FF15 @ 8a40d8; pre-CALL P, args [P+0]=c_str,[P+4]=level 0,[P+8]=P+54 (hex)',
            'output':'[P+54,P+78); enclosing return [P+84], name [P+88], optional info [P+8c]',
            'field_load_sites':uses,
            'limits':'caller-null and callee-save/nonaliasing are contextual; immutable module identity, path, initialized readable arguments, writable output, protected suffix and shadow origin are not runtime facts proved by static records'}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo',type=Path)
    args = parser.parse_args()
    print(json.dumps(analyze(args.repo),indent=2))
