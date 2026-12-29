"""Match unprefixed IA-32 MOVAPS loads, not register copies or stores."""
from emit import TEXT, Refuse, require
from packed_move_shape import Move, _lane, _u
import scalar_shape
import x87_shapes as ir


def decode(row, raw, widths):
    require(ir.vector(row, 4), 'aligned:record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and size in (3, 4) and
            TEXT[0] <= va and va + size <= TEXT[1], 'aligned:extent')
    require(type(raw) is bytes and len(raw) == size and
            type(widths) is bytes and widths == b'\x04', 'aligned:evidence')
    require(type(form) is str and form == 'MOVAPS' and raw.startswith(b'\x0f\x28'),
            'aligned:encoding')
    mod, xmm, rm = raw[2] >> 6, raw[2] >> 3 & 7, raw[2] & 7
    require((mod == 0 and rm in (0, 6) and size == 3) or
            (mod == 1 and rm == 6 and size == 4), 'aligned:address')
    base = ('register', 4 * rm, 4)
    pointer, disp = base, 0
    try:
        cur = ir._Cursor(ops, widths, node_widths=(4, 16), max_ops=7)
        if mod == 1:
            disp = int.from_bytes(raw[3:], 'little', signed=True) & ir.U32
            pointer = _u(0x6600)
            cur.eat('INT_ADD', pointer, base, ir.imm(disp))
        value = _u(0xa600, 16)
        cur.eat('LOAD', value, ir.imm(ir.RAM_ID), pointer)
        # MOVAPS snapshots into a different unique bank than MOVUPS.
        cur.eat('COPY', _u(0xdb000, 16), value)
        for lane in range(4):
            cur.eat('COPY', _lane(xmm, lane), _u(0xdb000 + 4 * lane))
        require(cur.i == len(ops), 'aligned:trailing-effects')
    except ir.Rejected as error:
        raise Refuse('aligned:pcode:' + str(error)) from error
    return Move(True, xmm, ir.Address(base[1], None, 1, disp))


def lower(row, raw, widths):
    plan = decode(row, raw, widths)
    return [f'packed_move::load_aligned(m,s,pc,{plan.xmm},{scalar_shape.address(plan.address)});']
