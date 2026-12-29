"""Stream raw listing evidence into conservative W0 whole-body triage. No emission."""
import argparse
import csv
import gzip
import hashlib
import io
import json
from collections import Counter
from dataclasses import dataclass
from pathlib import Path


# Reviewed pilot register extents only. No alias inference from numeric proximity.
GPR = {0, 4, 16, 24, 28}
FLAGS = {512, 514, 518, 519, 523}
IP, FIP = 644, 4268
STACK = tuple(['register', 4352 + 16 * i, 10] for i in range(8))
REGISTERS = {**dict.fromkeys(GPR | {IP, FIP}, 4), **dict.fromkeys(FLAGS, 1),
             **dict.fromkeys((r[1] for r in STACK), 10)}
ESP, EIP = ['register', 16, 4], ['register', IP, 4]
FOUR = ['const', 4, 4]
RAM = ['space', 'ram', 0]
FP = {'FLD', 'FMUL', 'FADDP', 'FST', 'FSTP'}
FORMS = FP | {'MOV', 'LEA', 'PUSH', 'POP', 'RET', 'CALL', 'ADD', 'MOVZX', 'IMUL'}
# Width vectors: output (0 for no output), then inputs. Subset, not all widths
# possible in the runtime helpers. LOAD/STORE have a normalized space descriptor.
WIDTHS = {
    'COPY': {(1, 1), (4, 4), (10, 10)}, 'LOAD': {(2, 0, 4), (4, 0, 4)},
    'STORE': {(0, 0, 4, 4)}, 'CALL': {(0, 4)}, 'RETURN': {(0, 4)},
    'INT_ADD': {(4, 4, 4)}, 'INT_SUB': {(4, 4, 4)}, 'INT_AND': {(4, 4, 4), (1, 1, 1)},
    'INT_CARRY': {(1, 4, 4)}, 'INT_SCARRY': {(1, 4, 4)}, 'INT_SLESS': {(1, 4, 4)},
    'INT_EQUAL': {(1, 4, 4), (1, 1, 1)}, 'POPCOUNT': {(1, 4)},
    'INT_ZEXT': {(4, 2)}, 'INT_SEXT': {(8, 4)}, 'INT_MULT': {(8, 8, 8)},
    'INT_NOTEQUAL': {(1, 8, 8)}, 'SUBPIECE': {(4, 8, 4)},
    'FLOAT2FLOAT': {(4, 10), (10, 4)}, 'FLOAT_MULT': {(10, 10, 10)},
    'FLOAT_ADD': {(10, 10, 10)},
}
ADD = ('INT_CARRY', 'INT_SCARRY', 'INT_ADD', 'INT_SLESS', 'INT_EQUAL',
       'INT_AND', 'POPCOUNT', 'INT_AND', 'INT_EQUAL')
IMUL = ('INT_SEXT', 'INT_SEXT', 'INT_MULT', 'SUBPIECE', 'SUBPIECE',
        'INT_SEXT', 'INT_NOTEQUAL', 'COPY')
FP_SHAPES = {
    'FLD': ('COPY',) * 9 + ('LOAD', 'FLOAT2FLOAT'),
    'FMUL': ('LOAD', 'FLOAT2FLOAT', 'FLOAT_MULT'),
    'FADDP': ('FLOAT_ADD',) + ('COPY',) * 7,
    'FST': ('FLOAT2FLOAT', 'STORE'),
    'FSTP': ('FLOAT2FLOAT', 'STORE') + ('COPY',) * 7,
}


def _gpr(v):
    return v[0] == 'register' and v[1] in GPR


