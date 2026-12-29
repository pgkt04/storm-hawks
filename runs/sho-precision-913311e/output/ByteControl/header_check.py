"""Independent static check of the PE-header reads made by the first C initializer.

Everything here is data analysis: raw image bytes, the W6 P-code listing and generated C++ text.
Nothing is compiled, imported from the generator, or executed. Three derivations must agree per
instruction: image bytes -> expected effect, raw P-code -> effect, emitted C++ -> effect.

  python -I -B header_check.py --repo REPO --generated DIR [--out receipt.json]
  python -I -B header_check.py --repo REPO --generated DIR --self-test
DIR is a complete generate.py output, or a `--function 0x694ec8` preview.
"""
import argparse
import ast
import csv
import gzip
import hashlib
import io
import json
import re
import struct
import sys
from collections import Counter
from pathlib import Path

IMAGE_SHA = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
LISTING_SHA = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
FUNCTIONS_SHA = 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'
BASE, HEADER_END = 0x400000, 0x401000
OWNER, GUARD_END = 0x694ec8, 0x694f28          # the guard ends at the common PUSH 2
EAX, ECX, ESP = (0, 4), (4, 4), (16, 4)
CF, PF, AF, ZF, SF, OF = 512, 514, 516, 518, 519, 523


class Bad(Exception):
    def __init__(self, code, detail=''):
        super().__init__(f'{code}: {detail}')
        self.code = code


def need(ok, code, detail=''):
    if not ok:
        raise Bad(code, detail)


# ---- PE fields, from raw bytes only ------------------------------------------------------------

