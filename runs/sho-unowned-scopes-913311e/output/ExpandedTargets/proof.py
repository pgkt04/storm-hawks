"""W48 expansion oracle. Parse only sealed inert TSV, JSON and source lines; never import a project."""
import argparse
from collections import Counter, defaultdict
import csv
from hashlib import sha256
import io
import json
from pathlib import Path
import re

BASE = '60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290'
TRIAL = 'a21f8dc4bcfa0a484965e68a252fc8d9b49373e3744a55bc30691695117405c7'
DOMAINS = ('active', 'methods', 'helpers', 'mixed')
FIELDS = 'domain va path line kind owner statement'.split()
COORDS = 'script qualified_scope line record_file_offset spelling member_offset call_offset candidate_phases'.split()
CALL = re.compile(r'\b(op_[A-Za-z0-9_]+_[0-9a-f]{16})\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u(?:ll)?)*)\)')


def require(ok, message):
    if not ok:
        raise ValueError(message)


def pack(value):
    return json.dumps(value, ensure_ascii=True, separators=(',', ':')).encode('ascii')


def digest(value):
    return sha256(pack(value)).hexdigest()


def sealed(root, name, pin):
    path = root / name
    require(path.is_relative_to(root) and path.resolve(strict=True) == path, name)
    raw = path.read_bytes()
    require(sha256(raw).hexdigest() == pin, 'digest: ' + name)
    return raw


def number(va):
    x = int(va, 16)
    require(va == hex(x) and 0 <= x < 2**32, va)
    return x


def order(row):
    return DOMAINS.index(row[0]), int(row[1], 16)


class Inputs:
    def __init__(self, args):
        require(args.baseline_sha == BASE and args.trial_sha == TRIAL, 'external pins')
        root = args.root.resolve(strict=True)
        self.project = (root / args.baseline).resolve(strict=True)
        trial = (root / args.trial).resolve(strict=True)
        self.catalog = json.loads(sealed(self.project, 'review/catalog.json', BASE))
        self.trial = json.loads(sealed(trial, 'index.json', TRIAL))
        require(self.catalog['runtime_authority'] is False and self.catalog['observed_gameplay'] is False and
                self.trial['catalog'] == BASE and self.trial['targets'] == self.catalog['files']['targets.tsv'] and
                self.trial['read_only'] is True and self.trial['authorized'] is False and not self.trial['held'], 'authority cut')
        self.post = None
        require(bool(args.post) == bool(args.post_sha), 'post requires post-sha')
        if args.post:
            self.post = (root / args.post).resolve(strict=True)
            post = json.loads(sealed(self.post, 'review/catalog.json', args.post_sha))
            files = dict(post['files'])
            self.orphans = sealed(self.post, 'review/orphans.tsv', files.pop('orphans.tsv'))
            files.pop('contacts.tsv')
            files['query.py'] = self.catalog['files']['query.py']
            require(dict(post, files=files) == self.catalog, 'catalog changed outside allowed delta')
        self.files = {'review/' + k: v for k, v in self.catalog['files'].items()}
        self.files['source-manifest.json'] = self.catalog['source_manifest']
        sources = json.loads(self.get('source-manifest.json'))
        require(sources['live_clearance'] is False and sources['snapshot_index_sha256'] == self.catalog['linked_index'], 'source cut')
        self.files.update(sources['files'])
        packets = sealed(trial, 'packets.jsonl', self.trial['packets'])
        self.shapes = {}
        for line in packets.splitlines():
            (pc, size, mnemonic, ops), _, _ = json.loads(line)
            self.shapes[pc] = size, mnemonic, len(ops)
        require(len(self.shapes) == len(packets.splitlines()) == self.trial['rows'], 'duplicate PC')

    def get(self, path):
        pin = self.files[path]
        if self.post:
            sealed(self.post, path, pin)
        return sealed(self.project, path, pin)

    def rows(self, name):
        return list(csv.DictReader(io.StringIO(self.get('review/' + name + '.tsv').decode('utf8')), delimiter='\t'))


def vector(domain, path, lines, site, line):
    pc, kind, owner = site['va'], site['kind'], site['owner']
    require(1 <= line <= len(lines)-2 and lines[line-1] == f'case {pc}:' and
            lines[line] == f"// guest {pc} size={site['size']} ops={site['ops']} kind={kind}", (path, line, pc))
    statement = lines[line+1]
    require(statement and (kind != 'stop' or 'stop(' in statement), (pc, statement))
    return [domain, pc, path, line, kind, owner, statement]


