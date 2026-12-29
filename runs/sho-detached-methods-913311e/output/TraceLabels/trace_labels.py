"""Independent text/metadata coordinate verification. Does not import or run the translator."""
import argparse
import bisect
import csv
import hashlib
import json
import re
import struct
from collections import Counter, defaultdict
from pathlib import Path


SITE = '771f1b074e08983ab314e5b0155e9daae42fd4fd27a9008a1f26aaca881b267b'
INDEX = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
MANIFEST = '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'
CAT = '1623e65867968c482ed990ded8114740cea097065fab0ae8fa83279a051855c7'
ROSTER = 'd6d7953a5f91c9f5e80cc80616a5b0dfa9ac5d1840dadf8848bbe21d4d531a0a'
LABEL = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
HIST = '185ca3c937f6293521ec198af12a0c037d0f008f45e6aef4518cb1950187586a'
SEEDS = '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f'
PROPOSED = '70b600111846cff7e3b1849e49d911413c8178750607f093513853b24e471b38'
TRIAL = '91634d9bc56176f075aa144647e80cca162e040d4ce44cc3210d34a16bf1ff3a'
PACKETS = '6a599ebc6b562b6c35652bf8fa9233874650b5c42b3c0dab1767cde54456f1ed'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FUN = 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142'
HELD = 0x721040
NAMES = 'source line scope name role target witness'.split()
SITES = 'va size ops owner mnemonic kind target reason'.split()
LOCS = 'entry end pc line'.split()
CASE = re.compile(rb'^case (0x[0-9a-f]+):\n', re.M)
DIGEST = lambda b: hashlib.sha256(b).hexdigest()


def need(test, message):
    if not test:
        raise ValueError(message)


def pinned(path, digest):
    data = path.read_bytes()
    need(DIGEST(data) == digest, f'wrong digest: {path}')
    return data


def table(data, fields):
    need(data.endswith(b'\n') and b'\r' not in data, 'expected ASCII LF table')
    lines = data.decode('ascii').splitlines()
    need(lines[0] == '\t'.join(fields), 'header mismatch')
    return [dict(zip(fields, line.split('\t'), strict=True)) for line in lines[1:]]


def ix(s):
    return int(s, 16)


def by_address(rows, key):
    entries = {ix(r[key]): r for r in rows}
    need(len(entries) == len(rows), f'duplicate {key}')
    return entries


def spans(data):
    rows = by_address(table(data, ['entry', 'ranges']), 'entry')
    return {e: [(ix(lo), ix(hi)+1) for lo, hi in (r.split('-') for r in row['ranges'].split(';'))] for e, row in rows.items()}


def seed_links(labels, seeds, field_word):
    links = defaultdict(list)
    for row in labels:
        e = ix(row['target'])
        if e in seeds:
            role = row['role']
            need((row['source'], role) in (('members', 'method'), ('protocols', 'protocol'), ('slots', 'slot')), 'unexpected seed table or role')
            cell = ix(row['witness']) + (4 if role == 'method' else 0)
            need(field_word(cell) == e, 'label field does not contain target')
            links[e].append(cell)
    need(set(links) == set(seeds), 'missing seed label')
    for e, r in seeds.items():
        need(sorted(links[e]) == [ix(c) for c in r['cells'].split(',')], 'seed field alias loss or substitution')
    return links


def pe_geometry(raw):
    u16 = lambda o: struct.unpack_from('<H', raw, o)[0]
    u32 = lambda o: struct.unpack_from('<I', raw, o)[0]
    p = u32(60)
    need(raw[p:p+4] == b'PE\0\0' and u16(p+24) == 0x10b, 'not PE32')
    base = u32(p+24+28)
    start = p+24+u16(p+20)
    ranges = []
    text = None
    for i in range(u16(p+6)):
        s = start+40*i
        lo, vs, file_size, file_start = base+u32(s+12), u32(s+8), u32(s+16), u32(s+20)
        ranges.append((lo, lo+min(vs, file_size), file_start))
        if raw[s:s+8].rstrip(b'\0') == b'.text':
            text = (lo, lo+vs)
    def field_word(a):
        hits = [o+a-l for l, h, o in ranges if l <= a and a+4 <= h]
        need(len(hits) == 1, 'field not uniquely file-backed')
        return u32(hits[0])
    need(text == (0x401000, 0x8a37f7), '.text geometry mismatch')
    return text, field_word


