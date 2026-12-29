"""Audit W1 static reference identities only. Script paths are opaque keys, never opened."""
import argparse
from collections import Counter
from hashlib import sha256
from pathlib import Path

WAVE = Path('runs/sho-wave1-913311e/output')
SITES = ('ApiReach/sites.tsv', 'b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627')
EXPORTS = ('BindingIndex/bindings_ext.tsv', 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8')
# Observations from the pinned table, not rules for resolving arbitrary imports.
SPELLINGS = {
    ('from', 'Math', 'Vector3'): 'Vector3',
    ('from', 'Math', 'Vector4Animation'): 'ColourSequence',
    ('from', 'GUI', 'Text'): 'Text',
    ('reexport', 'Math', 'Vector3'): 'BWMath.Vector3',
    ('reexport', 'Math', 'Matrix'): 'BWMath.Matrix',
    ('reexport', 'Math', 'MatrixProduct'): 'BWMath.MatrixProduct',
    ('dynamic_import', 'BigWorld', 'player'): '__import__().player',
}
DELTA = {'W0': 3, 'local_import': 3, 'from': 0, 'reexport': 3, 'dynamic_import': 9}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def table(raw, digest):
    require(sha256(raw).hexdigest() == digest, 'input SHA-256 mismatch')
    require(raw.endswith(b'\n') and b'\r' not in raw, 'expected LF-terminated records')
    lines = raw[:-1].decode('ascii').split('\n')
    header = lines[0].split('\t')
    require(len(set(header)) == len(header), 'duplicate column')
    return [dict(zip(header, line.split('\t'), strict=True)) for line in lines[1:]]


def read(root, spec):
    path, pin = spec
    return table((root / WAVE / path).read_bytes(), pin)


def key(row):
    return row['module'], row['member']


def join(sites, exports, spellings):
    index = {}
    for line, row in enumerate(exports, 2):
        name = key(row)
        require(all(name) and name not in index, f'exports:{line}: missing or ambiguous name')
        kind = row['kind']
        require(kind in ('type', 'method', 'provider') and row['target_va'] and row['registration_va']
                and row['registrar_va'] and (kind == 'type' or not row['tp_new'])
                and row['in_wave0'] == ('0' if kind == 'type' else '1'), f'exports:{line}: bad role')
        index[name] = line, row

    direct = Counter()
    records = {}
    loads = set()
    members = set()
    result = ['source_line\texport_line\n']
    for line, row in enumerate(sites, 2):
        name = key(row)
        origin = row['origin']
        source = f'sites:{line}'
        literal = '.'.join(name) if origin in ('W0', 'local_import') else spellings.get((origin, *name))
        require(origin in DELTA and all(name) and literal and literal == row['spelling'], source + ': spelling')
        record = row['script'], row['record_file_offset']
        context = row['qualified_scope'], row['candidate_phases']
        require(all(record) and all(context) and records.setdefault(record, context) == context, source + ': context')
        load, member = int(row['load_offset']), int(row['member_offset'])
        require(load >= 0 and member - load == DELTA[origin] and int(row['line']) > 0
                and (not row['call_offset'] or int(row['call_offset']) > member), source + ': offsets')
        require((record, load) not in loads and (record, member) not in members, source + ': reused coordinate')
        loads.add((record, load))
        members.add((record, member))
        if origin == 'W0':
            direct[name] += 1
        export_line = ''
        expected = ('unknown', '', '', '')
        legacy = ('unknown', '', '')
        if name in index:
            export_line, export = index[name]
            expected = export['kind'], export['target_va'], export['tp_new'], export['registration_va']
            if export['in_wave0'] == '1':
                legacy = export['kind'], export['target_va'], export['registrar_va']
        require(expected == (row['extended_kind'], row['extended_target_va'], row['tp_new'], row['registration_va']),
                source + ': extended binding mismatch')
        require(legacy == (row['W0_role'], row['W0_candidate_va'], row['W0_registrar_va']),
                source + ': W0 binding mismatch')
        result.append(f'{line}\t{export_line}\n')
    for name, (line, row) in index.items():
        require(str(direct[name]) == row['direct_script_sites'], f'exports:{line}: direct count mismatch')
    return ''.join(result).encode('ascii')


def verify(actual, expected):
    require(actual == expected, 'refs bytes differ from exact source/export join')


def negative_tests():
    # Fictional records share spelling, target and source-line attributes on purpose.
    method = dict(module='K', member='hit', kind='method', target_va='0x10', registration_va='0x12',
                  registrar_va='0x13', tp_new='', in_wave0='1', direct_script_sites='1')
    cls = dict(method, module='L', kind='type', target_va='0x20', tp_new='0x21', registration_va='0x22',
               in_wave0='0', direct_script_sites='0')
    first = dict(script='unit', record_file_offset='0x5', qualified_scope='test', candidate_phases='p;q',
                 line='9', load_offset='1', member_offset='4', call_offset='', origin='W0', spelling='K.hit',
                 module='K', member='hit', W0_role='method', W0_candidate_va='0x10', W0_registrar_va='0x13',
                 extended_kind='method', extended_target_va='0x10', registration_va='0x12', tp_new='')
    other = dict(first, origin='from', spelling='local', module='L', load_offset='6', member_offset='6',
                 W0_role='unknown', W0_candidate_va='', W0_registrar_va='', extended_kind='type',
                 extended_target_va='0x20', registration_va='0x22', tp_new='0x21')
    missing = dict(other, member='Hit', origin='W0', spelling='L.Hit', load_offset='8', member_offset='11',
                   call_offset='14', extended_kind='unknown', extended_target_va='', registration_va='', tp_new='')
    aliases = {('from', 'L', 'hit'): 'local'}
    sites = [first, other, missing]
    exports = [cls, method, dict(method, member='shared', registration_va='0x15', direct_script_sites='0')]
    good = b'source_line\texport_line\n2\t3\n3\t2\n4\t\n'
    verify(join(sites, exports, aliases), good)
    count = 0

    def reject(fn, *args):
        nonlocal count
        try:
            fn(*args)
        except ValueError:
            count += 1
        else:
            raise AssertionError(f'{fn.__name__} accepted synthetic corruption')

    for field, replacement in dict(W0_role='provider', W0_candidate_va='', W0_registrar_va='0x12',
                                   registration_va='0x13', extended_kind='type', extended_target_va='0x11',
                                   qualified_scope='elsewhere', candidate_phases='q', member_offset='2',
                                   spelling='K.Hit', origin='local_import').items():
        reject(join, [dict(first, **{field: replacement}), other, missing], exports, aliases)
    for change in [dict(tp_new=''), dict(tp_new='0x20'), dict(spelling='hit'), dict(module='K'),
                   dict(load_offset='1', member_offset='1'), dict(load_offset='4', member_offset='4')]:
        reject(join, [first, dict(other, **change), missing], exports, aliases)
    reject(join, [first, other, dict(missing, extended_target_va='0x20')], exports, aliases)
    reject(join, sites, exports + [method], aliases)
    reject(join, sites, [dict(cls, direct_script_sites='1'), method], aliases)
    reject(table, b'site\nelse\n', sha256(b'site\nhere\n').hexdigest())
    for bad in [good.replace(b'2\t3', b'2\t4'), good.replace(b'3\t2', b'2\t2'),
                good.replace(b'4\t', b'4\t2'), good.replace(b'2\t3', b'02\t3'),
                good[:-3], good + b'4\t\n', good.replace(b'\n', b'\r\n')]:
        reject(verify, bad, good)
    print(f'synthetic corruptions rejected: {count}')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path('.'))
    parser.add_argument('--verify', type=Path)
    parser.add_argument('--emit', type=Path)
    parser.add_argument('--self-test', action='store_true')
    args = parser.parse_args()
    if args.self_test:
        negative_tests()
    sites = read(args.root, SITES)
    exports = read(args.root, EXPORTS)
    refs = join(sites, exports, SPELLINGS)
    if args.verify:
        verify(args.verify.read_bytes(), refs)
    if args.emit:
        with args.emit.open('xb') as dest:
            dest.write(refs)
    print('sites', len(sites), 'origins', dict(Counter(r['origin'] for r in sites)),
          'roles', dict(Counter(r['extended_kind'] for r in sites)), 'refs SHA-256', sha256(refs).hexdigest())


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError) as exc:
        raise SystemExit(str(exc)) from exc