def cover(entry, ranges, sites, owner):
    require(entry in sites, ('not an exact root', entry))
    prior = -1
    for lo, hi in ranges:
        require(prior <= lo < hi, 'overlap')
        pos = lo
        while pos < hi:
            require(pos in sites and sites[pos]['owner'] == owner, ('hole or wrong owner', pos))
            size = int(sites[pos]['size'])
            require(0 < size <= hi-pos, 'straddle')
            yield pos
            pos += size
        prior = hi


def active(inp, statuses, cases):
    owners = {hex(int(x['entry_va'], 16)): x for x in inp.rows('functions')}
    vacant = inp.trial['ranges']
    require({k for k in statuses if statuses[k] == 'unowned'} == vacant.keys() and not owners.keys() & vacant.keys(), 'vacancies')
    extents = {}
    selected = set()
    for key, status in statuses.items():
        require((key in owners) == (status == 'entry'), key)
        if status == 'entry':
            selected.add(key)
            ranges = owners[key]['inclusive_ranges'].split(';')
            extents[key] = [(int(s[:8], 16), int(s[9:], 16)+1) for s in ranges]
    extents.update(vacant)
    starts = set(inp.shapes)
    bands = {i for parts in extents.values() for lo, hi in parts for i in range(lo >> 16, ((hi-1) >> 16)+1)}
    sites, rows = {}, {}
    for band in sorted(bands):
        stem = f'bands/{band:04x}0000'
        path = 'generated/' + stem + '.cpp'
        lines = inp.get(path).decode('ascii').splitlines()
        raw = inp.get('review/' + stem + '.tsv')
        reader = csv.reader(io.StringIO(raw.decode('ascii')), delimiter='\t')
        header = next(reader)
        for fields in reader:
            pc = int(fields[0], 16)
            if fields[3] not in selected and pc not in starts:
                continue
            site = dict(zip(header, fields, strict=True))
            require(pc not in sites and pc >> 16 == band and number(site['va']) == pc, fields)
            sites[pc] = site
            rows[pc] = vector('active', path, lines, site, int(site['line']))
    seen = set()
    orphans = ['entry\tranges\trows\tbytes\tops\tnative\tbranch\tret\tstops']
    fragments = {}
    for key in sorted(extents, key=number):
        parts = extents[key]
        seq = list(cover(number(key), parts, sites, key if key in selected else ''))
        require(number(key) in seq and not seen.intersection(seq), key)
        seen.update(seq)
        cases[key] = [rows[pc] for pc in seq]
        kinds = Counter(sites[p]['kind'] for p in seq)
        size = sum(int(sites[p]['size']) for p in seq)
        ops = sum(int(sites[p]['ops']) for p in seq)
        if key in selected:
            expected = [int(owners[key][k]) for k in ('instructions', 'body_byte_count', 'ops', 'stops')]
            require([len(seq), size, ops, kinds['stop']] == expected, (key, expected))
        else:
            for p in seq:
                s = sites[p]
                require(inp.shapes.get(p) == (int(s['size']), s['mnemonic'], int(s['ops'])), s)
            require(kinds.keys() <= {'native', 'branch', 'ret', 'stop'}, kinds)
            ranges = ';'.join(f'{a:08x}-{b-1:08x}' for a, b in parts)
            counts = [len(seq), size, ops, kinds['native'], kinds['branch'], kinds['ret'], kinds['stop']]
            orphans.append('\t'.join([key, ranges, *map(str, counts)]))
        if len(parts) > 1 or seq[0] != number(key) or seq[0] >> 16 != seq[-1] >> 16:
            fragments[key] = dict(status=statuses[key], ranges=parts, rows=len(seq), before=sum(p < number(key) for p in seq))
    require(seen == sites.keys() and starts <= seen, 'unclaimed cells')
    encoded = ('\n'.join(orphans) + '\n').encode('ascii')
    if inp.post:
        require(encoded == inp.orphans, 'posterior unowned extents')
    return fragments, sha256(encoded).hexdigest()


