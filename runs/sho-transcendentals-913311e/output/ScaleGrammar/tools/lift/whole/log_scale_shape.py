"""Strict unprefixed FSCALE, F2XM1 and FYL2X, including the exporter's userop IDs."""
import x87_shapes as ir
from emit import TEXT, Refuse, require


_ENCODING = {'FSCALE': b'\xd9\xfd', 'F2XM1': b'\xd9\xf0', 'FYL2X': b'\xd9\xf1'}
FORMS = frozenset(_ENCODING)
_LOG = ('unique', 0xbaf00, 10)


def check(row, raw, widths):
    require(ir.vector(row, 4), 'log-scale:record')
    va, size, form, ops = row
    require(ir.uint(va, 32) and type(size) is int and size == 2 and
            TEXT[0] <= va and va + size <= TEXT[1], 'log-scale:extent')
    require(type(form) is str and form in FORMS, 'log-scale:mnemonic')
    require(type(raw) is bytes and raw == _ENCODING[form], 'log-scale:encoding')
    require(type(widths) is bytes and not widths, 'log-scale:selector-width')
    require(ir.vector(ops, 10 if form == 'FYL2X' else 2), 'log-scale:operation-count')
    try:
        cur = ir._Cursor(ops, widths, node_widths=(4, 10))
        cur.eat('COPY', ir.FIP, ir.imm(va))
        if form == 'FSCALE':
            cur.eat('CALLOTHER', ir.ST[0], ir.imm(113), ir.ST[0], ir.ST[1])
        elif form == 'F2XM1':
            cur.eat('CALLOTHER', ir.ST[0], ir.imm(105), ir.ST[0])
        else:
            # This graph identifies one FYL2X. Do not round the log separately.
            cur.eat('CALLOTHER', _LOG, ir.imm(119), ir.ST[0])
            cur.eat('FLOAT_MULT', ir.ST[1], ir.ST[1], _LOG)
            for i in range(7):
                cur.eat('COPY', ir.ST[i], ir.ST[i + 1])
    except ir.Rejected as error:
        raise Refuse('log-scale:' + str(error)) from error
    return form


def lower(row, raw, widths):
    form = check(row, raw, widths)
    return [f'const Status status=m.x87.with_memory(m.ram).{form.lower()}(Insn{{pc,2}},0,1);',
            'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();']