def trial_cases(raw, selected, issued, trial):
    cases, packets, selected_intervals, counts = {}, {}, defaultdict(list), Counter()
    for line in raw.splitlines():
        e, (pc, size, mnemonic, ops), _, _ = json.loads(line)
        kind = 'selected' if e in selected else 'issued' if e in issued else 'held'
        counts[kind] += 1
        need(pc not in packets, 'duplicate trial PC')
        b = trial['bodies'][hex(e)]
        packets[pc] = (e, b['ranges'][-1][1], size, len(ops), mnemonic)
        if kind == 'held':
            need(e == HELD, 'unrecognized hold')
        if kind == 'selected':
            need(pc not in cases and size > 0, 'duplicate/empty detached instruction')
            cases[pc] = packets[pc]
            selected_intervals[e].append((pc, pc+size))
    for e, want in selected.items():
        got = []
        for lo, hi in sorted(selected_intervals[e]):
            if got and got[-1][1] == lo:
                got[-1] = (got[-1][0], hi)
            else:
                got.append((lo, hi))
        need(got == want and list(map(list, want)) == trial['bodies'][hex(e)]['ranges'], f'incorrect selected coverage {e:#x}')
    need(counts == {'selected': 3318, 'issued': 408, 'held': 63}, 'trial partition')
    return dict(sorted(cases.items())), dict(sorted(packets.items()))


def marker(pc, size, ops, kind):
    return f'// guest {pc:#x} size={size} ops={ops} kind={kind}'.encode('ascii')


def source_case_lines(data, wanted, *, complete=False):
    """Physical 1-based line of the CASE, not the following guest annotation."""
    found, offset, lineno = {}, 0, 1
    wanted_text = {hex(a).encode(): a for a in wanted}
    for match in CASE.finditer(data):
        encoded = match[1]
        if encoded not in wanted_text:
            need(not complete, f'unexpected detached case {encoded!r}')
            continue
        pc = wanted_text[encoded]
        size, ops, kind = wanted[pc]
        need(data.startswith(marker(pc, size, ops, kind) + b'\n', match.end()), 'case/guest fields differ')
        need(pc not in found, 'duplicate source case')
        lineno += data.count(b'\n', offset, match.start())
        found[pc] = lineno
        offset = match.start()
    need(found.keys() == wanted.keys(), 'missing source case')
    if complete:
        need(list(found) == sorted(wanted), 'misordered detached case')
        need(len(found) == sum(l.startswith(b'case ') for l in data.splitlines()), 'noncanonical case')
        need(len(found) == sum(l.startswith(b'// guest ') for l in data.splitlines()), 'extra guest marker')
    return found


def check_detached_blocks(raw, cases):
    # Case text in comments, disabled source, kernels or an adjacent body's switch is not a coordinate.
    need(raw.isascii() and b'\r' not in raw and raw.endswith(b'\n'), 'noncanonical detached source')
    need(all(t not in raw for t in (b'/*', b'*/', b'\\\n')) and not re.search(rb'(?<![A-Za-z_0-9])(?:u8|u|U|L)?R"', raw), 'opaque or continued source line')
    header = re.compile(rb'Transfer orphan_([0-9a-f]{8})\(\[\[maybe_unused\]\] Client& m,u32 pc\) \{')
    current, first, previous, switch = None, None, None, False
    for line in raw.splitlines():
        if line.lstrip().startswith(b'#'):
            need(line.startswith(b'#include "') and line.endswith(b'"') and current is None, 'unexpected preprocessor context')
        h = header.fullmatch(line)
        if h:
            need(current is None, 'nested review scopes')
            current = int(h[1], 16)
            first, previous, switch = None, None, False
        elif line == b'switch(pc) {':
            need(current is not None and not switch, 'unscoped/duplicate case switch')
            switch = True
        elif re.match(rb'^\s*case\b', line):
            need(switch and line.startswith(b'case 0x') and line.endswith(b':'), 'case outside literal orphan switch')
            pc = int(line[5:-1], 16)
            need(pc in cases, 'extra detached case')
            if first is None:
                need(pc == current, 'review block first case mismatch')
                first = pc
            need(cases[pc][0] == cases[first][0], 'case belongs to adjacent inspection scope')
            need(previous is None or pc == previous + cases[previous][2], 'case scope crosses a hole')
            previous = pc
        elif line == b'default: return stop(pc,"dispatch","unaligned instruction");':
            need(switch and first is not None, 'orphan switch lacks first case')
            current, first, switch = None, None, False
    need(current is None and not switch, 'unclosed case switch')


