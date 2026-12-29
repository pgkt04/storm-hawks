"""Closed unprefixed IA-32 CMOVcc shapes. No internal guest control transfer is emitted."""

# Exact register-form ModRM bytes present in the reviewed indexed export.
# Neither a mnemonic nor a CBRANCH ending at fallthrough grants a new shape.
_REGISTER = {
    'CMOVA':  (0x47, bytes.fromhex('c2 d9 da e9 ef f9')),
    'CMOVC':  (0x42, bytes.fromhex('f8')),
    'CMOVG':  (0x4f, bytes.fromhex('c1 c2 c5 c6 c8 ce d1 d8 f5 f7 f8 fd')),
    'CMOVGE': (0x4d, bytes.fromhex('f2')),
    'CMOVL':  (0x4c, bytes.fromhex('c1 c5 c6 c8 ca d0 d8 dd de e8 eb f0 fb fe')),
    'CMOVLE': (0x4e, bytes.fromhex('fa')),
    'CMOVNZ': (0x45, bytes.fromhex('d6 de e8 f8 fe')),
    'CMOVZ':  (0x44, bytes.fromhex('c7 f3 f9')),
}
FORMS = frozenset(_REGISTER)
_STACK = frozenset((bytes.fromhex('0f 44 5c 24 14'), bytes.fromhex('0f 44 44 24 04')))
_ABSOLUTE = bytes.fromhex('0f 44 0d 40 8d a1 00')


def _u(offset, size=1):
    return ('unique', offset, size)


def _r(offset, size=1):
    return ('register', offset, size)


_CF, _ZF, _SF, _OF = (_r(x) for x in (512, 518, 519, 523))
# Literal one-byte predicate signatures. The last value in each entry is
# the positive condition; the common tail explicitly negates it before
# skipping precisely one architectural destination write.
_CONDITION = {
    'CMOVA': ((('BOOL_OR', _u(98048), (_CF, _ZF)),
               ('BOOL_NEGATE', _u(98560), (_u(98048),))), _u(98560)),
    'CMOVC': ((), _CF),
    'CMOVG': ((('BOOL_NEGATE', _u(101632), (_ZF,)),
               ('INT_EQUAL', _u(101888), (_OF, _SF)),
               ('BOOL_AND', _u(102400), (_u(101632), _u(101888)))), _u(102400)),
    'CMOVGE': ((('INT_EQUAL', _u(100608), (_OF, _SF)),), _u(100608)),
    'CMOVL': ((('INT_NOTEQUAL', _u(100096), (_OF, _SF)),), _u(100096)),
    'CMOVLE': ((('INT_NOTEQUAL', _u(100864), (_OF, _SF)),
                ('BOOL_OR', _u(101376), (_ZF, _u(100864)))), _u(101376)),
    'CMOVNZ': ((('BOOL_NEGATE', _u(97280), (_ZF,)),), _u(97280)),
    'CMOVZ': ((), _ZF),
}


def _same(actual, expected):
    if type(expected) is tuple:
        return (type(actual) in (list, tuple) and len(actual) == len(expected)
                and all(_same(a, e) for a, e in zip(actual, expected)))
    # Do not accept bool/float aliases of integer widths, offsets or selectors.
    return type(actual) is type(expected) and actual == expected


def _statement(row, data, widths, extent):
    if type(row) not in (list, tuple) or len(row) != 4:
        return None
    pc, size, form, ops = row
    if (type(pc) is not int or type(size) is not int or size not in (3, 5, 7)
            or not extent[0] <= pc <= extent[1] - size
            or type(form) is not str or form not in FORMS or type(data) is not bytes
            or len(data) != size or type(widths) is not bytes):
        return None
    opcode, modrms = _REGISTER[form]
    if data[0] != 0x0f or data[1] != opcode:
        return None
    modrm = data[2]
    dst = ((modrm >> 3) & 7) * 4
    prefix, condition = _CONDITION[form]
    if size == 3 and modrm in modrms and not widths:
        src = 4 * (modrm & 7)
        source = _r(src, 4)
        stmt = f'cmov_reg<Cmov::{form[4:].lower()},{dst},{src}>(s);'
    elif data in _STACK and widths == b'\x04':
        # Exactly the two positive disp8 values; no general SIB decoder.
        disp = data[4]
        ea, source = _u(30208, 4), _u(94720, 4)
        prefix = (('INT_ADD', ea, (('const', disp, 4), _r(16, 4))),
                  ('LOAD', source, (('space', 'ram', 0), ea)))
        stmt = f'cmov_mem_z<{dst}>(s,u32(s.reg(16,4)+{disp:#x}u));'
    elif data == _ABSOLUTE and not widths:
        addr = int.from_bytes(data[3:], 'little')
        source = ('ram', addr, 4)
        stmt = f'cmov_mem_z<{dst}>(s,{addr:#x}u);'
    else:
        return None
    saved, skip = _u(395008, 4), _u(395264)
    expected = prefix + (('COPY', saved, (source,)), ('BOOL_NEGATE', skip, (condition,)),
                         ('CBRANCH', None, (('ram', pc + size, 4), skip)),
                         ('COPY', _r(dst, 4), (saved,)))
    return stmt if _same(ops, expected) else None


def lower(row, encoding, widths):
    from emit import TEXT, require
    stmt = _statement(row, encoding, widths, TEXT)
    require(stmt is not None, 'cmov-signature')
    return [stmt, 's.retire();']
