"""Static original-listing evidence for named, unowned W48 intervals. Stdlib only."""
import argparse
from bisect import bisect_left
from collections import Counter
import csv
import gzip
from hashlib import sha256
import io
import json
from pathlib import Path
import struct


BASELINE = '60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290'
TARGETS = 'c2f91bae144c7dadcb1be139e04ba29f6adb925862e2a506d110d724785af70a'
TRIAL = 'a21f8dc4bcfa0a484965e68a252fc8d9b49373e3744a55bc30691695117405c7'
PACKETS = '72e30269c57600b33b90ecb6d15264a8b9fad6165614a80f9869ec95fc06d5dd'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX = 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'
TAPE = 'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a'
WIDTHS = 'dad95aeb16bec34ec919b5b23b73a62ea5be541dd79b3cf023ffd3239ba4ac6f'
W6 = 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3'
W42 = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
W45 = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
SITES = '50afa59df0828cb3e28829b9f4a0720a8f43682e48beec0584f023c84229320d'
STEM = 'sho.text.jsonl.gz'
KINDS = ('native', 'branch', 'ret', 'stop')
HEADER = 'entry\tranges\trows\tbytes\tops\tnative\tbranch\tret\tstops\n'


def need(ok, what):
    if not ok:
        raise ValueError(what)


def digest(raw):
    return sha256(raw).hexdigest()


def pin(path, expected):
    raw = path.read_bytes()
    need(digest(raw) == expected, f'pin: {path}')
    return raw


def check_file(path, expected):
    with path.open('rb') as src:
        h = sha256()
        for block in iter(lambda: src.read(1 << 20), b''):
            h.update(block)
        need(h.hexdigest() == expected, f'file: {path}')


def table(raw):
    return csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')


def compact(value):
    return (json.dumps(value, separators=(',', ':')) + '\n').encode('ascii')


def pe_text(raw):
    need(raw[:2] == b'MZ', 'DOS header')
    pe, = struct.unpack_from('<I', raw, 60)
    magic, machine, sections, size = struct.unpack_from('<4sHH12xH', raw, pe)
    opt = pe + 24
    fmt, base = struct.unpack_from('<H26xI', raw, opt)
    need((magic, machine, fmt) == (b'PE\0\0', 0x14c, 0x10b), 'PE32')
    text = []
    for i in range(sections):
        name, length, rva, nraw, ptr = struct.unpack_from('<8sIIII', raw, opt + size + 40*i)
        if name.rstrip(b'\0') == b'.text':
            need(0 < length <= nraw and ptr + nraw <= len(raw), 'unbacked text')
            text.append((base + rva, base + rva + length, ptr))
    need(len(text) == 1, 'unique text')
    return text[0]


def geometry(ranges, entries, bounds):
    need(set(ranges) == {hex(x) for x in entries}, 'target set')
    parts = []
    for key, spans in ranges.items():
        entry = int(key, 16)
        last = None
        for i, (lo, hi) in enumerate(spans):
            need(type(lo) is int and type(hi) is int and bounds[0] <= lo < hi <= bounds[1], 'text bounds')
            need(last is None or last < lo, 'noncanonical fragments')
            last = hi
            parts.append((lo, hi, entry, i))
        need(any(lo <= entry < hi for lo, hi in spans), 'entry outside fragments')
    parts.sort()
    need(all(x[1] <= y[0] for x, y in zip(parts, parts[1:])), 'shared bytes')
    return parts


def no_owners(data, parts):
    starts = [lo for lo, *_ in parts]
    functions = ranges = 0
    for r in table(data):
        functions += 1
        for item in r['inclusive_ranges'].split(';'):
            lo, end = (int(x, 16) for x in item.split('-'))
            ranges += 1
            idx = bisect_left(starts, end + 1) - 1
            need(lo <= end and (idx < 0 or parts[idx][1] <= lo), 'function intersection')
    return dict(functions=functions, ranges=ranges, intersections=0)


