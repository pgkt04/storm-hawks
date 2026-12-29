"""Static witness for the one __getmainargs call and every encoded reference to its cells.

Reads inert PE, listing and TSV bytes. Executes nothing. A match describes the call shape;
it never authorizes the callback, the C++ initializer walk, or any imported behavior.
"""
import argparse
import csv
import gzip
import hashlib
import json
import re
import sys
from dataclasses import dataclass, replace
from pathlib import Path

WORD = 4
EAX, ECX, ESP = (['register', n, 4] for n in (0, 4, 16))
CF, PF, ZF, SF, OF = (['register', n, 1] for n in (512, 514, 518, 519, 523))
RETURN_PC = ['register', 644, 4]
READ, WRITE, EXECUTE = 0x40000000, 0x80000000, 0x20000000

# Pins from the shared board, checked before any other use.
FUNCTIONS_SHA = 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'
LISTING_SHA = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
SITES_SHA = {'sho-init-913311e': 'be33506f6d394e3ffdaecf958d3ffe174bc66e99c4ae833b3432c3c345191c20',
             'sho-precision-913311e': '6f6c986db0c7b4bdf11b35db8a252070791fe011e0a70ec79895a06b1ccffacd'}


class Refuse(ValueError):
    pass


def require(ok, why):
    if not ok:
        raise Refuse(why)


@dataclass(frozen=True)
class Contract:
    """Reviewed addresses. Matching derives each one from bytes, then compares."""
    entry: int
    end: int
    register: int          # local atexit-style helper called first
    destructor: int        # its single argument
    exit_thunk: int        # negative-result call
    exit_slot: int
    slot: int
    argc: int
    argv: int
    envp: int
    result: int
    startup: int           # one-word _startupinfo {newmode}
    wildcard: int
    newmode: int
    table: int             # initializer table; word 0 is null, word 1 is entry


SHO = Contract(entry=0x694c9e, end=0x694ce9, register=0x694c8c, destructor=0x695622,
               exit_thunk=0x6955f8, exit_slot=0x8a4554, slot=0x8a4550,
               argc=0xa6b0d4, argv=0xa6b0dc, envp=0xa6b0d8, result=0xa6b0e4, startup=0xa6b0e8,
               wildcard=0xa6b424, newmode=0xa6b428, table=0x8a4a48)


@dataclass(frozen=True)
class Section:
    start: int
    virtual_end: int
    raw_end: int
    flags: int
    raw: bytes


@dataclass(frozen=True)
class Evidence:
    sections: tuple
    imports: dict          # slot -> (module, symbol, table, kind, bound), one per slot
    iat: tuple             # directory start, end
    spans: tuple           # owner ranges for the entry
    exit_spans: tuple      # owner ranges for the exit thunk
    rows: tuple            # listing rows in [entry, end)
    references: tuple      # every listing row naming a watched byte or the entry
    ram_id: int
    sites: tuple = ()      # generated rows, if checked

    def section(self, va, size):
        hits = [s for s in self.sections if s.start <= va and va + size <= max(s.virtual_end, s.raw_end)]
        require(len(hits) == 1, 'unmapped address')
        return hits[0]

    def read(self, va, size):
        s = self.section(va, size)
        require(va + size <= s.raw_end, 'no file bytes')
        return s.raw[va - s.start:va - s.start + size]


def word(raw):
    return int.from_bytes(raw, 'little')


def con(value, width=4):
    return ['const', value, width]


def ram(va):
    return ['ram', va, 4]


def temp(n, width=4):
    return ['unique', n, width]


MEM = ['memory']


def push_ops(pre, value):
    return pre + [['INT_SUB', ESP, [ESP, con(4)]], ['STORE', None, [MEM, ESP, value]]]


def result_flags(value, first):
    return [['INT_SLESS', SF, [value, con(0)]], ['INT_EQUAL', ZF, [value, con(0)]],
            ['INT_AND', temp(first), [value, con(255)]], ['POPCOUNT', temp(first + 1, 1), [temp(first)]],
            ['INT_AND', temp(first + 2, 1), [temp(first + 1, 1), con(1, 1)]],
            ['INT_EQUAL', PF, [temp(first + 2, 1), con(0, 1)]]]