def _typed(mnemonic, ops):
    # Expects the canonical JSONL envelope; reject an unsupported shape even if
    # every operation name is known. Definitions never carry across instructions.
    defined = {}
    for op, out, args in ops:
        if (out is None) != (op in ('STORE', 'CALL', 'RETURN')):
            return 'output_shape'
        if ((0 if out is None else out[2]), *(v[2] for v in args)) not in WIDTHS[op]:
            return 'arity_or_width'
        for i, v in enumerate(args):
            space, offset, width = v
            if type(width) is not int or (space != 'space' and type(offset) is not int):
                return 'input_extent'
            if not i and op in ('LOAD', 'STORE'):
                if v != RAM:
                    return 'memory_space'
            elif op == 'CALL':
                if space != 'ram' or not 0 <= offset < 2**32:
                    return 'indirect_or_bad_target'
            elif space == 'unique':
                if defined.get(offset) != width:
                    return 'temporary_before_definition_or_width_change'
            elif space == 'register':
                if REGISTERS.get(offset) != width:
                    return 'register_outside_pilot'
                if offset == IP and mnemonic != 'RET':
                    return 'unexpected_eip'
                if offset == FIP or (offset > FIP and mnemonic not in FP):
                    return 'unexpected_fp_state'
            elif space == 'const':
                if width == 10 or not 0 <= offset < 1 << (8 * width):
                    return 'constant'
            else:
                return 'input_space'
        if out is None:
            continue
        space, offset, width = out
        if type(offset) is not int or type(width) is not int:
            return 'output_extent'
        if space == 'register':
            if REGISTERS.get(offset) != width:
                return 'register_outside_pilot'
            if offset >= FIP and mnemonic not in FP:
                return 'unexpected_fp_state'
        elif space == 'unique':
            if offset < 0 or offset + width > 2**64:
                return 'temporary_extent'
            for prev, size in defined.items():
                if offset < prev + size and prev < offset + width and (prev != offset or size != width):
                    return 'temporary_alias'
            defined[offset] = width
        else:
            return 'output_space'
    return None


def _fp_error(va, m, ops, kinds):
    if kinds != ('COPY', *FP_SHAPES[m]):
        return 'fp_effect_order'
    if ops[0][1] != ['register', FIP, 4] or ops[0][2][0] != ['const', va, 4]:
        return 'fp_ip'
    if m == 'FLD':
        tmp = ops[1][1]
        if (tmp[0] != 'unique' or ops[1][2][0] != STACK[7] or ops[9][1] != STACK[0]
                or ops[9][2][0] != tmp or any(ops[i][1] != STACK[9-i] or
                ops[i][2][0] != STACK[8-i] for i in range(2, 9))):
            return 'fp_push_rotation'
    if m in ('FADDP', 'FSTP'):
        for i, (_, dst, args) in enumerate(ops[-7:]):
            if dst != STACK[i] or args[0] != STACK[i+1]:
                return 'fp_pop_rotation'
    if m == 'FADDP':
        if ops[1][1] != STACK[1] or ops[1][2] != [STACK[0], STACK[1]]:
            return 'fp_add_operands'
    elif m in ('FST', 'FSTP'):
        if ops[1][1][0] != 'unique' or ops[1][2][0] != STACK[0] or ops[2][2][2] != ops[1][1]:
            return 'fp_store_flow'
    else:
        load, convert = ops[10:12] if m == 'FLD' else ops[1:3]
        if load[1][0] != 'unique' or convert[2][0] != load[1]:
            return 'fp_load_flow'
        if m == 'FLD' and convert[1] != STACK[0]:
            return 'fp_load_destination'
        if m == 'FMUL' and (convert[1][0] != 'unique' or ops[3][1] != STACK[0]
                            or ops[3][2] != [STACK[0], convert[1]]):
            return 'fp_multiply_flow'
    return None


def _add_error(ops, kinds):
    # Only the pilot pattern: flag writes cannot modify the address or the
    # value. No extra effects between the three observations of one operand.
    if kinds == ('LOAD', 'INT_CARRY', 'LOAD', 'INT_SCARRY', 'LOAD', *ADD[2:]):
        load = ops[0]
        if (load != ops[2] or load != ops[4] or load[1][0] != 'unique'
                or load[1] == load[2][1] or ops[1][2][1] != load[1]):
            return 'repeat_load_identity'
        ops = [ops[1], ops[3], *ops[5:]]
    elif kinds != ADD:
        return 'add_effect_order'
    lhs, rhs = ops[0][2]
    if (not _gpr(lhs) or ops[0][2] != ops[1][2] or ops[0][2] != ops[2][2]
            or ops[2][1] != lhs or (rhs[0] == 'register' and not _gpr(rhs))):
        return 'add_adjust_operands'
    for i, offset in ((0, 512), (1, 523), (3, 519), (4, 518), (8, 514)):
        if ops[i][1] != ['register', offset, 1]:
            return 'add_flags'
    if (ops[3][2] != [lhs, ['const', 0, 4]] or ops[4][2] != ops[3][2]
            or ops[5][2] != [lhs, ['const', 255, 4]] or ops[6][2][0] != ops[5][1]
            or ops[7][2] != [ops[6][1], ['const', 1, 1]]
            or ops[8][2] != [ops[7][1], ['const', 0, 1]]
            or any(ops[i][1][0] != 'unique' for i in (5, 6, 7))):
        return 'add_flag_flow'
    return None


