"""Exact operator-new startup sites in the pinned W6 export. Data only: no loading, execution or grants.

A positive match says "this CALL requests one MSVCR80 operator new/new[] block, cdecl, one
dword at pre-CALL ESP". It never says the site was reached or that an allocation may succeed.
"""
import argparse
from collections import Counter
import csv
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import re
import sys

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUNCTIONS = 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'
LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
INDEX = 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'
SITES = 'be33506f6d394e3ffdaecf958d3ffe174bc66e99c4ae833b3432c3c345191c20'
SPACE = ['space', 'ram', 0]          # the generator's row form; reviewed listings use const/ram_id
ESP, FOUR = ['register', 16, 4], ['const', 4, 4]
PROVIDER, NEW = 'MSVCR80.dll', '??2@YAPAXI@Z'
NEW_SLOT, NEW_THUNK, ARRAY_STUB = 0x8a4690, 0x694fd8, 0x694b89

# Families that must never be merged by a dispatcher. The first four share a CRT heap;
# aligned blocks carry a hidden back-pointer, so their addresses are not free()-able.
FAMILIES = {'??2@YAPAXI@Z': 'operator new', '??3@YAXPAX@Z': 'operator delete',
            '??_V@YAXPAX@Z': 'operator delete[]', 'malloc': 'malloc', 'realloc': 'realloc', 'free': 'free',
            '_aligned_malloc': 'aligned', '_aligned_free': 'aligned',
            '?allocate@?$allocator@D@std@@QAEPADI@Z': 'msvcp allocator',
            '?deallocate@?$allocator@D@std@@QAEXPADI@Z': 'msvcp allocator', '_heapmin': 'maintenance'}


@dataclass(frozen=True)
class Site:
    pc: int
    owner: int
    target: int            # ARRAY_STUB is new[]: a bare tail JMP to NEW_THUNK, no extra frame
    size: int | None       # None: strlen+1 in the caller; the service must read [ESP]
    window: tuple          # contiguous (pc, bytes) rows: argument, CALL, cleanup, first uses
    written: tuple         # block bytes the reviewed code certainly stores (half-open)

    @property
    def resume(self):
        return self.pc + 5


def rows(start, text):
    out = []
    for piece in text.split():
        raw = bytes.fromhex(piece)
        out.append((start, raw))
        start += len(raw)
    return tuple(out)


APPROVED = {s.pc: s for s in (
    # strlen(stack buffer)+1, new[], store argv pointer, copy bytes up to and including NUL
    Site(0x401212, 0x401080, ARRAY_STUB, None, rows(0x4011fc,
         '8d442464 8d5001 8a08 83c001 84c9 75f7 2bc2 83c001 50 e872392900 83c404 8944ac14 '
         '8d4c2464 8bd0 8a01 8802 83c101 83c201 84c0 75f2'), ()),
    # std::map head/node: three links, colour, isnil. The value and two pad bytes stay unwritten.
    Site(0x811b82, 0x811b80, NEW_THUNK, 0x30, rows(0x811b80,
         '6a30 e85134e8ff 83c404 85c0 7406 c70000000000 8d4804 85c9 7406 c70100000000 8d4808 85c9 7406 '
         'c70100000000 c6402c01 c6402d00 c3'), ((0, 12), (0x2c, 0x2e))),
    # new 0x200, then memset(p, 0, 0x200)
    Site(0x62317e, 0x623130, NEW_THUNK, 0x200, rows(0x623174,
         '6800020000 c644242401 e8551e0700 8bf8 83c404 3bfb 7411 6800020000 53 57 e8881e0700 83c40c'),
         ((0, 0x200),)),
    # singleton 0x31138; constructor 621380 stores the listed ranges (see CTOR)
    Site(0x41f14f, 0x41f120, NEW_THUNK, 0x31138, rows(0x41f14a,
         '6838110300 e8845e2700 83c404 89442404 85c0 c744241000000000 7407 8bc8 e812222000'),
         ((0, 4), (8, 0x10), (0x18, 0x25), (0x28, 0x34), (0x134, 0x31138))),
)}