def detached(inp, cases):
    breaks = []
    for domain in DOMAINS[1:]:
        manifest = json.loads(inp.get('review/' + domain + '/manifest.json'))
        require(manifest['linked'] is False and manifest['runtime_authority'] is False, domain)
        path = f'review/{domain}/review.cpp'
        src = inp.get(path).decode('ascii').splitlines()
        positions = inp.rows(domain + '/locations')
        sites = {x['va']: x for x in inp.rows(domain + '/sites')}
        require(len(sites) == len(positions) == manifest['rows'] == len({x['pc'] for x in positions}) and
                Counter(x['kind'] for x in sites.values()) == manifest['kinds'], domain)
        packets = defaultdict(list)
        for loc in positions:
            packets[loc['entry']].append(loc)
        require(len(packets) == manifest['entries'], domain)
        for key, locs in packets.items():
            pos = number(key)
            end = number(locs[0]['end'])
            for loc in sorted(locs, key=lambda x: number(x['pc'])):
                s = sites[loc['pc']]
                pc = number(loc['pc'])
                require(not s['owner'] and pos <= pc and int(s['size']) > 0 and number(loc['end']) == end, loc)
                if pc > pos:
                    breaks.append([domain, key, hex(pos), hex(pc)])
                cases[key].append(vector(domain, path, src, s, int(loc['line'])))
                pos = pc + int(s['size'])
            require(key in sites and any(x['pc'] == key for x in locs) and pos == end, key)
    return breaks


def contexts(inp, labels):
    export = {}
    for label in labels:
        if label['source'] == 'exports':
            key = label['line']
            pair = label['scope'], label['name']
            require(export.setdefault(key, pair) == pair, key)
    scoped, byexport, unresolved = defaultdict(list), defaultdict(list), defaultdict(list)
    refs, uses = inp.rows('refs'), inp.rows('uses')
    require(len(refs) == len(uses), 'reference cardinality')
    for ix, ref in enumerate(refs, 2):
        require(str(ix) == ref['source_line'], 'source ordinal')
        u = uses[ix-2]
        item = {k: u[k] for k in COORDS}
        item.update(source_line=ix, export_line=ref['export_line'])
        scoped[u['qualified_scope']].append(item)
        if ref['export_line']:
            require(export[ref['export_line']] == (u['module'], u['member']), ix)
            byexport[ref['export_line']].append(item)
        else:
            unresolved[u['module'] + '.' + u['member']].append(item)
    return scoped, byexport, unresolved


def selectors(inp, labels, targets, cases):
    scoped, byexport, unresolved = contexts(inp, labels)
    by_va, by_name = defaultdict(list), defaultdict(list)
    for label in labels:
        by_va[label['target']].append(label)
        by_name[label['scope'] + '.' + label['name']].append(label)
    target_map = {x['target']: x for x in targets}
    require(len(targets) == len(target_map) and target_map.keys() == by_va.keys(), 'target coverage')
    for addr, t in target_map.items():
        coords = {r[0]: str(r[3]) for r in cases.get(addr, ()) if r[1] == addr}
        require(all(t[d] == coords.get(d, '') for d in DOMAINS) and (t['status'] == 'data') == (addr not in cases), t)
        require(t['owner'] == (addr if t['status'] == 'entry' else ''), t)
    for mode, index, more in [('va', by_va, cases), ('name', by_name, unresolved)]:
        for key in sorted(index.keys() | more.keys()):
            matches = index.get(key, [])
            exports = {x['line'] for x in matches if x['source'] == 'exports'}
            refs = [ref for line in exports for ref in byexport.get(line, ())]
            if mode == 'name':
                refs.extend(unresolved.get(key, ()))
            yield mode, key, matches, sorted(refs, key=lambda r: r['source_line'])
    for key in sorted(scoped):
        lines = {x['export_line'] for x in scoped[key] if x['export_line']}
        yield 'scope', key, [x for x in labels if x['source'] == 'exports' and x['line'] in lines], scoped[key]


def fixture(mode, value, labels, refs, cases, targets):
    keys = {r['target'] for r in labels}
    if mode == 'va':
        keys.add(value)
    rows = sorted((r for k in keys for r in cases.get(k, ())), key=order)
    require(len({(r[0], r[1]) for r in rows}) == len(rows), 'duplicate contact in expansion')
    counts = Counter(r[0] for r in rows)
    return dict(roots=sorted(keys, key=number), labels=labels, targets=[x for x in targets if x['target'] in keys],
                references=len(refs), uses=[x for x in refs if x['export_line']], unresolved=[x for x in refs if not x['export_line']],
                case_sha256=digest(rows), counts={d: counts[d] for d in DOMAINS})


