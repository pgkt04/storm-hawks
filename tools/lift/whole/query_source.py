"""Browse exact C++ statements, operands and offline checkpoints without launching a client.

This file is also the standalone review/query.py. Only the standard library is needed.
The external catalog digest binds the review data and the compiler input manifest.
"""
import argparse
import csv
from functools import cached_property
import hashlib
import io
import json
from pathlib import Path
import re


DOMAINS = ('active', 'methods', 'helpers', 'mixed')
CALL = re.compile(r'\b(op_\w+_[0-9a-f]{16})\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u(?:ll)?)*)\)')


def need(value, message):
    if not value:
        raise ValueError(message)


def rows(raw):
    return csv.DictReader(io.StringIO(raw.decode('utf-8')), delimiter='\t')


def address(text):
    n = int(text, 0)
    need(0 <= n <= 0xffffffff, 'expected an unsigned 32-bit address')
    return hex(n)


def checked(root, name, pin):
    path = root/name
    need(path.is_relative_to(root) and path.is_file() and path.resolve(strict=True) == path,
         f'missing, linked or nonlocal input: {name}')
    data = path.read_bytes()
    need(hashlib.sha256(data).hexdigest() == pin, 'changed source or evidence: '+name)
    return data


def select(labels, refs, uses, name=None, scope=None, addresses=()):
    """Join by the exact export record, not by matching a member's spelling or address."""
    exports = set()
    if scope is None:
        matched = [r for r in labels if (r['scope']+'.'+r['name'] == name if name else r['target'] in addresses)]
        exports = {r['line'] for r in matched if r['source'] == 'exports'}
    references = []
    for line, (ref, use) in enumerate(zip(refs, uses, strict=True), 2):
        need(ref['source_line'] == str(line), 'broken reference ordinal')
        export = ref['export_line']
        if scope is not None:
            if use['qualified_scope'] != scope:
                continue
            if export:
                exports.add(export)
        elif export not in exports and (export or name != use['module']+'.'+use['member']):
            continue
        references.append(dict(source_line=line, export_line=export, **{k: use[k] for k in (
            'script', 'qualified_scope', 'line', 'record_file_offset', 'spelling', 'member_offset',
            'call_offset', 'candidate_phases')}))
    if scope is not None:
        matched = [r for r in labels if r['source'] == 'exports' and r['line'] in exports]
    need(matched or references or addresses, 'unknown exact name or script scope')
    return matched, references


def at_line(raw, n):
    need(0 < n <= len(raw), 'line outside source')
    return raw[n-1]


def statement(lines, record):
    line, va = int(record['line']), record['va']
    need(at_line(lines, line) == 'case '+va+':' and
         at_line(lines, line+1) == f"// guest {va} size={record['size']} ops={record['ops']} kind={record['kind']}",
         'case and source receipt differ at '+va)
    result = dict(record, line=line, statement=at_line(lines, line+2))
    match = CALL.search(result['statement'])
    if match:
        need(match[2] == va, 'different operation PC')
        result['symbol'] = match[1]
        result['operands'] = match[3].split(',')[1:]
    return result


def band_rows(raw, keys):
    """Read only exact case rows, never a substring of another field or VA."""
    head = raw[:raw.index(b'\n')].decode('ascii').split('\t')
    for va in sorted(keys, key=lambda x: int(x, 16)):
        pos = raw.find(b'\n'+va.encode('ascii')+b'\t')
        if pos >= 0:
            line = raw[pos+1:raw.index(b'\n', pos+1)]
            yield dict(zip(head, line.decode('ascii').split('\t'), strict=True))


def fragments(records):
    """Physical order, not entry-first order. Holes are never part of a body."""
    for entry, record in records.items():
        for part in record['ranges'].split(';'):
            a, z = part.split('-')
            yield int(a, 16), int(z, 16)+1, entry


def range_rows(raw, spans):
    head = raw[:raw.index(b'\n')].decode('ascii').split('\t')
    for lo, hi, entry in sorted(spans):
        pos = raw.find(f'\n{lo:#x}\t'.encode('ascii'))
        need(pos >= 0, 'missing fragment start '+hex(lo))
        while lo < hi:
            end = raw.index(b'\n', pos+1)
            record = dict(zip(head, raw[pos+1:end].decode('ascii').split('\t'), strict=True))
            need(record['va'] == hex(lo) and 1 <= int(record['size']) <= 15, 'gap inside a source fragment')
            yield entry, record
            pos, lo = end, lo+int(record['size'])
        need(lo == hi, 'fragment cuts an instruction')


