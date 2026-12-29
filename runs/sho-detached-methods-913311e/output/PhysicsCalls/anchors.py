"""Pinned W43 static packet joins. No discovery by byte search, disassembly or execution."""
import argparse
import bisect
import csv
import hashlib
import io
import json
from collections import defaultdict
from pathlib import Path
from struct import unpack_from, pack

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
BASE = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
INDEX = '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
ROSTER = 'd6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
PROPOSED = '70b600111846cff7e3b1849e49d911413c8178750607f093513853b24e471b38'
FOCUS = (0x4314e8, 0x431810)
SITES = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
W42 = Path('runs/sho-gap-methods-913311e/generated')
W43 = Path('runs/sho-detached-methods-913311e')


def require(ok, label):
    if not ok:
        raise ValueError(label)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def pinned(path, digest):
    data = path.read_bytes()
    require(sha(data) == digest, str(path))
    return data


def table(path, digest):
    return csv.DictReader(io.StringIO(pinned(path, digest).decode('ascii')), delimiter='\t')


def write(path, header, rows):
    text = io.StringIO()
    out = csv.writer(text, delimiter='\t', lineterminator='\n')
    out.writerow(header.split())
    out.writerows(rows)
    data = text.getvalue().encode('ascii')
    path.write_bytes(data)
    print(path.name, data.count(b'\n') - 1, sha(data))


def project(image):
    pe, = unpack_from('<I', image, 60)
    count, = unpack_from('<H', image, pe+6)
    size, = unpack_from('<H', image, pe+20)
    base, = unpack_from('<I', image, pe+52)
    sections = []
    for i in range(count):
        length, rva, disk_size, disk = unpack_from('<IIII', image, pe+24+size+40*i+8)
        lo = base+rva
        sections.append((lo, lo+min(length, disk_size), disk-lo))

    def original(va, n):
        offset, = (va+d for a, b, d in sections if a <= va < va+n <= b)
        return image[offset:offset+n]
    return original


def literal(pc, size, ops, raw):
    # Only a terminal typed CALL destination is provenance. Check the already
    # declared address against the signed packet's bytes, never infer from bytes.
    require(sum(op[0] in {'CALL','CALLIND'} for op in ops) == 1, 'ambiguous transfer')
    if ops[-1][0] == 'CALLIND':
        require(not raw.startswith(b'\xe8'), 'direct/indirect mismatch')
        return None
    require(size == len(raw) == 5 and ops[-1][:2] == ['CALL', None], 'direct form')
    arg, = ops[-1][2]
    require(len(arg) == 3 and arg[0] == 'ram' and type(arg[1]) is int and arg[2] == 4, 'literal ram')
    target = arg[1]
    require(0 <= target < 2**32 and raw == b'\xe8' + pack('<I', (target-pc-size) % 2**32), 'literal mismatch')
    return target


def partition(edges, gap):
    a, b = gap
    cells = defaultdict(set)
    seen = set()
    for target, pc in edges:
        require(a <= target < b and pc not in seen, 'non-gap target or repeated origin')
        seen.add(pc)
        cells[target].add(pc)
    entries = sorted(cells)
    return [(hex(t), hex(limit), hex(a), hex(b), ','.join(map(hex, sorted(cells[t]))))
            for t, limit in zip(entries, entries[1:]+[b])]


def controls():
    direct = [['CALL', None, [['ram', 9, 4]]]]
    raw = b'\xe8\x03\0\0\0'
    require(literal(1, 5, direct, raw) == 9, 'positive')
    require(literal(1, 2, [['CALLIND', None, [['register', 9, 4]]]], b'\xff\xd0') is None, 'indirect')
    require(partition([(8, 4), (5, 10), (5, 2)], (5, 9)) == [
        ('0x5','0x8','0x5','0x9','0x2,0xa'), ('0x8','0x9','0x5','0x9','0x4')], 'sorting')
    for invalid in [lambda: literal(1, 5, direct, raw[:-1]+b'\x01'),
                    lambda: literal(1, 5, direct, b'\xe9'+raw[1:]),
                    lambda: literal(1, 5, [['CALL', None, [['const', 9, 4]]]], raw),
                    lambda: partition([(9, 4)], (5, 9)),
                    lambda: partition([(8, 3), (7, 3)], (5, 9))]:
        try:
            invalid()
        except ValueError:
            continue
        raise ValueError('negative control accepted')
    print('synthetic controls: 3 positive/exclusion, 5 rejected')


