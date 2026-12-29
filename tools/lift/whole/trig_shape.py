"""Exact unprefixed x87 transcendental graphs; no generic CALLOTHER lowering."""
import x87_shapes as ir
from emit import TEXT, Refuse, require


# Encoding, literal userop selector, complete operation count.
_SHAPES = {
    'FPATAN': (b'\xd9\xf3', 111, 9),
    'FSIN': (b'\xd9\xfe', 114, 2),
    'FCOS': (b'\xd9\xff', 108, 2),
    'FPTAN': (b'\xd9\xf2', 112, 11),
}
FORMS = frozenset(_SHAPES)


def lower(row, raw, widths):
    require(ir.vector(row, 4), 'trig:record')
    va, size, form, ops = row
    require(ir.uint(va, 32) and type(size) is int and size == 2 and
            TEXT[0] <= va and va + size <= TEXT[1], 'trig:extent')
    require(type(form) is str and form in FORMS, 'trig:mnemonic')
    encoding, selector, count = _SHAPES[form]
    require(type(raw) is bytes and raw == encoding, 'trig:encoding')
    require(type(widths) is bytes and not widths, 'trig:selector-width')
    require(ir.vector(ops, count), 'trig:operation-count')
    st = ir.ST
    try:
        cur = ir._Cursor(ops, widths, node_widths=(4, 10))
        cur.eat('COPY', ir.FIP, ir.imm(va))
        if form == 'FPATAN':
            cur.eat('CALLOTHER', st[1], ir.imm(selector), st[1], st[0])
            for lane in range(7):
                cur.eat('COPY', st[lane], st[lane + 1])
        else:
            cur.eat('CALLOTHER', st[0], ir.imm(selector), st[0])
            if form == 'FPTAN':
                one = ('unique', 732928, 10)
                cur.eat('INT2FLOAT', one, ir.imm(1))
                cur.push_moves()
                cur.eat('COPY', st[0], one)
    except ir.Rejected as error:
        raise Refuse('trig:' + str(error)) from error
    return [f'const Status status=m.x87.with_memory(m.ram).{form.lower()}(Insn{{pc,2}},0,1);',
            'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();']
