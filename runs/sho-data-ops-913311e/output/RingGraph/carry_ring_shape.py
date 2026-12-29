"""Exact unprefixed RCR r32,1 slices. Match both flag selects and the full 33-bit ring graph."""
from carry_shapes import _same
from emit import TEXT, require
from rotate_shapes import _select, _tmp


FORMS = frozenset({'RCR'})
_CF, _OF = ['register', 512, 1], ['register', 523, 1]
_ONE = ['const', 1, 1]


def _graph(dst):
    count, one, sign, overflow = (_tmp(off, 1) for off in (0x8b300, 0x8b400, 0x8b500, 0x8b600))
    carry, high, low = (_tmp(off, 8) for off in (0x8b700, 0x8b800, 0x8b900))
    ring, right, left = (_tmp(off, 8) for off in (0x8bb00, 0x8bc00, 0x8be00))
    complement = _tmp(0x8bd00, 1)
    zero, bit, shifted = _tmp(0x8c100, 1), _tmp(0x8c200, 8), _tmp(0x8c300, 1)
    # The two selects reuse scratch slots. Old OF is present in the graph,
    # but not a runtime dependency for the only admitted count (one).
    return [['INT_AND', count, [_ONE, ['const', 31, 1]]],
            ['INT_EQUAL', one, [count, _ONE]],
            ['INT_SLESS', sign, [dst, ['const', 0, 4]]],
            ['INT_XOR', overflow, [_CF, sign]],
            *_select(_OF, one, overflow, _OF),
            ['INT_ZEXT', carry, [_CF]],
            ['INT_LEFT', high, [carry, ['const', 32, 4]]],
            ['INT_ZEXT', low, [dst]],
            ['INT_OR', ring, [high, low]],
            ['INT_RIGHT', right, [ring, count]],
            ['INT_SUB', complement, [['const', 33, 1], count]],
            ['INT_LEFT', left, [ring, complement]],
            ['INT_OR', ring, [right, left]],
            ['SUBPIECE', dst, [ring, ['const', 0, 4]]],
            ['INT_EQUAL', zero, [count, ['const', 0, 1]]],
            ['INT_AND', bit, [ring, ['const', 0x100000000, 8]]],
            ['INT_NOTEQUAL', shifted, [bit, ['const', 0, 8]]],
            *_select(_CF, zero, _CF, shifted)]


def lower(row, raw, widths):
    require(type(row) in (list, tuple) and len(row) == 4, 'rcr:record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and size == 2
            and TEXT[0] <= va and va + size <= TEXT[1], 'rcr:extent')
    require(type(form) is str and form in FORMS, 'rcr:form')
    # D1 /3, mod=11. Only EAX, ECX and EBX are witnessed. No CL, immediate,
    # prefix, memory, or implicit selector is interchangeable with this form.
    require(type(raw) is bytes and raw in (b'\xd1\xd8', b'\xd1\xd9', b'\xd1\xdb'), 'rcr:encoding')
    require(type(widths) is bytes and not widths, 'rcr:selectors')
    dst = 4 * (raw[1] & 7)
    require(_same(_graph(['register', dst, 4]), ops), 'rcr:pcode')
    return [f'whole::rcr_reg<4>(s,{dst},0x1u);', 's.retire();']