def check_post(path, index_sha, trial, manifest, calls, missing):
    meta = json.loads((path/'manifest.json').read_bytes())
    require(meta['linked'] is False and meta['runtime_authority'] is False and meta['scope'] == 'detached-source-only', 'review scope')
    require(meta['predecessor_index'] == index_sha and meta['roster'] == ROSTER and meta['trial'] == trial['packets'] and meta['owners'] == manifest['inputs']['functions'], 'review identities')
    files = meta['files']
    places = {int(r['pc'],16):r for r in table(path/'locations.tsv', files['locations.tsv'])}
    sites = {int(r['va'],16):r for r in table(path/'sites.tsv', files['sites.tsv'])}
    source = pinned(path/'review.cpp', files['review.cpp']).splitlines()
    require(len(places) == len(sites) == 3318 and places.keys() == sites.keys() and missing.isdisjoint(places), 'review geometry')
    require({pc for pc,s in sites.items() if s['mnemonic'] == 'CALL'} == calls.keys(), 'review call census')
    for pc,(e,n,target) in calls.items():
        s, loc = sites[pc], places[pc]
        line = int(loc['line'])
        require(0 < line <= len(source) and source[line-1].strip() == f'case {hex(pc)}:'.encode() and int(loc['entry'],16) == e, 'case provenance')
        require(not s['owner'] and s['kind'] == 'stop' and s['reason'] and int(s['size']) == n, 'CALL not stopped')
        if target in missing:
            require(s['reason'] == 'call-unresolved-entry', 'gap contact disposition')
    print('review stop cases',len(calls),'absent targets',len(missing))


