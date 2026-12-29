"""Read-only W13 x87 arithmetic evidence and candidate generated-source checker.

No emitter import, address/value evaluator, compiler, dynamic source import, or
instruction execution. Only byte fields, exact IR tuples, and source tokens.
"""
import argparse
from bisect import bisect_right
from collections import Counter
import csv
from dataclasses import dataclass
import gzip
import hashlib
import json
from pathlib import Path
import re
import struct


class Invalid(ValueError):
    pass


def need(ok, reason):
    if not ok:
        raise Invalid(reason)


FAMILY = frozenset('FADD FADDP FMUL FMULP FSUB FSUBR FSUBP FSUBRP'.split())
FAMILY_BYTES = {n.encode() for n in FAMILY}
NAME = '|'.join(sorted(FAMILY, key=len, reverse=True))
ROW = re.compile(rb'^\[\d+,\d+,"(?:' + NAME.encode() + rb')"')
U32 = (1 << 32) - 1
SITE = ('va', 'size', 'ops', 'owner', 'mnemonic', 'kind', 'target', 'reason')
PINS = {
    'approved/export/functions.tsv': 'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b',
    'approved/export/indexed/sho.text.jsonl.gz': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'approved/export/indexed/sho.text.jsonl.gz.widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    'generated/sites.tsv': 'deb05b76eb2bc12d22c1de560556a2e4f3b75cbbdc8b502c44e772bfca86f44e',
}
IMAGE_PIN = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'


@dataclass(frozen=True)
class Address:
    disp: int
    base: int | None          # GPR register-file byte offsets
    index: int | None
    scale: int

    def spelling(self):
        terms = [f'{self.disp:#x}u']
        if self.base is not None:
            terms.append(f's.reg({self.base},4)')
        if self.index is not None:
            terms.append(f's.reg({self.index},4)*{self.scale}')
        return 'u32(' + '+'.join(terms) + ')'


@dataclass(frozen=True)
class Proof:
    va: int
    size: int
    form: str
    count: int
    fip: int
    calc: int
    dst: int
    src: int | None
    reverse: bool
    pop: bool
    address: Address | None
    width: int
    cvt: int | None
    mem: int | None

    @property
    def op(self):
        return {'FA': 'add', 'FS': 'subtract', 'FM': 'multiply'}[self.form[:2]]


def uint(v, bits):
    return type(v) is int and 0 <= v < 1 << bits


def reg(offset, width=4):
    return ['register', offset, width]


def st(i):
    return reg(0x1100 + 16*i, 10)


def imm(n):
    return ['const', n, 4]


class Compare:
    """Consume exact listing tuples. Temp offsets are alpha-renamable, never evaluated."""
    def __init__(self, ops):
        need(type(ops) is list and 1 <= len(ops) <= 16, 'IR operation count')
        self.ops = ops
        self.i = 0
        self.used = []
        # Equality of Python bool and int must not grant malformed fields.
        for item in ops:
            need(type(item) is list and len(item) == 3, 'IR operation tuple')
            code, out, ins = item
            need(type(code) is str and type(ins) is list and 1 <= len(ins) <= 2, 'IR operand vector')
            for n in (out, *ins):
                need(type(n) is list and len(n) == 3 and type(n[0]) is str and type(n[2]) is int,
                     'IR node type')
                if n[0] == 'space':
                    need(n == ['space', 'ram', 0], 'RAM selector')
                else:
                    need(n[0] in ('const', 'register', 'ram', 'unique') and uint(n[1], 32) and
                         n[2] in (4, 8, 10) and (n[0] == 'const' or n[1] + n[2] <= U32+1), 'IR node extent')

    def peek(self):
        need(self.i < len(self.ops), 'missing IR operation')
        return self.ops[self.i]

    def match(self, code, out, *inputs):
        index = self.i
        need(self.peek() == [code, out, list(inputs)], f'IR[{index}] {code}: output / ordered inputs')
        self.i += 1
        return index

    def fresh(self, code, size, *inputs):
        n = self.peek()[1]
        need(n[0] == 'unique' and n[2] == size, 'IR temporary type')
        lo, hi = n[1], n[1]+size
        need(all(hi <= a or b <= lo for a,b in self.used), 'IR overlapping temporary')
        self.match(code, n, *inputs)
        self.used.append((lo, hi))
        return n


