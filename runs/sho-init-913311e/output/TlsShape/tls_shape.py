"""W5 x86 guest TLS evidence predicates. They do not fetch RAM, run p-code or grant a site."""

# Ghidra register-space byte offsets (not machine code register ordinals).
FORMS = {bytes.fromhex(raw): reg for raw, reg in (
    ('64a12c000000', 0), ('648b0d2c000000', 4),
    ('648b152c000000', 8), ('648b2d2c000000', 20))}
REGS = ('EAX', 'ECX', 'EDX', 'EBX', 'ESP', 'EBP', 'ESI', 'EDI')
RAM = ['const', 417, 4]   # W5 LOAD space id and restored varnode width (from widths sidecar)
FS_BASE = ['register', 0x110, 4]
INDEX_VA = 0xa6b0f4
TEB, VECTOR, BLOCK, BLOCK_BYTES = 0x7ffde000, 0x7ffdb000, 0x7ffda000, 0x68


def _node(n, kind, width):
    return (type(n) is list and len(n) == 3 and n[0] == kind and type(n[1]) is int and
            type(n[2]) is int and n[2] == width and 0 <= n[1] <= 0x100000000 - width)


def _same(n, expected):
    return _node(n, expected[0], expected[2]) and n == expected


def _gpr(n):
    return _node(n, 'register', 4) and n[1] in range(0, 32, 4)


def _unique(*nodes):
    return (all(_node(n, 'unique', 4) for n in nodes) and
            all(abs(a[1] - b[1]) >= 4 for i, a in enumerate(nodes) for b in nodes[:i]))


def vector_load(size, mnemonic, ops, encoded):
    """Return the destination register-space offset, including zero for EAX, or None.

    Caller supplies original PE instruction bytes and width-restored listing operands.
    The four signatures are encoding/semantic shapes, not address exceptions. Refuse
    stores, segment selectors, implicit reads, other registers/forms and extra effects.
    """
    if type(encoded) is not bytes or type(size) is not int or size != len(encoded) or mnemonic != 'MOV':
        return None
    expected = FORMS.get(encoded)
    if expected is None:
        return None
    match ops:
        case [['INT_ADD', ptr, [fs, disp]], ['LOAD', value, [space, via]], ['COPY', dst, [source]]]:
            if (_same(fs, FS_BASE) and _same(disp, ['const', 0x2c, 4]) and _same(space, RAM) and
                    _unique(ptr, value) and _same(via, ptr) and _same(source, value) and
                    _gpr(dst) and dst[1] == expected):
                return expected
    return None


def index_load(record):
    """Witness only: direct guest .data dword -> full GPR."""
    match record:
        case [_, size, 'MOV', [['COPY', dst, [src]]]] if _gpr(dst) and _same(src, ['ram', INDEX_VA, 4]):
            if type(size) is int and (size == 6 or (size == 5 and dst[1] == 0)):
                return dst[1]
    return None


def indexed_slot_load(record, vector_reg, index_reg):
    """Witness only: same GPR definitions, full scale/add/LOAD/COPY with no other effects."""
    if vector_reg == index_reg or index_reg is None or vector_reg is None:
        return None
    match record:
        case [_, size, 'MOV', [
            ['INT_MULT', scaled, [idx, scale]], ['INT_ADD', ptr, [base, times]],
            ['LOAD', value, [space, via]], ['COPY', dst, [source]]]]:
            if (type(size) is int and size in (3, 4) and _same(scale, ['const', 4, 4]) and
                    _gpr(idx) and idx[1] == index_reg and _gpr(base) and base[1] == vector_reg and
                    _unique(scaled, ptr, value) and _same(times, scaled) and _same(via, ptr) and
                    _same(space, RAM) and _same(source, value) and _gpr(dst)):
                return dst[1]
    return None


def checked_slot(fs_base, vector, index):
    if (type(fs_base) is int and fs_base == TEB and type(vector) is int and vector == VECTOR and
            type(index) is int and index == 0):
        return VECTOR
    return None


def checked_range(block, offset, size):
    if (type(block) is int and block == BLOCK and type(offset) is int and 0 <= offset < BLOCK_BYTES and
            type(size) is int and 0 < size <= BLOCK_BYTES - offset):
        return BLOCK + offset
    return None
