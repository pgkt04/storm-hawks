"""Unprefixed SHLD/SHRD r32,r32,imm8: require both the bytes and the full raw graph."""
from emit import BASE, TEXT, constant, require
from x87_shapes import vector


_OPCODES = {'SHLD': 0xa4, 'SHRD': 0xac}
FORMS = frozenset(_OPCODES)
# These are the only variable fields of either graph. They are bound by the
# ModRM and imm8, never by trusting a varnode in the supplied graph.
_DST, _SRC, _IMM = ('register', 'dst', 4), ('register', 'src', 4), ('const', 'imm', 4)
_CF, _PF, _ZF, _SF, _OF = (('register', off, 1) for off in (512, 514, 518, 519, 523))


def _u(slot, width=4):
    # The reviewed exporter spaces these literal unique offsets 0x100 apart.
    return ('unique', slot * 0x100, width)


def _c(value, width=4):
    return ('const', value, width)


def _graph(left):
    """Build a fixed signature, not a program to execute. Slot reuse is intentional."""
    rows = []

    def op(code, out, *inputs):
        rows.append((code, out, inputs))

    def select(out, condition, first, second):
        # The identical five scratch slots are reused by both flag fragments.
        a, b, c, d, e = (_u(i, 1) for i in range(5))
        op('COPY', a, condition)
        op('INT_MULT', b, a, first)
        op('BOOL_NEGATE', c, condition)
        op('COPY', d, c)
        op('INT_MULT', e, d, second)
        op('INT_OR', out, b, e)

    def merge(flag, new, slot):
        a, b, c = (_u(slot + i, 1) for i in range(3))
        op('BOOL_NEGATE', a, nonzero)
        op('INT_AND', b, a, flag)
        op('INT_AND', c, nonzero, new)
        op('INT_OR', flag, b, c)

    start = 0x9d2 if left else 0x9ee
    count, saved, main, diff, fill = (_u(start + i) for i in range(5))
    way, other = ('INT_LEFT', 'INT_RIGHT') if left else ('INT_RIGHT', 'INT_LEFT')
    op('INT_AND', count, _IMM, _c(31))
    op('COPY', saved, _DST)
    op(way, main, _DST, count)
    op('INT_SUB', diff, _c(32), count)
    op(other, fill, _SRC, diff)
    op('INT_OR', _DST, main, fill)

    start = 0x4c6 if left else 0x4da
    zero, prior, shifted = _u(start, 1), _u(start + 1), _u(start + 2)
    op('INT_EQUAL', zero, count, _c(0))
    op('INT_SUB', prior, count, _c(1))
    op(way, shifted, saved, prior)
    if left:
        carry, one, sign, of = (_u(i, 1) for i in range(0x4c9, 0x4cd))
        op('INT_SLESS', carry, shifted, _c(0))
        select(_CF, zero, _CF, carry)
        op('INT_EQUAL', one, count, _c(1))
        op('INT_SLESS', sign, _DST, _c(0))
        op('INT_XOR', of, _CF, sign)
        select(_OF, one, of, _OF)
    else:
        low = _u(0x4dd)
        carry, one, old, sign, of = (_u(i, 1) for i in range(0x4de, 0x4e3))
        op('INT_AND', low, shifted, _c(1))
        op('INT_NOTEQUAL', carry, low, _c(0))
        select(_CF, zero, _CF, carry)
        op('INT_EQUAL', one, count, _c(1))
        op('INT_SLESS', old, saved, _c(0))
        op('INT_SLESS', sign, _DST, _c(0))
        op('INT_XOR', of, old, sign)
        # This zero arm really occurs in the SHRD raw record. It is evidence
        # of the expected export, not authority to publish a concrete OF.
        select(_OF, one, _c(0, 1), of)

    nonzero = _u(0x49d, 1)
    op('INT_NOTEQUAL', nonzero, count, _c(0))
    op('INT_SLESS', _u(0x49f, 1), _DST, _c(0))
    merge(_SF, _u(0x49f, 1), 0x4a0)
    op('INT_EQUAL', _u(0x4a5, 1), _DST, _c(0))
    merge(_ZF, _u(0x4a5, 1), 0x4a6)
    low, bits, odd, even = _u(0x4aa), _u(0x4ab, 1), _u(0x4ac, 1), _u(0x4ae, 1)
    op('INT_AND', low, _DST, _c(255))
    op('POPCOUNT', bits, low)
    op('INT_AND', odd, bits, _c(1, 1))
    op('INT_EQUAL', even, odd, _c(0, 1))
    merge(_PF, even, 0x4af)
    return tuple(rows)


_GRAPHS = {'SHLD': _graph(True), 'SHRD': _graph(False)}


def _node(actual, expected, bindings):
    # In particular, reject bool and 1.0 in byte widths/offsets.
    space, offset, width = expected
    return (vector(actual, 3) and type(actual[0]) is str and actual[0] == space
            and type(actual[1]) is int and actual[1] == bindings.get(offset, offset)
            and type(actual[2]) is int and actual[2] == width)


def _matches(ops, pattern, bindings):
    if not vector(ops, len(pattern)):
        return False
    for row, (code, out, inputs) in zip(ops, pattern):
        if not (vector(row, 3) and type(row[0]) is str and row[0] == code
                and _node(row[1], out, bindings) and vector(row[2], len(inputs))
                and all(_node(a, e, bindings) for a, e in zip(row[2], inputs))):
            return False
    return True


def lower(row, image, widths):
    """Return a normal Operations.intern Step body; unmatched evidence is an explicit refusal."""
    require(vector(row, 4), 'double-shift-record')
    va, size, form, ops = row
    require(type(form) is str and form in FORMS, 'double-shift-form')
    require(type(va) is int and type(size) is int and size == 4
            and TEXT[0] <= va and va + size <= TEXT[1], 'double-shift-extent')
    require(type(widths) is bytes and not widths, 'double-shift-selectors')
    pos = va - BASE
    require(type(image) is bytes and pos + size <= len(image) and image[pos] == 0x0f
            and image[pos + 1] == _OPCODES[form], 'double-shift-encoding')
    modrm, imm = image[pos + 2], image[pos + 3]
    require(modrm >> 6 == 3, 'double-shift-memory')
    dst, src = (modrm & 7) * 4, ((modrm >> 3) & 7) * 4
    require(_matches(ops, _GRAPHS[form], {'dst': dst, 'src': src, 'imm': imm}), 'double-shift-pcode')
    direction = 'left' if form == 'SHLD' else 'right'
    return [f'double_shift_reg<DoubleShift::{direction}>(s,{dst},{src},{constant(imm)});', 's.retire();']
