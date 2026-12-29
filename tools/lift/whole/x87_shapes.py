"""Static x86/32 x87 candidate recognition. No instruction is retired by this module.

Validate a Listing.instructions() tuple plus its exact bytes; for a compressed
record pass its exact selector_widths slice instead. No assembly text is trusted.
"""
from dataclasses import dataclass
from typing import ClassVar


class Rejected(ValueError):
    pass


def need(condition, reason):
    if not condition:
        raise Rejected(reason)


def uint(n, bits):
    return type(n) is int and 0 <= n < 1 << bits


def vector(v, length):
    return type(v) in (list, tuple) and len(v) == length


U32 = (1 << 32) - 1
RAM_ID = 417
FIP = ('register', 0x10ac, 4)
ST = tuple(('register', 0x1100 + 16 * i, 10) for i in range(8))


def imm(n):
    return ('const', n, 4)


@dataclass(frozen=True)
class Address:
    base: int | None       # byte offsets into Ghidra's GPR file, not register IDs
    index: int | None
    scale: int
    disp: int              # sign-extended to u32 or absolute address

    @property
    def absolute(self):
        return self.base is None and self.index is None


@dataclass(frozen=True)
class Candidate:
    va: int
    size: int
    form: str              # literal or <mnemonic>_m<bits>
    width: int             # bytes transferred; 0 for a literal
    ea: Address | None
    fip_op: int
    convert_op: int
    memory_op: int | None  # inline RAM: same position as the conversion
    implemented: ClassVar[bool] = False   # A structural candidate is not a host/retirement receipt.

    @property
    def delta(self):
        if self.form.startswith('fst_'):
            return 0
        return -1 if self.form.startswith('fstp_') else 1

    @property
    def st_read(self):
        return int(self.delta <= 0)  # logical pre-TOP; shifts are not numeric reads


def _decode(data):
    if data in (b'\xd9\xee', b'\xd9\xe8'):
        return ('FLDZ' if data[1] == 0xee else 'FLD1'), 0, None, False, False
    need(len(data) >= 2, 'missing opcode/ModR/M')
    opcode, modrm = data[0], data[1]
    mod, group, rm = modrm >> 6, (modrm >> 3) & 7, modrm & 7
    need(mod != 3, 'not x87 memory')
    if opcode in (0xd9, 0xdd) and group in (0, 2, 3):
        name = 'FLD' if group == 0 else ('FST' if group == 2 else 'FSTP')
        width = 4 if opcode == 0xd9 else 8
    elif (opcode, group) in ((0xdf, 0), (0xdb, 0), (0xdf, 5)):
        name = 'FILD'
        width = 4 if opcode == 0xdb else (2 if group == 0 else 8)
    else:
        raise Rejected('unsupported x87 memory encoding')
    sib = rm == 4
    pos, base, index, scale = 2, rm, None, 1
    if sib:
        need(len(data) > pos, 'missing SIB')
        s = data[pos]
        pos += 1
        base = s & 7
        raw_index = (s >> 3) & 7
        if raw_index != 4:
            index, scale = 4 * raw_index, 1 << (s >> 6)
        else:
            need(s >> 6 == 0, 'ignored scale bits in SIB')
    no_base = mod == 0 and base == 5
    n = 4 if no_base or mod == 2 else mod   # mod=0: no disp; mod=1: disp8
    need(len(data) == pos + n, 'wrong addressing extent')
    disp = int.from_bytes(data[pos:], 'little', signed=True) & U32
    ea = Address(None if no_base else base * 4, index, scale, disp)
    need(not ea.absolute or disp + width <= U32 + 1, 'absolute transfer wraps')
    return name, width, ea, sib, n != 0


def _node(n, widths=(4, 8, 10)):
    need(vector(n, 3), 'malformed varnode')
    s, off, w = n
    need(type(s) is str and s in ('register', 'unique', 'const', 'ram') and
         uint(off, 32) and type(w) is int and w in widths, 'invalid varnode')
    need(s == 'const' or off + w <= U32 + 1, 'varnode extent wraps')
    return (s, off, w)