def proof(row, data, widths):
    """General documented register/m32/m64 encoding and exact listing-form comparison."""
    need(type(row) is list and len(row) == 4 and type(widths) is bytes, 'missing evidence')
    va, size, form, ops = row
    need(uint(va, 32) and type(size) is int and type(data) is bytes and 2 <= size == len(data) <= 15
         and va + size <= U32+1, 'instruction byte extent')
    opcode, modrm = data[:2]
    mod, group, rm = modrm >> 6, (modrm >> 3) & 7, modrm & 7
    need(opcode in (0xd8, 0xdc, 0xde) and group in (0,1,4,5), 'not a supported arithmetic encoding')
    direct = mod == 3
    pop = opcode == 0xde
    need(not pop or direct, 'non-register DE is integer arithmetic')
    dest_i = direct and opcode != 0xd8
    # D8 and memory /4=SUB, /5=SUBR; DC/DE register /4=SUBR, /5=SUB.
    reverse = group >= 4 and (group == 5) != dest_i
    name = {0:'FADD', 1:'FMUL'}.get(group, 'FSUB' + ('R' if reverse else '')) + ('P' if pop else '')
    need(form == name, 'mnemonic does not match encoding')
    code = {0:'FLOAT_ADD', 1:'FLOAT_MULT'}.get(group, 'FLOAT_SUB')
    c = Compare(ops)
    fip = calc = cvt = mem = None
    addr = None
    width = 0
    dst, src = (rm, 0) if dest_i else (0, rm)
    if direct:
        need(size == 2 and not widths, 'register encoding or spurious selector')
        fip = c.match('COPY', reg(0x10ac), imm(va))
        # POP ADD/MULT exports use ST0 first; verify the literal order even
        # though returning dst OP src is equal for canonical finite add/mul.
        left, right = st(dst), st(src)
        if reverse or (pop and group < 2):
            left, right = right, left
        calc = c.match(code, st(dst), left, right)
        if pop:
            for i in range(7):
                c.match('COPY', st(i), st(i+1))
    else:
        width = 4 if opcode == 0xd8 else 8
        dst, src = 0, None
        pos, base, index, scale = 2, rm, None, 1
        sib = rm == 4
        if sib:
            need(pos < size, 'missing SIB')
            s = data[pos]
            pos += 1
            base, ii = s & 7, (s >> 3) & 7
            if ii != 4:
                index, scale = 4*ii, 1 << (s >> 6)
            else:
                need(s >> 6 == 0, 'noncanonical SIB omitted-index scale')
        no_base = mod == 0 and base == 5
        disp_width = 4 if no_base or mod == 2 else mod
        need(size == pos+disp_width, 'displacement extent')
        disp = int.from_bytes(data[pos:], 'little', signed=True) & U32
        base = None if no_base else base*4
        addr = Address(disp, base, index, scale)
        indirect = base is not None or index is not None
        need(widths == (b'\x04' if indirect else b''), 'selector slice')
        need(indirect or disp+width <= U32+1, 'absolute source wraps')
        term = imm(disp) if base is None else reg(base)
        if base is not None and disp_width:
            inputs = [imm(disp), term] if sib else [term, imm(disp)]
            if disp or c.peek()[2] == inputs:
                term = c.fresh('INT_ADD', 4, *inputs)
        if index is not None:
            ix = reg(index)
            if scale != 1 or c.peek()[0] == 'INT_MULT':
                ix = c.fresh('INT_MULT', 4, ix, imm(scale))
            if base is None and disp == 0 and c.peek()[0] != 'INT_ADD':
                term = ix
            else:
                term = c.fresh('INT_ADD', 4, term, ix)
        late_fip = group == 1 and width == 8
        if not late_fip:
            fip = c.match('COPY', reg(0x10ac), imm(va))
        mem = c.i
        value = c.fresh('LOAD', width, ['space','ram',0], term) if indirect else ['ram', disp, width]
        cvt = c.i
        widened = c.fresh('FLOAT2FLOAT', 10, value)
        left, right = (widened, st(0)) if reverse else (st(0), widened)
        calc = c.match(code, st(0), left, right)
        if late_fip:
            fip = c.match('COPY', reg(0x10ac), imm(va))
    need(c.i == len(ops), 'trailing IR effects')
    return Proof(va,size,name,c.i,fip,calc,dst,src,reverse,pop,addr,width,cvt,mem)


