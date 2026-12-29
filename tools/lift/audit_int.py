"""Strict text-only audit of the pinned W2 integer emission. No emitter imports."""
import argparse
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
import re
import struct

PILOT = '375b12ee2155443c03331e52261a9dd3e1dcbeadc42a7165da96a640c4b0e997'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
SIZE = {'u8': 1, 'u16': 2, 'u32': 4, 'u64': 8}
TYPE = r'u(?:8|16|32|64)'
HEX = r'0x[0-9a-f]+'
ATOM = rf'(?:get\(s, reg::[A-Z]+\)|u_[0-9a-f]+|{TYPE}\{{{HEX}\}})'


class Reject(ValueError):
    pass


def require(ok, reason):
    if not ok:
        raise Reject(reason)


def same(actual, expected, where):
    # True == 1 in Python; sizes, spans and counts must be integers.
    if type(actual) is not type(expected):
        raise Reject(f'{where}: expected {type(expected).__name__}')
    if isinstance(expected, dict):
        require(actual.keys() == expected.keys(), f'{where}: wrong keys {actual.keys() ^ expected.keys()}')
        for key, value in expected.items():
            same(actual[key], value, f'{where}.{key}')
    elif isinstance(expected, list):
        require(len(actual) == len(expected), f'{where}: expected {len(expected)} items')
        for pos, value in enumerate(expected):
            same(actual[pos], value, f'{where}[{pos}]')
    elif actual != expected:
        raise Reject(f'{where}: expected {expected!r}, found {actual!r}')


def distinct(pairs):
    obj = dict(pairs)
    require(len(obj) == len(pairs), 'duplicate JSON key')
    return obj


def digest(raw):
    return sha256(raw).hexdigest()


def pinned(raw):
    same(digest(raw), PILOT, 'raw pilot SHA-256')
    data = json.loads(raw)
    same(data['input']['sha256'], IMAGE, 'pilot image SHA-256')
    return data


def check_image(raw, unit):
    # Only interpret PE offsets *after* pinning the entire file. No image load.
    same(digest(raw), IMAGE, 'raw image SHA-256')
    pe, = struct.unpack_from('<I', raw, 0x3c)
    count, optional = struct.unpack_from('<H12xH', raw, pe + 6)
    base, = struct.unpack_from('<I', raw, pe + 52)
    sections = [struct.unpack_from('<8sIIII', raw, pe + 24 + optional + i * 40)
                for i in range(count)]
    ((_, virtual, rva, size, offset),) = [s for s in sections if s[0].rstrip(b'\0') == b'.text']
    start, end = int(unit['start'], 16), int(unit['end_exclusive'], 16)
    rel = start - base - rva
    require(0 <= rel < rel + end - start <= min(size, virtual), 'region not file-backed .text')
    payload = raw[offset + rel:offset + rel + end - start]
    same(digest(payload), unit['sha256'], 'region bytes')
    pos = 0
    for row in unit['instructions']:
        same(start + pos, int(row['va'], 16), 'instruction boundary')
        nxt = pos + row['bytes']
        same(digest(payload[pos:nxt]), row['sha256'], row['va'] + ' bytes')
        pos = nxt
    same(pos, len(payload), 'region length')
    return {'sha256': IMAGE, 'file_offset': offset + rel, 'instruction_hashes': len(unit['instructions'])}


class Lines:
    """Consume nonblank physical lines with no skipping of unrecognized syntax."""
    def __init__(self, raw):
        text = raw.decode('ascii').replace('\r\n', '\n')
        require(not re.search(r'[^\x20-\x7e\n\t]|\\', text), 'control character or line splice')
        self.lines = text.split('\n')
        self.pos = 0

    def pop(self):
        while self.pos < len(self.lines):
            value = self.lines[self.pos].strip()
            self.pos += 1
            if value:
                return value
        raise Reject('unexpected end of header')

    def expect(self, *lines):
        for line in lines:
            got = self.pop()
            same(got, line, f'line {self.pos}')

    def parse(self, pattern, text=None):
        if text is None:
            text = self.pop()
        match = re.fullmatch(pattern, text)
        if match is None:
            raise Reject(f'line {self.pos}: unexpected syntax: {text!r}')
        return match.groups()


