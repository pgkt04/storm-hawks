"""Static W3 x87 -> W2 primitive-plan adapter. No guest state is executed or mutated.

Pass a decoded Listing.instructions record (not a mnemonic or W4 site row).
Only the literal shapes below are certified. A plan is conditional on CheckedHost;
it is neither a runtime grant nor evidence of the guest's input state.
"""
from dataclasses import dataclass


RAM_ID = 417  # W3 windows x86:LE:32:default; Listing reconstructs the ID and width
U32_MAX = (1 << 32) - 1
PAGE_SIZE = 4096
READ, WRITE, READ_WRITE = 1, 2, 3
F32_BYTES, F80_BYTES = 4, 10
ST_COUNT, ST_BASE, ST_STRIDE = 8, 0x1100, 0x10
GPR_OFFSETS = frozenset(range(0, 32, 4))
FIP = ('register', 0x10ac, 4)
RAM = ('const', RAM_ID, 4)
ST = tuple(('register', ST_BASE + i * ST_STRIDE, F80_BYTES) for i in range(ST_COUNT))
FORMS = frozenset(('FLD', 'FLDZ', 'FLD1', 'FST', 'FSTP', 'FADDP', 'FMUL'))
F32_ONE = 0x3f800000
ESP, EBP = 0x10, 0x14
CONST_PUSH = {'FLDZ': (0, 0), 'FLD1': (1, F32_ONE)}  # literal integer -> exact binary32 encoding
EXCEPTIONS, PRECISION_MASK = 0x003f, 0x0020
SUMMARY_BUSY, STACK_FAULT, INVALID_OP = 0x8080, 0x0040, 0x0001
ROUNDING, PRECISION, PC_RESERVED, PC_FULL = 0x0c00, 0x0300, 0x0100, 0x0300


class Rejected(ValueError):
    """No plan for this record/context; never fall back to another form."""


def require(ok, why):
    if not ok:
        raise Rejected(why)


def uint(v, bits):
    return type(v) is int and 0 <= v < (1 << bits)


def vector(v, length):
    return isinstance(v, (tuple, list)) and len(v) == length


def const(v):
    return ('const', v, 4)


def op(code, out, *inputs):
    return (code, out, inputs)


def copy(out, src):
    return op('COPY', out, src)


PUSH_MOVES = tuple(copy(ST[i], ST[i-1]) for i in range(7, 0, -1))
POP_MOVES = tuple(copy(ST[i], ST[i+1]) for i in range(7))


def node(n):
    require(vector(n, 3), 'invalid varnode')
    space, offset, width = n
    require(type(space) is str and space in ('const', 'register', 'unique', 'ram') and
            uint(offset, 32) and type(width) is int and width in (1, 2, 4, 8, 10, 16),
            'invalid varnode space, offset or width')
    require(space != 'const' or offset < 1 << (8 * width), 'oversized constant')
    return space, offset, width


def parse(raw):
    require(vector(raw, 4), 'invalid W3 record')
    va, size, name, ops = raw
    require(uint(va, 32) and type(size) is int and 1 <= size <= 15 and
            va + size <= U32_MAX + 1, 'invalid instruction extent')
    require(type(name) is str and name in FORMS, f'no W2 recipe: {name}')
    require(isinstance(ops, (tuple, list)) and 1 <= len(ops) <= 16, 'invalid operation count')
    parsed = []
    for raw_op in ops:
        require(vector(raw_op, 3), 'invalid operation')
        code, out, ins = raw_op
        require(type(code) is str and isinstance(ins, (list, tuple)) and len(ins) <= 3,
                'invalid opcode/inputs')
        parsed.append((code, node(out) if out is not None else None, tuple(node(v) for v in ins)))
    return va, size, name, tuple(parsed)


@dataclass(frozen=True)
class Memory:
    access: int
    base_register: int | None  # register-space GPR offset; None = absolute guest address
    addend: int               # u32 displacement or absolute guest address
    source_op: int            # raw W3 op index, including for an inline RAM operand
    width: int = F32_BYTES


