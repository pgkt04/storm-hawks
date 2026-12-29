"""Lower whole, owned integer regions to C++20. No emulator, guest launch or native call-through."""
import argparse
import csv
import gzip
import hashlib
import io
import json
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from dup_load import fold

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
TEXT = (0x401000, 0x8a37f7)
BAND = 1 << 16
BASE = 0x400000
FLAGS = {512, 514, 516, 518, 519, 523}
WIDTHS = {1, 2, 4, 8}
RAM = ['space', 'ram', 0]
ESP = ['register', 16, 4]
EIP = ['register', 644, 4]
FOUR = ['const', 4, 4]
BINARY = {'INT_ADD': 'add', 'INT_SUB': 'sub', 'INT_MULT': 'mul', 'INT_AND': 'bit_and',
          'INT_OR': 'bit_or', 'INT_XOR': 'bit_xor'}
COMPARE = {f'INT_{k.upper()}': k for k in ('equal', 'less', 'sless', 'carry', 'scarry', 'sborrow')}
COMPARE.update(INT_NOTEQUAL='not_equal', INT_LESSEQUAL='less_equal', INT_SLESSEQUAL='sless_equal')
LOGIC = {'BOOL_AND': 'bool_and', 'BOOL_OR': 'bool_or', 'BOOL_XOR': 'bool_xor', 'BOOL_NEGATE': 'bool_negate'}
SHIFTS = {'INT_LEFT': 'shl', 'INT_RIGHT': 'shr', 'INT_SRIGHT': 'sar'}
OPS = {'INT_ZEXT': 'zext', 'INT_SEXT': 'sext', 'INT_2COMP': 'negate', 'INT_NEGATE': 'invert', 'POPCOUNT': 'popcount'}
SUFFIX = 'O NO C NC Z NZ BE A S NS P NP L GE LE G'.split()
CONDITIONS = {'J' + x for x in SUFFIX}
ALLOWED = set('MOV PUSH POP LEA MOVZX MOVSX ADD SUB CMP TEST INC DEC NEG NOT AND OR XOR RET CALL JMP '
              'IMUL SHL SHR SAR NOP CDQ CWDE'.split()) | CONDITIONS | {'SET' + x for x in SUFFIX}
SHIFT_FORMS = {'SHL', 'SHR', 'SAR'}


class Refuse(Exception):
    pass


def require(ok, why):
    if not ok:
        raise Refuse(why)


def constant(value):
    return f'{value:#x}u' + ('ll' if value > 0xffffffff else '')


def operand(v):
    space, off, size = v
    require(size in WIDTHS, 'operand-width')
    if space == 'register':
        require((off < 32 and off >= 0 and size <= 4 and off + size <= 32) or
                (off in FLAGS and size == 1), 'register-class')
    elif space == 'ram':
        require(0 <= off <= 0xffffffff, 'address-overflow')
    else:
        require(space in ('unique', 'const'), 'operand-space')


