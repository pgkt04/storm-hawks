"""Match the observed FISTP m32/m64 encodings and complete typed W17 store/pop signatures."""
from dataclasses import dataclass

import x87_shapes as ir
from emit import TEXT, Refuse, require
from scalar_shape import address


FORMS = frozenset(('FISTP',))
_ESP = ('register', 16, 4)
# Opcode, ModR/M and SIB are all fixed. Remaining bytes encode a signed
# displacement. Do not generalize DB /3 to every addressing mode or DF to /3.
_ENCODINGS = {b'\xdb\x5c\x24': (4, 4),  # m32, [ESP+disp8]
              b'\xdf\x3c\x24': (3, 8),  # m64, [ESP]
              b'\xdf\x7c\x24': (4, 8),  # m64, [ESP+disp8]
              b'\xdf\xbc\x24': (7, 8)}  # m64, [ESP+disp32]


@dataclass(frozen=True)
class StoreInteger:
    address: ir.Address
    width: int
    fip_op: int
    round_op: int
    trunc_op: int
    memory_op: int

    @property
    def pop_ops(self):
        """For lane i, pop_ops[i] is the ordinal of COPY ST(i) <- ST(i+1)."""
        return range(self.round_op + 1, self.trunc_op)


def decode(row, encoding, widths):
    """Check a single record against its byte slice and explicit selector-width slice."""
    require(ir.vector(row, 4), 'fistp:record')
    va, size, form, ops = row
    require(ir.uint(va, 32) and type(size) is int and size in (3, 4, 7)
            and TEXT[0] <= va and va + size <= TEXT[1], 'fistp:extent')
    require(type(form) is str and form == 'FISTP', 'fistp:mnemonic')
    require(type(encoding) is bytes and len(encoding) == size, 'fistp:bytes')
    entry = _ENCODINGS.get(encoding[:3])
    require(entry is not None and entry[0] == size, 'fistp:encoding')
    width = entry[1]
    require(type(widths) is bytes and widths == b'\x04', 'fistp:selector-width')
    disp = int.from_bytes(encoding[3:], 'little', signed=True) & ir.U32
    try:
        cur = ir._Cursor(ops, widths, max_ops=12)
        # The SIB displacement is the LEFT input in these records. With no
        # displacement the STORE consumes ESP itself, not a fabricated ADD.
        ptr = _ESP if size == 3 else cur.temp('INT_ADD', 4, ir.imm(disp), _ESP)
        fip = cur.i
        cur.eat('COPY', ir.FIP, ir.imm(va))
        rnd = cur.i
        value = cur.temp('ROUND', 10, ir.ST[0])
        for lane in range(7):
            cur.eat('COPY', ir.ST[lane], ir.ST[lane+1])
        trunc = cur.i
        word = cur.temp('TRUNC', width, value)
        mem = cur.i
        cur.eat('STORE', None, ir.imm(ir.RAM_ID), ptr, word)
        require(cur.i == len(cur.ops), 'fistp:trailing-effects')
    except ir.Rejected as error:
        raise Refuse('fistp:' + str(error)) from error
    return StoreInteger(ir.Address(_ESP[1], None, 1, disp), width, fip, rnd, trunc, mem)


def lower(row, encoding, widths):
    """Emit a checked, transactional host call inside the already-created Step."""
    plan = decode(row, encoding, widths)
    args = f'Insn{{pc,{row[1]}}},{plan.fip_op},{plan.round_op},{plan.memory_op},{address(plan.address)}'
    return [f'const Status status=m.x87.with_memory(m.ram).fistp_m{plan.width*8}({args});',
            'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();']
