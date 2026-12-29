"""Recognize LAHF by its unprefixed byte and complete raw P-Code. Whether AF is defined is a run-time check."""
import json

from emit import BASE, TEXT, require


FORM = 'LAHF'
FORMS = frozenset({FORM})
ENCODING = b'\x9f'
AH = ['register', 1, 1]
CF, PF, AF, ZF, SF = (['register', off, 1] for off in (512, 514, 516, 518, 519))


def _shape():
    """AH = SF:ZF:0:AF:0:PF:1:CF, in the operation and temporary order of the reviewed listing."""
    t = [['unique', 500224 + 256 * i, 1] for i in range(8)]

    def shift(out, flag, count):
        return ['INT_LEFT', out, [flag, ['const', count, 4]]]

    return [shift(t[0], SF, 7), shift(t[1], ZF, 6), ['INT_OR', t[2], [t[0], t[1]]],
            shift(t[3], AF, 4), ['INT_OR', t[4], [t[2], t[3]]],
            shift(t[5], PF, 2), ['INT_OR', t[6], [t[4], t[5]]],
            ['INT_OR', t[7], [t[6], ['const', 2, 1]]], ['INT_OR', AH, [t[7], CF]]]


SHAPE = json.dumps(_shape())


def check(row, image, widths):
    """Exact image byte, row and empty selector slice, or raise emit.Refuse."""
    require(type(row) in (list, tuple) and len(row) == 4, 'lahf-record')
    va, size, form, ops = row
    require(type(form) is str and form == FORM, 'lahf-form')
    require(type(va) is int and type(size) is int and size == 1 and TEXT[0] <= va < TEXT[1], 'lahf-extent')
    require(type(image) is bytes and image[va - BASE:va - BASE + 1] == ENCODING, 'lahf-encoding')
    require(type(widths) is bytes and not widths, 'lahf-selector-width')
    # Serialized comparison: Python equality would accept True or 1.0 for 1.
    require(type(ops) in (list, tuple) and json.dumps(ops) == SHAPE, 'lahf-shape')


def lower(row, image, widths):
    """Operations.intern supplies Step; the checked effect retires it."""
    check(row, image, widths)
    return ['lahf(s);']