def _shape(va, end, m, ops):
    error = _typed(m, ops)
    if error:
        return error
    # One optional 32-bit effective address calculation, consumed as such.
    if ops[0][0] == 'INT_ADD' and ops[0][1][0] == 'unique' and m != 'LEA':
        address = ops[0][1]
        if not any(o in ('LOAD', 'STORE') and args[1] == address for o, _, args in ops):
            return 'effective_address'
        ops = ops[1:]
    kinds = tuple(o[0] for o in ops)
    if m in FP:
        return _fp_error(va, m, ops, kinds)
    if m == 'ADD':
        return _add_error(ops, kinds)
    if m == 'IMUL':
        if kinds != IMUL:
            return 'imul_effect_order'
        product, low = ops[2][1], ops[3][1]
        if (not _gpr(low) or any(ops[i][1][0] != 'unique' for i in (0, 1, 2, 4, 5))
                or len({ops[i][1][1] for i in (0, 1, 2, 5)}) != 4
                or ops[2][2] != [ops[0][1], ops[1][1]]
                or ops[3][2] != [product, ['const', 0, 4]] or ops[4][2] != [product, FOUR]
                or ops[5][2][0] != low or ops[6][2] != [ops[5][1], product]
                or ops[6][1] != ['register', 512, 1] or ops[7][2][0] != ops[6][1]
                or ops[7][1] != ['register', 523, 1]):
            return 'imul_product_or_flags'
    elif m == 'CALL':
        if (kinds != ('INT_SUB', 'STORE', 'CALL') or ops[0][1] != ESP
                or ops[0][2] != [ESP, FOUR] or ops[1][2] != [RAM, ESP, ['const', end, 4]]):
            return 'call_push_or_transfer'
    elif m == 'RET':
        if (kinds not in (('LOAD', 'INT_ADD', 'RETURN'), ('LOAD', 'INT_ADD', 'INT_ADD', 'RETURN'))
                or ops[0][1] != EIP or ops[0][2][1] != ESP or ops[1][1] != ESP
                or ops[1][2] != [ESP, FOUR] or ops[-1][2][0] != EIP):
            return 'ret_load_or_transfer'
        if len(ops) == 4 and (ops[2][1] != ESP or ops[2][2][0] != ESP
                              or ops[2][2][1][0] != 'const' or ops[2][2][1][1] > 65535):
            return 'ret_adjustment'
    elif m == 'PUSH':
        if (kinds != ('COPY', 'INT_SUB', 'STORE') or ops[0][1][0] != 'unique'
                or ops[1][1] != ESP or ops[1][2] != [ESP, FOUR]
                or ops[2][2] != [RAM, ESP, ops[0][1]]):
            return 'push_flow'
    elif m == 'POP':
        if (kinds != ('COPY', 'LOAD', 'INT_ADD', 'COPY') or ops[0][1][0] != 'unique'
                or ops[0][1] != ops[1][1] or ops[1][2][1] != ESP or ops[2][1] != ESP
                or ops[2][2] != [ESP, FOUR] or ops[3][2][0] != ops[1][1] or not _gpr(ops[3][1])):
            return 'pop_flow'
    elif m == 'LEA':
        if (kinds != ('INT_ADD', 'COPY') or ops[0][1][0] != 'unique'
                or ops[1][2][0] != ops[0][1] or not _gpr(ops[1][1])):
            return 'lea_flow'
    elif m == 'MOVZX':
        if (kinds != ('LOAD', 'INT_ZEXT') or ops[0][1][0] != 'unique'
                or ops[1][2][0] != ops[0][1] or not _gpr(ops[1][1])):
            return 'movzx_flow'
    elif m == 'MOV':
        if kinds == ('LOAD', 'COPY'):
            if ops[0][1][0] != 'unique' or ops[1][2][0] != ops[0][1] or not _gpr(ops[1][1]):
                return 'mov_load_flow'
        elif kinds in (('COPY',), ('LOAD',)):
            if not _gpr(ops[0][1]):
                return 'mov_destination'
        elif kinds != ('STORE',):
            return 'mov_effect_order'
    else:
        return 'unreviewed_form'
    return None