class Project:
    def __init__(self, root, pin):
        self.root = root.resolve(strict=True)
        self.review = self.root/'review'
        catalog = json.loads(checked(self.review, 'catalog.json', pin))
        need(catalog['schema'] == 1 and catalog['scope'] == 'static-source-review' and
             catalog['runtime_authority'] is False and catalog['observed_gameplay'] is False, 'wrong review scope')
        self.data = catalog['files']
        manifest = json.loads(checked(self.root, 'source-manifest.json', catalog['source_manifest']))
        self.index = catalog['linked_index']
        need(manifest['snapshot_index_sha256'] == self.index and manifest['live_clearance'] is False,
             'mismatched compiler input tree')
        self.sources = manifest['files']
        self.checked_files = {}

    def read(self, name):
        return checked(self.review, name, self.data[name])

    def code(self, path):
        if path not in self.checked_files:
            data = (self.read(path[7:]) if path.startswith('review/') else
                    checked(self.root, path, self.sources[path]))
            self.checked_files[path] = data.decode('ascii').splitlines()
        return self.checked_files[path]

    def verify(self):
        expected = {'source-manifest.json', 'review/catalog.json'}
        for root, records, prefix in ((self.review, self.data, 'review/'), (self.root, self.sources, '')):
            for name, pin in records.items():
                checked(root, name, pin)
                expected.add(prefix+name)
        actual = set()
        for path in self.root.rglob('*'):
            need(not path.is_symlink() and path.resolve(strict=True) == path, 'linked project item')
            if path.is_file():
                actual.add(path.relative_to(self.root).as_posix())
        need(expected == actual, 'unexpected or missing project files; keep the build outside the source tree')
        return dict(compiler_inputs=len(self.sources), review_inputs=len(self.data), project_files=len(actual))

    def stages(self, args):
        if args.constructor is not None:
            record = self.constructors.get(args.constructor)
            need(record, 'not a non-null constructor slot')
            return dict(constructor=record, authorized=False), [record['root'], record['first_site']]
        if args.stage == 'cold':
            data = json.loads(self.read('cold.json'))['conditional_cold']
            return dict(conditional_cold=data), [r['va'] for r in data['frontier']]
        startup = json.loads(self.read('startup.json'))
        if args.checkpoint:
            record = next((r for r in startup['checkpoint_review'] if r['id'] == args.checkpoint), None)
            need(record, 'unknown checkpoint')
            return dict(checkpoint=record), [record['site']['va']] if record['mapping'] == 'listed' else []
        if args.stage == 'entry':
            data = dict(entry=startup['entry_va'], **startup['frontier'])
        else:
            data = next((r for r in startup['native_review'] if r['name'] == args.stage), None)
            need(data, 'unknown native review stage')
        return dict(stage=data), [data['entry'], *(r['va'] for r in data['first_stops'])]

    @cached_property
    def owners(self):
        return {hex(int(r['entry_va'], 16)): dict(ranges=r['inclusive_ranges'], rows=r['instructions'])
                for r in rows(self.read('functions.tsv'))}

    @cached_property
    def observations(self):
        return {r['entry']: r for r in rows(self.read('orphans.tsv'))}

    @cached_property
    def locators(self):
        return {r['target']: r for r in rows(self.read('targets.tsv'))}

    @cached_property
    def definitions(self):
        records = list(rows(self.read('kernels.tsv')))
        data = {(r['domain'], r['symbol']): r for r in records}
        need(len(data) == len(records), 'duplicate operation definition')
        return data

    @cached_property
    def frontiers(self):
        report = json.loads(self.read('frontiers.json'))
        need(report['scope'] == 'named-static-frontiers' and report['schema'] == 1 and
             report['linked_index'] == self.index and report['runtime_authority'] is False and
             report['observed_gameplay'] is False, 'different frontier source or authority')
        entries = {p for p, item in self.locators.items() if item['status'] == 'entry'}
        need(report['roots'].keys() == entries, 'unexpected or missing named frontier')
        return report['roots']

    def barriers(self, ordered):
        graphs, excluded = {}, {}
        cuts = set()
        for va in ordered:
            if va in self.frontiers:
                graphs[va] = self.frontiers[va]
                cuts.update(s['va'] for s in graphs[va]['first_stops'])
            else:
                excluded[va] = self.locators[va]['status'] if va in self.locators else 'unnamed'
        # Preserve the actual emitted kind and reason separately. A missing
        # caller or CPU feature can cut a path at a service or native statement.
        sources = {r['va']: dict(statement(self.code(path), r), path=path)
                   for path, r in self.cases(cuts, False, 'active')}
        need(sources.keys() == cuts, 'missing physical cut')
        return dict(frontiers=graphs, excluded=excluded, frontier_sources=sources)

    @cached_property
    def remaps(self):
        return [(row, set(row['roots'].split(','))) for row in rows(self.read('remaps.tsv'))]

    @cached_property
    def constructors(self):
        return {int(r['slot_index']): r for r in rows(self.read('constructors.tsv'))}

    @cached_property
    def detached(self):
        groups = {}
        for domain in DOMAINS[1:]:
            locations = rows(self.read(domain+'/locations.tsv'))
            records = rows(self.read(domain+'/sites.tsv'))
            indexed = {}
            for loc, r in zip(locations, records, strict=True):
                need(loc['pc'] == r['va'] and not r['owner'], 'wrong detached case or authority')
                indexed[r['va']] = dict(r, line=loc['line'], packet=loc['entry'])
            groups[domain] = indexed
        return groups

    def incoming(self, addresses):
        # Preserve every table ordinal (including repeated arms) and the
        # independent default. A stop naming a destination is not a call edge.
        keys = {key.encode('ascii') for key in addresses}
        data = io.BytesIO(self.read('contacts.tsv'))
        head = data.readline().decode().rstrip().split('\t')
        for line in data:
            words = line.rstrip(b'\n').split(b'\t')
            if words[3] in keys:
                yield dict(zip(head, (s.decode('ascii') for s in words), strict=True))

    def cases(self, addresses, body, domain, expand=False):
        if domain != 'active':
            items = self.detached[domain]
            if body or expand:
                selected = (r for r in items.values() if r['packet'] in addresses)
            else:
                selected = (items[va] for va in sorted(addresses, key=lambda s: int(s, 16)) if va in items)
            for record in selected:
                yield f'review/{domain}/review.cpp', record
            return
        bands = {}
        if not (body or expand):
            for va in addresses:
                bands.setdefault(int(va, 16) >> 16, set()).add(va)
            for band, keys in sorted(bands.items()):
                name = f'bands/{band:04x}0000'
                if name+'.tsv' in self.data:
                    for r in band_rows(self.read(name+'.tsv'), keys):
                        yield 'generated/'+name+'.cpp', r
            return
        selected = {v: self.owners[v] for v in addresses if v in self.owners}
        if expand:
            selected.update((v, self.observations[v]) for v in addresses if v in self.observations)
        for lo, hi, entry in fragments(selected):
            # A band is keyed by the first byte, not by the last byte. A
            # spanning instruction and its next start can be in different bands.
            bands.setdefault(lo >> 16, []).append((lo, hi, entry))
        counts = dict.fromkeys(selected, 0)
        while bands:
            band = min(bands)
            name = f'bands/{band:04x}0000'
            raw = self.read(name+'.tsv')
            for lo, hi, entry in sorted(bands.pop(band)):
                cursor = lo
                for start, r in range_rows(raw, [(lo, hi, entry)]):
                    need(r['owner'] == (start if start in self.owners else ''), 'incorrect original owner')
                    if not r['owner']:
                        r['inspection_entry'] = start
                    counts[start] += 1
                    yield 'generated/'+name+'.cpp', r
                    cursor += int(r['size'])
                    if cursor < hi and cursor >> 16 != band:
                        bands.setdefault(cursor >> 16, []).append((cursor, hi, start))
                        break
        need(all(counts[entry] == int(r['rows']) for entry, r in selected.items()), 'incomplete source body')

    def annotate(self, cases):
        wanted = {(r['domain'], r['symbol']) for r in cases if 'symbol' in r}
        definitions = {}
        for key in sorted(wanted, key=lambda k: (DOMAINS.index(k[0]), k[1])):
            row = self.definitions[key]
            line, end = int(row['line']), int(row['end'])
            src = self.code(row['path'])
            need(row['symbol']+'(' in at_line(src, line) and at_line(src, end) == '}' and line < end,
                 'ambiguous operation '+row['symbol'])
            definitions[key] = dict(row, line=line, end=end, source='\n'.join(src[line-1:end]))
        for row in cases:
            if 'symbol' in row:
                key = row['domain'], row['symbol']
                need(definitions[key]['source'].split('\n', 1)[0].count('Word p') == len(row['operands']),
                     'operation arity mismatch')
        return list(definitions.values())

    def query(self, args):
        result = dict(scope='static source only', linked_index=self.index, runtime_authority=False,
                      observed_gameplay=False)
        if args.verify:
            return dict(result, **self.verify())
        if args.list:
            startup = json.loads(self.read('startup.json'))
            return dict(result, stages=['cold', 'entry', *(r['name'] for r in startup['native_review'])],
                        checkpoints=[r['id'] for r in startup['checkpoint_review']],
                        script_scopes=sorted({r['qualified_scope'] for r in rows(self.read('uses.tsv'))}),
                        constructors=json.loads(self.read('constructors.json'))['classes'])
        if args.stage or args.checkpoint or args.constructor is not None:
            info, points = self.stages(args)
            result.update(info)
            addresses = {p for p in points if p}
        else:
            addresses = {args.va or args.body} if args.va or args.body else set()
            labels, uses = select(list(rows(self.read('labels.tsv'))), rows(self.read('refs.tsv')),
                                  rows(self.read('uses.tsv')), args.name, args.scope, addresses)
            addresses.update(r['target'] for r in labels)
            result.update(labels=labels, references=len(uses), unresolved=[r for r in uses if not r['export_line']])
            if args.uses or args.scope:
                result['uses'] = [r for r in uses if r['export_line']]
        ordered = sorted(addresses, key=lambda s: int(s, 16))
        result['targets'] = [self.locators[p] for p in ordered if p in self.locators]
        if args.expand:
            result['unowned_observations'] = [self.observations[p] for p in ordered if p in self.observations]
        if args.incoming:
            result['incoming'] = list(self.incoming(addresses))
        if args.frontier:
            result.update(self.barriers(ordered))
        cases = []
        for domain in ([args.domain] if args.domain else DOMAINS):
            for path, r in self.cases(addresses, args.body, domain, args.expand):
                item = statement(self.code(path), r)
                cases.append(dict(item, domain=domain, path=path))
        if args.body or args.domain:
            need(cases, 'no exact body or case in the requested domain')
        if args.va and not cases and not result['targets']:
            raise ValueError('not an exact source case or known data target; no nearest-address mapping')
        result.update(cases=cases, definitions=self.annotate(cases))
        active = {r['va'] for r in cases if r['domain'] == 'active'}
        # Expose physical evidence, not a target chosen from the selector data.
        selected = result.get('frontiers', {})
        hints = [r for r, roots in self.remaps if not roots.isdisjoint(selected) or
                 any(r[k] in active for k in ('pc', 'load', 'cmp', 'ja'))]
        if hints:
            result['remaps'] = hints
        if any(r['kind'] == 'service' for r in cases):
            keys = {r['va'] for r in cases if r['kind'] == 'service'}
            result['services'] = [r for r in rows(self.read('services.tsv')) if r['va'] in keys]
        if any(r['kind'] == 'switch' for r in cases):
            keys = {r['va'] for r in cases if r['kind'] == 'switch'}
            result['switches'] = [r for r in rows(self.read('switches.tsv')) if r['pc'] in keys]
        mixed = {r['va'] for r in cases if r['domain'] == 'mixed'}
        if mixed:
            result['held_tables'] = [r for r in rows(self.read('mixed/tables.tsv')) if r['pc'] in mixed]
        parents = {(r['domain'], r['va']) for r in cases}
        if any(d in ('methods', 'helpers') for d, _ in parents):
            result['held_calls'] = [r for r in rows(self.read('helpers/origins.tsv')) if
                                    ('methods' if r['layer'] == '43' else 'helpers', r['pc']) in parents]
        return result