def post_locations(cases, site_data, source_data, location_data):
    sites = table(site_data, SITES)
    need([r['va'] for r in sites] == [hex(pc) for pc in cases], 'post sites roster/order')
    wanted, by_pc = {}, {}
    for (pc, (_, _, size, ops, mnemonic)), row in zip(cases.items(), sites, strict=True):
        need((row['size'], row['ops'], row['mnemonic'], row['owner']) == (str(size), str(ops), mnemonic, ''), 'preview identity/owner mismatch')
        wanted[pc] = (size, ops, row['kind'])
        by_pc[pc] = row
    check_detached_blocks(source_data, cases)
    lines = source_case_lines(source_data, wanted, complete=True)
    expected = [dict(zip(LOCS, (hex(e), hex(end), hex(pc), str(lines[pc])), strict=True)) for pc, (e, end, *_) in cases.items()]
    need(table(location_data, LOCS) == expected, 'detached locations disagree with packet entry/end or actual case line')
    return by_pc, lines


def active_hits(generated, cat, addresses):
    """Sweep literal sorted rows: exact matches and actual bracketing starts (not nearest aliases)."""
    ordered = sorted(addresses)
    pos = 0
    previous = None
    found, between = {}, {}
    hasher = hashlib.sha256()
    with (generated/'sites.tsv').open('rb') as stream:
        header = stream.readline()
        need(header == ('\t'.join(SITES)+'\n').encode(), 'baseline site header')
        hasher.update(header)
        for line in stream:
            hasher.update(line)
            va = ix(line.partition(b'\t')[0])
            while pos < len(ordered) and ordered[pos] < va:
                before = previous.split(b'\t', 2) if previous is not None else None
                between[ordered[pos]] = (ix(before[0]) if before else None, int(before[1]) if before else 0, va)
                pos += 1
            if pos < len(ordered) and ordered[pos] == va:
                found[va] = dict(zip(SITES, line.rstrip(b'\n').decode('ascii').split('\t'), strict=True))
                pos += 1
            previous = line
        if previous is not None:
            end_address, end_size, _ = previous.split(b'\t', 2)
            for a in ordered[pos:]:
                between[a] = (ix(end_address), int(end_size), None)
    need(hasher.hexdigest() == cat['files']['sites.tsv'] == SITE, 'W42 site receipt')
    bands = defaultdict(dict)
    for pc, row in found.items():
        bands[f'bands/{pc & ~65535:08x}.cpp'][pc] = (row['size'], row['ops'], row['kind'])
    coords = {}
    for rel, wanted in bands.items():
        lines = source_case_lines(pinned(generated/rel, cat['files'][rel]), wanted)
        coords.update({a:f'{rel}:{n}' for a,n in lines.items()})
    return found, coords, between


def pick_interval(a, starts, ends):
    i = bisect.bisect_right(starts, a)-1
    return i if i >= 0 and a < ends[i] else None


class DetachedLookup:
    def __init__(self, cases, selected, issued, incomplete, lines):
        self.cases = cases
        self.starts = list(cases)
        self.ends = [pc+v[2] for pc,v in cases.items()]
        self.entries = list(selected)
        self.scope_ends = [selected[e][-1][1] for e in self.entries]
        need(self.entries == sorted(self.entries) and all(b<=c for b,c in zip(self.scope_ends,self.entries[1:])), 'overlapping detached envelopes')
        iso = sorted((lo,hi) for ranges in issued.values() for lo,hi in ranges)
        self.old_starts = [lo for lo,_ in iso]
        self.old_ends = [hi for _,hi in iso]
        self.incomplete, self.lines = incomplete, lines

    def __call__(self, a):
        i = pick_interval(a, self.starts, self.ends)
        if i is not None:
            p = self.starts[i]
            e, end = self.cases[p][:2]
            if p != a:
                return ('offcut-no-case', hex(e), hex(end), '')
            if self.lines is None:
                return ('selected-pending-source', hex(e), hex(end), '')
            return ('inspection-start', hex(e), hex(end), f'review.cpp:{self.lines[a]}')
        if pick_interval(a, self.entries, self.scope_ends) is not None:
            return ('span-hole-no-case','','','')
        if any(l<=a<h for l,h in self.incomplete):
            return ('incomplete-wholly-omitted','','','')
        if pick_interval(a, self.old_starts, self.old_ends) is not None:
            return ('already-W42-not-detached','','','')
        return ('outside-view','','','')


