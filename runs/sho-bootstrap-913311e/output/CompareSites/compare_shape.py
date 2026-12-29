"""Match unprefixed legacy COMISS/UCOMISS bytes and complete W6 raw flag graphs."""
from dataclasses import dataclass

import scalar_shape as scalar
import x87_shapes as ir
from emit import BASE, TEXT, Refuse, require


_OPCODES = {'COMISS': 0x2f, 'UCOMISS': 0x2e}
FORMS = frozenset(_OPCODES)
CF, PF, AF, ZF, SF, OF = (('register', off, 1) for off in (512, 514, 516, 518, 519, 523))


@dataclass(frozen=True)
class Compare:
    op: str
    lhs: int                 # read-only low lane of ModRM.reg
    src: int | ir.Address    # ModRM.r/m: low lane or guest m32


def _flags(cur, lhs, src, pointer):
    left_nan = cur.temp('FLOAT_NAN', 1, lhs)
    rhs = scalar.source(cur, src, pointer)
    right_nan = cur.temp('FLOAT_NAN', 1, rhs)
    cur.eat('BOOL_OR', PF, left_nan, right_nan)
    for code, flag in (('FLOAT_EQUAL', ZF), ('FLOAT_LESS', CF)):
        # One architectural read. W6 repeats the identical LOAD before each
        # use; no address, payload, or memory write can intervene here.
        if pointer is not None:
            cur.eat('LOAD', rhs, ir.imm(ir.RAM_ID), pointer)
        result = cur.temp(code, 1, lhs, rhs)
        cur.eat('INT_OR', flag, PF, result)
    for flag in (OF, AF, SF):
        cur.eat('COPY', flag, ('const', 0, 1))


def decode(row, image, widths):
    """Check image bytes, indexed row and exact selector slice or raise emit.Refuse."""
    require(ir.vector(row, 4), 'compare-record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and 3 <= size <= 8
            and TEXT[0] <= va and va + size <= TEXT[1], 'compare-extent')
    require(type(image) is bytes and type(widths) is bytes, 'compare-missing-evidence')
    require(type(form) is str and form in FORMS, 'compare-form')
    data = image[va - BASE:va - BASE + size]
    # The two flag graphs are identical. Only the opcode determines the
    # service's invalid-operation policy for quiet NaNs.
    require(len(data) == size and data[0] == 0x0f and data[1] == _OPCODES[form], 'compare-encoding')
    try:
        cur = ir._Cursor(ops, widths, node_widths=(1, 4))
        lhs, src, pointer = scalar.operands(data, 2, cur)
        _flags(cur, scalar._lane(lhs), src, pointer)
        require(cur.i == len(cur.ops), 'compare-trailing-effects')
    except ir.Rejected as exc:
        raise Refuse('compare:' + str(exc)) from exc
    return Compare(form.lower(), lhs, src)


def lower(row, image, widths):
    """Operations.intern supplies Step; the checked comparison service retires it."""
    plan = decode(row, image, widths)
    args = f'm,s,pc,cmp32::Op::{plan.op},{plan.lhs}'
    if isinstance(plan.src, int):
        return [f'cmp32::reg({args},{plan.src});']
    return [f'cmp32::mem({args},{scalar.address(plan.src)});']
