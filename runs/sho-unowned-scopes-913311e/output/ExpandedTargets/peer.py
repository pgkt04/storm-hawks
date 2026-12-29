"""Compare only inert data released by BodyReadback against ExpandedTargets and fixed evidence."""
import argparse
from collections import Counter, defaultdict
import csv
import hashlib
import io
import json
from pathlib import Path


BASE = '60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290'
DOMAINS = ['active', 'methods', 'helpers', 'mixed']


def check(ok, name):
    if not ok:
        raise ValueError(name)


def read(path):
    return json.loads(path.read_bytes())


def checked(path, pin):
    raw = path.read_bytes()
    check(hashlib.sha256(raw).hexdigest() == pin, str(path))
    return raw


def rows(raw):
    return list(csv.DictReader(io.StringIO(raw.decode('utf8')), delimiter='\t'))


def contexts(root, catalog, physical, origin):
    paths = {'labels.tsv': 'runs/sho-source-labels-913311e/labels.tsv',
             'refs.tsv': 'runs/sho-source-labels-913311e/refs.tsv',
             'uses.tsv': 'runs/sho-wave1-913311e/output/ApiReach/sites.tsv'}
    tables = {}
    for name, rel in paths.items():
        pin = catalog['files'][name]
        tables[name] = rows(checked(root / rel, pin))
        check(origin['original'][name] == dict(path=rel, sha256=pin), name)
    check(physical['labels'] == tables['labels.tsv'], 'all labels')
    exports = defaultdict(set)
    for x in tables['labels.tsv']:
        if x['source'] == 'exports':
            exports[x['line']].add((x['scope'], x['name'], x['role'], x['target'], x['witness']))
    items, names = [], []
    for i, (u, r) in enumerate(zip(tables['uses.tsv'], tables['refs.tsv'], strict=True), 2):
        check(str(i) == r['source_line'], i)
        rec = r['export_line']
        actual = set()
        if u['extended_kind'] != 'unknown':
            actual.add((u['module'], u['member'], u['extended_kind'], u['extended_target_va'], u['registration_va']))
        if u['tp_new']:
            actual.add((u['module'], u['member'], 'tp_new', u['tp_new'], u['registration_va']))
        check(bool(rec) == bool(actual) and actual == exports.get(rec, set()), i)
        item = dict(source_line=i, export_line=rec)
        for field in ('script', 'qualified_scope', 'line', 'record_file_offset', 'spelling', 'member_offset', 'call_offset', 'candidate_phases'):
            item[field] = u[field]
        items.append(item)
        names.append(u['module'] + '.' + u['member'])
    check(items == physical['uses'] and names == physical['use_names'], 'all reference records')
    check(origin['kinds'] == Counter(u['extended_kind'] for u in tables['uses.tsv']) and
          origin['constructor_contexts'] == sum(bool(u['tp_new']) for u in tables['uses.tsv']) and
          origin['export_record_lines'] == len({r['export_line'] for r in items} - {''}) and
          origin['references'] == len(items), 'origin counts')
    return items


def compare_selectors(physical, records, peer, fixtures, uses):
    check(records.keys() == peer.keys(), 'selector keys')
    for key, expected in records.items():
        data = peer[key]
        for field in ('labels', 'targets'):
            check([physical[field][i] for i in data[field]] == expected[field], (key, field))
        ref = [uses[i] for i in data['references']]
        check(len(ref) == expected['references'] and [x for x in ref if x['export_line']] == expected['uses'] and
              [x for x in ref if not x['export_line']] == expected['unresolved'], (key, 'refs'))
        h = hashlib.sha256(json.dumps(ref, separators=(',', ':')).encode('ascii')).hexdigest()
        check(h == data['reference_sha256'], (key, 'ref SHA'))
        check(expected['roots'] == data['roots'] and expected['case_sha256'] == data['case_sha256'] and
              {k: v for k, v in expected['counts'].items() if v} == data['counts'], (key, 'cases'))
    for key, result in fixtures.items():
        expected = records[key]
        for field in ('labels', 'targets', 'uses', 'references', 'unresolved'):
            check(result[field] == expected[field], (key, field))
        check(result['runtime_authority'] is False and result['observed_gameplay'] is False and
              result['linked_index'] == physical['linked_index'] and result['scope'] == 'static source only', key)
        vectors = [r for addr in expected['roots'] for r in physical['cases'][addr]]
        vectors.sort(key=lambda r: (DOMAINS.index(r[0]), int(r[1], 16)))
        check(vectors == result['cases'], (key, 'fixture'))


