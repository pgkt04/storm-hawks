"""Lower real x87 addition, multiplication, subtraction and division after matching bytes and typed P-Code."""
from dataclasses import dataclass

import scalar_shape as scalar
import x87_shapes as ir
from emit import TEXT, Refuse, require


# DC/DE register encodings reverse the sense of /4 vs /5 and /6 vs /7:
# DE F0+i is FDIVRP ST(i),ST(0); DE F8+i is FDIVP ST(i),ST(0).
_TO_ST0 = {0: 'FADD', 1: 'FMUL', 4: 'FSUB', 5: 'FSUBR', 6: 'FDIV', 7: 'FDIVR'}
_TO_STI = {0: 'FADD', 1: 'FMUL', 4: 'FSUBR', 5: 'FSUB', 6: 'FDIVR', 7: 'FDIV'}
_REGISTER = {0xd8: _TO_ST0, 0xdc: _TO_STI, 0xde: {n: name + 'P' for n, name in _TO_STI.items()}}
_WIDTH = {0xd8: 4, 0xdc: 8}      # memory operand; DE memory is the integer FIxxx group
_CALC = {'FADD': ('FLOAT_ADD', 'add'), 'FMUL': ('FLOAT_MULT', 'multiply'),
         'FSUB': ('FLOAT_SUB', 'subtract'), 'FDIV': ('FLOAT_DIV', 'divide')}
FORMS = frozenset(name for group in _REGISTER.values() for name in group.values())

# Exact opcode/ModR/M pairs in the pinned divide census (D8/DC memory or
# register; DE register only). In particular no ST(0) self-alias, no DC /6
# register form, and no indexed SIB. Displacements bind to typed IR below.
_DIV_MODRM = {
    0xd8: bytes.fromhex('31 35 70 71 72 73 74 75 76 77 b0 b4 b6 b7 3c 3d 7b 7c 7e 7f be f1 f2 f9 fd'),
    0xdc: bytes.fromhex('35 74 76 b6 38 3c 3d 7c bc f9'),
    0xde: bytes.fromhex('f1 f2 f3 f4 f6 f9 fa fb'),
}
# The pinned exporter uses these unique-space identities, in addition to the
# width and def-use checks below. Do not grant an unknown exporter signature.
_DIV_EA_TEMP = {(1, False): 0x6600, (1, True): 0x7600, (2, False): 0x6800, (2, True): 0x7f00}
_DIV_TEMPS = {(4, False): (0xa900, 0xabb00), (4, True): (0xa900, 0xac700),
              (8, False): (0xaa00, 0xabd00), (8, True): (0xaa00, 0xac900)}


@dataclass(frozen=True)
class Arithmetic:
    op: str                   # pcode::FpOp enumerator
    reverse: bool             # exchange arithmetic inputs, never change the destination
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
    reverse = name.startswith(('FSUBR', 'FDIVR'))
    if op == 'divide':
        require(modrm in _DIV_MODRM[opcode], 'x87-arith:unwitnessed-divide')
        if not register and modrm & 7 == 4:
            require(size >= 3 and encoding[2] == 0x24, 'x87-arith:divide-sib')

    convert = memory = None
    # FMUL m64 alone writes FIP after the product. Every other form writes it
    # between the address computation and the operand read.
    late = width == 8 and op == 'multiply'
    try:
        cur = ir._Cursor(ops, widths)
        _, src, pointer = scalar.operands(encoding, 1, cur)
        if op == 'divide' and not register:
            # Every disp8/disp32+base uses one explicit typed ADD; neither
            # [base] nor inline absolute RAM has an address operation.
            mode = modrm >> 6
            require(cur.i == int(mode != 0), 'x87-arith:divide-address-ops')
            if mode:
                require(pointer == ('unique', _DIV_EA_TEMP[mode, modrm & 7 == 4], 4), 'x87-arith:divide-address-temp')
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
            if op == 'divide':
                load_temp, wide_temp = _DIV_TEMPS[width, reverse]
                require((src.absolute or raw == ('unique', load_temp, width)) and value == ('unique', wide_temp, 10),
                        'x87-arith:divide-source-temps')
        # Operand order is evidence even where the operation is commutative:
        # the listing puts ST(0) first in FADDP and FMULP.
        inputs = (value, ir.ST[dst]) if reverse or (pop and op in ('add', 'multiply')) else (ir.ST[dst], value)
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
