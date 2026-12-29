"""Static inspection of sealed FF24 packet coordinates; never issue a transfer."""
import argparse
import csv
import hashlib
import json
from dataclasses import dataclass
from pathlib import Path
from struct import unpack_from, unpack, pack

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
CATALOG = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
ROSTER = '35f5d38a17d81b3eca6389e2974911fea9246d67bd8cde3e2b3961a460436f04'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
TRIALS = ['91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a',
          '035f0f215419f8ab07ab880243dc8469c18f57a951299d5da6dc690c93fa8dc3',
          'ccd0f475cfd6a4e59e7eae14f0bc07a61021cf241fd2000425e78395f7a812c4',
          'bbcb7d8612aecc26f1c057ba2bbd34fc1aa1178d9294c6d03ea83ed3dad10500']
HEADER = 'pc\tentry\tcmp\tja\tdefault\treg\ttable\ttargets\n'


def need(predicate, why):
    if not predicate:
        raise ValueError(why)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def sealed(path, expected):
    raw = path.read_bytes()
    need(digest(raw) == expected, str(path))
    return raw


def records(data):
    return csv.DictReader(data.decode('ascii').splitlines(), delimiter='\t')


class Image:
    def __init__(self, data):
        self.data = data
        pe, = unpack_from('<I', data, 60)
        sig, machine, count, opt, magic = unpack_from('<4sHH12xH2xH', data, pe)
        need((sig, machine, magic) == (b'PE\0\0', 332, 267), 'PE32')
        base, = unpack_from('<I', data, pe+52)
        self.sections = []
        for i in range(count):
            name, size, rva, stored, offset = unpack_from('<8sIIII', data, pe+24+opt+i*40)
            self.sections.append((name.rstrip(b'\0'), base+rva, min(size, stored), offset))

    def locate(self, va, n, section=b'.text'):
        positions = [(name, offset+va-start) for name, start, length, offset in self.sections
                     if start <= va and va+n <= start+length]
        need(len(positions) == 1 and positions[0][0] == section, 'section mapping')
        offset = positions[0][1]
        need(offset+n <= len(self.data), 'file range')
        return offset

    def read(self, va, n, section=b'.text'):
        offset = self.locate(va, n, section)
        return self.data[offset:offset+n]


@dataclass(frozen=True)
class Row:
    pc: int
    entry: int
    source: str
    origin: int | None
    raw: bytes
    mnemonic: str
    count: int
    tape: str | None
    ops: list | None


def gather(g, a, roster, image):
    by_byte = {}
    for row in records(roster):
        entry = int(row['entry'], 16)
        lo, hi = (int(x, 16) for x in row['ranges'].split('-'))
        need(lo == entry <= hi, 'span')
        for pc in range(lo, hi+1):
            need(pc not in by_byte, 'span overlap')
            by_byte[pc] = entry
    rows = {}

    def add(pc, n, source, origin, mnemonic, count, tape, ops):
        need(n > 0 and pc not in rows, 'duplicate start')
        rows[pc] = Row(pc, by_byte[pc], source, origin, image.read(pc, n), mnemonic, count, tape, ops)

    # Stream the sealed unowned catalog. It supplies instruction starts, not inferred edges.
    sha = hashlib.sha256()
    with (g/'generated/sites.tsv').open('rb') as f:
        sha.update(next(f))
        bands = tuple(f'0x{b:x}'.encode() for b in {pc >> 16 for pc in by_byte})
        for line in f:
            sha.update(line)
            if not line.startswith(bands):
                continue
            va, n, count, owner, mnemonic, *_ = line.decode('ascii').split('\t')
            pc = int(va, 16)
            if pc in by_byte:
                need(not owner, 'owned row')
                add(pc, int(n), 'w42-listed', None, mnemonic, int(count), None, None)
    need(sha.hexdigest() == SITES, 'baseline sites')
    for folder, seal, name in zip((g/'trial', a/'trial', a/'second', a/'last'), TRIALS,
                                    ('w42-trial', 'w46-trial', 'w46-second', 'w46-last'), strict=True):
        index = json.loads(sealed(folder/'index.json', seal))
        need(index['authorized'] is False and index['rollback_verified'] is True and index['image'] == IMAGE, 'trial seal')
        for line in sealed(folder/'packets.jsonl', index['packets']).splitlines():
            origin, (pc, n, mnemonic, ops), widths, raw = json.loads(line)
            if pc not in by_byte:
                continue
            add(pc, n, name, origin, mnemonic, len(ops), widths, ops)
            need(rows[pc].raw.hex() == raw, 'packet bytes')
    covered = {}
    for pc, row in rows.items():
        for addr in range(pc, pc+len(row.raw)):
            need(addr not in covered, 'overlap')
            covered[addr] = row.entry
    need(covered == by_byte and len(rows) == 805, 'mixed coverage')
    return dict(sorted(rows.items()))


