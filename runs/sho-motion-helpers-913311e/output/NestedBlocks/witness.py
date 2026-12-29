"""Find sealed, same-shape literal source examples; never run an emitter or guest code."""
import collections
import gzip
import hashlib
import json
from pathlib import Path
import re
import sys

LISTING = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
OFFSETS = '5dd31e51dc43e13489598e831ee34329de9d257ef026e813966211cc1b34f665'
CATALOG = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
TRIAL = 'add9ce887885527673427bf21e07bb3ac72c13f1ef27f5069f5e5135c7a0d640'
SECOND = '3f780ada9e77edb1c36d7b80de350457dfcb7d77866b9a04494175fb59262681'
LITERAL = re.compile(rb'\["(?:const|ram)",(\d+),')
INVOKE = re.compile(rb'(op_\w+_[a-f0-9]{16})\(m,(0x[a-f0-9]+)((?:,0x[a-f0-9]+u(?:ll)?)*)\)')
FIELDS = 'pc\treference\tkernel\targs\n'
MOV_SLOT = ['ram', 9061980, 4]
CALL_SLOT = ['ram', 9061968, 4]


def held_slot(row):
    _, _, form, ops = row
    if form == 'MOV' and len(ops) == 1 and ops[0][0] == 'COPY' and ops[0][2] == [MOV_SLOT]:
        return 'import-value:MSVCR80.dll!memmove_s'
    if form == 'CALL' and ops[0][0] == 'COPY' and ops[0][2] == [CALL_SLOT]:
        return 'import:MSVCR80.dll!sprintf'
    return ''


def require(condition, msg):
    if not condition:
        raise ValueError(msg)


def pin(path, expected):
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == expected, str(path))
    return data


def trials(wave):
    data = []
    for folder, digest in [('trial', TRIAL), ('second', SECOND)]:
        data.extend(map(json.loads, pin(wave / folder / 'packets.jsonl', digest).splitlines()))
    return sorted(data, key=lambda row: row[1][0])


def shape(fragment):
    # Keep the address space, width, register/unique labels and relative order of
    # each literal occurrence. Only literal fields may differ, never operations.
    return LITERAL.sub(lambda m: m[0][:m.start(1)-m.start()] + b'*,', fragment)


def literals(fragment):
    return tuple(map(int, LITERAL.findall(fragment)))


def pattern(values):
    positions = {}
    return tuple(positions.setdefault(v, len(positions)) for v in values)


def fields(row):
    return json.dumps(row[1:], separators=(',', ':')).encode('ascii')[1:]


def invocation(statement, pc, form, reference, wanted):
    m = INVOKE.search(statement)
    require(m and int(m[2],16) == pc and m[1][:-17] == b'op_' + form.encode(), 'wrong reference case')
    src, dst = literals(reference), literals(wanted)
    require(shape(reference) == shape(wanted) and pattern(src) == pattern(dst), 'different typed shape')
    pairs = dict(zip(src, dst, strict=True))
    args = []
    for token in m[3].decode().split(',')[1:]:
        number, suffix = token.split('u')
        old = int(number, 16)
        # Positional substitution only, with no operation on guest literals.
        args.append(f',{pairs.get(old,old):#x}u{suffix}')
    return m[1].decode(), ''.join(args)


def indexes(baseline):
    filename = baseline.parent / 'export/indexed/sho.text.jsonl.gz'
    listing = pin(filename, LISTING)
    offsets = pin(Path(str(filename) + '.tsv'), OFFSETS)
    catalog = json.loads(pin(baseline / 'generated.json', CATALOG))
    require(catalog['inputs']['listing'] == LISTING, 'listing mismatch')
    return listing, {int(b,16):(int(start),int(n)) for b,start,n,*_ in (r.split(b'\t') for r in offsets.splitlines()[1:])}, catalog['files']


def band_view(baseline, indexes, band):
    data, offsets, files = indexes
    i, n = offsets[band]
    name = f'bands/{band:08x}.cpp'
    return gzip.decompress(memoryview(data)[i:i+n]), pin(baseline / name, files[name])


def statement(source, pc):
    at = source.index(f'\ncase {pc:#x}:\n// guest {pc:#x} '.encode())
    start = source.index(b'\n', source.index(b'\n',at+1)+1)+1
    return source[start:source.index(b'\n',start)]


def discover(baseline, wave):
    selected = {}
    need = collections.defaultdict(dict)
    for _, row, _, _ in trials(wave):
        pc, size, form, ops = row
        if form in ('RET', 'CALL', 'MOVSD.REP') or held_slot(row):
            continue
        fragment = fields(row)
        need[shape(fragment)].setdefault(pattern(literals(fragment)), []).append(row)
    table = indexes(baseline)
    # Start near the covered spans to provide local witnesses when possible.
    bands = sorted(table[1], key=lambda x:(x not in {0x430000,0x460000,0x650000,0x660000,0x520000},x))
    for band in bands:
        if not need:
            break
        stream, src = band_view(baseline, table, band)
        prefix = {s.split(b',', 2)[0] + b',' + s.split(b',', 2)[1] for s in need}
        for line in stream.splitlines():
            head, _, frag = line.partition(b',')
            if frag[:frag.index(b',',frag.index(b',') + 1)] not in prefix:
                continue
            key = shape(frag)
            if key not in need:
                continue
            index = pattern(literals(frag))
            if index not in need[key]:
                continue
            pc = int(head[1:])
            stmt = statement(src, pc)
            if not INVOKE.search(stmt):
                continue
            for row in need[key].pop(index):
                selected[row[0]] = (pc, *invocation(stmt, pc, row[2], frag, fields(row)))
            if not need[key]:
                del need[key]
    variants = {item[0] for group in need.values() for rows in group.values() for item in rows}
    require(variants == {0x49b015, 0x49b029}, 'unexpected register variants')
    return (FIELDS + ''.join(f'{pc:#x}\t{other:#x}\t{name}\t{args}\n' for pc,(other,name,args) in sorted(selected.items()))).encode('ascii')


if __name__ == '__main__':
    root = Path(sys.argv[1])
    sys.stdout.buffer.write(discover(root/'runs/sho-gap-methods-913311e/generated', root/'runs/sho-motion-helpers-913311e'))
