"""W43 independent static interval and typed-row receipt. No compiler or guest imports."""
import argparse
from bisect import bisect_right
from collections import Counter
from hashlib import sha256
import json
from pathlib import Path
import re
import struct

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
W41 = '6280b351087533c3bf25f81feefdc81b4d2fd01d1a1fb07799f3fa65c729d4cb'
GAPS = '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'
TRIAL = '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'
SEEDS = '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f'
PACKETS = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
PROPOSED = '70b600111846cff7e3b1849e49d911413c8178750607f093513853b24e471b38'
OWNERS = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
CATALOG = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
ROSTER = 'd6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
MANIFEST = '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
BASE, FIRST, LAST = 0x400000, 0x401000, 0x8a37f7
HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'


def need(ok, message):
    if not ok:
        raise ValueError(message)


def digest(blob):
    return sha256(blob).hexdigest()


def pinned(path, expected):
    raw = path.read_bytes()
    need(digest(raw) == expected, f'wrong digest: {path}')
    return raw


def distinct(items):
    obj = dict(items)
    need(len(obj) == len(items), 'duplicate JSON key')
    return obj


def canonical(value):
    return json.dumps(value, sort_keys=True, separators=(',', ':'), allow_nan=False).encode('ascii')


def lines(blob):
    need(blob.isascii() and blob.endswith(b'\n') and b'\r' not in blob, 'ASCII LF')
    return blob[:-1].decode('ascii').split('\n')


def addr(text):
    n = int(text, 16)
    need(text == hex(n) and 0 <= n <= 0xffffffff, 'address spelling')
    return n


def uint(n, bits=32):
    return type(n) is int and 0 <= n < 1 << bits


def sections(image):
    pe = struct.unpack_from('<I', image, 60)[0]
    n, size = struct.unpack_from('<H12xH', image, pe + 6)
    need(image[pe:pe+4] == b'PE\0\0' and struct.unpack_from('<I', image, pe + 52)[0] == BASE, 'PE header')
    result = []
    for i in range(n):
        vlen, rva, flen, file = struct.unpack_from('<4I', image, pe + 24 + size + i * 40 + 8)
        if rva == file and file + flen <= len(image):
            result.append((BASE + rva, BASE + rva + min(flen, vlen)))
    need((FIRST, LAST) in result, 'text VA/file correspondence')
    return result


def gaps(blob, image, packed=None):
    table = lines(blob)
    need(table[0] == 'start\tend_exclusive\tbytes\tsha256', 'gaps table')
    end, pos, pairs = FIRST - 1, 0, []
    for line in table[1:]:
        x, y, length, mark = line.split('\t')
        a, b = addr(x), addr(y)
        need(end < a < b <= LAST and str(b-a) == length, 'nonmaximal or invalid gap')
        piece = image[a-BASE:b-BASE]
        need(digest(piece) == mark, 'gap origin')
        if packed is not None:
            need(packed.startswith(piece, pos), 'unlisted origin')
        pos += b-a
        pairs.append((a, b))
        end = b
    need(packed is None or pos == len(packed), 'extra unlisted bytes')
    return pairs


def seeds(blob, predecessor, image):
    table = lines(blob)
    need(table[0] == 'entry\tlimit\tgap\tend\tcells', 'seed columns')
    result, used, ranges = {}, set(), sections(image)
    old = set(predecessor)
    for line in table[1:]:
        first, last, gap, end, origins = line.split('\t')
        e, limit, g, b = map(addr, (first, last, gap, end))
        need((g, b) in old and g <= e < limit <= b and e not in result, 'seed interval')
        cells = list(map(addr, origins.split(',')))
        need(cells == sorted(set(cells)) and not used.intersection(cells), 'duplicate or unordered origins')
        for c in cells:
            need(c % 4 == 0 and any(LAST <= a <= c and c+4 <= z for a, z in ranges), 'cell geometry')
            need(struct.unpack_from('<I', image, c-BASE)[0] == e, 'cell identity')
        used.update(cells)
        result[e] = (limit, b)
    entries = list(result)
    need(entries == sorted(entries), 'seed order')
    for e, nxt in zip(entries, entries[1:] + [LAST]):
        limit, end = result[e]
        need(limit == min(end, nxt), 'unexplained seed clipping')
    return {e: limit for e, (limit, _) in result.items()}, len(used)


