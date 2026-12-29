"""W22: pinned initial-image protocol metadata only; no loader or disassembler."""
import argparse
import csv
import hashlib
import io
import struct
from bisect import bisect_left, bisect_right
from collections import defaultdict
from dataclasses import dataclass, field
from pathlib import Path

W1 = 'runs/sho-wave1-913311e/output/EngineTypes/'
IMAGE = 'Storm Hawks Sky Race/dev/game/sho.exe'
TYPES = W1 + 'types.tsv'
PROTOCOLS = W1 + 'protocols.tsv'
SITES = 'runs/sho-window-contracts-913311e/generated/sites.tsv'
FUNCTIONS = 'runs/sho-shutdown-913311e/export/functions.tsv'
PINS = {
    IMAGE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    TYPES: 'ec31ff9a3e5826559cb15f911febc3fa3ea1aca65e0642a1a12296e55d350cc7',
    PROTOCOLS: 'd8d81e537d9ecb8e067f9ffd91f24beb300e906b88d87ecdbc5042e2d3af9c6c',
    SITES: '6a1b64dd4dd371c00408546589f69f739f7b305e42ba81b0273b09a074e1a8c7',
    FUNCTIONS: '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc',
}
# Byte offset within the recorded 32-bit PyTypeObject, slot count, and only
# slot names used by this pinned protocol ledger. Others must be zero on disk.
LAYOUT = {
    'tp_as_number': (0x30, 39, {
        'nb_add': 0, 'nb_subtract': 1, 'nb_multiply': 2, 'nb_divide': 3,
        'nb_negative': 7, 'nb_positive': 8, 'nb_nonzero': 10,
        'nb_inplace_add': 23, 'nb_inplace_subtract': 24,
        'nb_inplace_multiply': 25, 'nb_inplace_divide': 26}),
    'tp_as_sequence': (0x34, 10, {
        'sq_length': 0, 'sq_item': 3, 'sq_slice': 4, 'sq_ass_item': 5}),
    'tp_as_mapping': (0x38, 3, {'mp_length': 0, 'mp_subscript': 1}),
}


class EvidenceError(ValueError):
    pass


def need(condition, message):
    if not condition:
        raise EvidenceError(message)


def num(x):
    n = int(x, 16)
    need(0 <= n < 2**32, 'not a PE32 address')
    return n


def pinned_rows(repo, name):
    blob = (repo / name).read_bytes()
    need(hashlib.sha256(blob).hexdigest() == PINS[name], 'pin: ' + name)
    return csv.DictReader(io.StringIO(blob.decode('utf-8')), delimiter='\t')


class PE:
    def __init__(self, image):
        self.image = image
        def read(fmt, off):
            need(0 <= off <= len(image) - struct.calcsize(fmt), 'short PE')
            return struct.unpack_from(fmt, image, off)[0]
        need(image[:2] == b'MZ', 'DOS magic')
        nt = read('<I', 60)
        need(image[nt:nt+4] == b'PE\0\0' and read('<H', nt+4) == 0x14c, 'not x86 PE')
        opt = nt + 24
        count, length = read('<H', nt+6), read('<H', nt+20)
        need(length >= 64 and read('<H', opt) == 0x10b, 'not PE32')
        base = read('<I', opt+28)
        self.sections = []
        for i in range(count):
            s = opt + length + 40*i
            vs, rva, raw, ptr = (read('<I', s+j) for j in (8,12,16,20))
            flags = read('<I', s+36)
            name = image[s:s+8].rstrip(b'\0')
            need(ptr+raw <= len(image) and base+rva+vs <= 2**32, 'bad section extent')
            if raw and vs:
                self.sections.append((base+rva, base+rva+min(raw,vs), ptr, name, flags))
        spans = sorted(self.sections)
        need(all(x[1] <= y[0] for x,y in zip(spans, spans[1:])), 'overlapping backed VAs')
        rawspans = sorted((p, p+b-a) for a,b,p,_,_ in spans)
        need(all(x[1] <= y[0] for x,y in zip(rawspans, rawspans[1:])), 'overlapping backed offsets')

    def offset(self, va, size, *, text=False):
        need(size > 0, 'empty span')
        for lo,hi,ptr,name,flags in self.sections:
            if lo <= va and va+size <= hi:
                if text:
                    need(name == b'.text' and flags & 0xe0000020 == 0x60000020, 'not read/execute code')
                else:
                    need(name in (b'.data', b'.rdata') and flags & 0x60000040 == 0x40000040,
                         'not readable non-executable initialized data')
                return ptr + va-lo
        raise EvidenceError('not wholly file-backed: ' + hex(va))

    def word(self, va):
        need(va % 4 == 0, 'unaligned pointer')
        return struct.unpack_from('<I', self.image, self.offset(va, 4))[0]

    def literal(self, va, expected):
        need(expected and '\0' not in expected, 'bad type name')
        name = expected.encode('ascii') + b'\0'
        p = self.offset(va, len(name))
        need(self.image[p:p+len(name)] == name, 'type name literal mismatch')


