"""Match the witnessed DA m32int forms: ST(0) <- ST(0) op signed-dword memory."""
import scalar_shape as scalar
import x87_shapes as ir
from emit import TEXT, Refuse, require


# No DE m16, register, reverse or absolute forms. The sole SIB is 24 (ESP).
_MODRM = {0x44: 'FIADD', 0x64: 'FISUB', 0x4c: 'FIMUL', 0x4f: 'FIMUL',
          0x8e: 'FIMUL', 0x71: 'FIDIV', 0x73: 'FIDIV'}
_CALC = {'FIADD': ('FLOAT_ADD', 0xa9d00, 'add'),
         'FISUB': ('FLOAT_SUB', 0xb8300, 'subtract'),
         'FIMUL': ('FLOAT_MULT', 0xb1d00, 'multiply'),
         'FIDIV': ('FLOAT_DIV', 0xac300, 'divide')}
FORMS = frozenset(_CALC)

# For these ModR/M bytes the address operation is always explicit. The length
# distinguishes base+d8, SIB+d8, and base+d32 in the pinned exporter.
_EA_TEMP = {3: 0x6600, 4: 0x7600, 6: 0x6800}
_WORD = ('unique', 0xa300, 4)


def decode(row, raw, widths):
    require(ir.vector(row, 4), 'fi:record')
    va, size, form, ops = row
    require(ir.uint(va, 32) and type(size) is int and size in _EA_TEMP and
            TEXT[0] <= va and va + size <= TEXT[1], 'fi:extent')
    require(type(raw) is bytes and len(raw) == size and raw[0] == 0xda, 'fi:encoding')
    require(type(form) is str and raw[1] in _MODRM and form == _MODRM[raw[1]], 'fi:modrm')
    require(raw[1] & 7 != 4 or raw[2] == 0x24, 'fi:sib')
    require(type(widths) is bytes and widths == b'\x04', 'fi:selector-width')
    require(ir.vector(ops, 5), 'fi:operation-count')
    code, result_offset, operation = _CALC[form]
    converted = ('unique', result_offset, 10)
    try:
        cur = ir._Cursor(ops, widths, node_widths=(4, 10), max_ops=5)
        _, addr, pointer = scalar.operands(raw, 1, cur)
        require(cur.i == 1 and pointer == ('unique', _EA_TEMP[size], 4), 'fi:address')
        cur.eat('COPY', ir.FIP, ir.imm(va))
        cur.eat('LOAD', _WORD, ir.imm(ir.RAM_ID), pointer)
        cur.eat('INT2FLOAT', converted, _WORD)
        cur.eat(code, ir.ST[0], ir.ST[0], converted)
    except ir.Rejected as exc:
        raise Refuse('fi:' + str(exc)) from exc
    return addr, operation


def lower(row, raw, widths):
    addr, operation = decode(row, raw, widths)
    # The five-operation signature above fixes the ordinal of every fault site.
    args = f'Insn{{pc,{len(raw)}}},1,4,3,2,{scalar.address(addr)},4,pcode::FpOp::{operation}'
    return [f'const Status status=m.x87.with_memory(m.ram).binary_int_mem({args});',
            'if(status!=Status::ok) throw Fault{Stop::unsupported,pc,status};', 's.retire();']