SHAPES = {}
for count, out, group in [
    (1, True, 'COPY INT_SEXT INT_ZEXT INT2FLOAT FLOAT2FLOAT BOOL_NEGATE FLOAT_NAN POPCOUNT'),
    (2, True, 'BOOL_OR BOOL_AND FLOAT_ADD FLOAT_EQUAL FLOAT_LESS FLOAT_MULT INT_ADD INT_AND INT_CARRY INT_EQUAL INT_LEFT INT_LESS INT_MULT INT_NOTEQUAL INT_OR INT_SBORROW INT_SCARRY INT_SLESS INT_SUB INT_XOR LOAD SUBPIECE'),
    (1, False, 'BRANCH BRANCHIND CALL CALLIND RETURN'), (2, False, 'CBRANCH'), (3, False, 'STORE')]:
    SHAPES.update(dict.fromkeys(group.split(), (count, out)))


def node(v, output=False):
    need(type(v) is list and len(v) == 3, 'varnode triple')
    kind, offset, size = v
    need(kind in ('const', 'ram', 'register', 'unique') and not (output and kind == 'const') and
         uint(offset, 64) and uint(size) and size in (1, 4, 8, 10), 'varnode fields')


def typed(row, selectors):
    pc, n, tag, ops = row
    need(uint(pc) and uint(n) and 1 <= n <= 15 and type(tag) is str and re.fullmatch(r'[A-Z0-9.]+', tag)
         and type(ops) is list and ops, 'row schema')
    widths = bytearray()
    for op in ops:
        need(type(op) is list and len(op) == 3, 'operation triple')
        name, out, args = op
        need(type(name) is str and type(args) is list and SHAPES.get(name) == (len(args), out is not None), 'operation shape')
        if out is not None:
            node(out, True)
        if name in ('LOAD', 'STORE'):
            need(args[0] == ['space', 'ram', 0] and type(args[0][2]) is int, 'normalized selector position')
            args = args[1:]
            need(type(args[0]) is list and len(args[0]) == 3 and args[0][0] in ('register', 'unique') and args[0][2] == 4, 'address operand')
            # Fixed trial vocabulary: only these four tags have 08-width selectors.
            widths.append(8 if tag in ('PUSH', 'POP', 'CALL', 'RET') else 4)
        for arg in args:
            node(arg)
    need(selectors == widths.hex(), 'selector arity, width or encoding')
    return bytes(widths)


def records(blob, limits, image):
    groups = {e: [] for e in limits}
    cursor = FIRST
    for text in lines(blob):
        packet = json.loads(text)
        need(type(packet) is list and canonical(packet) == text.encode('ascii'), 'canonical packet')
        e, row, selectors, raw = packet
        need(uint(e) and e in limits and type(row) is list, 'packet entry')
        widths = typed(row, selectors)
        pc, n = row[:2]
        need(max(cursor, e) <= pc and pc+n <= limits[e], 'packet order, overlap or escape')
        need(raw == image[pc-BASE:pc-BASE+n].hex(), 'packet origin')
        groups[e].append((row, widths))
        cursor = pc+n
    return groups


def geometry(e, limit, body, group):
    need(set(body) == {'ranges','contained','complete'} and type(body['ranges']) is list, 'body schema')
    cursor, spans = e-1, []
    for a, b in body['ranges']:
        need(uint(a) and uint(b) and cursor < a < b <= LAST, 'body span order')
        spans.append((a, b))
        cursor = b
    need(spans and spans[0][0] == e and group, 'empty or displaced entry')
    observed = []
    for (pc, n, _, _), _ in group:
        if observed and observed[-1][1] == pc:
            observed[-1] = (observed[-1][0], pc+n)
        else:
            observed.append((pc, pc+n))
    need(spans[:len(observed)] == observed, 'unexplained packet clipping, excess or hole')
    missing = spans[len(observed):]
    need(all(a >= limit for a, b in missing), 'unexplained missing island')
    need(body['complete'] is (not missing) and body['contained'] is (spans[-1][1] <= limit), 'false trial flags')
    return spans, missing


def spelling(spans):
    return ';'.join(f'{a:08x}-{b-1:08x}' for a, b in spans)


def roster(entries, spans):
    return ('entry\tranges\n' + ''.join(f'{e:#x}\t{spelling(spans[e])}\n' for e in sorted(entries))).encode('ascii')