def examples(project, catalog, owners, examples):
    source = json.loads(checked(project / 'source-manifest.json', catalog['source_manifest']))['files']
    by_band = set()
    for va in examples:
        for interval in owners[va]['inclusive_ranges'].split(';'):
            lo, hi = map(lambda x: int(x, 16), interval.split('-'))
            by_band.update(range(lo >> 16, (hi >> 16)+1))
    result = defaultdict(list)
    for band in sorted(by_band):
        stem = 'bands/%04x0000' % band
        path = 'generated/' + stem + '.cpp'
        lines = checked(project / path, source[path]).decode('ascii').splitlines()
        for x in rows(checked(project / 'review' / (stem + '.tsv'), catalog['files'][stem + '.tsv'])):
            if x['owner'] not in examples:
                continue
            line = int(x['line'])
            check(lines[line-1] == 'case ' + x['va'] + ':' and
                  lines[line] == '// guest {va} size={size} ops={ops} kind={kind}'.format(**x), x)
            result[x['owner']].append(['active', x['va'], path, line, x['kind'], x['owner'], lines[line+1]])
    check(result == examples and all(len(v) == int(owners[k]['instructions']) for k, v in result.items()), 'owner examples')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', required=True, type=Path)
    parser.add_argument('--peer', required=True, type=Path)
    args = parser.parse_args()
    own = Path(__file__).parent
    project = args.root / 'runs/sho-readable-913311e/project'
    catalog = json.loads(checked(project / 'review/catalog.json', BASE))
    targets = rows(checked(project / 'review/targets.tsv', catalog['files']['targets.tsv']))
    owners = {hex(int(x['entry_va'], 16)): x for x in rows(checked(project / 'review/functions.tsv', catalog['files']['functions.tsv']))}
    roots = read(own / 'roots.json')
    records = {mode + ':' + key: rec for mode, bucket in read(own / 'fixtures.json').items() for key, rec in bucket.items()}
    physical = read(args.peer / 'physical.json')
    check(physical['linked_index'] == catalog['linked_index'] and physical['targets'] == targets, 'physical targets')
    check(physical['fields'] == 'domain va path line kind owner statement'.split(), 'case columns')
    complete = dict(roots)
    complete.update({x['target']: [] for x in targets if x['status'] == 'data'})
    check(complete == physical['cases'], 'root-by-root vectors')
    uses = contexts(args.root, catalog, physical, read(args.peer / 'context-origin.json'))
    fixtures = read(args.peer / 'fixtures.json')
    compare_selectors(physical, records, read(args.peer / 'selectors.json'), fixtures, uses)
    boundaries = read(args.peer / 'boundaries.json')
    check({k: v['roots'] for k, v in records.items() if not any(v['counts'].values())} ==
          boundaries['empty_case_exact_selectors'], 'empty cases')
    check(not records.keys() & set(boundaries['unknown_exact_selectors']), 'unknown selectors')
    for va, data in boundaries['non_roots'].items():
        check(va not in owners and va not in complete and not data['applicable_extent_roots'], va)
        literal = [dict(domain=d, path=path, line=line, owner=owner,
                        **({'kind': kind} if d == 'active' else {'packet': packet}))
                   for packet, rows in roots.items() for d, pc, path, line, kind, owner, _ in rows if pc == va]
        check(literal == data['exact_nonexpanded_cases'], va)
    extras = read(args.peer / 'owner-examples.json')
    examples(project, catalog, owners, extras)
    print(json.dumps(dict(status='OK', physical_rows=sum(map(len, roots.values())), roots=len(complete),
                          selectors=len(records), explicit=len(fixtures), contexts=len(uses),
                          empty=len(boundaries['empty_case_exact_selectors']), nonroots=len(boundaries['non_roots']),
                          extra_owners={k: len(v) for k, v in extras.items()}), sort_keys=True))


if __name__ == '__main__':
    main()
