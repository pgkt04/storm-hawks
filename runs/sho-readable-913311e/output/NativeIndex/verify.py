"""W47 static target and binding oracle. No project code is imported or run."""
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import csv
from hashlib import sha256
from io import BytesIO, StringIO
import json
from pathlib import Path
import re
import stat
import sys

INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
CAT = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
SITES = '50afa59df0828cb3e28829b9f4a0720a8f43682e48beec0584f023c84229320d'
SRC = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
LABEL_PINS = {
    'labels.tsv': '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27',
    'refs.tsv': '5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73',
    'uses.tsv': 'b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627',
}
OVERLAYS = {
    'methods': ('detached-methods', '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'),
    'helpers': ('motion-helpers', '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'),
    'mixed': ('mixed-tails', 'a75b758b0d3fcb320c19dfac468cd48a710b9923c50fc4694797b427d38b5ae1'),
}
TEXT = (0x401000, 0x8a37f7)
LABEL = 'source line scope name role target witness'.split()
REF = 'source_line export_line'.split()
USE = ('script record_file_offset qualified_scope candidate_phases line load_offset member_offset '
       'origin spelling module member call_offset W0_registrar_va W0_role W0_candidate_va '
       'extended_kind extended_target_va tp_new registration_va').split()
SITE = 'va size ops owner mnemonic kind target reason'.split()
TARGET = ['target', 'status', 'owner', 'active', *OVERLAYS]
FIXTURES = [('scope', s) for s in ('EnterOfflineWorld', '_spawnAvatarInNewSpace', 'RaceInfo._setup', 'start')] + [
    ('name', s) for s in ('BigWorld.player', 'BigWorld.cancelCallback', 'Math.Vector3',
                            'BigWorld.FullScreenApsectRatio', 'Entity.base', 'Math.Vector3.tp_new')] + [
    ('va', s) for s in ('0x6e0680', '0x6ead90', '0x721040', '0x7ed5f0', '0x660ef0', '0xa135c8', '0x43d430')]
CASE = re.compile(rb'^case (0x[0-9a-f]+):$', re.M)
MARK = re.compile(rb'\n// guest (0x[0-9a-f]+) size=([0-9]+) ops=([0-9]+) kind=([a-z-]+)\n')


def require(ok, msg):
    if not ok:
        raise ValueError(msg)


def digest(data):
    return sha256(data).hexdigest()


def exact(path, expected):
    data = path.read_bytes()
    require(digest(data) == expected, f'digest mismatch: {path}')
    return data


def table(data, columns=None):
    reader = csv.DictReader(StringIO(data.decode('ascii'), newline=''), delimiter='\t', strict=True)
    if columns is not None:
        require(reader.fieldnames == columns, 'table header mismatch')
    for row in reader:
        require(None not in row and None not in row.values(), 'ragged TSV')
        yield row


def tsv(columns, rows):
    stream = StringIO(newline='')
    writer = csv.DictWriter(stream, fieldnames=columns, delimiter='\t', lineterminator='\n')
    writer.writeheader()
    writer.writerows(rows)
    return stream.getvalue().encode('ascii')


def pretty(item):
    return (json.dumps(item, ensure_ascii=True, indent=2, sort_keys=True) + '\n').encode('ascii')


def index_inputs(a, runs):
    require((a.baseline_sha, a.baseline_catalog_sha, a.baseline_index_sha) == (SITES, CAT, INDEX),
            'unexpected W45 input pin')
    index = json.loads(exact(a.baseline.parent / 'INDEX.json', INDEX))
    require(index['integrity']['generated/generated.json'] == CAT, 'unlinked W45 catalog')
    files = json.loads(exact(a.baseline / 'generated.json', CAT))['files']
    require(files['sites.tsv'] == SITES, 'unlinked W45 site index')
    source = json.loads(exact(runs / 'sho-native-fields-913311e/source-manifest.json', SRC))
    require(source['snapshot_index_sha256'] == INDEX, 'source manifest points to another snapshot')
    return files, source['files']