def listing(data):
    """Render the original statements and shared bodies, never an inferred execution order."""
    yield 'Static C++ source, in address order within each domain. No runtime authority.'
    for role in data['labels']:
        yield f"{role['target']}  {role['scope']}.{role['name']} ({role['role']})"
    for item in data.get('uses', []) + data['unresolved']:
        yield f"{item['script']}:{item['line']}  {item['qualified_scope']}  {item['spelling']}"
    for item in data['targets']:
        yield f"{item['target']}  active mapping: {item['status']}"
    for va, reason in data.get('excluded', {}).items():
        yield f'{va}  not a named control root: {reason}'
    for root, report in data.get('frontiers', {}).items():
        yield f"\n{root}  independent static review, {report['states']} states"
        if report['truncated']:
            yield '  search incomplete: '+str(report['cut_edges'])
        if not report['first_stops']:
            yield '  no cut recorded; not evidence of a successful return'
        for stop in report['first_stops']:
            src = data['frontier_sources'][stop['va']]
            yield (f"  {stop['va']}  {src['path']}:{src['line']}  {stop['cause']}  "
                   f"{stop['reason']}  ({stop['steps']} static edges)")
    for row in data.get('remaps', []):
        yield (f"  {row['load']}  byte table {row['remap']} is not mapped in guest memory; "
               f"{row['pc']} remains stopped. No table arm selected.")
    for item in data.get('unowned_observations', []):
        yield f"{item['entry']}  unowned inspection only: {item['ranges']}"
    for item in data.get('incoming', []):
        position = ' '+item['ordinal'] if item['ordinal'] else ''
        yield f"{item['domain']}  {item['pc']}  {item['kind']}{position} -> {item['target']}  (reference only)"
    last = None
    for item in data['cases']:
        if last != item['path']:
            last = item['path']
            yield f"\n{item['domain']}  {last}"
        yield (f"{item['line']:>7}  {item['va']}  {item['mnemonic']:<12} {item['kind']:<11} "
               f"{item['statement']}")
    for item in data['definitions']:
        yield f"\n{item['path']}:{item['line']}\n{item['source']}"


