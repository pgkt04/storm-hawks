"""Recognize the one confirmed REPE CMPSB encoding and P-Code form. Anything else is refused."""
import json

from emit import BASE, require

FORM = 'CMPSB.REPE'
ENCODING = b'\xf3\xa6'
ECX, ESI, EDI = (['register', offset, 4] for offset in (4, 24, 28))
CF, PF, ZF, SF, DF, OF = (['register', offset, 1] for offset in (512, 514, 518, 519, 522, 523))


def _unique(offset, size=4):
    return ['unique', offset, size]


def _const(value, size=4):
    return ['const', value, size]


def _advance(pointer, base):
    # Keep the old pointer for the load, then add 1 - 2 * DF.
    old, up, direction, twice = (_unique(base + 256 * i) for i in range(4))
    return [['COPY', old, [pointer]],
            ['INT_ADD', up, [pointer, _const(1)]],
            ['INT_ZEXT', direction, [DF]],
            ['INT_MULT', twice, [_const(2), direction]],
            ['INT_SUB', pointer, [up, twice]]]


def shape(va):
    """Raw Ghidra 12.2 P-Code of one f3a6 at va: [EDI] is read before [ESI]."""
    ram = ['space', 'ram', 0]
    empty = _unique(104192, 1)
    read_right, right = _unique(87296, 1), _unique(406272, 1)
    read_left, left = _unique(77312, 1), _unique(406528, 1)
    difference, masked, count, odd = (_unique(n, 1) for n in (407040, 301056, 301312, 301568))
    zero = _const(0, 1)
    return [['INT_EQUAL', empty, [ECX, _const(0)]],
            ['CBRANCH', None, [['ram', va + len(ENCODING), 4], empty]],
            ['INT_SUB', ECX, [ECX, _const(1)]],
            *_advance(EDI, 86016), *_advance(ESI, 76032),
            ['LOAD', read_right, [ram, _unique(86016)]], ['COPY', right, [read_right]],
            ['LOAD', read_left, [ram, _unique(76032)]], ['COPY', left, [read_left]],
            ['INT_LESS', CF, [left, right]], ['INT_SBORROW', OF, [left, right]],
            ['INT_SUB', difference, [left, right]],
            ['INT_SLESS', SF, [difference, zero]], ['INT_EQUAL', ZF, [difference, zero]],
            ['INT_AND', masked, [difference, _const(255, 1)]], ['POPCOUNT', count, [masked]],
            ['INT_AND', odd, [count, _const(1, 1)]], ['INT_EQUAL', PF, [odd, zero]],
            ['CBRANCH', None, [['ram', va, 4], ZF]]]


def lower(row, owner, image):
    """Return the generated statement, or raise emit.Refuse. The site loops through the dispatcher."""
    va, size, form, ops = row
    require(form == FORM, 'instruction:' + form)
    resume = va + len(ENCODING)
    require(size == len(ENCODING) and image[va - BASE:resume - BASE] == ENCODING, 'string-compare-encoding')
    # Serialized comparison: Python equality would accept true or 1.0 for 1.
    require(json.dumps(ops) == json.dumps(shape(va)), 'string-compare-shape')
    return f'return branch({owner:#x},{va:#x},{resume:#x},compare_string_byte(m,{va:#x}));'