@dataclass(slots=True)
class _Body:
    entry: int
    size: int
    ranges: list
    flags: set
    covered: int = 0
    holes: int = 0
    first_hole: str = ''
    first_issue: str = ''
    insns: int = 0
    ops: int = 0
    bad_ops: int = 0
    bad_forms: int = 0
    bad_shapes: int = 0
    calls: int = 0
    fp: int = 0
    terminal_ret: bool = False

    def gap(self, lo, hi):
        if lo < hi:
            self.holes += 1
            if not self.first_hole:
                self.first_hole = f'{lo:08x}-{hi:08x}'

    def reject(self, va, reason, detail=''):
        self.flags.add(reason)
        if not self.first_issue:
            self.first_issue = f'{va:08x}:{reason}{detail}'


def _bodies(data):
    seen = set()
    for r in csv.DictReader(io.StringIO(data.decode('utf-8-sig')), delimiter='\t'):
        entry = int(r['entry_va'], 16)
        size = int(r['body_byte_count'])
        ranges = []
        for pair in r['inclusive_ranges'].split(';'):
            lo, hi = (int(x, 16) for x in pair.split('-'))
            if not 0 <= lo <= hi < 2**32:
                raise ValueError('invalid function range')
            ranges.append((lo, hi + 1))
        ranges.sort()
        if (entry in seen or not any(a <= entry < b for a, b in ranges)
                or size != sum(b - a for a, b in ranges) or r['thunk'] not in ('0', '1')):
            raise ValueError(f'inconsistent function at {entry:x}')
        seen.add(entry)
        flags = set()
        if len(ranges) != 1:
            flags.add('split_body')
        if entry != ranges[0][0]:
            flags.add('entry_not_lowest')
        if r['thunk'] == '1':
            flags.add('thunk')
        if r['name'].startswith(('Unwind@', 'Catch@', 'Catch_All@')):
            flags.add('exception_label')
        yield _Body(entry, size, ranges, flags)


