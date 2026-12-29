"""Exact IA-32 ROL/ROR register graphs: C1 /0,/1 imm8 and D1 /0 implicit one.

The CF and OF selections reuse the same scratch range in succession. Bind the
entire raw graph, including that reuse, rather than accepting arbitrary aliases.
The helper applies architectural flag validity, not the listing's OF fallback.
"""
from carry_shapes import _same
from emit import BASE, TEXT, constant, require


FORMS = frozenset({'ROL', 'ROR'})
_CF = ['register', 512, 1]
_OF = ['register', 523, 1]
_ZERO = ['const', 0, 4]
_ONE = ['const', 1, 4]


def _tmp(offset, width=4):
    return ['unique', offset, width]


def _implicit_left(dst):
    shifted, extended, sign = _tmp(0x91300), _tmp(0x91400), _tmp(0x91600, 1)
    return [['INT_SLESS', _CF, [dst, _ZERO]],
            ['INT_LEFT', shifted, [dst, _ONE]],
            ['INT_ZEXT', extended, [_CF]],
            ['INT_OR', dst, [shifted, extended]],
            ['INT_SLESS', sign, [dst, _ZERO]],
            ['INT_XOR', _OF, [_CF, sign]]]


def _select(out, condition, yes, no):
    test, first, negated, inverse, second = (_tmp(i * 256, 1) for i in range(5))
    return [['COPY', test, [condition]],
            ['INT_MULT', first, [test, yes]],
            ['BOOL_NEGATE', negated, [condition]],
            ['COPY', inverse, [negated]],
            ['INT_MULT', second, [inverse, no]],
            ['INT_OR', out, [first, second]]]


def _immediate(dst, left, raw_count):
    base = 0x91f00 if left else 0x96500
    count, first, complement, second = (_tmp(base + i * 256) for i in range(4))
    forward, reverse = ('INT_LEFT', 'INT_RIGHT') if left else ('INT_RIGHT', 'INT_LEFT')
    ops = [['INT_AND', count, [['const', raw_count, 4], ['const', 31, 4]]],
           [forward, first, [dst, count]],
           ['INT_SUB', complement, [['const', 32, 4], count]],
           [reverse, second, [dst, complement]],
           ['INT_OR', dst, [first, second]]]
    if left:
        zero, bit, carry = _tmp(0x4ba00, 1), _tmp(0x4bb00), _tmp(0x4bc00, 1)
        one, sign, overflow = _tmp(0x4bd00, 1), _tmp(0x4be00, 1), _tmp(0x4bf00, 1)
        ops.extend([['INT_EQUAL', zero, [count, _ZERO]],
                    ['INT_AND', bit, [dst, _ONE]],
                    ['INT_NOTEQUAL', carry, [bit, _ZERO]]])
    else:
        zero, carry, one = _tmp(0x4c000, 1), _tmp(0x4c100, 1), _tmp(0x4c200, 1)
        sign, overflow = _tmp(0x4c400, 1), _tmp(0x4c500, 1)
        ops.extend([['INT_EQUAL', zero, [count, _ZERO]],
                    ['INT_SLESS', carry, [dst, _ZERO]]])
    ops.extend(_select(_CF, zero, _CF, carry))
    ops.append(['INT_EQUAL', one, [count, _ONE]])
    source = dst
    if not left:
        source = _tmp(0x4c300)
        ops.append(['INT_LEFT', source, [dst, _ONE]])
    ops.extend([['INT_SLESS', sign, [source, _ZERO]],
                ['INT_XOR', overflow, [_CF, sign]]])
    ops.extend(_select(_OF, one, overflow, _OF))
    return ops


def lower(row, image, widths):
    """Emit a checked register update and one retirement inside Operations.intern's Step."""
    require(type(row) in (list, tuple) and len(row) == 4, 'rotate-record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and size in (2, 3)
            and TEXT[0] <= va and va + size <= TEXT[1], 'rotate-extent')
    require(type(form) is str and form in FORMS, 'rotate-form')
    require(type(widths) is bytes and not widths, 'rotate-selectors')
    require(type(image) is bytes, 'rotate-image')
    data = image[va - BASE:va - BASE + size]
    require(len(data) == size, 'rotate-encoding')
    left = form == 'ROL'
    # No prefix, CL, memory, carry-through or undocumented group alias.
    require(data[1] & 0xf8 == (0xc0 if left else 0xc8), 'rotate-modrm')
    dst = ['register', (data[1] & 7) * 4, 4]
    if size == 2:
        require(left and data[0] == 0xd1, 'rotate-implicit')
        count, expected = 1, _implicit_left(dst)
    else:
        require(data[0] == 0xc1, 'rotate-immediate')
        count = data[2]
        expected = _immediate(dst, left, count)
    require(_same(expected, ops), 'rotate-pcode')
    direction = 'left' if left else 'right'
    return [f'rotate_reg<Rotate::{direction},4>(s,{dst[1]},{constant(count)});', 's.retire();']
