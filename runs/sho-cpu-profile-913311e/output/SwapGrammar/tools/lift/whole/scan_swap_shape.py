"""Closed IA-32 BSR m32 and short XCHG signatures; no guest transfer edges."""
from emit import TEXT, require


FORMS = frozenset({'BSR', 'XCHG'})
_EAX = ('register', 0, 4)
_ESP = ('register', 16, 4)
_ZF = ('register', 518, 1)
_PTR = ('unique', 0x7600, 4)
_WORD = ('unique', 0x17200, 4)
_INDEX = ('unique', 0x55400, 4)
_ZERO = ('unique', 0x55600, 1)
_SHIFTED = ('unique', 0x55700, 4)
_FOUND = ('unique', 0x55800, 1)
_LOAD = ('LOAD', _WORD, (('space', 'ram', 0), _PTR))

# Relative const:4 targets in this 13-op graph (zero-based): 5+7=12,
# 9+3=12, 11-5=6. No ram target, STORE or redefinition of the pointer.
# Both LOADs describe the same architectural read. The final COPY is
# evidence, not permission to define EAX on zero input.
_BSR = (
    ('INT_ADD', _PTR, (('const', 16, 4), _ESP)),
    ('COPY', _INDEX, (('const', 31, 4),)),
    _LOAD,
    ('INT_EQUAL', _ZF, (_WORD, ('const', 0, 4))),
    ('INT_EQUAL', _ZERO, (_ZF, ('const', 1, 1))),
    ('CBRANCH', None, (('const', 7, 4), _ZERO)),
    _LOAD,
    ('INT_RIGHT', _SHIFTED, (_WORD, _INDEX)),
    ('INT_NOTEQUAL', _FOUND, (_SHIFTED, ('const', 0, 4))),
    ('CBRANCH', None, (('const', 3, 4), _FOUND)),
    ('INT_SUB', _INDEX, (_INDEX, ('const', 1, 4))),
    ('BRANCH', None, (('const', 0xfffffffb, 4),)),
    ('COPY', _EAX, (_INDEX,)),
)


def _exchange(offset):
    other = ('register', offset, 4)
    saved = ('unique', 0xa5d00, 4)
    return (('COPY', saved, (_EAX,)),
            ('COPY', _EAX, (other,)),
            ('COPY', other, (saved,)))


# Only the witnessed unprefixed encodings. 90 (NOP), ModRM exchanges
# and memory exchanges are not short accumulator exchanges here.
_XCHG = {op: _exchange((op & 7) * 4) for op in (0x91, 0x94)}


def _same(actual, expected):
    if type(expected) is tuple:
        return (type(actual) in (list, tuple) and len(actual) == len(expected)
                and all(_same(a, e) for a, e in zip(actual, expected)))
    # Numeric equality alone accepts floats and bools as offsets or widths.
    return type(actual) is type(expected) and actual == expected


def lower(row, raw, widths):
    require(type(row) in (list, tuple) and len(row) == 4, 'scan-swap:record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and size in (1, 5)
            and TEXT[0] <= va and va + size <= TEXT[1], 'scan-swap:extent')
    require(type(raw) is bytes and len(raw) == size and type(widths) is bytes, 'scan-swap:evidence')
    require(type(form) is str and form in FORMS, 'scan-swap:form')
    if form == 'BSR':
        require(raw == b'\x0f\xbd\x44\x24\x10', 'bsr:encoding')
        require(widths == b'\x04\x04', 'bsr:selectors')
        require(_same(ops, _BSR), 'bsr:graph')
        stmt = 'whole::bsr_mem32<0>(s,u32(s.reg(16,4)+0x10u));'
    else:
        require(size == 1 and raw[0] in _XCHG, 'xchg:encoding')
        require(not widths, 'xchg:selectors')
        require(_same(ops, _XCHG[raw[0]]), 'xchg:graph')
        stmt = f'whole::xchg_reg32<0,{(raw[0] & 7) * 4}>(s);'
    return [stmt, 's.retire();']