def groups(labels):
    result = defaultdict(list)
    for row in labels:
        result[ix(row['target'])].append(row)
    return result


def write_tsv(path, fields, rows):
    with path.open('w', encoding='ascii', newline='') as out:
        writer = csv.DictWriter(out, fields, delimiter='\t', lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)


def metadata(d):
    return json.dumps(d, sort_keys=True, separators=(',', ':'))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root', required=True, type=Path)
    ap.add_argument('--baseline', required=True, type=Path)
    ap.add_argument('--baseline-sha', required=True, choices=[SITE])
    ap.add_argument('--baseline-catalog-sha', required=True, choices=[CAT])
    ap.add_argument('--baseline-index-sha', required=True, choices=[INDEX])
    ap.add_argument('--roster', required=True, type=Path)
    ap.add_argument('--roster-sha', required=True, choices=[ROSTER])
    ap.add_argument('--post', type=Path)
    ap.add_argument('--name', action='append', default=[], help='exact case-sensitive scope.name; preserves all matching roles/witnesses')
    ap.add_argument('--role', help='restrict --name rows, e.g. method')
    ap.add_argument('--pc', type=lambda s: int(s, 0), action='append', default=[])
    ap.add_argument('--write-joins', type=Path, help='all W39 rows in original order, no deduplication')
    ap.add_argument('--write-bodies', type=Path, help='the 95 complete detached body keys and exact first/last case lines (post only)')
    ap.add_argument('--write-trial', type=Path, help='one physical lookup receipt per trial packet, including unissued and already-published rows')
    args = ap.parse_args()
    root = args.root.resolve()
    base = (root/args.baseline).resolve()
    w42 = base.parent
    history = root/'runs/sho-source-labels-913311e'
    w43 = root/'runs/sho-detached-methods-913311e'
    need(base == (root/'runs/sho-gap-methods-913311e/generated').resolve(), 'expected canonical published W42 baseline')
    need((root/args.roster).resolve() == (w43/'inspection.tsv').resolve(), 'expected canonical inspection selection')
    cat = json.loads(pinned(base/'generated.json', CAT))
    record = json.loads(pinned(w42/'INDEX.json', args.baseline_index_sha))
    need(record['input_sha256'] == IMAGE and record['integrity']['generated/generated.json'] == CAT and record['integrity']['generated/sites.tsv'] == SITE, 'W42 index linkage')
    need(all(0<=a<1<<32 for a in args.pc), 'expected unsigned image VA')
    need(not args.write_bodies or args.post, '--write-bodies requires post')
    need(cat['inputs']['client'] == IMAGE and cat['inputs']['functions'] == FUN, 'W42 source binding')
    entries = {ix(r['entry_va']) for r in table(pinned(w42/'export/functions.tsv', FUN), 'entry_va name thunk name_source body_byte_count inclusive_ranges'.split())}
    labels = table(pinned(history/'labels.tsv', LABEL), NAMES)
    by_target = groups(labels)
    hist = by_address(table(pinned(history/'checks/locations37.tsv', HIST), 'target status owner band line'.split()), 'target')
    pinned(history/'checks/locations38.tsv', HIST)
    need(hist.keys() == by_target.keys(), 'historical row coverage')
    selected = spans(pinned(root/args.roster, ROSTER))
    issued = spans(pinned(w42/'proposed.tsv', PROPOSED))
    seeds = by_address(table(pinned(w42/'seeds.tsv', SEEDS), 'entry limit gap end cells'.split()), 'entry')
    trial = json.loads(pinned(w42/'trial/index.json', TRIAL))
    need(trial['image'] == IMAGE and trial['packets'] == PACKETS and trial['seeds'] == SEEDS and trial['authorized'] is False, 'trial provenance')
    need(seeds.keys() == {e for e,h in hist.items() if h['status']=='gap'} == {ix(k) for k in trial['bodies']}, 'historical gap cohort')
    need(not (set(issued)&set(selected)) and set(seeds)-set(issued)-set(selected)=={HELD} and HELD not in set(issued)|set(selected), 'incomplete/issued partition')
    need(all(v['complete'] is (ix(k)!=HELD) and v['contained'] is (ix(k)!=HELD) for k,v in trial['bodies'].items()), 'trial hold flag')
    text, field_word = pe_geometry(pinned(root/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE))
    links = seed_links(labels, seeds, field_word)
    cases, packets = trial_cases(pinned(w42/'trial/packets.jsonl', PACKETS), selected, issued, trial)
    site_rows, lines, post_digests = {}, {}, {}
    if args.post:
        post = (root/args.post).resolve()
        need(post == (w43/'sources').resolve(), 'expected canonical detached view')
        blobs = {f:(post/f).read_bytes() for f in ('sites.tsv','review.cpp','locations.tsv')}
        site_rows, lines = post_locations(cases, blobs['sites.tsv'], blobs['review.cpp'], blobs['locations.tsv'])
        post_digests = {f:DIGEST(raw) for f,raw in blobs.items()}
        need(args.baseline_index_sha, 'detached post needs published W42 INDEX')
        manifest_bytes = pinned(post/'manifest.json', MANIFEST)
        manifest = json.loads(manifest_bytes)
        need(manifest['schema'] == 1 and manifest['scope'] == 'detached-source-only' and manifest['runtime_authority'] is False and manifest['linked'] is False, 'post is not a detached inspection view')
        need(manifest['files'] == post_digests and manifest['roster'] == ROSTER and manifest['owners'] == FUN and manifest['trial'] == PACKETS and manifest['predecessor_index'] == args.baseline_index_sha, 'unbound post inputs/output')
        need(manifest['entries'] == len(selected) and manifest['rows'] == len(cases) and manifest['kinds'] == Counter(r['kind'] for r in site_rows.values()) and manifest['stops'] == Counter(r['reason'] for r in site_rows.values() if r['kind']=='stop'), 'post counts mismatch')
        post_digests['manifest.json'] = DIGEST(manifest_bytes)
    gaps = table(pinned(base/'gaps.tsv', cat['files']['gaps.tsv']), 'start end_exclusive bytes sha256'.split())
    gs, ge = [ix(r['start']) for r in gaps], [ix(r['end_exclusive']) for r in gaps]
    need(all(a<b<=c for a,b,c in zip(gs, ge, gs[1:])) and gs[-1]<ge[-1], 'W42 gap intervals')
    hole_lo, hole_hi = selected[0x7517f0][0][1], selected[0x7517f0][1][0]
    incomplete = trial['bodies'][hex(HELD)]['ranges']
    tail = range(*incomplete[1])
    asked = set(by_target)|set(packets)|set(args.pc)|set(tail)
    found, coords, between = active_hits(base, cat, asked)
    need(set(issued)<=entries and not ((set(selected)|{HELD}) & entries), 'published catalog ownership partition')
    need(not (set(cases) & found.keys()), 'detached site overlaps published site')
    for pc, (_,_,size,*_) in cases.items():
        i = pick_interval(pc, gs, ge)
        need(i is not None and pc+size <= ge[i], 'preview site not wholly in W42 gap')
    detached = DetachedLookup(cases, selected, issued, incomplete, lines if args.post else None)
    for pc, (e,_,size,ops,form) in packets.items():
        if e in issued:
            row = found.get(pc)
            need(row is not None and (row['owner'],row['size'],row['ops'],row['mnemonic']) == (hex(e),str(size),str(ops),form), 'issued PC absent or wrong owner/shape in W42')
        elif e == HELD:
            g = pick_interval(pc,gs,ge)
            need(pc not in found and g is not None and pc+size<=ge[g] and detached(pc)[0]=='incomplete-wholly-omitted', 'held prefix received a case')
    tail_sites = [(p,int(found[p]['size'])) for p in tail if p in found]
    need(tail_sites and len(tail_sites)==5 and tail_sites[0][0]==tail.start and tail_sites[-1][0]+tail_sites[-1][1]==tail.stop and all(a+n==b for (a,n),(b,_) in zip(tail_sites,tail_sites[1:])), 'W42 incomplete tail does not tile its signed second range')
    need(all(not found[p]['owner'] and p not in packets and detached(p)[0]=='incomplete-wholly-omitted' for p,_ in tail_sites), 'incomplete tail appeared as a grant or packet')
    def active(a):
        if a in found:
            owner = found[a]['owner']
            status = 'unowned' if not owner else 'entry' if owner==hex(a) else 'interior-owner'
            return ('start', status, owner, coords[a], '', '', '', '', '')
        before, size, after = between[a]
        g = pick_interval(a, gs, ge)
        if before is not None and before < a < before+size:
            need(g is None, 'W42 gap overlaps listed instruction')
            return ('interior', 'offcut', '', '', '', '', '', hex(before), str(a-before))
        prev_start = hex(before) if before is not None else ''
        next_start = hex(after) if after is not None else ''
        if g is not None:
            need((before+size if before is not None else text[0]) == gs[g] and (after if after is not None else text[1]) == ge[g], 'gap bracketing rows disagree')
            return ('unlisted', 'gap', '', '', f'{gs[g]:#x}..{ge[g]:#x}', prev_start, next_start, '', '')
        need(not (text[0]<=a<text[1]), 'unexplained W42 no-case address in .text')
        return ('unlisted', 'data' if any(l['role']=='type' for l in by_target.get(a,())) else 'outside-text', '', '', '', prev_start, next_start, '', '')
    def info(a):
        vals = (*active(a), *detached(a))
        return dict(zip('w42_mapping w42_status w42_owner w42_case w42_gap w42_previous_start w42_next_start w42_enclosing_start w42_byte_offset w43_status w43_entry w43_end w43_case'.split(), vals, strict=True))
    def join(l):
        a = ix(l['target']); h = hist[a]
        return dict(**l, aliases_at_target=str(len(by_target[a])), seed_cell=hex(ix(l['witness'])+(4 if l['role']=='method' else 0)) if a in seeds else '', history_status=h['status'], history_case=f"{h['band']}:{h['line']}" if h['line'] else '', **info(a))
    for a in seeds:
        need(active(a)[1] == ('entry' if a in issued else 'gap'), 'wrong active seed status')
    records = [join(l) for l in labels]
    if args.write_joins:
        write_tsv(args.write_joins, list(records[0]), records)
    if args.write_trial:
        def trial_rows():
            for pc,(e,end,size,ops,form) in packets.items():
                yield dict(trial_entry=hex(e), signed_ranges=';'.join(f'{a:08x}-{b-1:08x}' for a,b in trial['bodies'][hex(e)]['ranges']), pc=hex(pc), size=size, ops=ops, mnemonic=form, **info(pc))
        write_tsv(args.write_trial, list(next(trial_rows())), trial_rows())
    if args.write_bodies:
        per_entry = defaultdict(list)
        for pc, (e, *_) in cases.items():
            per_entry[e].append(pc)
        bodies = []
        for e, r in selected.items():
            points = per_entry[e]
            for l in by_target[e]:
                bodies.append(dict(**l, ranges=';'.join(f'{a:08x}-{b-1:08x}' for a,b in r), end=hex(r[-1][1]), cases=len(points), bytes=sum(cases[p][2] for p in points), stops=sum(site_rows[p]['kind']=='stop' for p in points), first_pc=hex(points[0]), first_line=lines[points[0]], last_pc=hex(points[-1]), last_line=lines[points[-1]], W42_gap=active(e)[4]))
        write_tsv(args.write_bodies, list(bodies[0]), bodies)
    summary = dict(provenance='independent static coordinate check', index=args.baseline_index_sha, files=dict(sites=SITE,catalog=CAT,roster=ROSTER,labels=LABEL,history_locations=HIST,trial=TRIAL,packets=PACKETS,seeds=SEEDS,issued=PROPOSED,functions=FUN,image=IMAGE), post=post_digests, labels=len(labels), targets=len(by_target), multi_label_targets=sum(len(v)>1 for v in by_target.values()), seed_fields=sum(map(len,links.values())), held=hex(HELD), cases=len(cases), issued=len(issued), selected=len(selected), detached_roles=Counter(r['role'] for e in selected for r in by_target[e]), active_targets=Counter(active(a)[1] for a in by_target), active_label_rows=Counter(r['w42_status'] for r in records), w39_to_w42_targets=Counter(hist[a]['status']+' -> '+active(a)[1] for a in by_target), w43_label_rows=Counter(r['w43_status'] for r in records), detached_sites_with_lines=len(lines), split_hole=[hex(hole_lo),hex(hole_hi)])
    summary['incomplete_tail_W42_only'] = {hex(p):coords[p] for p,_ in tail_sites}
    print(metadata(summary))
    for name in args.name:
        hits = [r for r in records if r['scope']+'.'+r['name']==name and (args.role is None or args.role==r['role'])]
        print(metadata(dict(query=name, role=args.role, results=hits)))
    for a in args.pc:
        result = info(a)
        e = ix(result['w43_entry']) if result['w43_entry'] else None
        print(metadata(dict(pc=hex(a), **result, w42_site=found.get(a), inspection_site=site_rows.get(a), exact_labels=by_target.get(a,[]), inspection_body_labels=by_target.get(e,[]))))


if __name__ == '__main__':
    main()