def role_join(labels, refs, uses):
    refs = list(refs)
    require(len(refs) == len(uses), 'use/reference count mismatch')
    by_export = defaultdict(list)
    by_name = defaultdict(set)
    role_keys = set()
    for row in labels:
        key = row['source'], row['line'], row['role']
        require(key not in role_keys, 'duplicate role identity')
        role_keys.add(key)
        if row['source'] == 'exports':
            by_export[row['line']].append(row)
            by_name[row['scope'], row['name']].add(row['line'])
    contexts = []
    keys = set()
    for i, (ref, use) in enumerate(zip(refs, uses, strict=True), 2):
        require(ref['source_line'] == str(i), 'use/reference physical line mismatch')
        loc = use['script'], use['record_file_offset'], use['member_offset']
        require(loc not in keys, 'duplicate script context coordinate')
        keys.add(loc)
        line = ref['export_line']
        matched = by_export.get(line, [])
        if line:
            require(bool(matched), 'missing referenced export')
            expected = {use['extended_kind']: use['extended_target_va']}
            if use['tp_new']:
                require(use['extended_kind'] == 'type', 'constructor role attached to non-type use')
                expected['tp_new'] = use['tp_new']
            actual = {r['role']: r['target'] for r in matched}
            require(actual == expected, 'resolved export role/address mismatch')
            require(all((r['scope'], r['name'], r['witness']) ==
                        (use['module'], use['member'], use['registration_va']) for r in matched),
                    'resolved export name/witness mismatch')
        else:
            require(not matched and not by_name.get((use['module'], use['member'])) and
                    use['extended_kind'] == 'unknown' and not any(use[k] for k in
                    ('extended_target_va', 'tp_new', 'registration_va')), 'invented or hidden resolution')
        contexts.append({**ref, **use})
    return contexts


def classify(labels, functions, gaps, text=TEXT):
    segments = []
    thunks = set()
    for row in functions:
        entry = int(row['entry_va'], 16)
        if row['thunk'] == '1':
            thunks.add(entry)
        inside = False
        for part in row['inclusive_ranges'].split(';'):
            lo, hi = (int(t, 16) for t in part.split('-'))
            inside |= lo <= entry <= hi
            segments.append((lo, hi + 1, entry))
        require(inside, 'entry outside its owner ranges')
    segments.extend((int(r['start'], 16), int(r['end_exclusive'], 16), None) for r in gaps)
    segments.sort(key=lambda x: x[0])
    starts = []
    last = 0
    for lo, hi, _ in segments:
        require(last <= lo < hi, 'empty or overlapping owner/gap intervals')
        last = hi
        starts.append(lo)
    results = {}
    for r in labels:
        t = r['target']
        addr = int(t, 16)
        require(hex(addr) == t, 'noncanonical target')
        data = r['role'] == 'type'
        if t in results:
            require(data == (results[t]['status'] == 'data'), 'one target marked code and data')
            continue
        pos = bisect_right(starts, addr) - 1
        hit = segments[pos] if pos >= 0 and addr < segments[pos][1] else None
        owner = hit[2] if hit else None
        in_text = text[0] <= addr < text[1]
        if data:
            require(not in_text, 'type in code interval')
            kind = 'data'
        elif not in_text:
            kind = 'outside'
        elif hit is None:
            kind = 'unowned'
        elif owner is None:
            kind = 'gap'
        elif owner == addr:
            kind = 'thunk' if addr in thunks else 'entry'
        else:
            kind = 'interior'
        results[t] = dict(target=t, status=kind, owner=hex(owner) if owner is not None else '',
                          active='', methods='', helpers='', mixed='')
    return dict(sorted(results.items(), key=lambda kv: int(kv[0], 16)))


def site_subset(raw, wanted, columns=SITE):
    stream = BytesIO(raw)
    require(stream.readline() == ('\t'.join(columns) + '\n').encode('ascii'), 'site header mismatch')
    subset = {}
    for line in stream:
        t = line[:line.find(b'\t')]
        if t in wanted:
            row = line.rstrip(b'\n').decode('ascii').split('\t')
            require(len(row) == len(columns) and row[0] not in subset, 'ragged or duplicate selected site')
            subset[row[0]] = dict(zip(columns, row, strict=True))
    return subset