@dataclass(frozen=True)
class Cell:
    entry: int
    witness: int
    owner: int
    slot: str


@dataclass(frozen=True)
class Table:
    owner: int
    name: str
    field: str
    va: int
    cells: tuple


def read_tables(pe, type_rows, protocol_rows):
    types = {}
    for row in type_rows:
        va = num(row['type_va'])
        need(va not in types, 'duplicate type VA')
        types[va] = row
    metas = [va for va,t in types.items() if t['type'] == 'type']
    need(len(metas) == 1, 'no unique metatype')
    meta, = metas
    groups = defaultdict(list)
    for p in protocol_rows:
        owner = num(p['type_va'])
        field_name = p['table_field']
        need(owner in types and types[owner]['type'] == p['type'], 'type/name join')
        need(field_name in LAYOUT, 'unsupported protocol field')
        groups[owner, field_name].append(p)
    owners = {o for o,_ in groups}
    checked_types = owners | {meta}
    for owner in checked_types:
        t = types[owner]
        need(pe.offset(owner, 0xc0) == num(t['file_offset']), 'type file offset')
        need(pe.word(owner) == 1 and pe.word(owner+4) == meta and pe.word(owner+8) == 0,
             'not a static PyType header with same metatype')
        for off,value in [(0xc, num(t['name_va'])), (0x10, int(t['basic_size'])),
                          (0x14, int(t['item_size'])), (0x54, num(t['flags'])),
                          (0x80, num(t['base_va'] or '0'))]:
            need(pe.word(owner+off) == value, 'type scalar or name pointer mismatch')
        need(num(t['base_cell_va']) == owner+0x80, 'base field coordinate')
        pe.literal(num(t['name_va']), t['type'])
        for fld,(off,_,_) in LAYOUT.items():
            literal = pe.word(owner+off)
            need(literal == num(t[fld] or '0'), 'type protocol field mismatch')
            if owner in owners:
                need(bool(literal) == ((owner,fld) in groups), 'missing or extra table on participating type')

    tables = []
    shapes = {}
    for (owner,fld),rows in sorted(groups.items()):
        t = types[owner]
        off, width, indices = LAYOUT[fld]
        va = pe.word(owner+off)
        need(va != 0 and va % 4 == 0, 'null or unaligned table')
        pe.offset(va, 4*width)
        need(all(va+4*width <= o or o+0xc0 <= va for o in checked_types), 'table overlaps type')
        if va in shapes:
            need(shapes[va] == fld, 'table has two layouts')
        shapes[va] = fld
        cells = {}
        for r in rows:
            need(num(r['table_va']) == va, 'table VA does not join type field')
            name = r['slot']
            need(name in indices, 'slot not in this table layout')
            i = indices[name]
            cell, target = num(r['cell_va']), num(r['target_va'])
            need(i not in cells, 'duplicate slot')
            need(cell == va + i*4 and pe.offset(cell,4) == num(r['file_offset']), 'slot geometry/offset')
            need(target != 0 and pe.word(cell) == target, 'slot target literal')
            pe.offset(target,1,text=True)
            cells[i] = Cell(target, cell, owner, name)
        need(all((pe.word(va+4*i) != 0) == (i in cells) for i in range(width)),
             'not the exact occupied table (hidden or missing slot)')
        tables.append(Table(owner,t['type'],fld,va,tuple(cells[i] for i in sorted(cells))))
    spans = sorted((va, va + 4*LAYOUT[fld][1]) for va,fld in shapes.items())
    need(all(x[1] <= y[0] for x,y in zip(spans,spans[1:])), 'overlapping protocol tables')
    return tables


@dataclass
class Facts:
    # site=(instruction width, owner or None); None is no W20 start at all.
    site: tuple | None = None
    crossing: bool = False
    w17_entry: bool = False
    w17_cover: set = field(default_factory=set)
    w17_full_self: bool = False

    def known(self, entry):
        return (self.site is not None and self.site[1] == entry and not self.crossing
                and self.w17_entry and self.w17_cover == {entry} and self.w17_full_self)