def decode(pc, code):
    """Return (length, mnemonic, meaning, complete ops). Only encodings this call uses."""
    at = lambda n: word(code[n:n + 4])
    signed = lambda raw: int.from_bytes(raw, 'little', signed=True)
    t = temp(0)
    if code[:1] == b'\x68':
        return 5, 'PUSH', ('push', at(1)), push_ops([['COPY', t, [con(at(1))]]], t)
    if code[:1] == b'\x6a':
        value = signed(code[1:2]) & 0xffffffff
        return 2, 'PUSH', ('push', value), push_ops([['COPY', t, [con(value)]]], t)
    if code[:2] == b'\xff\x35':
        return 6, 'PUSH', ('push_cell', at(2)), push_ops([['COPY', t, [ram(at(2))]]], t)
    if code[:1] == b'\xe8':
        target = (pc + 5 + signed(code[1:5])) & 0xffffffff
        return 5, 'CALL', ('call', target), push_ops([], con(pc + 5)) + [['CALL', None, [ram(target)]]]
    if code[:2] == b'\xff\x15':
        return (6, 'CALL', ('call_cell', at(2)),
                push_ops([['COPY', t, [ram(at(2))]]], con(pc + 6)) + [['CALLIND', None, [t]]])
    if code[:1] == b'\xa1':
        return 5, 'MOV', ('load', at(1)), [['COPY', EAX, [ram(at(1))]]]
    if code[:1] == b'\xa3':
        return 5, 'MOV', ('store', at(1)), [['COPY', ram(at(1)), [EAX]]]
    if code[:3] == b'\xc7\x04\x24':
        return 7, 'MOV', ('replace', at(3)), [['COPY', t, [con(at(3))]], ['STORE', None, [MEM, ESP, t]]]
    if code[:2] == b'\x83\xc4':
        n = con(signed(code[2:3]) & 0xffffffff)
        return 3, 'ADD', ('drop', n[1]), [['INT_CARRY', CF, [ESP, n]], ['INT_SCARRY', OF, [ESP, n]],
                                         ['INT_ADD', ESP, [ESP, n]]] + result_flags(ESP, 0)
    if code[:2] == b'\x85\xc0':
        return 2, 'TEST', ('test',), [['COPY', CF, [con(0, 1)]], ['COPY', OF, [con(0, 1)]],
                                     ['INT_AND', t, [EAX, EAX]]] + result_flags(t, 1)
    if code[:1] == b'\x7d':
        target = pc + 2 + signed(code[1:2])
        return 2, 'JGE', ('nonnegative', target), [['INT_EQUAL', temp(0, 1), [OF, SF]],
                                                  ['CBRANCH', None, [ram(target), temp(0, 1)]]]
    if code[:1] == b'\x59':
        return 1, 'POP', ('pop_ecx',), [['COPY', t, [con(0)]], ['LOAD', t, [MEM, ESP]],
                                       ['INT_ADD', ESP, [ESP, con(4)]], ['COPY', ECX, [t]]]
    if code[:1] == b'\xc3':
        return 1, 'RET', ('ret',), [['LOAD', RETURN_PC, [MEM, ESP]], ['INT_ADD', ESP, [ESP, con(4)]],
                                   ['RETURN', None, [RETURN_PC]]]
    raise Refuse(f'unreviewed encoding at {pc:#x}')


def guest_memory(ops, ram_id):
    """Replace the exporter's space id, accepting only 32-bit RAM operands."""
    out = []
    for name, target, inputs in ops:
        if name in ('LOAD', 'STORE'):
            require(inputs[0][:2] == ['const', ram_id] and inputs[0][2] in (4, 8), 'memory space')
            inputs = [MEM] + inputs[1:]
        out.append([name, target, inputs])
    return out


def canonical(ops):
    """Number temporaries by first appearance."""
    names = {}

    def node(value):
        if value is None or value[0] != 'unique':
            return value
        return temp(names.setdefault((value[1], value[2]), len(names)), value[2])
    return [[name, node(target), [node(v) for v in inputs]] for name, target, inputs in ops]


def body(e, c):
    """Decode bytes, require identical listing P-Code, return ordered meanings."""
    require(e.spans == ((c.entry, c.end),), 'owner extent')
    code, pc, found = e.read(c.entry, c.end - c.entry), c.entry, []
    for row in e.rows:
        require(pc < c.end and row[0] == pc, 'listing gap')
        size, name, meaning, ops = decode(pc, code[pc - c.entry:])
        require(pc + size <= c.end and row[1:3] == [size, name], 'instruction shape')
        require(canonical(guest_memory(row[3], e.ram_id)) == canonical(ops), f'P-Code at {pc:#x}')
        found.append((pc, size, meaning))
        pc += size
    require(pc == c.end, 'listing extent')
    return found


