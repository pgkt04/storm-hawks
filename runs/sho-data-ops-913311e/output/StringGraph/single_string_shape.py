"""Recognize the two witnessed flat, single-element MOVS forms, not REP MOVS."""
from emit import RAM, TEXT, require


def _unique(offset, size=4):
    return ['unique', offset, size]


def _advance(reg_offset, base, width):
    reg = ['register', reg_offset, 4]
    saved, added, df, scaled = (_unique(base + 256*i) for i in range(4))
    return [['COPY', saved, [reg]],
            ['INT_ADD', added, [reg, ['const', width, 4]]],
            ['INT_ZEXT', df, [['register', 522, 1]]],
            ['INT_MULT', scaled, [['const', 2*width, 4], df]],
            ['INT_SUB', reg, [added, scaled]]]


def _graph(width, dst, src):
    value, copied = _unique(src + 1280, width), _unique(dst + 1280, width)
    # The memory addresses must be the saved pre-increment 32-bit pointers.
    return [*_advance(28, dst, width), *_advance(24, src, width),
            ['LOAD', value, [RAM, _unique(src)]], ['COPY', copied, [value]],
            ['STORE', None, [RAM, _unique(dst), copied]]]


# Literal opcode slice, element size and complete normalized listing graph.
_FORMS = {'MOVSB': (b'\xa4', 1, _graph(1, 86016, 76032)),
          'MOVSW': (b'\x66\xa5', 2, _graph(2, 89344, 79360))}
FORMS = frozenset(_FORMS)


def _same(actual, expected):
    if type(actual) is not type(expected):
        return False  # In JSON e.g. false and 0 compare equal in Python.
    if type(expected) is list:
        return len(actual) == len(expected) and all(_same(a, e) for a, e in zip(actual, expected))
    return actual == expected


def lower(row, raw, widths):
    require(type(row) in (tuple, list) and len(row) == 4, 'single-string-record')
    pc, size, form, ops = row
    require(type(form) is str and form in FORMS, 'single-string-form')
    encoding, width, graph = _FORMS[form]
    require(type(size) is int and size == len(encoding) and type(raw) is bytes and raw == encoding,
            'single-string-encoding')
    require(type(pc) is int and TEXT[0] <= pc <= TEXT[1] - size, 'single-string-extent')
    require(type(widths) is bytes and widths == b'\x04\x04', 'single-string-selector-widths')
    require(_same(ops, graph), 'single-string-shape')
    return [f'single_move_string<{width}>(s);', 's.retire();']
