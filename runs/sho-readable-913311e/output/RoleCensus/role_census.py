"""Static role census. No imports from the snapshot, client, project or scripts."""
import argparse
from collections import Counter, defaultdict
import csv
from hashlib import sha256
import io
import json
from pathlib import Path
import re


INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
CATALOG = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
SITES = '50afa59df0828cb3e28829b9f4a0720a8f43682e48beec0584f023c84229320d'
COMPILER = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
TABLES = {
    'labels.tsv': ('sho-source-labels-913311e/labels.tsv', '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'),
    'refs.tsv': ('sho-source-labels-913311e/refs.tsv', '5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73'),
    'uses.tsv': ('sho-wave1-913311e/output/ApiReach/sites.tsv', 'b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627'),
}
DETACHED = {
    'methods': ('sho-detached-methods-913311e', '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'),
    'helpers': ('sho-motion-helpers-913311e', '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'),
    'mixed': ('sho-mixed-tails-913311e', 'a75b758b0d3fcb320c19dfac468cd48a710b9923c50fc4694797b427d38b5ae1'),
}
TARGET = 'target status owner active methods helpers mixed'.split()
SITE = 'va size ops owner mnemonic kind target reason'.split()
DOMAINS = TARGET[3:]


def need(ok, reason):
    if not ok:
        raise ValueError(reason)


def digest(raw):
    return sha256(raw).hexdigest()


def pinned(path, pin):
    raw = path.read_bytes()
    need(digest(raw) == pin, f'{path}: wrong pin')
    return raw


def tsv(raw):
    return csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')


def encode(columns, rows):
    out = io.StringIO()
    writer = csv.writer(out, delimiter='\t', lineterminator='\n')
    writer.writerow(columns)
    writer.writerows(rows)
    return out.getvalue().encode('ascii')


def dump(data):
    return (json.dumps(data, sort_keys=True, indent=2) + '\n').encode('ascii')


def name(row):
    return row['scope'] + '.' + row['name']


def binding(u):
    return u['module'] + '.' + u['member']


def join(labels, refs, uses):
    # Recover the relation from canonical names and complete registration tuples,
    # not local spellings, VA aliases, similarly numbered member lines or refs.tsv.
    exports, index, identities = defaultdict(list), defaultdict(list), {}
    for i, row in labels.items():
        key = row['source'], row['line']
        need(identities.setdefault(name(row), key) == key, 'ambiguous canonical name')
        if row['source'] == 'exports':
            exports[name(row)].append((row['role'], row['target'], row['witness']))
            index[row['line']].append(i)
    need(refs.keys() == uses.keys(), 'missing context')
    links, coordinates = defaultdict(list), set()
    for i, u in uses.items():
        coordinate = u['script'], u['record_file_offset'], u['member_offset']
        need(coordinate not in coordinates, 'duplicate context')
        coordinates.add(coordinate)
        ref, key = refs[i], binding(u)
        need(ref['source_line'] == str(i), 'wrong physical use line')
        if key not in exports:
            need(not ref['export_line'] and u['extended_kind'] == 'unknown' and
                 not any(u[k] for k in ('extended_target_va', 'tp_new', 'registration_va')),
                 'invented resolution')
            continue
        line = identities[key][1]
        need(ref['export_line'] == line, 'wrong export relation')
        witness = u['registration_va']
        expected = [(u['extended_kind'], u['extended_target_va'], witness)]
        if u['tp_new']:
            expected.append(('tp_new', u['tp_new'], witness))
        need(sorted(expected) == sorted(exports[key]), 'wrong registration tuple')
        links[line].append(i)
    return index, links


