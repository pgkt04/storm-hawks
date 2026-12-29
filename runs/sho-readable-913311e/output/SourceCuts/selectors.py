"""Independent W45 static oracle for W47 JSON selectors; reads no candidate code."""
import argparse
import csv
import hashlib
import io
import json
import re
from collections import defaultdict
from pathlib import Path

INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
POSITIONS = 'fabe1222b68f9994c8dda8554cf61468bc597a3c9a1d8405e76b0d407333b3f3'
SLOTS = '1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e'
LABELS = '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'
DETACHED = {
    'detached-methods':'011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c',
    'motion-helpers':'961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e',
    'mixed-tails':'a75b758b0d3fcb320c19dfac468cd48a710b9923c50fc4694797b427d38b5ae1',
}
FIELDS = 'va size ops owner mnemonic kind target reason line path'.split()


def require(ok, detail):
    if not ok:
        raise ValueError(detail)


def pin(path, sha):
    raw = path.read_bytes()
    require(hashlib.sha256(raw).hexdigest() == sha, 'pin ' + str(path))
    return raw


def tsv(raw):
    return csv.DictReader(io.StringIO(raw.decode()), delimiter='\t')


def fingerprint(value):
    canonical = json.dumps(value, sort_keys=True, separators=(',',':'), allow_nan=False).encode('ascii')
    return hashlib.sha256(canonical).hexdigest()


def requests(startup, cold, slots):
    profile = cold['conditional_cold']
    yield 'stage cold', {'conditional_cold':profile}, [x['va'] for x in profile['frontier']]
    entry = dict(startup['frontier'], entry=startup['entry_va'])
    for stage in [entry, *startup['native_review']]:
        yield 'stage ' + stage.get('name', 'entry'), {'stage':stage}, [stage['entry'], *(x['va'] for x in stage['first_stops'])]
    for p in startup['checkpoint_review']:
        yield 'checkpoint ' + p['id'], {'checkpoint':p}, ['0x' + p['primary_va']] if p['image'] == 'sho' else []
    for slot in slots:
        vas = [slot['root']]
        if slot['first_site']:
            vas.append(slot['first_site'])
        yield 'constructor ' + slot['slot_index'], {'constructor':slot, 'authorized':False}, vas


def disjoint(runs, addresses):
    labels = pin(runs / 'sho-source-labels-913311e/labels.tsv', LABELS)
    require(not any(x['target'] in addresses for x in tsv(labels)), 'unexpected named target')
    for stage, sha in DETACHED.items():
        directory = runs / ('sho-' + stage + '-913311e') / 'sources'
        m = json.loads(pin(directory / 'manifest.json', sha))
        locations = pin(directory / 'locations.tsv', m['files']['locations.tsv'])
        require(not any(x['pc'] in addresses for x in tsv(locations)), 'unexpected detached source ' + stage)


def sources(generated, files, positions, addresses):
    paths = defaultdict(list)
    for va in addresses:
        paths[positions[va]['path']].append(va)
    cases = {}
    symbols = set()
    for path, vas in paths.items():
        key = path.removeprefix('generated/')
        text = pin(generated / key, files[key]).decode('ascii').splitlines()
        for va in vas:
            row = positions[va]
            n = row['line']
            require(text[n-1] == 'case ' + va + ':', 'line ' + va)
            statement = text[n+1]
            case = {key:row[key] for key in FIELDS}
            case.update(statement=statement, domain='active')
            if row['kind'] in ('native','branch'):
                head, args = statement.partition('(m,')[::2]
                symbol = head.rsplit(',',1)[-1]
                pc, *operands = args.partition(')')[0].split(',')
                require(pc == va and symbol.startswith('op_') and all(re.fullmatch('0x[0-9a-f]+u(ll)?', o) for o in operands), 'operand ' + va)
                case.update(symbol=symbol, operands=operands)
                symbols.add(symbol)
            cases[va] = case
    defs = {}
    for path, sha in files.items():
        if not (path.startswith('operations/') and path.endswith('.cpp')):
            continue
        lines = pin(generated/path, sha).decode('ascii').splitlines()
        for i, line in enumerate(lines):
            if not line.startswith(('void op_', 'bool op_')):
                continue
            name = line[5:].partition('(')[0]
            if name not in symbols:
                continue
            require(name not in defs and line.endswith(' {'), 'definition ' + name)
            end = lines.index('}', i+1)
            defs[name] = dict(domain='active', symbol=name, path='generated/'+path,
                              line=i+1, end=end+1, source='\n'.join(lines[i:end+1]))
    require(symbols == defs.keys(), 'missing definitions: ' + str(symbols - defs.keys()))
    return cases, defs


