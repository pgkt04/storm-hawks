"""Audit byte-level P-Code storage dependencies in a bounded straight-line window.

This is a metadata reader. It never evaluates an opcode, fetches guest memory,
resolves a transfer or interprets a register value. Offsets and widths are bytes.
"""

import argparse
import csv
import gzip
import json
import sys
from itertools import groupby, islice
from pathlib import Path


MAX_WINDOW = 4096
SIZES = (1, 2, 4, 8)
SPLIT_FLAGS = frozenset(0x200 + n for n in (0, 2, 4, 6, 7, 8, 9, 10, 11, 13, 17, 18, 19, 20))
BINARY = frozenset('INT_ADD INT_SUB INT_MULT INT_AND INT_OR INT_XOR'.split())
COMPARE = frozenset('INT_EQUAL INT_NOTEQUAL INT_LESS INT_SLESS INT_LESSEQUAL INT_SLESSEQUAL INT_CARRY INT_SCARRY INT_SBORROW'.split())
UNARY = frozenset(('COPY', 'INT_2COMP', 'INT_NEGATE'))
BOOL2 = frozenset(('BOOL_OR', 'BOOL_AND', 'BOOL_XOR'))
SHIFT = frozenset(('INT_LEFT', 'INT_RIGHT', 'INT_SRIGHT'))
FLOW = frozenset(('BRANCH', 'CBRANCH', 'BRANCHIND', 'CALL', 'CALLIND', 'RETURN'))


class Blocked(Exception):
    def __init__(self, *issues):
        super().__init__(*issues)
        self.issues = list(issues)


def issue(code, va=None, op=None, **facts):
    result = {'code': code}
    if va is not None:
        result['va'] = va
    if op is not None:
        result['op'] = op
    return {**result, **facts}


def load_names(path):
    names = {}
    with Path(path).open(encoding='utf-8', newline='') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            key = (int(row['offset'], 0), int(row['bytes']))
            name = row['name']
            if not name or key in names or min(key) < 0 or key[1] == 0:
                raise ValueError(f'invalid/duplicate register entry: {row!r}')
            names[key] = name
    if not names:
        raise ValueError('empty register manifest')
    return names


def scalar_register(off, size, names):
    # Explicit x86:LE:32 scope. In particular packed EFLAGS is NOT a byte
    # overlay of the split SLEIGH flag nodes. XMM/x87 and special regs excluded.
    if (off, size) not in names:
        return False
    if 0 <= off < 32:
        return (off % 4 == 0 and size in (1, 2, 4)) or (off % 4 == 1 and size == 1)
    return off in SPLIT_FLAGS and size == 1


def check_node(node, names, va, op):
    if not isinstance(node, (list, tuple)) or len(node) != 3:
        raise Blocked(issue('node-shape', va, op))
    space, off, size = node
    if space == 'space' and off == 'ram' and type(size) is int and size == 0:
        return
    if type(off) is not int or type(size) is not int or size not in SIZES or off < 0:
        raise Blocked(issue('unsupported-node', va, op, node=node))
    if space == 'register' and not scalar_register(off, size, names):
        raise Blocked(issue('register-outside-scope', va, op, node=node))
    if space not in ('register', 'unique', 'ram', 'const'):
        raise Blocked(issue('unknown-space', va, op, node=node))
    if space == 'ram' and off + size > 1 << 32:
        raise Blocked(issue('ram-span-out-of-range', va, op, node=node))
    if space == 'unique' and off + size > 1 << 64:
        raise Blocked(issue('unique-span-out-of-range', va, op, node=node))
    if space == 'const' and off >= 1 << (8 * size):
        raise Blocked(issue('constant-out-of-width', va, op, node=node))


def check_effect(name, out, ins, names, va, op):
    for node in ins:
        check_node(node, names, va, op)
    if out is not None:
        check_node(out, names, va, op)
    if name == 'STORE':
        good = (out is None and len(ins) == 3 and ins[0][0] == 'space'
                and ins[1][0] != 'space' and ins[1][2] == 4 and ins[2][0] != 'space')
    elif out is None or out[0] not in ('register', 'unique', 'ram'):
        good = False
    elif name == 'LOAD':
        good = len(ins) == 2 and ins[0][0] == 'space' and ins[1][0] != 'space' and ins[1][2] == 4
    else:
        sizes = tuple(node[2] for node in ins)
        width = out[2]
        if 0 in sizes:
            good = False
        elif name in BINARY:
            good = sizes == (width, width)
        elif name in COMPARE:
            good = len(sizes) == 2 and sizes[0] == sizes[1] and width == 1
        elif name in UNARY:
            good = sizes == (width,)
        elif name == 'BOOL_NEGATE':
            good = sizes == (1,) and width == 1
        elif name in BOOL2:
            good = sizes == (1, 1) and width == 1
        elif name in SHIFT:
            good = len(sizes) == 2 and sizes[0] == width
        elif name in ('INT_ZEXT', 'INT_SEXT'):
            good = len(sizes) == 1 and sizes[0] < width
        elif name == 'POPCOUNT':
            good = len(sizes) == 1
        elif name == 'SUBPIECE':
            good = len(sizes) == 2 and ins[1][0] == 'const' and ins[1][1] + width <= sizes[0]
        elif name == 'PIECE':
            good = len(sizes) == 2 and sum(sizes) == width
        else:
            raise Blocked(issue('unmodeled-op', va, op, opcode=name))
    if not good:
        raise Blocked(issue('unsupported-effect-shape', va, op, opcode=name))


