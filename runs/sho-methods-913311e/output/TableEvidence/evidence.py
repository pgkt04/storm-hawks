"""Private, static W6/W10 method-root witnesses. No lifting or guest evaluation."""
from bisect import bisect_right
from collections import Counter, defaultdict, namedtuple
import csv
import gzip
from hashlib import sha256
import json
from pathlib import Path
from struct import unpack_from

OUT = Path(__file__).parent
W6 = Path('runs/sho-init-913311e/export')
W10 = Path('runs/sho-libraries-913311e/generated')
PE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
ARCHIVE = W6/'indexed/sho.text.jsonl.gz'
PINS = {
    PE: '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    ARCHIVE: 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    W6/'functions.tsv': 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    W10/'functions.tsv': '54db2dd2d75f777a745dc45748e2a3d94837923031ff091a2460a47e9afb3375',
    W10/'gaps.tsv': '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87',
    W10/'sites.tsv': '32451a8d864a04ca1f88928e0bc534ee89a7d9a5da7791c8e951fba9cc0f3547',
}
for file, pin in PINS.items():
    with file.open('rb') as stream:
        h = sha256()
        while chunk := stream.read(1 << 20):
            h.update(chunk)
        if h.hexdigest() != pin:
            raise ValueError(f'wrong static input {file}')


def save(name, cols, rows):
    with (OUT/(name + '.tsv')).open('w', encoding='ascii', newline='') as stream:
        writer = csv.writer(stream, delimiter='\t', lineterminator='\n')
        writer.writerow(cols.split())
        writer.writerows(rows)


# All three relevant sections have raw offset == RVA in this pinned PE only.
buf = PE.read_bytes()
u32 = lambda offset: unpack_from('<I', buf, offset)[0]
pe = u32(60)
opt = pe + 24
image = u32(opt + 28)
sec = opt + unpack_from('<H', buf, pe + 20)[0]
sects = {}
for i in range(unpack_from('<H', buf, pe + 6)[0]):
    name, vs, rva, raw, off = unpack_from('<8s4I', buf, sec + 40*i)
    if name.rstrip(b'\0') in (b'.text', b'.rdata', b'.data'):
        assert rva == off
        sects[name.rstrip(b'\0')] = image + rva, image + rva + min(vs, raw), image + rva + vs
text, te, _ = sects[b'.text']
ro, re, _ = sects[b'.rdata']
rw, de, dve = sects[b'.data']
word = lambda va: u32(va - image)
raw = lambda va, size: buf[va-image:va-image+size]
iat_rva, iat_size = unpack_from('<II', buf, opt + 96 + 8*12)
assert image + iat_rva == ro and ro + iat_size == 0x8a4a48
# Pinned range facts: runs/sho-init-913311e/output/TableReview/result.md.
cpp_lo, cpp_hi, c_lo, c_hi = ro + iat_size, 0x8a68d0, 0x8a68d4, 0x8a68e0
crt = {word(a) for lo, hi in ((cpp_lo, cpp_hi), (c_lo, c_hi)) for a in range(lo, hi, 4) if word(a)}
assert len(crt) == 1303
imports = {}
imp = u32(opt + 104)
while u32(imp + 12):
    orig, _, _, dll, ft = unpack_from('<5I', buf, imp)
    imp += 20
    for j in range(0, iat_size, 4):
        n = u32((orig or ft) + j)
        if not n:
            break
        if not n & 0x80000000:
            imports[image + ft + j] = buf[dll:buf.index(0, dll)] + b'!' + buf[n+2:buf.index(0, n+2)]

# Require exact W6 and W10 owner agreement, including nonentry ranges.
entries = set()
thunks = set()
ranges = []
with (W6/'functions.tsv').open('rb') as src, (W10/'functions.tsv').open('rb') as gen:
    next(src); next(gen)
    for f, g in zip(src, gen, strict=True):
        p = f.rstrip().split(b'\t')
        assert p == g.split(b'\t')[:6]
        e = int(p[0], 16)
        entries.add(e)
        if p[2] == b'1':
            thunks.add(e)
        spans = [tuple(int(y, 16) for y in x.split(b'-')) for x in p[5].split(b';')]
        assert any(a <= e <= z for a, z in spans)
        assert sum(z+1-a for a, z in spans) == int(p[4])
        ranges.extend((a, z+1, e) for a, z in spans)