def scan(data, widths, base, selected, parts, cursor, found):
    # Local width cursor starts from the band's indexed offset, not from packet data.
    offset = count = size = 0
    last = base
    for line in io.BytesIO(data):
        prefix, length, _ = line.split(b',', 2)
        pc, n = int(prefix[1:]), int(length)
        need(last <= pc < base + 65536 and n > 0, 'original row order')
        last = pc + n
        count += 1
        size += n
        num = line.count(b'["LOAD",') + line.count(b'["STORE",')
        if cursor < len(parts):
            lo, hi, entry, index = parts[cursor]
            if last > lo:
                need(pc == selected and last <= hi, 'original row cut or hole')
                found[pc] = (entry, index, line, widths[offset:offset+num])
                if last == hi:
                    cursor += 1
                    selected = parts[cursor][0] if cursor < len(parts) else None
                else:
                    selected = last
        offset += num
    need(offset == len(widths), 'selector accounting')
    return selected, cursor, count, size


def original(w6, w42, parts):
    a, b = w6/'indexed', w42/'indexed'
    idx = json.loads(pin(a/'index.json', INDEX))
    artifacts = idx['artifacts']
    need(idx['sha256'] == IMAGE and artifacts[STEM] == TAPE and artifacts[STEM+'.widths'] == WIDTHS, 'original image link')
    check_file(b/'index.json', INDEX)
    for suffix in ('', '.tsv', '.widths'):
        check_file(b/(STEM+suffix), artifacts[STEM+suffix])
    tape = pin(a/STEM, TAPE)
    widths = pin(a/(STEM+'.widths'), WIDTHS)
    bands = pin(a/(STEM+'.tsv'), artifacts[STEM+'.tsv'])
    found, visited = {}, []
    pos = offset = cursor = rows = size = 0
    selected = parts[0][0]
    for block in table(bands):
        key = block['band_va']
        base = int(key, 16)
        end = pos + int(block['compressed_bytes'])
        limit = offset + int(block['widths_bytes'])
        need((pos, offset) == (int(block['file_offset']), int(block['widths_offset'])), 'tape index gap')
        member = memoryview(tape)[pos:end]
        need(digest(member) == idx['bands'][key], 'compressed member digest')
        selected, cursor, n, length = scan(gzip.decompress(member), widths[offset:limit], base, selected, parts, cursor, found)
        need((n, length) == (int(block['instructions']), int(block['decoded_bytes'])), 'original band totals')
        visited.append(key)
        rows += n
        size += length
        pos, offset = end, limit
    need(visited == sorted(idx['bands']) and (pos, offset) == (len(tape), len(widths)), 'incomplete band coverage')
    need((rows, size) == (idx['export']['instructions'], idx['export']['decoded_bytes']), 'original corpus')
    need(cursor == len(parts), 'incomplete fragment coverage')
    return found, dict(bands=len(visited), rows=rows, bytes=size, selectors=offset, selected_bands=len({pc >> 16 for pc in found}))


def correlate(found, packets, image, text, entries):
    need(entries <= found.keys(), 'entry is not an original row')
    records = {}
    observed = sha256()
    for pc, (entry, index, line, widths) in found.items():
        row = json.loads(line)
        va, length, form, ops = row
        need(va == pc and line == compact(row), 'original serialization')
        selectors = [inputs[0] for name, _, inputs in ops if name in ('LOAD', 'STORE')]
        need(len(selectors) == len(widths) and all(s == ['space','ram',0] for s in selectors), 'selector correspondence')
        need(all(0 < width <= 8 for width in widths), 'selector width')
        pos = text[2] + pc - text[0]
        raw = image[pos:pos+length]
        need(text[0] <= pc < pc + length <= text[1] and len(raw) == length, 'PE row span')
        # Rebuild the *entire* signed stream from independent original artifacts.
        expected = compact([row, widths.hex(), raw.hex()])
        need(packets.readline() == expected, f'packet mismatch {pc:#x}')
        observed.update(expected)
        records[pc] = (entry, index, form, length, len(ops), line, widths, raw)
    need(not packets.read(1), 'excess packet')
    return records, observed.hexdigest()