class Lower:
    def __init__(self, va, size, form):
        self.code = [f'// guest {va:#x}', '{', f'Step s(m,{va:#x},{size});']
        self.temps = {}
        self.form = form
        self.wrote = False
        self.flags = set()
        self.condition = None
        self.af = False
        self.count = None
        self.prior = set()

    def read(self, v):
        operand(v)
        space, off, size = v
        if space == 'const':
            return constant(off & ((1 << (8 * size)) - 1))
        if space == 'unique':
            require((off, size) in self.temps, 'undefined-or-partial-temporary')
            return self.temps[off, size]
        if space == 'ram':
            return f's.load({constant(off)},{size})'
        if off in FLAGS and off not in self.flags and self.form in SHIFT_FORMS:
            self.prior.add(off)
            return f's.prior_flag({off})'
        return f's.flag({off})' if off in FLAGS else f's.reg({off},{size})'

    def write(self, v, expr, index):
        operand(v)
        space, off, size = v
        if space == 'unique':
            for addr, length in tuple(self.temps):
                if addr < off + size and addr + length > off:
                    del self.temps[addr, length]
            name = f't{index}'
            self.temps[off, size] = name
            self.code.append(f'[[maybe_unused]] const Word {name}={expr};')
        elif space == 'ram':
            self.store(constant(off), size, expr)
        elif space == 'register' and off in FLAGS:
            self.flags.add(off)
            self.code.append(f's.set_flag({off},{expr});')
        else:
            require(space == 'register', 'immutable-write')
            self.code.append(f's.put({off},{size},{expr});')

    def store(self, addr, size, expr):
        require(not self.wrote, 'multiple-stores')
        self.code.append(f's.store({addr},{size},{expr});')
        self.wrote = True

    def op(self, op, out, ins, idx):
        if op == 'CBRANCH':
            require(out is None and len(ins) == 2 and ins[1][2] == 1, 'branch-shape')
            self.condition = self.read(ins[1])
            return
        if op == 'BRANCH':
            require(out is None and len(ins) == 1, 'branch-shape')
            return
        if op in ('LOAD', 'STORE'):
            require(ins[0] == RAM and ins[1][2] == 4, 'memory-space')
            addr = self.read(ins[1])
            if op == 'STORE':
                require(out is None and len(ins) == 3, 'store-shape')
                self.store(addr, ins[2][2], self.read(ins[2]))
            else:
                require(out and len(ins) == 2, 'load-shape')
                self.write(out, f's.load({addr},{out[2]})', idx)
            return
        require(out is not None and len(ins) in (1, 2), 'unsupported-op')
        # A self-XOR, AND with zero or OR with an all-ones immediate defines the
        # written bytes independently of the old GPR. Never drop a RAM access.
        if len(ins) == 2 and out == ins[0] and out[0] == 'register' and 0 <= out[1] < 32:
            if self.form == 'XOR' and op == 'INT_XOR' and out == ins[1]:
                self.write(out, 'Word{0}', idx)
                return
            if (self.form, op) in (('OR', 'INT_OR'), ('AND', 'INT_AND')):
                operand(out)
                bits = (1 << (8 * out[2])) - 1 if self.form == 'OR' else 0
                if ins[1] == ['const', bits, out[2]]:
                    self.write(out, constant(bits), idx)
                    return
        args = [self.read(x) for x in ins]
        a, size, dest = args[0], ins[0][2], out[2]
        width = size * 8
        if op == 'COPY':
            require(len(args) == 1 and dest == size, 'copy-width')
            expr = a
        elif op in BINARY or op in COMPARE:
            require(len(ins) == 2 and size == ins[1][2] and dest == (1 if op in COMPARE else size), 'binary-width')
            if op in ('INT_SCARRY', 'INT_SBORROW') and out == ['register', 523, 1]:
                # Ghidra x86 does not emit the auxiliary carry into the register file.
                require(self.form in ('ADD', 'SUB', 'CMP', 'INC', 'DEC', 'NEG'), 'auxiliary-carry-form')
                symbol = '+' if op == 'INT_SCARRY' else '-'
                self.code.append(f's.set_flag(516,(({a}^{args[1]}^({a}{symbol}{args[1]}))>>4)&1);')
                self.af = True
            fn = BINARY.get(op) or COMPARE[op]
            expr = f'{fn}({a},{args[1]},{width})'
        elif op in LOGIC:
            require(all(x[2] == 1 for x in ins) and dest == 1 and len(args) == (1 if op == 'BOOL_NEGATE' else 2), 'bool-width')
            expr = f'{LOGIC[op]}({",".join(args)})'
        elif op in SHIFTS:
            require(len(ins) == 2 and dest == size, 'shift-width')
            expr = f'{SHIFTS[op]}({a},{args[1]},{width})'
        elif op in ('INT_SEXT', 'INT_ZEXT'):
            require(len(ins) == 1 and size < dest, 'extension-width')
            expr = f'{OPS[op]}({a},{width},{dest * 8})'
        elif op == 'SUBPIECE':
            require(len(ins) == 2 and ins[1][0] == 'const' and ins[1][1] + dest <= size, 'subpiece-offset')
            expr = f'subpiece({a},{args[1]},{dest * 8})'
        elif op in OPS:
            require(len(ins) == 1 and (op == 'POPCOUNT' or size == dest), 'unary-width')
            expr = f'{OPS[op]}({a},{width})'
        else:
            raise Refuse('op:' + op)
        self.write(out, expr, idx)
        if self.form in SHIFT_FORMS and op == 'INT_AND' and ins[1][:2] == ['const', 31]:
            require(self.count is None and out[0] == 'unique', 'shift-count')
            self.count = self.temps[out[1], out[2]]

    def retire(self):
        if self.form in ('AND', 'OR', 'XOR', 'TEST'):
            self.code.append('s.invalidate(516);')
        elif self.form == 'IMUL':
            require({512, 523} <= self.flags, 'imul-flags')
            self.code.extend(f's.invalidate({off});' for off in (514, 516, 518, 519))
        elif self.form in SHIFT_FORMS:
            # Shift count zero preserves input flags; undefined outputs cannot authorize a branch.
            self.code.extend(f's.invalidate({off});' for off in (512, 516, 523))
            if self.prior:
                require(self.count is not None and self.prior <= self.flags, 'shift-count')
                self.code.extend(f's.keep_unknown({off},{self.count});' for off in (514, 518, 519))
        elif self.form in ('ADD', 'SUB', 'CMP', 'INC', 'DEC', 'NEG'):
            require(self.af, 'missing-auxiliary-carry')
        if self.condition:
            self.code.append(f'const bool taken={self.condition}!=0;')
        self.code.append('s.retire();')

    def finish(self, target):
        self.retire()
        if target is not None:
            self.code.append(('if(taken) ' if self.condition else '') + f'goto L{target:x};')
        self.code.append('}')
        return self.code


