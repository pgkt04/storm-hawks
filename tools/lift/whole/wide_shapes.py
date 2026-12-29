"""Unprefixed IA-32 F7 /4, /6 and /7, r/m32 only. Match the complete indexed graph."""
from dataclasses import dataclass

from emit import TEXT, Refuse, constant, require
import x87_shapes as ir


_GROUP = {'MUL': 4, 'DIV': 6, 'IDIV': 7}
FORMS = frozenset(_GROUP)
_EAX, _EDX = ('register', 0, 4), ('register', 8, 4)
_CF, _OF = ('register', 512, 1), ('register', 523, 1)
_ZERO = ir.imm(0)


@dataclass(frozen=True, slots=True)
class Source:
    # No displacement: register direct. No register: inline absolute RAM.
    # Both fields present: a 32-bit effective address, not host memory.
    reg: int | None
    disp: int | None

    def read(self):
        if self.disp is None:
            return f's.reg({self.reg},4)'
        address = constant(self.disp)
        if self.reg is not None:
            address = f'u32(s.reg({self.reg},4)+{address})'
        return f's.load({address},4)'


def _u(offset, width=8):
    return ('unique', offset, width)


def _operand(cur, form, data):
    mod, rm = data[1] >> 6, data[1] & 7
    reg = ('register', 4 * rm, 4)
    if mod == 3:
        require(len(data) == 2, 'wide:register-extent')
        return Source(reg[1], None), reg, None
    if mod == 0:
        # The sole witnessed mod=00 form uses inline RAM, not LOAD.
        require(form == 'DIV' and rm == 5 and len(data) == 6, 'wide:absolute')
        disp = int.from_bytes(data[2:], 'little')
        require(disp <= 0xfffffffc, 'wide:absolute-wrap')
        return Source(None, disp), ('ram', disp, 4), None

    sib = rm == 4
    start = 3 if sib else 2
    count = 1 if mod == 1 else 4
    require(len(data) == start + count, 'wide:displacement-extent')
    require(not sib or (mod == 1 and data[2] == 0x24), 'wide:sib')
    disp = int.from_bytes(data[start:], 'little', signed=True) & 0xffffffff
    pointer = _u(0x7600 if sib else (0x6600 if mod == 1 else 0x6800), 4)
    args = (ir.imm(disp), reg) if sib else (reg, ir.imm(disp))
    cur.eat('INT_ADD', pointer, *args)
    return Source(reg[1], disp), _u(0x17200, 4), pointer


def _graph(cur, form, rhs, pointer):
    if form == 'MUL':
        cur.eat('INT_ZEXT', _u(0x81d00), _EAX)
    if pointer is not None:
        cur.eat('LOAD', rhs, ir.imm(ir.RAM_ID), pointer)
    if form == 'MUL':
        left, right, product = _u(0x81d00), _u(0x81e00), _u(0x82000)
        cur.eat('INT_ZEXT', right, rhs)
        cur.eat('INT_MULT', product, left, right)
        cur.eat('SUBPIECE', _EDX, product, ir.imm(4))
        cur.eat('INT_NOTEQUAL', _CF, _EDX, _ZERO)
        cur.eat('COPY', _OF, _CF)
        cur.eat('SUBPIECE', _EAX, product, _ZERO)
        return

    signed = form == 'IDIV'
    base = 0x72900 if signed else 0x6ac00
    src, hi, shifted, lo, pair, quotient, rem = (
        _u(base + delta) for delta in (0, 0x100, 0x200, 0x300, 0x500, 0x700, 0xa00))
    cur.eat('INT_SEXT' if signed else 'INT_ZEXT', src, rhs)
    cur.eat('INT_ZEXT', hi, _EDX)
    cur.eat('INT_LEFT', shifted, hi, ir.imm(32))
    cur.eat('INT_ZEXT', lo, _EAX)
    cur.eat('INT_OR', pair, shifted, lo)
    cur.eat('INT_SDIV' if signed else 'INT_DIV', quotient, pair, src)
    cur.eat('SUBPIECE', _EAX, quotient, _ZERO)
    cur.eat('INT_SREM' if signed else 'INT_REM', rem, pair, src)
    cur.eat('SUBPIECE', _EDX, rem, _ZERO)


def decode(row, encoding, widths):
    """Static recognition only. Varnode sizes, aliases, use order and selector bytes are evidence."""
    require(ir.vector(row, 4), 'wide:record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and 2 <= size <= 6
            and TEXT[0] <= va and va + size <= TEXT[1], 'wide:extent')
    require(type(encoding) is bytes and len(encoding) == size and type(widths) is bytes, 'wide:evidence')
    require(type(form) is str and form in FORMS and encoding[0] == 0xf7
            and (encoding[1] >> 3 & 7) == _GROUP[form], 'wide:encoding')
    try:
        cur = ir._Cursor(ops, widths, node_widths=(1, 4, 8), max_ops=11)
        operand, rhs, pointer = _operand(cur, form, encoding)
        _graph(cur, form, rhs, pointer)
        require(cur.i == len(cur.ops), 'wide:trailing-effects')
    except ir.Rejected as error:
        raise Refuse('wide:pcode:' + str(error)) from error
    return operand


def lower(row, encoding, widths):
    operand = decode(row, encoding, widths)
    # Source (and any EA based on EAX/EDX) is captured by value before
    # the helper touches the output pair. A memory operand makes one checked
    # four-byte guest read, never a host access or writeback.
    return [f'whole::wide_integer<whole::Wide::{row[2].lower()}>(s,{operand.read()},pc);', 's.retire();']