def join_sites(stream, targets):
    facts = {t: Facts() for t in targets}
    nearby = defaultdict(list)
    ordered = sorted(targets)
    h = hashlib.sha256()
    header = next(stream)
    h.update(header)
    need(header.rstrip(b'\r\n') == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason', 'W20 schema')
    for row in stream:
        h.update(row)
        cols = row.split(b'\t',4)
        va, size = num(cols[0]), int(cols[1])
        need(1 <= size <= 15, 'invalid x86 site width')
        if va in facts:
            need(facts[va].site is None, 'duplicate W20 start')
            facts[va].site = size, (num(cols[3]) if cols[3] else None)
        # Remember only sites capable of intersecting a candidate instruction.
        i = bisect_left(ordered, va-14)
        while i < len(ordered) and ordered[i] < va+size:
            if va != ordered[i]:
                nearby[ordered[i]].append((va, va+size))
            i += 1
    for t, ranges in nearby.items():
        n = facts[t].site[0] if facts[t].site else 1
        facts[t].crossing = any(lo < t+n and t < hi for lo,hi in ranges)
    return facts, h.hexdigest()


def join_functions(rows, facts):
    ordered = sorted(facts)
    for row in rows:
        entry = num(row['entry_va'])
        if entry in facts:
            need(not facts[entry].w17_entry, 'duplicate W17 entry')
            facts[entry].w17_entry = True
        for interval in row['inclusive_ranges'].split(';'):
            lo,hi = map(num, interval.split('-'))
            need(lo <= hi, 'reversed W17 range')
            for t in ordered[bisect_left(ordered, lo-14):bisect_right(ordered, hi)]:
                f = facts[t]
                end = t + (f.site[0] if f.site else 1)
                if lo < end:
                    f.w17_cover.add(entry)
                if t == entry and lo <= t and end <= hi+1:
                    f.w17_full_self = True


def project(pe, tables, facts):
    accepted, held, summaries = [], [], []
    for tb in tables:
        for c in tb.cells:
            site = facts[c.entry].site
            if site is not None:
                pe.offset(c.entry, site[0], text=True)
        known = [c for c in tb.cells if facts[c.entry].known(c.entry)]
        distinct_known = len({c.entry for c in known})
        count = 0
        for c in tb.cells:
            f = facts[c.entry]
            if f.site is None:
                reason = 'no-exact-W20-start'
            elif f.crossing:
                reason = 'overlapping-W20-site'
            elif f.site[1] is not None:
                reason = 'existing-W20-owner'
            elif f.w17_entry or f.w17_cover:
                reason = 'W17-entry-or-body-overlap'
            elif distinct_known < 2:
                reason = 'fewer-than-two-distinct-same-table-known-siblings'
            else:
                accepted.append((c.entry,c.witness,c.owner,'protocol'))
                count += 1
                continue
            held.append((c.entry,c.witness,c.owner,c.slot,tb.field,reason))
        siblings = ','.join(f'{c.slot}@{c.witness:#x}={c.entry:#x}' for c in known)
        summaries.append((tb.owner,tb.name,tb.field,tb.va,len(tb.cells),distinct_known,siblings,count))
    need(len(set(accepted)) == len(accepted), 'duplicate anchor witness')
    return sorted(accepted), sorted(held), sorted(summaries)


def render(accepted, held, tables):
    def tsv(header,rows):
        return ('\n'.join('\t'.join(r) for r in [header,*rows])+'\n').encode('utf-8')
    return {
        'anchors.tsv': tsv(('entry','role','witness','owner'),
            ((hex(e),r,hex(w),hex(o)) for e,w,o,r in accepted)),
        'refusals.tsv': tsv(('entry','witness','owner','slot','table_field','reason'),
            ((hex(e),hex(w),hex(o),s,t,r) for e,w,o,s,t,r in held)),
        'tables.tsv': tsv(('owner','type','field','table','occupied','distinct_known','known_slot_cell_target','anchors'),
            ((hex(o),n,f,hex(v),str(k),str(d),s,str(a)) for o,n,f,v,k,d,s,a in tables)),
    }


def run(repo):
    raw = (repo / IMAGE).read_bytes()
    need(hashlib.sha256(raw).hexdigest() == PINS[IMAGE], 'pin: ' + IMAGE)
    pe = PE(raw)
    tables = read_tables(pe, pinned_rows(repo,TYPES), pinned_rows(repo,PROTOCOLS))
    targets = {c.entry for t in tables for c in t.cells}
    with (repo / SITES).open('rb') as sites:
        facts, digest = join_sites(sites, targets)
    need(digest == PINS[SITES], 'pin: ' + SITES)
    join_functions(pinned_rows(repo,FUNCTIONS), facts)
    return render(*project(pe,tables,facts))


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--repo', type=Path, required=True)
    action = p.add_mutually_exclusive_group(required=True)
    action.add_argument('--emit', action='store_true')
    action.add_argument('--check', action='store_true')
    args = p.parse_args()
    outputs = run(args.repo)
    directory = Path(__file__).resolve().parent
    for name, content in outputs.items():
        dest = directory / name
        if args.emit:
            dest.write_bytes(content)
        else:
            need(dest.read_bytes() == content, 'generated bytes disagree: ' + name)
        print(name, 'rows', content.count(b'\n')-1, 'sha256', hashlib.sha256(content).hexdigest())


if __name__ == '__main__':
    main()
