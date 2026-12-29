"""Match unprefixed IA-32 FCOM/FUCOM families, including complete flag and stack effects."""
from dataclasses import dataclass

import scalar_shape as scalar
import x87_shapes as ir
from emit import TEXT, Refuse, require


# Only witnessed, documented forms. No non-pop FUCOMI in the approved listing.
# The two-pop encodings fix both operands to ST(0), ST(1).
_REGISTER = {(0xd8, 0xd0): 'FCOM', (0xd8, 0xd8): 'FCOMP',
             (0xdd, 0xe0): 'FUCOM', (0xdd, 0xe8): 'FUCOMP',
             (0xdb, 0xf0): 'FCOMI', (0xdf, 0xf0): 'FCOMIP',
             (0xdf, 0xe8): 'FUCOMIP'}
_DOUBLE = {b'\xde\xd9': 'FCOMPP', b'\xda\xe9': 'FUCOMPP'}
_MEMORY = {2: 'FCOM', 3: 'FCOMP'}
_WIDTH = {0xd8: 4, 0xdc: 8}
FORMS = frozenset((*_REGISTER.values(), *_DOUBLE.values()))

_C0, _C1, _C2, _C3 = (('register', n, 1) for n in range(0x1090, 0x1094))
_FSW = ('register', 0x10a2, 2)
_CF, _PF, _AF, _ZF, _SF, _OF = (('register', n, 1) for n in (512, 514, 516, 518, 519, 523))
_ZERO = ('const', 0, 1)


@dataclass(frozen=True)
class Comparison:
    src: int | ir.Address     # ST(i) before any pops, or guest memory; lhs is always ST(0)
    width: int                # memory bytes, 0 for ST(i)
    pops: int
    quiet: bool               # FUCOM family
    flags: bool               # integer flags rather than x87 C0/C2/C3
    fip_op: int | None        # FUCOM alone omits this in the listing
    calc_op: int              # first FLOAT_NAN
    convert_op: int | None
    memory_op: int | None     # inline RAM: same ordinal as the conversion


def _conditions(cur, rhs, flags):
    if not flags:
        cur.eat('COPY', _C1, _ZERO)
    calc = cur.i
    left = cur.temp('FLOAT_NAN', 1, ir.ST[0])
    right = cur.temp('FLOAT_NAN', 1, rhs)
    unordered = _PF if flags else _C2
    cur.eat('BOOL_OR', unordered, left, right)
    # The two signatures even order their equal/less tests differently.
    tests = (('FLOAT_EQUAL', _ZF), ('FLOAT_LESS', _CF)) if flags else (
        ('FLOAT_LESS', _C0), ('FLOAT_EQUAL', _C3))
    for opcode, dest in tests:
        value = cur.temp(opcode, 1, ir.ST[0], rhs)
        cur.eat('INT_OR', dest, unordered, value)
    if flags:
        for flag in (_OF, _AF, _SF):
            cur.eat('COPY', flag, _ZERO)
        cur.eat('INT_AND', _FSW, _FSW, ('const', 0xfdff, 2))
        cur.eat('COPY', _C1, _ZERO)
    else:
        # Verify the listing's entire pack. The host updates the architectural
        # condition bits, not a replacement FSW that would discard TOP/exceptions.
        packed = None
        for cc, shift in ((_C0, 8), (_C1, 9), (_C2, 10), (_C3, 14)):
            wide = cur.temp('INT_ZEXT', 2, cc)
            bit = cur.temp('INT_LEFT', 2, wide, ir.imm(shift))
            if packed is None:
                packed = bit
            elif cc == _C3:
                cur.eat('INT_OR', _FSW, packed, bit)
            else:
                packed = cur.temp('INT_OR', 2, packed, bit)
    return calc


def decode(row, encoding, widths):
    """Require the exact instruction bytes, typed indexed record and selector slice."""
    require(ir.vector(row, 4), 'x87-compare:record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and 2 <= size <= 7
            and TEXT[0] <= va and va + size <= TEXT[1], 'x87-compare:extent')
    require(type(encoding) is bytes and len(encoding) == size and type(widths) is bytes,
            'x87-compare:evidence')
    opcode, modrm = encoding[0], encoding[1]
    if modrm >= 0xc0:
        width = 0
        name = _DOUBLE.get(encoding) or _REGISTER.get((opcode, modrm & 0xf8))
    else:
        width = _WIDTH.get(opcode)
        require(width is not None, 'x87-compare:memory')
        name = _MEMORY.get((modrm >> 3) & 7)
    require(name is not None and type(form) is str and form == name, 'x87-compare:encoding')
    flags = 'I' in name
    pops = 2 if encoding in _DOUBLE else int(name.endswith('P'))
    fip = convert = memory = None
    try:
        cur = ir._Cursor(ops, widths, node_widths=(1, 2, 4, 8, 10), max_ops=34)
        _, src, pointer = scalar.operands(encoding, 1, cur)
        if name != 'FUCOM':
            fip = cur.i
            cur.eat('COPY', ir.FIP, ir.imm(va))
        if width:
            memory = cur.i
            if src.absolute:
                require(src.disp + width <= ir.U32 + 1, 'x87-compare:absolute-wrap')
                raw = ('ram', src.disp, width)
            else:
                raw = cur.temp('LOAD', width, ir.imm(ir.RAM_ID), pointer)
            convert = cur.i
            rhs = cur.temp('FLOAT2FLOAT', 10, raw)
        else:
            rhs = ir.ST[src]
        calc = _conditions(cur, rhs, flags)
        for _ in range(pops):
            for lane in range(7):
                cur.eat('COPY', ir.ST[lane], ir.ST[lane + 1])
        require(cur.i == len(cur.ops), 'x87-compare:trailing-effects')
    except ir.Rejected as error:
        raise Refuse('x87-compare:' + str(error)) from error
    return Comparison(src, width, pops, name.startswith('FU'), flags, fip, calc, convert, memory)


def lower(row, encoding, widths):
    """Operations.intern supplies Step. Do not publish integer flags if the host refused."""
    plan = decode(row, encoding, widths)
    fip = 'Site::whole_instruction' if plan.fip_op is None else str(plan.fip_op)
    where = f'Insn{{pc,{len(encoding)}}},{fip},{plan.calc_op}'
    body = []
    if plan.width:
        call = (f'compare_mem({where},{plan.convert_op},{plan.memory_op},{scalar.address(plan.src)},'
                f'{plan.width},{str(bool(plan.pops)).lower()})')
    else:
        if plan.flags:
            body.append('u8 flags{};')
        out = '&flags' if plan.flags else 'nullptr'
        call = f'compare({where},{plan.src},{plan.pops},{str(plan.quiet).lower()},{out})'
    body += [f'const Status status=m.x87.with_memory(m.ram).{call};',
             'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};']
    if plan.flags:
        for flag, bit in ((_CF, 0), (_PF, 2), (_ZF, 6)):
            body.append(f's.set_flag({flag[1]},(flags>>{bit})&1u);')
        for flag in (_OF, _AF, _SF):
            body.append(f's.set_flag({flag[1]},0);')
    body.append('s.retire();')
    return body