def transfer(va, size, form, ops, owner, image):
    raw = image[va - BASE:va - BASE + size]
    if form == 'CALL':
        require(size == 5 and raw[0] == 0xe8, 'not-near-direct-call')
        resume = va + size
        target = (resume + int.from_bytes(raw[1:], 'little', signed=True)) & 0xffffffff
        require(ops == [['INT_SUB', ESP, [ESP, FOUR]], ['STORE', None, [RAM, ESP, ['const', resume, 4]]],
                        ['CALL', None, [['ram', target, 4]]]], 'call-shape')
        return f'return s.call({owner:#x},{target:#x},{resume:#x});', (va, target, resume)
    # F3 C3 is the branch-prediction hint spelling of a plain near RET.
    require(len(raw) == size and (raw in (b'\xc3', b'\xf3\xc3') or (size == 3 and raw[0] == 0xc2)),
            'return-encoding')
    amount = int.from_bytes(raw[1:], 'little') if size == 3 else 0
    expected = [['LOAD', EIP, [RAM, ESP]], ['INT_ADD', ESP, [ESP, FOUR]]]
    if size == 3:
        expected.append(['INT_ADD', ESP, [ESP, ['const', amount, 4]]])
    require(ops == expected + [['RETURN', None, [EIP]]], 'return-shape')
    return f'return s.ret({amount});', None


def lower_ops(lower, ops, tail):
    lowered = fold(lower.form, ops)
    for i, (opcode, out, ins) in enumerate(lowered):
        if opcode in ('BRANCH', 'CBRANCH'):
            require(tail is not None and i == len(lowered) - 1, 'instruction-internal-control')
        lower.op(opcode, out, ins, i)


def emit_region(entry, rows, image):
    by_va = {row[0]: row for row in rows}
    require(len(by_va) == len(rows) and entry in by_va, 'bad-entry')
    starts, resumable, calls = {entry}, {entry}, []
    blocks = {}
    successors = {}
    for va, size, form, ops in rows:
        require(form in ALLOWED and (ops or form == 'NOP'), 'instruction:' + form)
        nxt = va + size
        lower = Lower(va, size, form)
        if form in ('CALL', 'RET'):
            stmt, edge = transfer(va, size, form, ops, entry, image)
            blocks[va] = lower.code + [stmt, '}']
            successors[va] = []
            if edge:
                require(nxt in by_va, 'missing-call-resume')
                calls.append(edge)
                starts.add(nxt)
                resumable.add(nxt)
                successors[va].append(nxt)
            continue
        tail = None
        successors[va] = []
        if form in CONDITIONS or form == 'JMP':
            control = 'BRANCH' if form == 'JMP' else 'CBRANCH'
            require(ops and ops[-1][0] == control and ops[-1][2] and ops[-1][2][0][0] == 'ram', 'non-local-transfer')
            tail = ops[-1][2][0][1]
            require(tail in by_va, 'out-of-body-branch')
            starts.add(tail)
            successors[va].append(tail)
        if form != 'JMP':
            require(nxt in by_va, 'truncated-fallthrough')
            successors[va].append(nxt)
        lower_ops(lower, ops, tail)
        blocks[va] = lower.finish(tail)
    todo, seen = [entry], set()
    while todo:
        pc = todo.pop()
        if pc not in seen:
            seen.add(pc)
            todo.extend(successors[pc])
    require(len(seen) == len(rows), 'unreachable-fragment')
    lines = [f'Transfer fn_{entry:x}(Machine& m,u32 pc){{', 'switch(pc){']
    lines.extend(f'case {va:#x}:goto L{va:x};' for va in sorted(resumable))
    lines.extend(['default: throw Fault{Stop::unknown_pc,pc};', '}'])
    for va in sorted(by_va):
        if va in starts:
            lines.append(f'L{va:x}:')
        lines.extend(blocks[va])
    lines.append('}')
    return '\n'.join(lines) + '\n', calls


