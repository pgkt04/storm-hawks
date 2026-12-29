"""Closed IA-32 locked-dword signatures. Neither a LOCK prefix nor a userop grants an effect."""
from emit import TEXT, Refuse, constant, require
import x87_shapes as ir


# Exact single-owner guest-RAM forms. The matcher is independent of the PC;
# it does not authorize other sources, displacements, address modes or widths.
_ENCODINGS = {
    'ADD.LOCK': bytes.fromhex('f0 83 41 04 01'),
    'XADD.LOCK': bytes.fromhex('f0 0f c1 41 04'),
    'CMPXCHG.LOCK': bytes.fromhex('f0 0f b1 51 04'),
}
FORMS = frozenset(_ENCODINGS)


def _u(offset, width=4):
    return ('unique', offset, width)


_EAX, _ECX, _EDX = (('register', offset, 4) for offset in (0, 4, 8))
_CF, _PF, _ZF, _SF, _OF = (('register', offset, 1) for offset in (512, 514, 518, 519, 523))
_DISP, _RAM = ir.imm(4), ir.imm(ir.RAM_ID)
_PTR, _WORD = _u(0x6600), _u(0xa300)


def _load(cur):
    cur.eat('LOAD', _WORD, _RAM, _PTR)


def _result_flags(cur, result, *, reload_word=False):
    low, count, odd = _u(0x49800), _u(0x49900, 1), _u(0x49a00, 1)
    for op, out, arg in (('INT_SLESS', _SF, 0), ('INT_EQUAL', _ZF, 0), ('INT_AND', low, 255)):
        if reload_word:
            _load(cur)
        cur.eat(op, out, result, ir.imm(arg))
    cur.eat('POPCOUNT', count, low)
    cur.eat('INT_AND', odd, count, ('const', 1, 1))
    cur.eat('INT_EQUAL', _PF, odd, ('const', 0, 1))


def _add(cur, exchange):
    rhs = _EAX if exchange else ir.imm(1)
    result = _u(0x162900) if exchange else _WORD
    for op, out in (('INT_CARRY', _CF), ('INT_SCARRY', _OF), ('INT_ADD', result)):
        _load(cur)
        cur.eat(op, out, _WORD, rhs)
    if exchange:
        _load(cur)
        cur.eat('COPY', _EAX, _WORD)
        cur.eat('COPY', _WORD, result)
    cur.eat('STORE', None, _RAM, _PTR, _WORD)
    _result_flags(cur, result, reload_word=not exchange)


def _compare_exchange(cur):
    old, diff = _u(0x15f200), _u(0x15f400)
    _load(cur)
    cur.eat('COPY', old, _WORD)
    for op, out in (('INT_LESS', _CF), ('INT_SBORROW', _OF), ('INT_SUB', diff)):
        cur.eat(op, out, _EAX, old)
    _result_flags(cur, diff)
    # These are local op-index deltas: #13 -> #16, #15 -> #18. Neither
    # edge is a guest transfer and both arms reach the closing fence.
    cur.eat('CBRANCH', None, ir.imm(3), _ZF)
    cur.eat('COPY', _EAX, old)
    cur.eat('BRANCH', None, ir.imm(3))
    cur.eat('COPY', _WORD, _EDX)
    cur.eat('STORE', None, _RAM, _PTR, _WORD)


def lower(row, raw, widths):
    require(ir.vector(row, 4), 'lock:record')
    va, size, form, ops = row
    require(type(va) is int and type(size) is int and size == 5 and TEXT[0] <= va <= TEXT[1] - size,
            'lock:extent')
    require(type(form) is str and form in FORMS and type(raw) is bytes and raw == _ENCODINGS[form],
            'lock:encoding')
    require(type(widths) is bytes, 'lock:missing-selector-evidence')
    try:
        # Checks compressed RAM selectors and consumes their sidecar widths
        # in order. All memory values are dwords, distinct from selector size.
        cur = ir._Cursor(ops, widths, node_widths=(1, 4), max_ops=19)
        compare = form == 'CMPXCHG.LOCK'
        if not compare:
            cur.eat('CALLOTHER', None, ir.imm(17))
        cur.eat('INT_ADD', _PTR, _ECX, _DISP)
        if compare:
            cur.eat('CALLOTHER', None, ir.imm(17))
            _compare_exchange(cur)
        else:
            _add(cur, form == 'XADD.LOCK')
        cur.eat('CALLOTHER', None, ir.imm(18))
        require(cur.i == len(cur.ops), 'lock:trailing-effects')
    except ir.Rejected as error:
        raise Refuse('lock:pcode:' + str(error)) from error

    ea = f'u32(s.reg({_ECX[1]},4)+{constant(_DISP[1])})'
    if compare:
        call = f'whole::locked_cmpxchg32<{_EDX[1]}>(s,pc,{ea});'
    elif form == 'XADD.LOCK':
        call = f'whole::locked_xadd32<{_EAX[1]}>(s,pc,{ea});'
    else:
        call = f'whole::locked_add32(s,pc,{ea},{constant(1)});'
    return [call, 's.retire();']