# (row, offset, width) for each store through ESI/EDI in the singleton constructor before it is published.
CTOR_OWNER = 0x621380
CTOR = (('62138c', '8906', 0, 4), ('621399', 'dd5e08', 8, 8), ('6213ad', '894618', 0x18, 4),
        ('6213b0', '89561c', 0x1c, 4), ('6213b3', '895e20', 0x20, 4), ('6213b6', '885e24', 0x24, 1),
        ('6213b9', '895e28', 0x28, 4), ('6213bc', 'c7462c01000000', 0x2c, 4), ('6213c3', '895e30', 0x30, 4),
        ('6213c6', '899e34010000', 0x134, 4), ('6213cc', 'e84f3c0700', 0x138, 0x31000))
CTOR_PINS = (('621384', '8bf1'), ('6213a0', '6800100300'), ('6213a5', '8dbe38010000'), ('6213ab', '53'),
             ('6213ac', '57'), ('62140e', '8935007ca600'))


def require(ok, why):
    if not ok:
        raise ValueError(why)


def digest(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def call_ops(pc, target, ram):
    return [['INT_SUB', ESP, [ESP, FOUR]], ['STORE', None, [ram, ESP, ['const', pc + 5, 4]]],
            ['CALL', None, [['ram', target, 4]]]]


def match(row, owner, pe, approved, ram=SPACE):
    """Generator entry: exact row and owner function, `approved` from review() on the same inputs.

    None grants nothing. Existing policy stops and checkpoints are checked before this.
    """
    pc, width, form, ops = row
    site = approved.get(pc)
    if site is None or APPROVED.get(pc) != site or width != 5 or form != 'CALL':
        return None
    if any(owner(a) != site.owner for a in range(pc, pc + 6)):
        return None
    raw = b'\xe8' + (site.target - site.resume & 0xffffffff).to_bytes(4, 'little')
    at = pe.offset(pc - pe.base, 5)
    return site if pe.data[at:at + 5] == raw and ops == call_ops(pc, site.target, ram) else None


def ledger(path, pe, names):
    """Count every allocation import use by identity and form. Never an approval list."""
    require(digest(path) == SITES, 'unreviewed sites table')
    thunks = {}
    with path.open(encoding='utf-8', newline='') as stream:
        records = [r for r in csv.DictReader(stream, delimiter='\t', quoting=csv.QUOTE_NONE)
                   if r['mnemonic'] in ('CALL', 'JMP', 'MOV')]
    for target in {int(r['target'], 16) for r in records if r['target'] and r['mnemonic'] != 'MOV'}:
        try:
            at = pe.offset(target - pe.base, 6)
        except ValueError:
            continue
        if pe.data[at:at + 2] == b'\xff\x25':
            thunks[target] = names.get(int.from_bytes(pe.data[at + 2:at + 6], 'little'))
    counts = Counter()
    for r in records:
        named = re.fullmatch(r'(import|import-value):MSVC[RP]80\.dll!(.+)', r['reason'])
        if named and named[2] in FAMILIES:
            counts[named[2], 'direct IAT call' if named[1] == 'import' else 'IAT value load'] += 1
        elif r['target']:
            target = int(r['target'], 16)
            if target == ARRAY_STUB:
                counts['new[] stub', r['mnemonic'] + ' stub'] += 1
            elif thunks.get(target) in FAMILIES:
                counts[thunks[target], r['mnemonic'] + ' thunk'] += 1
    return [{'symbol': s, 'family': FAMILIES.get(s, 'operator new[]'), 'form': f, 'sites': n}
            for (s, f), n in sorted(counts.items())]


def review(repo):
    tools = repo / 'tools'
    sys.path[:0] = [str(tools), str(tools / 'offline'), str(tools / 'lift'), str(tools / 'lift/integer'),
                    str(tools / 'lift/whole')]
    from acmdln_import import section_flags
    from generate import Layout
    from ghidra_listing import Listing
    from pe_imports import Image

    export = repo / 'runs/sho-init-913311e/export'
    image = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
    require(hashlib.sha256(image).hexdigest() == IMAGE, 'unreviewed image')
    functions = (export / 'functions.tsv').read_bytes()
    require(hashlib.sha256(functions).hexdigest() == FUNCTIONS, 'unreviewed owner map')
    require(digest(export / 'indexed/index.json') == INDEX and
            digest(export / 'indexed/sho.text.jsonl.gz') == LISTING, 'unreviewed listing')
    pe, listing = Image(image), Listing(export / 'indexed')
    layout = Layout(csv.DictReader(functions.decode('ascii').splitlines(), delimiter='\t'))
    refs = pe.imports() + pe.delay_imports()

    def raw(pc, n):
        at = pe.offset(pc - pe.base, n)
        return pe.data[at:at + n]

    # Import identity, then its only static route: one IAT operand in the image, inside the thunk.
    item, = [r for r in refs if r['symbol'] == NEW]
    require((item['module'], item['kind'], item['table'], item['bound']) == (PROVIDER, 'name', 'import', False)
            and pe.base + item['iat_rva'] == NEW_SLOT
            and sum(r['iat_rva'] == item['iat_rva'] for r in refs) == 1
            and section_flags(pe, item['iat_rva']) & 0xe0000000 == 0x40000000, 'operator new import')
    slot = NEW_SLOT.to_bytes(4, 'little')
    require(pe.data.count(slot) == 1 and raw(NEW_THUNK, 6) == b'\xff\x25' + slot, 'operator new thunk')
    require(not any(r['symbol'] == '??_U@YAPAXI@Z' for r in refs), 'a separate new[] import exists')
    ram_id = listing.index['ram_id']
    ram8 = ['const', ram_id, 8]

    def fixed(pc, width, ops):
        row, = listing.instructions(pc, pc + width)
        require(row[2] == 'JMP' and row[3] == ops and layout.rows[pc]['body_byte_count'] == str(width),
                f'forwarder {pc:#x}')

    require(NEW_THUNK in layout.thunks, 'thunk record')
    fixed(NEW_THUNK, 6, [['BRANCHIND', None, [['ram', NEW_SLOT, 4]]]])
    require(raw(ARRAY_STUB, 5) == b'\xe9' + (NEW_THUNK - ARRAY_STUB - 5).to_bytes(4, 'little'), 'new[] stub')
    fixed(ARRAY_STUB, 5, [['BRANCH', None, [['ram', NEW_THUNK, 4]]]])

    receipts = []
    for site in APPROVED.values():
        start, end = site.window[0][0], site.window[-1][0] + len(site.window[-1][1])
        seen = list(listing.instructions(start, end))
        require([(r[0], raw(r[0], r[1])) for r in seen] == list(site.window), f'window at {site.pc:#x}')
        require(all(layout.owner(a) == site.owner for a in range(start, end)) and
                site.owner not in layout.thunks, f'window owner at {site.pc:#x}')
        at = {pc: b for pc, b in site.window}
        order = [pc for pc, _ in site.window]
        call = order.index(site.pc)
        push = at[order[call - 1]] if site.pc != 0x62317e else at[order[call - 2]]
        if site.size is None:
            require(push == b'\x50', 'computed size is not the pushed EAX')
        else:
            value = push[1] if push[0] == 0x6a else int.from_bytes(push[1:], 'little')
            require(push[0] in (0x6a, 0x68) and value == site.size and value < 1 << 31, 'pushed size')
            require(all(0 <= a < b <= site.size for a, b in site.written), 'initialized range outside block')
        require(any(b == b'\x83\xc4\x04' for b in (at[order[call + 1]], at[order[call + 2]])), 'caller cleanup')
        require(match(seen[call], layout.owner, pe, APPROVED, ram8) == site, f'typed call at {site.pc:#x}')
        gaps, cursor = [], 0
        for a, b in site.written:
            if cursor < a:
                gaps.append([hex(cursor), hex(a)])
            cursor = b
        if site.size and cursor < site.size:
            gaps.append([hex(cursor), hex(site.size)])
        receipts.append({'pc': hex(site.pc), 'owner': hex(site.owner), 'resume': hex(site.resume),
                         'operation': 'new[]' if site.target == ARRAY_STUB else 'new',
                         'size': hex(site.size) if site.size else 'strlen+1 at [ESP]',
                         'never_written_in_window': gaps if site.size else 'none: copy covers through NUL'})

    stores = []
    for pc, code, offset, width in CTOR:
        code = bytes.fromhex(code)
        require(raw(int(pc, 16), len(code)) == code and layout.owner(int(pc, 16)) == CTOR_OWNER, 'constructor ' + pc)
        stores.append((offset, offset + width))
    for pc, code in CTOR_PINS:
        code = bytes.fromhex(code)
        require(raw(int(pc, 16), len(code)) == code, 'constructor ' + pc)
    merged = []
    for a, b in sorted(stores):
        if merged and a <= merged[-1][1]:
            merged[-1] = (merged[-1][0], max(b, merged[-1][1]))
        else:
            merged.append((a, b))
    require(tuple(merged) == APPROVED[0x41f14f].written, 'constructor coverage')

    names = {pe.base + r['iat_rva']: r['symbol'] for r in refs if r['module'] in (PROVIDER, 'MSVCP80.dll')}
    return dict(APPROVED), {
        'pins': {'image': IMAGE, 'functions': FUNCTIONS, 'listing': LISTING, 'index': INDEX, 'sites': SITES},
        'import': {'symbol': NEW, 'slot': hex(NEW_SLOT), 'thunk': hex(NEW_THUNK), 'new[] stub': hex(ARRAY_STUB)},
        'sites': receipts,
        'ledger_not_approved': ledger(repo / 'runs/sho-init-913311e/generated/sites.tsv', pe, names)}, pe, layout


def self_test(approved, pe, layout):
    """Synthetic row mutations; every one must lose its match."""
    class Patched:
        base, offset = pe.base, staticmethod(pe.offset)

        def __init__(self, at, value):
            self.data = bytearray(pe.data)
            self.data[at] ^= value

    tried = 0
    for site in approved.values():
        row = [site.pc, 5, 'CALL', call_ops(site.pc, site.target, SPACE)]
        require(match(row, layout.owner, pe, approved) == site, 'baseline')
        other = NEW_THUNK if site.target == ARRAY_STUB else ARRAY_STUB
        bad = [[site.pc + 1, *row[1:]], [site.pc, 6, *row[2:]], [site.pc, 5, 'JMP', row[3]],
               [site.pc, 5, 'CALL', call_ops(site.pc, other, SPACE)],
               [site.pc, 5, 'CALL', call_ops(site.pc, 0x694fc6, SPACE)],       # operator delete
               [site.pc, 5, 'CALL', call_ops(site.pc + 1, site.target, SPACE)],  # wrong resume
               [site.pc, 5, 'CALL', row[3][:2]], [site.pc, 5, 'CALL', row[3] + [['COPY', ESP, [ESP]]]]]
        require(all(match(r, layout.owner, pe, approved) is None for r in bad), 'mutated row admitted')
        require(match(row, layout.owner, pe, {}) is None, 'admitted without review')
        for hole in (site.pc, site.pc + 4, site.resume):
            require(match(row, lambda a: 0 if a == hole else layout.owner(a), pe, approved) is None, 'split owner')
        for n in range(5):
            require(match(row, layout.owner, Patched(pe.offset(site.pc - pe.base, 5) + n, 1), approved) is None,
                    'changed bytes admitted')
        tried += len(bad) + 9
    return tried


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('repo', type=Path)
    approved, receipt, pe, layout = review(parser.parse_args().repo.resolve())
    receipt['mutations_refused'] = self_test(approved, pe, layout)
    print(json.dumps(receipt, indent=2))