def classify(labels, functions, gaps):
    ranges = []
    for f in functions:
        for part in f['inclusive_ranges'].split(';'):
            lo, hi = (int(x, 16) for x in part.split('-'))
            ranges.append((lo, hi + 1, int(f['entry_va'], 16), f['thunk']))
    for g in gaps:
        ranges.append((int(g['start'], 16), int(g['end_exclusive'], 16), None, None))
    ranges.sort(key=lambda x: x[0])
    end = 0
    for start, stop, _, _ in ranges:
        need(end <= start < stop, 'overlap or empty interval')
        end = stop
    kinds = {}
    for row in labels.values():
        va = int(row['target'], 16)
        need(hex(va) == row['target'], 'noncanonical address')
        data = row['role'] == 'type'
        need(kinds.setdefault(va, data) == data, 'conflicting aliases')
    cursor, targets = 0, {}
    for va, data in sorted(kinds.items()):
        while cursor < len(ranges) and ranges[cursor][1] <= va:
            cursor += 1
        covered = cursor < len(ranges) and ranges[cursor][0] <= va
        need(data == (not (0x401000 <= va < 0x8a37f7)), 'code/data mismatch')
        owner = ''
        if data:
            need(not covered, 'data inside range')
            status = 'data'
        elif not covered:
            status = 'unowned'
        elif ranges[cursor][2] is None:
            status = 'gap'
        else:
            need(ranges[cursor][2:] == (va, '0'), 'unexpected interior or thunk')
            owner, status = hex(va), 'entry'
        addr = hex(va)
        targets[addr] = dict(target=addr, status=status, owner=owner, **dict.fromkeys(DOMAINS, ''))
    return targets


def named_sites(raw, requested):
    # Read only the first column on unrelated rows; preserve original TSV coordinates.
    keys = {s.encode('ascii') for s in requested}
    stream = io.BytesIO(raw)
    header = next(stream).rstrip(b'\n').decode('ascii').split('\t')
    need(header in (SITE, SITE + ['line']), 'site schema')
    found = {}
    for i, b in enumerate(stream, 2):
        if b[:b.index(b'\t')] in keys:
            row = dict(zip(header, b[:-1].decode('ascii').split('\t'), strict=True))
            need(row['va'] not in found, 'duplicate site')
            found[row['va']] = (i, row)
    return found


def positions(source, requested, sites):
    keys = {s.encode('ascii') for s in requested}
    pos, line, result = 0, 1, {}
    for m in re.finditer(rb'(?m)^case (0x[0-9a-f]+):\n', source):
        if m[1] not in keys:
            continue
        addr = m[1].decode('ascii')
        need(addr in sites and addr not in result, 'extra or duplicate source case')
        row = sites[addr][1]
        comment = '// guest {va} size={size} ops={ops} kind={kind}\n'.format(**row)
        need(source.startswith(comment.encode('ascii'), m.end()), 'mismatched case metadata')
        line += source.count(b'\n', pos, m.start())
        pos = m.start()
        result[addr] = str(line)
    need(result.keys() == sites.keys(), 'missing named case')
    return result


def record(domain, path, targets, sites, lines, cases):
    for addr, (site, row) in sites.items():
        if addr not in targets:
            continue
        target = targets[addr]
        if domain == 'active':
            need(target['status'] in ('entry', 'unowned') and row['owner'] == target['owner'],
                 'case owner mismatch')
        target[domain] = lines[addr]
        cases.append((addr, domain, path, lines[addr], site, row['kind'], row['mnemonic'], row['reason']))


def project(targets):
    return encode(TARGET, ([row[c] for c in TARGET] for row in targets.values()))


def fixture(select, value, labels, refs, uses, targets):
    # Lines are 1-based TSV file lines, including the header. Never collapse aliases.
    if select == '--scope':
        src = [i for i, u in uses.items() if u['qualified_scope'] == value]
        lines = {refs[i]['export_line'] for i in src}
        lab = [i for i, r in labels.items() if r['source'] == 'exports' and r['line'] in lines]
    else:
        lab = [i for i, r in labels.items() if (r['target'] if select == '--va' else name(r)) == value]
        lines = {labels[i]['line'] for i in lab if labels[i]['source'] == 'exports'}
        src = [i for i, u in uses.items() if refs[i]['export_line'] in lines or
               (not refs[i]['export_line'] and select == '--name' and binding(u) == value)]
    addresses = {labels[i]['target'] for i in lab}
    return dict(selector=[select, value], label_lines=lab, context_lines=src,
                references=len(src), unresolved=[i for i in src if not refs[i]['export_line']],
                by_export_line=Counter(refs[i]['export_line'] for i in src if refs[i]['export_line']),
                targets=[targets[t] for t in sorted(addresses, key=lambda x: int(x, 16))])