def walk(found, c):
    """Small stack equation from callback entry H. H holds the caller's return word.

    Assumption: the local helper returns balanced and preserves its caller's argument word.
    """
    steps = iter(found)

    def take(kind):
        pc, size, meaning = next(steps, (0, 0, ('end',)))
        require(meaning[0] == kind, f'order: expected {kind}')
        return pc, size, meaning[1] if len(meaning) > 1 else None
    stack, depth, cells = {}, 0, {}

    def push(value):
        nonlocal depth
        depth -= WORD
        stack[depth] = value
    push(('address', take('push')[2]))
    destructor = stack[depth][1]
    helper = take('call')[2]
    eax = ('cell', take('load')[2])
    stack[depth] = ('address', take('replace')[2])      # reuse the pending argument slot
    push(('cell', take('push_cell')[2]))
    cells[take('store')[2]] = eax
    for _ in range(3):
        push(('address', take('push')[2]))
    site, size, slot = take('call_cell')
    arguments, call_depth = [stack[depth + i * WORD] for i in range(-depth // WORD)], depth
    cleanup_pc, _, cleanup = take('drop')
    depth += cleanup
    require(depth == 0, 'cleanup does not restore entry ESP')
    take('test')
    result = take('store')[2]
    branch, _, resume = take('nonnegative')
    code = take('push')[2]
    terminal, _, thunk = take('call')
    take('pop_ecx')
    ret = take('ret')[0]
    require(next(steps, None) is None and resume == ret, 'continuation')

    require(helper == c.register and destructor == c.destructor, 'registration call')
    require(slot == c.slot, 'import slot')
    require(arguments == [('address', c.argc), ('address', c.argv), ('address', c.envp),
                          ('cell', c.wildcard), ('address', c.startup)], 'argument order')
    require(cells == {c.startup: ('cell', c.newmode)}, 'startup word')
    require(result == c.result, 'result cell')
    require(code == 8 and thunk == c.exit_thunk, 'negative result path')
    return {'site': site, 'resume': site + size, 'arguments_at': call_depth, 'return_at': call_depth - WORD,
            'cleanup_pc': cleanup_pc, 'cleanup': cleanup, 'result_test': branch, 'exit_call': terminal, 'ret': ret}


def cells(c):
    return {'argc': c.argc, 'argv': c.argv, 'envp': c.envp, 'result': c.result, 'startup': c.startup,
            'wildcard': c.wildcard, 'newmode': c.newmode}


def named(row, low, high, exact=()):
    """(address, width, access) of operands touching [low, high) or an exact target."""
    out = []
    for op, target, inputs in row[3]:
        for value, access in [(target, 'write')] + [(v, 'read') for v in inputs]:
            if not value or value[0] not in ('ram', 'const'):
                continue
            direct = value[0] == 'ram' and op not in ('CALL', 'BRANCH', 'CBRANCH')
            width = value[2] if direct else 1
            if (value[1] < high and value[1] + width > low) or value[1] in exact:
                out.append((value[1], value[2], access if direct else 'address'))
    return out


def census(e, c):
    """Complete encoded-reference census. Computed pointers and imported writes are outside it."""
    watched = cells(c)
    for name, va in watched.items():
        s = e.section(va, WORD)
        require(va % WORD == 0 and s.flags & (READ | WRITE | EXECUTE) == READ | WRITE, f'{name} rights')
        require(va >= s.raw_end, f'{name} is not zero-fill')
    require(len(set(watched.values())) == len(watched), 'aliased cells')

    seen = {name: [] for name in watched}
    listed = []
    for row in e.references:
        for name, va in watched.items():
            for address, width, access in named(row, va, va + WORD):
                require(address == va and width == WORD, f'partial {name} reference')
                item = (row[0], access)
                if item not in seen[name]:
                    seen[name].append(item)
                    listed.append((row[0], row[1], va))
        require(not named(row, 0, 0, {c.entry}), 'direct callback reference')
    pc = {n: c.entry + n for n in (0x0a, 0x0f, 0x16, 0x1c, 0x21, 0x26, 0x2b, 0x3b)}
    expected = {'argc': [(pc[0x2b], 'address')], 'argv': [(pc[0x26], 'address')],
                'envp': [(pc[0x21], 'address')], 'result': [(pc[0x3b], 'write')],
                'startup': [(pc[0x0f], 'address'), (pc[0x1c], 'write')],
                'wildcard': [(pc[0x16], 'read')], 'newmode': [(pc[0x0a], 'read')]}
    require(seen == expected, 'listed readers or writers')

    # Independently search file bytes. This includes data and code outside every owner.
    literal = {}
    for name, va in watched.items():
        literal[name] = [at for s in e.sections for value in range(va, va + WORD) for at in occurrences(s, value)]
        holders = [(start, size) for start, size, target in listed if target == va]
        require(len(literal[name]) == len(holders)
                and all(any(a <= hit and hit + 4 <= a + n for a, n in holders) for hit in literal[name]),
                f'unexplained {name} bytes')
    site = c.entry + 0x30
    for value, only in ((c.slot, site + 2), (c.entry, c.table + WORD)):
        require([hit for s in e.sections for hit in occurrences(s, value)] == [only], 'extra slot or entry reference')
    return seen


def occurrences(section, value):
    needle, at = value.to_bytes(4, 'little'), -1
    while (at := section.raw.find(needle, at + 1)) >= 0:
        yield section.start + at


def abi(e, c):
    for slot, symbol in ((c.slot, '__getmainargs'), (c.exit_slot, '_amsg_exit')):
        require(e.imports.get(slot) == ('MSVCR80.dll', symbol, 'import', 'name', False), 'import identity')
        require(sum(v[1] == symbol for v in e.imports.values()) == 1, 'duplicate import')
        require(slot % 4 == 0 and e.iat[0] <= slot and slot + 4 <= e.iat[1], 'slot outside IAT')
        require(e.section(slot, 4).flags & (READ | WRITE | EXECUTE) == READ, 'IAT rights')
    require(e.exit_spans == ((c.exit_thunk, c.exit_thunk + 6),)
            and e.read(c.exit_thunk, 6) == b'\xff\x25' + c.exit_slot.to_bytes(4, 'little'), 'exit thunk')
    require(e.read(c.table, 8) == bytes(4) + c.entry.to_bytes(4, 'little'), 'initializer table')
    require(e.section(c.table, 8).flags & (READ | WRITE | EXECUTE) == READ, 'initializer table rights')


def generated(e, found, c):
    """Baseline denials. This deliberately refuses a build that grants either import."""
    require(len(e.sites) == len(found), 'site count')
    for row, (pc, size, meaning) in zip(e.sites, found):
        kind = {'call': 'call', 'nonnegative': 'branch', 'ret': 'ret'}.get(meaning[0], 'native')
        target, reason = '', ''
        if meaning[0] in ('call', 'nonnegative'):
            target = hex(meaning[1])
        if meaning[0] == 'call_cell':
            kind, reason = 'stop', 'import:MSVCR80.dll!__getmainargs'
        elif meaning == ('call', c.exit_thunk):
            kind, reason = 'stop', 'call-thunk'
        require((int(row['va'], 16), int(row['size']), int(row['owner'], 16), row['kind'], row['target'],
                 row['reason']) == (pc, size, c.entry, kind, target, reason), f'generated row {pc:#x}')


def match(e, c=SHO, sites=True):
    found = body(e, c)
    result = walk(found, c)
    abi(e, c)
    result['references'] = census(e, c)
    if sites:
        generated(e, found, c)
    result['authorization'] = 'none'
    return result


def load(repo, build='sho-init-913311e'):
    sys.path[:0] = [str(repo / 'tools'), str(repo / 'tools/offline')]
    from ghidra_listing import IMAGE, Listing
    from pe_imports import Image
    data = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    require(hashlib.sha256(data).hexdigest() == IMAGE, 'client hash')
    export = repo / 'runs/sho-init-913311e/export'
    table = (export / 'functions.tsv').read_bytes()
    require(hashlib.sha256(table).hexdigest() == FUNCTIONS_SHA, 'functions hash')
    listing, pe = Listing(export / 'indexed'), Image(data)
    require(hashlib.sha256(listing.file.read_bytes()).hexdigest() == LISTING_SHA, 'listing hash')
    site_data = (repo / 'runs' / build / 'generated/sites.tsv').read_bytes()
    require(hashlib.sha256(site_data).hexdigest() == SITES_SHA[build], 'sites hash')

    header = word(data[60:64])
    first = header + 24 + word(data[header + 20:header + 22])
    sections = tuple(Section(pe.base + s['rva'], pe.base + s['rva'] + s['virtual_size'],
                             pe.base + s['rva'] + s['raw_size'], word(data[first + i * 40 + 36:first + i * 40 + 40]),
                             data[s['raw']:s['raw'] + s['raw_size']]) for i, s in enumerate(pe.sections))
    records = pe.imports() + pe.delay_imports()
    imports = {pe.base + r['iat_rva']: tuple(r[k] for k in ('module', 'symbol', 'table', 'kind', 'bound'))
               for r in records}
    require(len(imports) == len(records), 'shared import slot')
    spans = {}
    for r in csv.DictReader(table.decode('utf-8').splitlines(), delimiter='\t'):
        entry = int(r['entry_va'], 16)
        if entry in (SHO.entry, SHO.exit_thunk):
            require(entry not in spans, 'duplicate owner')
            spans[entry] = tuple((int(a, 16), int(b, 16) + 1)
                                 for a, b in (p.split('-') for p in r['inclusive_ranges'].split(';')))

    # Decimal prefilter, then exact structured operand checks.
    values = {n for va in cells(SHO).values() for n in range(va - 15, va + 4)} | {SHO.entry}
    pattern = re.compile(b'"(?:ram|const)", ?(?:' + b'|'.join(str(v).encode() for v in sorted(values)) + b'),')
    references = []
    count = 0
    with listing.file.open('rb') as source:
        for _, band in sorted(listing.bands.items()):
            source.seek(int(band['file_offset']))
            for line in gzip.decompress(source.read(int(band['compressed_bytes']))).splitlines():
                count += 1
                if pattern.search(line):
                    references.append(json.loads(line))
    begin = site_data.index(b'\n' + hex(SHO.entry).encode() + b'\t') + 1
    stop = site_data.index(b'\n' + hex(SHO.end).encode() + b'\t') + 1
    fields = site_data[:site_data.index(b'\n')].decode('utf-8-sig').rstrip('\r').split('\t')
    rows = tuple(csv.DictReader(site_data[begin:stop].decode().splitlines(), fields, delimiter='\t'))
    start, size = pe.dirs[12]
    return Evidence(sections, imports, (pe.base + start, pe.base + start + size), spans[SHO.entry],
                    spans[SHO.exit_thunk], tuple(listing.instructions(SHO.entry, SHO.end)), tuple(references),
                    listing.index['ram_id'], rows), count


def agreeing_rows(e, c):
    """Rows that agree with changed bytes, so argument review must do the rejecting."""
    code, pc, rows = e.read(c.entry, c.end - c.entry), c.entry, []
    while pc < c.end:
        size, name, _, ops = decode(pc, code[pc - c.entry:])
        rows.append([pc, size, name, [[op, out, [['const', e.ram_id, 4] if v == MEM else v for v in inputs]]
                                      for op, out, inputs in ops]])
        pc += size
    return tuple(rows)


def flips(e, c):
    """Every one-bit body change: stale listing, then a listing that agrees with the change."""
    stale = agreeing = 0
    for va in range(c.entry, c.end):
        old = e.read(va, 1)[0]
        for bit in range(8):
            changed = patched(e, va, bytes([old ^ 1 << bit]))
            try:
                body(changed, c)
                raise AssertionError(f'stale flip accepted at {va:#x}.{bit}')
            except Refuse:
                stale += 1
            try:
                changed = replace(changed, rows=agreeing_rows(changed, c))
            except Refuse:
                continue
            try:
                walk(body(changed, c), c)
            except Refuse:
                agreeing += 1
            else:
                raise AssertionError(f'agreeing flip accepted at {va:#x}.{bit}')
    return {'stale_listing_refused': stale, 'agreeing_listing_refused': agreeing}


def patched(e, va, raw):
    sections = tuple(replace(s, raw=s.raw[:va - s.start] + raw + s.raw[va - s.start + len(raw):])
                     if s.start <= va < s.raw_end else s for s in e.sections)
    return replace(e, sections=sections)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    parser.add_argument('--build', choices=SITES_SHA, default='sho-init-913311e')
    args = parser.parse_args()
    evidence, count = load(args.repo.resolve(), args.build)
    result = match(evidence)
    text = {k: hex(v) if k in ('site', 'resume', 'cleanup_pc', 'result_test', 'exit_call', 'ret') else v
            for k, v in result.items() if k != 'references'}
    text['references'] = {k: [[hex(pc), how] for pc, how in v] for k, v in result['references'].items()}
    print(json.dumps({'build': args.build, 'listing_rows_scanned': count, 'body': evidence.read(SHO.entry, 75).hex(),
                      'body_bit_flips': flips(evidence, SHO), 'match': text}, indent=2))


if __name__ == '__main__':
    main()