def catalog_intersection(blob, spans, held):
    # Join full half-open intervals (not just starts) to every owner interval.
    trial = sorted((a, b, e) for e in spans for a, b in spans[e])
    need(all(x[1] <= y[0] for x, y in zip(trial, trial[1:])), 'trial overlap')
    starts = [a for a, b, e in trial]
    granted = set()
    for line in lines(blob)[1:]:
        entry, _, _, _, count, ranges = line.split('\t')
        owner = int(entry, 16)
        if owner in spans:
            need(owner not in held and ranges == spelling(spans[owner]) and
                 int(count) == sum(b-a for a,b in spans[owner]), 'inexact W42 grant')
            granted.add(owner)
        for interval in ranges.split(';'):
            a, high = (int(n, 16) for n in interval.split('-'))
            i = bisect_right(starts, high) - 1
            if i >= 0 and trial[i][1] > a:
                need(trial[i] == (a, high+1, owner), 'partial, held or foreign owner overlap')
    return granted


def subtract(old, taken):
    result, i = [], 0
    for start, end in old:
        while i < len(taken) and taken[i][0] < end:
            a, b = taken[i]
            need(start <= a < b <= end, 'grant escaped predecessor gap')
            if start != a:
                result.append((start, a))
            start = b
            i += 1
        if start != end:
            result.append((start, end))
    need(i == len(taken), 'unmatched grant')
    return result


def target(ops):
    op, _, args = ops[-1]
    return hex(args[0][1]) if op in ('CALL', 'BRANCH', 'CBRANCH') and args[0][0] == 'ram' else ''


def attributes(e, row):
    pc, n, tag, ops = row
    return [hex(pc), str(n), str(len(ops)), hex(e) if e else '', tag], target(ops)


def partition(path, gaps42, grants, held_islands):
    # Merge-walk independent signed site and gap tables without materializing 1.4M records.
    h, cursor, i, count = sha256(), FIRST, 0, 0
    seen = set()
    island_rows = []
    with path.open('rb') as stream:
        header = stream.readline()
        h.update(header)
        need(header == HEADER, 'site header')
        for line in stream:
            h.update(line)
            if i < len(gaps42) and gaps42[i][0] == cursor:
                cursor = gaps42[i][1]
                i += 1
            fields = line.split(b'\t')
            pc, n = int(fields[0], 16), int(fields[1])
            need(pc == cursor and 1 <= n <= 15, 'site partition')
            if pc in grants:
                attrs, dest = grants[pc]
                need(fields[:5] == [x.encode('ascii') for x in attrs] and fields[6] == dest.encode('ascii'), 'W42 packet mismatch')
                seen.add(pc)
            for a, b in held_islands:
                if a < pc+n and pc < b:
                    need(a <= pc and pc+n <= b and fields[3] == b'', 'held island straddle or owner')
                    island_rows.append((pc, pc+n))
            cursor += n
            count += 1
    need(h.hexdigest() == SITES and cursor == LAST and i == len(gaps42) and seen == grants.keys(), 'W42 signed partition')
    need(sum(b-a for a,b in held_islands) == sum(b-a for a,b in island_rows), 'unexplained out-of-window clipping')
    return count, island_rows


def summary(entries, groups, image):
    rows, widths, raw, combined = sha256(), sha256(), sha256(), sha256()
    counts, n, length, ops = Counter(), 0, 0, 0
    for e in sorted(entries):
        for row, selectors in groups[e]:
            pc, size, _, operations = row
            n += 1
            length += size
            ops += len(operations)
            counts.update(selectors)
            rows.update(canonical(row) + b'\n')
            widths.update(selectors)
            raw.update(image[pc-BASE:pc-BASE+size])
            combined.update(canonical([e, row, selectors.hex()]) + b'\n')
    return dict(entries=len(entries), rows=n, bytes=length, ops=ops, widths=dict(counts), listing_sha=rows.hexdigest(),
                widths_sha=widths.hexdigest(), raw_sha=raw.hexdigest(), joined_sha=combined.hexdigest())


def intervals(pairs):
    return [[hex(a), hex(b)] for a,b in pairs]