def reg(i, width=4):
    return ['register', i, width]


def tmp(i, width=4):
    return ['unique', i, width]


def imm(i, width=4):
    return ['const', i, width]


def ram_load(out, addr):
    return ['LOAD', out, [['space','ram',0], addr]]


def forms(offset, table, default):
    # Literal typed triples (including all temporaries), not operation evaluation.
    left, diff = tmp(400128), tmp(400640)
    cf, zf = reg(512,1), reg(518,1)
    return {
        'CMP': ('', [
            ['COPY', left, [reg(offset)]],
            ['INT_LESS', cf, [left, imm(5)]],
            ['INT_SBORROW', reg(523,1), [left, imm(5)]],
            ['INT_SUB', diff, [left, imm(5)]],
            ['INT_SLESS', reg(519,1), [diff, imm(0)]],
            ['INT_EQUAL', zf, [diff, imm(0)]],
            ['INT_AND', tmp(301056), [diff, imm(255)]],
            ['POPCOUNT', tmp(301312,1), [tmp(301056)]],
            ['INT_AND', tmp(301568,1), [tmp(301312,1), imm(1,1)]],
            ['INT_EQUAL', reg(514,1), [tmp(301568,1), imm(0,1)]]]),
        'POP': ('08', [
            ['COPY', tmp(541440), [imm(0)]], ram_load(tmp(541440), reg(16)),
            ['INT_ADD', reg(16), [reg(16), imm(4)]],
            ['COPY', reg(12), [tmp(541440)]]]),
        'JA': ('', [
            ['BOOL_OR', tmp(98048,1), [cf, zf]],
            ['BOOL_NEGATE', tmp(98560,1), [tmp(98048,1)]],
            ['CBRANCH', None, [['ram', default, 4], tmp(98560,1)]]]),
        'JMP': ('04', [
            ['INT_MULT', tmp(27904), [reg(offset), imm(4)]],
            ['INT_ADD', tmp(28416), [imm(table), tmp(27904)]],
            ram_load(tmp(94720), tmp(28416)),
            ['BRANCHIND', None, [tmp(94720)]]])}


@dataclass(frozen=True)
class Table:
    pc: int
    entry: int
    cmp: int
    ja: int
    default: int
    reg: int
    table: int
    targets: tuple

    def line(self):
        fields = (self.pc, self.entry, self.cmp, self.ja, self.default, self.reg, self.table)
        return '\t'.join(map(hex, fields)) + '\t' + ','.join(map(hex, self.targets)) + '\n'


def extract(window, starts, data):
    cmp, *gap, ja, jump = window
    need([r.mnemonic for r in window] in (['CMP','JA','JMP'], ['CMP','POP','JA','JMP']), 'guard sequence')
    for r, s in zip(window, window[1:]):
        need((r.pc+len(r.raw), r.entry, r.source, r.origin) == (s.pc, s.entry, s.source, s.origin), 'guard contact')
    need(len(jump.raw) == 7 and jump.raw[:2] == b'\xff\x24' and jump.raw[2] & 0xc7 == 0x85, 'FF24 shape')
    index = (jump.raw[2] >> 3) & 7
    need(index != 4 and cmp.raw == bytes((0x83, 0xf8+index, 5)), 'register or bound')
    need(not gap or (index != 3 and gap[0].raw == b'\x5b'), 'POP contact')
    table, = unpack('<I', jump.raw[3:])
    need(table % 4 == 0, 'table alignment')
    if len(ja.raw) == 2 and ja.raw[:1] == b'\x77':
        delta, = unpack('<b', ja.raw[1:])
    else:
        need(len(ja.raw) == 6 and ja.raw[:2] == b'\x0f\x87', 'JA shape')
        delta, = unpack('<i', ja.raw[2:])
    default = jump.pc + delta
    typed = forms(index*4, table, default)
    for row in window:
        need((row.tape, row.ops) == typed[row.mnemonic], 'typed '+row.mnemonic)
    targets = unpack('<6I', data(table, 24))
    for va in (default, *targets):
        need(starts.get(va) == jump.entry, 'foreign or non-start literal')
    return Table(jump.pc, jump.entry, cmp.pc, ja.pc, default, index*4, table, targets)


def derive(rows, image):
    starts = {r.pc:r.entry for r in rows.values()}
    seq = list(rows.values())
    tables = []
    for i, r in enumerate(seq):
        if not r.raw.startswith(b'\xff\x24'):
            continue
        need(i >= 2, 'missing guard')
        width = 4 if seq[i-2].mnemonic == 'POP' else 3
        need(i+1 >= width, 'missing CMP')
        tables.append(extract(seq[i+1-width:i+1], starts, image.read))
    need(len(tables) == 4, 'table count')
    cells = set()
    code = {p for r in seq for p in range(r.pc, r.pc+len(r.raw))}
    for t in tables:
        for p in range(t.table, t.table+24):
            need(p not in cells and p not in code, 'table overlap')
            cells.add(p)
    return tables