def controls():
    rejected = {}

    def reject(test, reason, action):
        try:
            action()
        except ValueError as error:
            need(str(error) == reason, 'unexpected control failure: ' + test)
            rejected[test] = reason
        else:
            raise ValueError('false acceptance: ' + test)

    labels = {2: dict(source='exports', line='7', scope='Toy', name='Cup', role='type', target='0x900000', witness='a'),
              3: dict(source='exports', line='7', scope='Toy', name='Cup', role='tp_new', target='0x402000', witness='a'),
              4: dict(source='slots', line='7', scope='Cup', name='tp_new', role='slot', target='0x402000', witness='b')}
    use = dict(module='Toy', member='Cup', spelling='Local', extended_kind='type', extended_target_va='0x900000',
               tp_new='0x402000', registration_va='a', script='toy', record_file_offset='10', member_offset='2')
    refs = {2: dict(source_line='2', export_line='7')}
    need(join(labels, refs, {2: use}) == ({'7': [2, 3]}, {'7': [2]}), 'synthetic relation')
    reject('slot-as-export', 'wrong registration tuple', lambda: join(labels, refs, {2: dict(use, registration_va='b')}))
    reject('drop-constructor', 'wrong registration tuple', lambda: join(labels, refs, {2: dict(use, tp_new='')}))
    reject('invent-export', 'invented resolution', lambda: join(labels, refs, {2: dict(use, member='CupZ')}))
    reject('stale-reference', 'wrong export relation', lambda: join(labels, {2: dict(refs[2], export_line='8')}, {2: use}))
    reject('wrong-source-line', 'wrong physical use line', lambda: join(labels, {2: dict(refs[2], source_line='3')}, {2: use}))
    reject('missing-context', 'missing context', lambda: join(labels, refs, {}))
    reject('duplicate-context', 'duplicate context', lambda: join(labels, {**refs, 3: refs[2]}, {2: use, 3: use}))
    gaps = [dict(start='0x402000', end_exclusive='0x402001')]
    targets = classify(labels, [], gaps)
    reject('gap-overlap', 'overlap or empty interval', lambda: classify(labels, [], gaps * 2))
    reject('type-code-alias', 'conflicting aliases', lambda: classify({**labels, 5: dict(labels[3], role='type')}, [], gaps))
    source = b'case 0x402000:\n// guest 0x402000 size=2 ops=3 kind=toy\n'
    sites = {'0x402000': (2, dict(va='0x402000', size='2', ops='3', kind='toy', owner='', mnemonic='toy', reason=''))}
    lines = positions(source, targets, sites)
    reject('nearby-case', 'missing named case', lambda: positions(source.replace(b'402000', b'402001'), targets, sites))
    reject('repeated-case', 'extra or duplicate source case', lambda: positions(source * 2, targets, sites))
    reject('wrong-kind', 'mismatched case metadata', lambda: positions(source.replace(b'toy', b'other'), targets, sites))
    reject('gap-as-active', 'case owner mismatch', lambda: record('active', 'toy', targets, sites, lines, []))
    record('methods', 'toy', targets, sites, lines, [])
    record('mixed', 'toy2', targets, sites, positions(b'\n' + source, targets, sites), [])
    expected = b'target\tstatus\towner\tactive\tmethods\thelpers\tmixed\n0x402000\tgap\t\t\t1\t\t2\n0x900000\tdata\t\t\t\t\t\n'
    need(project(targets) == expected, 'synthetic overlap')
    reject('collapsed-domain', 'target projection', lambda: exact(project(targets), expected.replace(b'1\t\t2', b'1\t\t')))
    return rejected