class _Cursor:
    def __init__(self, ops, widths, *, node_widths=(4, 8, 10), max_ops=16):
        # The comparison family can include two complete logical stack shifts.
        need(type(ops) in (list, tuple) and 1 <= len(ops) <= max_ops <= 34, 'wrong operation count')
        need(widths is None or type(widths) is bytes, 'selector widths must be the sidecar byte slice')
        self.ops, self.temps, self.i = [], [], 0
        count = 0
        for item in ops:
            need(vector(item, 3), 'malformed operation')
            code, out, inputs = item
            need(type(code) is str and type(inputs) in (list, tuple) and 1 <= len(inputs) <= 3,
                 'malformed operation operands')
            if widths is not None and code in ('LOAD', 'STORE'):
                need(vector(inputs[0], 3) and inputs[0][0:2] in (['space', 'ram'], ('space', 'ram'))
                     and type(inputs[0][2]) is int and inputs[0][2] == 0
                     and count < len(widths) and widths[count] == 4, 'incorrect compressed RAM selector or sidecar')
                inputs = (imm(RAM_ID), *inputs[1:])
                count += 1
            self.ops.append((code, None if out is None else _node(out, node_widths),
                             tuple(_node(n, node_widths) for n in inputs)))
        need(widths is None or count == len(widths), 'unused selector width')

    def peek(self):
        need(self.i < len(self.ops), 'missing operation')
        return self.ops[self.i]

    def eat(self, code, out, *inputs):
        need(self.peek() == (code, out, inputs), f'op {self.i}: expected {code} with exact output and inputs')
        self.i += 1

    def temp(self, code, width, *inputs):
        out = self.peek()[1]
        need(out is not None and out[0] == 'unique' and out[2] == width, 'wrong temporary space/width')
        lo, hi = out[1], out[1] + width
        need(all(hi <= a or b <= lo for a, b in self.temps), 'reused or overlapping temporary')
        self.eat(code, out, *inputs)
        self.temps.append((lo, hi))
        return out

    def push_moves(self):
        for i in range(7, 0, -1):
            self.eat('COPY', ST[i], ST[i - 1])


def _pointer(cur, ea, sib, has_disp):
    if ea is None or ea.absolute:
        return None
    term = imm(ea.disp) if ea.base is None else ('register', ea.base, 4)
    if ea.base is not None and has_disp:
        args = (imm(ea.disp), term) if sib else (term, imm(ea.disp))
        # A zero displacement can disappear; do not confuse the following
        # base+index ADD for the optional base+zero ADD.
        if ea.disp != 0 or cur.peek()[2] == args:
            term = cur.temp('INT_ADD', 4, *args)
    if ea.index is not None:
        index = ('register', ea.index, 4)
        if ea.scale != 1 or cur.peek()[0] == 'INT_MULT':
            index = cur.temp('INT_MULT', 4, index, imm(ea.scale))
        if ea.base is None and ea.disp == 0 and cur.peek()[0] != 'INT_ADD':
            return index  # index-only SIB with omitted +0
        term = cur.temp('INT_ADD', 4, term, index)
    return term