def linear_ops(ops, va):
    # Reject the entire instruction before attributing any unconditional writes.
    if not isinstance(ops, (list, tuple)) or not ops:
        raise Blocked(issue('no-listed-effects', va))
    reasons = []
    for i, item in enumerate(ops):
        if not isinstance(item, (list, tuple)) or len(item) != 3:
            raise Blocked(issue('bad-op-record', va, i))
        name, _, ins = item
        if not isinstance(name, str) or not isinstance(ins, (list, tuple)):
            raise Blocked(issue('bad-op-record', va, i))
        if name == 'CALLOTHER':
            reasons.append(issue('opaque-userop', va, i, opcode=name))
        elif name in FLOW:
            local = (name in ('CBRANCH', 'BRANCH') and ins and isinstance(ins[0], (list, tuple))
                     and len(ins[0]) == 3 and ins[0][0] == 'const')
            reasons.append(issue('local-pcode-control' if local else 'control-boundary', va, i, opcode=name))
    if reasons:
        raise Blocked(*reasons)


def describe(writer):
    va, op, opcode, off, size = writer
    return {'va': va, 'op': op, 'opcode': opcode, 'span': [off, off + size]}


def source_parts(written, space, off, size):
    parts = []
    end = off + size
    for writer, group in groupby(range(off, end), written.get):
        start = next(group)
        stop = start + 1 + sum(1 for _ in group)
        part = {'span': [start, stop]}
        if writer is None:
            part['relation'] = 'live-in' if space == 'register' else 'undefined'
        else:
            woff, wsize = writer[-2:]
            if (woff, wsize) == (off, size):
                relation = 'exact'
            elif woff <= off and end <= woff + wsize:
                relation = 'wider-write'
            elif off <= woff and woff + wsize <= end:
                relation = 'narrower-write'
            else:
                relation = 'partial-overlap'
            part.update(relation=relation, writer=describe(writer))
        parts.append(part)
    return parts


def exit_fragments(registers):
    # Only written bytes; all unlisted register bytes retain their entry origin.
    parts = []
    for byte in sorted(registers):
        writer = registers[byte]
        if parts and byte == parts[-1]['span'][1] and registers[byte - 1] == writer:
            parts[-1]['span'][1] += 1
        else:
            parts.append({'span': [byte, byte + 1], 'writer': describe(writer)})
    return parts


