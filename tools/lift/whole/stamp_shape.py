"""Match the unprefixed IA-32 RDTSC and its entire indexed raw graph."""
from cmov_shape import _same
from emit import TEXT, require


FORMS = frozenset({'RDTSC'})
_ENCODING = b'\x0f\x31'
_COUNTER = ('unique', 577024, 8)
# A userop selector, not an argument or an instruction to run a host userop.
_GRAPH = (('CALLOTHER', _COUNTER, (('const', 76, 4),)),
          ('SUBPIECE', ('register', 8, 4), (_COUNTER, ('const', 4, 4))),
          ('SUBPIECE', ('register', 0, 4), (_COUNTER, ('const', 0, 4))))


def lower(row, raw, widths):
    """Check literal shape only. The checked guest counter service owns retirement."""
    require(type(row) in (tuple, list) and len(row) == 4, 'rdtsc-record')
    va, size, form, ops = row
    require(type(form) is str and form == 'RDTSC', 'rdtsc-form')
    require(type(va) is int and type(size) is int and size == len(_ENCODING)
            and TEXT[0] <= va and va + size <= TEXT[1], 'rdtsc-extent')
    require(type(raw) is bytes and raw == _ENCODING, 'rdtsc-encoding')
    require(type(widths) is bytes and not widths, 'rdtsc-selectors')
    require(_same(ops, _GRAPH), 'rdtsc-pcode')
    return ['guest_rdtsc(m,s,pc);']