def compare(expected, report):
    require(report['runtime_authority'] is False and report['observed_gameplay'] is False, 'changed authority')
    for key in ('labels', 'targets', 'references', 'uses', 'unresolved'):
        require(report[key] == expected[key], key)
    rows = [[x[field] for field in FIELDS] for x in report['cases']]
    require(digest(rows) == expected['case_sha256'], 'case coordinates, extent or order')


def controls():
    tests = []
    def reject(name, fn):
        try:
            fn()
        except ValueError:
            tests.append(name)
        else:
            raise ValueError('undetected: ' + name)
    sites = {i: dict(owner='', size='2') for i in (16, 18, 24)}
    require(list(cover(24, [(16, 20), (24, 26)], sites, '')) == [16, 18, 24], 'synthetic reverse split')
    for name, ranges in [('bridge hole', [(16, 26)]), ('cut case', [(16, 19)]), ('double count', [(16, 20), (18, 20)])]:
        reject(name, lambda: list(cover(24, ranges, sites, '')))
    reject('wrong owner', lambda: list(cover(24, [(16, 20)], sites, '0x18')))
    reject('nearby VA', lambda: list(cover(23, [(16, 20)], sites, '')))
    labels = [dict(target='0x18', role='getter'), dict(target='0x18', role='setter_diagnostic')]
    refs = [dict(export_line='7', member_offset='19'), dict(export_line='', member_offset='28')]
    rows = [[d, hex(pc), d + '.cpp', line, 'native', '', 'literal'] for d, line, pc in
            [('methods', 9, 16), ('methods', 14, 24), ('mixed', 29, 24)]]
    f = fixture('name', 'Toy.value', labels, refs, {'0x18': rows}, [])
    require(f['roots'] == ['0x18'] and f['counts']['methods'] == 2 and f['counts']['mixed'] == 1, 'alias projection')
    report = dict(f, cases=[dict(zip(FIELDS, x)) for x in rows], runtime_authority=False, observed_gameplay=False)
    compare(f, report)
    for field, changed in [('labels', labels[:1]), ('uses', [dict(refs[0], member_offset='28')]), ('unresolved', []),
                           ('runtime_authority', True), ('observed_gameplay', True), ('references', 1)]:
        reject(field, lambda: compare(f, dict(report, **{field: changed})))
    for field, value in zip(FIELDS, ['mixed', '0x11', 'wrong.cpp', '9', 'ret', '0x18', 'other']):
        altered = [dict(report['cases'][0], **{field: value}), *report['cases'][1:]]
        reject(field, lambda: compare(f, dict(report, cases=altered)))
    for name, changed in [('reverse dropped', report['cases'][1:]), ('mixed dropped', report['cases'][:-1]),
                          ('wrong order', list(reversed(report['cases']))), ('alias duplication', report['cases'] * 2)]:
        reject(name, lambda: compare(f, dict(report, cases=changed)))
    return tests


def definitions(inp, rows):
    wanted = {}
    for domain, pc, _, _, _, _, stmt in rows:
        op = CALL.search(stmt)
        if not op:
            continue
        key = domain, op[1]
        require(op[2] == pc and wanted.setdefault(key, op[3].count(',')) == op[3].count(','), key)
    files = defaultdict(list)
    for i, kernel in enumerate(inp.rows('kernels')):
        if (kernel['domain'], kernel['symbol']) in wanted:
            files[kernel['path']].append((i, kernel))
    result = {}
    for path, group in files.items():
        source = inp.get(path).decode('ascii').splitlines()
        for i, k in group:
            key = k['domain'], k['symbol']
            a, b = int(k['line']), int(k['end'])
            require(0 < a < b <= len(source) and source[b-1] == '}' and k['symbol'] + '(' in source[a-1] and
                    source[a-1].count('Word p') == wanted[key] and key not in result, key)
            result[key] = (i, dict(k, line=a, end=b, source='\n'.join(source[a-1:b])))
    require(result.keys() == wanted.keys(), 'absent operation definitions')
    return result