def stable(path, data):
    if path.exists() and path.read_bytes() == data:
        return 0
    path.write_bytes(data)
    return 1


def shard(entry):
    return f'band_{entry // BAND:04x}.cpp'


def bounds(row):
    return [(int(start, 16), int(end, 16) + 1) for start, end in
            (part.split('-') for part in row['inclusive_ranges'].split(';'))]


def listing(directory, selected):
    meta = json.loads((directory / 'index.json').read_bytes())
    require(meta['sha256'] == IMAGE and meta['language'] == 'x86:LE:32:default', 'listing-identity')
    src = directory / 'sho.text.jsonl.gz'
    index = directory / (src.name + '.tsv')
    require(hashlib.sha256(index.read_bytes()).hexdigest() == meta['artifacts'][index.name], 'listing-index')
    with src.open('rb') as f, index.open(encoding='ascii') as idx:
        for rec in csv.DictReader(idx, delimiter='\t'):
            band = int(rec['band_va'], 16)
            if band not in selected:
                continue
            f.seek(int(rec['file_offset']))
            buf = f.read(int(rec['compressed_bytes']))
            require(hashlib.sha256(buf).hexdigest() == meta['bands'][rec['band_va']], 'listing-digest')
            for line in gzip.decompress(buf).splitlines():
                yield int(line[1:line.index(b',')]), line


