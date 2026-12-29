"""Read the four reviewed CRT uses as inert PE bytes and typed W6 rows. No code loading or execution."""
import argparse
import csv
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import sys


IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
INDEX = 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'
OWNER, PROVIDER = 0x694ec8, 'MSVCR80.dll'
EAX, ECX, ESP = (['register', off, 4] for off in (0, 4, 16))
FOUR = ['const', 4, 4]
SPACE = ['space', 'ram', 0]   # generator's raw (not width-annotated) RAM identifier


@dataclass(frozen=True)
class Use:
    symbol: str
    pc: int
    slot: int
    call: bool

    @property
    def width(self):
        return 6 if self.call else 5


USES = (Use('__set_app_type', 0x694f2f, 0x8a451c, True),
        Use('__p__fmode', 0x694f49, 0x8a4520, True),
        Use('__p__commode', 0x694f57, 0x8a4524, True),
        Use('_adjust_fdiv', 0x694f65, 0x8a4528, False))
BY_PC = {use.pc: use for use in USES}


def require(ok, why):
    if not ok:
        raise ValueError(why)


def digest(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def word(n):
    return n.to_bytes(4, 'little')


def at(pe, pc, width):
    i = pe.offset(pc - pe.base, width)
    return pe.data[i:i + width]


def unique_dword(pe, address, operand_address):
    """Includes unowned/unlisted bytes. Computed references are not detectable."""
    i = pe.offset(operand_address - pe.base, 4)
    needle = word(address)
    require(pe.data.find(needle) == i and pe.data.find(needle, i + 1) < 0,
            f'missing or nonunique literal {address:#x}')


def temp(node):
    return isinstance(node, list) and len(node) == 3 and node[0] == 'unique' and node[2] == 4


def match(row, owner, pe, approved, ram=SPACE):
    """For a generator consuming the verified inputs: pass its actual row and owner function.

    `approved` comes from review() on the SAME pinned image/export, not from a caller's label.
    No nonmatch grants an action. Check existing stop/checkpoint policies before this matcher.
    """
    pc, width, form, ops = row
    use = approved.get(pc)
    if use is None or BY_PC.get(pc) != use or width != use.width:
        return None
    if any(owner(a) != OWNER for a in range(pc, pc + width + 1)):
        return None
    slot = ['ram', use.slot, 4]
    if use.call:
        if form != 'CALL' or len(ops) != 4 or not temp(ops[0][1]):
            return None
        target = ops[0][1]
        expected = [['COPY', target, [slot]], ['INT_SUB', ESP, [ESP, FOUR]],
                    ['STORE', None, [ram, ESP, ['const', pc + width, 4]]], ['CALLIND', None, [target]]]
        prefix = b'\xff\x15'
    else:
        if form != 'MOV':
            return None
        expected = [['COPY', EAX, [slot]]]
        prefix = b'\xa1'
    return use if ops == expected and at(pe, pc, width) == prefix + word(use.slot) else None


def review(repo):
    tools = repo / 'tools'
    sys.path[:0] = [str(tools), str(tools / 'offline'), str(tools / 'lift/whole')]
    from acmdln_import import section_flags
    from generate import Layout
    from ghidra_listing import Listing
    from pe_imports import Image

    export = repo / 'runs/sho-init-913311e/export'
    indexed = export / 'indexed'
    image = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    require(hashlib.sha256(image).hexdigest() == IMAGE, 'unreviewed image')
    functions = (export / 'functions.tsv').read_bytes()
    require(hashlib.sha256(functions).hexdigest() == FUNCTIONS, 'unreviewed owner map')
    require(digest(indexed / 'index.json') == INDEX and digest(indexed / 'sho.text.jsonl.gz') == LISTING,
            'unreviewed listing or metadata')
    pe, listing = Image(image), Listing(indexed)
    layout = Layout(csv.DictReader(functions.decode('ascii').splitlines(), delimiter='\t'))
    require(OWNER not in layout.thunks and layout.rows[OWNER]['inclusive_ranges'] == '00694ec8-00694fa9',
            'initializer extent or thunk')
    require(pe.base == 0x400000 and pe.base + pe.image_size == 0xa79000, 'reserved image interval')
    initializer_slot = 0x8a68d8
    require(pe.u32(initializer_slot - pe.base) == OWNER and
            section_flags(pe, initializer_slot - pe.base) & 0xe0000000 == 0x40000000,
            'initializer not in the pinned read-only C-table slot')
    refs = pe.imports() + pe.delay_imports()
    require(pe.dirs[11] == (0, 0) and pe.dirs[13] == (0, 0), 'unexpected bound/delay imports')
    iat, size = pe.dirs[12]
    require((pe.base + iat, size) == (0x8a4000, 0xa48), 'IAT prefix or boundary mismatch')
    approved, items, evidence = {}, [], []
    for use in USES:
        # Identify by name/provider first, then compare to an independently pinned VA.
        named = [r for r in refs if r['symbol'] == use.symbol]
        require(len(named) == 1, 'duplicate or missing symbol: ' + use.symbol)
        item = named[0]
        rva = item['iat_rva']
        require((item['module'], item['kind'], item['table'], item['bound']) == (PROVIDER, 'name', 'import', False)
                and pe.base + rva == use.slot, 'wrong import: ' + use.symbol)
        require(sum(r['iat_rva'] == rva for r in refs) == 1 and rva % 4 == 0 and iat <= rva <= iat + size - 4
                and section_flags(pe, rva) & 0xe0000000 == 0x40000000, 'shared or non-read-only IAT slot')
        unique_dword(pe, use.slot, use.pc + (2 if use.call else 1))
        row, = listing.instructions(use.pc, use.pc + use.width)
        require(match(row, layout.owner, pe, BY_PC, ['const', listing.index['ram_id'], 8]) == use,
                'raw/typed use disagreement: ' + use.symbol)
        approved[use.pc] = use
        items.append({'symbol': use.symbol, 'provider': item['module'], 'slot': hex(use.slot), 'pc': hex(use.pc),
                      'bytes': at(pe, use.pc, use.width).hex(), 'iat_file_word': hex(pe.u32(rva)),
                      'form': row[2], 'resume_or_next': hex(use.pc + use.width), 'absolute_operands_in_file': 1})

    ram4 = ['const', listing.index['ram_id'], 4]
    ram8 = ['const', listing.index['ram_id'], 8]

    def witness(pc, raw, name, predicate, meaning):
        row, = listing.instructions(pc, pc + len(raw))
        require(row[2] == name and at(pe, pc, len(raw)) == raw and predicate(row[3]),
                f'inconsistent consumer/argument at {pc:#x}')
        require(all(layout.owner(a) == OWNER for a in range(pc, pc + len(raw))), 'split witness ownership')
        evidence.append({'pc': hex(pc), 'bytes': raw.hex(), 'evidence': meaning})

    def push(value):
        def predicate(ops):
            if len(ops) != 3 or not temp(ops[0][1]):
                return False
            t = ops[0][1]
            return ops == [['COPY', t, [['const', value, 4]]], ['INT_SUB', ESP, [ESP, FOUR]],
                           ['STORE', None, [ram8, ESP, t]]]
        return predicate

    def pop_ecx(ops):
        if len(ops) != 4 or not temp(ops[0][1]):
            return False
        t = ops[0][1]
        return ops == [['COPY', t, [['const', 0, 4]]], ['LOAD', t, [ram8, ESP]],
                       ['INT_ADD', ESP, [ESP, FOUR]], ['COPY', ECX, [t]]]

    witness(0x694f28, b'\x6a\x02', 'PUSH', push(2), 'push dword GUI app type 2')
    # The intervening store preserves the stack slot. The second arg belongs to another call;
    # its identity/semantics are not our service and it remains blocked.
    witness(0x694f2a, b'\xa3' + word(0xa6b0e0), 'MOV', lambda ops: ops == [['COPY', ['ram', 0xa6b0e0, 4], [EAX]]],
            'no intervening stack change')
    witness(0x694f35, b'\x6a\xff', 'PUSH', push(0xffffffff), 'next call pushes its own dword')
    witness(0x694f3d, b'\x59', 'POP', pop_ecx, 'caller pops intervening argument')
    witness(0x694f3e, b'\x59', 'POP', pop_ecx, 'caller pops app_type argument')

    def write_result(ops):
        if len(ops) != 2 or not temp(ops[0][1]):
            return False
        t = ops[0][1]
        return ops == [['COPY', t, [ECX]], ['STORE', None, [ram4, EAX, t]]]

    def dereference(ops):
        if len(ops) != 2 or not temp(ops[0][1]):
            return False
        t = ops[0][1]
        return ops == [['LOAD', t, [ram4, EAX]], ['COPY', EAX, [t]]]

    cells = []
    for use, src in zip(USES[1:3], (0xa6b430, 0xa6b42c), strict=True):
        load = use.pc + use.width
        witness(load, b'\x8b\x0d' + word(src), 'MOV',
                lambda ops: ops == [['COPY', ECX, [['ram', src, 4]]]], 'load actual guest mode source into ECX')
        witness(load + 6, b'\x89\x08', 'MOV', write_result, 'write 4 bytes of ECX through returned EAX')
        cells.append((src, load + 2, 'source'))
    witness(0x694f6a, b'\x8b\x00', 'MOV', dereference, 'EAX reads 4 bytes through the imported data address')
    cache = 0xa74b0c
    witness(0x694f6c, b'\xa3' + word(cache), 'MOV', lambda ops: ops == [['COPY', ['ram', cache, 4], [EAX]]],
            'copy read dword to image cache; not a source for the external initial word')
    cells.append((cache, 0x694f6d, 'destination'))
    data, = [s for s in pe.sections if s['name'] == '.data']
    for va, operand, _ in cells:
        delta = va - pe.base - data['rva']
        require(data['raw_size'] <= delta <= data['virtual_size'] - 4 and
                section_flags(pe, va - pe.base) & 0xe0000000 == 0xc0000000, 'not writable zero-fill data')
        unique_dword(pe, va, operand)

    denied = []
    # Actual nearby on/off-path imports, not invented byte patterns. No active
    # interest in the internals of these alternatives; none has a reviewed tuple.
    for pc, width in ((0x694f89, 6), (0x694fa0, 6), (0x694de2, 5)):
        row, = listing.instructions(pc, pc + width)
        raw = at(pe, pc, width)
        require(raw.startswith(b'\xff\x15' if width == 6 else b'\xa1'), 'control is not a literal IAT operand')
        slot = int.from_bytes(raw[-4:], 'little')
        symbol, = [r['symbol'] for r in refs if pe.base + r['iat_rva'] == slot]
        require(match(row, layout.owner, pe, approved, ram8) is None, 'neighbor import was admitted')
        denied.append({'pc': hex(pc), 'owner': hex(layout.owner(pc)), 'bytes': raw.hex(), 'slot': hex(slot),
                       'refused': symbol})
    return approved, {'pins': {'image': IMAGE, 'owner_table': FUNCTIONS, 'listing': LISTING, 'index': INDEX},
                      'owner': hex(OWNER), 'owner_inclusive': layout.rows[OWNER]['inclusive_ranges'],
                      'c_initializer_slot': hex(initializer_slot),
                      'iat': [hex(pe.base + iat), hex(pe.base + iat + size)], 'uses': items, 'witnesses': evidence,
                      'zero_fill': [{'va': hex(va), 'only_literal_operand': hex(operand), 'role': role}
                                    for va, operand, role in cells], 'control_rejections': denied,
                      'initial_adjust_fdiv': None}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    _, result = review(parser.parse_args().repo.resolve())
    print(json.dumps(result, indent=2))