def bindings(src, registers):
    spans = {name: ['register', off, size] for name, off, size in registers}
    extent = max(int(off, 16) + size for _, off, size in registers)
    src.expect(f'using State = RegisterFile<{extent:#x}>;', 'namespace reg {')
    declared = {}
    for _ in spans:
        kind, off, name = src.parse(rf'inline constexpr Register<({TYPE}), ({HEX})> (\w+)\{{\}};')
        declared[name] = ['register', off, SIZE[kind]]
    same(declared, spans, 'register declarations')
    src.expect('}  // namespace reg')
    return declared


class Expressions:
    """Recover varnodes from typed statements in a single instruction scope."""
    def __init__(self, src, registers):
        self.src = src
        self.symbols = dict(registers)

    def atom(self, text):
        if '{' in text:
            kind, value = text[:-1].split('{')
            return ['const', value, SIZE[kind]]
        name = text[12:-1] if text.startswith('get(') else text
        require(name in self.symbols, f'line {self.src.pos}: unknown operand {name}')
        return self.symbols[name]

    def assignment(self, op, loaded=None):
        src = self.src
        line = src.pop()
        kind = None
        if line.startswith('set('):
            name, rhs = src.parse(r'set\(s, reg::(\w+), (.+)\);', line)
            require(not name.startswith('u_'), f'line {src.pos}: not a register')
        else:
            kind, name, rhs = src.parse(rf'(?:\[\[maybe_unused\]\] )?(?:({TYPE}) )?(u_[0-9a-f]+) = (.+);', line)
        if kind:
            require(name not in self.symbols, f'line {src.pos}: redeclaration')
            out = ['unique', '0x' + name[2:], SIZE[kind]]
        else:
            require(name in self.symbols, f'line {src.pos}: undeclared destination')
            out = self.symbols[name]
        where = f'line {src.pos} {op["op"]}'
        same(out, op['out'], where + ' destination')
        if loaded is not None:
            same(rhs, loaded, where + ' load result')
        elif re.fullmatch(ATOM, rhs):
            same(op['op'], 'COPY', where + ' operation')
            same([self.atom(rhs)], op['inputs'], where + ' operands')
        else:
            func, template, offset, first, second = src.parse(
                rf'([a-z_]+)<({TYPE})(?:, (\d+))?>\(({ATOM})(?:, ({ATOM}))?\)', rhs)
            same(func, op['op'].lower(), where + ' helper')
            args = [self.atom(first)]
            if second:
                args.append(self.atom(second))
            if offset is not None:
                # SUBPIECE's 4-byte P-Code offset is lowered to a byte template index.
                require(func == 'subpiece' and offset == str(int(offset)), where + ' invalid slice index')
                args.append(['const', hex(int(offset)), 4])
            same(args, op['inputs'], where + ' operands')
            width = out[2] if func in {'subpiece', 'int_zext', 'int_sext'} else args[0][2]
            same(SIZE[template], width, where + ' template width')
        if kind:
            self.symbols[name] = out

    def load(self, op, i):
        src = self.src
        kind, = src.parse(rf'({TYPE}) o{i}\{{\}};')
        same(SIZE[kind], op['out'][2], f'line {src.pos} read width')
        (addr,) = src.parse(rf'if \(const Status st = h\.load\(insn\.at\({i}\), ({ATOM}), o{i}\); '
                            rf'st != Status::ok\) return stop\({i}, st\);')
        same(op['space'], 'ram', 'read space')
        same(self.atom(addr), op['inputs'][1], f'line {src.pos} read address')
        self.assignment(op, f'o{i}')

    def adjust(self, op, i):
        a, b = self.src.parse(rf'h\.add_adjust_flag\(insn\.at\({i}\), ({ATOM}), ({ATOM})\);')
        same([self.atom(a), self.atom(b)], op['inputs'], f'line {self.src.pos} AF inputs')

    def transfer(self, op, i):
        (target,) = self.src.parse(rf'return Exit\{{ExitKind::ret, insn\.at\({i}\), ({ATOM}), 0, Status::ok\}};')
        same([self.atom(target)], op['inputs'], 'return target')


