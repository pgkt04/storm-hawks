"""Strict W17 logarithmic x87 pushes. The binary64 IR literals identify the
exporter's graph; they are NOT the architectural constant delivered to ST(0).
"""
from emit import TEXT, require
from x87_shapes import FIP, ST, imm, uint, vector


# Unprefixed encoding, FLOAT2FLOAT output (also the final COPY's input), and
# the *literal bits* of its binary64 input. Nothing here is decoded as a float.
_SHAPES = {
    'FLDLN2': (b'\xd9\xed', ('unique', 0xb0600, 10), ('const', 0x3fe62e42fefa39ef, 8)),
    'FLDL2E': (b'\xd9\xea', ('unique', 0xafd00, 10), ('const', 0x3ff71547652b82fe, 8)),
    'FLDLG2': (b'\xd9\xec', ('unique', 0xb0300, 10), ('const', 0x3fd34413509f79ff, 8)),
}
FORMS = frozenset(_SHAPES)


def _node(node, expected):
    # Python compares ints equal to some floats and bools. Require the JSON
    # field types explicitly; the large const offset is an unsigned bit string.
    return (vector(node, 3) and type(node[0]) is str and node[0] == expected[0]
            and type(node[1]) is int and node[1] == expected[1]
            and type(node[2]) is int and node[2] == expected[2])


def _unary(op, code, dst, src):
    return (vector(op, 3) and type(op[0]) is str and op[0] == code
            and _node(op[1], dst) and vector(op[2], 1) and _node(op[2][0], src))


def lower(row, raw, widths):
    require(vector(row, 4), 'log-constant:record')
    va, size, form, ops = row
    require(uint(va, 32) and type(size) is int and size == 2 and
            TEXT[0] <= va and va + size <= TEXT[1], 'log-constant:extent')
    require(type(form) is str and form in FORMS, 'log-constant:mnemonic')
    encoding, tmp, literal = _SHAPES[form]
    require(type(raw) is bytes and raw == encoding, 'log-constant:encoding')
    require(type(widths) is bytes and not widths, 'log-constant:selector-width')
    require(vector(ops, 10), 'log-constant:operation-count')
    require(_unary(ops[0], 'COPY', FIP, imm(va)), 'log-constant:FIP')
    require(_unary(ops[1], 'FLOAT2FLOAT', tmp, literal), 'log-constant:literal')
    for lane in range(7, 0, -1):
        require(_unary(ops[9-lane], 'COPY', ST[lane], ST[lane-1]), 'log-constant:push-order')
    require(_unary(ops[9], 'COPY', ST[0], tmp), 'log-constant:result')
    return [f'const Status status=m.x87.with_memory(m.ram).{form.lower()}(Insn{{pc,2}},0,1);',
            'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();']
