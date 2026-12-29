"""Static, instruction-level successor inventory for one region of x86-32 listing rows."""

from argparse import ArgumentParser
from bisect import bisect_right
from collections import Counter
import json

LIMIT = 1 << 32
FLOW = {'BRANCH', 'BRANCHIND', 'CBRANCH', 'CALL', 'CALLIND', 'RETURN'}
TRAPS = {'INT3', 'INT', 'INT1', 'ICEBP', 'UD2', 'HLT'}
JCC = set('JA JAE JB JBE JC JE JG JGE JL JLE JNA JNAE JNB JNBE JNC JNE JNG JNGE '
          'JNL JNLE JNO JNP JNS JNZ JO JP JPE JPO JS JZ JCXZ JECXZ'.split())
EXPECTED = {m: {'CBRANCH'} for m in JCC}
EXPECTED.update(JMP={'BRANCH', 'BRANCHIND'}, CALL={'CALL', 'CALLIND'}, RET={'RETURN'})
# Known straight-line forms only. This is a CFG inventory, not a data-operation validator.
STRAIGHT = set('''ADC ADD AND BSWAP BT BTC BTR BTS CBW CDQ CLC CLD CMC CMP COMISS CWD CWDE
DEC DIV FADD FADDP FCHS FCOM FCOMP FCOMPP FDIV FDIVP FDIVR FDIVRP FILD FISTP FLD FLD1
FLDCW FLDZ FMUL FMULP FNSTCW FNSTSW FST FSTP FSUB FSUBP FSUBR FSUBRP FUCOMIP FUCOMP
FXCH IDIV IMUL INC LAHF LEA LEAVE MOV MOVAPS MOVSB MOVSD MOVSS MOVSW MOVSX MOVZX MUL
MULSS NEG NOP NOT OR POP POPFD PUSH PUSHFD RCL RCR ROL ROR SAHF SAL SAR SBB SETA SETBE
SETC SETG SETGE SETL SETLE SETNC SETNO SETNP SETNS SETNZ SETO SETP SETS SETZ SHL SHLD
SHR SHRD STC STD SUB TEST XADD XCHG XOR'''.split())
DATA = set('''COPY LOAD STORE PIECE SUBPIECE POPCOUNT LZCOUNT BOOL_AND BOOL_OR BOOL_NEGATE
BOOL_XOR INT_2COMP INT_ADD INT_AND INT_CARRY INT_DIV INT_EQUAL INT_LEFT INT_LESS INT_LESSEQUAL
INT_MULT INT_NEGATE INT_NOTEQUAL INT_OR INT_REM INT_RIGHT INT_SBORROW INT_SCARRY INT_SDIV
INT_SEXT INT_SLESS INT_SLESSEQUAL INT_SREM INT_SRIGHT INT_SUB INT_XOR INT_ZEXT FLOAT2FLOAT
FLOAT_ABS FLOAT_ADD FLOAT_DIV FLOAT_EQUAL FLOAT_LESS FLOAT_LESSEQUAL FLOAT_MULT FLOAT_NAN
FLOAT_NEG FLOAT_NOTEQUAL FLOAT_SQRT FLOAT_SUB INT2FLOAT ROUND TRUNC FLOOR CEIL'''.split())


def _array(x):
    return isinstance(x, (list, tuple))


def _uint(x, limit):
    return type(x) is int and 0 <= x < limit


def _operand(x, spaces, width):
    return (_array(x) and len(x) == 3 and x[0] in spaces and _uint(x[1], LIMIT)
            and type(x[2]) is int and x[2] == width)


def _successors(mnem, ops, following):
    """Return (edge kind, target VA or None, diagnostic or None) triples."""
    if mnem in TRAPS:
        # In particular, INT3's synthetic CALLIND and RETURN are not near calls or returns.
        return [('trap', None, mnem)]
    transfer = None
    for index, op in enumerate(ops):
        if (not _array(op) or len(op) != 3 or not isinstance(op[0], str)
                or not _array(op[2])):
            return [('unknown', None, 'malformed_op')]
        code, out, args = op
        if code in DATA:
            continue
        if code == 'CALLOTHER':
            return [('unknown', None, 'opaque_userop')]
        if code not in FLOW:
            return [('unknown', None, 'unsupported_op')]
        if code in ('CBRANCH', 'BRANCH') and args and _operand(args[0], ('const',), 4):
            return [('unknown', None, 'local_pcode_transfer')]
        if index + 1 != len(ops):
            return [('unknown', None, 'nonterminal_transfer')]
        if code not in EXPECTED.get(mnem, ()):
            return [('unknown', None, 'mnemonic_mismatch')]
        if out is not None or len(args) != (2 if code == 'CBRANCH' else 1):
            return [('unknown', None, 'transfer_shape')]
        transfer = code, args
    if transfer is None:
        if mnem in EXPECTED:
            return [('unknown', None, 'missing_transfer')]
        if mnem not in STRAIGHT:
            return [('unknown', None, 'unsupported_mnemonic')]
        if not ops and mnem != 'NOP':
            return [('unknown', None, 'empty_pcode')]
        return [('fallthrough', following, None)]
    code, args = transfer
    if code in ('CALLIND', 'BRANCHIND', 'RETURN'):
        # Even a RAM input is a value source, never a resolved destination here.
        if not _operand(args[0], ('register', 'unique', 'ram'), 4):
            return [('unknown', None, 'computed_operand')]
        if code == 'RETURN':
            return [('return', None, None)]
        if code == 'BRANCHIND':
            return [('indirect_jump', None, None)]
        return [('indirect_call', None, None), ('resume_if_returned', following, None)]
    if not _operand(args[0], ('ram',), 4):
        return [('unknown', None, 'direct_operand')]
    target = args[0][1]
    if code == 'CBRANCH':
        if not _operand(args[1], ('register', 'unique'), 1):
            return [('unknown', None, 'condition_operand')]
        return [('branch_taken', target, None), ('branch_false', following, None)]
    if code == 'CALL':
        return [('call', target, None), ('resume_if_returned', following, None)]
    return [('jump', target, None)]


