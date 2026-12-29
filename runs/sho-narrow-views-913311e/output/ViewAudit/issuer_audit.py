"""Static W31 issuer-denial evidence. No execution or reachability inference."""
import argparse
from collections import Counter
import csv
from hashlib import sha256
import json
from pathlib import Path

INDEX = '0c194ceeb50928dd90d82fbbd665d01ba089f5ef8702a2ec912d8cf1e94aad10'
MATRIX_INDEX = '1651672dd6aa5d735de275d0900966b0a98c78905a781c296c2f6882888bc4fd'
MATRIX_PE = 'e9349bed739298215b87f6e13971e97e5b46730f7a5a8b6c3ae9d3ef691f83fd'
MATRIX = ('4043bf3f03948a8d96c15e45e658a9b506e950857ff73c87f7182c445ee25bf1',
          '0ebbd74db5b9326d58977b69ea75f5b1e0f713a5b8e874b1f10477d54951fb9e')
HEADER = b'pc\towner\tresume\tslot\tservice\tlea\tdelta\tsink\tcleanup\n'
NARROW = b'?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@'
LIB = b'MSVCP80.dll!'


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def pinned(path, digest):
    blob = path.read_bytes()
    require(sha256(blob).hexdigest() == digest, f'pin mismatch: {path}')
    return blob


def sealed_context(run, seal):
    index = json.loads(pinned(run / 'INDEX.json', seal))
    for name in ('guest_memory.hpp', 'integer/machine.hpp', 'integer/call_policy.hpp',
                 'whole/program.cpp', 'whole/program.hpp', 'whole/service.cpp',
                 'whole/service.hpp', 'whole/text_calls.hpp'):
        rel = 'tools/lift/' + name
        pinned(run / 'source' / rel, index['source_snapshot'][rel])
    key = 'checks/register-proof.json'
    report = json.loads(pinned(run / key, index['integrity'][key]))
    if seal == MATRIX_INDEX:
        require(report['image_sha256'] == index['link']['sha256'] == MATRIX_PE, 'W32 link metadata')
    bindings = report['bindings']
    require(report['ok'] and len(bindings) == 8 and
            Counter(row['symbol'] for row in bindings if row['kind'] == 'invoke') ==
            {'MSVCR80.dll!memmove': 2, 'MSVCR80.dll!strtok': 2, 'MSVCR80.dll!strchr': 1},
            'unexpected sealed register issuers')
    return index['integrity'], {(row['pc'], row['kind'], row['owner']) for row in bindings}