def parser():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--project', type=Path, default=Path(__file__).resolve().parents[1])
    cli.add_argument('--sha256', required=True, help='review/catalog.json SHA-256 from the independent receipt')
    select = cli.add_mutually_exclusive_group(required=True)
    select.add_argument('--verify', action='store_true', help='check every project input and reject unlisted files')
    select.add_argument('--list', action='store_true', help='list stages, checkpoint IDs and script scopes')
    select.add_argument('--va', type=address, help='exact instruction start or registered data address')
    select.add_argument('--body', type=address, help='exact owner or review-packet entry, including earlier fragments')
    select.add_argument('--name', help='exact binding or unresolved use, e.g. BigWorld.player')
    select.add_argument('--scope', help='exact script scope, e.g. EnterOfflineWorld')
    select.add_argument('--stage', help='cold, entry, winmain, config, main_loop, etc. See --list')
    select.add_argument('--checkpoint')
    select.add_argument('--constructor', type=int, help='non-null table slot index, not ordinal')
    cli.add_argument('--uses', action='store_true', help='include original script reference coordinates')
    cli.add_argument('--expand', action='store_true', help='show complete named spans, including unowned observations')
    cli.add_argument('--incoming', action='store_true', help='all domains: literal references to the selected addresses')
    cli.add_argument('--frontier', action='store_true', help='bounded static cut paths from confirmed named entries only')
    cli.add_argument('--domain', choices=DOMAINS, help='return cases from this source domain only')
    cli.add_argument('--text', action='store_true', help='readable C++ listing for address, name, body or script scope')
    return cli


if __name__ == '__main__':
    cli = parser()
    args = cli.parse_args()
    try:
        if any(x == '' for x in (args.scope, args.name, args.stage, args.checkpoint)):
            cli.error('empty selection')
        if (args.uses or args.text) and not (args.va or args.body or args.name or args.scope):
            cli.error('--uses and --text require a binding, body, script scope or address')
        if args.expand and not (args.va or args.name or args.scope):
            cli.error('--expand requires --va, --name or --scope')
        if (args.incoming or args.frontier) and not (args.va or args.body or args.name or args.scope):
            cli.error('--incoming and --frontier require --va, --body, --name or --scope')
        if args.domain and (args.verify or args.list):
            cli.error('--domain requires a source query')
        report = Project(args.project, args.sha256).query(args)
        print('\n'.join(listing(report)) if args.text else json.dumps(report, indent=2))
    except (OSError, ValueError, KeyError, csv.Error) as exc:
        cli.error(str(exc))