def exact(expected, actual):
    need(actual == expected, 'target projection')


def verify(a):
    need((a.baseline_sha, a.baseline_catalog_sha, a.baseline_index_sha) == (SITES, CATALOG, INDEX), 'wrong baseline')
    index = json.loads(pinned(a.baseline.parent / 'INDEX.json', INDEX))
    catalog = json.loads(pinned(a.baseline / 'generated.json', CATALOG))
    need(index['integrity']['generated/generated.json'] == CATALOG and catalog['files']['sites.tsv'] == SITES,
         'disconnected receipt')
    need(bool(a.post) == bool(a.post_sha), 'post requires an external pin')
    if a.post:
        post = json.loads(pinned(a.post / 'review/catalog.json', a.post_sha))
        need(post['linked_index'] == INDEX and post['source_manifest'] == COMPILER and
             post['scope'] == 'static-source-review' and post['schema'] == 1 and
             post['runtime_authority'] is False and post['observed_gameplay'] is False, 'post provenance')

    def review(rel, pin):
        if a.post:
            need(post['files'][rel] == pin, f'post pin drift: {rel}')
            pinned(a.post / 'review' / rel, pin)

    def active(rel):
        pin = catalog['files'][rel]
        if rel in ('functions.tsv', 'gaps.tsv'):
            review(rel, pin)
        if a.post and rel.startswith('bands/'):
            pinned(a.post / 'generated' / rel, pin)
        return pinned(a.baseline / rel, pin)

    runs = a.root / 'runs'
    inputs = []
    for rel, (path, pin) in TABLES.items():
        review(rel, pin)
        inputs.append(dict(enumerate(tsv(pinned(runs / path, pin)), 2)))
    labels, refs, uses = inputs
    export_labels, links = join(labels, refs, uses)
    targets = classify(labels, tsv(active('functions.tsv')), tsv(active('gaps.tsv')))
    sites = named_sites(active('sites.tsv'), targets)
    expected = {t for t, row in targets.items() if row['status'] in ('entry', 'unowned')}
    need(sites.keys() == expected, 'unexpected active set')
    bands, cases = defaultdict(dict), []
    for addr in targets:
        band = f'{int(addr, 16) & ~65535:08x}'
        if targets[addr]['status'] != 'data':
            bands[band][addr] = targets[addr]
    for band, requested in bands.items():
        path = 'bands/' + band + '.cpp'
        subset = {t: sites[t] for t in requested if t in sites}
        lines = positions(active(path), requested, subset)
        record('active', 'generated/' + path, targets, subset, lines, cases)
        if a.post:
            rel = 'bands/' + band + '.tsv'
            actual = named_sites(pinned(a.post / 'review' / rel, post['files'][rel]), requested)
            need({t: r for t, (_, r) in actual.items()} ==
                 {t: dict(r, line=lines[t]) for t, (_, r) in subset.items()}, f'wrong band projection {band}')
    for domain, (run, pin) in DETACHED.items():
        src = runs / run / 'sources'
        receipt = json.loads(pinned(src / 'manifest.json', pin))
        need(receipt['runtime_authority'] is False and receipt['linked'] is False, 'detached receipt')
        review(domain + '/manifest.json', pin)
        for rel in ('review.cpp', 'locations.tsv', 'sites.tsv'):
            review(domain + '/' + rel, receipt['files'][rel])
        raw = lambda rel: pinned(src / rel, receipt['files'][rel])
        all_sites = list(tsv(raw('sites.tsv')))
        local = {row['va']: (i, row) for i, row in enumerate(all_sites, 2)}
        need(len(local) == len(all_sites), 'duplicate detached VA')
        lines = positions(raw('review.cpp'), local, local)
        locs = list(tsv(raw('locations.tsv')))
        need(len(locs) == len(lines) and {r['pc']: r['line'] for r in locs} == lines, 'detached coordinates')
        record(domain, 'review/' + domain + '/review.cpp', targets, local, lines, cases)
    projection = project(targets)
    if a.post:
        exact(projection, pinned(a.post / 'review/targets.tsv', post['files']['targets.tsv']))

    def relation(r):
        return links.get(r['line'], []) if r['source'] == 'exports' else []

    def ids(values):
        return ','.join(map(str, values))

    roles = encode(['label_line', *labels[2], *TARGET[1:], 'export_context_lines'],
                   ([i, *r.values(), *(targets[r['target']][c] for c in TARGET[1:]), ids(relation(r))]
                    for i, r in labels.items()))
    contexts = encode(['source_line', 'export_line', 'label_lines', *uses[2]],
                      ([i, refs[i]['export_line'], ids(export_labels.get(refs[i]['export_line'], [])), *u.values()]
                       for i, u in uses.items()))
    coordinates = encode('target domain path case_line original_site_line kind mnemonic reason'.split(), cases)
    queries = []
    for selector, values in [('--scope', ['EnterOfflineWorld', '_spawnAvatarInNewSpace', 'RaceInfo._setup', 'start']),
                             ('--name', ['BigWorld.player', 'BigWorld.cancelCallback', 'BigWorld.FullScreenApsectRatio',
                                         'Math.Vector3', 'BigWorld.Entity', 'Physics.teleport', 'Entity.base']),
                             ('--va', ['0x6e0680', '0x6ead90', '0x721040', '0x7ed5f0', '0x660ef0', '0x814d30'])]:
        queries.extend(fixture(selector, v, labels, refs, uses, targets) for v in values)
    aliases = defaultdict(list)
    for r in labels.values():
        aliases[r['target']].append(r)
    controls_result = controls()
    evidence = {'targets.tsv': projection, 'roles.tsv': roles, 'contexts.tsv': contexts, 'cases.tsv': coordinates,
                'queries.json': dump(queries), 'controls.json': dump(controls_result)}
    report = dict(scope='static-source-review', runtime_authority=False, observed_gameplay=False,
                  pins=dict(index=INDEX, generated=CATALOG, sites=SITES, post=a.post_sha),
                  evidence={key: digest(data) for key, data in evidence.items()},
                  labels=len(labels), names=len(set(map(name, labels.values()))), targets=len(targets),
                  aliases=sum(len(v) > 1 for v in aliases.values()),
                  cross_table_aliases=sum(len({r['source'] for r in v}) > 1 for v in aliases.values()),
                  status=Counter(r['status'] for r in targets.values()),
                  domains=Counter('+'.join(d for d in DOMAINS if r[d]) or 'none' for r in targets.values()),
                  roles=Counter(r['source'] + '/' + r['role'] for r in labels.values()),
                  contexts=len(uses), spellings=sum(binding(u) != u['spelling'] for u in uses.values()),
                  export_lines=len(links), resolved=sum(map(len, links.values())),
                  unresolved={i: binding(uses[i]) for i, ref in refs.items() if not ref['export_line']},
                  case_bands=len(bands), case_contacts=len(cases),
                  context_kinds=Counter(u['extended_kind'] for u in uses.values()),
                  constructor_contexts=sum(bool(u['tp_new']) for u in uses.values()),
                  queries={q['selector'][1]: [len(q['label_lines']), q['references']] for q in queries},
                  controls_rejected=len(controls_result))
    if a.emit:
        for key, data in evidence.items():
            (a.emit / key).write_bytes(data)
    return report


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path('.'))
    parser.add_argument('--baseline', type=Path, required=True)
    parser.add_argument('--baseline-sha', required=True)
    parser.add_argument('--baseline-catalog-sha', required=True)
    parser.add_argument('--baseline-index-sha', required=True)
    parser.add_argument('--post', type=Path)
    parser.add_argument('--post-sha')
    parser.add_argument('--emit', type=Path, help='optional existing evidence directory')
    try:
        print(json.dumps(verify(parser.parse_args()), sort_keys=True, indent=2))
    except (ValueError, OSError, KeyError) as exc:
        parser.error(str(exc))