def named_cases(raw, wanted):
    result = {}
    pos, line = 0, 1
    for hit in CASE.finditer(raw):
        addr = hit[1]
        if addr not in wanted:
            continue
        tag = MARK.match(raw, hit.end())
        require(tag is not None and tag[1] == addr, 'physical case/comment do not agree')
        t = addr.decode('ascii')
        require(t not in result, 'duplicate selected case in one domain')
        line += raw.count(b'\n', pos, hit.start())
        pos = hit.start()
        result[t] = (str(line), *(g.decode('ascii') for g in tag.groups()[1:]))
    return result


def attach(rows, cases, sites, domain, locator=None):
    require(cases.keys() == sites.keys(), f'{domain}: cases/sites disagree')
    if locator is not None:
        require(locator == {t: val[0] for t, val in cases.items()}, f'{domain}: wrong physical coordinate')
    for t, (line, size, ops, kind) in cases.items():
        s = sites[t]
        require((size, ops, kind) == (s['size'], s['ops'], s['kind']), f'{domain}: wrong site marker at {t}')
        if domain == 'active':
            require(rows[t]['owner'] == s['owner'], f'{domain}: site owner differs from interval at {t}')
        rows[t][domain] = line
    if domain == 'active':
        for t, row in rows.items():
            require(bool(row['active']) == (row['status'] in {'entry', 'unowned', 'interior', 'thunk'}),
                    'named code/absence not corroborated at ' + t)


def project(a, runs):
    files, compiled = index_inputs(a, runs)
    roots = {d: runs / 'sho-source-labels-913311e' / d for d in ('labels.tsv', 'refs.tsv')}
    roots['uses.tsv'] = runs / 'sho-wave1-913311e/output/ApiReach/sites.tsv'
    labels, refs, uses = (list(table(exact(roots[p], LABEL_PINS[p]), cols)) for p, cols in
                          [('labels.tsv', LABEL), ('refs.tsv', REF), ('uses.tsv', USE)])
    contexts = role_join(labels, refs, uses)
    rows = classify(labels, table(exact(a.baseline / 'functions.tsv', files['functions.tsv'])),
                    table(exact(a.baseline / 'gaps.tsv', files['gaps.tsv'])))
    wanted = {t.encode('ascii') for t in rows}
    sites = site_subset(exact(a.baseline / 'sites.tsv', SITES), wanted)
    projects = {}; review_pins = dict(LABEL_PINS)
    review_pins.update({f: files[f] for f in ('functions.tsv', 'gaps.tsv')})
    bands = defaultdict(set)
    for t in rows:
        n = int(t, 16)
        if TEXT[0] <= n < TEXT[1]:
            bands[f'bands/{n & ~0xffff:08x}.cpp'].add(t.encode('ascii'))
    cases = {}
    for band, subset in bands.items():
        key = 'generated/' + band
        require(compiled[key] == files[band], 'compiled band differs from W45 catalog')
        body = exact(a.baseline / band, files[band])
        cases.update(named_cases(body, subset))
        projects[key] = files[band]
    attach(rows, cases, sites, 'active')
    for dom, (snap, pin) in OVERLAYS.items():
        path = runs / f'sho-{snap}-913311e' / 'sources'
        manifest = json.loads(exact(path / 'manifest.json', pin))
        require(manifest['linked'] is False and manifest['runtime_authority'] is False, 'linked review domain')
        review_pins[dom + '/manifest.json'] = pin
        f = manifest['files']
        for name in ('review.cpp', 'locations.tsv', 'sites.tsv'):
            review_pins[dom + '/' + name] = f[name]
        loc = {}
        for r in table(exact(path / 'locations.tsv', f['locations.tsv']), ['entry', 'end', 'pc', 'line']):
            if r['pc'] in rows:
                require(r['pc'] not in loc, 'duplicate named domain coordinate')
                loc[r['pc']] = r['line']
        projection = named_cases(exact(path / 'review.cpp', f['review.cpp']), wanted)
        attach(rows, projection, site_subset(exact(path / 'sites.tsv', f['sites.tsv']), wanted), dom, loc)
    return labels, contexts, rows, projects, review_pins, sites, bands