ranges.sort()
assert all(z <= n for (_, z, _), (n, _, _) in zip(ranges, ranges[1:]))


def covering(spans, va):
    i = bisect_right(spans, (va, 1 << 32)) - 1
    if i >= 0 and spans[i][1] > va:
        return spans[i]


gaps = []
with (W10/'gaps.tsv').open('rb') as src:
    next(src)
    for line in src:
        x, y, n, digest = line.split()
        a, z = int(x, 16), int(y, 16)
        assert z - a == int(n) and sha256(raw(a, z-a)).hexdigest().encode() == digest
        gaps.append((a, z))

# Original section-relative cells only. Literal text-valued words are NOT sufficient.
words = {a: word(a) for a in range(c_hi, re-3, 4) if text <= word(a) < te}
values = set(words.values())
seeds = {a: word(a) for a in range(rw, de-3, 4) if word(a) in words}
site = {}
prev = {}
branches = defaultdict(list)
markers = set(seeds.values())
unsafe = {}
records = {}
receiver = {}
needed = set()
regs = 'eax ecx edx ebx esp ebp esi edi'.split()
Site = namedtuple('Site', 'va size owner mnemonic kind')


def installer(code):
    # C7 /0 dword store, no prefix, no indexed addressing. EBP/ESP stay weak.
    mod, ext, reg = code[1] >> 6, (code[1] >> 3) & 7, code[1] & 7
    if ext or mod == 3:
        return
    if mod == 0 and reg == 5:
        addr = int.from_bytes(code[2:6], 'little')
        if len(code) == 10 and rw <= addr <= dve-4 and addr % 4 == 0:
            return 'absolute', -1, addr
        return
    n = 2 + int(reg == 4)
    if reg == 4 and code[2] != 0x24:
        return
    if len(code) != n + (0, 1, 4)[mod] + 4:
        return
    d = int.from_bytes(code[n:-4], 'little', signed=True)
    if reg in (4, 5):
        return 'frame', reg, d
    if d >= 0 and d % 4 == 0:
        return ('head' if d == 0 else 'field'), reg, d


with (W10/'sites.tsv').open('rb') as src:
    next(src)
    last = text
    gi = 0
    for line in src:
        v, n, _, o, m, k, t, _ = line.split(b'\t')
        a, n = int(v, 16), int(n)
        if a != last:
            assert (last, a) == gaps[gi]
            gi += 1
        last = a + n
        if k == b'branch' and t and int(t, 16) in values:
            branches[int(t, 16)].append(a)
        if a not in values and last not in values and n < 5 and a not in needed:
            continue
        s = Site(a, n, int(o, 16) if o else None, m.decode(), k.decode())
        if a in values:
            site[a] = s
        if last in values:
            prev[last] = s
        if a in needed:
            receiver[a] = s
        if n < 5:
            continue
        x = word(last-4)
        if x not in words and x not in seeds:
            continue
        code = raw(a, n)
        if x in seeds and code[0] == 0xb9 and n == 5 and m == b'MOV' and k == b'native':
            receiver[a] = s
            needed.add(last)
        if x not in words:
            continue
        markers.add(x)  # even unsupported literal references are boundaries, not proof
        if m in (b'JMP', b'CALL') or (n == 7 and code[0] in (0x8b, 0x8d) and code[1] & 7 == 4):
            unsafe[x] = a
        if m == b'MOV' and k == b'native' and code[0] == 0xc7 and (shape := installer(code)):
            records[a] = (s, x, shape)
    if last != te:
        assert (last, te) == gaps[gi]
        gi += 1
    assert gi == len(gaps)