@dataclass(frozen=True)
class Plan:
    va: int
    size: int
    source_form: str
    backend_form: str
    delta: int
    st_read: int              # pre-instruction LOGICAL operand mask; not occupancy
    memory: Memory | None
    literal_f32: int | None
    ops: tuple                # backend op tuples, source positions in origins
    origins: tuple            # None denotes an added *infallible* stack copy

    def w2_record(self):
        """Input for lift_emit.Instruction(raw,names); keep origins for diagnostics."""
        def serial(n):
            return None if n is None else [n[0], hex(n[1]), n[2]]

        ops = []
        for code, out, ins in self.ops:
            item = {'op': code, 'out': serial(out), 'inputs': [serial(n) for n in ins]}
            if code in ('LOAD', 'STORE'):
                item['space'] = 'ram'
            ops.append(item)
        return {'va': hex(self.va), 'bytes': self.size, 'mnemonic': self.backend_form, 'ops': ops}


class Cursor:
    def __init__(self, seq):
        self.seq = seq
        self.pos = 0
        self.uniques = []

    def peek(self):
        require(self.pos < len(self.seq), 'missing operation')
        return self.seq[self.pos]

    def expect(self, value, why):
        require(self.peek() == value, why)
        self.pos += 1

    def temp(self, n, width):
        require(n is not None and n[0] == 'unique' and n[2] == width and
                n[1] + width <= U32_MAX + 1, 'invalid temporary')
        require(all(n[1] >= v[1]+v[2] or v[1] >= n[1]+width for v in self.uniques),
                'overlapping temporaries')
        self.uniques.append(n)
        return n

    def moves(self, seq):
        for move in seq:
            self.expect(move, 'incorrect ST copy order, source, destination or width')


def gpr(n):
    return n is not None and n[0] == 'register' and n[1] in GPR_OFFSETS and n[2] == 4