def audit(rows, names, begin, end, *, all_reads=False):
    """Audit exact adjacent W2 rows, in listing order. No guest values accepted.

    Complete means byte-origin tracing completed, not permission to lower or run.
    By default reads lists only overlap witnesses; all_reads adds exact/live-in
    reads as well. A blocked window returns reasons and no exit facts.
    """
    result = {'schema': 'alias-guard/1', 'window': [begin, end]}
    regs, entry_views = {}, {}
    reads, narrow, same_op = [], [], []
    counts = dict(instructions=0, ops=0, register_reads=0, register_writes=0,
                  unique_reads=0, unique_writes=0, alias_reads=0)
    cursor = begin
    try:
        if not valid_window(begin, end):
            raise Blocked(issue('invalid-window'))
        for row in rows:
            if not isinstance(row, (list, tuple)) or len(row) != 4:
                raise Blocked(issue('bad-instruction-record'))
            va, size, mnemonic, ops = row
            if type(va) is not int or type(size) is not int or not 1 <= size <= 15 or not isinstance(mnemonic, str):
                raise Blocked(issue('bad-instruction-record'))
            if va != cursor or va + size > end:
                raise Blocked(issue('non-exact-coverage', va, expected=cursor, size=size))
            linear_ops(ops, va)
            unique = {}  # Never inherit the preceding instruction's temporary bindings.
            for i, (opcode, output, inputs) in enumerate(ops):
                check_effect(opcode, output, inputs, names, va, i)
                for slot, node in enumerate(inputs):
                    space, off, width = node
                    if space not in ('register', 'unique'):
                        continue
                    counts[space + '_reads'] += 1
                    if output is not None and output[0] == space:
                        dst, size_out = output[1:]
                        lo, hi = max(off, dst), min(off + width, dst + size_out)
                        if lo < hi and (off, width) != (dst, size_out):
                            same_op.append(dict(va=va, op=i, opcode=opcode, operand=slot, input=list(node),
                                                output=list(output), intersection=[lo, hi]))
                    parts = source_parts(regs if space == 'register' else unique, space, off, width)
                    alias = False
                    for part in parts:
                        relation = part['relation']
                        if relation == 'undefined':
                            raise Blocked(issue('unique-read-before-definition', va, i, opcode=opcode,
                                                operand=slot, node=list(node), sources=parts))
                        if relation == 'live-in':
                            # Distinct reads of an unwritten byte through different views
                            # require consistent input storage even if there are NO writes.
                            for b in range(*part['span']):
                                entry_views.setdefault(b, {}).setdefault((off, width), (va, i, slot))
                        elif relation != 'exact':
                            alias = True
                    counts['alias_reads'] += alias
                    if alias or all_reads:
                        reads.append(dict(va=va, op=i, opcode=opcode, operand=slot, node=list(node), sources=parts))
                # Commit only AFTER every input has been sampled, including RMW.
                if output is not None and output[0] in ('register', 'unique'):
                    space, off, width = output
                    counts[space + '_writes'] += 1
                    dest = regs if space == 'register' else unique
                    writer = (va, i, opcode, off, width)
                    for b in range(off, off + width):
                        dest[b] = writer
                    if space == 'register' and off < 32 and width < 4:
                        parents = [name for (base, w), name in names.items()
                                   if base <= off and off + width <= base + w and w > width
                                   and scalar_register(base, w, names)]
                        narrow.append(dict(writer=describe(writer), view=names[off, width], containing=parents))
            counts['instructions'] += 1
            counts['ops'] += len(ops)
            cursor += size
        if cursor != end:
            raise Blocked(issue('non-exact-coverage', expected=cursor, end=end))
    except Blocked as exc:
        return {**result, 'status': 'blocked', 'issues': exc.issues}
    overlaps = [{'byte': b, 'views': [{'name': names[off, w], 'span': [off, off + w], 'first_read': list(site)}
                                      for (off, w), site in sorted(views.items())]}
                for b, views in sorted(entry_views.items()) if len(views) > 1]
    if overlaps:
        result['entry_overlaps'] = overlaps
    if same_op:
        result['same_op_overlaps'] = same_op
    return {**result, 'status': 'traced', 'counts': counts, 'narrow_writes': narrow,
            'reads': reads, 'exit_register_writes': exit_fragments(regs)}


def valid_window(begin, end):
    return (type(begin) is int and type(end) is int and 0 <= begin < end <= 1 << 32
            and end - begin <= MAX_WINDOW)


def window_rows(listing, index, begin, end):
    if not valid_window(begin, end):
        raise ValueError(f'expected a nonempty half-open 32-bit window of at most {MAX_WINDOW} bytes')
    first, last = begin >> 16, (end - 1) >> 16
    bands = {}
    with Path(index).open(encoding='utf-8', newline='') as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            va = int(row['band_va'], 0)
            if first <= va >> 16 <= last:
                if va & 0xffff or va >> 16 in bands:
                    raise ValueError(f'misaligned or duplicate index band: {va:#x}')
                bands[va >> 16] = int(row['file_offset']), int(row['instructions'])
    with Path(listing).open('rb') as source:
        for band in range(first, last + 1):
            if band not in bands:
                raise ValueError(f'no index band for {band << 16:#x}')
            offset, count = bands[band]
            if offset < 0 or not 0 <= count <= 65536:
                raise ValueError(f'invalid index record for {band << 16:#x}')
            source.seek(offset)
            with gzip.GzipFile(fileobj=source, mode='rb') as member:
                for line in islice(member, count):
                    row = json.loads(line)
                    if not isinstance(row, list) or len(row) != 4 or type(row[0]) is not int or type(row[1]) is not int:
                        raise ValueError('invalid indexed row header')
                    if row[0] >> 16 != band:
                        raise ValueError('indexed member contains a row from a different band')
                    if row[0] >= end:
                        break
                    if row[0] + row[1] > begin:
                        yield row


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('listing', type=Path, help='indexed W2 .jsonl.gz; default sidecars: .tsv and .registers.tsv')
    parser.add_argument('begin', type=lambda v: int(v, 0), help='inclusive first VA (0x... or decimal)')
    parser.add_argument('end', type=lambda v: int(v, 0), help='exclusive ending VA')
    parser.add_argument('--index', type=Path)
    parser.add_argument('--registers', type=Path)
    parser.add_argument('--all-reads', action='store_true', help='include exact/live-in read origins as well as aliases')
    args = parser.parse_args(argv)
    try:
        stem = str(args.listing)
        names = load_names(args.registers or stem + '.registers.tsv')
        rows = window_rows(args.listing, args.index or stem + '.tsv', args.begin, args.end)
        report = audit(rows, names, args.begin, args.end, all_reads=args.all_reads)
    except (OSError, EOFError, csv.Error, KeyError, TypeError, ValueError) as exc:
        parser.exit(2, f'alias_guard: input error: {exc}\n')
    print(json.dumps(report, separators=(',', ':')))
    return int(report['status'] == 'blocked')


if __name__ == '__main__':
    sys.exit(main())
