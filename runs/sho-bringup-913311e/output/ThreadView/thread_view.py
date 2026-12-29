"""Recognize complete x86 guest thread operands. No PC rules or instruction rewriting."""
from enum import IntEnum
from typing import NamedTuple


FS_OFFSET = ['register', 0x110, 4]
ESP = ['register', 0x10, 4]
RAM = ['space', 'ram', 0]
DWORD = 4


class Field(IntEnum):
    EXCEPTION_LIST = 0
    STACK_BASE = 4
    SELF = 0x18
    TLS_VECTOR = 0x2c


class Operand(NamedTuple):
    field: Field
    action: str
    register: int | None  # Ghidra GPR byte offset; PUSH has no explicit register

    @property
    def supported(self):
        # Identifying the TEB's TLS vector is not permission to synthesize it.
        return self.field != Field.TLS_VECTOR


def _offset(n):
    return type(n) is int and 0 <= n <= 0xffffffff - (DWORD - 1)


def _ram(node, ram_id, width):
    # The compressed export and Listing.instructions use different encodings.
    if ram_id is None:
        return node == RAM
    return type(ram_id) is int and node == ['const', ram_id, width]


def _access(ops, base, ram_id):
    """Return only whole-operand matches, including all def/use links and widths."""
    match ops:
        case [['INT_ADD', ['unique', a, 4] as addr, [origin, ['const', off, 4]]],
              ['LOAD', ['unique', t, 4] as temp, [space, via]],
              ['COPY', ['register', reg, 4], [value]]]:
            action = 'read'
        case [['INT_ADD', ['unique', a, 4] as addr, [origin, ['const', off, 4]]],
              ['COPY', ['unique', t, 4] as temp, [['register', reg, 4]]],
              ['STORE', None, [space, via, value]]]:
            action = 'write'
        case [['INT_ADD', ['unique', a, 4] as addr, [origin, ['const', off, 4]]],
              ['LOAD', ['unique', t, 4] as temp, [space, via]],
              ['COPY', ['unique', p, 4] as pushed, [value]],
              ['INT_SUB', dst, [src, ['const', 4, 4]]],
              ['STORE', None, [stack_space, ptr, saved]]]:
            if not (dst == src == ptr == ESP and saved == pushed and _ram(stack_space, ram_id, 8)
                    and _offset(p) and _offset(a) and _offset(t)
                    and min(abs(p - a), abs(p - t)) >= DWORD):
                return None
            action, reg = 'push', None
        case _:
            return None
    if not (origin == base and via == addr and value == temp and _ram(space, ram_id, 4)
            and _offset(a) and _offset(t) and abs(a - t) >= DWORD and _offset(off)):
        return None
    if action != 'push' and not (type(reg) is int and reg in range(0, 32, DWORD)):
        return None
    return off, action, reg


def thread_operand(size, form, ops, *, ram_id=None):
    """Classify one FS operand, or None. Require operand.supported before lowering."""
    found = _access(ops, FS_OFFSET, ram_id)
    if found is None:
        return None
    off, action, reg = found
    if action == 'push':
        if form != 'PUSH' or size != 7 or off != Field.EXCEPTION_LIST:
            return None
    elif form != 'MOV' or not (size == 7 or (size == 6 and reg == 0)):
        return None
    if off != Field.EXCEPTION_LIST and not (action == 'read' and off in (Field.SELF, Field.TLS_VECTOR)):
        return None
    return Operand(Field(off), action, reg)


def stack_base_use(previous, current, *, ram_id=None):
    """Static dependency only: adjacent MOV [FS:Self] -> MOV [same GPR+StackBase]."""
    va, size, form, ops = previous
    next_va, next_size, next_form, next_ops = current
    if va + size != next_va or next_form != 'MOV' or next_size != 3:
        return None
    source = thread_operand(size, form, ops, ram_id=ram_id)
    if source is None or source.field != Field.SELF:
        return None
    use = _access(next_ops, ['register', source.register, DWORD], ram_id)
    if use is None or use[:2] != (Field.STACK_BASE, 'read'):
        return None
    return Operand(Field.STACK_BASE, 'read', use[2])