def adapt(record, *, ram_id):
    """Prove the complete instruction, including FIP, source widths and RAM space."""
    require(type(ram_id) is int and ram_id == RAM_ID, 'wrong W3 RAM ID')
    va, size, name, seq = parse(record)
    cur = Cursor(seq)
    addr = base = None
    disp = 0
    if cur.peek()[0] == 'INT_ADD':
        code, dest, ins = cur.peek()
        require(len(ins) == 2, 'EA input count')
        reg, imm = ins if gpr(ins[0]) else ins[::-1]
        require(gpr(reg) and imm[0] == 'const' and imm[2] == 4, 'EA is not GPR32 + disp32')
        addr = cur.temp(dest, 4)
        base, disp = reg[1], imm[1]
        cur.pos += 1
    cur.expect(copy(FIP, const(va)), 'missing exact instruction-pointer write')
    ops, origins = seq, tuple(range(len(seq)))
    memory = literal = None
    backend = name

    def address(n):
        if addr is not None:
            require(n == addr, 'wrong effective address temporary')
            return base, disp
        require(gpr(n), 'unsupported address; expected plain GPR32')
        return n[1], 0

    if name in CONST_PUSH:
        require(addr is None and size == 2, 'unexpected literal push extent or EA')
        integer, literal = CONST_PUSH[name]
        tmp = cur.temp(cur.peek()[1], F80_BYTES)
        cur.expect(op('INT2FLOAT', tmp, const(integer)), 'not the exact literal conversion')
        cur.moves(PUSH_MOVES)
        cur.expect(copy(ST[0], tmp), 'wrong pushed literal')
        # Only the exact 0 and 1 have this adapter. Both are exact for every RC/PC.
        # W2 expects its ordinary FLD rotation through old ST7 followed by a widen.
        # Using the dead literal temporary for that rotation adds no architectural read.
        backend, delta, mask = 'FLD', 1, 0
        ops = (seq[0], copy(tmp, ST[7]), *PUSH_MOVES, copy(ST[0], tmp),
               op('FLOAT2FLOAT', ST[0], const(literal)))
        origins = (0, None, *range(2, 9), None, 1)
    elif name in ('FLD', 'FMUL'):
        if name == 'FLD':
            hold = cur.temp(cur.peek()[1], F80_BYTES)
            cur.expect(copy(hold, ST[7]), 'missing ST7 rotation save')
            cur.moves(PUSH_MOVES)
            cur.expect(copy(ST[0], hold), 'broken ST7 rotation')
        elif cur.peek()[0] == 'FLOAT_MULT':
            raise Rejected('register FMUL lacks W2 CheckedHost widen effect')
        read_at = cur.pos
        code, out, ins = cur.peek()
        if code == 'LOAD':
            require(out is not None and out[2] == F32_BYTES, 'no W2 widening from non-m32')
            require(len(ins) == 2 and ins[0] == RAM, 'LOAD RAM ID or selector width')
            source = cur.temp(out, F32_BYTES)
            b, d = address(ins[1])
            cur.pos += 1
            widen_in = source
        else:
            require(code == 'FLOAT2FLOAT' and len(ins) == 1 and ins[0][0] == 'ram' and
                    addr is None, 'not a single explicit LOAD or inline RAM widen')
            require(ins[0][2] == F32_BYTES, 'no W2 widening from non-m32')
            b, d = None, ins[0][1]
            require(d <= U32_MAX + 1 - F32_BYTES, 'absolute read wraps guest RAM')
            # A W3 inline ram operand is a memory read, never a literal. Give W2
            # one checked LOAD; choose a unique outside every referenced raw range.
            end = max((v[1] + v[2] for _, dest, inputs in seq for v in (*inputs, dest)
                       if v is not None and v[0] == 'unique'), default=0)
            source = cur.temp(('unique', end, F32_BYTES), F32_BYTES)
            widen_in = ins[0]
        memory = Memory(READ, b, d, read_at)
        result = ST[0] if name == 'FLD' else cur.temp(cur.peek()[1], F80_BYTES)
        cur.expect(op('FLOAT2FLOAT', result, widen_in), 'wrong widen source/destination')
        if code != 'LOAD':
            ops = (*seq[:read_at], op('LOAD', source, RAM, const(d)),
                   op('FLOAT2FLOAT', result, source), *seq[read_at+1:])
            origins = (*range(read_at), read_at, read_at, *range(read_at+1, len(seq)))
        if name == 'FMUL':
            cur.expect(op('FLOAT_MULT', ST[0], ST[0], result), 'not ST0 times widened m32')
        delta, mask = (1, 0) if name == 'FLD' else (0, 1)
    elif name in ('FST', 'FSTP'):
        code, out, ins = cur.peek()
        require(code != 'COPY', 'register store has no W2 memory-write/tag contract')
        require(code == 'FLOAT2FLOAT' and out is not None and out[2] == F32_BYTES,
                'no W2 narrowing to non-m32')
        value = cur.temp(out, F32_BYTES)
        cur.expect(op('FLOAT2FLOAT', value, ST[0]), 'must narrow pre-instruction ST0')
        code, dest, ins = cur.peek()
        require(code == 'STORE' and dest is None and len(ins) == 3 and ins[0] == RAM and
                ins[2] == value, 'STORE RAM ID, width or value mismatch')
        b, d = address(ins[1])
        memory = Memory(WRITE, b, d, cur.pos)
        cur.pos += 1
        if name == 'FSTP':
            cur.moves(POP_MOVES)
        delta, mask = (-1 if name == 'FSTP' else 0), 1
    else:  # FADDP: admit the observed ST1 = ST0 + ST1 followed by a full pop only.
        require(name == 'FADDP' and addr is None and size == 2, 'unexpected arithmetic form')
        cur.expect(op('FLOAT_ADD', ST[1], ST[0], ST[1]), 'not FADDP ST1, ST0')
        cur.moves(POP_MOVES)
        delta, mask = -1, 3
    require(cur.pos == len(seq), 'trailing effects')
    if memory is not None:
        # Only ordinary unprefixed ModRM addressing. ESP requires a SIB;
        # [EBP] needs an encoded zero displacement. No inferred prefix bytes.
        if memory.base_register is None:
            lengths = (6,)  # opcode, ModRM, disp32
        else:
            head = 2 + (memory.base_register == ESP)
            if addr is None:
                lengths = (head + (memory.base_register == EBP),)
            else:
                signed8 = disp < 0x80 or disp >= 0xffffff80
                lengths = (head + 1, head + 4) if signed8 else (head + 4,)
        require(size in lengths, 'instruction extent incompatible with memory form')
    return Plan(va, size, name, backend, delta, mask, memory, literal, ops, origins)