def instruction(src, regs, row, reads):
    va, n, form = row['va'], row['bytes'], row['mnemonic']
    ops = row['ops']
    src.expect(f'case {va}: {{  // {form}, {n} bytes')
    result = {'va': va, 'bytes': n, 'mnemonic': form, 'ops': [], 'rollback': [],
              'x87': None, 'host_supplies_omitted': ['AF'] if form == 'ADD' else []}
    if form == 'IMUL':
        src.expect('// SF, ZF, AF, PF: architecturally undefined; invalidate on retirement.')
        result['invalidated_flags'] = ['SF', 'ZF', 'AF', 'PF']
    if any(op['op'] == 'LOAD' for op in ops):
        # The first (only physical) read precedes all register writes in this pilot.
        src.expect(f'constexpr Insn insn{{{va}, {n}}};',
                   'const auto stop = [&](u16 op, Status status) {',
                   'return Exit{ExitKind::stopped, insn.at(op), 0, 0, status};', '};')
    expr = Expressions(src, regs)
    leader = None
    for i, op in enumerate(ops):
        tag = op['op']
        src.expect(f'// {i}: {tag}')
        span = {'op': tag, 'category': 'emitted_exact', 'lines': [src.pos]}
        if tag == 'LOAD':
            if leader is None:
                require(not any(prev['out'][0] == 'register' for prev in ops[:i]),
                        'register rollback would be required')
                leader = i
                expr.load(op, i)
                span['category'] = 'host_memory'
                reads.append({'va': va, 'op': i, 'bytes': op['out'][2], 'reuse': []})
            else:
                # Only the pinned ADD has redundant reads. Its intervening writes
                # are to flag registers, disjoint from both unique temporaries.
                same(op, ops[leader], f'{va} repeated LOAD')
                require(form == 'ADD' and op['out'][0] == op['inputs'][1][0] == 'unique'
                        and all(mid == op or (mid['op'] in {'INT_CARRY', 'INT_SCARRY'}
                                             and mid['out'][0] == 'register')
                                for mid in ops[leader + 1:i]), 'unproved coalescing')
                src.expect(f'// Same architectural read as op {leader}.')
                expr.assignment(op, f'o{leader}')
                span.update(category='coalesced_load', same_read_as=leader)
                reads[-1]['reuse'].append(i)
        elif tag == 'RETURN':
            expr.transfer(op, i)
            span['category'] = 'transfer'
        else:
            if tag == 'INT_CARRY' and form == 'ADD':
                expr.adjust(op, i)
            expr.assignment(op)
        if form == 'IMUL' and i == len(ops) - 1:
            src.expect('h.imul_flags(get(s, reg::CF));')
        span['lines'].append(src.pos)
        result['ops'].append(span)
    src.expect('}')
    if ops[-1]['op'] != 'RETURN':
        src.expect('[[fallthrough]];')
    return result


def dispatch(src, rows, start, size):
    # Closed grammar for the non-P-Code wrapper; extra statements are not ignored.
    src.expect('default:', 'return Exit{ExitKind::not_entry, Site{entry, 0, Site::whole_instruction}, entry, 0, Status::ok};',
               '}', '}', '[[nodiscard]] constexpr bool is_entry(u32 va) noexcept {', 'switch (va) {')
    for row in rows:
        src.expect(f'case {row["va"]}:')
    src.expect('return true;', 'default:', 'return false;', '}', '}',
               '// Runs one region from any emitted instruction to its next transfer.',
               'template <Host<State> H>', 'Exit enter(State& s, H& h, u32 va) {',
               f'if (va - {start:#x}u < {size:#x}u) return region_{start:08x}(s, h, va);',
               'return Exit{ExitKind::not_entry, Site{va, 0, Site::whole_instruction}, va, 0, Status::ok};', '}',
               '// Follows guest transfers while their target is emitted. Return targets come',
               '// from guest memory; host call structure is never assumed.',
               'template <Host<State> H>', 'Exit run(State& s, H& h, u32 va) {',
               'Exit e = enter(s, h, va);', 'while ((e.kind == ExitKind::call || e.kind == ExitKind::ret ||',
               'e.kind == ExitKind::fallthrough) && is_entry(e.target))', 'e = enter(s, h, e.target);',
               'return e;', '}', '}  // namespace integer_pilot')
    require(not any(line.strip() for line in src.lines[src.pos:]), 'extra text after namespace')


