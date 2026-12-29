"""Unprefixed FRNDINT, witnessed as an FIP write then an in-place binary80 ROUND."""
import x87_shapes as ir
from emit import TEXT, Refuse, require


FORMS = frozenset({'FRNDINT'})


def check(row, raw, widths):
    require(ir.vector(row, 4), 'frndint:record')
    va, size, form, ops = row
    require(ir.uint(va, 32) and type(size) is int and size == 2 and
            TEXT[0] <= va and va + size <= TEXT[1], 'frndint:extent')
    require(type(form) is str and form == 'FRNDINT', 'frndint:mnemonic')
    require(type(raw) is bytes and raw == b'\xd9\xfc', 'frndint:encoding')
    require(type(widths) is bytes and not widths, 'frndint:selector-width')
    require(ir.vector(ops, 2), 'frndint:operation-count')
    try:
        cur = ir._Cursor(ops, widths, node_widths=(4, 10))
        cur.eat('COPY', ir.FIP, ir.imm(va))
        cur.eat('ROUND', ir.ST[0], ir.ST[0])
    except ir.Rejected as error:
        raise Refuse('frndint:' + str(error)) from error


def lower(row, raw, widths):
    check(row, raw, widths)
    return ['const Status status=m.x87.with_memory(m.ram).frndint(Insn{pc,2},0,1);',
            'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();']