def check_store(ops, base, shape):
    # Compare literal operand graph and native addressing fields; never evaluate it.
    typ, reg, disp = shape
    arg = ['const', base, 4]
    if typ == 'absolute':
        return ops == [['COPY', ['ram', disp, 4], [arg]]]
    if len(ops) not in (2, 3):
        return False
    copy, store = ops[-2:]
    dest = ['register', 4*reg, 4]
    if len(ops) == 3:
        op, out, operands = ops[0]
        if op != 'INT_ADD' or out[0] != 'unique' or out[2] != 4 or sorted(operands) != sorted([dest, ['const', disp & 0xffffffff, 4]]):
            return False
        dest = out
    elif disp:
        return False
    tmp = copy[1]
    return (tmp[0] == 'unique' and tmp[2] == 4 and tmp != dest and copy == ['COPY', tmp, [arg]] and
            store == ['STORE', None, [['space', 'ram', 0], dest, tmp]])


# W6 independently substantiates literal MOV stores, ECX address loads and listed targets.
proof = {a: rec[0] for a, rec in records.items()} | receiver | site
pending = set(proof)
with gzip.open(ARCHIVE, 'rb') as src:
    for line in src:
        a = int(line[1:line.index(b',')])
        if a not in pending:
            continue
        pending.remove(a)
        _, n, m, ops = json.loads(line)
        s = proof[a]
        assert (n, m) == (s.size, s.mnemonic)
        if a in records:
            _, base, shape = records[a]
            assert check_store(ops, base, shape), hex(a)
        if a in receiver and a+n in needed:
            assert ops == [['COPY', ['register', 4, 4], [['const', word(a+1), 4]]]]
assert not pending

Witness = namedtuple('Witness', 'rank kind source owner destination')
witnesses = defaultdict(list)
for a, (s, base, (typ, reg, disp)) in records.items():
    owner = covering(ranges, a)
    assert (owner[2] if owner else None) == s.owner and (not owner or owner[1] >= a + s.size)
    dest = hex(disp) if reg < 0 else f'{regs[reg]}{disp:+#x}'
    rank = {'head': 0, 'field': 1, 'absolute': 2, 'frame': 6}[typ]
    if not s.owner:
        rank = max(5, rank)
    witnesses[base].append(Witness(rank, typ, a, s.owner, dest))
for a, base in seeds.items():
    witnesses[base].append(Witness(8, 'seed', a, None, hex(a)))
for after in sorted(needed):
    a = after-5
    s, nxt = receiver[a], receiver.get(after)
    if not nxt or not s.owner or nxt.owner != s.owner or nxt.mnemonic not in ('CALL', 'JMP'):
        continue
    addr = word(a+1)
    witnesses[seeds[addr]].append(Witness(3, 'seed-ecx-transfer', a, s.owner, hex(addr)))


def classify(x):
    if x in crt:
        return 'crt'
    if raw(x, 2) == b'\xff\x25' and word(x+2) in imports:
        return 'purecall' if imports[word(x+2)] == b'MSVCR80.dll!_purecall' else 'import'
    if x in entries:
        if x in thunks or x not in site or site[x].owner != x:
            return 'nonanchor'
        return 'known'
    if covering(ranges, x):
        return 'owned-interior'
    if x % 16:
        return 'unaligned'
    if x not in site and not covering(gaps, x):
        return 'site-interior'
    if x in site and site[x].owner:
        return 'owned-site'
    if raw(x, 1) in (b'\xcc', b'\x00'):
        return 'padding'
    if x in prev and prev[x].mnemonic in ('RET', 'JMP'):
        return 'after-' + prev[x].mnemonic
    if raw(x-1, 1) == b'\xcc' and covering(gaps, x-1):
        return 'after-pad'
    return 'no-boundary'