class RegionGate:
    """Single-use consumer. Pass decoded canonical rows in ascending VA order."""

    def __init__(self, functions_path):
        data = Path(functions_path).read_bytes() if not isinstance(functions_path, bytes) else functions_path
        self.functions_sha = hashlib.sha256(data).hexdigest()
        self.bodies = list(_bodies(data))
        self.spans = sorted(((a, b, f) for f in self.bodies for a, b in f.ranges), key=lambda p: p[0])
        if not self.spans or any(a[1] > b[0] for a, b in zip(self.spans, self.spans[1:])):
            raise ValueError('empty or overlapping function intervals')
        self.index = self.end = 0
        self.cursor = self.spans[0][0]
        self.rows = self.ops = self.nbytes = self.shape_ok = 0
        self.contained = self.crossing = self.unowned = 0
        self.unsupported = Counter()
        self.forms = Counter()
        self.shapes = Counter()
        self.first = {}
        self.bad_op_rows = self.fragment_end_calls = 0

    def _next(self):
        _, hi, body = self.spans[self.index]
        body.gap(self.cursor, hi)
        self.index += 1
        if self.index < len(self.spans):
            self.cursor = self.spans[self.index][0]

    def accept(self, row):
        va, size, m, ops = row
        if (type(va) is not int or type(size) is not int or not 1 <= size <= 15
                or not self.end <= va <= 2**32 - size or not isinstance(ops, list)
                or not isinstance(m, str) or not m):
            raise ValueError(f'invalid or overlapping listing row {self.rows + 1}')
        end = self.end = va + size
        self.rows += 1
        self.nbytes += size
        self.ops += len(ops)
        bad = 0
        for i, (op, _, _) in enumerate(ops):
            if op not in WIDTHS:
                self.unsupported[op] += 1
                if not bad:
                    first_bad = i, op
                bad += 1
                key = 'op:' + op
                if key not in self.first:
                    self.first[key] = f'{va:08x}:{i}'
        if bad:
            self.bad_op_rows += 1
        unknown = m not in FORMS
        if unknown:
            self.forms[m] += 1
            key = 'form:' + m
            if key not in self.first:
                self.first[key] = f'{va:08x}'
        error = None
        if not ops:
            error = 'empty_pcode'
        elif not bad and not unknown:
            error = _shape(va, end, m, ops)
        if error:
            self.shapes[error] += 1
            if error not in self.first:
                self.first[error] = f'{va:08x}'
        elif not unknown and not bad:
            self.shape_ok += 1

        # A straddling row contributes its exact byte intersection to coverage
        # but cannot be counted as a whole instruction for either body.
        touched = False
        while self.index < len(self.spans):
            lo, hi, body = self.spans[self.index]
            if hi <= va:
                self._next()
                continue
            if end <= lo:
                break
            touched = True
            start = max(lo, va)
            body.gap(self.cursor, start)
            self.cursor = min(hi, end)
            body.covered += self.cursor - start
            if va < lo or end > hi:
                body.reject(va, 'crosses_fragment')
                if end > hi:
                    self._next()
                    continue
                break
            self.contained += 1
            body.insns += 1
            body.ops += len(ops)
            if bad:
                body.bad_ops += bad
                body.reject(va, 'unsupported_op', f':{first_bad[0]}:{first_bad[1]}')
            if unknown:
                body.bad_forms += 1
                body.reject(va, 'unsupported_form', ':' + m)
            if error:
                body.bad_shapes += 1
                body.reject(va, error)
            if m == 'RET':
                if end == body.ranges[-1][1]:
                    body.terminal_ret = True
                else:
                    body.reject(va, 'interior_ret')
            if m == 'CALL':
                body.calls += 1
                # A W0 interval may end on a call whose continuation was missed.
                if end == hi:
                    self.fragment_end_calls += 1
                    body.reject(va, 'call_at_fragment_end')
            body.fp += m in FP
            return
        if touched:
            self.crossing += 1
        else:
            self.unowned += 1

    def _report(self, stream, listing_sha256):
        if not self.rows:
            raise ValueError('empty listing')
        while self.index < len(self.spans):
            self._next()
        writer = csv.writer(stream, delimiter='\t', lineterminator='\n')
        writer.writerow('entry_va class fragments body_bytes covered_bytes hole_bytes hole_count first_hole_exclusive whole_rows ops unsupported_op_sites unsupported_form_rows shape_reject_rows calls x87_rows first_site_issue blockers'.split())
        counts, blockers = Counter(), Counter()
        by_class = {k: Counter(whole_rows=0, ops=0, x87_rows=0, calls=0, covered_bytes=0)
                    for k in ('blocked', 'call_boundary', 'leaf_candidate')}
        body_bytes = covered = holes = complete = 0
        for b in self.bodies:
            body_bytes += b.size
            covered += b.covered
            holes += b.holes
            if not b.covered:
                counts['unseen'] += 1
                continue
            if b.size != b.covered:
                b.flags.add('holes')
            elif 'crosses_fragment' not in b.flags:
                complete += 1
            if not b.terminal_ret:
                b.flags.add('terminal_ret_not_seen')
            blockers.update(b.flags)
            if b.flags:
                outcome = 'blocked'
            elif b.calls:
                outcome = 'call_boundary'
            else:
                outcome = 'leaf_candidate'
            counts[outcome] += 1
            by_class[outcome].update(whole_rows=b.insns, ops=b.ops, x87_rows=b.fp,
                                     calls=b.calls, covered_bytes=b.covered)
            writer.writerow([f'{b.entry:08x}', outcome, len(b.ranges), b.size, b.covered,
                             b.size - b.covered, b.holes, b.first_hole, b.insns, b.ops, b.bad_ops,
                             b.bad_forms, b.bad_shapes, b.calls, b.fp, b.first_issue, ';'.join(sorted(b.flags))])
        return {
            'scope': 'Static W0 whole-body triage only; no emission, compilation, execution, equivalence, target closure or runtime qualification.',
            'listing_sha256': listing_sha256, 'functions_sha256': self.functions_sha,
            'rules': {'reference_emitter_sha256': '55661fbc602e145edfe89058bcc22518d8f3a6e0baf29d8cf0b674ba412110da',
                      'reviewed_mnemonics': sorted(FORMS), 'reviewed_operations': sorted(WIDTHS),
                      'register_extents': 'combined x87 + integer pilot only',
                      'candidate': 'One unsplit non-EH-labelled non-thunk body, entry at start, entirely tiled by admitted whole rows ending in sole RET. Direct CALL bodies separated, not leaf candidates.',
                      'limitations': 'Canonical row schema assumed. Rules independently narrow pilot shapes; possible false negatives. Flags including undefined IMUL flags, FP state and exceptions, memory, bytes, callees and RET targets not validated.'},
            'listing': {'rows': self.rows, 'bytes': self.nbytes, 'ops': self.ops,
                        'whole_rows_in_body': self.contained, 'straddling_rows': self.crossing,
                        'calls_at_fragment_ends': self.fragment_end_calls,
                        'unowned_rows': self.unowned, 'admitted_shape_rows': self.shape_ok,
                        'unsupported_op_rows': self.bad_op_rows, 'unsupported_op_sites': sum(self.unsupported.values()),
                        'unsupported_form_rows': sum(self.forms.values()), 'shape_reject_rows': sum(self.shapes.values())},
            'unsupported_op_sites': self.unsupported, 'unsupported_form_rows': self.forms,
            'shape_reject_rows': self.shapes, 'first_sites': self.first,
            'bodies': {'total': len(self.bodies), 'fragments': len(self.spans), 'bytes': body_bytes,
                       'covered_bytes': covered, 'hole_bytes': body_bytes - covered, 'hole_intervals': holes,
                       'complete_whole_row_tilings': complete,
                       **{k: counts[k] for k in ('unseen', 'blocked', 'call_boundary', 'leaf_candidate')}},
            'observed_body_blockers': blockers, 'observed_class_totals': by_class,
            'counting': 'Listing includes unowned rows. Unsupported op sites and mnemonic rows overlap. First shape rejection per otherwise recognized row, plus empty P-Code. Body blockers overlap. TSV excludes unseen bodies; holes include unseen bytes and exclude inter-fragment gaps. Crossings count only exact byte intersections, no whole rows.',
        }

    def finish(self, out_dir, listing_sha256):
        out = Path(out_dir)
        out.mkdir(parents=True, exist_ok=True)
        with (out / 'regions.tsv').open('w', encoding='utf-8', newline='') as stream:
            summary = self._report(stream, listing_sha256)
        (out / 'summary.json').write_text(json.dumps(summary, indent=2, sort_keys=True) + '\n', encoding='utf-8')
        return summary