def query(labels, contexts, rows, field, value):
    if field == 'scope':
        selected = [c for c in contexts if c['qualified_scope'] == value]
        exports = {c['export_line'] for c in selected if c['export_line']}
        hits = [r for r in labels if r['source'] == 'exports' and r['line'] in exports]
    else:
        if field == 'va':
            hits = [r for r in labels if r['target'] == value]
        elif field == 'name':
            hits = [r for r in labels if r['scope'] + '.' + r['name'] == value]
        else:
            raise ValueError('unknown selector')
        exports = {r['line'] for r in hits if r['source'] == 'exports'}
        selected = [c for c in contexts if c['export_line'] in exports or
                    (not c['export_line'] and field == 'name' and c['module'] + '.' + c['member'] == value)]
    require(bool(hits or selected), 'no exact name, target or context')
    targets = {r['target'] for r in hits}
    return dict(selector={field: value}, labels=hits, targets=[r for t, r in rows.items() if t in targets],
                contexts=selected, unresolved_source_lines=[int(c['source_line']) for c in selected if not c['export_line']])


def cli_fixture(q, body=False):
    ((field, value),) = q['selector'].items()
    result = dict(scope='static source only', linked_index=INDEX, runtime_authority=False, observed_gameplay=False,
                  labels=q['labels'], targets=q['targets'], references=len(q['contexts']))
    fields = ['export_line', 'script', 'qualified_scope', 'line', 'record_file_offset', 'spelling', 'member_offset',
              'call_offset', 'candidate_phases']
    uses = [{**{k:c[k] for k in fields}, 'source_line':int(c['source_line'])} for c in q['contexts']]
    result['unresolved'] = [r for r in uses if not r['export_line']]
    if not body:
        result['uses'] = [r for r in uses if r['export_line']]
    argv = ['--body' if body else '--' + field, value]
    if not body and field != 'scope':
        argv.append('--uses')
    fixture = dict(argv=argv, expected_fields=result, absent_fields=['uses'] if body else [])
    if not body:
        coords = []
        for target in q['targets']:
            t = target['target']
            for d in TARGET[3:]:
                if target[d]:
                    path = (f'generated/bands/{int(t,16) & ~0xffff:08x}.cpp' if d=='active'
                            else f'review/{d}/review.cpp')
                    coords.append(dict(va=t, domain=d, path=path, line=int(target[d])))
        fixture['case_coordinates'] = coords
    return fixture


def match_response(actual, fixture):
    # Strict equality on this verifier's fields. Full case bodies and kernel definitions belong to their own oracles.
    for key, value in fixture['expected_fields'].items():
        # JSON encoding also disallows bool/int equality e.g. false for zero references.
        require(pretty(actual[key]) == pretty(value), 'candidate output differs: ' + key)
    require(not any(k in actual for k in fixture['absent_fields']), 'unexpected output field')
    if 'case_coordinates' in fixture:
        cols = ['domain','va','path','line']
        coords = sorted(pretty({k:r[k] for k in cols}) for r in actual['cases'])
        require(coords == sorted(pretty(r) for r in fixture['case_coordinates']),
                'candidate output lost, duplicated, or misplaced a source-domain case')


def contained(root, rel):
    # Only called with relative keys independently generated from pinned inputs.
    p = root
    for piece in [None, *Path(rel).parts]:
        if piece is not None:
            require(piece not in ('', '.', '..') and not Path(piece).anchor, 'unsafe post path')
            p = p / piece
        st = p.lstat()
        require(not stat.S_ISLNK(st.st_mode) and not (getattr(st, 'st_file_attributes', 0) & 0x400),
                'redirected post path: ' + str(p))
    require(stat.S_ISREG(st.st_mode), 'not a regular post file')
    return p


def check_named_partition(raw, selected, expected_sites, rows):
    actual = site_subset(raw, selected, [*SITE, 'line'])
    expected = {s: {**expected_sites[s], 'line': rows[s]['active']} for b in selected
                if (s := b.decode('ascii')) in expected_sites}
    require(actual == expected, 'post band rows/physical lines differ at named target(s)')


