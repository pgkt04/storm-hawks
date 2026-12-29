"""Match legacy CVTSI2SS/CVTTSS2SI (32-bit integer, binary32) bytes and complete W6 P-Code."""
from dataclasses import dataclass

import scalar_shape as scalar
import x87_shapes as ir
from emit import BASE, TEXT, Refuse, require


# Third opcode byte, P-Code operation, and which operand is the XMM register.
_FORMS = {'CVTSI2SS': (0x2a, 'INT2FLOAT', True),
          'CVTTSS2SI': (0x2c, 'TRUNC', False)}
FORMS = frozenset(_FORMS)


@dataclass(frozen=True)
class Convert:
    op: str                  # sse32 service prefix
    dst: int                 # XMM number for cvtsi2ss, GPR byte offset for cvttss2si
    src: int | ir.Address    # the other register file likewise, or guest m32


def _gpr(offset):
    return ('register', offset, 4)


def decode(row, image, widths):
    """Check one indexed record and its exact selector-width slice, or raise emit.Refuse."""
    require(ir.vector(row, 4), 'convert-record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and 4 <= size <= 9
            and TEXT[0] <= va and va + size <= TEXT[1], 'convert-extent')
    require(type(image) is bytes and type(widths) is bytes, 'convert-missing-evidence')
    require(type(form) is str and form in FORMS, 'convert-form')
    opcode, code, to_float = _FORMS[form]
    data = image[va - BASE:va - BASE + size]
    # F3 must be the only prefix. 0F 2A/2C with none, 66 or F2 are the MMX and
    # double forms, and 0F 2D rounds by MXCSR.RC instead of truncating.
    require(len(data) == size and data[:2] == b'\xf3\x0f' and data[2] == opcode, 'convert-encoding')
    try:
        cur = ir._Cursor(ops, widths, node_widths=(4,))
        dst, src, pointer = scalar.operands(data, 3, cur)
        if to_float:
            if isinstance(src, int):
                src *= 4
                rhs = _gpr(src)
            else:
                rhs = scalar.source(cur, src, pointer)
            # Only Da is written, also from m32: bits 127:32 are preserved.
            out = scalar._lane(dst)
        else:
            rhs = scalar.source(cur, src, pointer)
            dst *= 4
            out = _gpr(dst)
        cur.eat(code, out, rhs)
        require(cur.i == len(cur.ops), 'convert-trailing-effects')
    except ir.Rejected as exc:
        raise Refuse('convert:' + str(exc)) from exc
    return Convert(form.lower(), dst, src)


def lower(row, image, widths):
    """Body for Operations.intern after Step construction. The service retires once."""
    plan = decode(row, image, widths)
    if isinstance(plan.src, int):
        return [f'sse32::{plan.op}_reg(m,s,pc,{plan.dst},{plan.src});']
    return [f'sse32::{plan.op}_mem(m,s,pc,{plan.dst},{scalar.address(plan.src)});']