def gather(directory, ranges):
    # Each address band is decompressed once even for discontiguous bodies.
    fragments = sorted((lo, hi, entry) for entry, spans in ranges.items() for lo, hi in spans)
    require(all(a[1] <= b[0] for a, b in zip(fragments, fragments[1:])), 'overlapping-owners')
    needed = {k * BAND for lo, hi, _ in fragments for k in range(lo // BAND, (hi - 1) // BAND + 1)}
    rows = defaultdict(list)
    current = iter(listing(directory, needed))
    va, line = next(current, (TEXT[1], None))
    for lo, hi, owner in fragments:
        while va < lo:
            va, line = next(current, (TEXT[1], None))
        pos = lo
        while va < hi:
            row = json.loads(line)
            require(va == pos and 1 <= row[1] <= 15, 'partial-or-missing-instruction')
            pos = va + row[1]
            rows[owner].append(row)
            va, line = next(current, (TEXT[1], None))
        require(pos == hi, 'incomplete-fragment')
        if ranges[owner][-1][1] == hi:
            yield owner, rows.pop(owner)


def build(wave, image, target, only=None):
    require(hashlib.sha256(image).hexdigest() == IMAGE, 'wrong-image')
    db = wave / 'export'
    manifest = json.loads((db / 'repair.json').read_bytes())
    table = (db / 'functions.tsv').read_bytes()
    require(hashlib.sha256(table).hexdigest() == manifest['functions_sha256'], 'function-table-digest')
    entries, skipped = {}, {}
    for record in csv.DictReader(io.StringIO(table.decode('utf-8')), delimiter='\t'):
        addr = int(record['entry_va'], 16)
        if only is not None and addr // BAND != only:
            continue
        if record['thunk'] != '0':
            skipped[addr] = 'thunk'
        elif record['name'].startswith(('Unwind@', 'Catch@', 'Catch_All@')):
            skipped[addr] = 'exception-handler'
        else:
            entries[addr] = sorted(bounds(record))
    require(entries, 'no-regions')
    dest = target / 'shards'
    dest.mkdir(exist_ok=True, parents=True)
    emitted = {}
    edges = []
    files = defaultdict(list)
    for entry, rows in gather(db / 'indexed', entries):
        try:
            body, calls = emit_region(entry, rows, image)
        except Refuse as error:
            skipped[entry] = str(error)
            continue
        edges.extend(calls)
        emitted[entry] = (len(rows), sum(len(r[3]) for r in rows), sum(r[1] for r in rows),
                          len(calls), sum(r[2] in CONDITIONS for r in rows))
        files[shard(entry)].append((entry, body))
    require(emitted, 'nothing-supported')
    writes = 0
    for name, content in sorted(files.items()):
        text = '#include "machine.hpp"\nnamespace pcode::integer {\n'
        text += ''.join(body for _, body in sorted(content))
        writes += stable(dest / name, (text + '}\n').encode())
    labels = ('instructions', 'ops', 'bytes', 'direct_calls', 'conditional_branches')
    report = dict(zip(labels, map(sum, zip(*emitted.values()))))
    if only is not None:
        # A single-band preview must never silently change the whole-program dispatch table.
        return {**report, 'preview_band': only, 'emitted': len(emitted), 'changed': writes}
    lines = ['entry_va\tstatus\treason\tinstructions\tops\tshard\tbytes\tdirect_calls\tconditional_branches']
    for addr in sorted(emitted.keys() | skipped.keys()):
        if addr in emitted:
            n, o, b, c, j = emitted[addr]
            lines.append(f'{addr:08x}\temitted\t\t{n}\t{o}\t{shard(addr)}\t{b}\t{c}\t{j}')
        else:
            lines.append(f'{addr:08x}\tomitted\t{skipped[addr]}\t\t\t\t\t\t')
    writes += stable(target / 'regions.tsv', ('\n'.join(lines) + '\n').encode())
    admitted = [e for e in edges if e[1] in emitted]
    dispatch = ['#include "machine.hpp"', 'namespace pcode::integer {']
    dispatch += [f'Transfer fn_{va:x}(Machine&,u32);' for va in sorted(emitted)]
    dispatch.append(f'constexpr std::array<CallEdge,{len(admitted)}> internal{{{{')
    dispatch += ['{%#x,%#x,%#x},' % x for x in sorted(admitted)]
    dispatch += ['}};', 'std::span<const CallEdge> edges(){return internal;}',
                 'Transfer dispatch(Machine& m,Transfer t){', 'switch(t.owner){']
    dispatch += [f'case {va:#x}: return fn_{va:x}(m,t.pc);' for va in sorted(emitted)]
    dispatch += ['default: throw Fault{Stop::unknown_pc,t.pc};', '}', '}', '}']
    writes += stable(target / 'dispatch.cpp', ('\n'.join(dispatch) + '\n').encode())
    cmake = ['set(GUEST_SOURCES', '  "${CMAKE_CURRENT_LIST_DIR}/dispatch.cpp"']
    cmake += [f'  "${{CMAKE_CURRENT_LIST_DIR}}/shards/{fn}"' for fn in sorted(files)]
    writes += stable(target / 'sources.cmake', ('\n'.join(cmake + [')']) + '\n').encode())
    return {**report, 'entries': len(emitted) + len(skipped), 'emitted': len(emitted), 'changed': writes,
            'shards': len(files), 'internal_edges': len(admitted), 'refused': dict(Counter(skipped.values()).most_common())}


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('wave', type=Path)
    cli.add_argument('--preview', type=lambda n: int(n, 0), help='entry VA to preview one private 64 KiB band')
    opts = cli.parse_args()
    only = None if opts.preview is None else opts.preview // BAND
    output = opts.wave / 'derived' / ('integer' if only is None else f'preview_{only:04x}')
    original = Path(__file__).resolve().parents[3] / 'Storm Hawks Sky Race/dev/game/sho.exe'
    print(json.dumps(build(opts.wave, original.read_bytes(), output, only)))
