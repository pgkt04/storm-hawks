"""Lower x87 real FADD/FMUL/FSUB/FSUBR and their pop forms after checking bytes and all P-Code."""
from dataclasses import dataclass

import scalar_shape as scalar
import x87_shapes as ir
from emit import TEXT, Refuse, require


# ModRM.reg selects the operation. DC and DE register forms exchange /4 and /5:
# DC E0+i is FSUBR ST(i),ST(0) and DC E8+i is FSUB ST(i),ST(0).
_TO_ST0 = {0: 'FADD', 1: 'FMUL', 4: 'FSUB', 5: 'FSUBR'}
_TO_STI = {0: 'FADD', 1: 'FMUL', 4: 'FSUBR', 5: 'FSUB'}
_REGISTER = {0xd8: _TO_ST0, 0xdc: _TO_STI, 0xde: {n: name + 'P' for n, name in _TO_STI.items()}}
_WIDTH = {0xd8: 4, 0xdc: 8}      # memory operand; DE memory is the integer FIxxx group
_CALC = {'FADD': ('FLOAT_ADD', 'add'), 'FMUL': ('FLOAT_MULT', 'multiply'), 'FSUB': ('FLOAT_SUB', 'subtract')}
FORMS = frozenset(name for group in _REGISTER.values() for name in group.values())


@dataclass(frozen=True)
class Arithmetic:
    op: str                   # pcode::FpOp enumerator
    reverse: bool             # src - dst instead of dst - src; subtraction only
    pop: bool
    dst: int                  # ST(i) as numbered BEFORE the instruction
    src: int | ir.Address     # ST(i) likewise, or guest memory
    width: int                # memory bytes; 0 for a register source
    fip_op: int
    calc_op: int
    convert_op: int | None    # memory forms only
    memory_op: int | None     # inline RAM: same position as the conversion


def decode(row, encoding, widths):
    """Check one indexed record, its exact bytes and its selector-width slice, or raise Refuse."""
    require(ir.vector(row, 4), 'x87-arith:record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and 2 <= size <= 7
            and TEXT[0] <= va and va + size <= TEXT[1], 'x87-arith:extent')
    require(type(encoding) is bytes and len(encoding) == size and type(widths) is bytes, 'x87-arith:evidence')
    opcode, modrm = encoding[0], encoding[1]
    register = modrm >= 0xc0
    width = 0 if register else _WIDTH.get(opcode, 0)
    require(register or width, 'x87-arith:encoding')
    name = (_REGISTER.get(opcode, {}) if register else _TO_ST0).get(modrm >> 3 & 7)
    require(name is not None, 'x87-arith:encoding')
    require(type(form) is str and form == name, 'x87-arith:mnemonic')
    pop = name.endswith('P')
    # A pop into ST(0) would discard its own result. No site has it and X87Unit::Host refuses it.
    require(not pop or modrm & 7, 'x87-arith:pop-into-st0')
    code, op = _CALC[name[:4]]
    reverse = name.startswith('FSUBR')

    convert = memory = None
    # FMUL m64 alone writes FIP after the product. Every other form writes it
    # between the address computation and the operand read.
    late = width == 8 and op == 'multiply'
    try:
        cur = ir._Cursor(ops, widths)
        _, src, pointer = scalar.operands(encoding, 1, cur)
        dst = 0
        if register and opcode != 0xd8:
            dst, src = src, 0
        fip = cur.i
        if not late:
            cur.eat('COPY', ir.FIP, ir.imm(va))
        if register:
            value = ir.ST[src]
        else:
            memory = cur.i
            if src.absolute:
                require(src.disp + width <= ir.U32 + 1, 'x87-arith:absolute-wrap')
                raw = ('ram', src.disp, width)
            else:
                raw = cur.temp('LOAD', width, ir.imm(ir.RAM_ID), pointer)
            convert = cur.i
            value = cur.temp('FLOAT2FLOAT', 10, raw)
        # Operand order is evidence even where the operation is commutative:
        # the listing puts ST(0) first in FADDP and FMULP.
        inputs = (value, ir.ST[dst]) if reverse or (pop and op != 'subtract') else (ir.ST[dst], value)
        calc = cur.i
        cur.eat(code, ir.ST[dst], *inputs)
        if late:
            fip = cur.i
            cur.eat('COPY', ir.FIP, ir.imm(va))
        if pop:
            for lane in range(7):
                cur.eat('COPY', ir.ST[lane], ir.ST[lane + 1])
        require(cur.i == len(cur.ops), 'x87-arith:trailing-effects')
    except ir.Rejected as error:
        raise Refuse('x87-arith:' + str(error)) from error
    return Arithmetic(op, reverse, pop, dst, src, width, fip, calc, convert, memory)


def lower(row, encoding, widths):
    """Body for Operations.intern after Step construction. The host commits or changes nothing."""
    plan = decode(row, encoding, widths)
    where = f'Insn{{pc,{len(encoding)}}},{plan.fip_op},{plan.calc_op}'
    op, reverse = f'pcode::FpOp::{plan.op}', str(plan.reverse).lower()
    if plan.width:
        call = (f'binary_mem({where},{plan.convert_op},{plan.memory_op},{scalar.address(plan.src)},'
                f'{plan.width},{op},{reverse})')
    else:
        call = f'binary({where},{op},{plan.dst},{plan.src},{reverse},{str(plan.pop).lower()})'
    return [f'const Status status=m.x87.with_memory(m.ram).{call};',
            'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();']
