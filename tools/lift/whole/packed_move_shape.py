"""Match unprefixed IA-32 MOVUPS memory and SHUFPS register transfers, bit for bit."""
from dataclasses import dataclass

from emit import TEXT, Refuse, require
import scalar_shape
from sse_lower import XMM_BASE, XMM_STRIDE
import x87_shapes as ir


FORMS = frozenset(('MOVUPS', 'SHUFPS'))


@dataclass(frozen=True, slots=True)
class Move:
    load: bool
    xmm: int
    address: ir.Address


@dataclass(frozen=True, slots=True)
class Shuffle:
    dst: int
    src: int
    control: int


def _u(offset, size=4):
    return ('unique', offset, size)


def _lane(reg, index):
    return ('register', XMM_BASE + XMM_STRIDE * reg + 4 * index, 4)


def _move(raw, ops, widths):
    require(raw[1] in (0x10, 0x11) and widths == b'\x04', 'packed:move-encoding')
    load = raw[1] == 0x10
    mod, xmm, rm = raw[2] >> 6, raw[2] >> 3 & 7, raw[2] & 7
    base = ('register', 4 * rm, 4)
    cur = ir._Cursor(ops, widths, node_widths=(4, 16), max_ops=7)
    if mod == 0:
        # Only bare base stores. Neither absolute disp32 nor a SIB is a base register.
        require(not load and rm not in (4, 5) and len(raw) == 3, 'packed:base')
        pointer, disp = base, 0
    else:
        sib = rm == 4
        require(mod == 1 and len(raw) == (5 if sib else 4) and
                (not sib or raw[3] == 0x24), 'packed:disp8')
        disp = int.from_bytes(raw[-1:], 'little', signed=True) & ir.U32
        pointer = _u(0x7600 if sib else 0x6600)
        args = (ir.imm(disp), base) if sib else (base, ir.imm(disp))
        cur.eat('INT_ADD', pointer, *args)
    value = _u(0xa600, 16)
    if load:
        cur.eat('LOAD', value, ir.imm(ir.RAM_ID), pointer)
        cur.eat('COPY', _u(0xdbf00, 16), value)
        for lane in range(4):
            cur.eat('COPY', _lane(xmm, lane), _u(0xdbf00 + 4 * lane))
    else:
        cur.eat('COPY', value, ('register', XMM_BASE + XMM_STRIDE * xmm, 16))
        cur.eat('STORE', None, ir.imm(ir.RAM_ID), pointer, value)
    require(cur.i == len(ops), 'packed:trailing-effects')
    return Move(load, xmm, ir.Address(base[1], None, 1, disp))


def _shuffle(raw, ops, widths):
    require(len(raw) == 4 and raw[1] == 0xc6 and raw[2] >= 0xc0 and not widths,
            'packed:shuffle-encoding')
    require(ir.vector(ops, 68), 'packed:shuffle-count')
    dst, src, control = raw[2] >> 3 & 7, raw[2] & 7, raw[3]
    # The listing snapshots r/m FIRST, then the old destination. Low outputs
    # select from the second snapshot; high outputs select from the first.
    right, left = 0x139d00, 0x13a100
    copies = ir._Cursor(ops[:8], widths, node_widths=(4,))
    for reg, bank in ((src, right), (dst, left)):
        for i in range(4):
            copies.eat('COPY', _u(bank + i * 0x100), _lane(reg, i))
    # Each output redefines the same scratch slots in a separate 15-op
    # selector. Check even the nonselected multiply inputs and every sum edge.
    for lane in range(4):
        start = 8 + lane * 15
        cur = ir._Cursor(ops[start:start + 15], widths, node_widths=(1, 4))
        selector = ('const', control >> (2 * lane) & 3, 1)
        bank = left if lane < 2 else right
        for i, slot in enumerate((0x125c00, 0x125f00, 0x126300, 0x126700)):
            test, mask, term = _u(slot, 1), _u(slot + 0x100), _u(slot + 0x200)
            cur.eat('INT_EQUAL', test, selector, ('const', i, 1))
            cur.eat('INT_ZEXT', mask, test)
            cur.eat('INT_MULT', term, mask, _u(bank + i * 0x100))
            if i == 0:
                total = term
            else:
                result = _lane(dst, lane) if i == 3 else _u(slot + 0x300)
                cur.eat('INT_ADD', result, total, term)
                total = result
    return Shuffle(dst, src, control)


def decode(row, raw, widths):
    require(ir.vector(row, 4), 'packed:record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and 3 <= size <= 5 and
            TEXT[0] <= va and va + size <= TEXT[1], 'packed:extent')
    require(type(raw) is bytes and len(raw) == size and type(widths) is bytes, 'packed:evidence')
    require(type(form) is str and form in FORMS and raw[0] == 0x0f, 'packed:encoding')
    try:
        return _move(raw, ops, widths) if form == 'MOVUPS' else _shuffle(raw, ops, widths)
    except ir.Rejected as error:
        raise Refuse('packed:pcode:' + str(error)) from error


def lower(row, raw, widths):
    """The checked helper owns the single retirement of the caller's Step."""
    plan = decode(row, raw, widths)
    if isinstance(plan, Move):
        op = 'load' if plan.load else 'store'
        return [f'packed_move::{op}(m,s,pc,{plan.xmm},{scalar_shape.address(plan.address)});']
    return [f'packed_move::shuffle(m,s,pc,{plan.dst},{plan.src},{plan.control});']