def audit(data, header, coverage):
    unit, = data['units']
    start = int(unit['start'], 16)
    function = hex(int(unit['function_va'], 16))
    src = Lines(header)
    src.expect(f'// Generated by lift_emit.py from P-Code export sha256 {PILOT}.',
               f'// Image sha256 {IMAGE}. Do not edit; private analysis output.', '#pragma once',
               '#include "int_ops.hpp"', '#include "pcode_runtime.hpp"',
               'namespace integer_pilot {', 'using namespace pcode;')
    regs = bindings(src, data['registers'])
    src.expect(f'// Region [{start:#x}, {unit["end_exclusive"]}) of function {function},',
               f'// code sha256 {unit["sha256"]}.', 'template <Host<State> H>',
               f'Exit region_{start:08x}(State& s, H& h, u32 entry) {{', 'switch (entry) {')
    reads = []
    rows = [instruction(src, regs, row, reads) for row in unit['instructions']]
    dispatch(src, rows, start, int(unit['end_exclusive'], 16) - start)
    same([r['bytes'] for r in reads], [2, 4, 4], 'architectural read widths')
    same([r['reuse'] for r in reads], [[], [3, 5], []], 'coalesced sites')
    by_category = Counter(op['category'] for row in rows for op in row['ops'])
    labels = Counter(op['op'] for row in rows for op in row['ops'])
    totals = {'regions': 1, 'instructions': len(rows), 'ops': labels.total(),
              'by_category': dict(by_category), 'x87_instructions': 0,
              'instructions_with_omitted_effects': sum(bool(r['host_supplies_omitted']) for r in rows)}
    region = {'function': function, 'start': unit['start'], 'end_exclusive': unit['end_exclusive'],
              'sha256': unit['sha256'], 'instructions': rows}
    same(coverage, {'pilot_sha256': PILOT, 'image_sha256': IMAGE, 'registers_sha256': None,
                    'totals': totals, 'regions': [region],
                    'claim': 'generation coverage only; not compiled, executed or compared'}, 'coverage')
    return {'pilot_sha256': PILOT, 'image_sha256': IMAGE, 'region_sha256': unit['sha256'],
            'registers': len(regs), 'totals': totals, 'labels': dict(labels),
            'architectural_reads': reads, 'host_AF': 'before INT_CARRY on ADD',
            'undefined_on_IMUL': rows[1]['invalidated_flags']}


