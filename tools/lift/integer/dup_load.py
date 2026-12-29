"""Instruction-local duplicate LOAD predicate for Ghidra 12.2 x86 raw p-code rows.

Input ops use the W2 indexed form: [OPCODE, out-or-None, [inputs]], varnode [space, offset, width].
Pure static analysis; anything not proven is kept, with a reason. State never crosses an instruction.
"""
from collections import namedtuple

# x86 forms whose memory operand is architecturally read once per execution. Suffixed forms
# (.LOCK, .REP...) are absent on purpose.
SINGLE_READ = frozenset('ADD ADC SUB SBB AND OR XOR CMP TEST INC DEC NEG NOT'.split())
PURE = frozenset('''COPY INT_ADD INT_SUB INT_MULT INT_AND INT_OR INT_XOR INT_NEGATE INT_2COMP
INT_LEFT INT_RIGHT INT_SRIGHT INT_EQUAL INT_NOTEQUAL INT_LESS INT_LESSEQUAL INT_SLESS INT_SLESSEQUAL
INT_CARRY INT_SCARRY INT_SBORROW INT_ZEXT INT_SEXT BOOL_AND BOOL_OR BOOL_XOR BOOL_NEGATE
POPCOUNT SUBPIECE PIECE'''.split())
WRITABLE = ('register', 'unique', 'ram')
ADDRESSABLE = ('register', 'unique', 'const')

Decision = namedtuple('Decision', 'op_index source_index action reason')
# action: first (no live equal read), drop (same output still holds it),
#         copy (replace by COPY from the source output), keep (repeat candidate refused)


def overlaps(a, b):
    return a[0] == b[0] and a[1] < b[1] + b[2] and b[1] < a[1] + a[2]


def _varnode(v):
    return (isinstance(v, (list, tuple)) and len(v) == 3 and isinstance(v[0], str)
            and type(v[1]) is int and type(v[2]) is int and v[1] >= 0 and v[2] > 0)


def refusal(mnemonic, ops):
    """Whole-instruction refusal reason, or None when every op is understood."""
    if mnemonic not in SINGLE_READ:
        return 'mnemonic'
    for op in ops:
        if not isinstance(op, (list, tuple)) or len(op) != 3:
            return 'malformed'
        code, out, ins = op
        if code not in PURE and code not in ('LOAD', 'STORE'):
            return 'opcode'  # CALLOTHER, control flow, unknown
        if (out is None) != (code == 'STORE'):
            return 'malformed'
        if out is not None and (not _varnode(out) or out[0] not in WRITABLE):
            return 'malformed'
        if code in ('LOAD', 'STORE'):
            if len(ins) != (2 if code == 'LOAD' else 3) or list(ins[0]) != ['space', 'ram', 0]:
                return 'malformed'
            if not all(_varnode(v) for v in ins[1:]) or ins[1][2] != 4:
                return 'malformed'
            if code == 'LOAD' and out[0] == 'ram':
                return 'malformed'
        elif not ins or not all(_varnode(v) for v in ins):
            return 'malformed'
    return None


def decide(mnemonic, ops):
    """Return (refusal reason or None, [Decision for each LOAD])."""
    why = refusal(mnemonic, ops)
    if why:
        return why, []
    live, dead, result = {}, {}, []  # key -> (index, output) / key -> why the last value died
    for i, (code, out, ins) in enumerate(ops):
        key = None
        if code == 'LOAD':
            key = (tuple(ins[1]), out[2])
            source = live.get(key)
            if source is None or ins[1][0] not in ADDRESSABLE:
                reason = 'indirect_address' if ins[1][0] not in ADDRESSABLE else dead.get(key)
                result.append(Decision(i, None, 'keep' if reason else 'first', reason))
            elif source[1] == tuple(out):
                result.append(Decision(i, source[0], 'drop', None))
                continue  # rewrites the identical value: no kill
            else:
                result.append(Decision(i, source[0], 'copy', None))
        if code == 'STORE' or (out is not None and out[0] == 'ram'):
            dead.update(dict.fromkeys([*live, *dead], 'memory_write'))
            live.clear()
        if out is not None:
            for k in [k for k, v in live.items() if overlaps(out, v[1]) or overlaps(out, k[0])]:
                dead[k] = 'address_written' if overlaps(out, k[0]) else 'value_overwritten'
                del live[k]
        if key and key not in live:
            if overlaps(out, key[0]):
                dead[key] = 'address_written'
            else:
                live[key] = (i, tuple(out))
                dead.pop(key, None)
    return None, result


def fold(mnemonic, ops):
    """New op list with proven duplicate LOADs removed or turned into COPY."""
    why, decisions = decide(mnemonic, ops)
    if why:
        return list(ops)
    by_index = {d.op_index: d for d in decisions}
    new = []
    for i, op in enumerate(ops):
        d = by_index.get(i)
        if d and d.action == 'drop':
            continue
        new.append(['COPY', op[1], [list(ops[d.source_index][1])]] if d and d.action == 'copy' else op)
    return new


def direct_repeats(ops):
    """Count repeated ram-varnode operand reads with no intervening memory write (inventory only)."""
    seen, repeats = set(), 0
    for code, out, ins in ops:
        for v in ins if code not in ('BRANCH', 'CBRANCH', 'CALL') else ins[1:]:
            if v[0] == 'ram':
                repeats += tuple(v) in seen
                seen.add(tuple(v))
        if code in ('STORE', 'CALLOTHER') or (out and out[0] == 'ram'):
            seen.clear()
    return repeats
