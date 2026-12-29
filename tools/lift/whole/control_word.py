"""Prove the observed unprefixed x87 m16 control-word shapes before host lowering."""
from dataclasses import dataclass

import x87_shapes as ir
from emit import TEXT, Refuse, require
from scalar_shape import address


FORMS = frozenset(('FLDCW', 'FNSTCW'))
# D9 /5 (load) or /7 (nonwaiting store); only the observed [ESP+disp] families.
# Prefixes (including WAIT), register operands and other SIBs are not covered.
_ENCODINGS = {b'\xd9\x6c\x24': ('FLDCW', 4), b'\xd9\xac\x24': ('FLDCW', 7),
              b'\xd9\x7c\x24': ('FNSTCW', 4)}
_FCW = ('register', 0x10a0, 2)
_ESP = ('register', 16, 4)


@dataclass(frozen=True)
class ControlWord:
    method: str
    address: ir.Address
    memory_op: int


def decode(row, encoding, widths):
    """Validate indexed row, exact byte slice and explicit selector sidecar, or raise Refuse."""
    require(ir.vector(row, 4), 'control-word:record')
    va, size, form, ops = row
    require(ir.uint(va, 32) and type(size) is int and size in (4, 7)
            and TEXT[0] <= va and va + size <= TEXT[1], 'control-word:extent')
    require(type(form) is str and form in FORMS and type(encoding) is bytes
            and len(encoding) == size and _ENCODINGS.get(encoding[:3]) == (form, size),
            'control-word:encoding')
    require(type(widths) is bytes and widths == b'\x04', 'control-word:selector-width')
    disp = int.from_bytes(encoding[3:], 'little', signed=True) & ir.U32
    try:
        cur = ir._Cursor(ops, widths, node_widths=(2, 4))
        ptr = cur.temp('INT_ADD', 4, ir.imm(disp), _ESP)
        if form == 'FLDCW':
            memory_op = cur.i
            word = cur.temp('LOAD', 2, ir.imm(ir.RAM_ID), ptr)
            cur.eat('COPY', _FCW, word)
            method = 'fldcw_m16'
        else:
            word = cur.temp('COPY', 2, _FCW)
            memory_op = cur.i
            cur.eat('STORE', None, ir.imm(ir.RAM_ID), ptr, word)
            method = 'fnstcw_m16'
        # None of these control operations updates FIP, not even implicitly.
        require(cur.i == len(cur.ops), 'control-word:trailing-effects')
    except ir.Rejected as error:
        raise Refuse('control-word:' + str(error)) from error
    return ControlWord(method, ir.Address(_ESP[1], None, 1, disp), memory_op)


def lower(row, encoding, widths):
    """Operation body for an existing Step. Never retire a refused access/control word."""
    plan = decode(row, encoding, widths)
    args = f'Insn{{pc,{row[1]}}},{plan.memory_op},{address(plan.address)}'
    return [f'const Status status=m.x87.with_memory(m.ram).{plan.method}({args});',
            'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();']