def inspect(path, catalog_pin, sites_pin, bindings):
    catalog = json.loads(pinned(path / 'generated.json', catalog_pin))['files']
    require(catalog['sites.tsv'] == sites_pin, 'sites/catalog mismatch')
    program = json.loads(pinned(path / 'program.json', catalog['program.json']))
    services = pinned(path / 'services.tsv', catalog['services.tsv']).decode('ascii')
    effects = {}
    cpp = {}
    for row in csv.DictReader(services.splitlines(), delimiter='\t'):
        pc, name, symbol = row['va'], row['service'], row['import']
        require(pc not in effects and name != 'narrow_view', f'unexpected service at {pc}')
        effects[pc] = (name, symbol)
        if symbol.lower().startswith('msvcp80.dll!'):
            cpp[pc] = (name, symbol)
    direct = set(effects)
    require(len(direct) == program['local_effects'] == program['kinds']['service'], 'service census')
    require(Counter(cpp.values()) == {
        ('limits_max', 'MSVCP80.dll!?max@?$numeric_limits@M@std@@SAMXZ'): 3,
        ('limits_epsilon', 'MSVCP80.dll!?epsilon@?$numeric_limits@M@std@@SAMXZ'): 2,
    }, 'non-numeric MSVCP80 direct effect')

    digest, projection = sha256(), sha256()
    counts, histogram = Counter(), Counter()
    unbound = bindings.copy()
    with (path / 'sites.tsv').open('rb') as src:
        header = next(src)
        require(header == b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n', 'ledger format')
        digest.update(header)
        for row in src:
            digest.update(row)
            pc, size, ops, owner, mnemonic, kind, target, reason = row.rstrip(b'\n').split(b'\t')
            if kind == b'service':
                direct.remove(pc.decode())
            elif kind in (b'bind', b'invoke'):
                unbound.remove((pc.decode(), kind.decode(), owner.decode()))
            if LIB not in reason or NARROW not in reason:
                continue
            require(kind == b'stop', f'non-stop narrow import: {pc!r}')
            role, symbol = reason.split(b':', 1)
            require(symbol.startswith(LIB) and role in (b'import', b'import-value'), 'import category')
            projection.update(row)
            histogram[reason.decode()] += 1
            member = symbol[len(LIB):].partition(NARROW)[0]
            label = {b'??0': 'constructor', b'??1': 'destructor', b'?c_str@': 'c_str',
                     b'?data@': 'data', b'?length@': 'length', b'?size@': 'size'}.get(member, 'related')
            counts[role.decode() + ':' + label] += 1
    require(not direct and not unbound and digest.hexdigest() == sites_pin, 'ledger coverage/pin')
    declared = {k: n for k, n in program['stops'].items() if LIB in k.encode() and NARROW in k.encode()}
    require(histogram == declared, 'narrow stop histogram')
    return {'services': program['local_effects'], 'site_sha256': sites_pin,
            'projection_sha256': projection.hexdigest(), 'stops': counts, 'msvcp80': cpp}, effects


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', type=Path, default=Path('.'))
    p.add_argument('--baseline', type=Path)
    p.add_argument('--baseline-sha')
    p.add_argument('--baseline-catalog-sha')
    p.add_argument('--approved', type=Path)
    p.add_argument('--approved-sha')
    p.add_argument('--post', type=Path)
    args = p.parse_args()
    if args.approved or args.approved_sha or args.post:
        require(args.approved and pinned(args.approved, args.approved_sha) == HEADER, 'only an empty scope reviewed')
    run = args.root / 'runs/sho-mutex-issuance-913311e'
    pins, bindings = sealed_context(run, INDEX)
    original = pins['generated/generated.json'], pins['generated/sites.tsv']
    base, old = inspect(run / 'generated', *original, bindings)
    require(base['services'] == 1953 and base['stops']['import:c_str'] == 801, 'W31 scope')
    result = {'W31': base}
    selected = original
    tree = run / 'generated'
    if args.baseline or args.baseline_sha or args.baseline_catalog_sha:
        selected = args.baseline_catalog_sha, args.baseline_sha
        require(args.baseline and selected in (original, MATRIX), 'expected exact W31 or W32 pins')
        tree = args.baseline
        result['baseline'], current = inspect(tree, *selected, bindings)
        if selected == MATRIX:
            matrix = args.root / 'runs/sho-matrix-data-913311e'
            frozen, registered = sealed_context(matrix, MATRIX_INDEX)
            require(registered == bindings and
                    (frozen['generated/generated.json'], frozen['generated/sites.tsv']) == selected,
                    'W32 sealed register roles or catalog')
            result['matrix_index'] = MATRIX_INDEX
            rows = pinned(matrix / 'approved.tsv', '77979a6cfa862ec8c6a88ece727e24ae5cec34678508c8e29980dd7871096230')
            pinned(matrix / 'deltas.tsv', '2370cf743967fdbe41f9054cf240d0d6c1717302c638fb3bb8472f42fb727860')
            additions = {r['pc']: r['service'] for r in csv.DictReader(rows.decode().splitlines(), delimiter='\t')}
            require(old.items() <= current.items() and
                    {pc: current[pc][0] for pc in current.keys() - old.keys()} == additions, 'W32 service delta')
        for key in ('projection_sha256', 'msvcp80'):
            require(result['baseline'][key] == base[key], f'changed narrow boundary: {key}')
    if args.post:
        # A header-only selection cannot justify any new catalog or ledger.
        if args.post.resolve() == tree.resolve():
            result['post'] = 'same pinned tree'
        else:
            result['post'], _ = inspect(args.post, *selected, bindings)
    if args.approved:
        result['empty_approval_sha256'] = args.approved_sha
    print(json.dumps(result, sort_keys=True, indent=2))


if __name__ == '__main__':
    main()
