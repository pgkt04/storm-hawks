"""Recognize only the flat IA32 REP MOVS/STOS forms witnessed in the typed W6 listing."""
from typing import NamedTuple

from emit import RAM, require


class Form(NamedTuple):
    encoding: bytes
    width: int
    dest_temp: int
    source_temp: int | None   # absent => STOS, not a source memory access


FORMS = {
    'MOVSB.REP': Form(b'\xf3\xa4', 1, 86016, 76032),
    'MOVSD.REP': Form(b'\xf3\xa5', 4, 92672, 82688),
    'STOSW.REP': Form(b'\x66\xf3\xab', 2, 89344, None),
    'STOSD.REP': Form(b'\xf3\xab', 4, 92672, None),
}
ECX, ESI, EDI = (['register', n, 4] for n in (4, 24, 28))
DF = ['register', 522, 1]
_PC, _NEXT = object(), object()


def _unique(offset, size=4):
    return ['unique', offset, size]


def _const(n):
    return ['const', n, 4]


def _advance(reg, temp, width):
    old, up, df, twice = (_unique(temp + 256*i) for i in range(4))
    return [['COPY', old, [reg]],
            ['INT_ADD', up, [reg, _const(width)]],
            ['INT_ZEXT', df, [DF]],
            ['INT_MULT', twice, [_const(2*width), df]],
            ['INT_SUB', reg, [up, twice]]]


def _template(form):
    width, dest, src = form.width, form.dest_temp, form.source_temp
    empty = _unique(103168, 1)
    ops = [['INT_EQUAL', empty, [ECX, _const(0)]],
           ['CBRANCH', None, [['ram', _NEXT, 4], empty]],
           ['INT_SUB', ECX, [ECX, _const(1)]],
           *_advance(EDI, dest, width)]
    if src is not None:
        ops.extend(_advance(ESI, src, width))
        value = _unique(src + 1280, width)
        ops.append(['LOAD', value, [RAM, _unique(src)]])
    else:
        value = ['register', 0, width]  # AX or EAX
    out = _unique(dest + 1280, width)
    return [*ops, ['COPY', out, [value]], ['STORE', None, [RAM, _unique(dest), out]],
            ['BRANCH', None, [['ram', _PC, 4]]]]


_TEMPLATES = {name: _template(form) for name, form in FORMS.items()}


def _matches(expected, actual, pc, resume):
    if expected is _PC:
        expected = pc
    elif expected is _NEXT:
        expected = resume
    # Input is JSON. In particular true or 1.0 must not match an integer 1.
    if type(actual) is not type(expected):
        return False
    if type(expected) is list:
        return len(actual) == len(expected) and all(
            _matches(x, y, pc, resume) for x, y in zip(expected, actual))
    return expected == actual


def check(row, raw, widths):
    """Check one row against its own image slice and memory-selector sidecar slice."""
    require(type(row) in (tuple, list) and len(row) == 4, 'rep-string-row')
    pc, size, name, ops = row
    require(type(name) is str and name in FORMS, 'rep-string-form')
    form = FORMS[name]
    require(type(size) is int and size == len(form.encoding) and type(raw) is bytes
            and raw == form.encoding, 'rep-string-encoding')
    require(type(pc) is int and 0 <= pc <= 0xffffffff - size, 'rep-string-address')
    require(type(widths) is bytes and widths == (b'\x04' if form.source_temp is None else b'\x04\x04'),
            'rep-string-selector-width')
    require(_matches(_TEMPLATES[name], ops, pc, pc+size), 'rep-string-shape')
    return form


def lower(row, raw, widths, owner):
    """Emit a same-owner transfer after one budgeted element or zero-count retirement."""
    form = check(row, raw, widths)
    require(type(owner) is int and 0 <= owner <= 0xffffffff, 'rep-string-owner')
    pc, size = row[:2]
    helper = 'store_string' if form.source_temp is None else 'move_string'
    return f'return branch({owner:#x},{pc:#x},{pc+size:#x},{helper}<{form.width}>(m,{pc:#x}));'