verdict = {x: classify(x) for x in values}
keep = {'known', 'purecall', 'after-RET', 'after-JMP', 'after-pad'}
cell_info = []
tables = []
choices = defaultdict(list)
installs = []
for base in sorted(witnesses):
    ws = sorted(witnesses[base])
    for w in ws:
        installs.append((hex(base), w.rank, w.kind, hex(w.source), hex(w.owner) if w.owner else '', w.destination))
    w = ws[0]
    z = base
    while z in words and (z == base or z not in markers) and verdict[words[z]] in keep and z not in unsafe:
        z += 4
    anchors = [words[c] for c in range(base, z, 4) if verdict[words[c]] == 'known']
    known = len(anchors)
    distinct = len(set(anchors))
    endwhy = ('non-text' if z not in words else 'indexed-or-transfer' if z in unsafe else
              'next-ref' if z != base and z in markers else verdict[words[z]])
    tables.append((hex(base), hex(z), (z-base)//4, known, distinct, w.kind, hex(w.source), len(ws), endwhy))
    for c in range(base, z, 4):
        x = words[c]
        state = verdict[x]
        if state in ('known', 'purecall'):
            bucket = state
        elif w.rank > 3:
            bucket = 'weak-installer'
        elif not known:
            bucket = 'no-known-peer'
        elif x in branches:
            bucket = 'branch-target'
        else:
            bucket = 'anchored'
        kind = 'listed' if x in site else 'gap'
        gap = covering(gaps, x)
        row = (hex(x), hex(c), hex(base), hex(z), known, distinct, bucket, state, kind,
               site[x].mnemonic if x in site else '', hex(gap[0]) if gap else '', hex(gap[1]) if gap else '',
               w.kind, hex(w.source), hex(w.owner) if w.owner else '', w.destination,
               hex(branches[x][0]) if x in branches else '')
        cell_info.append(row)
        if state.startswith('after-'):
            order = ({'anchored': 0, 'branch-target': 1, 'no-known-peer': 2, 'weak-installer': 3}[bucket],
                     w.rank, -distinct, -known, c)
            choices[x].append((order, row))

cols = 'entry cell run_start run_end known distinct status boundary listing mnemonic gap_start gap_end source_kind installer installer_owner destination branch_from'
save('installers', 'base rank source_kind source owner destination', installs)
save('bases', 'base end_exclusive slots known distinct first_kind first_source witnesses cut', tables)
save('cells', cols, cell_info)
ranked = [min(matches) for matches in choices.values()]
save('ranked', cols, (row for _, row in sorted(ranked)))
proposals = []
for x in sorted(choices):
    _, row = min(choices[x])
    if row[6] == 'anchored':
        reason = f'{row[12]}@{row[13]}:{row[8]}:{row[7]}'
        proposals.append((*row[:5], reason))
save('proposed', 'entry cell run_start run_end known reason', proposals)
report = {
    'inputs': {str(path.as_posix()): digest for path, digest in PINS.items()},
    'owners': len(entries), 'gaps': len(gaps), 'crt_targets_excluded': len(crt),
    'aligned_text_words_after_crt': len(words), 'indexed_or_transfer_refs': {hex(a): hex(v) for a,v in unsafe.items()},
    'text_words_by_verdict': Counter(verdict[x] for x in words.values()),
    'sources': Counter(row[2] for row in installs), 'bases': len(tables),
    'positive_length_bases': sum(row[2] != 0 for row in tables),
    'ranked': len(ranked), 'status': Counter(row[6] for _, row in ranked),
    'proposals': len(proposals), 'proposed_sources': Counter(row[12] for _, row in ranked if row[6]=='anchored'),
    'proposed_listing': Counter(row[8] for _, row in ranked if row[6]=='anchored'),
    'proposed_boundaries': Counter(row[7] for _, row in ranked if row[6]=='anchored'),
    'proposed_sha256': sha256((OUT/'proposed.tsv').read_bytes()).hexdigest(),
}
summary = json.dumps(report, sort_keys=True, indent=2)
(OUT/'summary.json').write_text(summary + '\n', encoding='ascii')
print(summary)
