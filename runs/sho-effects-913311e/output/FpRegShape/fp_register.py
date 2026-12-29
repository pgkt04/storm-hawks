"""Lower x87 register-stack moves and sign operations after checking bytes and all P-Code.

Register operands only (ModRM.mod == 3). Memory FLD/FST/FSTP belong to x87_shapes.
"""
from dataclasses import dataclass

import x87_shapes as ir
from emit import TEXT, Refuse, require


# Documented encodings only. D9 D8+i, DD C8+i, DF C8+i, DF D0+i and DF D8+i are
# aliases that assemblers never emit; they are refused even with a matching name.
_STACK = {(0xd9, 0): ('FLD', 'fld_st'), (0xd9, 1): ('FXCH', 'fxch'),
          (0xdd, 2): ('FST', 'fst_st'), (0xdd, 3): ('FSTP', 'fstp_st')}
_SIGN = {b'\xd9\xe0': ('FCHS', 'fchs', 'FLOAT_NEG'), b'\xd9\xe1': ('FABS', 'fabs', 'FLOAT_ABS')}
FORMS = frozenset(name for name, *_ in (*_STACK.values(), *_SIGN.values()))


@dataclass(frozen=True)
class Register:
    method: str           # X87Unit::Host member
    i: int | None         # ST(i) as numbered BEFORE the instruction; None for sign operations
    fip_op: int | None    # None: FLD ST(i) P-Code without the architectural FIP update

    @property
    def delta(self):
        return {'fld_st': 1, 'fstp_st': -1}.get(self.method, 0)

    @property
    def st_read(self):
        """Operands that must be occupied. Lanes moved by a push or pop are not operands."""
        if self.method == 'fld_st':
            return 1 << self.i
        return 1 | (1 << self.i if self.method == 'fxch' else 0)


def applies(form, encoding):
    """Route on bytes: FLD, FST and FSTP names are shared with the memory forms."""
    return (form in FORMS and len(encoding) == 2
            and 0xd8 <= encoding[0] <= 0xdf and encoding[1] >= 0xc0)


def decode(row, encoding, widths):
    """Check one indexed record, its exact bytes and its (empty) selector slice, or raise Refuse."""
    require(ir.vector(row, 4), 'x87-reg:record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and size == 2
            and TEXT[0] <= va and va + size <= TEXT[1], 'x87-reg:extent')
    require(type(encoding) is bytes and len(encoding) == size
            and type(widths) is bytes and not widths, 'x87-reg:evidence')
    code = i = None
    if encoding in _SIGN:
        name, method, code = _SIGN[encoding]
    else:
        modrm = encoding[1]
        entry = _STACK.get((encoding[0], (modrm >> 3) & 7)) if modrm >= 0xc0 else None
        require(entry is not None, 'x87-reg:encoding')
        name, method = entry
        i = modrm & 7
    require(type(form) is str and form == name, 'x87-reg:mnemonic')
    ST = ir.ST
    fip = None
    try:
        cur = ir._Cursor(ops, widths)
        # Every pinned FLD ST(i) lacks the FIP write. Both complete signatures
        # are admitted for it; a write that is present must be this VA, first.
        if method != 'fld_st' or cur.peek()[1] == ir.FIP:
            fip = cur.i
            cur.eat('COPY', ir.FIP, ir.imm(va))
        if code:
            cur.eat(code, ST[0], ST[0])
        elif method == 'fxch':
            old = cur.temp('COPY', 10, ST[0])
            cur.eat('COPY', ST[0], ST[i])
            cur.eat('COPY', ST[i], old)
        elif method == 'fld_st':
            value = cur.temp('COPY', 10, ST[i])     # read before the push renames it
            cur.push_moves()
            cur.eat('COPY', ST[0], value)
        else:
            cur.eat('COPY', ST[i], ST[0])
            if method == 'fstp_st':
                for lane in range(7):
                    cur.eat('COPY', ST[lane], ST[lane + 1])
        require(cur.i == len(cur.ops), 'x87-reg:trailing-effects')
    except ir.Rejected as error:
        raise Refuse('x87-reg:' + str(error)) from error
    return Register(method, i, fip)


def lower(row, encoding, widths):
    """Body for Operations.intern after Step construction. The host commits or changes nothing."""
    plan = decode(row, encoding, widths)
    # x86 updates FIP for FLD ST(i) too. If its P-Code does not, attribute the
    # update to the instruction, never to an operation index that does not exist.
    args = ['Insn{pc,2}', 'Site::whole_instruction' if plan.fip_op is None else str(plan.fip_op)]
    if plan.i is not None:
        args.append(str(plan.i))
    return [f'const Status status=m.x87.with_memory(m.ram).{plan.method}({",".join(args)});',
            'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();']