def audit(args, out):
    root = args.root.resolve()
    gen = (root/args.baseline).resolve()
    run = gen.parent
    require(gen == (root/W42).resolve() and (root/args.roster).resolve() == (root/W43/'inspection.tsv').resolve(), 'paths')
    require((args.baseline_sha,args.baseline_catalog_sha,args.roster_sha) == (SITES,BASE,ROSTER), 'pins')
    if args.component_only:
        require(not args.post and not args.baseline_index_sha, 'not an INDEX receipt')
        print('component-only; no INDEX receipt')
    else:
        index = json.loads(pinned(run/'INDEX.json', args.baseline_index_sha))
        require(index['input_sha256'] == IMAGE and index['live_clearance'] is False, 'baseline identity')
        require(index['integrity']['generated/sites.tsv'] == SITES and index['integrity']['generated/generated.json'] == BASE, 'baseline seals')
        print('baseline index',args.baseline_index_sha)
    manifest = json.loads(pinned(gen/'generated.json', BASE))
    trial = json.loads(pinned(run/'trial/index.json', INDEX))
    require(trial['image'] == manifest['inputs']['client'] == IMAGE and trial['authorized'] is False, 'image/authority')
    original = project(pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE))
    roster = {int(r['entry'],16):r['ranges'] for r in table(root/args.roster, ROSTER)}
    issued = {int(r['entry'],16) for r in table(run/'proposed.tsv', PROPOSED)}
    complete = {int(k,16) for k,b in trial['bodies'].items() if b['complete'] and b['contained']}
    require(set(roster) == complete-issued and not issued.intersection(roster), 'scope')
    seeds = {int(r['entry'],16):r['cells'] for r in table(run/'seeds.tsv', trial['seeds'])}
    labels = defaultdict(list)
    physics = {}
    for r in table(root/'runs/sho-source-labels-913311e/labels.tsv', LABELS):
        e = int(r['target'],16)
        if e not in roster:
            continue
        labels[e].append(f"{r['scope']}.{r['name']}:{r['role']}")
        if r['scope'] == 'Physics' and r['role'] == 'method':
            cell = int(r['witness'],16)+4
            require(hex(cell) == seeds[e] and original(cell,4) == pack('<I', e), 'witness')
            physics[e] = (r['line'], r['witness'], hex(cell))
    require(len(physics) == 5 and set(labels) == set(roster), 'label coverage')
    gaps = {(int(r['start'],16), int(r['end_exclusive'],16)):r['sha256'] for r in table(gen/'gaps.tsv', manifest['files']['gaps.tsv'])}
    bounds = sorted(gaps)
    require(all(l[1] <= r[0] for l,r in zip(bounds, bounds[1:])), 'gap overlap')
    def gap_at(t):
        i = bisect.bisect_right(bounds, (t, 2**32))-1
        if i >= 0 and t < bounds[i][1]:
            return bounds[i]
        return None
    entries = set()
    for r in table(run/'export/functions.tsv', manifest['inputs']['functions']):
        entries.add(int(r['entry_va'],16))
        for span in r['inclusive_ranges'].split(';'):
            a,b = (int(x,16) for x in span.split('-'))
            require(b < FOCUS[0] or a >= FOCUS[1], 'export intersection')
    require(not entries.intersection(roster), 'exported origin')
    calls = {}
    primary, secondary, contacts, pushes = [], defaultdict(list), [], []
    rows = defaultdict(list)
    direct = indirect = 0
    packets = pinned(run/'trial/packets.jsonl', trial['packets'])
    for line, text in enumerate(packets.splitlines(), 1):
        entry, (pc,n,m,ops), sel, h = json.loads(text)
        if entry in roster:
            if m == 'CALL':
                require(sel == '08', 'call selector')
            rows[entry].append((pc,n,line,m,ops,h))
    require(rows.keys() == roster.keys(), 'entry coverage')
    for e, ranges in sorted(roster.items()):
        spans = trial['bodies'][hex(e)]['ranges']
        require(';'.join(f'{a:08x}-{b-1:08x}' for a,b in spans) == ranges, 'ranges')
        it = iter(sorted(rows[e]))
        names = ','.join(labels[e])
        for a,b in spans:
            interval = []
            cursor = a
            while cursor < b:
                pc,n,line,m,ops,h = next(it)
                require(pc == cursor and n > 0 and original(pc,n).hex() == h, 'packet geometry/image')
                cursor += n
                if m == 'PUSH' and e in physics:
                    interval.append(hex(pc))
                    inputs = ops[0][2]
                    imm = tag = ''
                    if ops[0][0] == 'COPY' and len(inputs) == 1 and inputs[0][0] == 'const':
                        value = inputs[0][1]
                        imm = hex(value)
                        name = names.split('.',1)[1].split(':')[0]
                        needle = name.encode('ascii') + b'\0'
                        if value >= 0x400000 and original(value,len(needle)) == needle:
                            tag = name
                    pushes.append((names,hex(e),line,hex(pc),n,h,imm,tag,json.dumps(inputs, separators=(',',':'))))
                if m != 'CALL':
                    continue
                target = literal(pc,n,ops,bytes.fromhex(h))
                require(pc not in calls, 'duplicate CALL')
                calls[pc] = (e,n,target)
                if target is None:
                    indirect += 1
                    interval.clear()
                    continue
                direct += 1
                gap = gap_at(target)
                if gap:
                    require(target not in entries and target not in seeds, 'already anchored')
                    if e in physics:
                        require(gap == FOCUS, 'different Physics gap')
                        primary.append((target,pc))
                    else:
                        require(gap != FOCUS, 'new focus origin')
                        secondary[target].append((hex(e),names,line,hex(pc),n,h))
                if e in physics:
                    require(gap or target in entries, 'unclassified contact')
                    contacts.append((names,hex(e),*physics[e],line,hex(pc),n,h,hex(target), 'gap' if gap else 'export', ','.join(interval)))
                interval.clear()
            require(cursor == b, 'span end')
        require(next(it,None) is None, 'extra row')
    targets = {t for _,_,t in calls.values() if t is not None}
    missing = set(secondary) | {t for t,_ in primary}
    require(all(not any(a <= t < b for t in missing) for body in trial['bodies'].values() for a,b in body['ranges']), 'prior trial body')
    require(manifest['files']['sites.tsv'] == SITES, 'site seal')
    wanted = {hex(t).encode('ascii') for t in targets | set(roster)}
    published = set()
    digest = hashlib.sha256()
    with (gen/'sites.tsv').open('rb') as stream:
        for line in stream:
            digest.update(line)
            key = line.partition(b'\t')[0]
            if key in wanted:
                published.add(int(key,16))
    require(digest.hexdigest() == SITES and published == targets-missing and published.isdisjoint(roster), 'published sites')
    if args.post:
        require((root/args.post).resolve() == (root/W43/'sources').resolve(), 'post path')
        check_post(root/args.post, args.baseline_index_sha, trial, manifest, calls, missing)
    for a,b in {FOCUS, *(gap_at(t) for t in secondary)}:
        require(sha(original(a,b-a)) == gaps[a,b], 'gap image')
    rank = sorted(secondary, key=lambda t: (-len({x[0] for x in secondary[t]}),-len(secondary[t]),t))
    ranked = [(i,hex(t),*map(hex,gap_at(t)),len({x[0] for x in secondary[t]}),len(secondary[t]),*origin)
              for i,t in enumerate(rank,1) for origin in sorted(secondary[t])]
    print('scope',len(rows),'rows',sum(map(len,rows.values())),'direct',direct,'indirect',indirect,'secondary targets',len(rank))
    write(out/'seeds.tsv','entry limit gap end cells',partition(primary, FOCUS))
    write(out/'calls.tsv','label entry member_line witness cell packet_line pc size raw target status preceding_push_pcs',contacts)
    write(out/'pushes.tsv','label entry packet_line pc size raw imm exact_name first_inputs_json',pushes)
    write(out/'secondary.tsv','rank target gap end origins sites entry label packet_line pc size raw', ranked)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--root', type=Path, default=Path('.'))
    parser.add_argument('--baseline', type=Path, default=W42)
    parser.add_argument('--baseline-sha', default=SITES)
    parser.add_argument('--baseline-catalog-sha', default=BASE)
    parser.add_argument('--roster', type=Path, default=W43/'inspection.tsv')
    parser.add_argument('--roster-sha', default=ROSTER)
    parser.add_argument('--post', type=Path)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--component-only', action='store_true')
    mode.add_argument('--baseline-index-sha')
    args = parser.parse_args()
    controls()
    audit(args, Path(__file__).parent)