def text_range(image):
    # Whole-image SHA is verified first; map just the file-backed .text slice.
    pe, = struct.unpack_from('<I', image, 0x3c)
    need(image[:2] == b'MZ' and image[pe:pe+6] == b'PE\0\0L\x01', 'not i386 PE')
    n, = struct.unpack_from('<H', image, pe+6)
    optlen, = struct.unpack_from('<H', image, pe+20)
    opt = pe+24
    need(image[opt:opt+2] == b'\x0b\x01', 'not PE32')
    base, = struct.unpack_from('<I', image, opt+28)
    begin = opt+optlen
    sections = struct.iter_unpack('<8sIIII16x', image[begin:begin+40*n])
    texts = [(base+va, raw, min(vsize, rsize)) for name,vsize,va,rsize,raw in sections
             if name.rstrip(b'\0') == b'.text']
    need(len(texts) == 1, 'not a unique text section')
    return texts[0]


def members(root):
    spans = []
    with (root / 'approved/export/functions.tsv').open(encoding='ascii') as src:
        for r in csv.DictReader(src, delimiter='\t'):
            owner = int(r['entry_va'],16)
            for item in r['inclusive_ranges'].split(';'):
                lo,hi = (int(x,16) for x in item.split('-'))
                spans.append((lo,hi,owner))
    spans.sort()
    need(all(a <= b and (i == 0 or spans[i-1][1] < a) for i,(a,b,_) in enumerate(spans)), 'owner ranges')
    return spans, [a for a,_,_ in spans]


def fixed_inputs(root, exe):
    for rel,pin in PINS.items():
        with (root / rel).open('rb') as f:
            need(hashlib.file_digest(f, 'sha256').hexdigest() == pin, f'W13 input pin {rel}')
    data = exe.read_bytes()
    need(hashlib.sha256(data).hexdigest() == IMAGE_PIN, 'original image pin')
    va0, raw0, length = text_range(data)
    listing = root / 'approved/export/indexed/sho.text.jsonl.gz'
    widths = Path(str(listing)+'.widths').read_bytes()
    found = {}
    pos = 0
    with gzip.open(listing,'rb') as src:
        for line in src:
            end = pos + line.count(b'["space",')
            # Start at every listed instruction, not just named family rows.
            # The converse catches unprefixed target bytes listed under a
            # different mnemonic. Prefixes are outside this admitted grammar.
            comma = line.index(b',')
            pc = int(line[1:comma]); size = int(line[comma+1:line.index(b',',comma+1)])
            at = raw0+pc-va0
            byte_family = (size >= 2 and data[at] in (0xd8,0xdc,0xde) and
                           ((data[at+1] >> 3) & 7) in (0,1,4,5) and
                           (data[at] != 0xde or data[at+1] >= 0xc0))
            need(byte_family == bool(ROW.match(line)), f'{pc:#x}: byte/mnemonic family mismatch')
            if byte_family:
                row = json.loads(line)
                need(va0 <= pc < pc+size <= va0+length and pc not in found, 'listing VA')
                try:
                    found[pc] = proof(row,data[at:at+size],widths[pos:end])
                except Invalid as e:
                    raise Invalid(f'{pc:#x}: {e}') from e
            pos = end
    need(pos == len(widths), 'selector cursor not exhausted')
    return found


def extract_sites(path, found, spans, starts, candidate):
    seen = {}
    with path.open('rb') as src:
        head = src.readline().rstrip(b'\r\n').decode().split('\t')
        need(tuple(head) == SITE, 'sites header')
        prev_end = 0
        for line in src:
            raw = line.rstrip(b'\r\n').split(b'\t')
            need(len(raw)==8, 'site field count')
            pc = int(raw[0],16)
            size = int(raw[1]); need(pc >= prev_end and 1 <= size <= 15, 'overlapping or invalid site')
            prev_end = pc+size
            if raw[4] not in FAMILY_BYTES:
                need(pc not in found, f'{pc:#x}: arithmetic mnemonic replaced')
                continue
            addr,sz,count,owner,name,kind,target,reason = (t.decode('ascii') for t in raw)
            p = found.get(pc)
            need(p and pc not in seen and (sz,count,name,target)==(str(p.size),str(p.count),p.form,''),
                 f'{addr}: extra site / differing metadata')
            ix = bisect_right(starts,pc)-1
            wanted = ''
            if ix>=0 and pc<=spans[ix][1]:
                need(pc+p.size-1 <= spans[ix][1], 'straddled owner')
                wanted = hex(spans[ix][2])
            need(owner == wanted, f'{addr}: owner mismatch')
            if candidate:
                need(kind=='native' and not reason, f'{addr}: expected native, got {kind}:{reason}')
            else:
                need(kind=='stop' and reason=='instruction:'+name, f'{addr}: prior stop mismatch')
            seen[pc] = owner
    need(seen.keys() == found.keys(), 'missing target site(s)')
    return seen