def validate(record, encoding, *, ram_id, selector_widths=None):
    """Return an immutable structural candidate. Missing bytes/widths are not inferred."""
    need(type(ram_id) is int and ram_id == RAM_ID, 'wrong RAM space ID')
    need(vector(record, 4), 'invalid record')
    va, size, mnemonic, ops = record
    need(uint(va, 32) and type(size) is int and 2 <= size <= 15 and va + size <= U32 + 1,
         'invalid instruction extent')
    need(type(encoding) is bytes and len(encoding) == size, 'missing exact instruction bytes')
    name, width, ea, sib, has_disp = _decode(encoding)
    need(type(mnemonic) is str and mnemonic == name, 'mnemonic/encoding mismatch')
    if name in ('FST', 'FILD'):
        need(type(selector_widths) is bytes, 'missing exact selector-width slice')
    cur = (_Cursor(ops, selector_widths, node_widths=(2, 4, 8, 10)) if width == 2
           else _Cursor(ops, selector_widths))
    pointer = _pointer(cur, ea, sib, has_disp)
    fip = cur.i
    cur.eat('COPY', FIP, imm(va))
    mem = None
    if ea is None:
        cvt = cur.i
        literal = cur.temp('INT2FLOAT', 10, imm(int(name == 'FLD1')))
        cur.push_moves()
        cur.eat('COPY', ST[0], literal)
    elif name in ('FLD', 'FILD'):
        old7 = cur.temp('COPY', 10, ST[7])
        cur.push_moves()
        cur.eat('COPY', ST[0], old7)
        mem = cur.i
        src = ('ram', ea.disp, width) if ea.absolute else cur.temp('LOAD', width, imm(ram_id), pointer)
        cvt = cur.i
        cur.eat('INT2FLOAT' if name == 'FILD' else 'FLOAT2FLOAT', ST[0], src)
    else:
        cvt = cur.i
        if ea.absolute:
            mem = cvt
            cur.eat('FLOAT2FLOAT', ('ram', ea.disp, width), ST[0])
        else:
            value = cur.temp('FLOAT2FLOAT', width, ST[0])
            mem = cur.i
            cur.eat('STORE', None, imm(ram_id), pointer, value)
        if name == 'FSTP':
            for i in range(7):
                cur.eat('COPY', ST[i], ST[i + 1])
    need(cur.i == len(cur.ops), 'trailing effects')
    form = name.lower() if ea is None else f'{name.lower()}_m{width * 8}'
    return Candidate(va, size, form, width, ea, fip, cvt, mem)


def check_address(plan, *, gprs, pages):
    """Pure preflight, not a memory operation. Pages are base -> R=1, W=2 or RW=3."""
    ea = plan.ea
    if ea is None:
        return None
    address = ea.disp
    for offset, scale in ((ea.base, 1), (ea.index, ea.scale)):
        if offset is not None:
            value = gprs.get(offset)
            need(uint(value, 32), 'missing GPR32')
            address += value * scale
    address &= U32
    end = address + plan.width - 1
    need(end <= U32, 'transfer wraps')
    access = 1 if plan.delta > 0 else 2
    for page in range(address & ~4095, (end & ~4095) + 1, 4096):
        rights = pages.get(page)
        need(type(rights) is int and rights in (1, 2, 3) and rights & access, 'guest page denies transfer')
    return address


@dataclass(frozen=True)
class StackImage:
    top: int
    occupied: int    # physical abridged tag byte
    fsw: int
    lanes: tuple     # 8 exact 10-byte strings, LOGICAL ST(i), including empty lanes


def _lanes(values):
    need(vector(values, 8) and all(type(v) is bytes and len(v) == 10 for v in values), 'wrong ST lane image')


def _image(img):
    need(isinstance(img, StackImage) and uint(img.top, 3) and uint(img.occupied, 8)
         and uint(img.fsw, 16) and (img.fsw >> 11 & 7) == img.top, 'invalid TOP/FSW/abridged tags')
    _lanes(img.lanes)


def check_before(plan, before):
    _image(before)
    if plan.delta > 0:
        need(not (before.occupied & 1 << ((before.top - 1) & 7)), 'push into occupied physical lane')
    else:
        need(before.occupied & 1 << before.top, 'read from empty physical lane')