def validate_report(inp, report, expected, defs):
    compare(expected, report)
    require(report['linked_index'] == inp.catalog['linked_index'] and report['scope'] == 'static source only', 'posture')
    operations = set()
    for item in report['cases']:
        op = CALL.search(item['statement'])
        if op:
            require(item['symbol'] == op[1] and item['operands'] == op[3].split(',')[1:], 'operands')
            operations.add((item['domain'], op[1]))
    require(report['definitions'] == [record for _, record in sorted(defs[k] for k in operations)], 'definitions')
    keys = {(x['domain'], x['va']) for x in report['cases']}
    for label, name, col in [('services', 'services', 'va'), ('switches', 'switches', 'pc'), ('held_tables', 'mixed/tables', 'pc')]:
        domain = 'mixed' if label == 'held_tables' else 'active'
        selected = [x for x in inp.rows(name) if (domain, x[col]) in keys]
        require(report.get(label, []) == selected, label)
    origins = [x for x in inp.rows('helpers/origins') if ('methods' if x['layer'] == '43' else 'helpers', x['pc']) in keys]
    require(report.get('held_calls', []) == origins, 'held_calls')


def summarize(cases, statuses, fixtures):
    named = sorted((r for key in statuses for r in cases.get(key, ())), key=order)
    groups = {}
    for group in sorted(set(statuses.values()) | {'unnamed'}):
        keys = {v for v in statuses if statuses[v] == group} if group != 'unnamed' else cases.keys() - statuses.keys()
        rows = sorted((r for v in keys for r in cases.get(v, ())), key=order)
        groups[group] = dict(roots=len(keys), cases=len(rows), kinds=Counter(x[4] for x in rows),
                             counts=Counter(x[0] for x in rows), case_sha256=digest(rows))
    queries = {}
    for mode, bucket in fixtures.items():
        status_sets = Counter(','.join(sorted({statuses.get(x, 'unnamed') for x in rec['roots']})) or 'unresolved'
                              for rec in bucket.values())
        queries[mode] = dict(total=len(bucket), sets=status_sets, labels=sum(len(q['labels']) for q in bucket.values()),
                             references=sum(q['references'] for q in bucket.values()),
                             counts={d: sum(q['counts'][d] for q in bucket.values()) for d in DOMAINS})
    return dict(named=len(named), unique_named_pc=len({x[1] for x in named}), named_sha256=digest(named),
                groups=groups, queries=queries)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, required=True)
    parser.add_argument('--baseline', type=Path, required=True)
    parser.add_argument('--baseline-sha', required=True)
    parser.add_argument('--trial', type=Path, required=True)
    parser.add_argument('--trial-sha', required=True)
    parser.add_argument('--post', type=Path)
    parser.add_argument('--post-sha')
    parser.add_argument('--out', type=Path, help='write fixtures.json, roots.json, evidence.json')
    parser.add_argument('--report', nargs=3, action='append', metavar=('MODE', 'SELECTOR', 'PATH'),
                        help='compare a saved --expand --uses JSON report, without --domain')
    args = parser.parse_args()
    rejected = controls()
    inp = Inputs(args)
    labels, targets = inp.rows('labels'), inp.rows('targets')
    statuses = {x['target']: x['status'] for x in targets}
    cases = defaultdict(list)
    fragments, orphan_sha = active(inp, statuses, cases)
    breaks = detached(inp, cases)
    all_rows = [r for subset in cases.values() for r in subset]
    require(len({(r[0], r[1]) for r in all_rows}) == len(all_rows), 'reused physical case within domain')
    defs = definitions(inp, all_rows)
    fixtures = {'va': {}, 'name': {}, 'scope': {}}
    for mode, value, matches, refs in selectors(inp, labels, targets, cases):
        fixtures[mode][value] = fixture(mode, value, matches, refs, cases, targets)
    for mode, value, path in args.report or []:
        validate_report(inp, json.loads(Path(path).read_bytes()), fixtures[mode][value], defs)
    evidence = summarize(cases, statuses, fixtures)
    evidence.update(orphans_sha256=orphan_sha, kernel_counts=Counter(domain for domain, symbol in defs),
                    negative_controls=rejected, detached_breaks=breaks, fragments=fragments,
                    baseline_sha=BASE, trial_sha=TRIAL, authority=False)
    if args.out:
        for name, value in [('fixtures', fixtures), ('roots', cases), ('evidence', evidence)]:
            data = json.dumps(value, ensure_ascii=True, sort_keys=True, indent=2 if name == 'evidence' else None)
            (args.out / (name + '.json')).write_bytes((data + '\n').encode('ascii'))
    print(json.dumps({k: v for k, v in evidence.items() if k != 'fragments'}, sort_keys=True))


if __name__ == '__main__':
    main()