def summary(found, owners):
    detail = Counter()
    shapes = Counter()
    for p in found.values():
        shape = 'reg' if p.src is not None else f'm{p.width*8}'
        detail[(p.form,shape)] += 1
        if p.src is not None:
            shapes['register'] += 1
            shapes['pop_same_lane'] += p.pop and p.dst == p.src
            shapes['same_lane'] += p.src == p.dst
            shapes['pop'] += p.pop
            shapes['reverse_register'] += p.reverse
        else:
            shapes['memory'] += 1
            shapes[f'm{p.width*8}'] += 1
            shapes['inline_RAM'] += p.mem == p.cvt
            shapes['LOAD_w4_selector'] += p.mem != p.cvt
            shapes['reverse_memory'] += p.reverse
            shapes['late_FIP'] += p.fip > p.calc
            shapes['indexed_EA'] += p.address.index is not None
    return {'sites':len(found), 'owned_sites':sum(bool(x) for x in owners.values()),
            'owners':len(set(owners.values())-{''}), 'unowned':sum(not x for x in owners.values()),
            'forms':{f'{m}.{s}':n for (m,s),n in sorted(detail.items())}, 'features':dict(sorted(shapes.items()))}


# Candidate C++: accept just the project's generated grammar. No C++ or
# address expression is run. Substitute literal argument *tokens* only.
SYMBOL = r'op_(?:' + NAME + r')_[0-9a-f]{16}'
DEFINITION = re.compile(r'^void (' + SYMBOL + r')\(Client& m,u32 pc((?:,Word p[0-9]+)*)\) \{\n(.*?)^\}$', re.M|re.S)
SYMBOL_TOK = re.compile(r'\b(?:' + SYMBOL + r')\b')
BINARY = re.compile(r'\.binary(?:_mem)?\s*\(')
CALL = re.compile(r'(' + SYMBOL + r')\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u)*)\);')
PARAM = re.compile(r'\bp([0-9]+)\b')


def expected_body(p):
    insn = f'Insn{{pc,{p.size}}}'
    operation = 'pcode::FpOp::' + p.op
    flag = lambda b: 'true' if b else 'false'
    if p.src is not None:
        call = f'binary({insn},{p.fip},{p.calc},{operation},{p.dst},{p.src},{flag(p.reverse)},{flag(p.pop)})'
    else:
        call = (f'binary_mem({insn},{p.fip},{p.calc},{p.cvt},{p.mem},{p.address.spelling()},'
                f'{p.width},{operation},{flag(p.reverse)})')
    return (f'Step s(m,pc,{p.size});', f'const Status status=m.x87.with_memory(m.ram).{call};',
            'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};','s.retire();')


def check_body(p, statement, kernels):
    m = CALL.fullmatch(statement)
    need(m and m[2] == hex(p.va) and m[1].startswith('op_'+p.form+'_'), 'wrong generated call/PC/mnemonic')
    sym = m[1]
    args = m[3].split(',')[1:]
    need(sym in kernels, 'missing generated kernel')
    formals, lines = kernels[sym]
    need(formals == tuple('p'+str(i) for i in range(len(args))), 'kernel parameter list mismatch')
    used = set()
    def bind(match):
        i = int(match[1]); need(i < len(args), 'unbound kernel parameter'); used.add(i)
        return args[i]
    actual = tuple(PARAM.sub(bind,line) for line in lines)
    need(len(used) == len(args), 'unused argument')
    need(actual == expected_body(p), f'generated kernel {sym} operands/body differ: {actual!r}')
    return sym


def read_kernels(path):
    out = {}
    files = sorted((path/'operations').glob('*.cpp'))
    need(files, 'missing generated operations')
    for file in files:
        source = file.read_text(encoding='ascii')
        end = 0
        for d in DEFINITION.finditer(source):
            need(not SYMBOL_TOK.search(source,end,d.start()) and not BINARY.search(source,end,d.start()),
                 'out-of-family arithmetic kernel reference or host call')
            sym, params, body = d.groups()
            need(sym not in out, 'duplicate kernel')
            out[sym] = tuple(re.findall(r',Word (p\d+)',params)), tuple(l.strip() for l in body.splitlines())
            end = d.end()
        need(not SYMBOL_TOK.search(source,end) and not BINARY.search(source,end), 'unexpected arithmetic reference')
    return out


BLOCK_DEF = re.compile(rb'^Transfer ((?:fn|part|orphan)_[0-9a-f]{8})\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{\r?\nswitch\(pc\) \{\r?$', re.M)
BLOCK_ROW = re.compile(r'\{(0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),&((?:fn|part|orphan)_[0-9a-f]{8})\},')