def controls(data, header, coverage):
    """Use the same audit path as the positive case; never write the mutations."""
    caught = {}

    def negative(name, changed):
        try:
            audit(data, changed, coverage)
        except Reject as exc:
            caught[name] = str(exc)
        else:
            raise Reject('undetected mutation: ' + name)

    unit, = data['units']
    changes = [
        ('pilot identity', PILOT, '0' * 64),
        ('image identity', IMAGE, '0' * 64),
        ('region identity', unit['sha256'], '0' * 64),
        ('register width', 'Register<u32, 0x10>', 'Register<u16, 0x10>'),
        ('register offset', 'Register<u8, 0x202>', 'Register<u8, 0x203>'),
        ('mnemonic', '// MOVZX,', '// MOVSX,'),
        ('label opcode', '// 0: INT_ADD', '// 0: INT_SUB'),
        ('label ordinal', '// 2: INT_MULT', '// 3: INT_MULT'),
        ('address base', 'get(s, reg::ESP)', 'get(s, reg::ECX)'),
        ('narrow read', 'u16 o1{};', 'u32 o1{};'),
        ('read site', 'h.load(insn.at(1)', 'h.load(insn.at(2)'),
        ('fault site', 'return stop(1, st);', 'return stop(0, st);'),
        ('ignored load failure', 'st != Status::ok', 'st == Status::ok'),
        ('load result', 'u_17100 = o1;', 'u_17100 = o0;'),
        ('destination width', 'u16 u_17100', 'u32 u_17100'),
        ('extension sign', 'int_zext<u32>', 'int_sext<u32>'),
        ('extension width', 'int_sext<u64>', 'int_sext<u32>'),
        ('constant width', 'u32{0x104}', 'u64{0x104}'),
        ('constant value', 'u32{0x104}', 'u32{0x105}'),
        ('multiply width', 'int_mult<u64>', 'int_mult<u32>'),
        ('multiply operand', '(u_76700, u_76800)', '(u_76700, u_76700)'),
        ('high slice offset', 'subpiece<u32, 4>', 'subpiece<u32, 0>'),
        ('undefined flag notice', 'SF, ZF, AF, PF:', 'SF, AF, PF:'),
        ('missing flag invalidation', 'h.imul_flags(get(s, reg::CF));', ''),
        ('extra architectural read', '// Same architectural read as op 1.',
         'h.load(insn.at(3), u_6600, o1);'),
        ('stale read result', 'u_17200 = o1;', 'u_17200 = o3;'),
        ('wrong load reuse', 'Same architectural read as op 1.', 'Same architectural read as op 0.'),
        ('wrong operand space', 'int_zext<u32>(u_17100)', 'int_zext<u32>(get(s, reg::u_17100))'),
        ('AF argument', 'add_adjust_flag(insn.at(2), get(s, reg::EAX)',
         'add_adjust_flag(insn.at(2), get(s, reg::ECX)'),
        ('predicate sign', 'int_notequal<u64>', 'int_equal<u64>'),
        ('lost OF copy', 'reg::OF, get(s, reg::CF)', 'reg::OF, get(s, reg::OF)'),
        ('missing AF', 'h.add_adjust_flag(', '// h.add_adjust_flag('),
        ('carry kind', 'int_scarry<u32>', 'int_carry<u32>'),
        ('parity mask', 'u32{0xff}', 'u32{0x7f}'),
        ('dropped flag', 'set(s, reg::PF,', '// set(s, reg::PF,'),
        ('stack change', '(get(s, reg::ESP), u32{0x4})', '(get(s, reg::ESP), u32{0x8})'),
        ('return target', 'get(s, reg::EIP)', 'get(s, reg::ESP)'),
        ('macro injection', '#pragma once', '#pragma once\n#define int_add int_sub'),
        ('tail injection', '}  // namespace integer_pilot', '}  // namespace integer_pilot\nint extra;'),
    ]
    for name, old, new in changes:
        require(old.encode() in header, 'missing control anchor: ' + name)
        negative(name, header.replace(old.encode(), new.encode(), 1))

    rows = coverage['regions'][0]['instructions']
    first_op = rows[0]['ops'][0]
    for name, item, field, wrong in [
            ('stale coverage pilot', coverage, 'pilot_sha256', '0' * 64),
            ('stale coverage registers', coverage, 'registers_sha256', '0' * 64),
            ('stale coverage image', coverage, 'image_sha256', '0' * 64),
            ('bad total', coverage['totals'], 'ops', 27),
            ('boolean count', coverage['totals'], 'regions', True),
            ('coverage opcode', first_op, 'op', 'INT_SUB'),
            ('coverage category', first_op, 'category', 'host_memory'),
            ('line mapping', first_op, 'lines', [n + 1 for n in first_op['lines']]),
            ('missing AF metadata', rows[2], 'host_supplies_omitted', []),
            ('undefined flags metadata', rows[1], 'invalidated_flags', []),
            ('wrong leader', rows[2]['ops'][3], 'same_read_as', 3),
            ('missing repeated read', rows[2], 'ops', rows[2]['ops'][:5] + rows[2]['ops'][6:]),
            ('false rollback', rows[2], 'rollback', ['CF', 'OF'])]:
        saved = item[field]
        item[field] = wrong
        try:
            negative(name, header)
        finally:
            item[field] = saved
    return caught


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--pilot', type=Path, required=True, help='pinned W1 integer-pilot.json')
    parser.add_argument('--generated', type=Path, help='directory containing integer_pilot.hpp + coverage.json')
    parser.add_argument('--header', type=Path, help='override generated header path')
    parser.add_argument('--coverage', type=Path, help='override generated coverage path')
    parser.add_argument('--image', type=Path, help='verify PE digest, unit and instruction bytes')
    parser.add_argument('--mutations', action='store_true', help='require all in-memory negative controls to fail')
    args = parser.parse_args()
    if args.generated is None and (args.header is None or args.coverage is None):
        parser.error('supply --generated or both --header and --coverage')
    try:
        data = pinned(args.pilot.read_bytes())
        image = check_image(args.image.read_bytes(), data['units'][0]) if args.image else None
        header = (args.header or args.generated / 'integer_pilot.hpp').read_bytes()
        raw = (args.coverage or args.generated / 'coverage.json').read_bytes()
        coverage = json.loads(raw, object_pairs_hook=distinct)
        result = audit(data, header, coverage)
        caught = controls(data, header, coverage) if args.mutations else None
        result.update(status='STATIC_MATCH', header_sha256=digest(header), coverage_sha256=digest(raw),
                      image_checked=image, mutations_rejected=len(caught) if caught else None,
                      mutation_diagnostics=caught, executed=False)
    except (ValueError, OSError, RecursionError) as exc:
        print(json.dumps({'status': 'REJECT', 'reason': str(exc)}))
        return 1
    print(json.dumps(result, indent=2))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