def response(info, vas, cases, defs, services):
    items = [cases[k] for k in sorted(set(vas), key=lambda s:int(s,16))]
    symbols = sorted({r['symbol'] for r in items if 'symbol' in r})
    report = dict(scope='static source only', linked_index=INDEX, runtime_authority=False,
                  observed_gameplay=False, targets=[], cases=items,
                  definitions=[defs[k] for k in symbols], **info)
    calls = [services[r['va']] for r in items if r['kind'] == 'service']
    if calls:
        report['services'] = calls
    return report


def synthetic():
    sites = {'0x22':dict(va='0x22', kind='service', line=17), '0x8':dict(va='0x8', kind='stop', line=3)}
    args = ({'stage':{'name':'trial'}}, ['0x22','0x8','0x22'], sites, {}, {'0x22':{'service':'example'}})
    base = response(*args)
    require(base['cases'] == [sites['0x8'],sites['0x22']] and base['services'] == [{'service':'example'}], 'synthetic order')
    mutations = [dict(base, cases=base['cases'][::-1]), dict(base, runtime_authority=0), dict(base, services=[]),
                 dict(base, observed_gameplay=True), dict(base, cases=[dict(sites['0x8'], line=4),sites['0x22']])]
    require(all(fingerprint(m) != fingerprint(base) for m in mutations), 'synthetic response ambiguity')
    return len(mutations)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', type=Path, default=Path('.'))
    p.add_argument('--positions', type=Path, default=Path(__file__).with_name('positions.json'))
    choice = p.add_mutually_exclusive_group()
    choice.add_argument('--emit', nargs=2, metavar=('KIND','KEY'))
    choice.add_argument('--check-response', nargs=3, metavar=('KIND','KEY','CAPTURE'))
    choice.add_argument('--out', type=Path)
    a = p.parse_args()
    runs = a.root / 'runs'
    w45 = runs / 'sho-machine-fields-913311e'
    integrity = json.loads(pin(w45 / 'INDEX.json', INDEX))['integrity']
    def load(key):
        return json.loads(pin(w45 / key, integrity[key]))
    files = load('generated/generated.json')['files']
    positions = json.loads(pin(a.positions, POSITIONS))
    slots = tsv(pin(w45 / 'checks/constructors.tsv', SLOTS))
    selectors = list(requests(load('checks/startup.json'), load('checks/cold.json'), slots))
    addresses = {va for _, _, vas in selectors for va in vas}
    disjoint(runs, addresses)
    cases, defs = sources(w45 / 'generated', files, positions, addresses)
    services = {r['va']:r for r in tsv(pin(w45/'generated/services.tsv', files['services.tsv']))}
    controls = synthetic()
    index = {}
    chosen = a.emit or a.check_response
    for selector, info, vas in selectors:
        if chosen and selector != ' '.join(chosen[:2]):
            continue
        result = response(info, vas, cases, defs, services)
        if a.emit:
            print(json.dumps(result, indent=2))
            return
        if a.check_response:
            actual = json.loads(Path(a.check_response[2]).read_bytes())
            require(fingerprint(actual) == fingerprint(result), 'response mismatch ' + selector)
            print(json.dumps({'matched':selector, 'sha256':fingerprint(result)}))
            return
        require(selector not in index, 'duplicate selector ' + selector)
        index[selector] = dict(sha256=fingerprint(result), cases=[x['va'] for x in result['cases']])
    require(not chosen, 'unknown selector')
    negative = ['constructor 0', 'constructor 79', 'constructor 1954', 'stage invented', 'checkpoint invented']
    require(not set(negative).intersection(index), 'bad adverse selector')
    summary = dict(selectors=len(index), distinct_addresses=len(addresses), source_definitions=len(defs),
                   domain='active', synthetic_differences=controls, invalid=negative, ledger_sha256=fingerprint(index))
    if a.out:
        a.out.write_bytes((json.dumps(dict(summary, expected=index), sort_keys=True, indent=2)+'\n').encode('ascii'))
    print(json.dumps(summary, sort_keys=True))


if __name__ == '__main__':
    main()