def verify(args):
    base = args.baseline.resolve()
    run = base.parent
    need(base == (args.root / 'runs/sho-gap-methods-913311e/generated').resolve(), 'baseline path')
    need((args.baseline_sha, args.baseline_catalog_sha, args.roster_sha) == (SITES, CATALOG, ROSTER), 'caller digest')
    review = args.root/'runs/sho-detached-methods-913311e'
    need(args.baseline_index_sha == INDEX and args.roster.resolve() == (review/'inspection.tsv').resolve(), 'index or roster path')
    index = json.loads(pinned(run / 'INDEX.json', INDEX), object_pairs_hook=distinct)
    need(index['integrity']['generated/generated.json'] == CATALOG and index['integrity']['generated/sites.tsv'] == SITES
         and index['input_sha256'] == IMAGE and index['live_clearance'] is False and index['observed_gameplay'] is False, 'W42 index closure')
    image = pinned(args.root / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    cat = json.loads(pinned(base / 'generated.json', CATALOG))
    need(cat['inputs']['functions'] == OWNERS and cat['inputs']['client'] == IMAGE and cat['files']['sites.tsv'] == SITES, 'catalog closure')
    for name, expected in [('seeds.tsv', SEEDS), ('proposed.tsv', PROPOSED), ('trial/index.json', TRIAL), ('trial/packets.jsonl', PACKETS)]:
        need(cat['inputs']['compiler']['runs/sho-gap-methods-913311e/'+name] == expected, 'compiler evidence closure')
    old = args.root / 'runs/sho-player-method-913311e'
    oldidx = json.loads(pinned(old/'INDEX.json', W41))
    oldcat = json.loads(pinned(old/'generated/generated.json', oldidx['integrity']['generated/generated.json']))
    need(oldcat['files']['gaps.tsv'] == GAPS, 'W41 gap seal')
    predecessor = gaps(pinned(old/'generated/gaps.tsv', GAPS), image)
    def artifact(name):
        return pinned(base/name, cat['files'][name])
    current = gaps(artifact('gaps.tsv'), image, artifact('unlisted.bin'))
    windows, cells = seeds(pinned(run/'seeds.tsv', SEEDS), predecessor, image)
    trial = json.loads(pinned(run/'trial/index.json', TRIAL), object_pairs_hook=distinct)
    groups = records(pinned(run/'trial/packets.jsonl', PACKETS), windows, image)
    bodies = trial.pop('bodies')
    expected = dict(authorized=False, rollback_verified=True, gaps=GAPS, held={}, image=IMAGE, packets=PACKETS,
                    rows=sum(map(len, groups.values())), seeds=SEEDS)
    need(canonical(trial) == canonical(expected) and list(bodies) == list(map(hex, windows)), 'trial metadata')
    spans, held, holes = {}, {}, {}
    for e in windows:
        spans[e], missing = geometry(e, windows[e], bodies[hex(e)], groups[e])
        if missing:
            held[e] = missing
        if len(spans[e]) > 1:
            holes[hex(e)] = intervals([(a[1],b[0]) for a,b in zip(spans[e],spans[e][1:])])
    owners = pinned(run/'export/functions.tsv', OWNERS)
    grants = catalog_intersection(owners, spans, held)
    published = artifact('functions.tsv')
    need(all(x == y.rsplit(b'\t', 3)[0] for x,y in zip(owners.splitlines(), published.splitlines(), strict=True)), 'published owner mismatch')
    need(roster(grants, spans) == pinned(run/'proposed.tsv', PROPOSED), 'W42 approval mismatch')
    residual = windows.keys() - grants - held.keys()
    need(roster(residual, spans) == pinned(args.roster, ROSTER), 'non-exhaustive inspection roster')
    taken = sorted(span for e in grants for span in spans[e])
    need(current == subtract(predecessor, taken), 'W42 not exact W41 complement')
    granted_rows = {r[0]: attributes(e,r) for e in grants for r,w in groups[e]}
    active, island_rows = partition(base/'sites.tsv', current, granted_rows, [s for v in held.values() for s in v])
    selected = [(e, spans[e][-1][1], r) for e in sorted(residual) for r,w in groups[e]]
    disjoint = [(e, i, j) for e in residual | held.keys() for i,j in spans[e] if (i,j) not in held.get(e, [])]
    starts = [a for a,b in current]
    for e, i, j in disjoint:
        slot = bisect_right(starts, i)-1
        need(slot >= 0 and current[slot][1] >= j, 'residual intersects W42 sites')
    report = dict(mode='post' if args.post else 'pre', baseline=[SITES, CATALOG, INDEX],
                  input_sha=dict(image=IMAGE, predecessor=W41, seeds=SEEDS, trial=TRIAL, packets=PACKETS, owners=OWNERS,
                                 proposed=PROPOSED, inspection=ROSTER, gaps=cat['files']['gaps.tsv'], unlisted=cat['files']['unlisted.bin']),
                  origins=cells, active_sites=active, predecessor_gaps=len(predecessor), active_gaps=len(current),
                  body_holes=holes, unaccounted_clipping=0, held_missing={hex(e):intervals(v) for e,v in held.items()},
                  held_existing_orphans=intervals(island_rows), complete=len(grants|residual),
                  bands=len({r[0] >> 16 for e,end,r in selected}),
                  trial=summary(groups,groups,image), published=summary(grants,groups,image),
                  inspection=summary(residual,groups,image), held_prefix=summary(held,groups,image))
    if args.post:
        need(args.post.resolve() == (review/'sources').resolve(), 'wrong post directory')
        names = ('review.cpp', 'sites.tsv', 'locations.tsv')
        need({p.name for p in args.post.iterdir()} == {*names, 'manifest.json'}, 'extra or missing output')
        manifest = pinned(args.post/'manifest.json', MANIFEST)
        files = {name:(args.post/name).read_bytes() for name in names}
        report['post'] = post(selected, files, manifest)
    if args.peer:
        report['comparison'] = compare(args.peer.read_bytes(), groups, spans, grants, held, residual, image, report)
    return report


def post(selected, files, manifest):
    source = lines(files['review.cpp'])
    sites = lines(files['sites.tsv'])
    need(sites[0]+'\n' == HEADER.decode() and len(sites) == len(selected)+1, 'sites dimensions')
    cases = [i for i,line in enumerate(source) if re.search(r'\bcase\b', line)]
    markers = [i for i,line in enumerate(source) if '// guest' in line]
    need(len(cases) == len(selected) and markers == [i+1 for i in cases], 'case/marker census')
    used, kinds, stops, blocks, bands = set(), Counter(), Counter(), [], []
    previous, following, owner, start = -1, -1, None, 0
    locations = ['entry\tend\tpc\tline\n']
    held_calls = 0
    for i, (e, end, row), site in zip(cases, selected, sites[1:], strict=True):
        pc, n, tag, ops = row
        fields = site.split('\t')
        attrs, dest = attributes(None, row)
        need(len(fields) == 8 and fields[:5] == attrs and fields[6] == dest, 'site origin/target')
        kind, reason = fields[5], fields[7]
        need(kind in ('native','branch','ret','stop') and bool(reason) == (kind == 'stop'), 'kind/reason')
        need(source[i] == f'case {pc:#x}:' and source[i+1] == f'// guest {pc:#x} size={n} ops={len(ops)} kind={kind}', 'case metadata')
        locations.append(f'{e:#x}\t{end:#x}\t{pc:#x}\t{i+1}\n')
        if previous >> 16 != pc >> 16:
            bands.append(pc >> 16)
        if e != owner or pc != following or previous >> 16 != pc >> 16 or len(locations)-start == 512:
            start = len(locations)
            blocks.append(f'Transfer orphan_{pc:08x}([[maybe_unused]] Client& m,u32 pc) {{')
            need(i >= 2 and source[i-2:i] == [blocks[-1], 'switch(pc) {'], 'missing orphan boundary')
        owner, previous, following = e, pc, pc+n
        statement = source[i+2]
        if tag == 'CALL':
            need(kind == 'stop', 'CALL activation')
            held_calls += 1
        if kind == 'stop':
            stops[reason] += 1
            need(statement == f'return stop({pc:#x},"{tag}","{reason}"); // ' + canonical(ops).decode('ascii'), 'stop text or operands')
        elif kind == 'ret':
            need(tag == 'RET' and statement.startswith(f'return ret(m,{pc:#x},{n},') and statement.endswith(');'), 'ret coordinate')
        else:
            prefix = '' if kind == 'native' else f'return branch(0x0,{dest},{pc+n:#x},'
            suffix = ';' if kind == 'native' else ');'
            need(statement.startswith(prefix) and statement.endswith(suffix), 'branch coordinate')
            call = statement[len(prefix):-len(suffix)]
            if tag == 'MOVSD.REP':
                need(call == f'move_string<4>(m,{pc:#x})' and kind == 'branch', 'string helper coordinate')
            else:
                match = re.fullmatch(r'(op_' + re.escape(tag.replace('.', '_')) + r'_[0-9a-f]{16})\(m,' + hex(pc) + r'(?:,0x[0-9a-f]+u(?:ll)?)*\)', call)
                need(match, 'operation coordinate')
                used.add(match[1])
        kinds[kind] += 1
    need(''.join(locations).encode('ascii') == files['locations.tsv'], 'locations not exact canonical projection')
    need([line for line in source if line.startswith('Transfer ')] == blocks, 'scope census')
    need(source.count('#include "repe_cmpsb.hpp"') == len(bands) and source.count('switch(pc) {') == len(blocks), 'band or switch census')
    defs = [line.split('(')[0].split()[1] for line in source if line.startswith(('void op_', 'bool op_')) and line.endswith(' {')]
    need(len(defs) == len(used) and set(defs) == used, 'kernel census')
    doc = dict(schema=1, scope='detached-source-only', linked=False, runtime_authority=False, predecessor_index=INDEX,
               roster=ROSTER, trial=PACKETS, owners=OWNERS, files={k:digest(v) for k,v in files.items()},
               entries=len({e for e,end,r in selected}), rows=len(cases), kinds=kinds, stops=stops, kernels=len(defs))
    need(canonical(json.loads(manifest, object_pairs_hook=distinct)) == canonical(doc), 'post manifest mismatch')
    return dict(manifest=digest(manifest), files=doc['files'], kinds=kinds, stops=stops, kernels=len(defs),
                calls_denied=held_calls, blocks=len(blocks), bands=len(bands), coordinates=len(cases))


def compare(blob, groups, spans, grants, held, residual, image, report):
    peer = json.loads(blob, object_pairs_hook=distinct)
    def hashes(entries):
        ledger, packets, tally = sha256(), sha256(), Counter()
        for e in sorted(entries):
            for row, side in groups[e]:
                pc,n,tag,ops = row
                raw = image[pc-BASE:pc+n-BASE].hex()
                packets.update(canonical([e,row,side.hex(),raw])+b'\n')
                ledger.update(canonical([pc,n,e,len(ops),tag,spans[e][-1][1]])+b'\n')
                tally.update(rows=1, bytes=n, ops=len(ops), selector_bytes=len(side), selector_rows=bool(side),
                             width_4=side.count(4), width_8=side.count(8), loads=sum(x[0]=='LOAD' for x in ops), stores=sum(x[0]=='STORE' for x in ops))
        return ledger.hexdigest(), packets.hexdigest(), tally
    for label, entries in [('selected', residual), ('active', grants), ('incomplete', held)]:
        ledger, packets, tally = hashes(entries)
        expected = dict(tally, ledger_sha256=ledger, packet_bytes_sha256=packets)
        need(canonical(expected) == canonical(peer['partition'][label]), 'peer partition: '+label)
    ledgers = {}
    need(set(peer['inspection_bodies']) == {hex(e) for e in residual}, 'peer body list')
    for e in residual:
        ledger, packets, t = hashes([e])
        ledgers[hex(e)] = ledger
        expected = dict(rows=t['rows'], bytes=t['bytes'], ops=t['ops'], loads=t['loads'], stores=t['stores'],
                        selector04=t['width_4'], selector08=t['width_8'], ledger_sha256=ledger, packet_sha256=packets, ranges=spelling(spans[e]))
        need(canonical(expected) == canonical(peer['inspection_bodies'][hex(e)]), f'peer body: {e:#x}')
    need(('post' in peer) == ('post' in report), 'peer mode')
    if 'post' in report:
        ours = report['post']
        expected = dict(ours['files'], entry_ledgers=ledgers, kernels=ours['kernels'], kinds=ours['kinds'], stops=ours['stops'],
                        rows=ours['coordinates'], ledger_sha256=peer['partition']['selected']['ledger_sha256'])
        expected['manifest.json'] = ours['manifest']
        need(canonical(expected) == canonical(peer['post']), 'peer post mismatch')
    return dict(peer_sha=digest(blob), bodies=len(ledgers), selected_ledger=peer['partition']['selected']['ledger_sha256'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for flag in ('root','baseline','roster','post','peer'):
        parser.add_argument('--'+flag, type=Path, required=flag not in ('post','peer'))
    for flag in ('baseline-sha','baseline-catalog-sha','baseline-index-sha','roster-sha'):
        parser.add_argument('--'+flag, required=True)
    args = parser.parse_args()
    try:
        print(json.dumps(verify(args), indent=2, sort_keys=True))
    except (OSError, KeyError, ValueError, IndexError, TypeError) as error:
        parser.error(str(error))


if __name__ == '__main__':
    main()