def pe_values(image):
    """Header offsets are derived from the PE32 definition, not from the instructions."""
    need(image[:2] == b'MZ', 'pe', 'DOS magic')
    lfanew, = struct.unpack_from('<I', image, 0x3c)
    need(0x40 <= lfanew <= 0x1000 - 24 and image[lfanew:lfanew + 4] == b'PE\0\0', 'pe', 'NT signature')
    machine, sections = struct.unpack_from('<HH', image, lfanew + 4)
    opt_size, = struct.unpack_from('<H', image, lfanew + 20)
    opt = lfanew + 24
    magic, = struct.unpack_from('<H', image, opt)
    base, = struct.unpack_from('<I', image, opt + 28)
    headers, = struct.unpack_from('<I', image, opt + 60)
    count, = struct.unpack_from('<I', image, opt + 92)
    need((machine, magic, base) == (0x14c, 0x10b, BASE), 'pe', 'not the fixed-base i386 PE32')
    need(14 < count <= (opt_size - 96) // 8 and opt + opt_size <= headers <= 0x1000, 'pe', 'directory extent')
    lowest = min(struct.unpack_from('<I', image, opt + opt_size + 40 * i + 12)[0] for i in range(sections))
    need(lowest >= 0x1000, 'pe', 'a section shares the header page')
    return {BASE: ('e_magic', 2), BASE + 0x3c: ('e_lfanew', 4), BASE + lfanew: ('Signature', 4),
            BASE + opt: ('OptionalHeader.Magic', 2), BASE + opt + 92: ('NumberOfRvaAndSizes', 4),
            BASE + opt + 96 + 14 * 8: ('DataDirectory[COM_DESCRIPTOR].VirtualAddress', 4)}, lfanew


def import_at(image, slot):
    """Name in the unbound IAT word at a slot, or None outside the PE import address table."""
    lfanew, = struct.unpack_from('<I', image, 0x3c)
    iat, size = struct.unpack_from('<II', image, lfanew + 24 + 96 + 12 * 8)
    if slot is None or slot % 4 or not BASE + iat <= slot < BASE + iat + size:
        return None
    hint, = struct.unpack_from('<I', image, slot - BASE)
    if not 0 < hint < len(image) - 2:
        return None
    return image[hint + 2:image.index(b'\0', hint + 2)].decode('ascii')


# ---- Effects. A value is a nested tuple; all three derivations build the same shape. -------------

def con(n):
    return 'const', n


def cmp_effect(a, b, bits):
    r = 'sub', bits, a, b
    parity = 'bit_and', 8, ('popcount', bits, ('bit_and', bits, r, con(255))), con(1)
    return {('f', CF): ('less', bits, a, b), ('f', OF): ('sborrow', bits, a, b),
            ('f', SF): ('sless', bits, r, con(0)), ('f', ZF): ('equal', bits, r, con(0)),
            ('f', PF): ('equal', 8, parity, con(0)), ('f', AF): ('af', a, b)}


def decode(image, pc):
    """Tiny decoder for exactly the encodings between 694ec8 and 694f28; anything else is refused."""
    raw = image[pc - BASE:pc - BASE + 15]
    i32 = lambda at: int.from_bytes(raw[at:at + 4], 'little')
    s8 = lambda at: int.from_bytes(raw[at:at + 1], 'little', signed=True) & 0xffffffff
    mem = lambda disp, width: ('load', width, ('add', 32, ('reg', *EAX), con(disp)))
    reg = lambda r: ('reg', *r)
    out = dict(loads=[], write={}, target=None, taken=None)
    if raw[:3] == b'\x66\x81\x3d':                       # cmp word [disp32], imm16
        value = 'load', 2, con(i32(3))
        out.update(size=9, form='CMP', loads=[value], write=cmp_effect(value, con(int.from_bytes(raw[7:9], 'little')), 16))
    elif raw[0] == 0xa1:                                # mov eax, [disp32]
        value = 'load', 4, con(i32(1))
        out.update(size=5, form='MOV', loads=[value], write={('r', *EAX): value})
    elif raw[:2] in (b'\x81\xb8', b'\x83\xb8'):         # cmp dword [eax+disp32], imm
        value, wide = mem(i32(2), 4), raw[0] == 0x81
        out.update(size=10 if wide else 7, form='CMP', loads=[value],
                   write=cmp_effect(value, con(i32(6) if wide else s8(6)), 32))
    elif raw[:3] == b'\x0f\xb7\x88':                    # movzx ecx, word [eax+disp32]
        value = mem(i32(3), 2)
        out.update(size=7, form='MOVZX', loads=[value], write={('r', *ECX): ('zext', 16, 32, value)})
    elif raw[:2] == b'\x39\x88':                        # cmp [eax+disp32], ecx
        value = mem(i32(2), 4)
        out.update(size=6, form='CMP', loads=[value], write=cmp_effect(value, reg(ECX), 32))
    elif raw[:2] == b'\x81\xf9':                        # cmp ecx, imm32
        out.update(size=6, form='CMP', write=cmp_effect(reg(ECX), con(i32(2)), 32))
    elif raw[:2] in (b'\x33\xc0', b'\x33\xc9'):         # xor r, r
        r = EAX if raw[1] == 0xc0 else ECX
        v = 'bit_xor', 32, reg(r), reg(r)
        flags = cmp_effect(v, con(0), 32)
        parity = 'bit_and', 8, ('popcount', 32, ('bit_and', 32, v, con(255))), con(1)
        flags.update({('f', CF): con(0), ('f', OF): con(0), ('f', AF): 'undefined', ('f', PF): ('equal', 8, parity, con(0)),
                      ('f', SF): ('sless', 32, v, con(0)), ('f', ZF): ('equal', 32, v, con(0))})
        out.update(size=2, form='XOR', write={('r', *r): v, **flags})
    elif raw[:3] == b'\x0f\x95\xc1':                    # setnz cl
        out.update(size=3, form='SETNZ', write={('r', 4, 1): ('bool_negate', ('flag', ZF))})
    elif raw[:2] == b'\x8b\xc1':                        # mov eax, ecx
        out.update(size=2, form='MOV', write={('r', *EAX): reg(ECX)})
    elif raw[0] in (0x74, 0x75, 0x76, 0xeb):             # short branches
        z = 'flag', ZF
        out.update(size=2, form={0x74: 'JZ', 0x75: 'JNZ', 0x76: 'JBE', 0xeb: 'JMP'}[raw[0]],
                   taken={0x74: z, 0x75: ('bool_negate', z), 0x76: ('bool_or', ('flag', CF), z), 0xeb: True}[raw[0]],
                   target=(pc + 2 + s8(1)) & 0xffffffff)
    else:
        raise Bad('decode', f'{pc:#x}: {raw[:4].hex()}')
    return out


class State:
    """Instruction-local registers; partial overlap other than exact reuse is refused, not guessed."""
    def __init__(self):
        self.write, self.loads, self.stores, self.taken = {}, [], [], None

    def reg(self, off, size):
        for kind, *at in self.write:
            if kind == 'r' and at[0] < off + size and off < at[0] + at[1]:
                need(at == [off, size], 'partial-register', f'{off},{size}')
                return self.write['r', off, size]
        return 'reg', off, size

    def flag(self, off):
        return self.write.get(('f', off), ('flag', off))

    def load(self, address, size):
        value = 'load', size, address
        if value not in self.loads:
            need(not self.stores, 'load-after-store')
            self.loads.append(value)
        return value

    def put(self, key, value):
        self.write.pop(key, None)
        if key[0] == 'r':
            self.reg(*key[1:])
        self.write[key] = value

    def result(self):
        return dict(loads=self.loads, write=self.write, stores=self.stores, taken=self.taken)


IR = {'INT_ADD': 'add', 'INT_SUB': 'sub', 'INT_AND': 'bit_and', 'INT_XOR': 'bit_xor', 'INT_LESS': 'less',
      'INT_SLESS': 'sless', 'INT_EQUAL': 'equal', 'INT_SBORROW': 'sborrow'}


def ir_effect(form, ops):
    """Raw P-code -> effect. AF is not in Ghidra's x86 P-code, so the caller compares it separately."""
    s, temps = State(), {}

    def value(node):
        space, off, size = node
        if space == 'const':
            return con(off & (1 << 8 * size) - 1)
        if space == 'unique':
            need((off, size) in temps, 'ir', 'undefined temporary')
            return temps[off, size]
        if space == 'ram':
            return s.load(con(off), size)
        need(space == 'register', 'ir', space)
        return s.flag(off) if off >= 512 else s.reg(off, size)

    for index, (op, out, ins) in enumerate(ops):
        if op in ('BRANCH', 'CBRANCH'):
            need(index == len(ops) - 1 and ins[0][0] == 'ram', 'ir', 'transfer')
            s.taken = True if op == 'BRANCH' else value(ins[1])
            continue
        if op in ('LOAD', 'STORE'):
            need(ins[0] == ['space', 'ram', 0] and ins[1][2] == 4, 'ir', 'space')
        if op == 'STORE':
            s.stores.append((value(ins[1]), ins[2][2], value(ins[2])))
            continue
        if op == 'LOAD':
            v = s.load(value(ins[1]), out[2])
        elif op == 'COPY':
            need(ins[0][2] == out[2], 'ir', 'copy width')
            v = value(ins[0])
        elif op in IR:
            need(ins[0][2] == ins[1][2], 'ir', 'operand widths')
            v = (IR[op], 8 * ins[0][2], value(ins[0]), value(ins[1]))
        elif op == 'POPCOUNT':
            v = 'popcount', 8 * ins[0][2], value(ins[0])
        elif op == 'INT_ZEXT':
            v = 'zext', 8 * ins[0][2], 8 * out[2], value(ins[0])
        elif op == 'BOOL_NEGATE':
            v = 'bool_negate', value(ins[0])
        elif op == 'BOOL_OR':
            v = 'bool_or', value(ins[0]), value(ins[1])
        else:
            raise Bad('ir', op)
        if out[0] == 'unique':
            for key in [k for k in temps if k[0] < out[1] + out[2] and out[1] < k[0] + k[1]]:
                del temps[key]
            temps[out[1], out[2]] = v
        elif out[0] == 'ram':
            s.stores.append((con(out[1]), out[2], v))
        else:
            s.put(('f', out[1]) if out[1] >= 512 else ('r', out[1], out[2]), v)
    return s.result()


# ---- Emitted C++ ---------------------------------------------------------------------------------

KERNEL = re.compile(r'^(void|bool) (op_\w+)\(Client& m,u32 pc((?:,Word p\d+)*)\) \{\n(.*?)^\}\n', re.M | re.S)
INVOKE = re.compile(r'(op_\w+)\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u(?:ll)?)*)\)')
SITE = re.compile(r'^case (0x[0-9a-f]+):\n// guest (0x[0-9a-f]+) size=(\d+) ops=(\d+) kind=(\w+)\n(.*)\n', re.M)
SUFFIX = re.compile(r'\b(0x[0-9a-f]+|\d+)u(?:ll)?\b')


def kernel_effect(kernel, pc, args):
    """C++ operation text + call-site immediates -> effect. The text is parsed, never evaluated."""
    result, params, body = kernel
    names = re.findall(r'p\d+', params)
    need(names == [f'p{i}' for i in range(len(names))] and len(names) == len(args), 'emitted-arity')
    env = {n: con(v) for n, v in zip(names, args)}
    s = State()
    lines = [x.strip() for x in body.strip().splitlines()]
    head = re.fullmatch(r'(HeaderStep|Step) s\(m,pc,(\d+)\);', lines.pop(0))
    need(head, 'emitted-step')

    def number(node):
        need(isinstance(node, ast.Constant) and type(node.value) is int, 'emitted-expression')
        return node.value

    def expr(node):
        if isinstance(node, ast.Constant):
            return con(number(node))
        if isinstance(node, ast.Name):
            need(node.id in env, 'emitted-name', node.id)
            return env[node.id]
        if isinstance(node, ast.BinOp):                   # only ((a^b^(a-b))>>4)&1
            m = node
            need(isinstance(m.op, ast.BitAnd) and number(m.right) == 1 and isinstance(m.left, ast.BinOp)
                 and isinstance(m.left.op, ast.RShift) and number(m.left.right) == 4, 'emitted-aux')
            x = m.left.left
            need(isinstance(x, ast.BinOp) and isinstance(x.op, ast.BitXor) and isinstance(x.left, ast.BinOp)
                 and isinstance(x.left.op, ast.BitXor) and isinstance(x.right, ast.BinOp)
                 and isinstance(x.right.op, ast.Sub), 'emitted-aux')
            a, b = expr(x.left.left), expr(x.left.right)
            need((expr(x.right.left), expr(x.right.right)) == (a, b), 'emitted-aux')
            return 'af', a, b
        need(isinstance(node, ast.Call) and not node.keywords, 'emitted-expression')
        f, a = node.func, node.args
        if isinstance(f, ast.Attribute):
            need(isinstance(f.value, ast.Name) and f.value.id == 's', 'emitted-expression')
            if f.attr == 'reg' and len(a) == 2:
                return s.reg(number(a[0]), number(a[1]))
            if f.attr == 'flag' and len(a) == 1:
                return s.flag(number(a[0]))
            if f.attr == 'load' and len(a) == 2:
                return s.load(expr(a[0]), number(a[1]))
            raise Bad('emitted-expression', f.attr)
        need(isinstance(f, ast.Name), 'emitted-expression')
        if f.id in IR.values() and len(a) == 3:
            return f.id, number(a[2]), expr(a[0]), expr(a[1])
        if f.id == 'popcount' and len(a) == 2:
            return f.id, number(a[1]), expr(a[0])
        if f.id == 'zext' and len(a) == 3:
            return f.id, number(a[1]), number(a[2]), expr(a[0])
        if (f.id, len(a)) in (('bool_negate', 1), ('bool_or', 2)):
            return (f.id, *map(expr, a))
        raise Bad('emitted-expression', f.id)

    def parse(text):
        try:
            return ast.parse(SUFFIX.sub(r'\1', text), mode='eval').body
        except SyntaxError:
            raise Bad('emitted-syntax', text) from None

    retired = False
    for index, line in enumerate(lines):
        if m := re.fullmatch(r'return (taken|true);', line):
            need(retired and result == 'bool' and index == len(lines) - 1, 'emitted-order')
            need((m[1] == 'taken') == ('taken' in env), 'emitted-condition')
            s.taken = env['taken'] if m[1] == 'taken' else True
            continue
        need(not retired, 'emitted-order', 'effect after retirement')
        if line == 's.retire();':
            retired = True
        elif m := re.fullmatch(r'\[\[maybe_unused\]\] const Word (t\d+)=(.*);', line):
            need(m[1] not in env, 'emitted-name')
            env[m[1]] = expr(parse(m[2]))
        elif m := re.fullmatch(r'const bool taken=(.*)!=0;', line):
            env['taken'] = expr(parse(m[1]))
        else:
            need(line.endswith(';'), 'emitted-syntax', line)
            call = parse(line[:-1])
            need(isinstance(call, ast.Call) and isinstance(call.func, ast.Attribute)
                 and isinstance(call.func.value, ast.Name) and call.func.value.id == 's', 'emitted-statement', line)
            a, what = call.args, call.func.attr
            if what == 'put' and len(a) == 3:
                s.put(('r', number(a[0]), number(a[1])), expr(a[2]))
            elif what == 'set_flag' and len(a) == 2:
                s.put(('f', number(a[0])), expr(a[1]))
            elif what == 'invalidate' and len(a) == 1:
                s.put(('f', number(a[0])), 'undefined')
            elif what == 'store' and len(a) == 3:
                address, value = expr(a[0]), expr(a[2])
                s.stores.append((address, number(a[1]), value))
            else:
                raise Bad('emitted-statement', line)
    need(retired and (result == 'bool') == (s.taken is not None), 'emitted-order')
    return head[1], int(head[2]), s.result()


# ---- Header contracts: exact token text of the two small reviewed headers ------------------------

def tokens(text):
    text = re.sub(r'//[^\n]*|/\*.*?\*/', '', text, flags=re.S)
    return re.findall(r'\w+|"[^"]*"|[^\w\s]', text)


VIEW = tokens('''#pragma once
#include <cstdint>
#include <optional>
#include <span>
namespace whole::header_detail {
struct HeaderField { std::uint32_t pc, va; unsigned width; std::uint32_t value; };
[[nodiscard]] constexpr std::optional<std::uint32_t> read_field(
        std::span<const HeaderField> fields, std::uint32_t pc, std::uint64_t address, unsigned width) noexcept {
    for (const auto& f : fields) {
        if (f.pc == pc && f.va == address && f.width == width) return f.value;
    }
    return std::nullopt;
}
}''')
ACCESS = tokens('''#pragma once
#include "program.hpp"
#include "observed_header_fields.hpp"
namespace whole {
class HeaderStep : public Step {
    u32 address_;
public:
    HeaderStep(Machine& m, u32 pc, u8 length) : Step(m, pc, length), address_(pc) {}
    Word load(Word where, unsigned bytes) const {
        if (const auto value = load_observed_header(address_, where, bytes)) return *value;
        throw Fault{Stop::memory, address_, GuestMemory::unmapped};
    }
};
}''')
TABLE = '''#pragma once
#include "header_field_view.hpp"
namespace whole {
namespace header_detail {
inline constexpr HeaderField observed[] = { %s };
}
[[nodiscard]] constexpr std::optional<std::uint32_t> load_observed_header(
        std::uint32_t pc, std::uint64_t address, unsigned width) noexcept {
    return header_detail::read_field(header_detail::observed, pc, address, width);
}
}'''
ROW = re.compile(r'\{(0x[0-9a-f]+)u, (0x[0-9a-f]+)u, (\d+)u, (0x[0-9a-f]+)u\},')


def check_table(text, reads):
    rows = [tuple(int(x, 0) for x in m.groups()) for m in ROW.finditer(text)]
    need(len(rows) == len(set(rows)) == len(reads) and set(rows) == {tuple(r[:4]) for r in reads}, 'table-rows')
    body = '\n'.join(m[0] for m in ROW.finditer(text))
    need(tokens(text) == tokens(TABLE % body), 'table-contract')


# ---- Listing: header references anywhere, transfers into the guard, reaching definitions ---------

NEAR = re.compile(rb'\["(?:ram|const)",(\d{7}),')


def address_uses(ops, lo, hi):
    """Fixed or base+displacement memory addresses in [lo,hi), following instruction-local temporaries."""
    hot, found = {}, []

    def tag(node):
        if node[0] == 'const' and node[2] == 4 and lo <= node[1] < hi:
            return node[1]
        return hot.get(tuple(node))
    for op, out, ins in ops:
        data = ins[1:] if op in ('CALL', 'BRANCH', 'CBRANCH') else ins
        found += [('direct', n[1], n[2]) for n in data if n[0] == 'ram' and lo <= n[1] < hi]
        if out and out[0] == 'ram' and lo <= out[1] < hi:
            found.append(('write', out[1], out[2]))
        if op in ('LOAD', 'STORE') and (at := tag(ins[1])) is not None:
            found.append(('indexed' if op == 'LOAD' else 'write', at, out[2] if out else ins[2][2]))
        if out and out[0] == 'unique':
            hot.pop(tuple(out), None)
            if op in ('COPY', 'INT_ADD'):
                tags = [t for n in ins if (t := tag(n)) is not None]
                if tags:
                    hot[tuple(out)] = tags[0]
    return found


def scan(path):
    """One pass over the full listing. Returns this body, header references and foreign entries."""
    sha = hashlib.sha256()
    with path.open('rb') as f:
        for block in iter(lambda: f.read(1 << 20), b''):
            sha.update(block)
    need(sha.hexdigest() == LISTING_SHA, 'listing-identity')
    body, refs, plain, into, count = [], {}, {}, [], 0
    with gzip.open(path, 'rb') as stream:
        for line in stream:
            count += 1
            near = [int(n) for n in NEAR.findall(line)]
            if not near:
                continue
            pc = int(line[1:line.index(b',')])
            inside = OWNER <= pc < 0x694faa
            if inside or any(BASE <= n < HEADER_END or OWNER < n < 0x694faa for n in near):
                row = json.loads(line)
                if inside:
                    body.append(row)
                elif row[3] and row[3][-1][0] in ('BRANCH', 'CBRANCH', 'CALL') and row[3][-1][2][0][0] == 'ram' \
                        and OWNER < row[3][-1][2][0][1] < 0x694faa:
                    into.append(pc)
                uses = address_uses(row[3], BASE, HEADER_END)
                if uses:
                    refs[pc] = uses
                elif any(BASE <= n < HEADER_END for n in near):
                    plain[pc] = row[2]
    return body, refs, plain, into, count


def band_rows(index):
    """All rows of the 00690000 band; scan() keeps only rows that name an interesting address."""
    with (index.parent / (index.name + '.tsv')).open(encoding='ascii') as f:
        rec = next(r for r in csv.DictReader(f, delimiter='\t') if int(r['band_va'], 16) == 0x690000)
    with index.open('rb') as f:
        f.seek(int(rec['file_offset']))
        data = gzip.decompress(f.read(int(rec['compressed_bytes'])))
    return {row[0]: row for row in map(json.loads, data.splitlines())}


def closure(band, functions, roots):
    """Bodies reachable from the C initializer entries by direct CALL or tail JMP. Imports are listed, not followed."""
    todo, seen, indirect = list(roots), set(), []
    while todo:
        entry = todo.pop()
        if entry in seen:
            continue
        seen.add(entry)
        need(entry in functions, 'closure', hex(entry))
        for lo, hi in functions[entry]:
            pc = lo
            while pc < hi:
                need(pc in band, 'closure', f'outside the inspected band: {pc:#x}')
                _, size, _, ops = band[pc]
                last = ops[-1] if ops else ['', None, []]
                if last[0] == 'CALL' or last[0] == 'BRANCH' and not any(a <= last[2][0][1] < b for a, b in functions[entry]):
                    todo.append(last[2][0][1])
                elif last[0] in ('CALLIND', 'BRANCHIND'):
                    indirect.append(pc)
                pc += size
    return seen, sorted(indirect)


def eax_definitions(rows):
    """Reaching definitions of any EAX byte at each instruction. Calls define EAX."""
    at = {r[0]: r for r in rows}
    reach = {pc: set() for pc in at}
    reach[OWNER] = {'entry'}
    todo = [OWNER]
    seen = set()
    while todo:
        pc = todo.pop()
        _, size, form, ops = at[pc]
        writes = form == 'CALL' or any(o and o[0] == 'register' and o[1] < 4 for _, o, _ in ops)
        out = {pc} if writes else reach[pc]
        nxt = [] if form in ('JMP', 'RET') else [pc + size]
        if form.startswith('J'):
            nxt.append(ops[-1][2][0][1])
        for n in nxt:
            need(n in at, 'cfg', f'{pc:#x} -> {n:#x}')
            if n not in seen or not out <= reach[n]:
                seen.add(n)
                reach[n] |= out
                todo.append(n)
    return reach


# ---- Whole check over an in-memory evidence record -------------------------------------------------

def check(e):
    image, rows = e['image'], e['rows']
    values, lfanew = pe_values(image)
    pc = OWNER
    for row in rows:
        need(row[0] == pc, 'body-extent', hex(pc))
        pc += row[1]
    need(pc == 0x694faa, 'body-extent')
    reaching = eax_definitions(rows)
    guard = [r for r in rows if r[0] < GUARD_END]
    # On every path, not merely the likely one, a [EAX+disp] address uses e_lfanew.
    for va, _, form, ops in guard:
        if any(address[0] != 'const' for _, _, address in ir_effect(form, ops)['loads']):
            need(reaching[va] == {0x694ed7}, 'eax-provenance', f'{va:#x} {reaching[va]}')

    # 1. Bytes and P-code give the same effect for every guard instruction.
    effects, header = {}, {}
    for va, size, form, ops in guard:
        want = decode(image, va)
        need((want['size'], want['form']) == (size, form), 'bytes-ir', hex(va))
        target = ops[-1][2][0][1] if ops[-1][0] in ('BRANCH', 'CBRANCH') else None
        got = ir_effect(form, ops)
        plain = {k: v for k, v in want['write'].items() if k != ('f', AF)}
        need((got['loads'], got['write'], got['stores'], got['taken'], target)
             == (want['loads'], plain, [], want['taken'], want['target']), 'bytes-ir', hex(va))
        effects[va] = want
        for _, width, address in want['loads']:
            if address[0] == 'const':
                header[va] = address[1], width, 'absolute'
            else:
                header[va] = (lfanew + address[3][1]) & 0xffffffff, width, 'e_lfanew+disp'
    need(header.get(0x694ed7) == (BASE + 0x3c, 4, 'absolute')
         and effects[0x694ed7]['write'] == {('r', *EAX): ('load', 4, con(BASE + 0x3c))}, 'eax-provenance', 'defining read')

    # 2. The listing has no other header memory reference and no foreign direct entry into the body.
    need(set(e['refs']) == set(header), 'header-reference-set', sorted(map(hex, set(e['refs']) ^ set(header))))
    need(all(k != 'write' for uses in e['refs'].values() for k, _, _ in uses), 'header-write')
    need(not e['into'], 'foreign-entry', e['into'][:4])

    # The image base also escapes as a plain value. Such a pointer must not come from an initializer callee.
    need(not e['bodies'] & set(e['escapes'].values()), 'base-escape-in-initializer')

    # 3. PE32 branch only: magic selects 694f12, so the two PE32+ reads are statically dead here.
    dead = {0x694eff, 0x694f0a}
    imm = effects[0x694eef]['write']['f', CF][3][1]
    need(imm == 0x10b and effects[0x694ef5]['target'] == 0x694f12 and effects[0x694ef5]['form'] == 'JZ', 'pe32-branch')
    edges = {}
    for va, size, form, ops in rows:
        edges[va] = ([] if form in ('JMP', 'RET') else [va + size]) + ([ops[-1][2][0][1]] if form[0] == 'J' else [])
    edges[0x694ef5] = [0x694f12]
    live, todo = set(), [OWNER]
    while todo:
        va = todo.pop()
        if va not in live:
            live.add(va)
            todo += edges[va]
    need(not dead & live and set(header) - dead <= live, 'pe32-branch', 'reachability')
    reads = []
    for va in sorted(set(header) - dead):
        address, width, how = header[va]
        need(values.get(address, (None, 0))[1] == width, 'pe-field', f'{va:#x} {address:#x}/{width}')
        raw = image[address - BASE:address - BASE + width]
        reads.append((va, address, width, int.from_bytes(raw, 'little'), values[address][0], raw.hex(), how))
    need(len({r[1] for r in reads}) == len(values), 'pe-field', 'a field is unread')

    need(not re.search(r'\{0x400000,', e['mapped']), 'header-page-mapped')

    # 4. Runtime lookup contract, table and generator site list.
    need(tokens(e['view']) == VIEW, 'view-contract')
    need(tokens(e['access']) == ACCESS, 'access-contract')
    check_table(e['table'], reads)
    pcs = re.search(r'^HEADER_PCS = frozenset\((\{[^}]*\})\)$', e['generator'], re.M)
    need(pcs and ast.literal_eval(pcs[1]) == {r[0] for r in reads}, 'generator-sites')

    # 5. Every emitted statement in the body, with HeaderStep on exactly the proven sites.
    kernels, sites = e['kernels'], e['sites']
    need(set(sites) == {r[0] for r in rows}, 'emitted-sites')
    kinds, compared, boundaries = Counter(), 0, []
    for va, size, form, ops in rows:
        marker, n_size, n_ops, kind, line = sites[va]
        need((marker, n_size, n_ops) == (va, size, len(ops)), 'emitted-marker', hex(va))
        kinds[kind] += 1
        target = ops[-1][2][0][1] if ops[-1][0] in ('BRANCH', 'CBRANCH', 'CALL') else None
        if kind == 'stop':
            need(form in ('CALL', 'MOV') and va >= GUARD_END and line.startswith(f'return stop({va:#x},"{form}",')
                 and line.partition('); // ')[2] == json.dumps(ops, separators=(',', ':')), 'emitted-stop', hex(va))
            continue
        if kind in ('service', 'data'):
            # A typed import boundary is allowed only after the guard. Its effect is reviewed elsewhere;
            # here the statement must still name this PC and, for a service, the import the bytes select.
            slot = next((n[1] for _, _, ins in ops[:1] for n in ins if n[0] == 'ram'), None)
            name = import_at(image, slot)
            need(va >= GUARD_END and name, 'emitted-kind', f'{va:#x} {kind}')
            m = re.fullmatch(r'local_call\(m,(0x[0-9a-f]+),Service::(\w+)\);' if kind == 'service'
                             else r'\w+\(m,(0x[0-9a-f]+)\);()', line)
            need(m and int(m[1], 16) == va, 'emitted-service', hex(va))
            if kind == 'service':
                need(e['services'].get(m[2]) == (name, slot) and form == 'CALL', 'emitted-service', f'{va:#x} {name}')
            boundaries.append(dict(site=hex(va), kind=kind, imported=name, statement=line))
            continue
        if kind in ('call', 'ret'):
            want = (f'return call(m,{OWNER:#x},{va:#x},{target:#x},{va + size:#x});' if kind == 'call'
                    else f'return ret(m,{va:#x},1,0);')
            need(line == want and form == {'call': 'CALL', 'ret': 'RET'}[kind], 'emitted-transfer', hex(va))
            continue
        need(kind in ('native', 'branch'), 'emitted-kind', kind)
        found = INVOKE.findall(line)
        need(len(found) == 1, 'emitted-call', hex(va))
        name, at, args = found[0]
        need(int(at, 16) == va and name in kernels, 'emitted-pc', hex(va))
        call = f'{name}(m,{at}{args})'
        need(line == (f'return branch({OWNER:#x},{target:#x},{va + size:#x},{call});' if kind == 'branch' else call + ';'),
             'emitted-transfer', hex(va))
        step, length, got = kernel_effect(kernels[name], va, [int(x.rstrip('ul'), 16) for x in args.split(',')[1:]])
        need(length == size, 'emitted-length', hex(va))
        need(step == ('HeaderStep' if va in {r[0] for r in reads} else 'Step'), 'emitted-step', hex(va))
        want = ir_effect(form, ops)
        if form == 'CMP':
            a, b = want['write']['f', CF][2:]
            want['write']['f', AF] = 'af', a, b
        elif form == 'XOR':
            want['write']['f', AF] = 'undefined'
        need(got == want, 'emitted-effect', hex(va))
        if va in effects:
            need((got['loads'], got['write'], got['taken']) == tuple(effects[va][k] for k in ('loads', 'write', 'taken')),
                 'emitted-bytes', hex(va))
        compared += 1
    foreign = sorted((name, pc) for name, pc in e['uses'] if kernels.get(name, ('', '', ''))[2].lstrip().startswith('HeaderStep')
                     and pc not in {r[0] for r in reads})
    need(not foreign, 'foreign-header-step', foreign[:3])
    return dict(reads=[dict(site=hex(a), va=hex(b), width=w, value=hex(v), field=n, bytes=h, address=how)
                       for a, b, w, v, n, h, how in reads],
                unlowered_header_reads=[dict(site=hex(a), va=hex(header[a][0]), width=header[a][1],
                                             why='PE32+ branch, unreachable for magic 0x10b; ordinary Step, header page unmapped')
                                        for a in sorted(dead)],
                guard_instructions=len(guard), body_instructions=len(rows), emitted_effects_compared=compared,
                kinds=dict(kinds), typed_import_boundaries=boundaries)


def generated(directory):
    preview = directory / f'{OWNER:08x}.cpp'
    if preview.is_file():
        texts, band = [preview.read_text('ascii')], preview.read_text('ascii')
        whole = False
    else:
        band = (directory / 'bands/00690000.cpp').read_text('ascii')
        texts = [p.read_text('ascii') for p in sorted((directory / 'operations').glob('*.cpp'))]
        whole = True
    kernels = {}
    for text in texts:
        for m in KERNEL.finditer(text):
            need(m[2] not in kernels, 'emitted-duplicate', m[2])
            kernels[m[2]] = m[1], m[3], m[4]
    start = band.index(f'Transfer fn_{OWNER:08x}([[maybe_unused]] Client& m,u32 pc) {{\n')
    end = band.index('default: return stop(', start)
    sites = {}
    for m in SITE.finditer(band[start:end]):
        need(int(m[1], 16) not in sites, 'emitted-duplicate', m[1])
        sites[int(m[1], 16)] = int(m[2], 16), int(m[3]), int(m[4]), m[5], m[6]
    header = {n for n, k in kernels.items() if k[2].lstrip().startswith('HeaderStep')}
    uses = set()
    for path in sorted((directory / 'bands').glob('*.cpp')) if whole else [preview]:
        uses |= {(n, int(pc, 16)) for n, pc, _ in INVOKE.findall(path.read_text('ascii')) if n in header}
    pages = directory / 'image_data.cpp'
    mapped = '\n'.join(re.findall(r'^    \{0x[0-9a-f]+, Rights::.*', pages.read_text('ascii'), re.M)) if whole else ''
    need(not whole or mapped, 'image-pages')
    return dict(kernels=kernels, sites=sites, uses=uses, whole=whole, mapped=mapped,
                table=(directory / 'observed_header_fields.hpp').read_text('ascii'))


def evidence(repo, directory):
    image = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    need(hashlib.sha256(image).hexdigest() == IMAGE_SHA, 'image-identity')
    export = repo / 'runs/sho-init-913311e/export'
    table = (export / 'functions.tsv').read_bytes()
    need(hashlib.sha256(table).hexdigest() == FUNCTIONS_SHA, 'functions-identity')
    row = next(r for r in csv.DictReader(io.StringIO(table.decode()), delimiter='\t') if int(r['entry_va'], 16) == OWNER)
    functions = {int(r['entry_va'], 16): [(int(a, 16), int(b, 16) + 1) for a, b in
                                         (x.split('-') for x in r['inclusive_ranges'].split(';'))]
                 for r in csv.DictReader(io.StringIO(table.decode()), delimiter='\t')}
    need(row['inclusive_ranges'] == '00694ec8-00694fa9' and row['thunk'] == '0', 'functions-identity', 'body')
    listing = export / 'indexed/sho.text.jsonl.gz'
    _, refs, plain, into, count = scan(listing)
    need(count == 1422697, 'listing-identity', 'row count')
    whole = repo / 'tools/lift/whole'
    band = band_rows(listing)
    need([struct.unpack_from('<I', image, 0x8a68d4 - BASE + 4 * i)[0] for i in range(3)] == [0, OWNER, 0x6958aa],
         'initializer-table')
    bodies, indirect = closure(band, functions, (OWNER, 0x6958aa))
    escapes = {pc: next((f for f, spans in functions.items() if any(a <= pc < b for a, b in spans)), 0) for pc in plain}
    return dict(image=image, rows=[band[pc] for pc in sorted(band) if OWNER <= pc < 0x694faa], refs=refs, plain=plain, escapes=escapes, bodies=bodies, indirect=indirect, into=into, count=count,
                view=(whole / 'header_field_view.hpp').read_text('utf-8'),
                access=(whole / 'header_access.hpp').read_text('utf-8'),
                services={r['service']: (r['name'], int(r['slot'], 16)) for r in csv.DictReader(
                    (whole / 'services.tsv').read_text('ascii').splitlines(), delimiter='\t')},
                generator=(whole / 'generate.py').read_text('utf-8'), **generated(directory))


# ---- Hostile controls: each one edits a copy of real evidence and must fail for the named reason --

def controls(e):
    swap = lambda text, a, b: text.replace(a, b, 1) if a in text else need(False, 'control-setup', a)

    def text(key, a, b):
        return {key: swap(e[key], a, b)}

    def patch(at, data):
        raw = bytearray(e['image'])
        raw[at:at + len(data)] = data
        return {'image': bytes(raw)}

    def ir(pc, edit):
        rows = json.loads(json.dumps(e['rows']))
        edit(next(r for r in rows if r[0] == pc))
        return {'rows': rows}

    def kernel(pc, a, b, every=False):
        name = INVOKE.search(e['sites'][pc][4])[1]
        result, params, body = e['kernels'][name]
        need(a in body, 'control-setup', a)
        return {'kernels': {**e['kernels'], name: (result, params, body.replace(a, b) if every else body.replace(a, b, 1))}}

    def site(pc, a, b):
        *rest, line = e['sites'][pc]
        return {'sites': {**e['sites'], pc: (*rest, swap(line, a, b))}}

    def disp(row):
        row[3][0][2][1][1] += 4

    def width(row):
        row[3][1][1][2] = 4

    def clobber(row):       # MOVZX EAX instead of ECX would invalidate the later [EAX+disp] reads
        row[3][2][1] = ['register', 0, 4]

    def retarget(row):
        row[3][-1][2][0][1] = 0x694edc       # reaches the signature read with EAX = 0

    lfanew = int.from_bytes(e['image'][0x3c:0x40], 'little')
    first_row = ROW.search(e['table'])[0]
    yield 'PE signature byte changed', 'pe', patch(lfanew, b'X')
    yield 'PE32+ magic', 'pe', patch(lfanew + 24, b'\x0b\x02')
    yield 'COM directory made nonzero', 'table-rows', patch(lfanew + 24 + 96 + 112, b'\x01')
    yield 'directory count changed', 'table-rows', patch(lfanew + 24 + 92, b'\x0f')
    yield 'instruction displacement byte changed', 'bytes-ir', patch(0x694edc - BASE + 2, b'\x04')
    yield 'instruction width prefix changed', 'decode', patch(0x694ec8 - BASE, b'\x67')
    yield 'raw P-code displacement', 'bytes-ir', ir(0x694edc, disp)
    yield 'raw P-code load width', 'ir', ir(0x694ee8, width)
    yield 'raw P-code overwrites EAX', 'eax-provenance', ir(0x694ee8, clobber)
    yield 'path reaches read with another EAX', 'eax-provenance', ir(0x694ed5, retarget)
    yield 'unlisted header read elsewhere', 'header-reference-set', {'refs': {**e['refs'], 0x500000: [('direct', BASE, 2)]}}
    yield 'missing header read', 'header-reference-set', {'refs': {k: v for k, v in e['refs'].items() if k != 0x694f1d}}
    yield 'write to header page', 'header-write', {'refs': {**e['refs'], 0x694ec8: [('write', BASE, 2)]}}
    yield 'base pointer escapes in an initializer callee', 'base-escape-in-initializer', {
        'escapes': {**e['escapes'], 0x695763: 0x695763}}
    yield 'header page appears in mapped image', 'header-page-mapped', {'mapped': '    {0x400000, Rights::read, prefix(x)},'}
    yield 'foreign branch into guard', 'foreign-entry', {'into': [0x500000]}
    for i, (what, new) in enumerate({'value': '0x5a4cu}', 'va': '0x400002u', 'width': ' 4u,', 'site': '{0x694ec9u'}.items()):
        old = ('0x5a4du}', '0x400000u', ' 2u,', '{0x694ec8u')[i]
        yield f'table {what}', 'table-rows', text('table', first_row, swap(first_row, old, new))
    yield 'table row missing', 'table-rows', text('table', first_row, '')
    yield 'table row duplicated', 'table-rows', text('table', first_row, first_row + first_row)
    yield 'table extra PE32+ row', 'table-rows', text('table', first_row, first_row + '{0x694effu, 0x40018cu, 4u, 0x0u},')
    yield 'table accessor ignores pc', 'table-contract', text('table', 'observed, pc,', 'observed, 0x694ec8u,')
    yield 'table accessor narrows address', 'table-contract', text('table', 'std::uint64_t address', 'std::uint32_t address')
    yield 'lookup ignores address', 'view-contract', text('view', ' && f.va == address', '')
    yield 'lookup ignores width', 'view-contract', text('view', ' && f.width == width', '')
    yield 'lookup ignores site', 'view-contract', text('view', 'f.pc == pc && ', '')
    yield 'lookup accepts containing range', 'view-contract', text('view', 'f.va == address', 'f.va <= address')
    yield 'lookup narrows address', 'view-contract', text('view', 'std::uint64_t address', 'std::uint32_t address')
    yield 'mismatch falls back to RAM', 'access-contract', text(
        'access', 'throw Fault{Stop::memory, address_, GuestMemory::unmapped};', 'return Step::load(where, bytes);')
    yield 'mismatch returns zero', 'access-contract', text(
        'access', 'throw Fault{Stop::memory, address_, GuestMemory::unmapped};', 'return 0;')
    yield 'generator omits a site', 'generator-sites', text('generator', '0x694f12, ', '')
    yield 'generator adds PE32+ site', 'generator-sites', text('generator', 'frozenset({0x694ec8', 'frozenset({0x694eff, 0x694ec8')
    for va in sorted({0x694ec8, 0x694ed7, 0x694edc, 0x694ee8, 0x694f12, 0x694f1d}):
        yield f'{va:#x} uses ordinary Step', 'emitted-step', kernel(va, 'HeaderStep', 'Step')
    yield 'ordinary compare uses HeaderStep', 'emitted-step', kernel(0x694eff, 'Step', 'HeaderStep')
    yield 'emitted base register', 'emitted-effect', kernel(0x694edc, 's.reg(0,4)', 's.reg(4,4)')
    yield 'emitted base dropped', 'emitted-effect', kernel(0x694edc, 'add(s.reg(0,4),p0,32)', 'p0')
    yield 'emitted read width', 'emitted-effect', kernel(0x694ee8, 's.load(t0,2)', 's.load(t0,4)')
    yield 'emitted compare width', 'emitted-effect', kernel(0x694ec8, 'less(t0,p1,16)', 'less(t0,p1,32)')
    yield 'emitted operands swapped', 'emitted-effect', kernel(0x694f1d, 'less(t2,s.reg(4,4),32)', 'less(s.reg(4,4),t2,32)')
    yield 'emitted borrow formula', 'emitted-aux', kernel(0x694f12, '(t2-p1)', '(t2-t2)')
    yield 'emitted flag lost', 'emitted-effect', kernel(0x694f12, 's.set_flag(518,equal(t5,p2,32));\n    ', '')
    yield 'emitted retirement lost', 'emitted-order', kernel(0x694ed7, 's.retire();', '')
    yield 'emitted effect after retirement', 'emitted-order', kernel(0x694ed7, 's.retire();', 's.retire();\n    s.put(0,4,p0);')
    yield 'emitted extra statement', 'emitted-statement', kernel(0x694ed7, 's.retire();', 'm.regs.gpr.fill(0);\n    s.retire();')
    yield 'emitted length', 'emitted-length', kernel(0x694ed7, 'pc,5', 'pc,6')
    yield 'call-site displacement', 'emitted-effect', site(0x694edc, '0x400000u', '0x400004u')
    yield 'call-site compare immediate', 'emitted-effect', site(0x694ec8, '0x5a4du', '0x5a4eu')
    yield 'call-site PC of another header row', 'emitted-pc', site(0x694edc, 'm,0x694edc', 'm,0x694ee8')
    yield 'branch target changed', 'emitted-transfer', site(0x694ef5, '0x694f12', '0x694eff')
    yield 'branch polarity', 'emitted-effect', kernel(0x694ee6, 'bool_negate(s.flag(518))', 's.flag(518)')
    def kind(pc, new, line):
        va, size, n, _, _ = e['sites'][pc]
        return {'sites': {**e['sites'], pc: (va, size, n, new, line)}}
    yield 'guard read replaced by a service', 'emitted-kind', kind(0x694ec8, 'service', 'local_call(m,0x694ec8,Service::set_app);')
    yield 'guard read replaced by a stop', 'emitted-stop', kind(0x694ec8, 'stop', 'return stop(0x694ec8,"CMP","x"); // []')
    yield 'import call given another service', 'emitted-service', kind(
        0x694f2f, 'service', 'local_call(m,0x694f2f,Service::command_line);')
    yield 'import call given another PC', 'emitted-service', kind(0x694f2f, 'service', 'local_call(m,0x694f49,Service::set_app);')
    yield 'native instruction replaced by data load', 'emitted-kind', kind(0x694f6a, 'data', 'load_command_cell(m,0x694f6a);')
    yield 'HeaderStep operation reused elsewhere', 'foreign-header-step', {
        'uses': e['uses'] | {(INVOKE.search(e['sites'][0x694ed7][4])[1], 0x500000)}}


def lookup_probe(reads):
    """Model of the pinned VIEW predicate over a dense set of wrong inputs. No C++ is run."""
    rows = [(int(r['site'], 16), int(r['va'], 16), r['width'], int(r['value'], 16)) for r in reads]
    get = lambda pc, va, w: next((v for p, a, n, v in rows if (p, a, n) == (pc, va, w)), None)
    wrong = 0
    for pc, va, w, v in rows:
        need(get(pc, va, w) == v, 'probe')
        addresses = {(va + d) for d in range(-16, 17)} | {va + 2**32, va + 2**63, va - BASE, 0} | {a for _, a, _, _ in rows}
        for address in addresses:
            for width in (0, 1, 2, 3, 4, 8, w + 2**32):
                if (address, width) != (va, w):
                    need(get(pc, address, width) is None, 'probe', f'{pc:#x} {address:#x}/{width}')
                    wrong += 1
        for other in {p for p, *_ in rows} | {pc + 1, pc - 1, 0x694eff, 0x694f0a}:
            if other != pc:
                need(get(other, va, w) is None, 'probe', f'{other:#x} {va:#x}')
                wrong += 1
    return wrong


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--repo', type=Path, required=True)
    p.add_argument('--generated', type=Path, required=True)
    p.add_argument('--self-test', action='store_true')
    p.add_argument('--out', type=Path)
    a = p.parse_args()
    try:
        e = evidence(a.repo, a.generated)
        report = dict(ok=True, scope='static byte/P-code/C++ text agreement; nothing executed or compiled',
                      complete_generation=e['whole'], listing_instructions=e['count'], **check(e),
                      rejected_lookup_inputs=lookup_probe(check(e)['reads']),
                      initializer_bodies=sorted(map(hex, e['bodies'])), import_transfers_not_followed=list(map(hex, e['indirect'])),
                      image_base_escapes=[dict(site=hex(pc), form=form, owner=hex(e['escapes'][pc]))
                                          for pc, form in sorted(e['plain'].items())])
        report['inputs_sha256'] = {name: hashlib.sha256((a.repo / name).read_bytes()).hexdigest() for name in (
            'tools/lift/whole/generate.py', 'tools/lift/whole/header_access.hpp', 'tools/lift/whole/header_field_view.hpp',
            'tools/lift/whole/image_headers.py', 'tools/lift/whole/services.tsv', 'tools/lift/integer/emit.py', 'tools/lift/integer/machine.hpp')}
    except Bad as why:
        report = dict(ok=False, error=str(why))
    if report['ok'] and a.self_test:
        failures, n = [], 0
        for name, code, change in controls(e):
            n += 1
            try:
                check({**e, **change})
                got = 'ACCEPTED'
            except Bad as why:
                got = why.code
            if got != code:
                failures.append(f'{name}: expected {code}, got {got}')
        report.update(ok=not failures, hostile_controls=n, control_failures=failures)
    text = json.dumps(report, indent=2) + '\n'
    if a.out:
        a.out.write_text(text, 'ascii', newline='\n')
    print(text, end='')
    return 0 if report['ok'] else 1


if __name__ == '__main__':
    sys.exit(main())