def active(review, files, records, entries):
    sites = {}
    h = sha256(b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n')
    for name in sorted(f for f in files if f.startswith('bands/')):
        stream = io.BytesIO(pin(review/name, files[name]))
        need(stream.readline() == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\tline\n', 'band schema')
        for line in stream:
            fields, source = line.rsplit(b'\t', 1)
            h.update(fields)
            h.update(b'\n')
            pc = int(fields.partition(b'\t')[0], 16)
            if pc not in records:
                continue
            va, size, ops, owner, form, kind, target, reason = fields.decode('ascii').split('\t')
            entry, _, mnem, length, count, *_ = records[pc]
            need(pc not in sites and va == hex(pc) and (size, ops, owner, form) == (str(length), str(count), '', mnem), 'active record mismatch')
            need(kind in KINDS and bool(reason) == (kind == 'stop'), 'unexpected active kind')
            need(form != 'CALL' or kind == 'stop', 'enabled call')
            need(pc != entry or source == (entries[pc]+'\n').encode('ascii'), 'target source coordinate')
            sites[pc] = kind, reason, target
    need(h.hexdigest() == SITES and sites.keys() == records.keys(), 'active W45 projection')
    return sites


def row_text(fields):
    return '\t'.join(map(str, fields)) + '\n'


def segment_stats(group, sites, streams):
    counts = Counter()
    ops = 0
    local = [sha256(), sha256(), sha256()]
    for pc, record in group:
        ops += record[4]
        counts[sites[pc][0]] += 1
        for i, data in enumerate(record[5:]):
            local[i].update(data)
            streams[i].update(data)
    return counts, ops, [h.hexdigest() for h in local]


def derive(ranges, records, sites):
    grouped = {}
    for pc, record in records.items():
        grouped.setdefault(record[:2], []).append((pc, record))
    rows, fragments, exceptional = [HEADER], [], []
    fragments.append('entry\tpart\tstart\tend_exclusive\trows\tbytes\tops\tnative\tbranch\tret\tstops\tir_sha256\twidths_sha256\tpe_sha256\n')
    # Hash in physical order regardless of the entry point's relation to the first byte.
    streams = [sha256(), sha256(), sha256()]
    totals = {}
    for lo, hi, key, i in sorted((lo, hi, k, i) for k, parts in ranges.items() for i, (lo, hi) in enumerate(parts)):
        group = grouped[int(key, 16), i]
        counts, ops, hashes = segment_stats(group, sites, streams)
        metric = Counter(rows=len(group), bytes=hi-lo, ops=ops, **counts)
        totals.setdefault(key, Counter()).update(metric)
        fragments.append(row_text((key, i, hex(lo), hex(hi), len(group), hi-lo, ops, *(counts[k] for k in KINDS), *hashes)))
    for key in sorted(ranges, key=lambda x: int(x, 16)):
        parts = ranges[key]
        spans = ';'.join(f'{lo:08x}-{hi-1:08x}' for lo, hi in parts)
        r = totals[key]
        result = (key, spans, *(r[k] for k in ('rows', 'bytes', 'ops', *KINDS)))
        rows.append(row_text(result))
        if len(parts) > 1 or int(key, 16) != parts[0][0]:
            exceptional.append(result)
    return ''.join(rows).encode('ascii'), ''.join(fragments).encode('ascii'), exceptional, dict(zip(('ir', 'widths', 'pe'), [h.hexdigest() for h in streams]))


def project_delta(before, after, output):
    files = after['files']
    need(files.keys() == before['files'].keys() | {'orphans.tsv','contacts.tsv'}, 'post file set')
    expected = dict(before['files'], **{'query.py':files['query.py'], 'contacts.tsv':files['contacts.tsv'], 'orphans.tsv':digest(output)})
    need(after == dict(before, files=expected), 'post catalog delta')


def controls():
    passed = []
    def reject(label, fn, *args):
        try:
            fn(*args)
        except ValueError as exc:
            need(label == str(exc), f'unexpected control result: {exc}')
            passed.append(label)
        else:
            raise ValueError(f'missed control: {label}')
    bounds = (8, 16, 0)
    parts = geometry({'0xa':[[8,11],[13,15]]}, {10}, bounds)
    reject('shared bytes', geometry, {'0x9':[[8,11]], '0xa':[[10,14]]}, {9,10}, bounds)
    reject('noncanonical fragments', geometry, {'0x9':[[8,10],[10,12]]}, {9}, bounds)
    reject('entry outside fragments', geometry, {'0xc':[[8,11],[13,15]]}, {12}, bounds)
    reject('text bounds', geometry, {'0x9':[[7,10]]}, {9}, bounds)
    reject('target set', geometry, {'0x9':[[8,10]]}, {10}, bounds)
    reject('function intersection', no_owners, b'inclusive_ranges\n0000000c-0000000d\n', parts)
    # Abstract fixture IDs, selector markers and arbitrary bytes, never instructions.
    data = [([8,2,'A',[]], '', '6162'), ([10,1,'B',[]], '', '63'), ([13,2,'C',[]], '', '6667')]
    lines = b''.join(compact(row) for row, _, _ in data)
    packets = b''.join(map(compact, data))
    original_rows = {}
    endpoint = scan(lines, b'', 0, 8, parts, 0, original_rows)
    need(endpoint == (None, 2, 3, 5), 'positive split control')
    reject('original row cut or hole', scan, lines, b'', 0, 8, [(8,9,8,0)], 0, {})
    reject('original row order', scan, lines + lines, b'', 0, 8, parts, 0, {})
    reject('selector accounting', scan, lines, b'\x04', 0, 8, parts, 0, {})
    def check(raw, image=b'abcdefgh', entry=10):
        return correlate(original_rows, io.BytesIO(raw), image, bounds, {entry})
    rec, _ = check(packets)
    reject('entry is not an original row', check, packets, b'abcdefgh', 9)
    reject('packet mismatch 0x8', check, packets, b'Abcdefgh')
    reject('packet mismatch 0xa', check, packets.replace(b'"B"', b'"D"'))
    reject('packet mismatch 0xd', check, packets.replace(b'"6667"', b'"6667" ').rstrip())
    reject('packet mismatch 0x8', check, packets.replace(b'""', b'"04"', 1))
    reject('excess packet', check, packets + packets)
    result, *_ = derive({'0xa':[[8,11],[13,15]]}, rec, {8:('native','',''), 10:('ret','',''), 13:('stop','X','')})
    need(result.decode('ascii') == HEADER + '0xa\t00000008-0000000a;0000000d-0000000e\t3\t5\t0\t1\t0\t1\t1\n', 'positive reverse serialization')
    before = {'files':{'query.py':'old','a':'x'}, 'runtime_authority':False}
    after = dict(before, files={'query.py':'new','a':'x','contacts.tsv':'c','orphans.tsv':digest(result)})
    project_delta(before, after, result)
    reject('post file set', project_delta, before, before, result)
    reject('post catalog delta', project_delta, before, after, result.replace(b';',b','))
    reject('post catalog delta', project_delta, before, dict(after,runtime_authority=True), result)
    return passed


def run(args):
    need((args.baseline_sha, args.trial_sha) == (BASELINE, TRIAL), 'untrusted inputs')
    root = args.root
    runs = root/'runs'
    w6 = runs/'sho-init-913311e/export'
    w42 = runs/'sho-gap-methods-913311e/export'
    w45 = runs/'sho-machine-fields-913311e'
    review = args.baseline/'review'
    before = json.loads(pin(review/'catalog.json', BASELINE))
    files = before['files']
    need(before['runtime_authority'] is False and before['observed_gameplay'] is False and before['linked_index'] == W45, 'baseline authority')
    check_file(w45/'INDEX.json', W45)
    check_file(w45/'generated/sites.tsv', SITES)
    need(files['targets.tsv'] == TARGETS, 'baseline target link')
    entries = {}
    for r in table(pin(review/'targets.tsv', TARGETS)):
        if r['status'] == 'unowned':
            pc = int(r['target'], 16)
            need(pc not in entries and not r['owner'] and r['active'] and not any(r[x] for x in ('methods','helpers','mixed')), 'unowned target')
            entries[pc] = r['active']
    meta = json.loads(pin(args.trial/'index.json', TRIAL))
    need(meta['schema'] == 1 and meta['authorized'] is False and meta['read_only'] is True and meta['held'] == {}, 'trial authority')
    need((meta['image'],meta['catalog'],meta['targets'],meta['packets']) == (IMAGE,BASELINE,TARGETS,PACKETS), 'trial links')
    image = pin(root/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    text = pe_text(image)
    parts = geometry(meta['ranges'], entries, text)
    owners = {}
    for label, path, expected in [('W6',w6,W6),('W42',w42,W42)]:
        owners[label] = no_owners(pin(path/'functions.tsv', expected), parts)
    w47 = pin(review/'functions.tsv', files['functions.tsv'])
    h = sha256()
    for line in io.BytesIO(w47):
        h.update(line.rsplit(b'\t', 3)[0] + b'\n')
    need(h.hexdigest() == W42, 'W47 owner map projection')
    found, corpus = original(w6, w42, parts)
    records, packet_sha = correlate(found, io.BytesIO(pin(args.trial/'packets.jsonl', PACKETS)), image, text, entries.keys())
    need(len(records) == meta['rows'] and packet_sha == PACKETS, 'signed regeneration')
    sites = active(review, files, records, entries)
    output, fragments, exceptional, subsets = derive(meta['ranges'], records, sites)
    if args.post:
        folder = args.post/'review'
        after = json.loads(pin(folder/'catalog.json', args.post_sha))
        project_delta(before, after, output)
        need((folder/'orphans.tsv').read_bytes() == output, 'post orphans bytes')
        for key in ('targets.tsv','functions.tsv',*(name for name in files if name.startswith('bands/'))):
            check_file(folder/key, files[key])
    evidence = dict(corpus=corpus, owner_maps=owners, text=[hex(v) for v in text], entries=len(entries), fragments=len(parts), rows=len(records),
                    bytes=sum(r[3] for r in records.values()), ops=sum(r[4] for r in records.values()),
                    selectors=Counter(w for r in records.values() for w in r[6]), kinds=Counter(k for k,_,_ in sites.values()),
                    stops=Counter(f'{records[p][2]}:{reason}' for p,(kind,reason,_) in sites.items() if kind=='stop'),
                    exceptional=exceptional, subset_sha256=subsets, regenerated_packets_sha256=packet_sha,
                    fragments_sha256=digest(fragments), orphans_sha256=digest(output), orphans_bytes=len(output),
                    post_sha256=args.post_sha, controls_rejected=controls(), inspection_only=True)
    report = (json.dumps(evidence, sort_keys=True, indent=2)+'\n').encode('ascii')
    if args.emit:
        path = Path(__file__).resolve().parent
        for name, raw in [('proof.json', report), ('orphans.tsv', output), ('fragments.tsv', fragments)]:
            (path/name).write_bytes(raw)
    print(report.decode('ascii'), end='')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    for field in ('root','baseline','trial','post'):
        parser.add_argument('--'+field, type=Path, required=field != 'post')
        if field != 'root':
            parser.add_argument('--'+field+'-sha', required=field != 'post')
    parser.add_argument('--emit', action='store_true', help='write reproducible evidence beside this verifier')
    opts = parser.parse_args()
    if bool(opts.post) != bool(opts.post_sha) or (opts.post and opts.emit):
        parser.error('supply --post and --post-sha together, without --emit')
    run(opts)
