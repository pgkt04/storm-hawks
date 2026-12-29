"""Lower legacy x86 ADDSS/SUBSS/MULSS only after checking bytes and all W6 P-Code."""
from dataclasses import dataclass

import x87_shapes as ir
from emit import BASE, TEXT, Refuse, constant, require
from sse_lower import XMM_BASE, XMM_STRIDE


_OPS = {'ADDSS': (0x58, 'FLOAT_ADD', 'add'),
        'SUBSS': (0x5c, 'FLOAT_SUB', 'sub'),
        'MULSS': (0x59, 'FLOAT_MULT', 'mul')}
FORMS = frozenset(_OPS)


@dataclass(frozen=True)
class Scalar:
    op: str
    dst: int                 # XMM number, also the left operand
    src: int | ir.Address    # XMM number or guest m32


def _lane(number):
    return ('register', XMM_BASE + number * XMM_STRIDE, 4)


def _memory(data, mod, rm, cur):
    pos, base, index, scale = 4, rm, None, 1
    sib = rm == 4
    if sib:
        require(pos < len(data), 'scalar-missing-sib')
        byte = data[pos]
        pos += 1
        base, reg = byte & 7, (byte >> 3) & 7
        if reg != 4:
            index, scale = 4 * reg, 1 << (byte >> 6)
        else:
            require(byte >> 6 == 0, 'scalar-unused-scale')
    no_base = mod == 0 and base == 5
    count = 4 if no_base or mod == 2 else mod
    require(len(data) == pos + count, 'scalar-displacement-size')
    disp = int.from_bytes(data[pos:], 'little', signed=True) & ir.U32
    ea = ir.Address(None if no_base else base * 4, index, scale, disp)
    if ea.absolute:
        require(disp <= ir.U32 - 3, 'scalar-absolute-wrap')
        return ea, ('ram', disp, 4)
    # Same 32-bit x86 SIB ordering, zero folding and checked unique lifetimes
    # as the x87 memory forms. No other address computation is admitted.
    pointer = ir._pointer(cur, ea, sib, count != 0)
    return ea, cur.temp('LOAD', 4, ir.imm(ir.RAM_ID), pointer)


def decode(row, image, widths):
    """Check one indexed record and its exact selector-width slice, or raise emit.Refuse."""
    require(ir.vector(row, 4), 'scalar-record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and 4 <= size <= 9
            and TEXT[0] <= va and va + size <= TEXT[1], 'scalar-extent')
    require(type(image) is bytes and type(widths) is bytes, 'scalar-missing-evidence')
    require(type(form) is str and form in FORMS, 'scalar-form')
    opcode, code, op = _OPS[form]
    data = image[va - BASE:va - BASE + size]
    require(len(data) == size and data[:2] == b'\xf3\x0f' and data[2] == opcode, 'scalar-encoding')
    modrm = data[3]
    mod, dst, rm = modrm >> 6, (modrm >> 3) & 7, modrm & 7
    try:
        cur = ir._Cursor(ops, widths)
        if mod == 3:
            require(size == 4, 'scalar-register-size')
            src, rhs = rm, _lane(rm)
        else:
            src, rhs = _memory(data, mod, rm, cur)
        # Legacy F3 writes only Da even for m32, unlike MOVSS from memory.
        # Preserve operand order also for ADD and MUL; dst is never a third register.
        cur.eat(code, _lane(dst), _lane(dst), rhs)
        require(cur.i == len(cur.ops), 'scalar-trailing-effects')
    except ir.Rejected as exc:
        raise Refuse('scalar:' + str(exc)) from exc
    return Scalar(op, dst, src)


def lower(row, image, widths):
    """Body for Operations.intern after Step construction. The service retires once."""
    plan = decode(row, image, widths)
    args = f'm,s,pc,sse32::Op::{plan.op},{plan.dst}'
    ea = plan.src
    if isinstance(ea, int):
        return [f'sse32::reg({args},{ea});']
    terms = [constant(ea.disp)]
    if ea.base is not None:
        terms.append(f's.reg({ea.base},4)')
    if ea.index is not None:
        terms.append(f's.reg({ea.index},4)*{ea.scale}')
    # Wrap the address calculation, not the 4-byte guest transfer.
    return [f'sse32::mem({args},u32({"+".join(terms)}));']
