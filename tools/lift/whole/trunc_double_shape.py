"""Match legacy CVTTSD2SI r32, qword [ESP] and its entire LOAD -> TRUNC graph."""
import x87_shapes as ir
from emit import TEXT, Refuse, require


FORMS = frozenset({'CVTTSD2SI'})
_ESP = ('register', 16, 4)


def lower(row, raw, widths):
    require(ir.vector(row, 4), 'cvttsd2si:record')
    va, size, form, ops = row
    require(ir.uint(va, 32) and type(size) is int and size == 5
            and TEXT[0] <= va and va + size <= TEXT[1], 'cvttsd2si:extent')
    require(type(form) is str and form in FORMS, 'cvttsd2si:mnemonic')
    # mod=00, r/m=100, unscaled SIB with no index and ESP base. Binding
    # ModR/M.reg is essential: the GPR output is not inferred from IR alone.
    require(type(raw) is bytes and len(raw) == size and raw[:3] == b'\xf2\x0f\x2c'
            and (raw[3] & 0xc7) == 0x04 and raw[4] == 0x24, 'cvttsd2si:encoding')
    dst = ((raw[3] >> 3) & 7) * 4
    require(type(widths) is bytes and widths == b'\x04', 'cvttsd2si:selector-width')
    try:
        cur = ir._Cursor(ops, widths, node_widths=(4, 8), max_ops=2)
        value = cur.temp('LOAD', 8, ir.imm(ir.RAM_ID), _ESP)
        cur.eat('TRUNC', ('register', dst, 4), value)
    except ir.Rejected as exc:
        raise Refuse('cvttsd2si:' + str(exc)) from exc
    # The checked service owns the sole retirement. ESP is read before any
    # staged destination write (including CVTTSD2SI ESP, qword [ESP]).
    return [f'sse32::cvttsd2si_mem(m,s,pc,{dst},s.reg(16,4));']
