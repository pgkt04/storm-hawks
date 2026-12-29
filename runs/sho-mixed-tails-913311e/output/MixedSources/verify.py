"""Detached W46 physical provenance. Reads only signed data; no lifter or generated imports."""
import argparse
from collections import Counter, defaultdict
import csv
from dataclasses import dataclass
import gzip
from hashlib import sha256
from itertools import groupby
import json
from pathlib import Path
import struct


OLD = 'runs/sho-gap-methods-913311e'
NEW = 'runs/sho-mixed-tails-913311e'
DETACHED = 'runs/sho-detached-methods-913311e/sources'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
CATALOG = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
GAPS = 'b9724355e34aaaa057cb9af40c3ca1c67c66e45767e842d021e8d328644d7435'
OWNERS = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
ROSTER = '35f5d38a17d81b3eca6389e2974911fea9246d67bd8cde3e2b3961a460436f04'
REVIEW = '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
TRIALS = {
    'w42-trial': '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a',
    'w46-trial': '035f0f215419f8ab07ab880243dc8469c18f57a951299d5da6dc690c93fa8dc3',
    'w46-second': 'ccd0f475cfd6a4e59e7eae14f0bc07a61021cf241fd2000425e78395f7a812c4',
    'w46-last': 'bbcb7d8612aecc26f1c057ba2bbd34fc1aa1178d9294c6d03ea83ed3dad10500',
}
LISTED = 'w42-listed'


def need(ok, detail):
    if not ok:
        raise ValueError(detail)


def digest(data):
    return sha256(data).hexdigest()


def sealed(path, pin):
    data = path.read_bytes()
    need(digest(data) == pin, f'seal: {path}')
    return data


def unique(fields):
    out = dict(fields)
    need(len(out) == len(fields), 'duplicate keys')
    return out


def obj(raw):
    return json.loads(raw, object_pairs_hook=unique)


def lines(raw):
    need(raw.isascii() and b'\r' not in raw and raw.endswith(b'\n'), 'ASCII/LF')
    return raw.decode('ascii').splitlines()


def table(raw, header):
    src = csv.reader(lines(raw), delimiter='\t', quoting=csv.QUOTE_NONE)
    fields = header.split()
    need(next(src) == fields, 'header: ' + header)
    for row in src:
        need(len(row) == len(fields), 'column count')
        yield row


def tsv(header, rows):
    return ('\t'.join(header.split()) + '\n' + ''.join('\t'.join(map(str, r)) + '\n' for r in rows)).encode('ascii')


def literal(text):
    data = bytes.fromhex(text)
    need(data.hex() == text, 'noncanonical literal')
    return data


class Image:
    def __init__(self, data):
        self.data = data
        pe, = struct.unpack_from('<I', data, 60)
        need(data[:2] == b'MZ' and data[pe:pe+4] == b'PE\0\0', 'PE signature')
        machine, n, _, _, _, size, _ = struct.unpack_from('<HHIIIHH', data, pe+4)
        opt = pe+24
        need(machine == 0x14c and data[opt:opt+2] == b'\x0b\x01', 'PE32')
        base, = struct.unpack_from('<I', data, opt+28)
        sections = {}
        for i in range(n):
            name, virt, rva, raw, offset = struct.unpack_from('<8s4I', data, opt+size+40*i)
            tag = name.rstrip(b'\0').decode('ascii')
            need(offset+raw <= len(data) and tag not in sections, 'section extent')
            sections[tag] = (base+rva, base+rva+min(raw, virt), offset)
        self.sections = sections

    def offset(self, pc, n, tag='.text'):
        lo, end, f = self.sections[tag]
        need(lo <= pc < pc+n <= end, 'unbacked span')
        return f+pc-lo

    def read(self, pc, n, tag='.text'):
        off = self.offset(pc, n, tag)
        return self.data[off:off+n]


