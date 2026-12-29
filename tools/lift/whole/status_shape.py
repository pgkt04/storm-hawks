"""Only the unprefixed, nonwaiting FNSTSW AX byte/IR pair in the approved listing."""
import x87_shapes as ir
from emit import TEXT, Refuse, require


FORMS = frozenset({'FNSTSW'})
_AX = ('register', 0, 2)
_FSW = ('register', 0x10a2, 2)


def check(row, encoding, widths):
    """Validate raw row, exact instruction bytes and explicit empty selector slice."""
    require(ir.vector(row, 4), 'fnstsw:record')
    va, size, form, ops = row
    require(ir.uint(va, 32) and type(size) is int and size == 2 and
            TEXT[0] <= va and va + size <= TEXT[1], 'fnstsw:extent')
    require(type(form) is str and form == 'FNSTSW', 'fnstsw:mnemonic')
    require(type(encoding) is bytes and encoding == b'\xdf\xe0', 'fnstsw:encoding')
    require(type(widths) is bytes and not widths, 'fnstsw:selector-width')
    require(ir.vector(ops, 1), 'fnstsw:operation-count')
    try:
        cur = ir._Cursor(ops, widths, node_widths=(2,))
        cur.eat('COPY', _AX, _FSW)
    except ir.Rejected as error:
        raise Refuse('fnstsw:' + str(error)) from error


def lower(row, encoding, widths):
    """Operations.intern supplies Step. Do not write AX until the whole word is known."""
    check(row, encoding, widths)
    return ['u16 sw{};', 'const Status status=m.x87.with_memory(m.ram).fnstsw(Insn{pc,2},sw);',
            'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};',
            's.put(0,2,sw);', 's.retire();']