def _self_test():
    header = b'entry_va\tname\tthunk\tbody_byte_count\tinclusive_ranges\n'
    table = header + (b'10\tA\t0\t3\t10-12\n20\tB\t0\t3\t20-22\n30\tC\t0\t2\t30-30;33-33\n'
                      b'40\tD\t0\t1\t40-40\n41\tE\t0\t1\t41-41\n50\tF\t0\t1\t50-50\n'
                      b'60\tG\t0\t1\t60-60\n70\tH\t0\t1\t70-70\n80\tI\t0\t1\t80-80\n')
    ret = [['LOAD', EIP, [RAM, ESP]], ['INT_ADD', ESP, [ESP, FOUR]], ['RETURN', None, [EIP]]]
    eax = ['register', 0, 4]
    mov = [['COPY', eax, [FOUR]]]
    gate = RegionGate(table)
    for row in ([16, 2, 'MOV', mov], [18, 1, 'RET', ret], [32, 1, 'MOV', mov], [34, 1, 'RET', ret],
                [48, 1, 'MOV', mov], [49, 2, 'MOV', mov], [51, 1, 'RET', ret], [64, 2, 'MOV', mov],
                [80, 1, 'BAD', [['OTHER', None, []]] * 2], [96, 1, 'MOV', []],
                [112, 1, 'RET', ret[:-1]]):
        gate.accept(row)
    s = gate._report(io.StringIO(), None)
    b = s['bodies']
    assert (b['leaf_candidate'], b['blocked'], b['unseen']) == (1, 7, 1)
    assert b['hole_bytes'] == b['hole_intervals'] == 2 and gate.bodies[1].first_hole == '00000021-00000022'
    assert s['observed_body_blockers']['split_body'] == 1 and s['listing']['unowned_rows'] == 1
    assert s['observed_body_blockers']['crosses_fragment'] == 2 and s['listing']['straddling_rows'] == 1
    assert s['unsupported_op_sites'] == {'OTHER': 2} and s['listing']['unsupported_op_rows'] == 1
    assert s['shape_reject_rows'] == {'empty_pcode': 1, 'ret_load_or_transfer': 1}
    u = ['unique', 12, 4]
    assert _shape(0, 2, 'MOV', [['COPY', eax, [u]]]) == 'temporary_before_definition_or_width_change'
    assert _shape(0, 2, 'MOV', [['COPY', eax, [['const', 1, 2]]]]) == 'arity_or_width'
    assert _shape(0, 2, 'MOV', [['LOAD', eax, [['space', 'other', 0], ESP]]]) == 'memory_space'
    assert _shape(0, 2, 'MOV', [['COPY', ['register', 8, 4], [eax]]]) == 'register_outside_pilot'
    assert _shape(0, 2, 'RET', [*ret[:-1], ['RETURN', ['unique', 0, 0], [EIP]]]) == 'output_shape'
    call = [['INT_SUB', ESP, [ESP, FOUR]], ['STORE', None, [RAM, ESP, FOUR]], ['CALL', None, [['ram', 9, 4]]]]
    assert _shape(0, 5, 'CALL', call) == 'call_push_or_transfer'
    calls = RegionGate(header + b'0\tJ\t0\t4\t0-3\n10\tK\t0\t6\t10-15\n')
    calls.accept([0, 4, 'CALL', call])
    call[1][2][2] = ['const', 21, 4]
    calls.accept([16, 5, 'CALL', call])
    calls.accept([21, 1, 'RET', ret])
    outcomes = calls._report(io.StringIO(), None)
    assert outcomes['observed_body_blockers']['call_at_fragment_end'] == 1
    assert outcomes['bodies']['call_boundary'] == 1 and outcomes['bodies']['leaf_candidate'] == 0
    assert outcomes['observed_class_totals']['call_boundary']['whole_rows'] == 2
    repeats = [['LOAD', u, [RAM, ESP]], ['INT_CARRY', ['register', 512, 1], [eax, u]],
               ['LOAD', u, [RAM, eax]], ['INT_SCARRY', ['register', 523, 1], [eax, u]],
               ['LOAD', u, [RAM, ESP]]]
    assert _add_error(repeats, ('LOAD', 'INT_CARRY', 'LOAD', 'INT_SCARRY', 'LOAD', *ADD[2:])) == 'repeat_load_identity'
    fp = [['COPY', ['register', FIP, 4], [['const', 0, 4]]], ['FLOAT_ADD', STACK[1], [STACK[0], STACK[1]]]]
    fp += [['COPY', STACK[i], [STACK[i+1]]] for i in range(7)]
    assert _shape(0, 2, 'FADDP', fp) is None
    fp[-1][2][0] = STACK[0]
    assert _shape(0, 2, 'FADDP', fp) == 'fp_pop_rotation'
    try:
        gate.accept([112, 1, 'RET', ret])
    except ValueError:
        pass
    else:
        raise AssertionError('overlapping listing accepted')
    print('synthetic controls passed')


class _DigestReader:
    """Hash the same compressed bytes the gzip reader consumes, including member headers."""

    def __init__(self, raw):
        self.raw = raw
        self.digest = hashlib.sha256()

    def read(self, size=-1):
        data = self.raw.read(size)
        self.digest.update(data)
        return data


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--self-test', action='store_true')
    p.add_argument('paths', type=Path, metavar='PATH', nargs='*', help='LISTING.jsonl.gz client-functions.tsv OUT_DIR')
    args = p.parse_args()
    if args.self_test and not args.paths:
        if not __debug__:
            p.error('self-test requires assertions enabled')
        return _self_test()
    if args.self_test or len(args.paths) != 3:
        p.error('expected LISTING.jsonl.gz client-functions.tsv OUT_DIR or --self-test')
    listing, functions, output = args.paths
    gate = RegionGate(functions)
    with listing.open('rb') as raw:
        reader = _DigestReader(raw)
        with gzip.open(reader, 'rt', encoding='utf-8') as rows:
            for line in rows:
                gate.accept(json.loads(line))
    result = gate.finish(output, reader.digest.hexdigest())
    print(json.dumps({'listing': result['listing'], 'bodies': result['bodies']}))


if __name__ == '__main__':
    main()