def windows(data):
    result = {}
    end = 0
    for entry, span in table(data, 'entry ranges'):
        a, b = (int(v, 16) for v in span.split('-'))
        need(hex(a) == entry and end <= a <= b and span == f'{a:08x}-{b:08x}', 'ordered contiguous spans')
        end = b+1
        result[a] = end
    need(result, 'empty roster')
    return result


def overlaps(spans, lo, end):
    return any(a < end and lo < b for a, b in spans.items())


def owners(data, spans):
    count = fragments = 0
    for entry, _, _, _, n, body in table(data, 'entry_va name thunk name_source body_byte_count inclusive_ranges'):
        length = 0
        for part in body.split(';'):
            a, b = (int(x, 16) for x in part.split('-'))
            need(not overlaps(spans, a, b+1), 'owner fragment ' + entry)
            length += b+1-a
            fragments += 1
        need(length == int(n), 'owner byte count')
        count += 1
    return {'owners': count, 'fragments': fragments}


def baseline(generated, files, image, spans):
    # Walk the issued sites and gap ledger together, not a search for blank owner fields.
    need(files['sites.tsv'] == SITES and files['gaps.tsv'] == GAPS, 'W42 catalog seals')
    gaps = {}
    packed = sealed(generated/'unlisted.bin', files['unlisted.bin'])
    offset = 0
    for a, b, length, h in table(sealed(generated/'gaps.tsv', GAPS), 'start end_exclusive bytes sha256'):
        start, end, n = int(a, 16), int(b, 16), int(length)
        block = image.read(start, n)
        need(n == end-start and block == packed[offset:offset+n] and digest(block) == h, 'gap footprint ' + a)
        gaps[start] = end
        offset += n
    need(offset == len(packed), 'unused unlisted bytes')
    cursor, limit, _ = image.sections['.text']
    sites, skipped = {}, 0
    it = iter(spans.items())
    lo, hi = next(it)
    h = sha256()
    with (generated/'sites.tsv').open('rb') as src:
        header = next(src)
        need(header == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n', 'W42 ledger header')
        h.update(header)
        for count, line in enumerate(src, 1):
            h.update(line)
            if cursor in gaps:
                cursor = gaps[cursor]
                skipped += 1
            va, size, tail = line.split(b'\t', 2)
            n = int(size)
            if int(va, 16) != cursor or not 1 <= n <= 15:
                raise ValueError('W42 partition')
            while cursor >= hi:
                lo, hi = next(it, (limit, limit+1))
            if cursor+n > lo:
                ops, owner, mn, *_ = tail.split(b'\t')
                need(not owner and lo <= cursor < cursor+n <= hi, 'owned or straddling W42 site')
                sites[cursor] = (n, int(ops), mn.decode('ascii'))
            cursor += n
    need(h.hexdigest() == SITES, 'site seal')
    need(cursor == limit and skipped == len(gaps), 'incomplete W42 text partition')
    return gaps, sites, {'sites': count, 'gaps': len(gaps), 'gap_bytes': offset}


@dataclass(frozen=True)
class Row:
    source: str
    origin: int | None
    typed: list
    widths: bytes
    raw: bytes
    line: int
    tape: int

    @property
    def pc(self):
        return self.typed[0]

    @property
    def end(self):
        return self.pc + self.typed[1]

    def summary(self):
        _, n, m, ops = self.typed
        return n, len(ops), m

    def check(self, image):
        pc, n, mn, ops = self.typed
        need(type(pc) is int and type(n) is int and 1 <= n <= 15 and type(mn) is str and type(ops) is list, 'row shape')
        need(self.raw == image.read(pc, n), 'physical bytes')
        expected = bytearray()
        for op, out, inputs in ops:
            memory = op in ('LOAD', 'STORE')
            if memory:
                need(len(inputs) == (2 if op == 'LOAD' else 3) and (out is None) == (op == 'STORE'), 'memory fields')
                need(inputs[0] == ['space', 'ram', 0] and type(inputs[0][2]) is int, 'memory token')
                # Empirical redundancy in these sealed rows, not a selector synthesizer.
                expected.append(8 if inputs[1] == ['register', 16, 4] else 4)
            for kind, addr, width in inputs[int(memory):]:
                need(kind in ('register', 'unique', 'const', 'ram') and type(addr) is int and type(width) is int and width > 0, 'node fields')
            if out is not None:
                k, off, width = out
                need(k in ('register', 'unique', 'ram') and type(off) is int and type(width) is int and width > 0, 'output fields')
        need(self.widths == expected, 'selector sequence')


def indexed(directory, compiler, listing_sha, image, spans, sites):
    def old_pin(name):
        return compiler[f'{OLD}/export/indexed/{name}']

    meta = obj(sealed(directory/'index.json', old_pin('index.json')))
    stream = 'sho.text.jsonl.gz'
    pins = meta['artifacts']
    need(meta['sha256'] == IMAGE and pins[stream] == listing_sha, 'indexed image/listing')
    data = sealed(directory/stream, listing_sha)
    for suffix in ('.tsv', '.widths'):
        need(pins[stream+suffix] == old_pin(stream+suffix), 'indexed artifact')
    tape = sealed(directory/(stream+'.widths'), pins[stream+'.widths'])
    # The original index has an LF header and CRLF data; authenticate before normalizing it.
    bands = sealed(directory/(stream+'.tsv'), pins[stream+'.tsv']).replace(b'\r\n', b'\n')
    rows = {}
    pos = width = line = 0
    for fields in table(bands, 'band_va file_offset compressed_bytes instructions decoded_bytes ops empty_ops widths_offset widths_bytes'):
        band = fields[0]
        start = int(band, 16)
        offset, size, count, nbytes, nops, empty, first, total = map(int, fields[1:])
        need((offset, first) == (pos, width), 'nonadjacent indexed slices')
        pos += size
        width += total
        if overlaps(spans, start, start+65536+14):
            chunk = data[offset:pos]
            need(digest(chunk) == meta['bands'][band], 'compressed band')
            cursor = first
            decoded = ops = noops = 0
            for number, record in enumerate(gzip.decompress(chunk).splitlines(), 1):
                typed = json.loads(record)
                pc, n, _, operations = typed
                need(pc & ~65535 == start, 'band mismatch')
                take = sum(op[0] in ('LOAD', 'STORE') for op in operations)
                decoded += n
                ops += len(operations)
                noops += not operations
                if overlaps(spans, pc, pc+n):
                    row = Row(LISTED, None, typed, tape[cursor:cursor+take], image.read(pc, n), line+number, cursor)
                    row.check(image)
                    need(pc not in rows and sites.get(pc) == row.summary(), 'listed/site disagreement')
                    rows[pc] = row
                cursor += take
            need((number, decoded, ops, noops, cursor) == (count, nbytes, nops, empty, width), 'band accounting')
        line += count
    need((pos, width, line) == (len(data), len(tape), meta['export']['instructions']), 'indexed exhaustion')
    need(rows.keys() == sites.keys(), 'missing W42 orphan')
    return rows


@dataclass(frozen=True)
class Request:
    source: str
    start: int
    cap: int
    gap: int
    end: int
    cells: tuple
    ranges: tuple
    complete: bool

    def clipped(self):
        return [(max(a, self.start), min(b, self.cap)) for a, b in self.ranges if a < self.cap and b > self.start]


def fragments(rows):
    result = []
    for r in rows:
        if result and r.pc == result[-1][1]:
            result[-1] = (result[-1][0], r.end)
        else:
            need(not result or r.pc > result[-1][1], 'source overlap or disorder')
            result.append((r.pc, r.end))
    return result


def trials(old, new, compiler, spans, gaps, image):
    requests, records = {}, {}
    for source, pin in TRIALS.items():
        old_trial = source == 'w42-trial'
        folder = old if old_trial else new
        batch = source.split('-')[1]
        seed_name = {'trial': 'seeds.tsv', 'second': 'secondary.tsv', 'last': 'last.tsv'}[batch]
        index = obj(sealed(folder/batch/'index.json', pin))
        need(index['authorized'] is False and index['rollback_verified'] is True and index['held'] == {}, 'trial authority')
        need(index['image'] == IMAGE and (old_trial or index['gaps'] == GAPS), 'trial identity')
        if old_trial:
            for f, seal in (('trial/index.json', pin), (seed_name, index['seeds']), ('trial/packets.jsonl', index['packets'])):
                need(compiler[OLD+'/'+f] == seal, 'W42 compiler/trial binding')
        seeds = sealed(folder/seed_name, index['seeds'])
        entries = []
        for a, b, lo, hi, cells in table(seeds, 'entry limit gap end cells'):
            start, cap, gap, end = [int(t, 16) for t in (a, b, lo, hi)]
            need(start not in requests and gap <= start < cap <= end, 'request bounds')
            if not old_trial or overlaps(spans, start, cap):
                need(gaps.get(gap) == end, 'request/current gap')
            body = index['bodies'][a]
            ranges = tuple(map(tuple, body['ranges']))
            need(ranges and ranges[0][0] == start and all(x < y for x, y in ranges), 'body bounds')
            need(all(p[1] < q[0] for p, q in zip(ranges, ranges[1:])), 'body fragments')
            contained = ranges[-1][1] <= cap
            need(body['contained'] is contained and body['complete'] is contained, 'unexpected completeness declaration')
            requests[start] = Request(source, start, cap, gap, end, tuple(int(t, 16) for t in cells.split(',')), ranges, contained)
            entries.append(start)
            records[start] = []
        need([hex(x) for x in entries] == list(index['bodies']), 'request order')
        raw = sealed(folder/batch/'packets.jsonl', index['packets'])
        prev = cursor = 0
        for line, text in enumerate(lines(raw), 1):
            origin, typed, tape, blob = json.loads(text)
            need(origin >= prev and requests[origin].source == source, 'trial origin')
            prev = origin
            row = Row(source, origin, typed, literal(tape), literal(blob), line, cursor)
            cursor += len(row.widths)
            need(image.read(row.pc, typed[1]) == row.raw, 'trial literal: ' + hex(row.pc))
            records[origin].append(row)
        need(line == index['rows'], 'packet count')
        for start in entries:
            need(fragments(records[start]) == requests[start].clipped(), 'request clip: ' + hex(start))
    return requests, records


def union(spans, listed, candidates):
    # No source precedence. Each exposed byte has exactly one row and no row is split.
    projected = {}
    for row in [*listed.values(), *candidates]:
        need(row.pc not in projected, 'duplicate source')
        projected[row.pc] = row
    joined = {}
    for start, end in spans.items():
        pc = start
        while pc < end:
            need(pc in projected, 'hole')
            row = projected.pop(pc)
            need(pc < row.end <= end, 'split row')
            joined[pc] = (start, row)
            pc = row.end
    need(not projected, 'overlap or excess')
    return joined


def join(spans, listed, requests, records, image):
    chosen = []
    for origin, packet in records.items():
        req = requests[origin]
        if req.source == 'w42-trial' and not any(overlaps(spans, r.pc, r.end) for r in packet):
            continue
        for row in packet:
            row.check(image)
        chosen.extend(packet)
    joined = union(spans, listed, chosen)
    for origin in {row.origin for row in chosen}:
        req = requests[origin]
        entry, _ = joined[origin]
        for lo, hi in req.ranges:
            need(entry <= lo < hi <= spans[entry], 'out-of-span declared extent')
            pc = lo
            while pc < hi:
                start, r = joined[pc]
                need(start == entry and r.end <= hi, 'partial contact')
                need((r.origin == origin if pc < req.cap else r.source == LISTED), 'spill provenance')
                pc = r.end
    return joined


def encode(joined):
    return tsv('pc entry source origin bytes widths', (
        (hex(pc), hex(entry), row.source, '' if row.origin is None else hex(row.origin), row.raw.hex(), row.widths.hex())
        for pc, (entry, row) in joined.items()))


def relative(row, target, op):
    # Compare a known target field against a literal signed difference. No branch is followed.
    raw = row.raw
    if op == 'CBRANCH' and len(raw) == 2 and 0x70 <= raw[0] < 0x80:
        size = 1
    elif op == 'CBRANCH' and len(raw) == 6 and raw[0] == 15 and 0x80 <= raw[1] < 0x90:
        size = 4
    elif op in ('BRANCH', 'CALL') and len(raw) == 5 and raw[0] == (0xe9 if op == 'BRANCH' else 0xe8):
        size = 4
    else:
        raise ValueError('contact form')
    need(raw[-size:] == (target-row.end).to_bytes(size, 'little', signed=True), 'contact delta')


def contacts(root, image, requests, records, joined):
    landings = {k: r for k, r in requests.items() if r.source != 'w42-trial'}
    rank = list(TRIALS)
    observed = defaultdict(list)
    witnesses = []
    wrappers = set()
    for origin, packet in records.items():
        for row in packet:
            for op, out, args in row.typed[3]:
                if op not in ('CALL', 'BRANCH', 'CBRANCH') or args[0][0] != 'ram':
                    continue
                target = args[0][1]
                if target not in landings:
                    continue
                need(out is None and args[0] == ['ram', target, 4], 'contact fields')
                need(rank.index(row.source) < rank.index(requests[target].source), 'request sequence')
                relative(row, target, op)
                observed[target].append(row.pc)
                if row.pc not in joined:
                    need(op == 'BRANCH' and row.source == 'w42-trial', 'external ingress')
                    wrappers.add(origin)
                witnesses.append((hex(target), requests[target].source, hex(row.pc), hex(image.offset(row.pc, len(row.raw))),
                                  row.raw.hex(), op, hex(origin), row.source, row.line))
    for target, r in landings.items():
        need(tuple(sorted(observed[target])) == r.cells, 'contact multiset: ' + hex(target))
    old = {r.origin for _, r in joined.values() if r.source == 'w42-trial'}
    slots = old | wrappers
    labels = sealed(root/'runs/sho-source-labels-913311e/labels.tsv', LABELS)
    matches = defaultdict(list)
    for kind, line, scope, name, role, target, cell in table(labels, 'source line scope name role target witness'):
        start = int(target, 16)
        if start not in slots or kind != 'slots' or role != 'slot':
            continue
        need(name == ('tp_repr' if start in wrappers else 'tp_richcompare'), 'slot name')
        addr = int(cell, 16)
        blob = image.read(addr, 4, '.data')
        need(blob == start.to_bytes(4, 'little'), 'slot bytes')
        matches[start].append(addr)
        witnesses.append((target, 'w42-trial', cell, hex(image.offset(addr, 4, '.data')), blob.hex(), name, scope, 'w39-slot', line))
    need(all(tuple(matches[k]) == requests[k].cells for k in slots), 'slot origins')
    # Existing detached review corroborates all wrapper and prefix records, not a grant.
    review = root/DETACHED
    manifest = obj(sealed(review/'manifest.json', REVIEW))
    need(manifest['runtime_authority'] is False and manifest['linked'] is False, 'W43 authority')
    sites = dict((int(a, 16), fields) for a, *fields in table(sealed(review/'sites.tsv', manifest['files']['sites.tsv']),
                                                           'va size ops owner mnemonic kind target reason'))
    locs = {int(pc, 16): int(entry, 16) for entry, _, pc, _ in table(sealed(review/'locations.tsv', manifest['files']['locations.tsv']),
                                                                 'entry end pc line')}
    old_common = set(sites) & joined.keys()
    need(old_common == {pc for pc, (_, r) in joined.items() if r.origin in old and requests[r.origin].complete}, 'W43 overlap')
    for origin in slots:
        if not requests[origin].complete:
            continue
        for row in records[origin]:
            size, count, owner, mn, kind, target, _ = sites[row.pc]
            need(not owner and locs[row.pc] == origin and row.summary() == (int(size), int(count), mn), 'W43 location')
            if origin in wrappers and mn == 'JMP':
                need(kind == 'branch' and int(target, 16) in landings and row.pc in observed[int(target, 16)], 'W43 contact')
    return tsv('target request cell file_offset bytes form parent source line', sorted(witnesses)), {
        'wrapper_origins': len(wrappers), 'slot_origins': len(slots), 'W43_common_rows': len(old_common),
        'contact_kinds': dict(Counter(w[5] for w in witnesses))}


def metrics(rows):
    raw = b''.join(r.raw for r in rows)
    tape = b''.join(r.widths for r in rows)
    typed = b''.join(json.dumps(r.typed, separators=(',', ':')).encode('ascii')+b'\n' for r in rows)
    return {'rows': len(rows), 'bytes': len(raw), 'ops': sum(len(r.typed[3]) for r in rows),
            'selectors': len(tape), '04': tape.count(4), '08': tape.count(8),
            'raw_sha256': digest(raw), 'selectors_sha256': digest(tape), 'typed_sha256': digest(typed)}


def evidence(joined, requests, image):
    rows = [r for _, r in joined.values()]
    extents = []
    def key(r):
        return joined[r.pc][0], r.source, r.origin
    for (start, source, origin), group in groupby(rows, key):
        run = list(group)
        first, last = run[0], run[-1]
        need(first.line+len(run)-1 == last.line, 'nonadjacent source lines')
        data = metrics(run)
        need(first.tape+data['selectors'] == last.tape+len(last.widths), 'nonadjacent selector coordinates')
        need(digest(image.read(first.pc, last.end-first.pc)) == data['raw_sha256'], 'footprint hash')
        extents.append((hex(start), hex(first.pc), hex(last.end), hex(image.offset(first.pc, len(first.raw))), source,
                        '' if origin is None else hex(origin), first.line, last.line, first.tape, *data.values()))
    intervals = []
    for origin in sorted({r.origin for r in rows if r.origin is not None}):
        req = requests[origin]
        for a, b in req.ranges:
            for side, lo, end in (('packet', a, min(b, req.cap)), ('listed-spill', max(a, req.cap), b)):
                if lo < end:
                    count = sum(lo <= r.pc < end for r in rows)
                    intervals.append((req.source, hex(origin), hex(req.gap), hex(req.end), hex(req.cap), int(req.complete),
                                      hex(a), hex(b), side, hex(lo), hex(end), count, end-lo))
    files = {'provenance.tsv': encode(joined),
             'extents.tsv': tsv('entry start end file_offset source origin first_line last_line selector_offset ' + ' '.join(metrics(rows[:1])), extents),
             'contacts.tsv': tsv('source origin gap_start gap_end cap complete declared_start declared_end contact start end rows bytes', intervals)}
    stats = {'union': metrics(rows), 'by_source': {source: metrics([r for r in rows if r.source == source]) for source in [LISTED, *TRIALS]},
             'by_span': {hex(k): metrics([r for entry, r in joined.values() if k == entry]) for k in sorted({e for e, _ in joined.values()})}}
    return files, stats


def equal_provenance(found, expected):
    if found != expected:
        f = found.splitlines(keepends=True)
        e = expected.splitlines(keepends=True)
        at = next((i for i, (a, b) in enumerate(zip(f, e)) if a != b), min(len(f), len(e)))
        raise ValueError('provenance differs at line ' + str(at+1))


def post(directory, joined, spans, expected):
    m = obj((directory/'manifest.json').read_bytes())
    need(m['schema'] == 1 and type(m['schema']) is int and m['scope'] == 'detached-mixed-only', 'post scope')
    need(m['runtime_authority'] is False and m['linked'] is False, 'post authority')
    need((m['predecessor_index'], m['roster'], m['owners'], m['trials']) == (INDEX, ROSTER, OWNERS, list(TRIALS.values())), 'post inputs')
    need((m['entries'], m['rows']) == (len(spans), len(joined)), 'post counts')
    need(set(m['files']) == {'review.cpp', 'provenance.tsv', 'tables.tsv', 'sites.tsv', 'locations.tsv'}, 'post file set')
    payload = {k: sealed(directory/k, v) for k, v in m['files'].items()}
    equal_provenance(payload['provenance.tsv'], expected)
    sites = table(payload['sites.tsv'], 'va size ops owner mnemonic kind target reason')
    locations = table(payload['locations.tsv'], 'entry end pc line')
    cpp = payload['review.cpp'].splitlines()
    kinds, stops = Counter(), Counter()
    previous = 0
    for (pc, (start, row)), site, loc in zip(joined.items(), sites, locations, strict=True):
        a, n, count, owner, mn, kind, _, reason = site
        need([a, n, count, owner, mn] == [hex(pc), str(len(row.raw)), str(len(row.typed[3])), '', row.typed[2]], 'post site')
        need(loc[:3] == [hex(start), hex(spans[start]), hex(pc)], 'post span')
        line = int(loc[3])
        need(previous < line <= len(cpp) and cpp[line-1].strip() == f'case {pc:#x}:'.encode(), 'post case')
        previous = line
        need(kind in ('native', 'stop', 'branch', 'ret'), 'post issue kind')
        if mn == 'CALL' or row.raw.startswith(b'\xff\x24'):
            need(kind == 'stop' and reason, 'post cut')
        kinds[kind] += 1
        if kind == 'stop':
            stops[reason] += 1
    need(m['kinds'] == dict(kinds) and m['stops'] == dict(stops), 'post census')
    return digest(payload['provenance.tsv'])


def controls():
    # Invented addresses, bytes and typed data only. None of these records is executed.
    class Fixture:
        def read(self, pc, size):
            return b'ABCD'[pc-16:pc-16+size]
    image = Fixture()
    token = ['space', 'ram', 0]
    stack = ['register', 16, 4]
    tmp = ['unique', 3, 4]
    ops = [['LOAD', tmp, [token, stack]], ['STORE', None, [token, tmp, tmp]]]
    def sample(tape=b'\x08\x04', raw=b'AB', inputs=ops):
        return Row('sample', 16, [16, 2, 'PAIR', inputs], tape, raw, 1, 0)
    a = sample()
    b = Row(LISTED, None, [18, 2, 'FINAL', []], b'', b'CD', 2, 0)
    inner = Row('sample', 16, [17, 1, 'EXTRA', []], b'', b'B', 3, 0)
    a.check(image)
    b.check(image)
    expected = encode(union({16:20}, {18:b}, [a]))
    equal_provenance(expected, expected)
    need(Request('sample', 5, 9, 3, 9, (), ((5,12),(15,17)), False).clipped() == [(5,9)], 'synthetic clip')
    branch = Row('sample', 8, [8, 2, 'REF', []], b'', b'\x75\x06', 1, 0)
    relative(branch, 16, 'CBRANCH')
    negatives = [
        ('selector reordered', 'selector sequence', lambda: sample(b'\x04\x08').check(image)),
        ('selector dropped', 'selector sequence', lambda: sample(b'\x08').check(image)),
        ('selector excess', 'selector sequence', lambda: sample(b'\x08\x04\x04').check(image)),
        ('non-RAM token', 'memory token', lambda: sample(inputs=[['LOAD', tmp, [['space','io',0],stack]]]).check(image)),
        ('wrong bytes', 'physical bytes', lambda: sample(raw=b'AC').check(image)),
        ('interior row', 'overlap or excess', lambda: union({16:20}, {18:b}, [a,inner])),
        ('listed shadow', 'duplicate source', lambda: union({16:20}, {18:b}, [a,b])),
        ('missing tail', 'hole', lambda: union({16:20}, {}, [a])),
        ('split', 'split row', lambda: union({16:19}, {18:b}, [a])),
        ('reordered packet', 'source overlap or disorder', lambda: fragments([b,a])),
        ('contact byte mismatch', 'contact delta', lambda: relative(branch, 15, 'CBRANCH')),
        ('wrong contact form', 'contact form', lambda: relative(branch, 16, 'CALL')),
        ('listed assigned origin', 'provenance differs at line 3', lambda: equal_provenance(expected.replace(b'listed\t\t', b'listed\t0x10\t'), expected)),
        ('noncanonical newline', 'provenance differs at line 1', lambda: equal_provenance(expected.replace(b'\n', b'\r\n'), expected)),
    ]
    rejected = {}
    for name, message, fn in negatives:
        try:
            fn()
        except ValueError as exc:
            need(str(exc) == message, 'unexpected rejection: ' + name)
            rejected[name] = message
        else:
            raise ValueError('accepted: ' + name)
    return rejected


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path('.'))
    parser.add_argument('--baseline', type=Path, default=Path(OLD)/'generated')
    parser.add_argument('--baseline-sha', default=SITES)
    parser.add_argument('--baseline-index-sha', default=INDEX)
    parser.add_argument('--baseline-catalog-sha', default=CATALOG)
    parser.add_argument('--roster', type=Path, default=Path(NEW)/'inspection.tsv')
    parser.add_argument('--roster-sha', default=ROSTER)
    parser.add_argument('--post', type=Path)
    parser.add_argument('--peer', type=Path, help='compare the independently emitted provenance.tsv file')
    parser.add_argument('--emit', action='store_true', help='write preflight artifacts next to this script')
    args = parser.parse_args()
    need((args.baseline_sha, args.baseline_index_sha, args.baseline_catalog_sha, args.roster_sha) == (SITES, INDEX, CATALOG, ROSTER), 'board pin')
    generated = args.root/args.baseline
    old = generated.parent
    roster = args.root/args.roster
    spans = windows(sealed(roster, ROSTER))
    index = obj(sealed(old/'INDEX.json', INDEX))
    need(index['input_sha256'] == IMAGE and index['integrity']['generated/generated.json'] == CATALOG and index['integrity']['generated/sites.tsv'] == SITES, 'W42 anchor')
    catalog = obj(sealed(generated/'generated.json', CATALOG))
    inp = catalog['inputs']
    need(inp['client'] == IMAGE and inp['functions'] == OWNERS, 'W42 inputs')
    image = Image(sealed(args.root/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE))
    export = old/'export'
    summary = {'synthetic_rejections': controls(), 'W42_owners': owners(sealed(export/'functions.tsv', OWNERS), spans)}
    gaps, sites, summary['partition'] = baseline(generated, catalog['files'], image, spans)
    listed = indexed(export/'indexed', inp['compiler'], inp['listing'], image, spans, sites)
    requests, records = trials(old, roster.parent, inp['compiler'], spans, gaps, image)
    joined = join(spans, listed, requests, records, image)
    files, stats = evidence(joined, requests, image)
    summary.update(stats)
    files['origins.tsv'], summary['ingress'] = contacts(args.root, image, requests, records, joined)
    summary['files'] = {k: digest(v) for k, v in files.items()}
    if args.peer:
        equal_provenance(args.peer.read_bytes(), files['provenance.tsv'])
        summary['peer_equal'] = True
    if args.post:
        summary['post'] = post(args.root/args.post, joined, spans, files['provenance.tsv'])
    if args.emit:
        output = Path(__file__).resolve().parent
        for name, data in files.items():
            (output/name).write_bytes(data)
        (output/'summary.json').write_bytes((json.dumps(summary, sort_keys=True, indent=2)+'\n').encode('ascii'))
    print(json.dumps(summary, sort_keys=True))


if __name__ == '__main__':
    main()