def _push_value(plan, source_bits):
    """Independent lane witness for literals, signed integers and zero/finite normal reals."""
    if plan.width == 0:
        need(source_bits is None, 'literal has no RAM operand')
        source_bits = 0 if plan.form == 'fldz' else 0x3f800000
        w = 4
    else:
        w = plan.width
        need(uint(source_bits, 8 * w), 'missing source bits of exact input width')
    if plan.form.startswith('fild_'):
        # Exact integer magnitudes up to 2^63 fit the explicit 64-bit F80 significand.
        sign = source_bits >> (8 * w - 1)
        mag = (1 << (8 * w)) - source_bits if sign else source_bits
        k = mag.bit_length()
        sig = mag << (64 - k)
        se = (sign << 15) | (16382 + k if k else 0)
        return sig.to_bytes(8, 'little') + se.to_bytes(2, 'little')
    frac_bits, exp_bits, bias = (23, 8, 127) if w == 4 else (52, 11, 1023)
    exp_mask = (1 << exp_bits) - 1
    exp = (source_bits >> frac_bits) & exp_mask
    frac = source_bits & ((1 << frac_bits) - 1)
    need(exp != exp_mask and (exp != 0 or frac == 0), 'nonfinite/subnormal load not qualified')
    sign = source_bits >> (8 * w - 1)
    exp80 = exp - bias + 16383 if exp else 0
    sig = (1 << 63) | (frac << (63 - frac_bits)) if exp else 0
    return sig.to_bytes(8, 'little') + (exp80 | sign << 15).to_bytes(2, 'little')


def check_transition(plan, before, after, *, source_bits=None, raw_lanes=None):
    """Validate successful stack shapes only, never produce machine state.

    raw_lanes, if supplied, is the image immediately after the raw COPYs, before
    FpStack commit repairs the empty tail on pop. after is the committed image.
    Does not certify numeric store results, exceptions, other FSW bits or RAM.
    """
    check_before(plan, before)
    _image(after)
    top = (before.top - plan.delta) & 7
    if plan.delta > 0:
        expected = (_push_value(plan, source_bits), *before.lanes[:7])
        raw = expected
        tags = before.occupied | (1 << top)
    else:
        need(source_bits is None, 'unexpected store input bits')
        if plan.delta < 0:
            expected = (*before.lanes[1:], before.lanes[0])
            raw = (*before.lanes[1:], before.lanes[7])
            tags = before.occupied & ~(1 << before.top)
        else:
            expected = raw = tuple(before.lanes)
            tags = before.occupied
    need((after.top, after.occupied) == (top, tags), 'wrong committed TOP/tags')
    need(tuple(after.lanes) == expected, 'wrong committed ST lane(s)')
    if raw_lanes is not None:
        _lanes(raw_lanes)
        need(tuple(raw_lanes) == raw, 'wrong pre-commit raw ST lane(s)')


def emit_candidate(record, encoding, *, ram_id, selector_widths=None):
    """Synthetic helper body only; no dispatcher or fallback.

    The enclosing helper returns pcode::Status. `host` is the transactional
    x87 host; `s.reg(offset,4)` reads only the current integer Step.
    """
    p = validate(record, encoding, ram_id=ram_id, selector_widths=selector_widths)
    rows = [f'constexpr pcode::Insn insn{{0x{p.va:08x}u, {p.size}u}};']
    args = ['insn', f'pcode::u16{{{p.fip_op}u}}', f'pcode::u16{{{p.convert_op}u}}']
    ea = p.ea
    if ea is not None:
        terms = [f'pcode::u32{{0x{ea.disp:08x}u}}']
        for off, k in ((ea.base, 1), (ea.index, ea.scale)):
            if off is not None:
                reg = f'static_cast<pcode::u32>(s.reg({off}u, 4u))'
                terms.append(reg if k == 1 else f'{reg} * pcode::u32{{{k}u}}')
        rows.append('const pcode::u32 ea = ' + ' + '.join(terms) + ';')
        args += [f'pcode::u16{{{p.memory_op}u}}', 'ea']
    rows.append(f'return host.{p.form}(' + ', '.join(args) + ');')
    return tuple(rows)
