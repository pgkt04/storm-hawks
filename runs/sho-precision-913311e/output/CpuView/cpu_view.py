"""Recognize only unprefixed CPUID and its complete raw x86 P-Code expansion."""

FORM = 'CPUID'
_ENCODING = b'\x0f\xa2'


def _shape():
    # The exporter models CPUID as a local switch returning a pointer. This
    # is an instruction signature, not permission to issue a userop or LOAD.
    leaves = (0, 1, 2, 3, 4, 5, 6, 7, 9, 10, 11, 13, 15, 0x80000002, 0x80000003, 0x80000004)
    eax = ['register', 0, 4]
    result = ['unique', 411904, 4]
    ops = [['COPY', result, [['const', 0, 4]]]]
    for i, leaf in enumerate(leaves):
        condition = ['unique', 412160 + 256 * i, 1]
        ops.append(['INT_EQUAL', condition, [eax, ['const', leaf, 4]]])
        ops.append(['CBRANCH', None, [['const', 33, 4], condition]])

    # Default followed by the 16 cases. All local branches converge at op 67.
    for i in range(len(leaves) + 1):
        ops.append(['CALLOTHER', result, [['const', 45 + i, 4], eax]])
        ops.append(['BRANCH', None, [['const', 33 - 2 * i, 4]]])

    # The result order in this template is EAX, EBX, EDX, ECX.
    ram = ['space', 'ram', 0]
    ops.append(['LOAD', eax, [ram, result]])
    for i, register in enumerate((12, 8, 4)):
        address = ['unique', 420864 + 512 * i, 4]
        ops.append(['INT_ADD', address, [result, ['const', 4 * (i + 1), 4]]])
        ops.append(['LOAD', ['register', register, 4], [ram, address]])
    return ops


_RAW = _shape()


def _exact(value, expected):
    # Ordinary equality accepts booleans and floats in integer fields.
    if type(value) is not type(expected):
        return False
    if type(expected) is list:
        return len(value) == len(expected) and all(_exact(a, b) for a, b in zip(value, expected))
    return value == expected


def match(row, image, base, widths):
    """Check a flat-image row and its four RAM selector widths; caller enforces text and policy bounds."""
    if type(row) not in (list, tuple) or len(row) != 4:
        return False
    va, size, form, ops = row
    return (type(form) is str and form == FORM and type(size) is int and size == len(_ENCODING)
            and type(va) is int and type(base) is int and 0 <= base <= va <= (1 << 32) - size
            and type(image) in (bytes, bytearray) and image.startswith(_ENCODING, va - base)
            and type(widths) is bytes and widths == b'\x08\x08\x08\x08'
            and _exact(ops, _RAW))
