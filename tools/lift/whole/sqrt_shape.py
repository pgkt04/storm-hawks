"""Strict unprefixed FSQRT: write FIP then replace the logical ST(0) in place."""
import x87_shapes as ir
from emit import TEXT, Refuse, require


FORMS = frozenset({'FSQRT'})


def check(row, encoding, widths):
    require(ir.vector(row, 4), 'fsqrt:record')
    va, size, form, ops = row
    require(ir.uint(va, 32) and type(size) is int and size == 2 and
            TEXT[0] <= va and va + size <= TEXT[1], 'fsqrt:extent')
    require(type(form) is str and form == 'FSQRT', 'fsqrt:mnemonic')
    require(type(encoding) is bytes and encoding == b'\xd9\xfa', 'fsqrt:encoding')
    require(type(widths) is bytes and not widths, 'fsqrt:selector-width')
    require(ir.vector(ops, 2), 'fsqrt:operation-count')
    try:
        cur = ir._Cursor(ops, widths, node_widths=(4, 10))
        cur.eat('COPY', ir.FIP, ir.imm(va))
        cur.eat('FLOAT_SQRT', ir.ST[0], ir.ST[0])
    except ir.Rejected as error:
        raise Refuse('fsqrt:' + str(error)) from error


def lower(row, encoding, widths):
    check(row, encoding, widths)
    return ['const Status status=m.x87.with_memory(m.ram).fsqrt(Insn{pc,2},0,1);',
            'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();']