def evidence(tables, rows, image, labels):
    report = []
    for t in tables:
        matches = [r for r in labels if r['source'] == 'slots' and r['role'] == 'slot' and
                   r['name'] == 'tp_richcompare' and int(r['target'],16) == t.entry]
        need(len(matches) == 1, 'slot label')
        label, = matches
        witness = int(label['witness'],16)
        need(image.read(witness,4,b'.data') == pack('<I',t.entry), 'slot value')
        name_va, = unpack('<I', image.read(witness-88,4,b'.data'))
        name = label['scope'].encode('ascii') + b'\0'
        need(image.read(name_va,len(name),b'.rdata') == name, 'slot name')
        def contact(p):
            row = rows[p]
            return [hex(p), row.source, hex(row.origin) if row.origin is not None else '', row.mnemonic, row.raw.hex(), row.tape]
        arms = []
        for i, target in enumerate(t.targets):
            cell = t.table + 4*i
            arms.append([i, hex(cell), hex(image.locate(cell,4)), image.read(cell,4).hex(), contact(target)])
        report.append(dict(pc=hex(t.pc), slot=label, name_va=hex(name_va),
                           guard=[contact(p) for p in rows if t.cmp <= p <= t.pc],
                           default=contact(t.default), arms=arms,
                           groups={hex(p):[i for i,q in enumerate(t.targets) if q == p] for p in dict.fromkeys(t.targets)}))
    return report


def encode(tables):
    return (HEADER + ''.join(t.line() for t in tables)).encode('ascii')


def check_bytes(actual, expected):
    need(actual == expected, 'ordered tables.tsv')


def check_post(folder, tables, rows):
    raw = (folder/'tables.tsv').read_bytes()
    check_bytes(raw, encode(tables))
    manifest = json.loads((folder/'manifest.json').read_bytes())
    need(manifest['runtime_authority'] is False and manifest['linked'] is False and
         manifest['scope'] == 'detached-mixed-only' and manifest['predecessor_index'] == INDEX and
         manifest['trials'] == TRIALS and manifest['roster'] == ROSTER and manifest['files']['tables.tsv'] == digest(raw), 'manifest')
    sites = list(records(sealed(folder/'sites.tsv', manifest['files']['sites.tsv'])))
    need([r['va'] for r in sites] == list(map(hex,rows)), 'site order')
    for site, row in zip(sites, rows.values(), strict=True):
        need((site['owner'], site['size'], site['ops'], site['mnemonic']) == ('',str(len(row.raw)),str(row.count),row.mnemonic), 'site identity')
    by_pc = dict(zip(rows,sites,strict=True))
    for t in tables:
        for pc, site in by_pc.items():
            if t.cmp <= pc <= t.pc:
                expected = ('native','','')
                if pc == t.ja:
                    expected = ('branch',hex(t.default),'')
                if pc == t.pc:
                    expected = ('stop','','indirect-or-local-branch')
                need((site['kind'],site['target'],site['reason']) == expected, 'guard projection')


def main():
    parser = argparse.ArgumentParser()
    for arg in ('root','baseline','roster'):
        parser.add_argument('--'+arg, type=Path, required=True)
    for arg in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','roster-sha'):
        parser.add_argument('--'+arg, required=True)
    parser.add_argument('--post', type=Path)
    parser.add_argument('--emit', type=Path)
    args = parser.parse_args()
    need((args.baseline_sha,args.baseline_catalog_sha,args.baseline_index_sha,args.roster_sha) == (SITES,CATALOG,INDEX,ROSTER), 'pins')
    g = (args.root/args.baseline).parent
    roster = args.root/args.roster
    sealed(g/'INDEX.json', INDEX)
    sealed(args.root/args.baseline/'generated.json', CATALOG)
    labels = list(records(sealed(args.root/'runs/sho-source-labels-913311e/labels.tsv', LABELS)))
    image = Image(sealed(args.root/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE))
    rows = gather(g, roster.parent, sealed(roster, ROSTER), image)
    tables = derive(rows, image)
    proof = evidence(tables, rows, image, labels)
    data = encode(tables)
    if args.post:
        check_post(args.root/args.post, tables, rows)
    if args.emit:
        (args.emit/'tables.tsv').write_bytes(data)
        (args.emit/'coordinates.json').write_bytes((json.dumps(proof, indent=2)+'\n').encode('ascii'))
    print(json.dumps(dict(post=bool(args.post), tables_sha256=digest(data), tables=len(tables),
                          arms=sum(len(t.targets) for t in tables), distinct=len({p for t in tables for p in t.targets}))))


if __name__ == '__main__':
    main()