def check_region(rows, *, ranges=None, entry=None):
    """Analyze sorted regional rows without modifying them. Ranges are half-open VA pairs.

    Omitted ranges mean ONE envelope from the first through the last instruction.
    Unreached starts are relative to modeled intraprocedural edges, including hypothetical
    resumes but excluding calls themselves. Nothing here authorizes a guest transfer.
    """
    if not isinstance(rows, (list, tuple)):
        rows = list(rows)
    starts = []
    end = 0
    for row in rows:
        if not _array(row) or len(row) != 4:
            raise ValueError('expected [va,len,mnem,ops]')
        va, size, mnem, ops = row
        if (not _uint(va, LIMIT) or va < end or not _uint(size, 16) or not size
                or va + size > LIMIT or not isinstance(mnem, str) or not mnem or not _array(ops)):
            raise ValueError(f'invalid, overlapping or unordered row at index {len(starts)}')
        starts.append(va)
        end = va + size
    if ranges is None:
        if not starts:
            raise ValueError('empty input needs explicit ranges')
        ranges = [(starts[0], end)]
    spans = []
    for span in ranges:
        if not _array(span) or len(span) != 2:
            raise ValueError('expected [start,stop) pairs')
        lo, hi = span
        if (not _uint(lo, LIMIT) or not _uint(hi, LIMIT + 1) or lo >= hi
                or (spans and lo < spans[-1][1])):
            raise ValueError('invalid, overlapping or unordered ranges')
        spans.append((lo, hi))
    if not spans:
        raise ValueError('empty range set')
    if entry is None:
        entry = spans[0][0]
    if not _uint(entry, LIMIT):
        raise ValueError('invalid entry VA')

    holes = []
    index = 0
    for lo, hi in spans:
        cursor = lo
        while index < len(rows) and starts[index] < hi:
            va, size, _, _ = rows[index]
            if va < lo or va + size > hi:
                raise ValueError(f'row {va:#x} not wholly inside one range')
            if cursor < va:
                holes.append((cursor, va))
            cursor = va + size
            index += 1
        if cursor < hi:
            holes.append((cursor, hi))
    if index != len(rows):
        raise ValueError(f'row {starts[index]:#x} outside ranges')

    def resolve(target):
        if target >= LIMIT:
            return 'overflow'
        i = bisect_right(starts, target) - 1
        if i >= 0:
            if target == starts[i]:
                return 'row'
            if target < starts[i] + rows[i][1]:
                return 'interior'
        i = bisect_right(spans, (target, LIMIT)) - 1
        return 'hole' if i >= 0 and target < spans[i][1] else 'exit'

    edges = []
    next_rows = {}
    for va, size, mnem, ops in rows:
        for kind, target, reason in _successors(mnem, ops, va + size):
            if target is None:
                resolution = kind if kind in ('trap', 'unknown') else 'dynamic'
            else:
                resolution = resolve(target)
            edge = dict(site=va, mnemonic=mnem, kind=kind, target=target, resolution=resolution)
            if reason is not None:
                edge['reason'] = reason
            edges.append(edge)
            if resolution == 'row' and kind != 'call':
                next_rows.setdefault(va, []).append(target)
    entry_resolution = resolve(entry)
    pending = [entry] if entry_resolution == 'row' else []
    seen = set()
    while pending:
        site = pending.pop()
        if site not in seen:
            seen.add(site)
            pending.extend(next_rows.get(site, ()))
    return dict(entry=entry, entry_resolution=entry_resolution, ranges=spans, holes=holes,
                rows=len(rows), unreached=[va for va in starts if va not in seen],
                kinds=dict(Counter(e['kind'] for e in edges)),
                resolutions=dict(Counter(e['resolution'] for e in edges)), edges=edges)


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument('rows', help='one regional JSON array per line, sorted by VA')
    parser.add_argument('--span', action='append', nargs=2, type=lambda s: int(s, 0),
                        metavar=('START', 'STOP'), help='half-open fragment; repeat in VA order')
    parser.add_argument('--entry', type=lambda s: int(s, 0))
    opts = parser.parse_args()
    try:
        with open(opts.rows, encoding='utf-8') as f:
            report = check_region(map(json.loads, f), ranges=opts.span, entry=opts.entry)
    except (OSError, ValueError) as exc:
        parser.error(str(exc))
    print(json.dumps(report, sort_keys=True, indent=2))


if __name__ == '__main__':
    main()
