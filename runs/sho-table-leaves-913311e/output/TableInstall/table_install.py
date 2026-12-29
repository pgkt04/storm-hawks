"""Static W26 table witnesses. No execution, control-flow authority or extent discovery."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict, namedtuple
import csv
import gzip
from hashlib import sha256
from io import StringIO
import json
from pathlib import Path
import re
from struct import unpack_from

OUT = Path(__file__).parent
OLD = Path('runs/sho-methods-913311e/output/TableEvidence')
EXPORT = Path('runs/sho-script-owners-913311e/export')
SEALED = Path('runs/sho-data-ops-913311e')
PE = Path('Storm Hawks Sky Race/dev/game/sho.exe')
PINS = {
    'confidence': '746cca59ca1138aa504461cac7ab91fd3632ad9e53395dbb188cce15cb2d2649',
    'ranked': '34fafe040f5b191f271f2473b6f6984c5ddebd53d370d3f90c2b407527c55be0',
    'cells': 'f61cb8bc59dd051d7dc8c97ff4d387a308ac73d1389d87d4782ccc95ac74d7ac',
    'installers': '2437a5cfe364c69ff7dff003f457fc2eedbe866b4fdcd374391e077425ba6e9e',
    'pe': '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd',
    'archive': 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a',
    'widths': 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f',
    'functions': '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226',
    'generated': 'ddbc47a0f192328ffecb095288e5ed72eea47fd68cb0e7e467a110cc88e144ac',
    'index': '6e05b743e675df93f16c8e36b539f827c3132e6d3956368b00ce36e1588135c8',
    'sites': '233f6f1b60858d03e059a2cb0ecb6939cab5bbbbe6ed282c67855d3c40f8939d',
    'layout': 'bf7b95ae70479679006599c6627a3d6967d21f5155d0c7b3df0bd7ccc0d11251',
}
HEADER = b'entry\tend_exclusive\tcell\trun_start\trun_end'
REG = 'eax ecx edx ebx esp ebp esi edi'.split()
Site = namedtuple('Site', 'size ops owner mnemonic kind target reason boundary')


def require(ok, why):
    if not ok:
        raise ValueError(why)


def pinned(file, digest):
    data = file.read_bytes()
    require(sha256(data).hexdigest() == digest, f'SHA-256 mismatch: {file}')
    return data


def historical(name):
    return csv.DictReader(StringIO(pinned(OLD / (name + '.tsv'), PINS[name]).decode('ascii')), delimiter='\t')


def proposed(raw, digest):
    require(sha256(raw).hexdigest() == digest, 'proposal pin mismatch')
    require(raw.endswith(b'\n') and b'\r' not in raw, 'proposal LF required')
    header, *rows = raw[:-1].split(b'\n')
    require(header == HEADER, 'proposal columns')
    result = {}
    last = 0
    for line in rows:
        fields = line.split(b'\t')
        require(len(fields) == 5 and all(re.fullmatch(rb'0x[1-9a-f][0-9a-f]{0,7}', s) for s in fields), 'proposal syntax')
        entry, end, cell, lo, hi = (int(s, 16) for s in fields)
        require(last <= entry < end and lo <= cell < hi and not (lo | cell | hi) & 3, 'proposal order, extent or cell')
        result[entry] = (end, cell, lo, hi)
        last = end
    return result


def subset(manifest, anchors):
    for entry, (_, cell, lo, hi) in manifest.items():
        require(anchors.get(entry) == (cell, lo, hi), f'not the supported selected tuple: {entry:#x}')


def section_bounds(vsize, raw_size, flags):
    require(flags & 0xe00000e0 == 0x40000040, 'not initialized read-only non-code data')
    return min(vsize, raw_size)


class Image:
    def __init__(self, data):
        self.data = data
        u32 = lambda p: unpack_from('<I', data, p)[0]
        u16 = lambda p: unpack_from('<H', data, p)[0]
        pe = u32(60)
        require(data[:2] == b'MZ' and data[pe:pe+4] == b'PE\0\0' and u16(pe+24) == 0x10b, 'PE32 expected')
        base = u32(pe+52)
        sections = pe + 24 + u16(pe+20)
        spans = []
        for i in range(u16(pe+6)):
            p = sections + 40*i
            name, vs, rva, size, off = unpack_from('<8s4I', data, p)
            flags = u32(p+36)
            va = base + rva
            require(off + size <= len(data) and all(va >= h or va + vs <= l for l, h in spans), 'overlapping or truncated section')
            spans.append((va, va + vs))
            if name.rstrip(b'\0') == b'.rdata':
                self.ro, self.re, self.rb = va, va + section_bounds(vs, size, flags), va - off
            if name.rstrip(b'\0') == b'.text':
                require(flags & 0xe00000e0 == 0x60000020, 'not RX code')
                self.text, self.te, self.tb = va, va + min(vs, size), va - off

    def word(self, addr):
        require(not addr & 3 and self.ro <= addr <= self.re - 4, 'outside initialized RO section')
        return unpack_from('<I', self.data, addr - self.rb)[0]

    def code(self, addr, size):
        require(self.text <= addr < addr + size <= self.te, 'outside initialized code')
        return self.data[addr-self.tb:addr-self.tb+size]

    def in_text(self, value):
        return self.text <= value < self.te


def mapping(image, directory, index):
    receipt = json.loads(pinned(SEALED / 'checks/guest-image.json', index['integrity']['checks/guest-image.json']))
    mapped = json.loads(pinned(directory / 'image_data.json', receipt['metadata_sha256']))
    file_ro, = (r for r in receipt['sections'] if r['name'] == '.rdata')
    live_ro, = (r for r in mapped['sections'] if r['name'] == '.rdata')
    prefix = mapped['iat']['bytes']
    require(receipt['ok'] and mapped['image_sha256'] == receipt['image_sha256'] == PINS['pe']
            and live_ro['va'] == file_ro['va'] == mapped['iat']['va'] == hex(image.ro)
            and live_ro['rights'] == file_ro['rights'] == 'read' and image.ro + prefix <= 0x8a68e0
            and live_ro['initialized_bytes'] == image.re - image.ro, 'unexpected initialized section or rights')
    data = memoryview(image.data)[image.ro-image.rb:image.re-image.rb]
    projected = sha256(bytes(prefix))
    projected.update(data[prefix:])
    require(sha256(data).hexdigest() == file_ro['file_initialized_sha256']
            and projected.hexdigest() == file_ro['guest_initialized_sha256'] == live_ro['initialized_sha256'], 'RO projection drift')


def history(image):
    # Re-select the best historical cell across *all* aliases before applying new vetoes.
    confidence = {int(r['entry'], 16): r for r in historical('confidence') if r['tier'] == '2-repeated-store'}
    ranked = {int(r['entry'], 16): r for r in historical('ranked')}
    stores = defaultdict(list)
    for row in historical('installers'):
        stores[int(row['base'], 16)].append(row)
    groups, choices, occupied = defaultdict(list), defaultdict(list), set()
    for row in historical('cells'):
        e, c, lo, hi = (int(row[k], 16) for k in ('entry', 'cell', 'run_start', 'run_end'))
        require(c not in occupied and lo <= c < hi and image.word(c) == e, 'overlapping or false W13 cell')
        occupied.add(c)
        groups[lo].append(row)
        if e in confidence:
            priority = ('anchored', 'branch-target', 'no-known-peer', 'weak-installer').index(row['status'])
            choices[e].append(((priority, int(stores[lo][0]['rank']), -int(row['distinct']), -int(row['known']), c), row))
    selected, bounds = {}, {}
    for e, row in confidence.items():
        best = min(choices[e])[1]
        c, lo, hi = (int(row[k], 16) for k in ('cell', 'run_start', 'run_end'))
        require(best == ranked[e] and all(best[k] == row[k] for k in ('entry', 'cell', 'run_start', 'run_end', 'known'))
                and best['installer'] == row['source'] and best['installer_owner'] == row['owner']
                and best['listing'] == 'listed' and best['status'] == 'anchored' and not best['branch_from']
                and row['printable_triple'] == '0' and not row['frozen_cell'], 'historical tuple changed')
        require(bounds.setdefault(lo, hi) == hi and lo >= 0x8a68e0 and not (lo | hi) & 3, 'reserved or misaligned table')
        selected[e] = (c, lo, hi)
    previous = 0
    for lo, hi in sorted(bounds.items()):
        require(lo >= previous and [int(r['cell'], 16) for r in groups[lo]] == list(range(lo, hi, 4))
                and all(int(r['run_end'], 16) == hi for r in groups[lo]), 'noncontiguous or overlapping run')
        previous = hi
    return confidence, selected, bounds, groups, stores


def owners(directory):
    raw = pinned(EXPORT / 'functions.tsv', PINS['functions']).splitlines()
    generated = (directory / 'functions.tsv').read_bytes()
    if directory == SEALED / 'generated':
        require(sha256(generated).hexdigest() == PINS['generated'], 'W23 functions pin')
    entries, spans = set(), []
    for i, (source, current) in enumerate(zip(raw, generated.splitlines(), strict=True)):
        require(current.rsplit(b'\t', 3)[0] == source, 'baseline/W22 owner metadata differs')
        if not i:
            continue
        va, _, thunk, _, _, ranges = source.split(b'\t')
        owner = int(va, 16)
        if thunk == b'0':
            entries.add(owner)
        for item in ranges.split(b';'):
            lo, hi = (int(p, 16) for p in item.split(b'-'))
            spans.append((lo, hi + 1, owner))
    spans.sort()
    require(all(x[1] <= y[0] for x, y in zip(spans, spans[1:])), 'overlapping function spans')
    return entries, spans


def listing(directory, digest, image, wanted, cells, manifest):
    # Retain only evidence sites. Check every proposal byte as well as the full layout.
    proof, literals, bodies = {}, defaultdict(list), {}
    stream_hash, layout = sha256(), sha256(b'va\tsize\towner\n')
    ranges = iter(manifest.items())
    active = next(ranges, None)
    cursor = active[0] if active else None
    last, last_m = 0, b''
    with (directory / 'sites.tsv').open('rb') as f:
        header = next(f, b'')
        stream_hash.update(header)
        require(header.rstrip(b'\r\n') == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason', 'site schema')
        for line in f:
            stream_hash.update(line)
            v, n, ops, o, m, k, target, why = line.rstrip(b'\r\n').split(b'\t')
            layout.update(v + b'\t' + n + b'\t' + o + b'\n')
            a, size = int(v, 16), int(n)
            end = a + size
            if active and a >= active[0]:
                stop = active[1][0]
                require(a == cursor and end <= stop and not o and not why and k in (b'native', b'branch', b'ret')
                        and m != b'CALL' and (end != stop or (k, m) == (b'ret', b'RET')), f'unsafe or partial proposed site {a:#x}')
                require((k == b'branch' and a < int(target, 16) < stop) or (k != b'branch' and not target), 'unsafe proposal edge')
                if k == b'ret':
                    code = image.code(a, size)
                    require(m == b'RET' and (code == b'\xc3' or (size == 3 and code[0] == 0xc2)), 'not a near RET')
                bodies[a] = (target, line)
                cursor = end
                if end == stop:
                    active = next(ranges, None)
                    cursor = active[0] if active else None
            literal = False
            if size >= 5 and cells:
                # Include disp32 before an immediate, not just trailing immediates.
                for pos in range(a+1-image.tb, end-3-image.tb):
                    x = unpack_from('<I', image.data, pos)[0]
                    if x in cells:
                        literals[x].append(a)
                        literal = True
            if a in wanted or literal:
                fence = 'after-' + last_m.decode('ascii') if last == a else ('after-pad' if a > image.text and image.code(a-1, 1) == b'\xcc' else '')
                proof[a] = Site(size, int(ops), int(o, 16) if o else None, m, k, target, why, fence)
            last, last_m = end, m
    require(stream_hash.hexdigest() == digest and layout.hexdigest() == PINS['layout'], 'site pin or W23 layout drift')
    require(active is None and all(not t or int(t, 16) in bodies for t, _ in bodies.values()), 'missing body or partial target')
    return proof, literals, bodies


def typed_store(code, base, graph):
    # Literal shape equality only. No evaluation of graph operands.
    if len(code) not in (6, 7, 10) or code[0] != 0xc7 or int.from_bytes(code[-4:], 'little') != base:
        return None
    mod, reg = code[1] >> 6, code[1] & 7
    if code[1] & 0x38 or mod == 3 or reg in (4, 5) or len(code) != (6, 7, 10)[mod]:
        return None
    disp = int.from_bytes(code[2:-4], 'little', signed=True)
    if disp < 0 or disp % 4 or len(graph) != 2 + bool(disp):
        return None
    dest = ['register', reg * 4, 4]
    unique = lambda x: isinstance(x, list) and len(x) == 3 and x[0] == 'unique' and type(x[1]) is int and x[1] >= 0 and x[2] == 4
    if disp:
        op = graph[0]
        if len(op) != 3 or not unique(op[1]) or op != ['INT_ADD', op[1], [dest, ['const', disp, 4]]]:
            return None
        dest = op[1]
    copy, store = graph[-2:]
    if len(copy) != 3 or not unique(copy[1]):
        return None
    temp = copy[1]
    if (disp and abs(temp[1] - dest[1]) < 4) or copy != ['COPY', temp, [['const', base, 4]]]:
        return None
    if store != ['STORE', None, [['space', 'ram', 0], dest, temp]]:
        return None
    return REG[reg], disp


def graphs(sites, pcs):
    pending, result = set(sites), {}
    pinned(EXPORT / 'indexed/sho.text.jsonl.gz.widths', PINS['widths'])
    with (EXPORT / 'indexed/sho.text.jsonl.gz').open('rb') as raw:
        h = sha256()
        while chunk := raw.read(1 << 20):
            h.update(chunk)
        require(h.hexdigest() == PINS['archive'], 'W22 archive pin')
        raw.seek(0)
        with gzip.GzipFile(fileobj=raw) as archive:
            for line in archive:
                a = int(line[1:line.index(b',')])
                if a not in pending:
                    continue
                pending.remove(a)
                _, n, mnemonic, ops = json.loads(line)
                s = sites[a]
                require((n, mnemonic.encode('ascii'), len(ops)) == (s.size, s.mnemonic, s.ops), f'W22 site disagreement {a:#x}')
                if a in pcs:
                    result[a] = ops
    require(not pending, 'site absent from W22')
    return result


def nonthunk(a, sites, entries, spans):
    s = sites.get(a)
    if not s or s.owner not in entries or s.owner not in sites or sites[s.owner].owner != s.owner:
        return False
    i = bisect_right(spans, (a, 1 << 32)) - 1
    return i >= 0 and spans[i][1] >= a + s.size and spans[i][2] == s.owner


def peer_count(peers, known, distinct):
    return len(peers) == known and len(set(peers)) == distinct >= 2


def strict_majorities(peers, values):
    return 2 * len(peers) > len(values) and 2 * len(set(peers)) > len(set(values))


def votes(stores, offset):
    return len({owner for _, owner, _, d in stores if d == offset})


def looks_like_text(word):
    narrow = word.to_bytes(4, 'little')
    return ((narrow[-1] == 0 and all(32 <= c < 127 for c in narrow[:3])) or
            all(32 <= c < 127 for c in unpack_from('<HH', narrow)))


def classify(lo, hi, group, historical_stores, env):
    image, sites, entries, spans, refs, typed = env
    left, right = image.in_text(image.word(lo-4)), image.in_text(image.word(hi))
    peers, rejected, stores = [], set(), []
    for row in group:
        x, c = int(row['entry'], 16), int(row['cell'], 16)
        s = sites.get(x)
        if (not image.in_text(x) or not s or row['listing'] != 'listed' or s.mnemonic.decode() != row['mnemonic']
                or image.code(x, s.size).startswith(b'\xff\x25')):
            rejected.add('unlisted-or-invalid-word')
        elif row['status'] == 'known':
            if s.owner == x and nonthunk(x, sites, entries, spans):
                peers.append(x)
            else:
                rejected.add('historical-peer-lost')
        elif row['status'] != 'anchored' or x % 16 or image.code(x, 1) in (b'\x00', b'\xcc') or s.boundary != row['boundary']:
            rejected.add('unlisted-or-invalid-word')
        elif looks_like_text(x):
            rejected.add('printable-nonpeer')
        elif s.owner is not None and (s.owner != x or not nonthunk(x, sites, entries, spans)):
            rejected.add('occupied-interior-or-thunk')
        if c != lo and c in refs:
            rejected.add('interior-reference')
    if not all(peer_count(peers, int(r['known']), int(r['distinct'])) for r in group):
        rejected.add('peer-set')
    # Derive actual strong stores from the current listing, not a count of W13 rows.
    for a in refs.get(lo, ()):
        s = sites[a]
        match = typed_store(image.code(a, s.size), lo, typed[a])
        if (s.mnemonic, s.kind, s.target, s.reason) != (b'MOV', b'native', b'', b'') or not match or not nonthunk(a, sites, entries, spans):
            rejected.add('weak-indexed-or-unowned-reference')
            continue
        stores.append((a, s.owner, *match))
    expected = {(int(r['source'], 16), int(r['owner'], 16), r['destination']) for r in historical_stores if r['rank'] in ('0', '1')}
    if expected != {(a, owner, f'{reg}{d:+#x}') for a, owner, reg, d in stores}:
        rejected.add('installer-drift')
    if left or right:
        reason = 'text-' + ('both' if left and right else 'left' if left else 'right')
    elif 'unlisted-or-invalid-word' in rejected:
        reason = 'unlisted-or-invalid-word'
    else:
        reason = ','.join(sorted(rejected))
    return reason, stores, peers


def encode(header, rows):
    return ('\t'.join(header.split()) + '\n' + ''.join('\t'.join(r) + '\n' for r in rows)).encode('ascii')


def audit(directory, digest, manifest, emit):
    index = json.loads(pinned(SEALED / 'INDEX.json', PINS['index']))
    image = Image(pinned(PE, PINS['pe']))
    mapping(image, directory, index)
    conf, candidates, runs, groups, stores = history(image)
    require(index['integrity']['generated/sites.tsv'] == PINS['sites'] and index['input_sha256'] == PINS['pe'], 'W23 index mismatch')
    entries, spans = owners(directory)
    cells = {c for lo, hi in runs.items() for c in range(lo, hi, 4)}
    wanted = {image.word(c) for c in cells}
    for lo in runs:
        for r in stores[lo]:
            wanted.add(int(r['source'], 16))
            if r['owner']:
                wanted.add(int(r['owner'], 16))
    sites, refs, bodies = listing(directory, digest, image, wanted, cells, manifest)
    if manifest and digest != PINS['sites']:
        require(bodies == listing(SEALED / 'generated', PINS['sites'], image, set(), set(), manifest)[2], 'proposed body differs from W23')
    pcs = {a for lo in runs for a in refs.get(lo, ())}
    require(pcs <= sites.keys(), 'unreviewed literal to a selected table')
    typed = graphs(sites, pcs)
    anchors, holds, witnesses, tables = {}, {}, [], []
    results, majority = {}, set()
    for lo, hi in sorted(runs.items()):
        reason, strong, peers = classify(lo, hi, groups[lo], stores[lo], (image, sites, entries, spans, refs, typed))
        results[lo] = reason, strong
        if strict_majorities(peers, [image.word(c) for c in range(lo, hi, 4)]):
            majority.add(lo)
        tables.append((hex(lo), hex(hi), hex(image.word(lo-4)), hex(image.word(hi)), str(len(strong)), str(len(peers)),
                       str(len(set(peers))), str(int(lo in majority)), reason or 'corroborated', ','.join(map(hex, peers))))
        for a, owner, reg, d in strong:
            witnesses.append((hex(lo), hex(a), hex(owner), reg, hex(d), image.code(a, sites[a].size).hex()))
    for e, (c, lo, hi) in sorted(candidates.items()):
        reason, strong = results[lo]
        row = conf[e]
        offset_votes = [votes(strong, d) for a, o, _, d in strong if (hex(a), hex(o)) == (row['source'], row['owner'])]
        if reason:
            holds[e] = reason
        elif offset_votes != [int(row['max_same_offset_owners'])] or offset_votes[0] < 2:
            holds[e] = 'insufficient-selected-offset-votes'
        elif e not in sites or sites[e].owner is not None or e in entries:
            holds[e] = 'not-currently-vacant'
        else:
            anchors[e] = (c, lo, hi)
    supported = {e: t for e, t in anchors.items() if t[1] in majority}
    subset(manifest, supported)
    data = encode('entry cell run_start run_end', (map(hex, (e, *v)) for e, v in anchors.items()))
    if emit:
        (OUT / 'anchors.tsv').write_bytes(data)
        (OUT / 'holds.tsv').write_bytes(encode('entry reason', ((hex(e), why) for e, why in holds.items())))
        (OUT / 'tables.tsv').write_bytes(encode('run_start run_end left_word right_word stores known distinct strict_majorities result historical_peer_values', tables))
        (OUT / 'stores.tsv').write_bytes(encode('run_start pc owner register offset bytes', witnesses))
    eligible = {lo for _, lo, _ in anchors.values()}
    return dict(authorization='none', candidates=len(candidates), tables=len(runs), typed_stores=len(witnesses),
                anchors=len(anchors), majorities=len(supported), bases=len(eligible), accepted_stores=sum(len(results[lo][1]) for lo in eligible),
                holds=Counter(holds.values()), proposal_rows=len(manifest), proposal_sites=len(bodies),
                anchors_sha256=sha256(data).hexdigest(), sites_sha256=digest, layout_sha256=PINS['layout'])


def main():
    parser = argparse.ArgumentParser(description=__doc__, allow_abbrev=False)
    parser.add_argument('--baseline', type=Path)
    parser.add_argument('--baseline-sha')
    parser.add_argument('--proposed', type=Path)
    parser.add_argument('--proposal-sha256')
    parser.add_argument('--emit', action='store_true', help='write sealed W23 TSVs alongside script')
    args = parser.parse_args()
    require((args.proposed is None) == (args.proposal_sha256 is None), 'proposal and pin must be paired')
    require((args.baseline is None) == (args.baseline_sha is None), 'baseline and pin must be paired')
    require(not args.emit or not (args.baseline or args.proposed), 'emit only with sealed default inputs')
    manifest = proposed(args.proposed.read_bytes(), args.proposal_sha256) if args.proposed else {}
    result = audit(args.baseline or SEALED / 'generated', PINS['sites'] if args.baseline is None else args.baseline_sha, manifest, args.emit)
    result['proposal_sha256'] = args.proposal_sha256
    print(json.dumps(result, sort_keys=True))


if __name__ == '__main__':
    try:
        main()
    except (ValueError, OSError) as ex:
        raise SystemExit(f'REFUSED: {ex}')
