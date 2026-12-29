"""Match unprefixed packed single arithmetic, including the complete m128 snapshot."""
from dataclasses import dataclass

import scalar_shape
import x87_shapes as ir
from emit import TEXT, Refuse, require
from sse_lower import XMM_BASE, XMM_STRIDE


# Legacy 0F opcode, lane operation or full-vector CALLOTHER ID, service operation.
_OPS = {'ADDPS': (0x58, 'FLOAT_ADD', 'add'),
        'SUBPS': (0x5c, 'FLOAT_SUB', 'sub'),
        'MULPS': (0x59, 'FLOAT_MULT', 'mul'),
        'MAXPS': (0x5f, 129, 'max'),
        'MINPS': (0x5d, 131, 'min')}
FORMS = frozenset(_OPS)


@dataclass(frozen=True, slots=True)
class Packed:
    op: str
    dst: int               # XMM number, also the left operand
    src: int | ir.Address  # XMM number or m128


def _graph(cur, code, dst, src):
    left = XMM_BASE + dst * XMM_STRIDE
    if isinstance(src, int):
        space, right = 'register', XMM_BASE + src * XMM_STRIDE
        if isinstance(code, int):
            vector = ('register', left, 16)
            cur.eat('CALLOTHER', vector, ir.imm(code), vector, (space, right, 16))
            return
    else:
        # MULPS [ESP+disp8]: the lane inputs are slices of the COPY, not
        # four loads or slices of its input. Pin all three unique ranges.
        pointer = ('unique', 0x7600, 4)
        loaded = ('unique', 0xa600, 16)
        space, right = 'unique', 0xdc500
        cur.eat('INT_ADD', pointer, ir.imm(src.disp), ('register', src.base, 4))
        cur.eat('LOAD', loaded, ir.imm(ir.RAM_ID), pointer)
        cur.eat('COPY', (space, right, 16), loaded)
    for offset in range(0, 16, 4):
        lane = ('register', left + offset, 4)
        cur.eat(code, lane, lane, (space, right + offset, 4))


def decode(row, raw, widths):
    require(ir.vector(row, 4), 'packed-math:record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and size in (3, 5) and
            TEXT[0] <= va and va + size <= TEXT[1], 'packed-math:extent')
    require(type(raw) is bytes and len(raw) == size and type(widths) is bytes, 'packed-math:evidence')
    require(type(form) is str and form in FORMS, 'packed-math:form')
    opcode, code, op = _OPS[form]
    require(raw[0] == 0x0f and raw[1] == opcode, 'packed-math:opcode')
    modrm = raw[2]
    dst = (modrm >> 3) & 7
    if modrm >> 6 == 3:
        require(size == 3, 'packed-math:register-extent')
        src = modrm & 7
    else:
        require(form == 'MULPS' and size == 5 and modrm & 0xc7 == 0x44 and raw[3] == 0x24,
                'packed-math:addressing')
        disp = int.from_bytes(raw[4:], 'little', signed=True) & ir.U32
        src = ir.Address(16, None, 1, disp)
    try:
        cur = ir._Cursor(ops, widths, node_widths=(4, 16), max_ops=7)
        _graph(cur, code, dst, src)
        require(cur.i == len(cur.ops), 'packed-math:trailing-effects')
    except ir.Rejected as error:
        raise Refuse('packed-math:' + str(error)) from error
    return Packed(op, dst, src)


def lower(row, raw, widths):
    """The service checks all four lanes and retires the supplied Step once."""
    plan = decode(row, raw, widths)
    args = f'm,s,pc,packed_math::Op::{plan.op},{plan.dst}'
    if isinstance(plan.src, int):
        return [f'packed_math::reg({args},{plan.src});']
    return [f'packed_math::mem({args},{scalar_shape.address(plan.src)});']