def check_shape(plan, delta, st_read):
    """Reject a caller-supplied mask even if FpStack alone could represent it."""
    require(type(delta) is int and uint(st_read, 8) and
            (delta, st_read) == (plan.delta, plan.st_read), 'declared stack shape differs')


def check_control(cw):
    require(uint(cw, 16) and (cw & 0xf0c0) == 0x0040 and (cw & PRECISION) != PC_RESERVED,
            'invalid control word')


def check_context(plan, *, cw, sw, top, occupied):
    """Validate an explicit idle snapshot (physical abridged tags), no new state."""
    check_control(cw)
    require(uint(sw, 16), 'invalid status width')
    pending = sw & ~cw & EXCEPTIONS
    require((not (sw & STACK_FAULT) or (sw & INVALID_OP)) and
            (sw & SUMMARY_BUSY) == (SUMMARY_BUSY if pending else 0), 'invalid status word')
    require(not pending, 'pending unmasked exception')
    require(uint(top, 3) and top == (sw >> 11 & 7) and uint(occupied, 8),
            'invalid physical TOP/tags or status TOP mismatch')
    logical = ((occupied >> top) | (occupied << (ST_COUNT - top))) & 0xff
    require(not (plan.st_read & ~logical), 'empty stack operand')
    require(plan.delta != 1 or not (logical & 0x80), 'push into occupied ST7')
    if plan.source_form in ('FST', 'FSTP', 'FADDP', 'FMUL'):
        require(not (cw & ROUNDING), 'W2 result backend requires nearest-even')
    if plan.source_form in ('FADDP', 'FMUL'):
        require((cw & PRECISION) == PC_FULL, 'W2 arithmetic requires full precision')


def check_memory(plan, *, gprs, pages):
    """Return checked effective address or None. Pages are BASE -> GuestMemory::Rights.

    GPR+displacement is x86 u32 addition; a *transfer* may not wrap. Mapped
    guest pages on both sides of an unaligned word must independently permit it.
    """
    mem = plan.memory
    if mem is None:
        return None
    addr = mem.addend
    if mem.base_register is not None:
        r = gprs.get(mem.base_register)
        require(uint(r, 32), 'absent or invalid GPR32')
        addr = (r + addr) & U32_MAX
    start = addr & -PAGE_SIZE
    last = (addr + mem.width - 1) & -PAGE_SIZE
    for base in range(start, last + PAGE_SIZE, PAGE_SIZE):
        require(base <= U32_MAX, 'word crosses end of guest RAM')
        require(base in pages, f'unmapped guest page at {base:#x}')
        rights = pages[base]
        require(type(rights) is int and rights in (READ, WRITE, READ_WRITE), 'invalid page rights')
        require(rights & mem.access, f'guest permission denied at {base:#x}')
    return addr


def check_widen(bits):
    """CheckedHost::qualify_widen admits signed zero or a normal binary32."""
    require(uint(bits, 32), 'invalid binary32 bits')
    mag = bits & 0x7fffffff
    require(mag == 0 or 0 < mag >> 23 < 255, 'subnormal or nonfinite widen operand')


def check_narrow(bits, *, cw):
    """Classify a packed F80 bit pattern, without computing the stored value.

    Requires a control word already accepted by check_context, like a W2
    conversion inside an open transaction. Magnitude bits alone determine
    tiny-before, overflow and inexactness in the permitted normal range.
    """
    check_control(cw)
    require(not (cw & ROUNDING), 'non-nearest narrow')
    require(uint(bits, 80), 'invalid binary80 bits')
    exp, sig = (bits >> 64) & 0x7fff, bits & ((1 << 64) - 1)
    require((exp != 0) == bool(sig >> 63), 'noncanonical narrow operand')
    require(exp != 0x7fff, 'nonfinite narrow operand')
    if exp == 0 and sig == 0:
        return
    e = exp - 16383
    require(e >= -126, 'tiny-before narrow operand')
    # Halfway above max finite rounds to infinity (even). 40 low bits discarded.
    overflow_tie = (0xffffff << 40) + (1 << 39)
    require(e < 127 or (e == 127 and sig < overflow_tie), 'narrow overflow')
    require(not (sig & ((1 << 40) - 1)) or (cw & PRECISION_MASK),
            'unmasked inexact narrow')