def post_check(root, pin, targets, projects, review_pins, sites, bands, rows):
    cat = json.loads(exact(contained(root, 'review/catalog.json'), pin))
    require(cat['schema'] == 1 and cat['scope'] == 'static-source-review' and cat['linked_index'] == INDEX and
            cat['source_manifest'] == SRC and cat['runtime_authority'] is False and cat['observed_gameplay'] is False,
            'unexpected review metadata')
    for key, expected in projects.items():
        exact(contained(root, key), expected)
    for key, expected in {**review_pins, 'targets.tsv': digest(targets)}.items():
        require(cat['files'][key] == expected, 'wrong catalog digest for ' + key)
        exact(contained(root, 'review/' + key), expected)
    for band, selected in bands.items():
        key = band.removesuffix('.cpp') + '.tsv'
        raw = exact(contained(root, 'review/' + key), cat['files'][key])
        check_named_partition(raw, selected, sites, rows)


def controls():
    outcomes = {}
    def reject(key, fn):
        try:
            fn()
        except ValueError as err:
            outcomes[key] = str(err)
            return
        raise ValueError('invented adverse control accepted: ' + key)

    # Invented numeric labels only; no real C++ or guest instructions are evaluated.
    l = [dict(source='exports', line='2', name='Handle', scope='Toy', target='0x100', witness='0x62', role='tp_new'),
         dict(source='exports', line='2', name='Handle', scope='Toy', target='0x250', witness='0x62', role='type'),
         dict(source='slots', line='2', name='slot', scope='Handle', target='0x100', witness='0x81', role='slot')]
    u = dict(script='toy', qualified_scope='scene', record_file_offset='1', member_offset='2', spelling='alias',
             module='Toy', member='Handle', extended_kind='type', tp_new='0x100', extended_target_va='0x250',
             registration_va='0x62')
    refs = [dict(source_line='2', export_line='2')]
    join = role_join(l, refs, [u])
    fr = [dict(entry_va='0100', thunk='0', inclusive_ranges='00f0-00f4;0100-0101')]
    g = [dict(start='0x102', end_exclusive='0x104')]
    extra = [dict(target=t, role='method') for t in ('0xf1', '0xf5', '0x102', '0x104', '0x200')]
    rows = classify(l + extra, fr, g, text=(0xf0, 0x200))
    ordered = [(t, r['status'], r['owner']) for t,r in rows.items()]
    require(ordered == [('0xf1','interior','0x100'), ('0xf5','unowned',''), ('0x100','entry','0x100'),
                        ('0x102','gap',''), ('0x104','unowned',''), ('0x200','outside',''), ('0x250','data','')],
            'invented interval boundary outcome')
    outcomes['inclusive_fragment_before_entry_and_exclusive_end'] = ordered
    require([r['role'] for r in query(l, join, rows, 'scope', 'scene')['labels']] == ['tp_new', 'type'],
            'type use leaked to unrelated slot with same source row')
    require(query(l,join,rows,'name','Handle.slot')['contexts'] == [] and len(query(l,join,rows,'va','0x100')['labels']) == 2,
            'alias or export-line identity lost')
    outcomes['alias_and_scope'] = 'two labels by shared VA; type scope has type and constructor only; slot name has zero contexts'
    reject('fuzzy_casefolded_name', lambda: query(l, join, rows, 'name', 'Toy.handle'))
    reject('short_scope_suffix', lambda: query(l, join, rows, 'scope', 'ene'))
    reject('row_permutation', lambda: role_join(l, [dict(source_line='3',export_line='2')], [u]))
    reject('missing_reference', lambda: role_join(l, [], [u]))
    reject('duplicate_context',lambda: role_join(l, refs + [dict(source_line='3', export_line='2')], [u,u]))
    reject('unresolved_manufactured', lambda: role_join(l,[dict(source_line='2',export_line='')],[u]))
    reject('wrong_export',lambda: role_join(l,[dict(source_line='2',export_line='3')],[u]))
    reject('role_substitution', lambda: role_join(l,refs,[{**u,'tp_new':'0x250'}]))
    reject('witness_substitution',lambda: role_join(l,refs,[{**u,'registration_va':'0x63'}]))
    reject('substituted_namespace',lambda: role_join(l,refs,[{**u,'module':'Other'}]))
    reject('duplicate_role_identity',lambda: role_join(l + [l[0]], refs,[u]))
    reject('data_code_collision', lambda: classify(l + [dict(target='0x250',role='method')],fr,g,text=(0xf0,0x200)))
    reject('owner_gap_overlap', lambda: classify(l,fr,[dict(start='0x101',end_exclusive='0x105')],text=(0xf0,0x200)))
    def marker(n):
        return (f'case {n}:\n// guest {n} size=1 ops=0 kind=sample\n').encode('ascii')
    case = marker('0x100'); w = {b'0x100'}; s = {'0x100': dict(size='1',ops='0',kind='sample',owner='0x100')}
    x = {t:dict(r) for t,r in rows.items() if t=='0x100'}
    for dom,n in [('active', 2), ('methods', 4), ('mixed', 6)]:
        projection = named_cases(b'\n' * (n-1) + case, w)
        attach(x, projection, s, dom, {'0x100': str(n)})
    require(x['0x100'] == dict(target='0x100',status='entry',owner='0x100',active='2',methods='4',helpers='',mixed='6'),
            'invented overlap collapse')
    outcomes['distinct_domain_positions'] = x['0x100']
    reject('off_by_one_coordinate', lambda: attach(x, named_cases(case,w), s, 'mixed', {'0x100':'2'}))
    reject('neighbor_case', lambda: attach(x,named_cases(marker('0x101'),w),s,'methods'))
    reject('duplicate_case',lambda:named_cases(case + case,w))
    reject('comment_only',lambda:attach(x,named_cases(b'// ' + case,w),s,'active'))
    reject('mismatched_case_marker',lambda:named_cases(case.replace(b'guest 0x100',b'guest 0x101'),w))
    reject('mismatched_literal_kind',lambda:attach(x,named_cases(case,w),{'0x100':{**s['0x100'],'kind':'other'}},'methods'))
    reject('mismatched_active_owner',lambda:attach(x,named_cases(case,w),{'0x100':{**s['0x100'],'owner':''}},'active'))
    site_row = dict(va='0x100', size='1', ops='0', owner='0x100', mnemonic='EXAMPLE', kind='sample', target='', reason='')
    projected = {**site_row, 'line': '2'}
    check_named_partition(tsv([*SITE,'line'],[projected]), w, {'0x100':site_row}, x)
    reject('active_partition_wrong_line', lambda:check_named_partition(tsv([*SITE, 'line'],[{**projected,'line':'3'}]),
                                                                       w, {'0x100':site_row}, x))
    reject('active_partition_hides_gap', lambda:check_named_partition(tsv([*SITE,'line'],[projected]), w, {}, x))
    f = {'expected_fields':{'references':0, 'labels':[{'role':'type'}, {'role':'tp_new'}]},
         'absent_fields':[], 'case_coordinates':[dict(domain='methods',va='0x100',path='review/methods/review.cpp',line=2)]}
    good = dict(**f['expected_fields'], cases=f['case_coordinates'])
    match_response(good, f)
    reject('cli_bool_not_count',lambda:match_response({**good,'references':False}, f))
    reject('cli_alias_erasure',lambda:match_response({**good,'labels':[{'role':'type'}]}, f))
    reject('cli_detached_case_dropped',lambda:match_response({**good,'cases':[]}, f))
    return outcomes


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', type=Path, required=True)
    p.add_argument('--baseline',type=Path, required=True)
    for arg in ('--baseline-sha','--baseline-catalog-sha','--baseline-index-sha'):
        p.add_argument(arg, required=True)
    p.add_argument('--post',type=Path); p.add_argument('--post-sha')
    choice = p.add_mutually_exclusive_group()
    choice.add_argument('--scope', help='exact original script scope; print the full oracle JSON')
    choice.add_argument('--name', help='exact registered name or unresolved script name')
    choice.add_argument('--va', type=lambda s: hex(int(s, 0)), help='all role aliases at this numeric target')
    choice.add_argument('--body', type=lambda s: hex(int(s,0)), help='exact registered body; role/context fields only')
    p.add_argument('--check-response', help='check captured candidate query JSON (or - for stdin); requires a lookup')
    p.add_argument('--emit',type=Path, help='existing private evidence directory')
    a = p.parse_args()
    require((a.post is None) == (a.post_sha is None), '--post requires independent --post-sha and vice versa')
    a.baseline = a.root / a.baseline
    labels, contexts, rows, projects, review_pins, sites, bands = project(a, a.root/'runs')
    checked_controls = controls()
    target_bytes = tsv(TARGET, rows.values())
    if a.post is not None:
        post_check(a.root/a.post, a.post_sha, target_bytes, projects, review_pins, sites, bands, rows)
    for k in ('scope', 'name', 'va', 'body'):
        if (v := getattr(a, k)) is not None:
            require(a.emit is None, '--emit is for complete materialization, not individual lookups')
            item = cli_fixture(query(labels, contexts, rows, 'va' if k=='body' else k, v), body=k=='body')
            if a.check_response is not None:
                raw = sys.stdin.buffer.read() if a.check_response == '-' else Path(a.check_response).read_bytes()
                match_response(json.loads(raw), item)
                print(json.dumps({'status':'OK','argv':item['argv'],'json_sha256':digest(raw)}))
            else:
                sys.stdout.buffer.write(pretty(item))
            return
    require(a.check_response is None, '--check-response requires one lookup selector')
    fixtures = [query(labels, contexts, rows, k, v) for k,v in FIXTURES]
    cli = [cli_fixture(f) for f in fixtures]
    cli.append(cli_fixture(query(labels, contexts, rows, 'va', '0x43d430'), body=True))
    counts = Counter(c['export_line'] for c in contexts if c['export_line'])
    aliases = [dict(label_line=i, **r, **{k:v for k,v in rows[r['target']].items() if k!='target'},
                    context_count=counts[r['line']] if r['source']=='exports' else 0) for i,r in enumerate(labels,2)]
    roles_by_export = defaultdict(list)
    for r in aliases:
        if r['source']=='exports':
            roles_by_export[r['line']].append(str(r['label_line']))
    joins = [dict(**c, label_lines=','.join(roles_by_export[c['export_line']])) for c in contexts]
    files = {'targets.tsv':target_bytes, 'aliases.tsv':tsv(['label_line',*LABEL,*TARGET[1:],'context_count'],aliases),
             'contexts.tsv':tsv([*REF,*USE,'label_lines'],joins), 'fixtures.json':pretty(fixtures),
             'cli.json':pretty(cli), 'controls.json':pretty(checked_controls)}
    nr = Counter(x['target'] for x in labels)
    summary = dict(scope='static-source-review', runtime_authority=False, observed_gameplay=False,
        labels=len(labels),distinct_targets=len(rows),alias_targets=sum(n>1 for n in nr.values()),
        cross_source_alias_targets=sum(len(set(x['source'] for x in labels if x['target']==t))>1 for t,c in nr.items() if c>1),
        by_source=Counter(r['source'] for r in labels), by_role=Counter(r['role'] for r in labels),
        status=Counter(r['status'] for r in rows.values()),
        label_status=Counter(rows[r['target']]['status'] for r in labels),
        coordinate_presence=Counter(','.join(d for d in TARGET[3:] if row[d]) or 'none' for row in rows.values()),
        contexts=len(contexts), mapped=sum(counts.values()), unresolved=sum(not c['export_line'] for c in contexts),
        contexts_by_origin=Counter(c['origin'] for c in contexts), contexts_by_kind=Counter(c['extended_kind'] for c in contexts),
        scripts=len({c['script'] for c in contexts}),scopes=len({c['qualified_scope'] for c in contexts}),
        referenced_exports=len(counts),controls=len(checked_controls),
        queries=[dict(selector=f['selector'], labels=len(f['labels']), targets=len(f['targets']),contexts=len(f['contexts']),
                      unresolved=len(f['unresolved_source_lines']), sha256=digest(pretty(f))) for f in fixtures],
        files={f:digest(b) for f,b in files.items()})
    require((len(labels),len(rows),len(contexts),sum(counts.values()))==(2735,1843,426,425),'W47 identity totals changed')
    if a.emit:
        for f,data in {**files,'summary.json':pretty(summary)}.items():
            path = a.emit / f
            if not path.exists() or path.read_bytes() != data:
                path.write_bytes(data)
    print(json.dumps({'baseline':digest(target_bytes),'post': a.post_sha if a.post else None,'summary':summary},sort_keys=True))


if __name__ == '__main__':
    try:
        main()
    except (KeyError, OSError, ValueError, csv.Error) as exc:
        sys.exit(str(exc))