def case_blocks(path, found, owners):
    text = (path/'program.cpp').read_text(encoding='ascii')
    part = text.split('static constinit const Block blocks[] = {\n')
    need(len(part) == 2 and '\n};' in part[1], 'missing or ambiguous block table')
    spans = []
    for line in part[1].split('\n};',1)[0].splitlines():
        m = BLOCK_ROW.fullmatch(line); need(m, 'unexpected block row')
        lo,hi,owner = (int(x,16) for x in m.group(1,2,3))
        role = 'fn' if lo == owner else 'part' if owner else 'orphan'
        need(lo < hi and (not spans or spans[-1][1] <= lo) and m[4] == f'{role}_{lo:08x}', 'bad block range/symbol')
        spans.append((lo,hi,owner,m[4].encode()))
    starts = [s[0] for s in spans]
    result = {}
    for pc,p in found.items():
        ix = bisect_right(starts,pc)-1
        need(ix >= 0 and pc+p.size<=spans[ix][1] and spans[ix][2]==int(owners[pc] or '0',16),
             f'{pc:#x}: owner/block range disagreement')
        result[pc] = spans[ix]
    return result

BAND_CASE = re.compile(rb'^case (0x[0-9a-f]+):\r?\n// guest \1 size=(\d+) ops=(\d+) kind=(\w+)\r?\n([^\r\n]+)\r?\n', re.M)
FAMREF = re.compile(rb'\bop_(?:'+NAME.encode()+rb')_')


def source_audit(path, found, owners):
    kernels = read_kernels(path)
    blocks = case_blocks(path,found,owners)
    seen = set(); used = set()
    for file in sorted((path/'bands').glob('*.cpp')):
        source = file.read_bytes()
        first = source.find(b'\nTransfer ')
        need(first >= 0, 'unknown band layout')
        headers = list(BLOCK_DEF.finditer(source, first)); header_at = [h.start() for h in headers]
        calls = 0
        for m in BAND_CASE.finditer(source, first):
            pc = int(m[1],16)
            if pc not in found:
                continue
            p = found[pc]
            lo,hi,owner,expected_symbol = blocks[pc]
            ix = bisect_right(header_at,m.start())-1
            need(ix >= 0 and headers[ix][1] == expected_symbol, f'{pc:#x}: wrong enclosing transfer block')
            need(pc not in seen and int(file.stem,16) == pc & ~0xffff and
                 m.group(2,3,4) == (str(p.size).encode(),str(p.count).encode(),b'native'),
                 f'{pc:#x}: duplicate/mismatched case')
            try:
                used.add(check_body(p,m[5].decode('ascii'),kernels))
            except Invalid as error:
                raise Invalid(f'{pc:#x}: {error}') from error
            # Native cases fall through only to the next actual case or the
            # generator's exact same-owner/end-PC return at a block boundary.
            tail = source[m.end():source.find(b'\n',m.end())].rstrip(b'\r')
            next_case = f'case {pc+p.size:#x}:'.encode()
            block_end = f'return {{{owner:#x},{hi:#x}}};'.encode()
            need(tail == (block_end if pc+p.size == hi else next_case), f'{pc:#x}: extra or nonsequential case effect')
            calls += 1; seen.add(pc)
        need(sum(1 for _ in FAMREF.finditer(source,first)) == calls, 'unexpected arithmetic call in band')
        need(not re.search(rb'\.binary(?:_mem)?\s*\(', source), 'unbound arithmetic host call in band')
    need(seen == found.keys() and used == kernels.keys(), 'missing arithmetic case or orphan arithmetic kernel')
    return {'native_cases_checked':len(seen), 'used_kernels_checked':len(used)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--w13', type=Path, required=True, help='pinned runs/sho-methods-913311e')
    parser.add_argument('--image', type=Path, required=True, help='original PE, read only as file data')
    parser.add_argument('--candidate', type=Path, help='optional generated/ directory (must have complete native coverage)')
    args = parser.parse_args()
    found = fixed_inputs(args.w13,args.image)
    spans,starts = members(args.w13)
    owners = extract_sites(args.w13/'generated/sites.tsv',found,spans,starts,False)
    report = summary(found,owners)
    if args.candidate:
        extract_sites(args.candidate/'sites.tsv',found,spans,starts,True)
        report['candidate'] = source_audit(args.candidate,found,owners)
    print(json.dumps(report,indent=2,sort_keys=True))


if __name__ == '__main__':
    main()
