"""Unprefixed IA-32 ADC/SBB: derive the complete W6 raw P-Code from the bytes.

The repeated LOADs below are required evidence, not repeated guest transfers.
A non-LOCK arithmetic operand has a single pre-write value; reads following
its STORE refer to the result. Step checks one read and stages at most one write.
"""
from emit import BASE, RAM, TEXT, constant, require


FORMS = frozenset({'ADC', 'SBB'})
_CF, _PF, _ZF, _SF, _OF = (['register', off, 1] for off in (512, 514, 518, 519, 523))
_U32 = 0xffffffff


def _reg(index, width):
    # In the unprefixed byte register bank 4..7 select AH..BH, not SP..DI.
    off = 4 * (index & 3) + (index >> 2) if width == 1 else 4 * index
    return ['register', off, width]


def _imm(value, width=4):
    return ['const', value, width]


def _temp(offset, width):
    return ['unique', offset, width]


def _memory(tail, mod, rm, width, writing, ops):
    """Return the raw r/m varnode, indirect pointer (if any), and checked EA expression."""
    if mod == 0 and rm == 5:
        require(len(tail) == 4, 'carry-absolute-size')
        address = int.from_bytes(tail, 'little')
        require(address + width <= 1 << 32, 'carry-absolute-wrap')
        return ['ram', address, width], None, constant(address)

    # W6 only uses SIB 24 (ESP, no index). The two address templates differ
    # in input order and in the exact unique occupied by the sum.
    sib = rm == 4
    if sib:
        require(tail[:1] == b'\x24', 'carry-sib')
        tail = tail[1:]
    require(len(tail) == (0, 1, 4)[mod], 'carry-displacement-size')
    pointer = _reg(rm, 4)
    ea = f's.reg({pointer[1]},4)'
    if mod:
        disp = int.from_bytes(tail, 'little', signed=True) & _U32
        inputs = [_imm(disp), pointer] if sib else [pointer, _imm(disp)]
        offsets = (0x7600, 0x7f00) if sib else (0x6600, 0x6800)
        pointer = _temp(offsets[mod - 1], 4)
        ops.append(['INT_ADD', pointer, inputs])
        ea = f'u32({ea}+{constant(disp)})'
    slot = (0xa100 if width == 1 else 0xa300) if writing else 0x17200
    return _temp(slot, width), pointer, ea


def _operands(data, form, ops):
    opcode, modrm = data[:2]
    mod, reg, rm = modrm >> 6, (modrm >> 3) & 7, modrm & 7
    tail = data[2:]
    if opcode in (0x81, 0x83):
        require(reg == (2 if form == 'ADC' else 3), 'carry-immediate-group')
        require(opcode == 0x83 or (form == 'ADC' and mod == 3), 'carry-immediate-form')
        count = 4 if opcode == 0x81 else 1
        require(len(tail) >= count, 'carry-missing-immediate')
        other = _imm(int.from_bytes(tail[-count:], 'little', signed=True) & _U32)
        tail = tail[:-count]
        width, writing = 4, True
    else:
        require(opcode in ((0x10, 0x11, 0x13) if form == 'ADC' else (0x1a, 0x1b)), 'carry-opcode')
        width, writing = (4 if opcode & 1 else 1), not (opcode & 2)
        require(not writing or mod != 3, 'carry-rm-destination')
        require(opcode != 0x1a or mod == 3, 'carry-byte-source')
        other = _reg(reg, width)
    if mod == 3:
        require(not tail, 'carry-register-size')
        operand, pointer, ea = _reg(rm, width), None, None
    else:
        operand, pointer, ea = _memory(tail, mod, rm, width, writing, ops)
    dst, src = (operand, other) if writing else (other, operand)
    return dst, src, pointer, ea


def _arithmetic(ops, form, dst, src, pointer):
    width = dst[2]
    if form == 'ADC':
        base, carry, overflow, arithmetic = 0x48100, 'INT_CARRY', 'INT_SCARRY', 'INT_ADD'
    else:
        base, carry, overflow, arithmetic = 0x48c00, 'INT_LESS', 'INT_SBORROW', 'INT_SUB'
    old_cf, partial = _temp(base, width), _temp(base + 0x400, width)
    cf2, of2 = _temp(base + 0x500, 1), _temp(base + 0x700, 1)
    low, count, odd = _temp(0x49800, width), _temp(0x49900, 1), _temp(0x49a00, 1)

    # A raw instruction saves CF *before* replacing it with the first-stage
    # carry. The same saved bit participates in all three second-stage ops.
    ops.append(['COPY' if width == 1 else 'INT_ZEXT', old_cf, [_CF]])
    indirect_dst = dst[0] == 'unique'
    for code, out in ((carry, _CF), (overflow, _OF), (arithmetic, partial)):
        if pointer is not None:
            ops.append(['LOAD', dst if indirect_dst else src, [RAM, pointer]])
        ops.append([code, out, [dst, src]])
    ops.extend([[carry, cf2, [partial, old_cf]],
                ['BOOL_OR', _CF, [_CF, cf2]],
                [overflow, of2, [partial, old_cf]],
                ['BOOL_XOR', _OF, [_OF, of2]],
                [arithmetic, dst, [partial, old_cf]]])
    if indirect_dst:
        ops.append(['STORE', None, [RAM, pointer, dst]])
    for code, out, mask in (('INT_SLESS', _SF, 0), ('INT_EQUAL', _ZF, 0), ('INT_AND', low, 255)):
        if indirect_dst:
            ops.append(['LOAD', dst, [RAM, pointer]])
        ops.append([code, out, [dst, _imm(mask, width)]])
    ops.extend([['POPCOUNT', count, [low]],
                ['INT_AND', odd, [count, _imm(1, 1)]],
                ['INT_EQUAL', _PF, [odd, _imm(0, 1)]]])


def _same(expected, actual):
    # Indexed JSON: bools and floating-point values are not integer offsets.
    if type(expected) is not type(actual):
        return False
    if type(expected) is list:
        return len(expected) == len(actual) and all(_same(a, b) for a, b in zip(expected, actual))
    return expected == actual


def lower(row, image, widths):
    """Operations.intern body, after its normal Step constructor. Refuse any unmatched effect."""
    require(type(row) in (list, tuple) and len(row) == 4, 'carry-record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and 2 <= size <= 7
            and TEXT[0] <= va and va + size <= TEXT[1], 'carry-extent')
    require(type(form) is str and form in FORMS, 'carry-form')
    require(type(image) is bytes and type(widths) is bytes, 'carry-evidence')
    data = image[va - BASE:va - BASE + size]
    require(len(data) == size, 'carry-encoding')
    expected = []
    dst, src, pointer, ea = _operands(data, form, expected)
    _arithmetic(expected, form, dst, src, pointer)
    selectors = 0 if pointer is None else (7 if dst[0] == 'unique' else 3)
    require(widths == b'\x04' * selectors, 'carry-ram-selectors')
    require(_same(expected, ops), 'carry-pcode')

    # Emit only byte-derived operands. carry_ops.hpp snapshots known CF and
    # computes all flags, including AF (absent from the listing), before commit.
    op = 'add' if form == 'ADC' else 'subtract'
    width = dst[2]
    helper, target = ('reg', dst[1]) if dst[0] == 'register' else ('mem', ea)
    if src[0] == 'const':
        source = constant(src[1])
    elif src[0] == 'register':
        source = f's.reg({src[1]},{width})'
    else:
        source = f's.load({ea},{width})'
    return [f'carry_{helper}<Carry::{op},{width}>(s,{target},{source});', 's.retire();']
